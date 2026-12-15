//Adaptive downscale filter
//Note: Use linear sampler for best result.
float4 TextureFilterDownscaleAdaptive(Texture2D _texture2D, SamplerState _samplerState, float2 texCoord, float2 textureSize, float2 textureDdxy, float2 texelSize)
{
    //Calculate offset
    float2 scaleRatio = abs(textureDdxy) * textureSize;
    float2 scaleRadius = clamp((scaleRatio - 1.00F) * 0.60F, 0.00F, 1.25F);
    float2 scaleOffset = scaleRadius * texelSize;

    //Sample cardinal (Left, Right, Up, Down)
    float4 left = _texture2D.Sample(_samplerState, texCoord + float2(-scaleOffset.x, 0.0));
    float4 right = _texture2D.Sample(_samplerState, texCoord + float2(scaleOffset.x, 0.0));
    float4 up = _texture2D.Sample(_samplerState, texCoord + float2(0.0, scaleOffset.y));
    float4 down = _texture2D.Sample(_samplerState, texCoord + float2(0.0, -scaleOffset.y));

    //Sample diagonal (Top-Left, Top-Right, Bottom-Left, Bottom-Right)
    float4 topLeft = _texture2D.Sample(_samplerState, texCoord + float2(-scaleOffset.x, scaleOffset.y));
    float4 topRight = _texture2D.Sample(_samplerState, texCoord + float2(scaleOffset.x, scaleOffset.y));
    float4 bottomLeft = _texture2D.Sample(_samplerState, texCoord + float2(-scaleOffset.x, -scaleOffset.y));
    float4 bottomRight = _texture2D.Sample(_samplerState, texCoord + float2(scaleOffset.x, -scaleOffset.y));

    //Average samples
    return (left + right + down + up + bottomLeft + bottomRight + topLeft + topRight) * 0.125F;
}

//Chroma 4:2:0 filter
//Note: Use linear sampler for best result.
//Note: Reduces rainbow effect on Cleartype text.
float4 TextureFilterChroma420(Texture2D _texture2D, SamplerState _samplerState, float2 textureCoord, float2 texelSize)
{
    //Offsets and weights
    static const int offsets[6] =
    {
        -3, -2, -1, 0, 1, 2
    };

    static const float weights[6] =
    {
        1.0 / 50.0,
        8.0 / 50.0,
        16.0 / 50.0,
        16.0 / 50.0,
        8.0 / 50.0,
        1.0 / 50.0
    };

    //Filter Chroma 4:2:0 Horizontal
    float3 chromaFilter = float3(0.0F, 0.0F, 0.0F);
    for (int i = 0; i < 6; i++)
    {
        chromaFilter += _texture2D.Sample(_samplerState, textureCoord + float2(offsets[i] * texelSize.x, 0.0F)).rgb * weights[i];
    }

    //Return result
    return float4(chromaFilter, 1.0F);
}