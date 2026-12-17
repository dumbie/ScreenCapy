#include "BlurShader.hlsl"
#include "ColorAdjustShader.hlsl"
#include "FilterShader.hlsl"
#include "SharpnessShader.hlsl"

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

    //Get texture ddxy
    float2 textureDdxy = float2(ddx(input.TexCoord.x), ddy(input.TexCoord.y));

    //Get texture colors
    float4 textureRgba = float4(0.0F, 0.0F, 0.0F, 1.0F);
    if (TextureResizing)
    {
        //Filter colors
        textureRgba = TextureFilterDownscaleAdaptive(_texture2D, _samplerStateLinear, input.TexCoord, textureSize, textureDdxy, texelSize);
    }
    else
    {
        //Sample colors
        textureRgba = _texture2D.Sample(_samplerStatePoint, input.TexCoord);
    }

    //Adjust sharpness
    textureRgba = AdjustSharpnessLuminance(_texture2D, _samplerStatePoint, textureRgba, input.TexCoord, textureDdxy, Sharpness);

    //Adjust saturation
    textureRgba = AdjustSaturation(textureRgba, Saturation);

    //Adjust color channels
    textureRgba = AdjustColorChannels(textureRgba, RedChannel, GreenChannel, BlueChannel);

    //Adjust brightness
    textureRgba = AdjustBrightness(textureRgba, Brightness);

    //Adjust contrast
    textureRgba = AdjustContrast(textureRgba, Contrast);

    //Adjust gamma
    textureRgba = AdjustGamma(textureRgba, Gamma);

    //Adjust texture blur
    if (Blur != 0.0F)
    {
        textureRgba = TextureBlurGaussianHorizontal(_texture2D, _samplerStatePoint, textureRgba, input.TexCoord, textureDdxy, Blur);
    }

    //Return texture colors
    return float4(textureRgba.rgb, 1.0F);
}