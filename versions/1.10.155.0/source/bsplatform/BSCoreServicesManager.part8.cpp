#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425da070
// BSPlatform::BSCoreServicesManager::BSCoreServicesManager   bscoreservicesmanager.cpp:59
namespace f4m_1425da080 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace f4m_1425da080

// @f4 0x1425da090
// BSPlatform::BSCoreServicesManager::~BSCoreServicesManager   bscoreservicesmanager.cpp:66
namespace f4m_1425da0a0 {
struct TriggerEnterEventSink;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct ManagedBlock_1425da0a0
{
    uint64_t unk00;      
    uint32_t count;      
    uint32_t unk0c;      
    void* payload;       
};

void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void BSPlatform_BSCoreServicesManager_dtor(ManagedBlock_1425da0a0* object)
{
    uint32_t* countSlot = &object->count;
    *countSlot = 0;
    void* payload = object->payload;
    if (payload != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, (TriggerEnterEventSink*)payload, false);
        object->payload = 0;
    }
}
}   // namespace f4m_1425da0a0

// @f4 0x1425da100
// BSPlatform::BSCoreServicesManager::Initialize   bscoreservicesmanager.cpp:74
namespace f4m_1425da110 {
// The caller's object as this setter sees it.
struct ValueHolder {
    void *unk000;     // +0x00
    uint32_t unk008;  // +0x08
};

void BSPlatform_BSCoreServicesManager_Initialize(ValueHolder *self, uint32_t value)
{
    self->unk008 = value;
}
}   // namespace f4m_1425da110
