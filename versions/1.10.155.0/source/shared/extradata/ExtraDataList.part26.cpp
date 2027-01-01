#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <type_traits>
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <cstdint>
#include <atomic>
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSFixedString.h"
#include <emmintrin.h>

// @f4 0x14007fd70
// BSExtraData::Compare   extradatalist.cpp:260
namespace f4m_14007fd70 {
struct ExtraData {
    virtual void slot0();
    virtual bool isEqual();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
};

bool BSExtraData_Compare(ExtraData* self, ExtraData* other)
{
    if (other && self->type == other->type)
        return self->isEqual();
    return true;
}
}   // namespace f4m_14007fd70

// @f4 0x14007fd90
// BSExtraData::CompareImpl   extradatalist.cpp:272
namespace f4m_14007fd90 {
// Always false (a trivial override).
bool BSExtraData_CompareImpl()
{
    return false;
}
}   // namespace f4m_14007fd90

// @f4 0x14007fda0
// BSExtraData::CompareForUI   extradatalist.cpp:2699
namespace f4m_14007fda0 {
struct ExtraData {
    virtual void slot0();
    virtual bool isEqual();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
};

bool BSExtraData_CompareForUI(ExtraData* self, ExtraData* other)
{
    if (other && self->type == other->type)
        return self->isEqual();
    return true;
}
}   // namespace f4m_14007fda0

// @f4 0x140080480
// BaseExtraList::RemoveExtra   extradatalist.cpp:680
namespace f4m_140080480 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
uint64_t BaseExtraList_UnlinkExtra(uint64_t, uint64_t);

void BaseExtraList_RemoveExtra(uint64_t argument1,int64_t argument2,char argument3)



{

  uint64_t *value1;

  

  if (((argument2 != 0) &&

      (value1 = (uint64_t *)BaseExtraList_UnlinkExtra((uint64_t)(argument1),(uint64_t)(*(uint8_t *)(argument2 + 0x12))),

      value1 != (uint64_t *)0x0)) && (argument3 != '\0')) {

    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(1));

  }

  return;

}
}   // namespace f4m_140080480

// @f4 0x140080710
// BaseExtraList::HasExtra   extradatalist.cpp:512
namespace f4m_140080710 {
struct BitSet {
    char pad10[0x10];
    uint8_t* data;
};

bool BaseExtraList_HasExtra(BitSet* self, uint8_t index)
{
    uint8_t* d = self->data;
    bool result = false;
    if (d) {
        uint32_t byte = index >> 3;
        if (byte < 0x1b)
            result = (d[byte] & (1u << (index & 7))) != 0;
    }
    return result;
}
}   // namespace f4m_140080710

// @f4 0x1400828b0
// ExtraDataList::CompareListForContainer   extradatalist.cpp:2639
namespace f4m_1400828b0 {
void ExtraDataList_CompareList(void*, void*, void (*)());
void ComparisonQualifiers_ContainerQualifier();

void ExtraDataList_CompareListForContainer(void* apArg1, void* apArg2)
{
    ExtraDataList_CompareList(apArg1, apArg2, ComparisonQualifiers_ContainerQualifier);
}
}   // namespace f4m_1400828b0

// @f4 0x1400828d0
// ExtraDataList::CompareListForUI   extradatalist.cpp:2647
namespace f4m_1400828d0 {
void ExtraDataList_CompareList(void*, void*, void (*)());
void ComparisonQualifiers_UIQualifier();

void ExtraDataList_CompareListForUI(void* apArg1, void* apArg2)
{
    ExtraDataList_CompareList(apArg1, apArg2, ComparisonQualifiers_UIQualifier);
}
}   // namespace f4m_1400828d0

// @f4 0x140086e60
// ExtraDataList::SetHealth   extradatalist.cpp:6781
namespace f4m_140086e60 {
// Resolves the source object for the request.  src: reasoned name
extern "C" void* ExtraDataList_GetInstanceData(void* owner);
// Counts the uses of the resolved object.  src: reasoned name
extern "C" uint32_t TESHealthForm_GetFormHealth(void* request, void* object);
// Applies the computed volume scale to the owner.  src: reasoned name
extern "C" void ExtraDataList_SetHealthPerc(void* owner, float scale);

// Scales the requested volume by the object's use count, when it has one.
// src: reasoned name
void ScaleVolumeByUseCount(void* owner, void* request, float volume)
{
    void* object = ExtraDataList_GetInstanceData(owner);
    uint32_t count = TESHealthForm_GetFormHealth(request, object);

    if (count != 0) {
        float scale = volume / (float)count;
        ExtraDataList_SetHealthPerc(owner, scale);
    }
}
}   // namespace f4m_140086e60

// @f4 0x14008a740
// ExtraDataList::GetFromAlias   extradatalist.cpp:14359
namespace f4m_14008a740 {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFromAlias type and the extra-data presence test.
bool ContainsFromAliasExtraData(const ExtraDataList* list)
{
    const unsigned char fromAliasType = 0x95;
    return ExtraDataList_HasExtra(list, fromAliasType);
}
}   // namespace f4m_14008a740

// @f4 0x14008b220
// ExtraDataList::HasLeveledItem   extradatalist.cpp:6253
namespace f4m_14008b220 {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLevelItem type and the extra-data presence test.
bool ContainsLevelItemExtraData(const ExtraDataList* list)
{
    const unsigned char levelItemType = 0x2e;
    return ExtraDataList_HasExtra(list, levelItemType);
}
}   // namespace f4m_14008b220

// @f4 0x14008f810
// ExtraDataList::HasLevCreaCalced   extradatalist.cpp:10843
namespace f4m_14008f810 {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLeveledCreature type and the extra-data presence test.
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list)
{
    const unsigned char leveledCreatureType = 0x2d;
    return ExtraDataList_HasExtra(list, leveledCreatureType);
}
}   // namespace f4m_14008f810

// @f4 0x14008fc90
// ExtraDataList::HasBadPosition   extradatalist.cpp:15732
namespace f4m_14008fc90 {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kBadPosition type and the extra-data presence test.
bool ContainsBadPositionExtraData(const ExtraDataList* list)
{
    const unsigned char badPositionType = 0x93;
    return ExtraDataList_HasExtra(list, badPositionType);
}
}   // namespace f4m_14008fc90

// @f4 0x140096170
// ExtraDataList::GetStartingAnglePtr   extradatalist.cpp:7271
namespace f4m_140096170 {
extern void* ExtraDataList_SetStartingPositionPtr();

void* ExtraDataList_GetStartingAnglePtr()
{
    return (char*)ExtraDataList_SetStartingPositionPtr() + 0x24;
}
}   // namespace f4m_140096170

// @f4 0x140096190
// ExtraDataList::GetStartingLocationPtr   extradatalist.cpp:7279
namespace f4m_140096190 {
extern void* ExtraDataList_SetStartingPositionPtr();

void* ExtraDataList_GetStartingLocationPtr()
{
    return (char*)ExtraDataList_SetStartingPositionPtr() + 0x18;
}
}   // namespace f4m_140096190

// @f4 0x1400979a0
// ExtraDataList::GetIgnoredBySandbox   extradatalist.cpp:14905
namespace f4m_1400979a0 {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kIgnoredBySandbox type and the extra-data presence test.
bool ContainsIgnoredBySandboxExtraData(const ExtraDataList* list)
{
    const unsigned char ignoredBySandboxType = 0x7c;
    return ExtraDataList_HasExtra(list, ignoredBySandboxType);
}
}   // namespace f4m_1400979a0

// @f4 0x1400a2110
// ExtraPrimitive::~ExtraPrimitive   extradatalist.cpp:10100
namespace f4m_1400a2110 {
// The primitive an ExtraPrimitive owns (deleted through its virtual destructor).
struct ExtraPrimitiveShape
{
	virtual ~ExtraPrimitiveShape();
};

// The vtables of ExtraPrimitive and of its base BSExtraData.
extern const void* DAT_142c525c8;
extern const void* DAT_142c4bdf0;

// ExtraPrimitive's layout: BSExtraData (vtable, next, type) then the owned primitive at +0x18.
struct ExtraPrimitiveLayout
{
	const void* m_vtable;
	void* m_next;
	void* m_type;
	ExtraPrimitiveShape* m_primitive;

	void ExtraPrimitive_dtor();
};

// ExtraPrimitive's destructor, written out because the target must carry the FUN_ name: deletes the owned
// primitive, then leaves the object as a BSExtraData.
void ExtraPrimitiveLayout::ExtraPrimitive_dtor()
{
	m_vtable = &DAT_142c525c8;
	delete m_primitive;
	m_vtable = &DAT_142c4bdf0;
}
}   // namespace f4m_1400a2110

// @f4 0x1400a2310
// ComparisonQualifiers::ContainerQualifier   extradatalist.cpp:2576
namespace f4m_1400a2310 {
// src: reasoned name (the filter ExtraDataList::CompareListForContainer hands to CompareList)
// Tells whether this kind of extra data counts when two items in a container are compared.
bool ShouldCompareForContainer(const BSExtraData* extra)
{
    bool counts = true;
    if (extra->cEtype == 0x24 || extra->cEtype == 0x49 || extra->cEtype == 0x70)
        counts = false;
    return counts;
}
}   // namespace f4m_1400a2310

// @f4 0x1400afbb0
// ExtraPrimitive::`scalar deleting destructor'
namespace f4m_1400afbb0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

class ExtraPrimitive {
public:
    virtual ~ExtraPrimitive() {}
    char pad[0x10];
    void* p18;
    ExtraPrimitive(uint32_t b) {
        if (p18)
            delete (ExtraPrimitive*)p18;
    }
};

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint32_t b) {
        if (b & 1) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
        }
    }
};

BSExtraData* ExtraPrimitive_scalar_deleting_destructor(BSExtraData* self, uint32_t b)
{
    ((ExtraPrimitive*)self)->ExtraPrimitive::ExtraPrimitive(b);
    self->BSExtraData::BSExtraData(b);
    return self;
}
}   // namespace f4m_1400afbb0

// @f4 0x1400b06c0
// `anonymous namespace'::SearchLinkedRefChildrenFunctor::`scalar deleting destructor'
namespace f4m_1400b06c0 {
struct MemoryManager;
struct SearchLinkedRefChildrenFunctor
{
    const void* vtable;

    SearchLinkedRefChildrenFunctor* SearchLinkedRefChildrenFunctor_scalar_deleting_destructor(uint32_t deletionFlags);
};

extern const char DAT_142c51f90;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

SearchLinkedRefChildrenFunctor* SearchLinkedRefChildrenFunctor::SearchLinkedRefChildrenFunctor_scalar_deleting_destructor(
    uint32_t deletionFlags)
{
    vtable = &DAT_142c51f90;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400b06c0

// @f4 0x1400b0770
// `anonymous namespace'::VoiceTypeFinder::`scalar deleting destructor'
namespace f4m_1400b0770 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c51f78;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* VoiceTypeFinder_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c51f78;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400b0770
