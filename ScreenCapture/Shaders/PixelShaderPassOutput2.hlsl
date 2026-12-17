#include "ColorConvertShader.hlsl"
#include "FilterShader.hlsl"

Texture2D _texture2D : register(t0);
SamplerState _samplerStatePoint : register(s0);
SamplerState _samplerStateLinear : register(s1);
cbuffer _shaderVariables : register(b0)
{
    bool TextureResizing;
    int TextureFormat;
    bool HDRtoSDR;
    float HDRPaperWhite;
    float HDRBrightness;
    float SDRWhiteLevel;
    float Saturation;
    float RedChannel;
    float GreenChannel;
    float BlueChannel;
    float Brightness;
    float Contrast;
    float Gamma;
    float Blur;
    float Sharpness;
    float Unused1;
};

struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD;
};

float4 main(PS_INPUT input) : SV_TARGET
{
    //Get texture size
    float2 textureSize = float2(0.0F, 0.0F);
    _texture2D.GetDimensions(textureSize.x, textureSize.y);

    //Get texel size
    float2 texelSize = 1.0F / textureSize;

    //Get texture colors
    float4 textureRgba = float4(0.0F, 0.0F, 0.0F, 1.0F);
    if (TextureFormat == 103)
    {
        //Filter colors
        textureRgba = TextureFilterChroma420(_texture2D, _samplerStateLinear, input.TexCoord, texelSize);

        //Convert to texture format NV12 (YCbCr 4:2:0) (Chroma CbCr)
        float y = textureRgba.r * 0.2126F + textureRgba.g * 0.7152F + textureRgba.b * 0.0722F;
        float cb = (textureRgba.b - y) / 1.8556F;
        float cr = (textureRgba.r - y) / 1.5748F;
        textureRgba = float4(ColorEncodeNV12C(cb), ColorEncodeNV12C(cr), 0.0F, 1.0F);
    }
    else if (TextureFormat == 104)
    {
        //Filter colors
        textureRgba = TextureFilterChroma420(_texture2D, _samplerStateLinear, input.TexCoord, texelSize);

        //Convert to HDR ST2084 BT2020
        textureRgba.rgb = ColorHdrLinearToST2084BT2020(textureRgba.rgb);

        //Convert to texture format P010 (YCbCr 4:2:0) (Chroma CbCr)
        float y = textureRgba.r * 0.2627F + textureRgba.g * 0.6780F + textureRgba.b * 0.0593F;
        float cb = (textureRgba.b - y) / 1.8814F;
        float cr = (textureRgba.r - y) / 1.4746F;
        textureRgba = float4(ColorEncodeP010C(cb), ColorEncodeP010C(cr), 0.0F, 1.0F);
    }
    else
    {
        //Sample colors
        textureRgba = _texture2D.Sample(_samplerStatePoint, input.TexCoord);
    }

    //Return texture colors
    return float4(textureRgba.rgb, 1.0F);
}