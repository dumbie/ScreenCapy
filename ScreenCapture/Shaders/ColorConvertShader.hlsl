float3 ColorSrgbToLinear(float3 colorRGB)
{
    return colorRGB * (colorRGB * (colorRGB * 0.305306011F + 0.682171111F) + 0.012522878F);
}

float3 ColorLinearToSrgb(float3 colorRGB)
{
    float3 S1 = sqrt(colorRGB);
    float3 S2 = sqrt(S1);
    float3 S3 = sqrt(S2);
    return 0.662002687F * S1 + 0.684122060F * S2 - 0.323583601F * S3 - 0.0225411470F * colorRGB;
}

float3 ColorLinearToBT2020(float3 colorRGB)
{
    return float3(
        dot(colorRGB, float3(0.627404F, 0.329283F, 0.0433136F)),
        dot(colorRGB, float3(0.069097F, 0.919540F, 0.0113612F)),
        dot(colorRGB, float3(0.0163916F, 0.0880132F, 0.895595F)));
}

float3 ColorLinearToST2084(float3 colorRGB)
{
    float3 power = pow(saturate(colorRGB / 10000.0F), 0.1593017578125F);
    return pow((0.8359375F + 18.8515625F * power) / (1.0F + 18.6875F * power), 78.84375F);
}

float3 ColorHdrLinearToSdrSrgb(float3 colorRGB, float SDRWhiteLevel, float HDRPaperWhite, float HDRBrightness)
{
    //Adjust SDR white level and HDR paper white
    colorRGB /= (SDRWhiteLevel / HDRPaperWhite);

    //Calculate color luminance
    float luminance = max(max(colorRGB.r, colorRGB.g), colorRGB.b);

    //Tone mapping with brightness
    colorRGB /= 1.0F + (luminance / HDRBrightness);

    //Convert Linear to SRGB
    return ColorLinearToSrgb(colorRGB);
}

float3 ColorHdrLinearToST2084BT2020(float3 colorRGB)
{
    //Normalize RGB range
    colorRGB = max(colorRGB, 0.0F) * 80.0F;

    //Convert to BT.2020
    colorRGB = ColorLinearToBT2020(colorRGB);

    //Convert to ST2084
    colorRGB = ColorLinearToST2084(colorRGB);

    //Return result
    return colorRGB;
}

float ColorEncodeNV12Y(float3 colorRGB)
{
    float y = colorRGB.r * 0.2126F + colorRGB.g * 0.7152F + colorRGB.b * 0.0722F;
    return (16.0F + saturate(y) * 219.0F) / 255.0F;
}

float ColorEncodeNV12C(float color)
{
    float cclamp = clamp(color, -0.5F, 0.5F);
    return (128.0F + cclamp * 224.0F) / 255.0F;
}

float ColorEncodeP010Y(float3 colorRGB)
{
    float y = colorRGB.r * 0.2627F + colorRGB.g * 0.6780F + colorRGB.b * 0.0593F;
    return (64.0F + saturate(y) * 876.0F) / 1023.0F;
}

float ColorEncodeP010C(float color)
{
    float cclamp = clamp(color, -0.5F, 0.5F);
    return (512.0F + cclamp * 896.0F) / 1023.0F;
}