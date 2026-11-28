#include "Renderer.h"
#include <math.h>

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
    Vertex v[4]={{x,y,0,1,color},{x+w,y,0,1,color},{x,y+h,0,1,color},{x+w,y+h,0,1,color}};
    device->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
    device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,v,sizeof(Vertex));
}
