#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/d3d1x/d3d1x_shaderdescs.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_shader.h"
#include "scaleform/render/render_vertex.h"

namespace Scaleform { namespace Render { class HAL; class ProfileViews; class Texture; struct ImageFillMode; struct VertexFormat; }}
namespace Scaleform { namespace Render { namespace D3D1x { class HAL; class ShaderInterface; class Texture; struct FragShader; struct FragShaderDesc; struct ShaderPair; struct Uniform; struct VertexShader; struct VertexShaderDesc; }}}

namespace Scaleform {

namespace Render {

namespace D3D1x {

struct VertexShader {
    VertexShader() : pDesc(0) { pProg = 0; }
    ~VertexShader() { Shutdown(); }
    bool Init(ID3D11Device *, const Scaleform::Render::D3D1x::VertexShaderDesc *);
    void Shutdown();
    const Scaleform::Render::D3D1x::VertexShaderDesc * pDesc;  // 0x0
    Scaleform::Ptr<ID3D11VertexShader> pProg;  // 0x8
    int UniformOffset[25];  // 0x10
};

struct FragShader {
    FragShader() {
        pProg = 0;
        Offset = 0;
    }
    ~FragShader() { Shutdown(); }
    bool Init(ID3D11Device *, const Scaleform::Render::D3D1x::FragShaderDesc *);
    void Shutdown();
    const Scaleform::Render::D3D1x::FragShaderDesc * pDesc;  // 0x0
    Scaleform::Ptr<ID3D11PixelShader> pProg;  // 0x8
    unsigned __int64 Offset;  // 0x10
    int UniformOffset[25];  // 0x18
};

struct ShaderPair {
    ShaderPair() : pVS(0), pVDesc(0), pFS(0), pFDesc(0), pVFormat(0) {}
    const Scaleform::Render::D3D1x::ShaderPair * operator->() const { return this; }
    operator bool() const { return pVS && pFS && pVS->pProg && pFS->pProg && pVFormat; }
    const Scaleform::Render::D3D1x::VertexShader * pVS;  // 0x0
    const Scaleform::Render::D3D1x::VertexShaderDesc * pVDesc;  // 0x8
    const Scaleform::Render::D3D1x::FragShader * pFS;  // 0x10
    const Scaleform::Render::D3D1x::FragShaderDesc * pFDesc;  // 0x18
    const Scaleform::Render::VertexFormat * pVFormat;  // 0x20
};

class SysVertexFormat : public Scaleform::Render::SystemVertexFormat {
public:
    SysVertexFormat(ID3D11Device *, const Scaleform::Render::VertexFormat *, const Scaleform::Render::D3D1x::VertexShaderDesc *);
    static const unsigned int MaxVertexElements;
    Scaleform::Ptr<ID3D11InputLayout> pVDecl;  // 0x10
    D3D11_INPUT_ELEMENT_DESC VertexElements[8];  // 0x18
    unsigned int VertexElementCount;  // 0x118
};

class ShaderInterface : public Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderPair> {
public:
    typedef const Scaleform::Render::D3D1x::ShaderPair Shader;
private:
    Scaleform::Render::D3D1x::HAL * GetHAL() const;
public:
    ShaderInterface(Render::HAL *phal) : pHal((HAL *)phal), pLastVS(0), pLastFS(0), pLastDecl(0) { }
    void BeginScene();
    const Scaleform::Render::D3D1x::ShaderPair & GetCurrentShaders() const { return CurShaders; }
    bool SetStaticShader(Scaleform::Render::D3D1x::ShaderDesc::ShaderType, const Scaleform::Render::VertexFormat *);
    void SetTexture(const Scaleform::Render::D3D1x::ShaderPair, unsigned int, Scaleform::Render::Texture *, Scaleform::Render::ImageFillMode, unsigned int);
    void Finish(unsigned int);
private:
    Scaleform::Render::D3D1x::HAL * pHal;  // 0x1148
    Scaleform::Render::D3D1x::ShaderPair CurShaders;  // 0x1150
    ID3D11VertexShader * pLastVS;  // 0x1178
    ID3D11PixelShader * pLastFS;  // 0x1180
    ID3D11InputLayout * pLastDecl;  // 0x1188
};

class ShaderManager : public Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture> {
public:
    typedef Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture> Base;
    typedef Scaleform::Render::D3D1x::Uniform UniformType;
    ShaderManager(Scaleform::Render::ProfileViews *);
    void MapVertexFormat(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **, const Scaleform::Render::VertexFormat **);
    bool HasInstancingSupport() const;
    bool Initialize(Scaleform::Render::D3D1x::HAL *);
    void Reset();
    void BeginScene();
    void EndScene();
    virtual Scaleform::Render::D3D1x::ShaderDesc::ShaderVersion GetShaderVersion() const { return ShaderModel; }
    static unsigned int GetDrawableImageFlags() { return 0; }
private:
    Scaleform::Render::D3D1x::FragShader StaticFShaders[1287];  // 0x38
    Scaleform::Render::D3D1x::VertexShader StaticVShaders[507];  // 0x283b8
    Scaleform::Ptr<ID3D11Device> pDevice;  // 0x37160
    Scaleform::Render::D3D1x::ShaderDesc::ShaderVersion ShaderModel;  // 0x37168
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
