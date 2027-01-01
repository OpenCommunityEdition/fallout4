#include "f4_common.h"
#include "BSTArray.h"
#include "BSExtraData.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "NiObject.h"
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <memory>

// @f4 0x1400424a0
// BSExtraData::BSExtraData   extradatalist.h:732
namespace f4m_1400424a0 {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// src: RTTI for BSExtraData; constructs an entry in the supplied storage.
BSExtraData* ConstructExtraData(BSExtraData& storage, uint8_t type)
{
    storage.BSExtraData::BSExtraData(type);
    return &storage;
}
}   // namespace f4m_1400424a0

// @f4 0x140042e90
// BSExtraData::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_140042e90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* BSExtraData_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140042e90
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x140043ce0
// ExtraDataList::QReadWriteLock   extradatalist.h:1860
namespace f4m_140043ce0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* ExtraDataList_QReadWriteLock(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_140043ce0

// @f4 0x140043d80
// TESRace::QUseSubsegmentDamage   tesrace.h:526
namespace f4m_140043d80 {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned TESRace_QUseSubsegmentDamage(Obj* self) { return (self->m_value >> 12) & 1; }
}   // namespace f4m_140043d80

// @f4 0x1429a2670
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a2680 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a2680

// @f4 0x1429a26b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a26c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a26c0

// @f4 0x1429a26d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a26e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a26e0
