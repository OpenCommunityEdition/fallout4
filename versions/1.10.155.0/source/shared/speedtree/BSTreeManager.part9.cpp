#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdexcept>
#include <vector>
#include "MemoryManager.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1406971f0
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::Add<BSLeafAnimNode *>   bstarray.inl:629
namespace f4m_140697200 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140697200

// @f4 0x140697260
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::Add<BSTreeNode *>   bstarray.inl:629
namespace f4m_140697270 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_2(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140697270

// @f4 0x140697bc0
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140697bd0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140697bd0

// @f4 0x140697be0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140697bf0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140697bf0

// @f4 0x140697d90
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140697da0 {
struct RefBase_140697da0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140697da0 { RefBase_140697da0* obj; };

struct ScrapArr_140697da0 {
    Elem_140697da0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140697da0::BSTArray_dtor_2() {
    Elem_140697da0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140697da0

// @f4 0x140697e00
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140697e10 {
struct RefBase_140697e10 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140697e10 { RefBase_140697e10* obj; };

struct ScrapArr_140697e10 {
    Elem_140697e10* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_3();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140697e10::BSTArray_dtor_3() {
    Elem_140697e10* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140697e10

// @f4 0x140698350
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140698360 {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSLeafAnimNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace f4m_140698360

// @f4 0x140698390
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406983a0 {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTreeNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace f4m_1406983a0

// @f4 0x140698450
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140698460 {
struct RefBase_140698460 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140698460 {
    RefBase_140698460* obj;
};
struct Elem16_140698460 {
    RefBase_140698460* obj;
    uint64_t unk08;
};

struct ScrapArr_140698460 {
    Elem8_140698460* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140698460::BSTArray_Clear(bool freeMem) {
    Elem8_140698460* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140698460

// @f4 0x1406984d0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406984e0 {
struct RefBase_1406984e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1406984e0 {
    RefBase_1406984e0* obj;
};
struct Elem16_1406984e0 {
    RefBase_1406984e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1406984e0 {
    Elem8_1406984e0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_2(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1406984e0::BSTArray_Clear_2(bool freeMem) {
    Elem8_1406984e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406984e0

// @f4 0x140698570
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140698580 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140698580

// @f4 0x1406985c0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406985d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1406985d0

// @f4 0x140698610
// BSPrecisionTimer::ElapsedTime   bsprecisiontimer.h:45
namespace f4m_140698620 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern float BSPrecisionTimer_fFrequencyMSRecip;
unsigned __int64 BSPrecisionTimer_GetTimer();

float BSPrecisionTimer_ElapsedTime(Object* apThis)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	return (float)((__int64)(r0 - apThis->u0)) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace f4m_140698620

// @f4 0x140698680
// BSFadeNodeCuller::GetRTTI   bsfadenodeculler.h:42
namespace f4m_140698690 {
extern void* BSFadeNodeCuller_ms_RTTI;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x146732c90.
void* BSFadeNodeCuller_GetRTTI()
{
    return &BSFadeNodeCuller_ms_RTTI;
}
}   // namespace f4m_140698690

// @f4 0x140698750
// NiCullingProcess::IsBhkBlendCollisionObject   nicullingprocess.h:44
namespace f4m_140698760 {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkBlendCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698760

// @f4 0x140698760
// NiCullingProcess::IsBhkLimitedHingeConstraint   nicullingprocess.h:44
namespace f4m_140698770 {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkLimitedHingeConstraint(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698770

// @f4 0x140698770
// NiCullingProcess::IsBhkNiCollisionObject   nicullingprocess.h:44
namespace f4m_140698780 {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkNiCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698780

// @f4 0x140698780
// NiCullingProcess::IsBhkRigidBody   nicullingprocess.h:44
namespace f4m_140698790 {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkRigidBody(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698790

// @f4 0x140698790
// NiCullingProcess::IsDynamicTriShape   nicullingprocess.h:44
namespace f4m_1406987a0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsDynamicTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987a0

// @f4 0x1406987a0
// NiCullingProcess::IsFadeNode   nicullingprocess.h:44
namespace f4m_1406987b0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsFadeNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987b0

// @f4 0x1406987b0
// NiCullingProcess::IsGeometry   nicullingprocess.h:44
namespace f4m_1406987c0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsGeometry(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987c0

// @f4 0x1406987c0
// NiCullingProcess::IsLight   nicullingprocess.h:44
namespace f4m_1406987d0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsLight(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987d0

// @f4 0x1406987d0
// NiCullingProcess::IsLinesGeom   nicullingprocess.h:44
namespace f4m_1406987e0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsLinesGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987e0

// @f4 0x1406987e0
// NiCullingProcess::IsMultiBoundNode   nicullingprocess.h:44
namespace f4m_1406987f0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsMultiBoundNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987f0

// @f4 0x1406987f0
// NiCullingProcess::IsNiGeometry   nicullingprocess.h:44
namespace f4m_140698800 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiGeometry(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698800

// @f4 0x140698800
// NiCullingProcess::IsNiTriBasedGeom   nicullingprocess.h:44
namespace f4m_140698810 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiTriBasedGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698810

// @f4 0x140698810
// NiCullingProcess::IsNiTriShape   nicullingprocess.h:44
namespace f4m_140698820 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698820

// @f4 0x140698820
// NiCullingProcess::IsNode   nicullingprocess.h:44
namespace f4m_140698830 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698830

// @f4 0x140698830
// NiCullingProcess::IsNode   nicullingprocess.h:44
namespace f4m_140698840 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNode_2(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698840

// @f4 0x140698840
// NiCullingProcess::IsParticleSystem   nicullingprocess.h:44
namespace f4m_140698850 {
class BSFadeNodeCuller;

int NiCullingProcess_IsParticleSystem(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698850

// @f4 0x140698850
// NiCullingProcess::IsParticlesGeom   nicullingprocess.h:44
namespace f4m_140698860 {
class BSFadeNodeCuller;

int NiCullingProcess_IsParticlesGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698860

// @f4 0x140698860
// NiCullingProcess::IsSegmentedTriShape   nicullingprocess.h:44
namespace f4m_140698870 {
class BSFadeNodeCuller;

int NiCullingProcess_IsSegmentedTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698870

// @f4 0x140698870
// NiCullingProcess::IsSubIndexTriShape   nicullingprocess.h:44
namespace f4m_140698880 {
class BSFadeNodeCuller;

int NiCullingProcess_IsSubIndexTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698880

// @f4 0x140698880
// NiCullingProcess::IsSwitchNode   nicullingprocess.h:44
namespace f4m_140698890 {
class BSFadeNodeCuller;

int NiCullingProcess_IsSwitchNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698890

// @f4 0x140698890
// NiCullingProcess::IsTriShape   nicullingprocess.h:44
namespace f4m_1406988a0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988a0

// @f4 0x1406988a0
// NiCullingProcess::IsTriStrips   nicullingprocess.h:44
namespace f4m_1406988b0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsTriStrips(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988b0

// @f4 0x1406988b0
// NiCullingProcess::IsbhkNPCollisionObject   nicullingprocess.h:44
namespace f4m_1406988c0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsbhkNPCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988c0

// @f4 0x1406988c0
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406988d0 {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLeafAnimNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace f4m_1406988d0

// @f4 0x1406988f0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140698900 {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTreeNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace f4m_140698900

// @f4 0x1406989c0
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1406989d0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSLeafAnimNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1406989d0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLeafAnimNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLeafAnimNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSLeafAnimNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSLeafAnimNode>));
        size -= count;
    }
}
}   // namespace f4m_1406989d0

// @f4 0x140698aa0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140698ab0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTreeNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140698ab0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTreeNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTreeNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSTreeNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSTreeNode>));
        size -= count;
    }
}
}   // namespace f4m_140698ab0
