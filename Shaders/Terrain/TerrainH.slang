struct Input {
    float4 Position : SV_Position;
    float2 UV : TEXCOORD;
};

struct Output {
    float4 Position : SV_Position;
    float2 UV : TEXCOORD;
};

struct PatchConstants {
    float TessLevelOuter[4] : SV_TessFactor;
    float TessLevelInner[2] : SV_InsideTessFactor;
};

PatchConstants PatchConstantsFunc() {
    PatchConstants output;
    output.TessLevelOuter[0] = 16.0;
    output.TessLevelOuter[1] = 16.0;
    output.TessLevelOuter[2] = 16.0;
    output.TessLevelOuter[3] = 16.0;

    output.TessLevelInner[0] = 16.0;
    output.TessLevelInner[1] = 16.0;
    return output;
}

[shader("hull")]
[domain("quad")]
[partitioning("fractional_odd")]
[outputtopology("triangle_cw")]
[outputcontrolpoints(4)]
[patchconstantfunc("PatchConstantsFunc")]
Output main(InputPatch<Input, 4> patch, uint InvocationdID: SV_OutputControlPointID) {
    Output output;
    output.Position = patch[InvocationdID].Position;
    output.UV = patch[InvocationdID].UV;
    return output;
}