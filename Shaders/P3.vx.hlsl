struct Vertex {
    float3 position : POSITION;
};

struct Pixel {
    float4 position : SV_POSITION;
};

cbuffer Projection : register(b0) {
    matrix proj;
    matrix view;
};

Pixel main(Vertex input) {
    Pixel output;
    output.position = float4(input.position, 1.0);
    output.position = mul(view, output.position);
    output.position = mul(proj, output.position);
    return output;
}