#include "Renderer.h"
#include <math.h>

// Numeric fallbacks for Xbox D3D headers that omit the desktop FVF/state names.
#ifndef D3DRS_LIGHTING
#define D3DRS_LIGHTING ((D3DRENDERSTATETYPE)137)
#endif
#ifndef D3DFVF_XYZRHW
#define D3DFVF_XYZRHW 0x004
#endif
#ifndef D3DFVF_DIFFUSE
#define D3DFVF_DIFFUSE 0x040
#endif

#define SCREEN_W 800.0f
#define SCREEN_H 480.0f

Renderer::Renderer() : device(NULL), d3d(NULL) {}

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
    if (FAILED(d3d->CreateDevice(0,D3DDEVTYPE_HAL,NULL,D3DCREATE_HARDWARE_VERTEXPROCESSING,&pp,&device))) {
        d3d->Release(); d3d=NULL; return false;
    }
    device->SetRenderState(D3DRS_LIGHTING,FALSE);
    device->SetRenderState(D3DRS_ZENABLE,FALSE);
    device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
    device->SetVertexShader(NULL);
    device->SetPixelShader(NULL);
    return true;
}

void Renderer::Shutdown() {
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

void Renderer::DrawLine(const Vec2& a, const Vec2& b, D3DCOLOR color) {
    if (!device) return;
    Vertex v[2]={{a.x,a.y,0.0f,1.0f,color},{b.x,b.y,0.0f,1.0f,color}};
    device->SetVertexShader(NULL);
    device->SetPixelShader(NULL);
    device->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
    device->DrawPrimitiveUP(D3DPT_LINELIST,1,v,sizeof(Vertex));
}

void Renderer::Line(const Vec2& a, const Vec2& b, D3DCOLOR color, float width) {
    if (!device) return;
    if (width<=1.0f) { DrawLine(a,b,color); return; }
    const float dx=b.x-a.x, dy=b.y-a.y;
    const float len=sqrtf(dx*dx+dy*dy);
    if (len<0.001f) return;
    const float ox=-dy/len*width*0.5f, oy=dx/len*width*0.5f;
    Vertex v[4]={
        {a.x+ox,a.y+oy,0,1,color},{b.x+ox,b.y+oy,0,1,color},
        {a.x-ox,a.y-oy,0,1,color},{b.x-ox,b.y-oy,0,1,color}
    };
    device->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
    device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,v,sizeof(Vertex));
}

void Renderer::Circle(const Vec2& c, float radius, D3DCOLOR color) {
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
    Vertex v[4]={{x,y,0,1,color},{x+w,y,0,1,color},{x,y+h,0,1,color},{x+w,y+h,0,1,color}};
    device->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
    device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,v,sizeof(Vertex));
}

static void Glyph(char ch, unsigned char out[5]) {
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
