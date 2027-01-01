#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <string.h>

// @f4 0x14214bba0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::DrawableCxform   render_shaderhal.h:970
namespace f4m_14214bbb0 {
namespace Scaleform {

class MemoryHeap {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;

public:
    virtual void Free(void* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
public:
    String(const char* text);
    String(const String& text);

    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

private:
    struct DataDesc {
        size_t Size;
        long RefCount;
    };

    uintptr_t HeapTaggedData;
};

namespace Render {

class Texture;
class Cxform;
struct VertexFormat;
template <class T> class Matrix2x4;
template <class T> class Matrix4x4;

template <class T> class Size {
public:
    Size() {}
    Size(const Size& size) : Width(size.Width), Height(size.Height) {}

    T Width;
    T Height;
};

struct RectI {
    int x1, y1, x2, y2;

    Size<int> GetSize() const
    {
        Size<int> size;
        size.Width = x2 - x1;
        size.Height = y2 - y1;
        return size;
    }
};

class RenderTarget {
    char unknownBufferState[0x30];

public:
    RectI ViewRect;
};

enum EventType { Event_DrawableCxform = 16, Event_DrawableMerge = 19 };

class RenderEvent {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;

public:
    virtual void Begin(String name) = 0;
    virtual void End() = 0;
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& event, String name) : Event(event) { Event.Begin(name); }
    ~ScopedRenderEvent() { Event.End(); }

private:
    RenderEvent& Event;
};

class HAL {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;

public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx) = 0;

private:
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;

public:
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix) = 0;

private:
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;

public:
    virtual RenderEvent& GetEvent(EventType type) = 0;

private:
    virtual void Reserved61() = 0;
    virtual void Reserved62() = 0;
    virtual void Reserved63() = 0;
    virtual void Reserved64() = 0;
    virtual void Reserved65() = 0;
    virtual void Reserved66() = 0;
    virtual void Reserved67() = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0;
    virtual void Reserved70() = 0;
    virtual void Reserved71() = 0;
    virtual void Reserved72() = 0;
    virtual void Reserved73() = 0;
    virtual void Reserved74() = 0;

protected:
    virtual void drawScreenQuad() = 0;

    struct RenderTargetEntry {
        RenderTarget* pRenderTarget;
        char unknownSavedState[0x308];
    };

    struct RenderTargetArray {
        RenderTargetEntry* Data;
        size_t Count;
        size_t Capacity;

        const RenderTargetEntry& Back() const { return Data[Count - 1]; }
    };

    char unknownHALState[0x270];
    RenderTargetArray RenderTargetStack;
    char remainingHALState[0xa0];
};

template <class Desc, class VertexDesc, class Uniform, class Interface, class BackendTexture>
class StaticShaderManager {
public:
    bool SetDrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size, const Cxform* cx,
                           const VertexFormat* format, Interface* shaderData, unsigned flags);
    bool SetDrawableMergeFill(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size,
                              const Matrix4x4<float>* matrix, const VertexFormat* format, Interface* shaderData,
                              unsigned flags);
};

namespace D3D1x {
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;

class ShaderInterface {
    char unknownShaderState[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture> {
    char unknownManagerState[0x37170];
};
}

template <class Manager, class Interface> class ShaderHAL : public HAL {
public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx);
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix);

private:
    char Shader[0x28];
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x14214bbb0
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableCxform(Texture** tex,
                                                                        const Matrix2x4<float>* texgen,
                                                                        const Cxform* cx)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableCxform), "HAL::DrawableCxform");
    SManager.SetDrawableCxform(tex, texgen, RenderTargetStack.Back().pRenderTarget->ViewRect.GetSize(), cx,
                               MappedXY16iAlphaTexture[1], &ShaderData, 0);
    drawScreenQuad();
}

}
}
}   // namespace f4m_14214bbb0

// @f4 0x14214bfb0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::DrawableMerge   render_shaderhal.h:988
namespace f4m_14214bfc0 {
namespace Scaleform {

class MemoryHeap {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;

public:
    virtual void Free(void* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
public:
    String(const char* text);
    String(const String& text);

    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

private:
    struct DataDesc {
        size_t Size;
        long RefCount;
    };

    uintptr_t HeapTaggedData;
};

namespace Render {

class Texture;
class Cxform;
struct VertexFormat;
template <class T> class Matrix2x4;
template <class T> class Matrix4x4;

template <class T> class Size {
public:
    Size() {}
    Size(const Size& size) : Width(size.Width), Height(size.Height) {}

    T Width;
    T Height;
};

struct RectI {
    int x1, y1, x2, y2;

    Size<int> GetSize() const
    {
        Size<int> size;
        size.Width = x2 - x1;
        size.Height = y2 - y1;
        return size;
    }
};

class RenderTarget {
    char unknownBufferState[0x30];

public:
    RectI ViewRect;
};

enum EventType { Event_DrawableCxform = 16, Event_DrawableMerge = 19 };

class RenderEvent {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;

public:
    virtual void Begin(String name) = 0;
    virtual void End() = 0;
};

class ScopedRenderEvent {
public:
    ScopedRenderEvent(RenderEvent& event, String name) : Event(event) { Event.Begin(name); }
    ~ScopedRenderEvent() { Event.End(); }

private:
    RenderEvent& Event;
};

class HAL {
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;

public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx) = 0;

private:
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;

public:
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix) = 0;

private:
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;

public:
    virtual RenderEvent& GetEvent(EventType type) = 0;

private:
    virtual void Reserved61() = 0;
    virtual void Reserved62() = 0;
    virtual void Reserved63() = 0;
    virtual void Reserved64() = 0;
    virtual void Reserved65() = 0;
    virtual void Reserved66() = 0;
    virtual void Reserved67() = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0;
    virtual void Reserved70() = 0;
    virtual void Reserved71() = 0;
    virtual void Reserved72() = 0;
    virtual void Reserved73() = 0;
    virtual void Reserved74() = 0;

protected:
    virtual void drawScreenQuad() = 0;

    struct RenderTargetEntry {
        RenderTarget* pRenderTarget;
        char unknownSavedState[0x308];
    };

    struct RenderTargetArray {
        RenderTargetEntry* Data;
        size_t Count;
        size_t Capacity;

        const RenderTargetEntry& Back() const { return Data[Count - 1]; }
    };

    char unknownHALState[0x270];
    RenderTargetArray RenderTargetStack;
    char remainingHALState[0xa0];
};

template <class Desc, class VertexDesc, class Uniform, class Interface, class BackendTexture>
class StaticShaderManager {
public:
    bool SetDrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size, const Cxform* cx,
                           const VertexFormat* format, Interface* shaderData, unsigned flags);
    bool SetDrawableMergeFill(Texture** tex, const Matrix2x4<float>* texgen, Size<int> size,
                              const Matrix4x4<float>* matrix, const VertexFormat* format, Interface* shaderData,
                              unsigned flags);
};

namespace D3D1x {
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class Texture;

class ShaderInterface {
    char unknownShaderState[0x1190];
};

class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture> {
    char unknownManagerState[0x37170];
};
}

template <class Manager, class Interface> class ShaderHAL : public HAL {
public:
    virtual void DrawableCxform(Texture** tex, const Matrix2x4<float>* texgen, const Cxform* cx);
    virtual void DrawableMerge(Texture** tex, const Matrix2x4<float>* texgen, const Matrix4x4<float>* matrix);

private:
    char Shader[0x28];
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x14214bfc0
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableMerge(Texture** tex,
                                                                        const Matrix2x4<float>* texgen,
                                                                        const Matrix4x4<float>* matrix)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableMerge), "HAL::DrawableMerge");
    SManager.SetDrawableMergeFill(tex, texgen, RenderTargetStack.Back().pRenderTarget->ViewRect.GetSize(), matrix,
                               MappedXY16iAlphaTexture[1], &ShaderData, 0);
    drawScreenQuad();
}

}
}
}   // namespace f4m_14214bfc0
