#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1406847d0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:43
namespace f4m_1406847e0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1406847e0

// @f4 0x140684800
// BSTSmallArray<unsigned char,4>::BSTSmallArray<unsigned char,4>   bstsmallarray.inl:129
namespace f4m_140684810 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140684810

// @f4 0x140684890
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::~BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:155
namespace f4m_1406848a0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1406848a0

// @f4 0x140684920
// WrinkleWeightData::~WrinkleWeightData   bsfacegenmorphdata.h:93
namespace f4m_140684930 {
// Unregisters the creator held by an ownership wrapper around an auto-registering
// factory creator and clears the wrapper's handle.
// src: reasoned, from the neighbouring auto-register creator code and the
// factory manager's registration guard used here.

class CombatObjectBase;
template <class T, class TManager>
class BSTCreateFactoryManager;

// The factory manager's registration guard state word, and the manager object.
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Takes the guard for the manager once, then adds or removes a creator.
void MemoryManager_UpdateInitState(void* manager, int32_t* guardState);
void MemoryManager_Deallocate(void* manager, void* creator, bool remove);

// Wrapper that owns the creator it registers with the manager.
class CreatorHolder {
public:
    void WrinkleWeightData_dtor();

    void* owner;        // unread by this function
    void* creator;      // registered with the factory manager
};

void CreatorHolder::WrinkleWeightData_dtor()
{
    void* creator = this->creator;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, creator, false);
    this->creator = 0;
}
}   // namespace f4m_140684930

// @f4 0x140684e40
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::Add   bstarray.inl:602
namespace f4m_140684e50 {
// src: PDB 1.10.155

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;

    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() {
        return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_140684e50(T&& item);
};

template <>
uint32_t BSTArray<uint8_t, BSTSmallArrayHeapAllocator<4>>::Add_140684e50(uint8_t&& item) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>> func(this);
    uint32_t idx = AddUninitialized(func, GetCapacity(), sizeof(uint8_t));
    ::new (static_cast<uint8_t*>(GetData()) + idx) uint8_t(item);
    return idx;
}
}   // namespace f4m_140684e50

// @f4 0x140684eb0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::AddUninitialized   bstarray.inl:731
namespace f4m_140684ec0 {
extern const void* const DAT_142cbbb98[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize1(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142cbbb98, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x1);
}
}   // namespace f4m_140684ec0

// @f4 0x140684ef0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::Clear   bstarray.inl:1188
namespace f4m_140684f00 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140684f00 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140684f00 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_140684f00 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140684f00::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140684f00

// @f4 0x140684f40
// BSFaceGenBaseMorphExtraData::GetRTTI   bsfacegenmorphdata.h:182
namespace f4m_140684f50 {
struct NiRTTI;
extern const NiRTTI BSFaceGenBaseMorphExtraData_ms_RTTI;

class BSFaceGenBaseMorphExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenBaseMorphExtraData::GetRTTI() const
{
    return &BSFaceGenBaseMorphExtraData_ms_RTTI;
}
}   // namespace f4m_140684f50

// @f4 0x140684f50
// BSFaceGenMorphData::GetRTTI   bsfacegenmorphdata.h:59
namespace f4m_140684f60 {
struct NiRTTI;
extern const NiRTTI BSFaceGenMorphData_ms_RTTI;

class BSFaceGenMorphData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphData::GetRTTI() const
{
    return &BSFaceGenMorphData_ms_RTTI;
}
}   // namespace f4m_140684f60

// @f4 0x140684f60
// BSFaceGenMorphDataHair::GetRTTI   bsfacegenmorphdata.h:148
namespace f4m_140684f70 {
struct NiRTTI;
extern const NiRTTI BSFaceGenMorphDataHair_ms_RTTI;

class BSFaceGenMorphDataHair {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphDataHair::GetRTTI() const
{
    return &BSFaceGenMorphDataHair_ms_RTTI;
}
}   // namespace f4m_140684f70

// @f4 0x140684f70
// BSFaceGenMorphDataHead::GetRTTI   bsfacegenmorphdata.h:110
namespace f4m_140684f80 {
struct NiRTTI;
extern const NiRTTI BSFaceGenMorphDataHead_ms_RTTI;

class BSFaceGenMorphDataHead {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphDataHead::GetRTTI() const
{
    return &BSFaceGenMorphDataHead_ms_RTTI;
}
}   // namespace f4m_140684f80

// @f4 0x140684f80
// BSFaceGenMorphData::IsBhkBlendCollisionObject   bsfacegenmorphdata.h:59
namespace f4m_140684f90 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsBhkBlendCollisionObject(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684f90

// @f4 0x140684f90
// BSFaceGenMorphData::IsBhkLimitedHingeConstraint   bsfacegenmorphdata.h:59
namespace f4m_140684fa0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsBhkLimitedHingeConstraint(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fa0

// @f4 0x140684fa0
// BSFaceGenMorphData::IsBhkNiCollisionObject   bsfacegenmorphdata.h:59
namespace f4m_140684fb0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsBhkNiCollisionObject(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fb0

// @f4 0x140684fb0
// BSFaceGenMorphData::IsBhkRigidBody   bsfacegenmorphdata.h:59
namespace f4m_140684fc0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsBhkRigidBody(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fc0

// @f4 0x140684fc0
// BSFaceGenMorphData::IsDynamicTriShape   bsfacegenmorphdata.h:59
namespace f4m_140684fd0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsDynamicTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fd0

// @f4 0x140684fd0
// BSFaceGenMorphData::IsFadeNode   bsfacegenmorphdata.h:59
namespace f4m_140684fe0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsFadeNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fe0

// @f4 0x140684fe0
// BSFaceGenMorphData::IsGeometry   bsfacegenmorphdata.h:59
namespace f4m_140684ff0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsGeometry(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684ff0

// @f4 0x140684ff0
// BSFaceGenMorphData::IsLight   bsfacegenmorphdata.h:59
namespace f4m_140685000 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsLight(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685000

// @f4 0x140685000
// BSFaceGenMorphData::IsLinesGeom   bsfacegenmorphdata.h:59
namespace f4m_140685010 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsLinesGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685010

// @f4 0x140685010
// BSFaceGenMorphData::IsMultiBoundNode   bsfacegenmorphdata.h:59
namespace f4m_140685020 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsMultiBoundNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685020

// @f4 0x140685020
// BSFaceGenMorphData::IsNiGeometry   bsfacegenmorphdata.h:59
namespace f4m_140685030 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiGeometry(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685030

// @f4 0x140685030
// BSFaceGenMorphData::IsNiTriBasedGeom   bsfacegenmorphdata.h:59
namespace f4m_140685040 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiTriBasedGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685040

// @f4 0x140685040
// BSFaceGenMorphData::IsNiTriShape   bsfacegenmorphdata.h:59
namespace f4m_140685050 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685050

// @f4 0x140685050
// BSFaceGenMorphData::IsNode   bsfacegenmorphdata.h:59
namespace f4m_140685060 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685060

// @f4 0x140685060
// BSFaceGenMorphData::IsNode   bsfacegenmorphdata.h:59
namespace f4m_140685070 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNode_2(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685070

// @f4 0x140685070
// BSFaceGenMorphData::IsParticleSystem   bsfacegenmorphdata.h:59
namespace f4m_140685080 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsParticleSystem(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685080

// @f4 0x140685080
// BSFaceGenMorphData::IsParticlesGeom   bsfacegenmorphdata.h:59
namespace f4m_140685090 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsParticlesGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685090

// @f4 0x140685090
// BSFaceGenMorphData::IsSegmentedTriShape   bsfacegenmorphdata.h:59
namespace f4m_1406850a0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSegmentedTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850a0

// @f4 0x1406850a0
// BSFaceGenMorphData::IsSubIndexTriShape   bsfacegenmorphdata.h:59
namespace f4m_1406850b0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSubIndexTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850b0

// @f4 0x1406850b0
// BSFaceGenMorphData::IsSwitchNode   bsfacegenmorphdata.h:59
namespace f4m_1406850c0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSwitchNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850c0

// @f4 0x1406850c0
// BSFaceGenMorphData::IsTriShape   bsfacegenmorphdata.h:59
namespace f4m_1406850d0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850d0

// @f4 0x1406850d0
// BSFaceGenMorphData::IsTriStrips   bsfacegenmorphdata.h:59
namespace f4m_1406850e0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsTriStrips(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850e0

// @f4 0x1406850e0
// BSFaceGenMorphData::IsbhkNPCollisionObject   bsfacegenmorphdata.h:59
namespace f4m_1406850f0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsbhkNPCollisionObject(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850f0

// @f4 0x140685100
// FffTriMorphS::QName   trifileio.hpp:232
namespace f4m_140685110 {
// Returns the object itself.
void* FffTriMorphS_QName(void* self) { return self; }
}   // namespace f4m_140685110

// @f4 0x140685110
// BSResource::ID::Set   bsresourceid.h:143
namespace f4m_140685120 {
void BSResource_ID_GenerateFromPath(void* apThis);

void* BSResource_ID_Set(void* apThis)
{
	BSResource_ID_GenerateFromPath(apThis);
	return apThis;
}
}   // namespace f4m_140685120
