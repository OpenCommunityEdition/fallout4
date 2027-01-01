#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14010a010
// TESWorldSpace::GetWaterEnvMapName   tesworldspace.h:265
namespace f4m_14010a020 {
struct Obj { char m_pad[1]; };
Obj* TESWorldSpace_GetWaterEnvMapName(Obj* self) { return (Obj*)((char*)self + 0x250); }
}   // namespace f4m_14010a020

// @f4 0x14010a020
// Sky::GetWindAngle   sky.h:492
namespace f4m_14010a030 {
struct Obj {
    char m_pad_0x0[0x320];
    float m_value;
};

float Sky_GetWindAngle(Obj* self) { return self->m_value; }
}   // namespace f4m_14010a030

// @f4 0x14010a030
// Sky::GetWindSpeed   sky.h:491
namespace f4m_14010a040 {
struct Obj {
    char m_pad_0x0[0x31c];
    float m_value;
};

float Sky_GetWindSpeed(Obj* self) { return self->m_value; }
}   // namespace f4m_14010a040

// @f4 0x14010a040
// NiCamera::GetWorldDirection   nicamera.inl:23
namespace f4m_14010a050 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword70To0And74To4And78To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[28];
    dest[1] = src[29];
    dest[2] = src[30];
    return dest;
}
}   // namespace f4m_14010a050

// @f4 0x14010a830
// BGSDefaultObject::KillSDM   bgsdefaultobject.h:47
namespace f4m_14010a840 {
extern "C" {
extern BSTArrayHeapAllocator* BGSDefaultObject_pAllObjectsA;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, uint32_t flags);
}

// src: reasoned name
void DestroyGlobalHeapArray()
{
    BSTArrayHeapAllocator* allocator = BGSDefaultObject_pAllObjectsA;
    if (allocator) {
        if (allocator->data) {
            allocator->Deallocate();
            reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
        }

        BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(allocator + 1));
        BSTArrayHeapAllocator_dtor(allocator);

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, allocator, 0);
        BGSDefaultObject_pAllObjectsA = 0;
    }
}
}   // namespace f4m_14010a840

// @f4 0x14010aa30
// TESObjectCELL::MarkerNode   tesobjectcell.h:1284
namespace f4m_14010aa40 {
extern "C" void* TESObjectCELL_Get3D();

extern "C" void* TESObjectCELL_MarkerNode()
{
    uint8_t* obj = static_cast<uint8_t*>(TESObjectCELL_Get3D());
    if (obj != nullptr && static_cast<uint16_t>(1) < *reinterpret_cast<uint16_t*>(obj + 0x132)) {
        uint8_t* arr = *reinterpret_cast<uint8_t**>(obj + 0x128);
        return *reinterpret_cast<void**>(arr + 8);
    }
    return nullptr;
}
}   // namespace f4m_14010aa40
