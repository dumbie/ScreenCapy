#include "ColorConvertShader.hlsl"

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
    //Get texture colors
    float4 textureRgba = _texture2D.Sample(_samplerStatePoint, input.TexCoord);

    //Convert colors
    if (TextureFormat == 103)
    {
        //Convert to texture format NV12 (YCbCr 4:2:0) (Luma Y)
        textureRgba = float4(ColorEncodeNV12Y(textureRgba.rgb), 0.0F, 0.0F, 1.0F);
    }
    else if (TextureFormat == 104)
    {
        //Convert to HDR ST2084 BT2020
        textureRgba.rgb = ColorHdrLinearToST2084BT2020(textureRgba.rgb);

        //Convert to texture format P010 (YCbCr 4:2:0) (Luma Y)
        textureRgba = float4(ColorEncodeP010Y(textureRgba.rgb), 0.0F, 0.0F, 1.0F);
    }

    //Return texture colors
    return float4(textureRgba.rgb, 1.0F);
}