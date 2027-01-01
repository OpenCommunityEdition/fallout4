#include "f4_common.h"


// @f4 0x142149540
// Scaleform::Render::operator*   render_matrix2x4.h:321
namespace f4m_142149550 {
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4Data { public: T M[2][4]; };
template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0]; M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2]; M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0]; M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2]; M[1][3] = other.M[1][3];
    }

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        const Matrix2x4 old(*this);
        M[0][0] = old.M[0][0] * m.M[0][0] + old.M[0][1] * m.M[1][0];
        M[1][0] = old.M[1][0] * m.M[0][0] + old.M[1][1] * m.M[1][0];
        M[0][1] = old.M[0][0] * m.M[0][1] + old.M[0][1] * m.M[1][1];
        M[1][1] = old.M[1][0] * m.M[0][1] + old.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] += old.M[0][0] * m.M[0][3] + old.M[0][1] * m.M[1][3];
        M[1][3] += old.M[1][0] * m.M[0][3] + old.M[1][1] * m.M[1][3];
        return *this;
    }
};

// src: PC_PDB_2019 0x142149550
const Matrix2x4<float> operator*(const Matrix2x4<float>& m1, const Matrix2x4<float>& m2)
{
    return Matrix2x4<float>(m1).Prepend(m2);
}
}}
}   // namespace f4m_142149550

// @f4 0x142152f80
// Scaleform::Render::D3D1x::HAL::createBlendStates   d3d1x_hal.cpp:467
#pragma push_macro("FAILED")
namespace f4m_142152f90 {
// src: Scaleform GFx 4.3.28, Src/Render/D3D1x/D3D1x_HAL.cpp, HAL::createBlendStates (D3D11 instantiation)
// src: PC_PDB_2019 0x142152f90

extern "C" void* memset(void*, int, size_t);

struct D3D11_RENDER_TARGET_BLEND_DESC
{
    int           BlendEnable;
    unsigned      SrcBlend;
    unsigned      DestBlend;
    unsigned      BlendOp;
    unsigned      SrcBlendAlpha;
    unsigned      DestBlendAlpha;
    unsigned      BlendOpAlpha;
    unsigned char RenderTargetWriteMask;
};

struct D3D11_BLEND_DESC
{
    int AlphaToCoverageEnable;
    int IndependentBlendEnable;
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];
};

class ID3D11BlendState;

class ID3D11Device
{
public:
    virtual long QueryInterface();
    virtual long AddRef();
    virtual long Release();
    virtual long s3();
    virtual long s4();
    virtual long s5();
    virtual long s6();
    virtual long s7();
    virtual long s8();
    virtual long s9();
    virtual long s10();
    virtual long s11();
    virtual long s12();
    virtual long s13();
    virtual long s14();
    virtual long s15();
    virtual long s16();
    virtual long s17();
    virtual long s18();
    virtual long s19();
    virtual long CreateBlendState(const D3D11_BLEND_DESC* pBlendStateDesc, ID3D11BlendState** ppBlendState);
};

#define FAILED(hr) (((long)(hr)) < 0)

namespace Scaleform { namespace Render {

enum { Blend_Count = 20, BlendTypeCount = 41 };

struct BlendModeDescriptor
{
    int Operator;
    int SourceColor;
    int DestColor;
    int AlphaOperator;
    int SourceAlpha;
    int DestAlpha;
};

extern const BlendModeDescriptor Render_HAL_BlendModeTable[Blend_Count];
extern const unsigned BlendOps[4];
extern const unsigned BlendFactors[6];

namespace D3D1x {

class HAL
{
public:
    bool createBlendStates();
private:
    char pad0[0x38688];
    ID3D11Device* pDevice;
    char pad1[0x389c8 - 0x38690];
    ID3D11BlendState* BlendStates[BlendTypeCount];
};

bool HAL::createBlendStates()
{
    memset(BlendStates, 0, sizeof BlendStates);
    for (unsigned i = 0; i < BlendTypeCount; ++i)
    {
        D3D11_BLEND_DESC desc;

        memset(&desc, 0, sizeof desc);
        unsigned mode = i;
        bool sourceAc = false;

        D3D11_RENDER_TARGET_BLEND_DESC& rt0 = desc.RenderTarget[0];

        if (i >= Blend_Count * 2)
        {
            rt0.BlendEnable = 0;
            rt0.RenderTargetWriteMask = 0;
        }
        else
        {
            rt0.BlendEnable = 1;
            rt0.RenderTargetWriteMask = 0xf;

            if (i >= Blend_Count)
            {
                mode -= Blend_Count;
                sourceAc = true;
            }
        }
        mode %= Blend_Count;

        rt0.BlendOp        = BlendOps[Render_HAL_BlendModeTable[mode].Operator];
        rt0.SrcBlend       = BlendFactors[Render_HAL_BlendModeTable[mode].SourceColor];
        rt0.DestBlend      = BlendFactors[Render_HAL_BlendModeTable[mode].DestColor];
        rt0.BlendOpAlpha   = BlendOps[Render_HAL_BlendModeTable[mode].AlphaOperator];
        rt0.SrcBlendAlpha  = BlendFactors[Render_HAL_BlendModeTable[mode].SourceAlpha];
        rt0.DestBlendAlpha = BlendFactors[Render_HAL_BlendModeTable[mode].DestAlpha];

        if (sourceAc && rt0.SrcBlend == 5)
            rt0.SrcBlend = 2;

        if (FAILED(pDevice->CreateBlendState(&desc, &BlendStates[i])))
            return false;
    }
    return true;
}

}}}
}   // namespace f4m_142152f90
#pragma pop_macro("FAILED")
