struct VS_IN { float4 Pos : POSITION0; float4 Col : COLOR0; };
struct VS_OUT { float4 Pos : POSITION0; float4 Col : COLOR0; };
VS_OUT main(VS_IN i) {
    VS_OUT o;
    o.Pos = i.Pos;
    o.Col = i.Col;
    return o;
}
