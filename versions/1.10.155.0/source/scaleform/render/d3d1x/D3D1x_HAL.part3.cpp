#include "f4_common.h"
#include <intrin.h>

// @f4 0x142147160
// Scaleform::Render::ScopedRenderEvent::ScopedRenderEvent   render_events.h:82
namespace f4m_142147170 {
namespace Scaleform {
class String
{
public:
    class DataDesc
    {
    public:
        char pad[8];
        volatile long RefCount;
    };
    DataDesc* pData;

    String(const String& other);
};
}

class ReleaseInterface
{
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Release(Scaleform::String::DataDesc* data) = 0;
};
extern ReleaseInterface* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

class RenderEventVtbl
{
public:
    void* slot0;
    void* slot1;
    void (*BeginEvent)(void* self, String name);
};

class RenderEvent
{
public:
    RenderEventVtbl* vptr;
};

class ScopedRenderEvent
{
public:
    RenderEvent& EventObj;

    ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142147170
Scaleform::Render::ScopedRenderEvent::ScopedRenderEvent(
    Scaleform::Render::RenderEvent& evt, Scaleform::String eventName, bool trigger)
    : EventObj(evt)
{
    if (trigger)
        EventObj.vptr->BeginEvent(&EventObj, eventName);

    Scaleform::String::DataDesc* data = (Scaleform::String::DataDesc*)
        ((uintptr_t)eventName.pData & ~(uintptr_t)3);
    if (_InterlockedDecrement(&data->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Release(data);
}
}   // namespace f4m_142147170

// @f4 0x142147950
// Scaleform::ListAllocLH<Scaleform::Render::Fence,127,2>::~ListAllocLH<Scaleform::Render::Fence,127,2>
namespace f4m_142147960 {
struct Object1478a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

struct Node1478a0 {
    uint8_t unk000[0x7f0];
    Node1478a0* next;          
};

extern Object1478a0* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocLH_dtor(Node1478a0** handle)
{
    Node1478a0* node = *handle;
    if (node == 0)
        return;

    do {
        Node1478a0* next = node->next;
        Scaleform_Memory_pGlobalHeap->unk60(node);
        node = next;
    } while (node != 0);
}
}   // namespace f4m_142147960

// @f4 0x142147990
// Scaleform::ListAllocLH<Scaleform::Render::FenceFrame,127,2>::~ListAllocLH<Scaleform::Render::FenceFrame,127,2>
namespace f4m_1421479a0 {
class SysAlloc {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr);
};

extern SysAlloc* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace Render { class FenceFrame; }

template <class T, int N> class AllocatorLH {};

// src: PDB
template <class T, int Count, int Align>
class ListAllocLH {
public:
    struct Page {
        char items[Count * 0x40];
        Page* next;
    };

    ~ListAllocLH();

    Page* pages;   // src: reasoned
};

template <class T, int Count, int Align>
ListAllocLH<T, Count, Align>::~ListAllocLH()
{
    Page* page = pages;
    while (page) {
        Page* next = page->next;
        Scaleform_Memory_pGlobalHeap->Free(page);
        page = next;
    }
}

template class ListAllocLH<Render::FenceFrame, 127, 2>;

}
}   // namespace f4m_1421479a0

// @f4 0x142147a10
// Scaleform::ListAllocLH_POD<Scaleform::Render::FenceImpl,127,2>::~ListAllocLH_POD<Scaleform::Render::FenceImpl,127,2>
namespace f4m_142147a20 {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern Interface* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocLH_POD_dtor(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        Interface* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace f4m_142147a20

// @f4 0x142147ec0
// Scaleform::Render::D3D1x::FragShader::~FragShader   d3d1x_shader.h:56
namespace f4m_142147ed0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void D3D1x_FragShader_Shutdown();

struct ID3D11PixelShader
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct FragShaderDesc;

struct FragShader
{
    const FragShaderDesc* pDesc;
    ID3D11PixelShader* pProg;
};

void D3D1x_FragShader_dtor(FragShader* const object)
{
    D3D1x_FragShader_Shutdown();
    ID3D11PixelShader* shader = object->pProg;
    if (shader != NULL)
        shader->unknown010();
}
}   // namespace f4m_142147ed0

// @f4 0x142147ef0
// Scaleform::Render::D3D1x::HAL::~HAL   d3d1x_hal.cpp:59
namespace f4m_142147f00 {
struct Interface_142147d80;

extern uint8_t DAT_142ebbf70;

void D3D1x_HAL_ShutdownHAL(void* self);
void Scaleform_RefCountImpl_Release(Interface_142147d80*);
void D3D1x_RenderSync_dtor(unsigned char*);
void D3D1x_MeshCache_dtor(void* p);
void D3D1x_ShaderManager_dtor(void* p);
void Render_HAL_dtor(void* self);

struct RefCounted_142147f00 {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

void D3D1x_HAL_dtor(uint8_t* self)
{
    *(void**)self = &DAT_142ebbf70;
    D3D1x_HAL_ShutdownHAL(self);

    void* p1 = *(void**)(self + 0x389b8);
    if (p1)
        Scaleform_RefCountImpl_Release(reinterpret_cast<Interface_142147d80*>(p1));

    D3D1x_RenderSync_dtor(reinterpret_cast<unsigned char*>(self + 0x388c8));
    D3D1x_MeshCache_dtor(self + 0x386a8);

    RefCounted_142147f00* p2 = *(RefCounted_142147f00**)(self + 0x386a0);
    if (p2)
        p2->Release();

    RefCounted_142147f00* p3 = *(RefCounted_142147f00**)(self + 0x38698);
    if (p3)
        p3->Release();

    D3D1x_ShaderManager_dtor(self + 0x358);
    Render_HAL_dtor(self);
}
}   // namespace f4m_142147f00

// @f4 0x142147f70
// Scaleform::Render::HAL::~HAL
namespace f4m_142147f80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
    void* m30;
    void* m38;
    uint8_t pad40[0x40];
    unsigned char m80;
    uint8_t pad81[0x1f];
    void* ma0;
    unsigned char ma8;
    uint8_t pada9[0x147];
    void* m1f0;
    uint8_t pad1f8[0x10];
    void* m208;
    uint8_t pad210[0x30];
    unsigned char m240;
    uint8_t pad241[0x17];
    unsigned char m258;
    uint8_t pad259[0x1f];
    void* m278;
    void* m280;
    uint8_t pad288[0x8];
    unsigned char m290;
    uint8_t pad291[0x1f];
    void* m2b0;
    uint8_t pad2b8[0x20];
    void* m2d8;
};

struct Object3
{
    uint8_t pad0[0x1fc0];
    void* m1fc0;
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142ebba80;
extern void* DAT_142ebbaf0;
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_ArrayDataBase_dtor_4(void*);
void* Scaleform_ArrayDataBase_dtor(void*);
void* Scaleform_ArrayDataBase_dtor_2(void*);
void* Scaleform_ConstructorMov_DestructArray(void*, void*);
void* Render_RenderQueue_dtor(void*);
void* Render_RenderQueueProcessor_dtor(void*);

void Render_HAL_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m2d8);
    if (apArg1->m2b0 != 0)
    {
        void* value2 = apArg1->m2b0;
        Object3* cur = (Object3*)value2;
        void* value4;
        do
        {
            value4 = cur->m1fc0;
            Scaleform_Memory_pGlobalHeap->vf12(cur);
            cur = (Object3*)value4;
        } while (cur != 0);
    }
    Scaleform_ArrayDataBase_dtor(&apArg1->m290);
    Scaleform_ConstructorMov_DestructArray(apArg1->m278, apArg1->m280);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m278);
    Scaleform_ArrayDataBase_dtor_2(&apArg1->m258);
    Scaleform_ArrayDataBase_dtor_4(&apArg1->m240);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m208);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m1f0);
    Render_RenderQueueProcessor_dtor(&apArg1->ma8);
    if (apArg1->ma0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->ma0);
    }
    Render_RenderQueue_dtor(&apArg1->m80);
    (&apArg1->m30)[0] = &DAT_142ebbaf0;
    (&apArg1->m38)[0] = &DAT_142ebba80;
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142147f80

// @f4 0x142149090
// Scaleform::Render::HAL::RenderTargetEntry::operator=
namespace f4m_1421490a0 {
namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

template <class C>
class Ptr
{
public:
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render
{
class HAL;

class RenderBuffer : public RefCountImplCore
{
public:
    // vtable slots 1 and 2, called through the pointer by Ptr
    virtual void AddRef();
    virtual void Release();
};

class RenderTarget : public RenderBuffer
{
};

template <class T>
struct RectData
{
    T left, top, right, bottom;   // names are a guess
};

template <class T>
class Rect : public RectData<T>
{
public:
    void SetRect(T l, T t, T r, T b)
    {
        this->left = l;
        this->top = t;
        this->right = r;
        this->bottom = b;
    }
    const Rect<T>& operator=(const Rect<T>& r)
    {
        SetRect(r.left, r.top, r.right, r.bottom);
        return *this;
    }
};

// Matrices are plain float grids; the array is the real storage, not filler.
template <class T>
struct __declspec(align(16)) Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

template <class T>
class Matrix3x4
{
public:
    T M[3][4];
};

template <class T>
class Matrix4x4
{
public:
    T M[4][4];
};

// Field meanings are not known; only the size (0x2C) and the int copies are seen.
class Viewport
{
public:
    int iUnknown00;
    int iUnknown04;
    int iUnknown08;
    int iUnknown0C;
    int iUnknown10;
    int iUnknown14;
    int iUnknown18;
    int iUnknown1C;
    int iUnknown20;
    int iUnknown24;
    unsigned int uiUnknown28;
};

// Layout from the MatrixState(HAL*) constructor and its operator=; only UVP and pHAL are named
// from the evidence (GetUVP returns +0x200, the constructor stores its HAL* at +0x290).
class MatrixState : public RefCountImplCore
{
public:
    virtual ~MatrixState();
    MatrixState& operator=(const MatrixState& src);

    Matrix2x4<float> Unknown10;          // meaning unknown
    Matrix3x4<float> Unknown30;          // meaning unknown
    Matrix4x4<float> Unknown60;          // meaning unknown
    Matrix4x4<float> UnknownA0;          // meaning unknown
    Matrix4x4<float> UnknownE0;          // meaning unknown
    Matrix2x4<float> Unknown120;         // meaning unknown
    Matrix2x4<float> Unknown140;         // meaning unknown
    Matrix2x4<float> Unknown160;         // meaning unknown
    Matrix4x4<float> Unknown180;         // meaning unknown
    Rect<int> Unknown1C0;                // meaning unknown
    Rect<int> Unknown1D0;                // meaning unknown
    Matrix2x4<float> Unknown1E0;         // meaning unknown
    Matrix4x4<float> UVP;
    Matrix4x4<float> Unknown240;         // meaning unknown
    bool bUnknown280;                    // meaning unknown
    bool bUnknown281;                    // meaning unknown
    uint32_t uiUnknown284;               // meaning unknown
    Ptr<RenderBuffer> pUnknown288;       // meaning unknown; a ref-counted pointer
    HAL* pHAL;
    Matrix2x4<float> Unknown2A0;         // meaning unknown
};

class HAL
{
public:
    // The assignment operator is the compiler-generated one; it is spelled out member by member here.
    struct RenderTargetEntry
    {
        RenderTargetEntry& operator=(const RenderTargetEntry& __that);

        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
    };
};

// src: PC_PDB_2019 0x1421490a0
HAL::RenderTargetEntry& HAL::RenderTargetEntry::operator=(const RenderTargetEntry& __that)
{
    pRenderTarget = __that.pRenderTarget;
    OldMatrixState = __that.OldMatrixState;
    OldViewRect = __that.OldViewRect;
    OldViewport = __that.OldViewport;
    return *this;
}
}
}
}   // namespace f4m_1421490a0

// @f4 0x142149920
// Scaleform::Render::D3D1x::FenceWrapperList::`scalar deleting destructor'
namespace f4m_142149930 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142ebba58[];
void op_delete(void*);

void* D3D1x_FenceWrapperList_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf2(apArg2);
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf2();
    }
    apArg1->m0 = DAT_142ebba58;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149930

// @f4 0x142149a00
// Scaleform::Render::D3D1x::HAL::`scalar deleting destructor'
namespace f4m_142149a10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void D3D1x_HAL_dtor(void*, int);

void* D3D1x_HAL_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    D3D1x_HAL_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149a10

// @f4 0x142149bb0
// Scaleform::Render::D3D1x::RenderSync::`scalar deleting destructor'
namespace f4m_142149bc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void D3D1x_RenderSync_dtor(void*, int);

void* D3D1x_RenderSync_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    D3D1x_RenderSync_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149bc0

// @f4 0x142149bf0
// Scaleform::Render::RenderSync::`scalar deleting destructor'
namespace f4m_142149c00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Render_RenderSync_dtor(void*, int);

void* Render_RenderSync_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_RenderSync_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149c00

// @f4 0x142149d10
// Scaleform::Render::FenceWrapperList::Alloc   render_sync.h:263
namespace f4m_142149d20 {
// src: PC_PDB_2019 0x142149d20
// Scaleform::Render::FenceWrapperList::Alloc: reuse a pooled fence wrapper if there is one, otherwise make a new one;
// the caller gets a reference either way.

namespace Scaleform {
class RefCountImpl;
}

// Scaleform::RefCountImpl::AddRef (interlocked increment); its address has no symbol yet.
void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountImpl* apThis);

namespace Scaleform {

class RefCountImpl
{
public:
    virtual ~RefCountImpl();

    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }

    int RefCount;
};

template <class C, int Stat>
class RefCountBase : public RefCountImpl
{
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~size_t(0));
        pNext = reinterpret_cast<T*>(~size_t(0));
    }
};

template <class T, class B = T>
class List
{
public:
    T* GetFirst() const { return static_cast<T*>(Root.pNext); }
    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(static_cast<const B*>(&Root)); }

protected:
    ListNode<B> Root;
};

namespace Render {

class FenceWrapper : public ListNode<FenceWrapper>, public RefCountBase<FenceWrapper, 65>
{
};

class FenceWrapperList
{
public:
    // Virtual slots 1-3: names reasoned from their use (slot 3 makes a fresh wrapper when the pool is empty).
    virtual ~FenceWrapperList();
    virtual void Reserve(unsigned int count);
    virtual void Clear();
    virtual FenceWrapper* CreateWrapper();

    FenceWrapper* Alloc();

    List<FenceWrapper, FenceWrapper> WrapperList;
    unsigned int ReservePoolSize;
};

FenceWrapper* FenceWrapperList::Alloc()
{
    if (WrapperList.IsEmpty())
    {
        FenceWrapper* pwrapper = CreateWrapper();
        pwrapper->AddRef();
        return pwrapper;
    }

    FenceWrapper* pwrapper = WrapperList.GetFirst();
    pwrapper->RemoveNode();
    pwrapper->AddRef();
    return pwrapper;
}

}
}
}   // namespace f4m_142149d20

// @f4 0x142149e60
// Scaleform::Render::D3D1x::RenderSync::BeginFrame   d3d1x_sync.h:177
namespace f4m_142149e70 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    uint8_t padb8[0x8];
    unsigned char mc0; // +0xc0
};

void Scaleform_RefCountImpl_Release(void*);
void* Render_FenceWrapperList_Alloc(void*);
void Render_RenderSync_BeginFrame(Object*);

void D3D1x_RenderSync_BeginFrame(Object* apArg1)
{
    if (apArg1->mb0 != 0)
    {
        void* result = Render_FenceWrapperList_Alloc(&apArg1->mc0);
        if (apArg1->ma8 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg1->ma8);
        }
        apArg1->ma8 = result;
        Render_RenderSync_BeginFrame(apArg1);
    }
}
}   // namespace f4m_142149e70

// @f4 0x142149f10
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::BeginScene   render_shaderhal.h:116
namespace f4m_142149f20 {
extern uint64_t Render_HAL_BeginScene(void);
extern void D3D1x_ShaderInterface_BeginScene(uint64_t);
extern void D3D1x_ShaderManager_BeginScene(uint64_t);

uint8_t Render_ShaderHAL_BeginScene(int64_t argument1)
{
  char value1;

  value1 = (char)Render_HAL_BeginScene();
  if (value1 == '\0') {
    return 0;
  }
  D3D1x_ShaderManager_BeginScene((uint64_t)(argument1 + 0x358));
  D3D1x_ShaderInterface_BeginScene((uint64_t)(argument1 + 0x374c8));
  return 1;
}
}   // namespace f4m_142149f20

// @f4 0x142149f50
// Scaleform::Render::D3D1x::HAL::BeginScene   d3d1x_hal.cpp:261
namespace f4m_142149f60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
    uint8_t pad359[0x3716f];
    unsigned char m374c8; // +0x374c8
    uint8_t pad374c9[0x11c7];
    Object2* m38690; // +0x38690
    unsigned char m38698; // +0x38698
    uint8_t pad38699[0x7];
    unsigned char m386a0; // +0x386a0
    uint8_t pad386a1[0x477];
    void* m38b18; // +0x38b18
    uint8_t pad38b20[0x88];
    int m38ba8; // +0x38ba8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24(int);
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36(void*, int);
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89(int, void*, void*);
};

unsigned char Render_HAL_BeginScene(void*);
void D3D1x_ShaderInterface_BeginScene(void*);
void D3D1x_ShaderManager_BeginScene(void*);

bool D3D1x_HAL_BeginScene(Object* apArg1)
{
    if (Render_HAL_BeginScene(apArg1) != 0)
    {
        D3D1x_ShaderManager_BeginScene(&apArg1->m358);
        D3D1x_ShaderInterface_BeginScene(&apArg1->m374c8);
        apArg1->m38690->vf89(1, &apArg1->m38698, &apArg1->m386a0);
        apArg1->m38690->vf24(4);
        apArg1->m38690->vf36(apArg1->m38b18, 0);
        apArg1->m38ba8 = 0;
        return true;
    }
    return false;
}
}   // namespace f4m_142149f60
