#include "BlurShader.hlsl"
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
    //Get texture ddxy
    float2 textureDdxy = float2(ddx(input.TexCoord.x), ddy(input.TexCoord.y));

    //Get texture colors
    float4 textureRgba = _texture2D.Sample(_samplerStatePoint, input.TexCoord);

    //Adjust texture blur
    if (Blur != 0.0F)
    {
        textureRgba = TextureBlurGaussianVertical(_texture2D, _samplerStatePoint, textureRgba, input.TexCoord, textureDdxy, Blur);
    }

    //Convert HDR to SDR SRGB
    if (HDRtoSDR)
    {
        textureRgba.rgb = ColorHdrLinearToSdrSrgb(textureRgba.rgb, SDRWhiteLevel, HDRPaperWhite, HDRBrightness);
    }

    //Return texture colors
    return float4(textureRgba.rgb, 1.0F);
}