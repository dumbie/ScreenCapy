#include "BlurShader.hlsl"
#include "ColorConvertShader.hlsl"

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
    //Get texture colors
    float4 color = _texture2D.Sample(_samplerStatePoint, input.TexCoord);

    //Get original texture alpha
    float colorAlpha = color.a;

    //Get texture size
    float2 textureSize = float2(0.0F, 0.0F);
    _texture2D.GetDimensions(textureSize.x, textureSize.y);

    //Get texture ddxy
    float2 textureDdxy = float2(ddx(input.TexCoord.x), ddy(input.TexCoord.y));

    //Adjust texture blur
    if (Blur != 0.0F)
    {
        color = TextureBlurGaussianVertical(_texture2D, _samplerStatePoint, color, input.TexCoord, textureDdxy, Blur);
    }

    //Convert to SDR SRGB
    if (HDRtoSDR)
    {
        //Adjust SDR white level and HDR paper white
        color /= (SDRWhiteLevel / HDRPaperWhite);

        //Calculate color luminance
        float luminance = max(max(color.r, color.g), color.b);

        //Tone mapping with brightness
        color /= 1.0F + (luminance / HDRBrightness);

        //Convert Linear to SRGB
        color.rgb = ColorLinearToSrgb(color.rgb);
    }

    //Convert to HDR BT2020 PQ P010
    if (TextureFormat == 104)
    {
        //Normalize RGB range
        color.rgb = max(color.rgb, 0.0F) * 80.0F;

        //Convert to BT.2020
        color.rgb = ColorLinearToBT2020(color.rgb);

        //Convert to PQ
        color.rgb = ColorLinearToST2084(color.rgb);
    }

    //Set original texture alpha
    color.a = colorAlpha;

    //Return color
    return color;
}