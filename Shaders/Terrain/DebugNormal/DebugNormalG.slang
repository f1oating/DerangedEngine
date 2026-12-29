import "Structures.slang";

struct InputVertex {
    float4 Position : SV_Position;
    float3 WorldPosition : POSITION;
    float2 UV : TEXCOORD;
    float3 Normal : NORMAL;
}

struct OutputVertex {
    float4 Position : SV_Position;
    float3 Color : COLOR;
};

[vk::binding(0, 0)]
ConstantBuffer<Transform> TransformBuffer : register(b0);

void ProccessVertex(InputVertex vertex, inout LineStream<OutputVertex> output) {
    float4x4 viewProjection = mul(TransformBuffer.Projection, TransformBuffer.View);
    output.Append({ mul(viewProjection, float4(vertex.WorldPosition, 1.0)), { 1.0f, 1.0f, 0.0f }});
    output.Append({ mul(viewProjection, float4(vertex.WorldPosition + normalize(vertex.Normal) * 0.1f, 1.0)), { 1.0f, 1.0f, 0.0f }});
    output.RestartStrip();
}

[shader("geometry")]
[maxvertexcount(6)]
void main(triangle InputVertex[3] input, inout LineStream<OutputVertex> output) {
    for (int i = 0; i < 3; i++) {
        ProccessVertex(input[i], output);
    }
}