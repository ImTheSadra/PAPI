struct Pixel {
    float4 position : SV_POSITION;
};

cbuffer Material : register(b0) {
    float4 color;
};

float4 main(Pixel input) : SV_TARGET {
    return color;
}