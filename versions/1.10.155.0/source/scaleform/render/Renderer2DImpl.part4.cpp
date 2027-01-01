#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x142323060
// Scaleform::Render::Viewport::GetClippedRect<int>   render_viewport.h:137
namespace f4m_142323070 {
namespace Scaleform
{

typedef unsigned int UInt32;

namespace Render
{

template<typename T>
class Size
{
public:
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;
    T Height;
};

template<typename T>
class Rect
{
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    void SetRect(T x, T y, const Size<T>& sz)
    {
        x1 = x;
        y1 = y;
        x2 = x + sz.Width;
        y2 = y + sz.Height;
    }

    void Clear() { SetRect(0, 0, Size<T>(0, 0)); }

    bool IntersectRect(Rect* result, const Rect& r) const
    {
        if (y2 >= r.y1 && r.y2 >= y1 && r.x2 >= x1 && x2 >= r.x1)
        {
            result->x1 = (x1 > r.x1) ? x1 : r.x1;
            result->x2 = (x2 > r.x2) ? r.x2 : x2;
            result->y1 = (y1 > r.y1) ? y1 : r.y1;
            result->y2 = (y2 > r.y2) ? r.y2 : y2;
            return true;
        }
        return false;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Viewport
{
public:
    enum
    {
        View_UseScissorRect   = 0x04,
        View_Orientation_R90  = 0x10,
        View_Orientation_L90  = 0x30,
        View_Orientation_Mask = 0x30
    };

    int GetOrientation() const { return (int)(Flags & View_Orientation_Mask); }

    template<typename T>
    bool GetClippedRect(Rect<T>* prect, bool orient) const;

    int    BufferWidth;
    int    BufferHeight;
    int    Left;
    int    Top;
    int    Width;
    int    Height;
    int    ScissorLeft;
    int    ScissorTop;
    int    ScissorWidth;
    int    ScissorHeight;
    UInt32 Flags;
};

// The viewport rectangle (width and height swapped for 90-degree orientations when orient is set) clipped to the
// buffer and, when enabled, the scissor rectangle; false (and an empty rectangle) when nothing is left.
// src: PC_PDB_2019 0x142323070
template<typename T>
bool Viewport::GetClippedRect(Rect<T>* prect, bool orient) const
{
    T w;
    T h;
    switch (orient ? GetOrientation() : 0)
    {
    case View_Orientation_R90:
    case View_Orientation_L90:
        w = Height;
        h = Width;
        break;
    default:
        h = Height;
        w = Width;
        break;
    }

    Rect<T> bufferRect(0, 0, BufferWidth, BufferHeight);
    Rect<T> viewRect(Left, Top, Left + w, Top + h);
    if (!viewRect.IntersectRect(prect, bufferRect))
    {
        prect->Clear();
        return false;
    }

    if (Flags & View_UseScissorRect)
    {
        Rect<T> scissorRect(ScissorLeft, ScissorTop, ScissorLeft + ScissorWidth, ScissorTop + ScissorHeight);
        if (!prect->IntersectRect(prect, scissorRect))
        {
            prect->Clear();
            return false;
        }
    }
    return true;
}

template bool Viewport::GetClippedRect<int>(Rect<int>* prect, bool orient) const;

}
}
}   // namespace f4m_142323070

// @f4 0x142323410
// Scaleform::Render::MeshGenerator::MeshGenerator   render_tessgen.h:63
namespace f4m_142323420 {
namespace Scaleform {

class MemoryHeap;

namespace Render {

class LinearHeap
{
public:
    LinearHeap(MemoryHeap* heap, uint64_t pageSize = 0x2000) throw()
        : pHeap(heap), PageSize(pageSize), pRootPage(0), pCurPage(0), pCurPos(0) {}

    MemoryHeap* pHeap;
    uint64_t PageSize;
    void* pRootPage;
    void* pCurPage;
    void* pCurPos;
};

class Tessellator
{
public:
    Tessellator(LinearHeap* heap1, LinearHeap* heap2) throw();
    char data[0x568];
};

class Stroker
{
public:
    Stroker(LinearHeap* heap) throw();
    char data[0x58];
};

class StrokeSorter
{
public:
    StrokeSorter(LinearHeap* heap) throw();
    char data[0xd0];
};

class Hairliner
{
public:
    Hairliner(LinearHeap* heap) throw();
    char data[0x2a0];
};

class StrokerAA
{
public:
    StrokerAA(LinearHeap* heap) throw();
    char data[0xd8];
};

struct MeshGenerator
{
    // src: PC_PDB_2019 0x142323420
    MeshGenerator(MemoryHeap* h) throw();

    LinearHeap Heap1;
    LinearHeap Heap2;
    LinearHeap Heap3;
    LinearHeap Heap4;
    Tessellator mTess;
    Stroker mStroker;
    StrokeSorter mStrokeSorter;
    Hairliner mHairliner;
    StrokerAA mStrokerAA;
};

MeshGenerator::MeshGenerator(MemoryHeap* h) throw()
    : Heap1(h), Heap2(h), Heap3(h), Heap4(h),
      mTess(&Heap1, &Heap2),
      mStroker(&Heap3),
      mStrokeSorter(&Heap4),
      mHairliner(&Heap3),
      mStrokerAA(&Heap3)
{
}

}
}
}   // namespace f4m_142323420

// @f4 0x142323500
// Scaleform::Render::MeshKeyManager::MeshKeyManager   render_meshkey.h:257
namespace f4m_142323510 {
struct Object
{
    void* volatile vtable; // +0x0
    uint32_t refCount; // +0x8
};

struct PadTo8 { char pad[8]; };
struct BaseAt8 { char b; };
struct DerivedWithBaseAt8 : PadTo8, BaseAt8 { };
inline __int64 nullcast_down8(__int64 p) { return (__int64)static_cast<DerivedWithBaseAt8*>((BaseAt8*)p); }

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeaee8[];
void Scaleform_Lock_ctor(__int64, int);

__int64 Render_MeshKeyManager_ctor(__int64 selfAddr, __int64 heap)
{
    Object* self = (Object*)selfAddr;
    (&self->vtable)[0] = (void*)DAT_142d274a0;
    void* derivedVtable = (void*)DAT_142eeaee8;
    (&self->vtable)[0] = derivedVtable;
    (&self->refCount)[0] = 1;
    __int64 lockAddr = (__int64)(selfAddr + (__int64)16);
    unsigned int noFlags = (unsigned int)((unsigned int)0);
    Scaleform_Lock_ctor((__int64)(lockAddr), (int)((int)(noFlags)));
    __int64 node = (__int64)(selfAddr + (__int64)56);
    __int64 nullNode = (unsigned int)((unsigned int)0);
    __int64 adjustedNode = nullcast_down8(node);
    *(__int64*)((char*)(node) + 8) = (__int64)(adjustedNode);
    *(__int64*)((char*)(node)) = (__int64)(adjustedNode);
    __int64 nextNode = (__int64)(node + (__int64)16);
    __int64 prevNode = (__int64)(node + (__int64)8);
    __int64 resultNode = (__int64)((nextNode != (__int64)0) ? prevNode : nullNode);
    *(__int64*)((char*)(nextNode)) = (__int64)(resultNode);
    *(__int64*)((char*)(node) + 24) = (__int64)(resultNode);
    *(__int64*)((char*)(selfAddr) + 88) = (__int64)(heap);
    return (__int64)(selfAddr);
}
}   // namespace f4m_142323510

// @f4 0x1423239c0
// Scaleform::Render::StrokeGenerator::StrokeGenerator   render_tessgen.h:95
namespace f4m_1423239d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x57];
    bool ma8; // +0xa8
    uint8_t pada9[0xcf];
    void* m178; // +0x178
    void* m180; // +0x180
    void* m188; // +0x188
    void* m190; // +0x190
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    void* __restrict m1a8; // +0x1a8
    void* __restrict m1b0; // +0x1b0
    void* m1b8; // +0x1b8
    void* m1c0; // +0x1c0
    void* m1c8; // +0x1c8
};

extern uint8_t DAT_142eeae60[];
void Render_StrokeSorter_ctor(void*, void*);
void Render_Stroker_ctor(void*, Object*);

Object* Render_StrokeGenerator_ctor(Object* apArg1, void* __restrict apArg2)
{
    apArg1->m8 = 0x2000;
    apArg1->m0 = apArg2;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = apArg2;
    (&apArg1->m30)[0] = 0x2000;
    (&apArg1->m38)[0] = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m48)[0] = 0;
    Render_Stroker_ctor(&apArg1->m50, apArg1);
    Render_StrokeSorter_ctor(&apArg1->ma8, &apArg1->m28);
    (&apArg1->m178)[0] = DAT_142eeae60;
    apArg1->m188 = 0;
    apArg1->m190 = 0;
    (&apArg1->m198)[0] = 0;
    apArg1->m1a0 = 0;
    (&apArg1->m180)[0] = apArg1;
    apArg1->m1b0 = 0;
    apArg1->m1b8 = 0;
    (&apArg1->m1c0)[0] = 0;
    apArg1->m1c8 = 0;
    apArg1->m1a8 = apArg1;
    return apArg1;
}
}   // namespace f4m_1423239d0

// @f4 0x142323b30
// Scaleform::Render::TreeCacheRoot::TreeCacheRoot   render_treecachenode.h:496
namespace f4m_142323b40 {
struct Allocator_142326900;

struct Sub_142323b40
{
    void* unk00;
    void* unk08;
};

struct Object2_142323b40
{
    void* first;
    void* second;
};

struct Object_142323b40
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t self;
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
    Sub_142323b40 sub;
    void* unk80;
    void* unk88;
    uint32_t unk90;
    uint32_t unk94;
    void* unk98;
    void* unkA0;
    void* unkA8;
    uint64_t unkB0;
    void* unkB8;
    uint8_t unkC0;
    uint8_t unkC1;
    uint8_t unkC2;
    uint8_t unkC3;
    uint8_t unkC4;
    uint8_t unkC5;
    uint8_t unkC6;
    uint8_t unkC7;
    void* unkC8;
    uint32_t unkD0;
    uint32_t unkD4;
    void* unkD8;
    void* unkE0;
    Object2_142323b40 pairs[16];
};

struct Manager_142323b40
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void* unk78(Object_142323b40* object) = 0;
};

extern void* DAT_142ec9570;
extern void* DAT_142eead70;
extern Allocator_142326900* Scaleform_Memory_pGlobalHeap;

void Render_TreeCacheNode_ctor(Object_142323b40* object, void* arg5, void* arg2, void* arg4);

Object_142323b40* Render_TreeCacheRoot_ctor(Object_142323b40* object, void* arg2, void* arg3, void* arg4, void* arg5)
{
    Render_TreeCacheNode_ctor(object, arg5, arg2, arg4);

    object->vtable = &DAT_142ec9570;
    Sub_142323b40* sub = &object->sub;
    void* anchor = sub ? static_cast<void*>(reinterpret_cast<char*>(sub) - 8) : 0;
    sub->unk00 = anchor;
    sub->unk08 = anchor;
    object->unk80 = 0;
    object->unk88 = 0;
    object->unk90 = 0x80000000u;
    object->unk98 = arg3;

    (&object->vtable)[0] = &DAT_142eead70;
    object->unkA0 = 0;
    object->unkA8 = 0;
    object->unkB8 = 0;
    object->unkC0 = 0;

    void* result = (*reinterpret_cast<Manager_142323b40**>(&Scaleform_Memory_pGlobalHeap))->unk78(object);

    object->unkD0 = 0;
    object->unkC8 = object->pairs;
    object->unkD4 = 0x20;
    object->unkE0 = 0;
    object->unkD8 = result;

    for (uint32_t index = 0; index < 16; ++index) {
        object->pairs[index].first = object->unkE0;
        object->pairs[index].second = object->unkE0;
    }

    (&object->self)[0] = reinterpret_cast<uint64_t>(object);
    object->unk88 = 0;
    object->unk80 = 0;
    object->unk90 = 0;

    return object;
}
}   // namespace f4m_142323b40

// @f4 0x142323f50
// Scaleform::Render::MeshGenerator::~MeshGenerator
namespace f4m_142323f60 {
struct Member28
{
	char data[0x28];
};

struct Member50
{
	char data[0x28];
};

struct Member78
{
	char data[0x28];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	Member50 k50;
	Member78 k78;
	void** pVtablea0;
	char pada8[0x560];
	void** pVtable608;
	char pad610[0x50];
	void** pVtable660;
	char pad668[0xc8];
	void** pVtable730;
	char pad738[0x298];
	void** pVtable9d0;
};
extern void* DAT_142eeade0[];
void Render_LinearHeap_ClearAndRelease(void* apThis);

void Render_MeshGenerator_dtor(Object* apThis)
{
	apThis->pVtable9d0 = DAT_142eeade0;
	apThis->pVtable730 = DAT_142eeade0;
	apThis->pVtable660 = DAT_142eeade0;
	apThis->pVtable608 = DAT_142eeade0;
	apThis->pVtablea0 = DAT_142eeade0;
	Render_LinearHeap_ClearAndRelease(&apThis->k78);
	Render_LinearHeap_ClearAndRelease(&apThis->k50);
	Render_LinearHeap_ClearAndRelease(&apThis->k28);
	Render_LinearHeap_ClearAndRelease(apThis);
}
}   // namespace f4m_142323f60

// @f4 0x142324200
// Scaleform::Render::StrokeGenerator::~StrokeGenerator
namespace f4m_142324210 {
struct Member28
{
	char data[0x28];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	void** pVtable50;
	char pad58[0x50];
	void** pVtablea8;
	char padb0[0xc8];
	void** pVtable178;
};
extern void* DAT_142eeade0[];
void Render_LinearHeap_ClearAndRelease(void* apThis);

void Render_StrokeGenerator_dtor(Object* apThis)
{
	apThis->pVtable178 = DAT_142eeade0;
	apThis->pVtablea8 = DAT_142eeade0;
	apThis->pVtable50 = DAT_142eeade0;
	Render_LinearHeap_ClearAndRelease(&apThis->k28);
	Render_LinearHeap_ClearAndRelease(apThis);
}
}   // namespace f4m_142324210

// @f4 0x142324510
// Scaleform::Render::Renderer2DImpl::`scalar deleting destructor'
namespace f4m_142324520 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_Renderer2DImpl_dtor(void* apThis);

void* Render_Renderer2DImpl_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_Renderer2DImpl_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142324520

// @f4 0x1423245c0
// Scaleform::Render::TreeCacheRoot::`scalar deleting destructor'
namespace f4m_1423245d0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_TreeCacheRoot_dtor(void* apThis);

void* Render_TreeCacheRoot_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_TreeCacheRoot_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423245d0

// @f4 0x142324600
// Scaleform::Render::VertexPath::`scalar deleting destructor'
namespace f4m_142324610 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_VertexPath_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142324610

// @f4 0x142324630
// Scaleform::Render::Renderer2DImpl::AddComplexMeshToUpdateList   renderer2dimpl.cpp:425
namespace f4m_142324640 {
void Render_Renderer2DImpl_AddComplexMeshToUpdateList(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>((arg1 + 0xe18));
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (arg1 + 0xe18);
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>((arg1 + 0xe18));
        *reinterpret_cast<uint64_t*>(value5 + 0x8) = arg2;
        *reinterpret_cast<uint64_t*>((arg1 + 0xe18)) = arg2;
    }
}
}   // namespace f4m_142324640

// @f4 0x142324660
// Scaleform::Render::HAL::AddNotify   render_hal.h:642
namespace f4m_142324670 {
uint64_t Render_HAL_AddNotify(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = arg1 + 0x10;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value4 + 0x10) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return value4;
}
}   // namespace f4m_142324670

// @f4 0x1423246a0
// Scaleform::Render::Renderer2DImpl::BeginDisplay   renderer2dimpl.cpp:104
namespace f4m_1423246b0 {
struct Handle_1423246b0
{
    uint32_t value;

    Handle_1423246b0(const Handle_1423246b0& other) : value(other.value) {}
};

struct Settings_1423246b0
{
    uint32_t values[11];
};

struct Owner_1423246b0
{
    char pad000[0x50];
    void* registry;             // 0x50
    char pad058[0xe28 - 0x58];
    Settings_1423246b0 settings;   // 0xE28
};

void Render_HAL_BeginDisplay(void* registry, Handle_1423246b0 handle);

// Registers the handle and stores the settings block.
void Render_Renderer2DImpl_BeginDisplay(Owner_1423246b0* owner, const Handle_1423246b0* handle, const Settings_1423246b0* settings)
{
    Render_HAL_BeginDisplay(owner->registry, *handle);
    owner->settings = *settings;
}
}   // namespace f4m_1423246b0

// @f4 0x142324e80
// Scaleform::Render::Renderer2DImpl::EntryDestroy   renderer2dimpl.cpp:219
namespace f4m_142324e90 {
class DispatchInterface142324e90_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void Render_Renderer2DImpl_EntryDestroy(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface142324e90_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
    return;
}
}   // namespace f4m_142324e90

// @f4 0x142324ee0
// Scaleform::Render::Renderer2DImpl::ForceUpdateImages   renderer2dimpl.cpp:366
namespace f4m_142324ef0 {
struct ListedObject;

// The links of an intrusive list; they point at the listed objects themselves.
struct ListLinks {
    ListedObject* prev;
    ListedObject* next;
};

// The polymorphic part of a listed object.
struct ListedObjectBase {
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual void Function7();
    virtual void Function8();
    virtual void Function9();
    virtual void Function10();
    virtual void Function11();
    virtual void Function12();
};

// An object kept in the owner's list: vtable, list links, then its source.
struct ListedObject : ListedObjectBase, ListLinks {
    void* unk18;
    void* source;
};

void* ContextImpl_Entry_GetContext(void* source);
void Render_TreeCacheRoot_ChainUpdatesByDepth(ListedObject* object);
void Render_TreeCacheRoot_UpdateTreeData(ListedObject* object);

// The owner of the list.
struct ListedObjectOwner {
    void Render_Renderer2DImpl_ForceUpdateImages(void* match);

    ListLinks& Objects() { return *reinterpret_cast<ListLinks*>(reinterpret_cast<char*>(this) + 0xe58); }
};

void Render_Renderer2DImpl_UpdateComplexMeshes(ListedObjectOwner* owner, void* match);

// Shuts down every listed object whose source resolves to match (every object when match is null).
void ListedObjectOwner::Render_Renderer2DImpl_ForceUpdateImages(void* match) {
    Render_Renderer2DImpl_UpdateComplexMeshes(this, match);
    for (ListedObject* object = Objects().next; object != static_cast<ListedObject*>(&Objects());
         object = object->next) {
        if (!match || match == ContextImpl_Entry_GetContext(object->source)) {
            object->Function12();
            Render_TreeCacheRoot_ChainUpdatesByDepth(object);
            Render_TreeCacheRoot_UpdateTreeData(object);
        }
    }
}
}   // namespace f4m_142324ef0

// @f4 0x142324f80
// Scaleform::Render::Viewport::GetCullRectF   render_viewport.h:193
namespace f4m_142324f90 {
namespace Scaleform
{

typedef unsigned int UInt32;

namespace Render
{

template<typename T>
class Rect
{
public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}

    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    void SetRect(T left, T top, T right, T bottom)
    {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Viewport
{
public:
    template<typename T>
    bool GetClippedRect(Rect<T>* prect, bool orient) const;

    bool GetCullRectF(Rect<float>* prect, bool orient) const;

    int    BufferWidth;
    int    BufferHeight;
    int    Left;
    int    Top;
    int    Width;
    int    Height;
    int    ScissorLeft;
    int    ScissorTop;
    int    ScissorWidth;
    int    ScissorHeight;
    UInt32 Flags;
};

// The clipped viewport rectangle relative to the viewport's top-left corner, as floats; false when it is empty.
// src: PC_PDB_2019 0x142324f90
bool Viewport::GetCullRectF(Rect<float>* prect, bool orient) const
{
    Rect<int> r;
    if (!GetClippedRect(&r, orient))
    {
        return false;
    }
    prect->SetRect((float)(r.x1 - Left), (float)(r.y1 - Top), (float)(r.x2 - Left), (float)(r.y2 - Top));
    return true;
}

}
}
}   // namespace f4m_142324f90

// @f4 0x142325020
// Scaleform::Render::VertexPath::GetLastX   render_tessdefs.h:122
namespace f4m_142325030 {
struct FUN_142325030_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142325030_Deque
{
    float Render_VertexPath_GetLastX() const;

    uint8_t          unk00[0x10];
    uint64_t         count; // 0x10
    uint8_t          unkPad[0x10];
    FUN_142325030_Entry**   map;   // 0x28
};

float FUN_142325030_Deque::Render_VertexPath_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142325030

// @f4 0x142325050
// Scaleform::Render::VertexPath::GetLastY   render_tessdefs.h:123
namespace f4m_142325060 {
struct FUN_142325060_Entry
{
    float    first;
    float    value;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142325060_Deque
{
    float Render_VertexPath_GetLastY() const;

    uint8_t          unk00[0x10];
    uint64_t         count; // 0x10
    uint8_t          unkPad[0x10];
    FUN_142325060_Entry**   map;   // 0x28
};

float FUN_142325060_Deque::Render_VertexPath_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142325060

// @f4 0x142325110
// Scaleform::Render::HAL::GetThreadCommandQueue   render_hal.h:700
namespace f4m_142325120 {
// Stand-in for the class that owns Render_HAL_GetThreadCommandQueue; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk142325120 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* Render_HAL_GetThreadCommandQueue();
};

// Returns the pointer stored at offset 0x78.
void* Unk142325120::Render_HAL_GetThreadCommandQueue()
{
    return unk78;
}
}   // namespace f4m_142325120

// @f4 0x142325270
// Scaleform::Render::Renderer2DImpl::OnHALEvent   renderer2dimpl.cpp:401
namespace f4m_142325280 {
struct Widget_142325280 {
    char pad0[0x18];
    void* field18;
    char pad1[0xce8 - 0x20];
    char block[0xb0];
    void* ref_d98;
    void* ref_da0;
};

extern void Render_GlyphCache_Initialize(void*, void*, void*);
extern void Render_GlyphCache_Destroy(void*);
extern void ContextImpl_RenderNotify_ReleaseAllContextData(void*);
extern void Render_MeshKeyManager_DestroyAllKeys(void*);

void Render_Renderer2DImpl_OnHALEvent(Widget_142325280* self, int mode) {
    switch (mode) {
    case 0:
    case 3:
        Render_GlyphCache_Initialize(self->ref_da0, self->field18, self->block);
        break;
    case 1:
        ContextImpl_RenderNotify_ReleaseAllContextData((char*)self - 0x38);
        Render_MeshKeyManager_DestroyAllKeys(self->ref_d98);
        Render_GlyphCache_Destroy(self->ref_da0);
        break;
    case 2:
        Render_GlyphCache_Destroy(self->ref_da0);
        break;
    }
}
}   // namespace f4m_142325280

// @f4 0x142325510
// Scaleform::Render::VertexPath::StretchTo   render_tessdefs.h:129
namespace f4m_142325520 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* Render_VertexPath_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142325520

// @f4 0x142325540
// Scaleform::Render::Renderer2DImpl::UpdateComplexMeshes   renderer2dimpl.cpp:433
namespace f4m_142325550 {
// Win32 critical section (40 bytes on x64).
struct _RTL_CRITICAL_SECTION
{
    void*    DebugInfo;
    int32_t  LockCount;
    int32_t  RecursionCount;
    void*    OwningThread;
    void*    LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section) throw();

// Intrusive doubly linked list node (Scaleform style: prev, next).
struct ListNode
{
    ListNode* pPrev;  // 00
    ListNode* pNext;  // 08
};

// Scaleform-style lock: a critical section with a scoped locker.
class Lock
{
public:
    class Locker
    {
    public:
        Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&pLock->cs); }
        ~Locker() { LeaveCriticalSection(&pLock->cs); }

        Lock* pLock;
    };

    CRITICAL_SECTION cs;  // 00
};

struct SharedLock
{
    void*    pVtable;  // 00
    uint64_t uiOwner;  // 08
    Lock     lock;     // 10
};

struct ListedItem;
void Render_ComplexMesh_updateFills(ListedItem* item) throw();

struct ListedItem
{
    char     header[0xa0];
    ListNode node;  // A0
};

struct ItemOwner
{
    char        header[0xdd0];
    SharedLock* pLock;   // DD0
    char        gap[0x40];
    ListNode    items;   // E18
};

void Render_Renderer2DImpl_UpdateComplexMeshes(ItemOwner* owner)
{
    Lock::Locker guard(&owner->pLock->lock);
    for (ListNode* node = owner->items.pNext; node != &owner->items; node = node->pNext) {
        Render_ComplexMesh_updateFills((ListedItem*)((char*)node - 0xa0));
    }
}
}   // namespace f4m_142325550

// @f4 0x142b24620
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b24630 {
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
}   // namespace f4m_142b24630
