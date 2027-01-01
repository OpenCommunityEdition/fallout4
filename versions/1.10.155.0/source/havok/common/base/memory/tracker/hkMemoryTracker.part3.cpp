#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141ac3400
// hkMemoryTracker::isBasicType   hkmemorytracker.cpp:68
namespace f4m_141ac3410 {
void* hkMemoryTracker_findTypeDefinition(void* a1, void* a2);

struct ResultFlag_141ac3410
{
    uint8_t value;      
};

struct Object_141ac3410
{
    char unk00[0x13];   
    uint8_t check;      
};

ResultFlag_141ac3410* hkMemoryTracker_isBasicType(void* a1, ResultFlag_141ac3410* flag, void* a2)
{
    Object_141ac3410* entry = (Object_141ac3410*)hkMemoryTracker_findTypeDefinition(a1, a2);
    if (entry == 0) {
        flag->value = 0;
    } else {
        flag->value = (entry->check == 0);
    }
    return flag;
}
}   // namespace f4m_141ac3410

// @f4 0x141ac3440
// hkMemoryTracker::findClassDefinition   hkmemorytracker.cpp:79
namespace f4m_141ac3450 {
extern uint64_t hkMemoryTracker_findTypeDefinition(void);

int64_t hkMemoryTracker_findClassDefinition(void)
{
  int64_t value1;

  value1 = hkMemoryTracker_findTypeDefinition();
  if ((value1 == 0) || (*(char *)(value1 + 0x13) != '\x01')) {
    value1 = 0;
  }
  return value1;
}
}   // namespace f4m_141ac3450

// @f4 0x141ac3470
// hkMemoryTracker::findClassDefinition   hkmemorytracker.cpp:89
namespace f4m_141ac3480 {
typedef uint64_t (*Callback0R)(void);

int64_t hkMemoryTracker_findClassDefinition_2(int64_t *argument1)
{
  int64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x40)))();
  if ((value1 == 0) || (*(char *)(value1 + 0x13) != '\x01')) {
    value1 = 0;
  }
  return value1;
}
}   // namespace f4m_141ac3480

// @f4 0x141ac34a0
// hkMemoryTracker::getInstance   hkmemorytracker.cpp:33
namespace f4m_141ac34b0 {
extern void* hkMemoryTracker_s_singleton;
extern void* dummy_f;
extern uint32_t DAT_145b0d120;
extern uint8_t getInstance_5_destroy_dummy;
extern void* DAT_142e08968;

void atexit_f(void* object);

void* hkMemoryTracker_getInstance()
{
    void* result = hkMemoryTracker_s_singleton;
    if (result == 0)
    {
        if ((DAT_145b0d120 & 1) == 0)
        {
            DAT_145b0d120 |= 1;
            dummy_f = &DAT_142e08968;
            atexit_f(&getInstance_5_destroy_dummy);
        }
        result = &dummy_f;
    }
    return result;
}
}   // namespace f4m_141ac34b0

// @f4 0x141ac3550
// hkDummyMemoryTrackerImpl::`scalar deleting destructor'
namespace f4m_141ac3560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e088f8[];

Object* hkDummyMemoryTrackerImpl_scalar_deleting_destructor(Object* apArg1)
{
    apArg1->m0 = DAT_142e088f8;
    return apArg1;
}
}   // namespace f4m_141ac3560

// @f4 0x141ac3560
// hkMemoryTracker::`scalar deleting destructor'
namespace f4m_141ac3570 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e088f8[];

Object* hkMemoryTracker_scalar_deleting_destructor(Object* apArg1)
{
    apArg1->m0 = DAT_142e088f8;
    return apArg1;
}
}   // namespace f4m_141ac3570

// @f4 0x141ac3570
// hkDummyMemoryTrackerImpl::addTypeDefinition   hkmemorytracker.cpp:24
namespace f4m_141ac3580 {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_addTypeDefinition() {
}
}   // namespace f4m_141ac3580

// @f4 0x141ac3580
// hkDummyMemoryTrackerImpl::clearTypeDefinitions   hkmemorytracker.cpp:27
namespace f4m_141ac3590 {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_clearTypeDefinitions() {
}
}   // namespace f4m_141ac3590

// @f4 0x141ac3590
// hkDummyMemoryTrackerImpl::findTypeDefinition   hkmemorytracker.cpp:25
namespace f4m_141ac35a0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkDummyMemoryTrackerImpl_findTypeDefinition();
};

int BGSActionData::hkDummyMemoryTrackerImpl_findTypeDefinition() {
    return 0;
}
}   // namespace f4m_141ac35a0

// @f4 0x141ac35a0
// hkMemoryTracker::getClassType   hkmemorytracker.h:112
namespace f4m_141ac35b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMemoryTracker_getClassType();
};

int BGSActionData::hkMemoryTracker_getClassType() {
    return 0;
}
}   // namespace f4m_141ac35b0

// @f4 0x141ac35b0
// hkDummyMemoryTrackerImpl::getTypeDefinitions   hkmemorytracker.cpp:26
namespace f4m_141ac35c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkDummyMemoryTrackerImpl_getTypeDefinitions();
};

int BGSActionData::hkDummyMemoryTrackerImpl_getTypeDefinitions() {
    return 0;
}
}   // namespace f4m_141ac35c0

// @f4 0x141ac35c0
// hkDummyMemoryTrackerImpl::onDeleteObject   hkmemorytracker.cpp:21
namespace f4m_141ac35d0 {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onDeleteObject() {
}
}   // namespace f4m_141ac35d0

// @f4 0x141ac35d0
// hkDummyMemoryTrackerImpl::onDeleteRaw   hkmemorytracker.cpp:23
namespace f4m_141ac35e0 {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onDeleteRaw() {
}
}   // namespace f4m_141ac35e0

// @f4 0x141ac35e0
// hkDummyMemoryTrackerImpl::onDeleteReferencedObject   hkmemorytracker.cpp:19
namespace f4m_141ac35f0 {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onDeleteReferencedObject() {
}
}   // namespace f4m_141ac35f0

// @f4 0x141ac35f0
// hkDummyMemoryTrackerImpl::onNewObject   hkmemorytracker.cpp:20
namespace f4m_141ac3600 {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onNewObject() {
}
}   // namespace f4m_141ac3600

// @f4 0x141ac3600
// hkDummyMemoryTrackerImpl::onNewRaw   hkmemorytracker.cpp:22
namespace f4m_141ac3610 {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onNewRaw() {
}
}   // namespace f4m_141ac3610

// @f4 0x141ac3610
// hkDummyMemoryTrackerImpl::onNewReferencedObject   hkmemorytracker.cpp:18
namespace f4m_141ac3620 {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onNewReferencedObject() {
}
}   // namespace f4m_141ac3620

// @f4 0x142bfcb30
// `hkMemoryTracker::getInstance'::`5'::`dynamic atexit destructor for 'dummy''
namespace f4m_142bfcb40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e088f8;
extern void* dummy_f;

void getInstance_5_destroy_dummy_2()
{
    dummy_f = &DAT_142e088f8;
}
}   // namespace f4m_142bfcb40
