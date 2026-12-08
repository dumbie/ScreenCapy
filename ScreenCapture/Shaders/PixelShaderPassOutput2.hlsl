#include "ColorConvertShader.hlsl"
#include "FilterShader.hlsl"

Texture2D _texture2D : register(t0);
SamplerState _samplerStatePoint : register(s0);
SamplerState _samplerStateLinear : register(s1);
cbuffer _shaderVariables : register(b0)
{
    int TextureFilter;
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
    //Get texture position
    float2 texturePosition = input.Position.xy;

    //Get texture size
    float2 textureSize = float2(0.0F, 0.0F);
    _texture2D.GetDimensions(textureSize.x, textureSize.y);

    //Get texel size
    float2 texelSize = 1.0F / textureSize;

    //Check used media texture format
    if (TextureFormat == 103)
    {
        //Convert to texture format NV12 (YCbCr 4:2:0) (Chroma CbCr)
        float3 textureRgb = _texture2D.Sample(_samplerStateLinear, input.TexCoord).rgb;
        float y = textureRgb.r * 0.2126F + textureRgb.g * 0.7152F + textureRgb.b * 0.0722F;
        float cb = (textureRgb.b - y) / 1.8556F;
        float cr = (textureRgb.r - y) / 1.5748F;
        return float4(ColorEncodeNV12C(cb), ColorEncodeNV12C(cr), 0.0F, 1.0F);
    }
    else if (TextureFormat == 104)
    {
        //Convert to texture format P010 (YCbCr 4:2:0) (Chroma CbCr)
        float3 textureRgb = _texture2D.Sample(_samplerStateLinear, input.TexCoord).rgb;
        float y = textureRgb.r * 0.2627F + textureRgb.g * 0.6780F + textureRgb.b * 0.0593F;
        float cb = (textureRgb.b - y) / 1.8814F;
        float cr = (textureRgb.r - y) / 1.4746F;
        return float4(ColorEncodeP010C(cb), ColorEncodeP010C(cr), 0.0F, 1.0F);
    }
    else
    {
        //Return texture colors
        return _texture2D.Sample(_samplerStatePoint, input.TexCoord);
    }
}