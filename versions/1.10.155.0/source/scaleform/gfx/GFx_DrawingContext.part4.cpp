#include "f4_common.h"
#include <new>
#include <float.h>
#include <string.h>

// @f4 0x1422652e0
// Scaleform::GFx::DrawingContext::DrawingContext   gfx_drawingcontext.cpp:33
namespace f4m_1422652f0 {
extern const void* const DAT_142edf568[];
extern const void* const DAT_142eb44e0[];

struct AllocatorSource_1422652f0
{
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
    virtual void* allocate(uint32_t size, uint32_t flags);
};

struct SourceWrapper_1422652f0
{
    AllocatorSource_1422652f0* allocator;   
};

struct RefCounted_1422652f0
{
    void* unk00;              
    uint64_t refCount;        
};

struct AllocatedObject_1422652f0
{
    const void* vtable;       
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
    void* unk90;              
    void* unk98;              
};

struct TargetObject_1422652f0
{
    const void* vtable;                   
    uint32_t count;                       
    uint32_t unk0c;                       
    void* unk10;                          
    void* unk18;                          
    RefCounted_1422652f0* previous;       
    SourceWrapper_1422652f0* source;      
    void* third;                          
    void* unk38;                          
    void* unk40;                          
    void* unk48;                          
    void* unk50;                          
    void* unk58;                          
    void* unk60;                          
    void* unk68;                          
    void* unk70;                          
    uint32_t unk78;                       
    uint32_t unk7c;                       
    uint32_t unk80;                       
    uint32_t unk84[12];                   
    float scale;                          
    uint8_t flagB8;                       
    uint32_t unkbc;                       
    uint32_t unkc0;                       
    uint32_t unkc4;                       
    uint32_t unkc8;                       
    uint8_t flagCC;                       
};

void Scaleform_RefCountImpl_AddRef(void* obj);
void TreeNode_NodeData_ctor(AllocatedObject_1422652f0* obj, uint32_t flags);
RefCounted_1422652f0* ContextImpl_Context_createEntryHelper(SourceWrapper_1422652f0* source, AllocatedObject_1422652f0* obj);
void ContextImpl_Entry_destroyHelper(RefCounted_1422652f0* obj);
void GFx_DrawingContext_Clear(TargetObject_1422652f0* owner);

TargetObject_1422652f0* GFx_DrawingContext_ctor(TargetObject_1422652f0* target,
                                      SourceWrapper_1422652f0* source, void* third)
{
    target->vtable = DAT_142edf568;
    target->count = 1;
    (&target->previous)[0] = nullptr;
    target->source = source;

    if (third)
        Scaleform_RefCountImpl_AddRef(third);

    target->third = third;
    target->unk38 = nullptr;
    target->unk48 = nullptr;
    target->unk68 = nullptr;
    target->unk70 = nullptr;
    uint64_t* qwords = (uint64_t*)target->unk84;
    qwords[0] = 0;
    qwords[1] = 0;
    qwords[2] = 0;
    qwords[3] = 0;
    qwords[4] = 0;
    qwords[5] = 0;
    target->scale = 1.0f;
    (&target->flagB8)[0] = 0;
    SourceWrapper_1422652f0* wrapper = target->source;
    target->flagCC = 1;
    target->unk10 = nullptr;
    target->unk18 = nullptr;

    AllocatedObject_1422652f0* allocated = (AllocatedObject_1422652f0 *)(wrapper->allocator->allocate(0xa0, 0));
    if (allocated) {
        TreeNode_NodeData_ctor(allocated, 2);
        allocated->vtable = DAT_142eb44e0;
        (&allocated->unk98)[0] = nullptr;
        allocated->unk90 = nullptr;
    }

    RefCounted_1422652f0* newRef = ContextImpl_Context_createEntryHelper(wrapper, allocated);
    RefCounted_1422652f0* oldRef = target->previous;
    if (oldRef) {
        if (--oldRef->refCount == 0)
            ContextImpl_Entry_destroyHelper(oldRef);
    }
    target->previous = newRef;
    GFx_DrawingContext_Clear(target);
    return target;
}
}   // namespace f4m_1422652f0

// @f4 0x142265560
// Scaleform::GFx::DrawingContext::~DrawingContext   gfx_drawingcontext.cpp:41
namespace f4m_142265570 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    Object3* m18; // +0x18
    Object4* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    uint8_t pad50[0x18];
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

extern unsigned char DAT_142edf568[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void ContextImpl_Entry_destroyHelper(void*);

void GFx_DrawingContext_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142edf568;
    if (apArg1->m10 != 0 && (&apArg1->m18)[0] != 0)
    {
        apArg1->m10->m18 = apArg1->m18;
        apArg1->m18->m10 = apArg1->m10;
        (*(__int64*)&apArg1->m10) = -1;
        (*(__int64*)&apArg1->m18) = -1;
    }
    if (apArg1->m70 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m70);
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m48);
    }
    if (apArg1->m38 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m20 != 0)
    {
        void* value8 = apArg1->m20;
        if (--apArg1->m20->m8 == 0)
        {
            ContextImpl_Entry_destroyHelper(value8);
        }
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace f4m_142265570

// @f4 0x142265610
// Scaleform::GFx::DrawingContext::PackedShape::~PackedShape
namespace f4m_142265620 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void DrawingContext_PackedShape_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m60);
    Scaleform_ArrayDataBase_dtor_2(&apArg1->m48);
    Scaleform_ArrayDataBase_dtor(&apArg1->m30);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142265620

// @f4 0x1422657b0
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::`scalar deleting destructor'
namespace f4m_1422657c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*, int);
void Scaleform_RefCountImplCore_dtor(void*);

void* Render_ShapeDataPacked_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_2(&apArg1->m48, apArg2);
    Scaleform_ArrayDataBase_dtor(&apArg1->m30);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422657c0

// @f4 0x142265800
// Scaleform::GFx::DrawingContext::`scalar deleting destructor'
namespace f4m_142265810 {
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
void GFx_DrawingContext_dtor(void*, int);

void* GFx_DrawingContext_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_DrawingContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142265810

// @f4 0x142265840
// Scaleform::GFx::DrawingContext::PackedShape::`scalar deleting destructor'
namespace f4m_142265850 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void* DrawingContext_PackedShape_scalar_deleting_destructor(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m60);
    Scaleform_ArrayDataBase_dtor_2(&apArg1->m48);
    Scaleform_ArrayDataBase_dtor(&apArg1->m30);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142265850

// @f4 0x1422658a0
// Scaleform::GFx::DrawingContext::AcquirePath   gfx_drawingcontext.cpp:331
namespace f4m_1422658b0 {
struct Object_142266b30;

struct ChildObject_1422658b0
{
    virtual bool unk00();
    virtual bool unk08();
    uint64_t field08;               
    uint64_t unk10;               
    uint8_t unk18[0x14];          
    float unk2c;                  
};

struct MainObject_1422658b0
{
    uint8_t unk00[0x38];          
    ChildObject_1422658b0* child; 
    uint8_t unk40[0x8c];          
    uint8_t flags;                
};

struct Temp_1422658b0
{
    uint64_t unk00;               
    float field08;                  
};
void GFx_DrawingContext_FinishPath(Object_142266b30*);
void Render_PathDataEncoder_WriteEndPath(Temp_1422658b0* temp);

bool GFx_DrawingContext_AcquirePath(MainObject_1422658b0* object, bool flag)
{
    ChildObject_1422658b0* child = object->child;
    if (child == 0 || child->unk08())
        return false;

    object->flags |= 0x80;

    if (flag && (object->flags & 0x10) != 0)
        GFx_DrawingContext_FinishPath(reinterpret_cast<Object_142266b30*>(object));

    if ((object->flags & 8) != 0)
    {
        ChildObject_1422658b0* __restrict current = object->child;
        Temp_1422658b0 temp = { current->unk10, current->unk2c };
        Render_PathDataEncoder_WriteEndPath(&temp);
        object->flags &= 0xf7;
    }

    if (flag)
        object->flags |= 1;
    else
        object->flags &= 0xfe;

    return true;
}
}   // namespace f4m_1422658b0

// @f4 0x142265e00
// Scaleform::GFx::DrawingContext::BeginSolidFill   gfx_drawingcontext.cpp:200
namespace f4m_142265e10 {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();

    T* Data;
    size_t Size;
    Policy policy;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill.pObject)
            Scaleform_RefCountImpl_AddRef(src.pFill.pObject);
        pFill.pObject = src.pFill.pObject;
    }

    uint32_t Color;
    Ptr<RefCountVImpl> pFill;
};

}

namespace GFx {

struct PackedShape
{
    unsigned AddFillStyle(const Render::FillStyleType& style)
    {
        FillStyles.ResizeNoConstruct(&FillStyles, FillStyles.Size + 1);
        Render::FillStyleType* p = FillStyles.Data + FillStyles.Size - 1;
        if (p)
            new (p) Render::FillStyleType(style);
        return (unsigned)FillStyles.Size;
    }
    char pad00[0x30];
    ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x30
};

class DrawingContext
{
public:
    void BeginSolidFill(unsigned int rgba);
    void EndFill() throw();

    char pad00[0x38];
    PackedShape* Shapes;                // 0x38
    Render::FillStyleType mFillStyle;   // 0x40
    char pad50[0x7c - 0x50];
    uint32_t FillStyle0;                // 0x7c
    uint32_t FillStyle1;                // 0x80
    char pad84[0xcc - 0x84];
    uint8_t States;                     // 0xcc
};

// src: PC_PDB_2019 0x142265e10
void DrawingContext::BeginSolidFill(unsigned int rgba)
{
    mFillStyle.Color = rgba;
    mFillStyle.pFill = 0;
    FillStyle0 = Shapes->AddFillStyle(mFillStyle);
    FillStyle1 = 0;
    if (States & 0x10)
        EndFill();
    States |= 0x14;
}

}}
}   // namespace f4m_142265e10

// @f4 0x142265eb0
// Scaleform::GFx::DrawingContext::ChangeLineStyle   gfx_drawingcontext.cpp:94
namespace f4m_142265ec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38;
    uint8_t pad40[0x38];
    int32_t m78;
    uint8_t pad7c[0x50];
    unsigned char mcc;
};

struct Object2
{
    virtual void vf0();
    virtual unsigned char vf1();
    virtual void vf2();
    virtual int vf3();
    uint8_t pad8[0x8];
    void* m10;
    char pad18[0x14];
    float m2c;
};

struct StackObj40
{
    void* m0;
    float m8;
};

extern float DAT_142c54428;

extern "C" bool GFx_DrawingContext_SameLineStyle(float, float, int, unsigned char, int, uint32_t, unsigned int, float);
extern "C" void GFx_DrawingContext_SetLineStyle(void*, float, int, unsigned char, int, int, int, float);
extern "C" unsigned int Render_PathDataEncoder_WriteEndPath(void*);

void GFx_DrawingContext_ChangeLineStyle(Object* apArg1, float apArg2, int apArg3, unsigned char apArg4, int apArg5, int apArg6, int apArg7, float apArg8)
{
    StackObj40 tmp;
    unsigned char hinting8 = apArg4;
    int rgba = apArg3;
    if ((rgba & 0xff000000) != 0)
    {
        float lineWidth;
        lineWidth = apArg2;
        if (0.0f >= apArg2)
        {
            lineWidth = DAT_142c54428;
        }
        if (!GFx_DrawingContext_SameLineStyle(0.0f, lineWidth, rgba, hinting8, apArg5, apArg6, apArg7, apArg8))
        {
            if (apArg1->m38 != 0)
            {
                if (!apArg1->m38->vf1())
                {
                    apArg1->mcc |= -0x80;
                    if ((apArg1->mcc & 8) != 0)
                    {
                        Object2* __restrict shapes = apArg1->m38;
                        tmp.m0 = shapes->m10;
                        (&tmp.m8)[0] = shapes->m2c;
                        Render_PathDataEncoder_WriteEndPath(&tmp);
                        (&apArg1->mcc)[0] &= -9;
                    }
                    apArg1->mcc &= -2;
                }
            }
            GFx_DrawingContext_SetLineStyle(apArg1, lineWidth, rgba, hinting8, apArg5, apArg6, apArg7, apArg8);
        }
        return;
    }
    if (apArg1->m38->vf3() != 0 && apArg1->m78)
    {
        if (0 != (&apArg1->m38)[0])
        {
            if (!apArg1->m38->vf1())
            {
                (&apArg1->mcc)[0] |= -0x80;
                if ((apArg1->mcc & 8) != 0)
                {
                    Object2* __restrict shapes = (&apArg1->m38)[0];
                    tmp.m0 = shapes->m10;
                    tmp.m8 = shapes->m2c;
                    Render_PathDataEncoder_WriteEndPath(&tmp);
                    (&apArg1->mcc)[0] &= -9;
                }
                (&apArg1->mcc)[0] &= -2;
            }
        }
        apArg1->mcc &= -3;
        apArg1->m78 = 0;
    }
}
}   // namespace f4m_142265ec0

// @f4 0x142266070
// Scaleform::GFx::DrawingContext::Clear   gfx_drawingcontext.cpp:47
namespace f4m_142266080 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawingContext.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x142266080
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Scaleform_RefCountImpl_Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    ArrayBase()
        : Data() {}
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetReadOnlyDataBase() const;
};
class EntryData
{
public:
    virtual void        Destroy()                            = 0;
protected:
    UInt16      Type;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
    MemoryHeap* GetHeap() const { return pHeap; }
private:
    MemoryHeap*       pHeap;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
    };
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        int    RefCount;
        UPInt           Size;
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
public:
    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void        Remove(UPInt index, UPInt count);
    UPInt       GetSize() const
    {
        return GetReadOnlyData()->Children.GetSize();
    }
};
}}
namespace Scaleform { namespace Render {
struct PathDataPackerTypes
{
};
template<class ContainerType> class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data);
private:
    const ContainerType*    Data;
};
template<class ContainerType>
PathDataDecoder<ContainerType>::PathDataDecoder(const ContainerType& data) :
    Data(&data)
{
}
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ImageCreator;
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPackedDecoder
{
public:
    ShapeDataPackedDecoder(const ContainerType* c, float multiplier) :
        Decoder(*c), OneOverMultiplier(1.0f / multiplier) {}
private:
    PathDataDecoder<ContainerType> Decoder;
    float OneOverMultiplier;
};
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
public:
    ShapeDataPacked(ContainerType* c, unsigned startingPos, float multiplier) :
        pContainer(c), Decoder(c, multiplier), StartingPos(startingPos), Multiplier(multiplier)
    {}
private:
    ContainerType*                          pContainer;
    ShapeDataPackedDecoder<ContainerType>   Decoder;
    unsigned                                StartingPos;
    float                                   Multiplier;
    ArrayLH<FillStyleType>                  FillStyles;
    ArrayLH<StrokeStyleType>                StrokeStyles;
};
}}
namespace Scaleform { namespace GFx {
class DrawingContext : public RefCountBaseNTS<DrawingContext, StatMV_MovieClip_Mem>, public ListNode<DrawingContext>
{
public:
    typedef Render::FillStyleType       FillStyle;
    typedef Render::StrokeStyleType     LineStyle;
    typedef ArrayDH<UByte>              ContainerType;
    typedef Render::ShapeDataPacked<ContainerType> BaseShapeType;
protected:
    class PackedShape : public BaseShapeType
    {
    public:
        PackedShape(MemoryHeap* pHeap)
            : BaseShapeType(getContainerPtr(), 0, 1.0f), Container(pHeap) {}
    private:
        ContainerType* getContainerPtr() { return &Container; }
        ContainerType   Container;
    };
public:
    void    Clear();
protected:
    MemoryHeap*                     GetHeap() const { return RenContext.GetHeap(); }
protected:
    Ptr<TreeContainer>          pTreeContainer;
    Render::Context&            RenContext;
    Ptr<ImageCreator>           ImgCreator;
    Ptr<PackedShape>            Shapes;
    FillStyle                   mFillStyle;
    LineStyle                   mLineStyle;
    unsigned                    StrokeStyle;
    unsigned                    FillStyle0, FillStyle1;
    ShapePosInfo                PosInfo;
    float                       Ex, Ey;
    float                       StX, StY;
    enum
    {
        State_NewShapeFlag   = 0x01,
        State_FreshLineStyle = 0x02,
        State_FreshFillStyle = 0x04,
        State_NeedEndPath    = 0x08,
        State_NeedClosePath  = 0x10,
        State_Dirty          = 0x80
    };
    UByte                       States;
};
}}
namespace Scaleform { namespace GFx {
void DrawingContext::Clear()
{
    Shapes = *new(GetHeap()) PackedShape(GetHeap());
    States = 0;
    States |= State_NewShapeFlag;
    Ex = Ey = 0;
    StX = StY = float(1.175494351e-38F);
    FillStyle0 = FillStyle1 = StrokeStyle = 0;
    pTreeContainer->Remove(0, pTreeContainer->GetSize());
    States |= State_Dirty;
}
}}
}   // namespace f4m_142266080

// @f4 0x142266980
// Scaleform::GFx::DrawingContext::EndFill   gfx_drawingcontext.cpp:256
namespace f4m_142266990 {
// Minimal stand-in for the DrawingContext layout (pack.json pdb.types).
namespace Scaleform {
namespace Render {
struct TreeContainer {};
struct ContextImpl {
    struct Context {};
};
struct ImageCreator {};
struct FillStyleType { unsigned char reserved[16]; };
struct StrokeStyleType { unsigned char reserved[40]; };
struct ShapePosInfo { unsigned char reserved[56]; };
} // namespace Render

namespace GFx {

class DrawingContext {
    unsigned char base_[32];                       // RefCountBaseNTS + ListNode bases
    Scaleform::Render::TreeContainer* pTreeContainer_;   // +0x20
    Scaleform::Render::ContextImpl::Context& RenContext_; // +0x28
    Scaleform::Render::ImageCreator* ImgCreator_;   // +0x30
    void* Shapes_;                                 // +0x38
    Scaleform::Render::FillStyleType mFillStyle_;   // +0x40
    Scaleform::Render::StrokeStyleType mLineStyle_; // +0x50
    unsigned int StrokeStyle_;                     // +0x78
    unsigned int FillStyle0_;                      // +0x7c
    unsigned int FillStyle1_;                      // +0x80
    Scaleform::Render::ShapePosInfo PosInfo_;      // +0x84

public:
    float Ex;                                      // +0xbc
    float Ey;                                      // +0xc0
    float StX;                                     // +0xc4
    float StY;                                     // +0xc8
    unsigned char States;                          // +0xcc

    void LineTo(float x, float y);                 // 0x142266e00
    void EndFill();
};

// src: PC_PDB_2019 0x142266990
void DrawingContext::EndFill()
{
    if (States & 0x10u)
    {
        States &= (unsigned char)~0x10u;
        if (Ex != StX || Ey != StY)
            LineTo(StX, StY);
    }
    StY = FLT_MIN;
    StX = FLT_MIN;
    FillStyle0_ = 0;
    FillStyle1_ = 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142266990

// @f4 0x142266b20
// Scaleform::GFx::DrawingContext::FinishPath   gfx_drawingcontext.cpp:319
namespace f4m_142266b30 {
struct Object_142266b30 {
    uint8_t unk00[0xbc];
    float x0;        
    float y0;        
    float x1;        
    float y1;        
    uint8_t unkcc;   
};

void GFx_DrawingContext_LineTo(Object_142266b30* object, float x1, float y1);

void GFx_DrawingContext_FinishPath(Object_142266b30* object)
{
    if ((object->unkcc & 0x10) != 0)
    {
        float x0 = object->x0;
        float x1 = object->x1;
        object->unkcc &= 0xef;
        if (x0 != x1 || object->y0 != object->y1)
        {
            GFx_DrawingContext_LineTo(object, object->x1, object->y1);
        }
    }
}
}   // namespace f4m_142266b30

// @f4 0x142266bf0
// Scaleform::Render::TreeShape::GetShape   render_treeshape.h:70
namespace f4m_142266c00 {
namespace Scaleform
{
	namespace Render
	{
		class ShapeMeshProvider;

		namespace ContextImpl
		{
			struct EntryData
			{
				uint8_t unk00[0x90];
				ShapeMeshProvider* pShape;  // 90
			};

			struct SnapshotPage
			{
				uint8_t unk00[0x28];
				EntryData* pData[1];  // 28
			};

			class Entry;

			struct EntryPage
			{
				uint8_t unk00[0x20];
				SnapshotPage* pSnapshotPage;  // 20
				uint8_t unk28[0x10];
				// Entry entries[] follow at 38
			};

			class Entry
			{
			public:
				EntryPage* getEntryPage() const { return reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF)); }
				unsigned getEntryIndex() const
				{
					const Entry* first = reinterpret_cast<const Entry*>(reinterpret_cast<const char*>(getEntryPage()) + 0x38);
					return static_cast<unsigned>(this - first);
				}
				EntryData* getDisplayData() const { return getEntryPage()->pSnapshotPage->pData[getEntryIndex()]; }

				uint8_t unk00[0x38];
			};
		}

		class TreeShape : public ContextImpl::Entry
		{
		public:
			ShapeMeshProvider* GetShape() const;
		};

		// src: PC_PDB_2019 0x142266c00
		ShapeMeshProvider* TreeShape::GetShape() const
		{
			return getDisplayData()->pShape;
		}
	}
}
}   // namespace f4m_142266c00

// @f4 0x142266e70
// Scaleform::GFx::DrawingContext::MoveTo   gfx_drawingcontext.cpp:263
namespace f4m_142266e80 {
// src: PC_PDB_2019 0x142266e80 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
                  Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, MoveTo, LineTo, NewPath)
        class DrawingContext
        {
        public:
            void MoveTo(float x, float y);
            void LineTo(float x, float y);

            uint8_t unknown000[0x84];
            Render::ShapePosInfo PosInfo;
            float Ex;
            float Ey;
            float StX;
            float StY;
            unsigned char States;

        protected:
            void NewPath(float x, float y);
        };

        void DrawingContext::MoveTo(float x, float y)
        {
            Render::ShapePosInfo pos;
            PosInfo = pos;

            // 4: a fill style was just begun; 0x10: the open path still needs closing
            if (!(States & 4) && (States & 0x10) != 0 && (Ex != StX || Ey != StY))
            {
                // close the path back to its start before moving
                LineTo(StX, StY);
            }
            NewPath(x, y);
            StX = x;
            StY = y;
            States &= ~4;
        }
    }
}
}   // namespace f4m_142266e80

// @f4 0x142266ff0
// Scaleform::GFx::DrawingContext::NewPath   gfx_drawingcontext.cpp:305
namespace f4m_142267000 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawingContext.cpp, DrawingContext::NewPath
// src: PC_PDB_2019 0x142267000

namespace Scaleform { namespace GFx {

enum
{
    State_NewShapeFlag = 0x01,
    State_NeedEndPath  = 0x08,
    State_Dirty        = 0x80
};

enum ShapePathType
{
    Shape_NewLayer = 2,
    Shape_NewPath  = 1
};

struct ShapePosInfo
{
    unsigned char Bytes[56];
};

struct PackedShape
{
    void Render_ShapeDataPacked_StartPath(ShapePosInfo* pos, ShapePathType pathType, unsigned fillStyle0,
                       unsigned fillStyle1, unsigned strokeStyle, float x, float y);
};

class DrawingContext
{
public:
    unsigned char  Head[56];
    PackedShape*   Shapes;
    unsigned char  Mid[56];
    unsigned       StrokeStyle;
    unsigned       FillStyle0;
    unsigned       FillStyle1;
    ShapePosInfo   PosInfo;
    float          Ex;
    float          Ey;
    float          StX;
    float          StY;
    unsigned char  States;

    bool GFx_DrawingContext_AcquirePath(bool newShapeFlag);
    void NewPath(float x, float y);
};

void DrawingContext::NewPath(float x, float y)
{
    GFx_DrawingContext_AcquirePath((States & State_NewShapeFlag) != 0);
    if (States & State_NewShapeFlag)
        Shapes->Render_ShapeDataPacked_StartPath(&PosInfo, Shape_NewLayer, FillStyle0, FillStyle1, StrokeStyle, x, y);
    else
        Shapes->Render_ShapeDataPacked_StartPath(&PosInfo, Shape_NewPath, FillStyle0, FillStyle1, StrokeStyle, x, y);
    States &= ~State_NewShapeFlag;
    States |= State_NeedEndPath;
    Ex = x;
    Ey = y;
    States |= State_Dirty;
}

} }
}   // namespace f4m_142267000

// @f4 0x142267930
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadEdge   render_shapedatapacked.h:114
namespace f4m_142267940 {
namespace Scaleform {
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy> class ArrayDH;

namespace Render {
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

struct ShapePosInfo {
    unsigned int Pos;
    int StartX;
    int StartY;
    int LastX;
    int LastY;
    unsigned int FillBase;
    unsigned int StrokeBase;
    unsigned int NumFillBits;
    unsigned int NumStrokeBits;
    unsigned int Fill0;
    unsigned int Fill1;
    unsigned int Stroke;
    float Sfactor;
    bool Initialized;
};

template <class Container> class PathDataDecoder {
public:
    unsigned int ReadEdge(unsigned int pos, int* edge) const;

private:
    const Container* Data;
};

template <class Container> class ShapeDataPackedDecoder {
public:
    PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;

private:
    enum PackedEdgeType { Edge_HLine, Edge_VLine, Edge_Line, Edge_Quad };

    PathDataDecoder<Container> Decoder;
    float Scale;
};

// src: PC_PDB_2019 0x142267940
template <>
PathEdgeType ShapeDataPackedDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadEdge(
    ShapePosInfo* pos, float* coordinates) const {
    int edge[5];
    pos->Pos += Decoder.ReadEdge(pos->Pos, edge);
    switch (edge[0]) {
    case Edge_HLine:
        pos->LastX += edge[1];
        break;
    case Edge_VLine:
        pos->LastY += edge[1];
        break;
    case Edge_Line:
        pos->LastX += edge[1];
        pos->LastY += edge[2];
        break;
    case Edge_Quad: {
        edge[1] += pos->LastX;
        edge[3] += pos->LastX;
        edge[2] += pos->LastY;
        edge[4] += pos->LastY;
        coordinates[0] = float(edge[1]) * Scale;
        coordinates[1] = float(edge[2]) * Scale;
        coordinates[2] = float(edge[3]) * Scale;
        coordinates[3] = float(edge[4]) * Scale;
        pos->LastX = edge[3];
        pos->LastY = edge[4];
        return Edge_QuadTo;
    }
    default:
        return Edge_EndPath;
    }
    coordinates[0] = float(pos->LastX) * Scale;
    coordinates[1] = float(pos->LastY) * Scale;
    return Edge_LineTo;
}
}
}
}   // namespace f4m_142267940

// @f4 0x142268240
// Scaleform::GFx::DrawingContext::SetNewFill   gfx_drawingcontext.cpp:153
namespace f4m_142268250 {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();

    T* Data;
    size_t Size;
    Policy policy;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill.pObject)
            Scaleform_RefCountImpl_AddRef(src.pFill.pObject);
        pFill.pObject = src.pFill.pObject;
    }

    uint32_t Color;
    Ptr<RefCountVImpl> pFill;
};

}

namespace GFx {

struct PackedShape
{
    unsigned AddFillStyle(const Render::FillStyleType& style)
    {
        FillStyles.ResizeNoConstruct(&FillStyles, FillStyles.Size + 1);
        Render::FillStyleType* p = FillStyles.Data + FillStyles.Size - 1;
        if (p)
            new (p) Render::FillStyleType(style);
        return (unsigned)FillStyles.Size;
    }
    char pad00[0x30];
    ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x30
};

class DrawingContext
{
public:
    unsigned int SetNewFill();

    char pad00[0x38];
    PackedShape* Shapes;                // 0x38
    Render::FillStyleType mFillStyle;   // 0x40
    char pad50[0x7c - 0x50];
    uint32_t FillStyle0;                // 0x7c
    uint32_t FillStyle1;                // 0x80
};

// src: PC_PDB_2019 0x142268250
unsigned int DrawingContext::SetNewFill()
{
    mFillStyle.Color = 0;
    mFillStyle.pFill = 0;
    FillStyle0 = Shapes->AddFillStyle(mFillStyle);
    FillStyle1 = 0;
    return FillStyle0;
}

}}
}   // namespace f4m_142268250

// @f4 0x142269060
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteQuad   render_pathdatapacker.h:550
namespace f4m_142269070 {
// src: PC_PDB_2019 0x142269070 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseDH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const T& source) { ::new (place) T(source); }

        // destroys count elements, the last one first
        static void DestructArray(T* first, unsigned __int64 count)
        {
            T* last = first + (count - 1);
            for (unsigned __int64 done = 0; done < count; ++done)
            {
                last->~T();
                --last;
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorDH : AllocatorBaseDH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }

        const MemoryHeap* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteQuad)
        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one quadratic curve edge: a 4-bit edge code, then the control point and the anchor point as four
        // signed values of the smallest width that holds all of them (5, 7, 9, 11, 13, 15 or 31 bits each), packed
        // from the low bits up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::WriteQuad(int cx, int cy, int ax,
                                                                                               int ay)
        {
            int lowest = cx;
            int highest = cx;
            if (cy < lowest)
                lowest = cy;
            if (cy > highest)
                highest = cy;
            if (ax < lowest)
                lowest = ax;
            if (ax > highest)
                highest = ax;
            if (ay < lowest)
                lowest = ay;
            if (ay > highest)
                highest = ay;

            // src: PDB 1.10.155 (enumerators): masks of 1, 2, 3, 5, 6 and 7 bits
            enum
            {
                m1 = 1,
                m2 = 3,
                m3 = 7,
                m5 = 0x1F,
                m6 = 0x3F,
                m7 = 0x7F
            };

            // 5 bits each: edge code 8, three bytes
            if (lowest >= -16 && highest <= 15)
            {
                Data->PushBack((unsigned char)((cx << 4) | 8));
                Data->PushBack((unsigned char)(((cx >> 4) & m1) | ((cy << 1) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m3) | (ay << 3)));
                return 3;
            }
            // 7 bits each: edge code 9, four bytes
            if (lowest >= -64 && highest <= 63)
            {
                Data->PushBack((unsigned char)((cx << 4) | 9));
                Data->PushBack((unsigned char)(((cx >> 4) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(((cy >> 5) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m1) | (ay << 1)));
                return 4;
            }
            // 9 bits each: edge code 10, five bytes
            if (lowest >= -256 && highest <= 255)
            {
                Data->PushBack((unsigned char)((cx << 4) | 10));
                Data->PushBack((unsigned char)(((cx >> 4) & m5) | (cy << 5)));
                Data->PushBack((unsigned char)(((cy >> 3) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m7) | (ay << 7)));
                Data->PushBack((unsigned char)(ay >> 1));
                return 5;
            }
            // 11 bits each: edge code 11, six bytes
            if (lowest >= -1024 && highest <= 1023)
            {
                Data->PushBack((unsigned char)((cx << 4) | 11));
                Data->PushBack((unsigned char)(((cx >> 4) & m7) | (cy << 7)));
                Data->PushBack((unsigned char)(cy >> 1));
                Data->PushBack((unsigned char)(((cy >> 9) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m5) | (ay << 5)));
                Data->PushBack((unsigned char)(ay >> 3));
                return 6;
            }
            // 13 bits each: edge code 12, seven bytes
            if (lowest >= -4096 && highest <= 4095)
            {
                Data->PushBack((unsigned char)((cx << 4) | 12));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m1) | (cy << 1)));
                Data->PushBack((unsigned char)(((cy >> 7) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(ax >> 2));
                Data->PushBack((unsigned char)(((ax >> 10) & m3) | (ay << 3)));
                Data->PushBack((unsigned char)(ay >> 5));
                return 7;
            }
            // 15 bits each: edge code 13, eight bytes
            if (lowest >= -16384 && highest <= 16383)
            {
                Data->PushBack((unsigned char)((cx << 4) | 13));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(cy >> 5));
                Data->PushBack((unsigned char)(((cy >> 13) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(ax >> 6));
                Data->PushBack((unsigned char)(((ax >> 14) & m1) | (ay << 1)));
                Data->PushBack((unsigned char)(ay >> 7));
                return 8;
            }

            // 31 bits each: edge code 14, sixteen bytes
            Data->PushBack((unsigned char)((cx << 4) | 14));
            Data->PushBack((unsigned char)(cx >> 4));
            Data->PushBack((unsigned char)(cx >> 12));
            Data->PushBack((unsigned char)(cx >> 20));
            Data->PushBack((unsigned char)(((cx >> 28) & m3) | (cy << 3)));
            Data->PushBack((unsigned char)(cy >> 5));
            Data->PushBack((unsigned char)(cy >> 13));
            Data->PushBack((unsigned char)(cy >> 21));
            Data->PushBack((unsigned char)(((cy >> 29) & m2) | (ax << 2)));
            Data->PushBack((unsigned char)(ax >> 6));
            Data->PushBack((unsigned char)(ax >> 14));
            Data->PushBack((unsigned char)(ax >> 22));
            Data->PushBack((unsigned char)(((ax >> 30) & m1) | (ay << 1)));
            Data->PushBack((unsigned char)(ay >> 7));
            Data->PushBack((unsigned char)(ay >> 15));
            Data->PushBack((unsigned char)(ay >> 23));
            return 16;
        }
    }
}
}   // namespace f4m_142269070

// @f4 0x142b21240
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b21250 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b21250
