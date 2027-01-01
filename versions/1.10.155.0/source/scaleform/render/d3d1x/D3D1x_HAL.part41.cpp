#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <string.h>

// @f4 0x14214b6e0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::DrawableCompare   render_shaderhal.h:979
namespace f4m_14214b6f0 {
// ---------------------------------------------------------------------------
// Engine types this function touches (stand-ins for the Scaleform headers that
// are not part of the shared set).
// ---------------------------------------------------------------------------

namespace Scaleform
{

// The global heap pointer: pGlobalHeap->Free releases a string buffer.
class MemoryHeap
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void Free(void* pValue);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" long _InterlockedDecrement(long volatile* pAddend);

// A reference-counted text string: the pointer carries two low flag bits and the
// buffer it leads to keeps its use count 8 bytes in.
class String
{
public:
    String(const char* pszText);
    String(const String& src);
    ~String();

private:
    struct Buffer
    {
        char pad00[8];
        long RefCount;                 // 08
    };

    const char* pData;                 // 00
};

inline String::~String()
{
    Buffer* pBuffer = (Buffer*)((uintptr_t)pData & ~(uintptr_t)3);
    if (_InterlockedDecrement(&pBuffer->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(pBuffer);
}

} // namespace Scaleform


namespace Scaleform
{
namespace Render
{

// The rendering events the GPU capture tools bracket.
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};

class RenderEvent
{
public:
    virtual ~RenderEvent() { }
    virtual bool GetListenerStatus() const { return 0; }
    virtual void Begin(String eventName) { (void)eventName; }
    virtual void End() { }
};

// Helper class for scoped GPU events: brackets a range with Begin and End.
class ScopedRenderEvent
{
public:
    ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
    {
        if (trigger)
            EventObj.Begin(eventName);
    }
    ~ScopedRenderEvent()
    {
        EventObj.End();
    }

    ScopedRenderEvent& operator=(const ScopedRenderEvent&) { return *this; }

private:
    RenderEvent& EventObj;
};

class Texture;
struct VertexFormat;

template<class T>
class Matrix2x4
{
public:
    T m[8];
};

template<class T>
class Size
{
public:
    Size() {}
    Size(T width, T height) : Width(width), Height(height) {}
    Size(const Size& src) : Width(src.Width), Height(src.Height) {}

    T Width;
    T Height;
};

template<class T>
class Rect
{
public:
    T x1, y1, x2, y2;

    T Width() const  { return x2 - x1; }
    T Height() const { return y2 - y1; }
};

typedef Size<int> ImageSize;

class RenderTarget
{
public:
    char pad00[0x30];
    Rect<int> ViewRect;                // 30

    ImageSize GetSize() const
    {
        ImageSize sz;
        sz.Width = ViewRect.Width();
        sz.Height = ViewRect.Height();
        return sz;
    }
};

// One entry of the render target stack, 0x310 bytes each.
class RenderTargetEntry
{
public:
    RenderTarget* pRenderTarget;       // 00
    char pad08[0x308];
};

// The stack itself: the storage and its element count.
template<class T>
class ArrayLH
{
public:
    T& Back() { return pData[Size - 1]; }

    T* pData;                          // 00
    uintptr_t Size;                    // 08
};

class PrimitiveBatch
{
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_DrawableCount = DP_Instanced + 1
    };
};

// HAL's virtual interface: this function reaches the render event lookup at
// 0x1e0 and the screen quad draw at 0x258.
class HAL
{
public:
    virtual void vf000(); virtual void vf001(); virtual void vf002(); virtual void vf003();
    virtual void vf004(); virtual void vf005(); virtual void vf006(); virtual void vf007();
    virtual void vf008(); virtual void vf009(); virtual void vf010(); virtual void vf011();
    virtual void vf012(); virtual void vf013(); virtual void vf014(); virtual void vf015();
    virtual void vf016(); virtual void vf017(); virtual void vf018(); virtual void vf019();
    virtual void vf020(); virtual void vf021(); virtual void vf022(); virtual void vf023();
    virtual void vf024(); virtual void vf025(); virtual void vf026(); virtual void vf027();
    virtual void vf028(); virtual void vf029(); virtual void vf030(); virtual void vf031();
    virtual void vf032(); virtual void vf033(); virtual void vf034(); virtual void vf035();
    virtual void vf036(); virtual void vf037(); virtual void vf038(); virtual void vf039();
    virtual void vf040(); virtual void vf041(); virtual void vf042(); virtual void vf043();
    virtual void vf044(); virtual void vf045(); virtual void vf046(); virtual void vf047();
    virtual void vf048(); virtual void vf049(); virtual void vf050(); virtual void vf051();
    virtual void vf052(); virtual void vf053(); virtual void vf054(); virtual void vf055();
    virtual void vf056(); virtual void vf057(); virtual void vf058(); virtual void vf059();
    virtual RenderEvent& GetEvent(EventType eventType);          // 1e0
    virtual void vf061(); virtual void vf062(); virtual void vf063(); virtual void vf064();
    virtual void vf065(); virtual void vf066(); virtual void vf067(); virtual void vf068();
    virtual void vf069(); virtual void vf070(); virtual void vf071(); virtual void vf072();
    virtual void vf073(); virtual void vf074();
    virtual void drawScreenQuad();                              // 258
};

namespace D3D1x
{
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;
class ShaderInterface;
}

template<class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
class StaticShaderManager
{
public:
    bool SetDrawableCompare(Texture** ptex, const Matrix2x4<float>* texgen, Size<int> size,
                            const VertexFormat* pVertexFormat, D3D1x::ShaderInterface* pShaderInterface,
                            unsigned flags);
};

namespace D3D1x
{

class ShaderInterface
{
public:
    char unk000[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
{
public:
    static unsigned GetDrawableImageFlags() { return 0; }

    char unk000[0x37170];
};

} // namespace D3D1x

template<class ShaderManagerType, class ShaderInterfaceType>
class ShaderHAL : public HAL
{
public:
    char unk008[0x270];                                                    // 008
    ArrayLH<RenderTargetEntry> RenderTargetStack;                          // 278
    char unk288[0xD0];                                                     // 288
    ShaderManagerType SManager;                                            // 358
    ShaderInterfaceType ShaderData;                                        // 374C8
    VertexFormat* MappedXY16iAlphaTexture[PrimitiveBatch::DP_DrawableCount];  // 38658
    VertexFormat* MappedXY16iAlphaSolid[PrimitiveBatch::DP_DrawableCount];    // 38670

    virtual void DrawableCompare(Texture** tex, const Matrix2x4<float>* texgen);
};

// src: PC_PDB_2019 0x14214b6f0
// Performs a DrawableImage compare on the GPU: brackets it as a render event,
// hands the textures, their generation matrices and the render target extent to
// the shader manager, and draws the screen quad.
template<class ShaderManagerType, class ShaderInterfaceType>
void ShaderHAL<ShaderManagerType, ShaderInterfaceType>::DrawableCompare(Texture** tex, const Matrix2x4<float>* texgen)
{
    ScopedRenderEvent GPUEvent(GetEvent(Event_DICompare), "HAL::DrawableCompare");
    SManager.SetDrawableCompare(tex, texgen, RenderTargetStack.Back().pRenderTarget->GetSize(),
        MappedXY16iAlphaTexture[PrimitiveBatch::DP_Batch], &ShaderData, ShaderManagerType::GetDrawableImageFlags());
    drawScreenQuad();
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214b6f0
