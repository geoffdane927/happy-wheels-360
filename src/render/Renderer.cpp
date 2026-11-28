#include "Renderer.h"
#include <d3dx9.h>
#include <math.h>

#define SCREEN_W 800.0f
#define SCREEN_H 480.0f

// Xbox 360's D3D9 implementation requires an explicit programmable pipeline.
// The desktop-style fixed-function FVF path used by the first renderer could
// clear/present successfully while silently producing no visible geometry.
static const char* g_vertexShaderSource =
    "struct VS_IN { float4 Pos : POSITION0; float4 Col : COLOR0; };\n"
    "struct VS_OUT { float4 Pos : POSITION0; float4 Col : COLOR0; };\n"
    "VS_OUT main(VS_IN i) { VS_OUT o; o.Pos=i.Pos; o.Col=i.Col; return o; }\n";

static const char* g_pixelShaderSource =
    "float4 main(float4 color : COLOR0) : COLOR0 { return color; }\n";

Renderer::Renderer()
    : device(NULL), d3d(NULL), vertexShader(NULL), pixelShader(NULL),
      vertexDeclaration(NULL) {}

bool Renderer::CreateShaders() {
    ID3DXBuffer* vertexCode=NULL;
    ID3DXBuffer* pixelCode=NULL;
    ID3DXBuffer* errors=NULL;

    HRESULT hr=D3DXCompileShader(
        g_vertexShaderSource,(UINT)strlen(g_vertexShaderSource),
        NULL,NULL,"main","vs_2_0",0,&vertexCode,&errors,NULL);
    if (errors) { errors->Release(); errors=NULL; }
    if (FAILED(hr) || !vertexCode) {
        if (vertexCode) vertexCode->Release();
        return false;
    }

    hr=D3DXCompileShader(
        g_pixelShaderSource,(UINT)strlen(g_pixelShaderSource),
        NULL,NULL,"main","ps_2_0",0,&pixelCode,&errors,NULL);
    if (errors) { errors->Release(); errors=NULL; }
    if (FAILED(hr) || !pixelCode) {
        vertexCode->Release();
        if (pixelCode) pixelCode->Release();
        return false;
    }

    hr=device->CreateVertexShader(
        (const DWORD*)vertexCode->GetBufferPointer(),&vertexShader);
    vertexCode->Release();
    if (FAILED(hr) || !vertexShader) {
        pixelCode->Release();
        return false;
    }

    hr=device->CreatePixelShader(
        (const DWORD*)pixelCode->GetBufferPointer(),&pixelShader);
    pixelCode->Release();
    if (FAILED(hr) || !pixelShader) return false;

    static const D3DVERTEXELEMENT9 elements[] = {
        {0,0,D3DDECLTYPE_FLOAT4,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_POSITION,0},
        {0,16,D3DDECLTYPE_FLOAT4,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_COLOR,0},
        D3DDECL_END()
    };
    hr=device->CreateVertexDeclaration(elements,&vertexDeclaration);
    if (FAILED(hr) || !vertexDeclaration) return false;

    device->SetVertexDeclaration(vertexDeclaration);
    device->SetVertexShader(vertexShader);
    device->SetPixelShader(pixelShader);
    return true;
}

bool Renderer::Initialize() {
    d3d=Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d) return false;

    D3DPRESENT_PARAMETERS pp;
    ZeroMemory(&pp,sizeof(pp));
    pp.BackBufferWidth=(UINT)SCREEN_W;
    pp.BackBufferHeight=(UINT)SCREEN_H;
    pp.BackBufferFormat=D3DFMT_X8R8G8B8;
    pp.BackBufferCount=1;
    pp.MultiSampleType=D3DMULTISAMPLE_NONE;
    pp.SwapEffect=D3DSWAPEFFECT_DISCARD;
    pp.hDeviceWindow=NULL;
    pp.Windowed=FALSE;
    pp.EnableAutoDepthStencil=FALSE;

    HRESULT hr=d3d->CreateDevice(
        0,D3DDEVTYPE_HAL,NULL,D3DCREATE_HARDWARE_VERTEXPROCESSING,
        &pp,&device);
    if (FAILED(hr) || !device) {
        d3d->Release();
        d3d=NULL;
        return false;
    }

    device->SetRenderState(D3DRS_ZENABLE,FALSE);
    device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE);

    if (!CreateShaders()) {
        Shutdown();
        return false;
    }
    return true;
}

void Renderer::Shutdown() {
    if (vertexDeclaration) { vertexDeclaration->Release(); vertexDeclaration=NULL; }
    if (pixelShader) { pixelShader->Release(); pixelShader=NULL; }
    if (vertexShader) { vertexShader->Release(); vertexShader=NULL; }
    if (device) { device->Release(); device=NULL; }
    if (d3d) { d3d->Release(); d3d=NULL; }
}

void Renderer::BeginFrame() {
    if (!device) return;
    device->Clear(0,NULL,D3DCLEAR_TARGET,D3DCOLOR_XRGB(25,31,45),1.0f,0);
    device->BeginScene();
}

void Renderer::EndFrame() {
    if (!device) return;
    device->EndScene();
    device->Present(NULL,NULL,NULL,NULL);
}

void Renderer::SetVertex(const Vec2& p,D3DCOLOR color,Vertex& out) {
    out.x=(p.x/SCREEN_W)*2.0f-1.0f;
    out.y=1.0f-(p.y/SCREEN_H)*2.0f;
    out.z=0.0f;
    out.w=1.0f;
    out.r=(float)((color>>16)&255)/255.0f;
    out.g=(float)((color>>8)&255)/255.0f;
    out.b=(float)(color&255)/255.0f;
    out.a=(float)((color>>24)&255)/255.0f;
}

void Renderer::DrawLine(const Vec2& a,const Vec2& b,D3DCOLOR color) {
    if (!device) return;
    Vertex v[2];
    SetVertex(a,color,v[0]);
    SetVertex(b,color,v[1]);
    device->DrawPrimitiveUP(D3DPT_LINELIST,1,v,sizeof(Vertex));
}

void Renderer::Line(const Vec2& a,const Vec2& b,D3DCOLOR color,float width) {
    if (!device) return;
    if (width<=1.0f) { DrawLine(a,b,color); return; }
    const float dx=b.x-a.x, dy=b.y-a.y;
    const float len=sqrtf(dx*dx+dy*dy);
    if (len<0.001f) return;
    const float ox=-dy/len*width*0.5f, oy=dx/len*width*0.5f;
    Vertex v[4];
    SetVertex(Vec2(a.x+ox,a.y+oy),color,v[0]);
    SetVertex(Vec2(b.x+ox,b.y+oy),color,v[1]);
    SetVertex(Vec2(a.x-ox,a.y-oy),color,v[2]);
    SetVertex(Vec2(b.x-ox,b.y-oy),color,v[3]);
    device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,v,sizeof(Vertex));
}

void Renderer::Circle(const Vec2& c,float radius,D3DCOLOR color) {
    const int segments=16;
    for (int i=0;i<segments;++i) {
        const float a=(float)i*6.2831853f/(float)segments;
        const float b=(float)(i+1)*6.2831853f/(float)segments;
        DrawLine(Vec2(c.x+cosf(a)*radius,c.y+sinf(a)*radius),
                 Vec2(c.x+cosf(b)*radius,c.y+sinf(b)*radius),color);
    }
}

void Renderer::Rect(float x,float y,float w,float h,D3DCOLOR color) {
    if (!device) return;
    Vertex v[4];
    SetVertex(Vec2(x,y),color,v[0]);
    SetVertex(Vec2(x+w,y),color,v[1]);
    SetVertex(Vec2(x,y+h),color,v[2]);
    SetVertex(Vec2(x+w,y+h),color,v[3]);
    device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,v,sizeof(Vertex));
}

static void Glyph(char ch,unsigned char out[5]) {
    static const unsigned char blank[5]={0,0,0,0,0};
    static const unsigned char letters[36][5]={
      {14,17,17,31,17},{30,17,30,17,30},{14,17,16,17,14},{30,17,17,17,30},
      {31,16,30,16,31},{31,16,30,16,16},{14,17,23,17,15},{17,17,31,17,17},
      {14,4,4,4,14},{7,2,2,18,12},{17,18,28,18,17},{16,16,16,16,31},
      {17,27,21,17,17},{17,25,21,19,17},{14,17,17,17,14},{30,17,30,16,16},
      {14,17,21,18,13},{30,17,30,18,17},{15,16,14,1,30},{31,4,4,4,4},
      {17,17,17,17,14},{17,17,17,10,4},{17,17,21,27,17},{17,10,4,10,17},
      {17,10,4,4,4},{31,2,4,8,31},
      {14,17,19,21,14},{4,12,4,4,14},{14,17,2,8,31},{30,1,6,1,30},
      {2,6,10,31,2},{31,16,30,1,30},{14,16,30,17,14},
      {31,1,2,4,4},{14,17,14,17,14},{14,17,15,1,14}
    };
    int index=-1;
    if (ch>='A' && ch<='Z') index=ch-'A';
    else if (ch>='0' && ch<='9') index=26+ch-'0';
    if (index<0) { for(int i=0;i<5;++i) out[i]=blank[i]; return; }
    for(int i=0;i<5;++i) out[i]=letters[index][i];
}

void Renderer::Text(float x,float y,const char* value,D3DCOLOR color,float scale) {
    if (!value) return;
    float cursor=x;
    while (*value) {
        char ch=*value++;
        if (ch>='a' && ch<='z') ch=(char)(ch-'a'+'A');
        if (ch==' ') { cursor+=6.0f*scale; continue; }
        unsigned char rows[5]; Glyph(ch,rows);
        for(int row=0;row<5;++row)
            for(int col=0;col<5;++col)
                if (rows[row] & (1<<(4-col)))
                    Rect(cursor+col*scale,y+row*scale,scale,scale,color);
        cursor+=6.0f*scale;
    }
}
