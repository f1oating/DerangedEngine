import "Structures.slang";

struct Input {
    float4 Position : SV_Position;
    float2 UV : TEXCOORD;
};

struct Output {
   float4 Position : SV_Position;
   float3 WorldPosition : POSITION;
   float2 UV : TEXCOORD;
   float3 Normal : NORMAL;
}

struct PatchConstants {
    float TessLevelOuter[4] : SV_TessFactor;
    float TessLevelInner[2] : SV_InsideTessFactor;
};

[vk::binding(0, 0)]
ConstantBuffer<Transform> TransformBuffer : register(b0);

[vk::binding(1, 0)]
Texture2D<float4> HeightMap : register(t0);

[vk::binding(5, 0)]
SamplerState Sampler : register(s1);

[shader("domain")]
[domain("quad")]
[partitioning("fractional_odd")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(4)]
Output main(PatchConstants cs, OutputPatch<Input, 4> patch, float2 bary : SV_DomainLocation) {
    float4x4 worldView = mul(TransformBuffer.View, TransformBuffer.World);
    float4x4 worldViewProjection = mul(TransformBuffer.Projection, worldView);

    float2 t00 = patch[0].UV;
    float2 t01 = patch[1].UV;
    float2 t10 = patch[2].UV;
    float2 t11 = patch[3].UV;

    float2 t0 = (t01 - t00) * bary.x + t00;
    float2 t1 = (t11 - t10) * bary.x + t10;
    float2 texCoord = (t1 - t0) * bary.y + t0;

    float4 p00 = patch[0].Position;
    float4 p01 = patch[1].Position;
    float4 p10 = patch[2].Position;
    float4 p11 = patch[3].Position;

    float4 p0 = (p01 - p00) * bary.x + p00;
    float4 p1 = (p11 - p10) * bary.x + p10;
    float4 position = (p1 - p0) * bary.y + p0;

    float height = HeightMap.SampleLevel(Sampler, texCoord, 0).y * 64.0f - 16.0f;
    uint2 dim;
    HeightMap.GetDimensions(dim.x, dim.y);
    uint2 pixelCoords = uint2(float2(dim) * texCoord);

    float hl = 256 * HeightMap[pixelCoords + uint2(-1, 0)].y;
    float hr = 256 * HeightMap[pixelCoords + uint2(1, 0)].y;
    float hd = 256 * HeightMap[pixelCoords + uint2(0, -1)].y;
    float hu = 256 * HeightMap[pixelCoords + uint2(0, 1)].y;

    position.y = height;

    float3 normal;
    normal.x = hl - hr;
    normal.y = 2.0;
    normal.z = hd - hu;
    normal = normalize(normal);

    Output output;
    output.Position = mul(worldViewProjection, position);
    output.WorldPosition = mul(TransformBuffer.World, position).xyz;
    output.UV = bary;
    output.Normal = mul(TransformBuffer.TransInvWorld, float4(normal, 1.0)).xyz;

    return output;
}