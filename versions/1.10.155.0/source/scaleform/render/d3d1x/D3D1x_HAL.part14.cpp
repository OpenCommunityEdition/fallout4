#include "f4_common.h"


// @f4 0x142147420
// Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::~ArrayDataBase<Scaleform::Rende   sf_array.h:94
namespace f4m_142147430 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* ptr);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
class RefCountVImplStandIn {
public:
    void Scaleform_RefCountImpl_Release();   // RefCountVImpl::Release
};
class VirtualRefObject {
public:
    virtual ~VirtualRefObject();
    virtual void AddRef();
    virtual void Release();
};
template <class C> class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <> class Ptr<RefCountVImplStandIn> {
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    RefCountVImplStandIn* pObject;
};
namespace Render { namespace HAL {
struct BlendStackEntry {
    Ptr<RefCountVImplStandIn> pPrimitive;   // 00
    Ptr<VirtualRefObject> pRenderTarget;    // 08
    Ptr<VirtualRefObject> pLayerTarget;     // 10
    uint64_t unk18;
};
}}
template <class T, int SID>
struct AllocatorLH {
    static void DestructArray(T* pobj, size_t count) {
        T* p = pobj + count - 1;
        for (; count; --count) {
            p->~T();
            --p;
        }
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
template <int A, int B, int C>
struct ArrayConstPolicy {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef Render::HAL::BlendStackEntry BlendEntry;

// src: PC_PDB_2019 0x142147430
template <>
ArrayDataBase<BlendEntry, AllocatorLH<BlendEntry, 2>, ArrayConstPolicy<0, 8, 1> >::~ArrayDataBase() {
    AllocatorLH<BlendEntry, 2>::DestructArray(Data, Size);
    AllocatorLH<BlendEntry, 2>::Free(Data);
}
}   // namespace f4m_142147430

// @f4 0x142148200
// Scaleform::Render::HAL::RenderTargetEntry::~RenderTargetEntry
namespace f4m_142148210 {
extern "C" void Scaleform_RefCountImplCore_dtor(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    ~RefCountImplCore() { Scaleform_RefCountImplCore_dtor(this); }

protected:
    void* vftable;
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

class RefCountVImpl {
public:
    void AddRef();
    void Release();

protected:
    void* vftable;
    volatile int RefCount;
};

template <class Base, int Stat> class RefCountBaseStatImpl : public Base {};
template <class T, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {};
template <class T, int Stat> class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> {};

template <class T> class Ptr {
public:
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

protected:
    T* pObject;
};

namespace Render {
class HAL;
class RenderBufferManager;

enum { Stat_Default_Mem = 2, StatRender_Mem = 65 };
enum RenderBufferType : int;
enum StereoDisplay : int;

template <class T> struct Rect {
    T x1, y1, x2, y2;
};

template <class T> struct Size {
    T Width, Height;
};

class Viewport {
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
};

class RenderBuffer {
    class RenderTargetData;

public:
    virtual ~RenderBuffer();
    virtual void AddRef();
    virtual void Release();

private:
    volatile int RefCount;
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    Size<unsigned> BufferSize;
};

class RenderTarget : public RenderBuffer {
    Rect<int> ViewRect;
};

struct StereoParams {
    float DisplayWidthCm;
    float DisplayDiagInches;
    float Distortion;
    float EyeSeparationCm;
};

template <class T> class Matrix2x4 {
    __declspec(align(16)) T M[2][4];
};

template <class T> class Matrix3x4 {
    __declspec(align(16)) T M[3][4];
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];
};

typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

class StereoImplBase : public RefCountBaseV<StereoImplBase, Stat_Default_Mem> {
protected:
    StereoParams S3DParams;
};

class MatrixState : public RefCountBase<MatrixState, StatRender_Mem> {
public:
    Matrix2F View2D;
    Matrix3F View3D;
    Matrix4F Proj3D;
    mutable Matrix4F Proj3DLeft, Proj3DRight;
    Matrix2F User, User3D, Orient2D;
    Matrix4F Orient3D;
    Rect<int> ViewRectOriginal;
    mutable Rect<int> ViewRect;
    mutable Matrix2F UserView;
    mutable Matrix4F UVPO, ViewRectCompensated3D;
    mutable bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;

protected:
    Matrix2F FullViewportMVP;
};

class HAL {
public:
    struct RenderTargetEntry {
        ~RenderTargetEntry();

        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
        unsigned PushFlags;
        bool StencilChecked;
        bool StencilAvailable;
        bool MultiBitStencil;
        bool DepthBufferAvailable;
    };
};

// src: PC_PDB_2019 0x142148210
HAL::RenderTargetEntry::~RenderTargetEntry() {
    static_assert(offsetof(MatrixState, S3DImpl) == 0x288, "matrix stereo implementation layout");
    static_assert(offsetof(RenderTargetEntry, OldMatrixState) == 0x10, "render target matrix layout");
}
}
}
}   // namespace f4m_142148210

// @f4 0x142149740
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::`scalar deleting destructor'
namespace f4m_142149750 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace Scaleform { namespace Render {
class HAL {
public:
    virtual ~HAL();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
};
namespace D3D1x {
class ShaderManager { public: virtual ~ShaderManager(); uint64_t unk08; };
class ShaderInterface;
}
template <class SManager, class SInterface>
class __declspec(novtable) ShaderHAL : public HAL {
public:
    void* Render_ShaderHAL_scalar_deleting_destructor(unsigned int flags);   // scalar deleting destructor (unnamed)
    SManager SManager_;   // 358
};
}}

using namespace Scaleform::Render;
typedef ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface> D3DShaderHAL;

// unnamed scalar deleting destructor of ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>
template <>
void* D3DShaderHAL::Render_ShaderHAL_scalar_deleting_destructor(unsigned int flags) {
    this->D3DShaderHAL::~ShaderHAL();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_142149750

// @f4 0x142149c90
// Scaleform::Render::HAL::RenderTargetEntry::`scalar deleting destructor'
namespace f4m_142149ca0 {
void op_delete(void*);
void Scaleform_RefCountImplCore_dtor(void*);

namespace Scaleform {

// src: PC_PDB_2019 0x14210ec90
class RefCountVImpl
{
public:
    // src: PC_PDB_2019 0x14210ec90
    void Release();
};

}

struct RenderTarget_142149ca0
{
    virtual void Method00();
    virtual void Method08();
    virtual void Release();
};

struct TargetPointer_142149ca0
{
    RenderTarget_142149ca0* object;

    ~TargetPointer_142149ca0()
    {
        if (object)
            object->Release();
    }
};

struct SharedPointer_142149ca0
{
    Scaleform::RefCountVImpl* object;

    ~SharedPointer_142149ca0()
    {
        if (object)
            object->Release();
    }
};

struct MatrixData_142149ca0
{
    char pad000[0x288];

    ~MatrixData_142149ca0()
    {
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct MatrixState_142149ca0
{
    MatrixData_142149ca0 data;
    SharedPointer_142149ca0 shared;
    char pad290[0x30];
};

struct RenderTargetEntry_142149ca0
{
    TargetPointer_142149ca0 renderTarget;
    char pad008[8];
    MatrixState_142149ca0 oldMatrixState;
};

// src: PC_PDB_2019 0x142149ca0
RenderTargetEntry_142149ca0* HAL_RenderTargetEntry_scalar_deleting_destructor(RenderTargetEntry_142149ca0* entry, unsigned int flags)
{
    entry->~RenderTargetEntry_142149ca0();
    if (flags & 1)
        op_delete(entry);
    return entry;
}
}   // namespace f4m_142149ca0

// @f4 0x14214f5f0
// Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::ResizeNoConstruct   sf_array.h:176
namespace f4m_14214f600 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountVImpl
{
public:
    void Release() const;
};

extern "C" void Scaleform_RefCountImpl_Release(const RefCountVImpl* p);

class IFace
{
public:
    virtual void Method00() = 0;
    virtual void Method08() = 0;
    virtual void Method10() = 0;
};

class IFacePtr
{
public:
    ~IFacePtr()
    {
        if (m_ptr)
            m_ptr->Method10();
    }

private:
    IFace* m_ptr;
};

class RefCountPtr
{
public:
    ~RefCountPtr()
    {
        if (m_ptr)
            Scaleform_RefCountImpl_Release(m_ptr);
    }

private:
    RefCountVImpl* m_ptr;
};

namespace Render
{
namespace HAL
{
struct BlendStackEntry
{
    RefCountPtr m_field0;
    IFacePtr m_field8;
    IFacePtr m_field10;
    unsigned char m_pad[8];
};
}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + count * sizeof(T) - sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

template <int Min, int Grow, int Step>
struct ArrayConstPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x14214f600
template <>
void ArrayDataBase<Render::HAL::BlendStackEntry, AllocatorLH<Render::HAL::BlendStackEntry, 2>,
                   ArrayConstPolicy<0, 8, 1> >::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<Render::HAL::BlendStackEntry, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_14214f600
