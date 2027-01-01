#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include <string.h>

// @f4 0x14214b950
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::DrawableCopyback   render_shaderhal.h:1047
namespace f4m_14214b960 {
struct ID3D11InputLayout;
struct ID3D11VertexShader;
struct ID3D11PixelShader;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;

namespace Scaleform
{
// src: Reasoned names for the heap interface and tagged string storage.
class MemoryHeap
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* allocation);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    String(const char* text);
    String(const String& other);
    void Release()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(TaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

private:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
    };

    uintptr_t TaggedData;
};

namespace Render
{
class Texture;
struct VertexFormat;

// src: PC_PDB_2019 0x14214b960
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4]; // src: Reasoned name for the row-major coefficients.
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

// src: Reasoned names for the default image sampler mode.
struct ImageFillMode
{
    ImageFillMode() : Mode(0) {}
    ImageFillMode(const ImageFillMode& other) : Mode(other.Mode) {}

    unsigned char Mode;
};

enum EventType
{
    Event_DrawableCopyback = 22 // src: "HAL::DrawableCopyback"
};

class RenderEvent
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void Begin(String label); // src: Reasoned from the scoped render event.
    virtual void End(); // src: Reasoned from the scoped render event.
};

class ScopedRenderEvent
{
public:
    ScopedRenderEvent(RenderEvent& event, String label) : Event(event)
    {
        Event.Begin(label);
        label.Release();
    }

    void End()
    {
        Event.End();
    }

private:
    RenderEvent& Event;
};

namespace D3D1x
{
struct Uniform;
struct VertexShaderDesc;
struct ShaderDesc
{
    enum ShaderType
    {
        ST_Copyback = 3 // src: Reasoned from the copyback shader selection.
    };
};
class VertexShader;
class PixelShader;
class HAL;

// src: Reasoned names for the shader and input layout bindings.
struct ShaderPair
{
    const VertexShaderDesc* VertexDesc;
    const ShaderDesc* PixelDesc;
    VertexShader* Vertex;
    PixelShader* Pixel;
    ID3D11InputLayout* Layout;
};

class ShaderManager
{
    // src: PC_PDB_2019 0x14214b960. The shader manager occupies this subobject.
    std::aligned_storage<225648, 8>::type ManagerState;
};
}

// src: PC_PDB_2019 0x142152070
template <class UniformType, class ShaderPairType>
class ShaderInterfaceBase
{
public:
    void SetUniform(const ShaderPairType& shaders, unsigned index, const float* values,
                    unsigned count, unsigned batch, unsigned arrayOffset);

protected:
    // src: Reasoned names for the constant and resource state used by the shader interface.
    float UniformData[1024];
    bool UniformSet[256];
    struct ShaderBindings
    {
        ID3D11VertexShader* VertexShader;
        ID3D11PixelShader* PixelShader;
        ID3D11InputLayout* InputLayout;
    };
    ShaderBindings AppliedShaders;
    bool HasAppliedShaders;
    ID3D11ShaderResourceView* AppliedTextures[4];
    bool PrimitiveOpen;
};

namespace D3D1x
{
// src: PC_PDB_2019 0x14233c6a0
class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
{
public:
    bool SetStaticShader(ShaderDesc::ShaderType type, const VertexFormat* format);
    void SetTexture(ShaderPair shaders, unsigned index, Texture* texture,
                    ImageFillMode fillMode, unsigned stage);
    void Finish(unsigned meshCount);

    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;

        PrimitiveOpen = true;
        memset(&AppliedShaders, 0, sizeof(AppliedShaders));
        HasAppliedShaders = false;
        memset(AppliedTextures, 0, sizeof(AppliedTextures));
    }

    const ShaderPair& GetCurrentShaders() const { return CurrentShaders; }

private:
    HAL* RenderHAL;
    ShaderPair CurrentShaders;
    ID3D11SamplerState* AppliedSamplers[3];
};
}

// src: PC_PDB_2019 0x142332fd0
class HAL
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual RenderEvent& GetEvent(EventType event);
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual void ReservedSlot65();
    virtual void ReservedSlot66();
    virtual void ReservedSlot67();
    virtual void ReservedSlot68();
    virtual void ReservedSlot69();
    virtual void ReservedSlot70();
    virtual void ReservedSlot71();
    virtual void ReservedSlot72();
    virtual void ReservedSlot73();
    virtual void ReservedSlot74();
    virtual void drawScreenQuad(); // src: PC_PDB_2019 0x142154900

private:
    // src: PC_PDB_2019 0x14214b960. The base subobject ends at Shader.
    std::aligned_storage<808, 8>::type RenderState;
};

// src: PC_PDB_2019 0x14214b960
template <class Manager, class Interface>
class ShaderHAL : public HAL
{
public:
    virtual void DrawableCopyback(Texture* source, const Matrix2x4<float>& mvpOriginal,
                                  const Matrix2x4<float>& texgen, unsigned int flagMask);

private:
    const D3D1x::ShaderPair Shader;
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

enum CopybackUniform
{
    Uniform_MVP = 12,     // src: Reasoned from the transformed quad.
    Uniform_Texture = 19, // src: Reasoned from the source texture binding.
    Uniform_Texgen = 20   // src: Reasoned from the texture coordinate matrix.
};

// src: PC_PDB_2019 0x14214b960
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableCopyback(
    Texture* source, const Matrix2x4<float>& mvpOriginal, const Matrix2x4<float>& texgen,
    unsigned int)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableCopyback), String("HAL::DrawableCopyback"));

    D3D1x::ShaderInterface& shaderData = ShaderData;
    shaderData.SetStaticShader(D3D1x::ShaderDesc::ST_Copyback, MappedXY16iAlphaTexture[1]);
    shaderData.BeginPrimitive();

    Matrix2x4Data<float> mvp = {{
        { mvpOriginal.M[0][0], mvpOriginal.M[0][1], mvpOriginal.M[0][2], mvpOriginal.M[0][3] },
        { mvpOriginal.M[1][0], mvpOriginal.M[1][1], mvpOriginal.M[1][2], mvpOriginal.M[1][3] }
    }};
    shaderData.SetUniform(shaderData.GetCurrentShaders(), Uniform_MVP, mvp.M[0], 8, 0, 0);
    shaderData.SetUniform(shaderData.GetCurrentShaders(), Uniform_Texgen, texgen.M[0], 8, 0, 0);
    shaderData.SetTexture(shaderData.GetCurrentShaders(), Uniform_Texture, source, ImageFillMode(), 0);
    shaderData.Finish(1);
    drawScreenQuad();
    event.End();
}
}
}
}   // namespace f4m_14214b960

