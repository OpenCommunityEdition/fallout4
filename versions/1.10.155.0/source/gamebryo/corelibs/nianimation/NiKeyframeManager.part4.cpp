#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c3b3a0
// NiKeyframeManager::LinkObject   nikeyframemanager.cpp:115
namespace f4m_141c3b3b0 {
uint64_t NiTimeController_LinkObject();
uint64_t NiStream_GetNumberOfLinkIDs(uint64_t);
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NiTStringTemplateMap_SetAt(uint64_t, uint64_t, uint64_t);

uint64_t NiKeyframeManager_LinkObject(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    NiTimeController_LinkObject();
    const uint64_t callResult241 = NiStream_GetNumberOfLinkIDs(arg2);
    if (static_cast<uint32_t>(callResult241) == 0) {
        return callResult241;
    } else {
        uint64_t loopValue1 = static_cast<uint64_t>(static_cast<uint32_t>(callResult241));
        for (;;) {
            const uint64_t callResult431 = NiStream_GetObjectFromLinkID(arg2);
            outputValue1 = callResult431;
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult431 + 0x10);
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult431)->value);
            const uint64_t callResult701 = NiTStringTemplateMap_SetAt(arg1 + 0x48, value531, reinterpret_cast<uintptr_t>(&outputValue1));
            loopValue1 = (loopValue1 - 1);
            if (loopValue1 != 0) {
                continue;
            } else {
                return callResult701;
            }
        }
    }
}
}   // namespace f4m_141c3b3b0

// @f4 0x141c3b410
// NiKeyframeManager::RegisterStreamables   nikeyframemanager.cpp:140
namespace f4m_141c3b420 {
void NiTimeController_RegisterStreamables();

void NiKeyframeManager_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c3b420

// @f4 0x141c3b420
// NiKeyframeManager::SaveBinary   nikeyframemanager.cpp:146
namespace f4m_141c3b430 {
void NiTimeController_SaveBinary();

void NiKeyframeManager_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}
}   // namespace f4m_141c3b430

// @f4 0x141c3b430
// NiKeyframeManager::IsEqual   nikeyframemanager.cpp:152
namespace f4m_141c3b440 {
void NiTimeController_IsEqual();

void NiKeyframeManager_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}
}   // namespace f4m_141c3b440

// @f4 0x141c3b4d0
// NiKeyframeManager::NiKeyframeManager   nikeyframemanager.cpp:29
namespace f4m_141c3b4e0 {
uint64_t NiTimeController_ctor();
uint64_t NiMalloc_f(uint32_t);
uint64_t memset_f(uint64_t, uint32_t, uint64_t);

extern unsigned char DAT_142e22388[];
extern unsigned char DAT_142e22288[];
extern unsigned char DAT_142e22348[];

uint64_t NiKeyframeManager_ctor(uint64_t arg1)
{
    NiTimeController_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e22388);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0x25;
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = reinterpret_cast<uintptr_t>(DAT_142e22288);
    const uint64_t callResult2 = NiMalloc_f(0x128);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x50);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = callResult2;
    memset_f(callResult2, 0, (static_cast<uint64_t>(value7) << 3));
    *reinterpret_cast<uint8_t*>(arg1 + 0x68) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = reinterpret_cast<uintptr_t>(DAT_142e22348);
    return arg1;
}
}   // namespace f4m_141c3b4e0

// @f4 0x141c3b540
// NiKeyframeManager::TargetIsRequiredType   nikeyframemanager.cpp:33
namespace f4m_141c3b550 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiKeyframeManager_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c3b550

// @f4 0x141c3b630
// NiKeyframeManager::Add   nikeyframemanager.cpp:57
namespace f4m_141c3b640 {
extern "C" void NiTStringTemplateMap_SetAt(void* container, void* value, void** ref);

// src: reasoned name
struct RefObject
{
    uint8_t  m_auGap00[8];
    long     m_nRefCount;   // 0x08
    uint8_t  m_auGap0c[4];
    void*    m_pField10;    // 0x10
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x48];
    uint8_t m_kField48[8];  // 0x48
};

// src: reasoned name — adds a referenced value to the container at +0x48.
bool NiKeyframeManager_Add(Self* self, RefObject* object)
{
    void* value = object->m_pField10;
    RefObject* ref = object;
    _InterlockedIncrement(&object->m_nRefCount);
    NiTStringTemplateMap_SetAt(&self->m_kField48, value, (void**)&ref);
    return true;
}
}   // namespace f4m_141c3b640

// @f4 0x141c3b660
// CreateNS_NiKeyframeManager::Create   nikeyframemanager.cpp:67
namespace f4m_141c3b670 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiKeyframeManager_CreateObject();

void CreateNS_NiKeyframeManager_Create(void)
{
    NiKeyframeManager_CreateObject();
    return;
}
}   // namespace f4m_141c3b670

// @f4 0x141c3bbf0
// NiKeyframeManager::`scalar deleting destructor'
namespace f4m_141c3bc00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void NiTStringTemplateMap_dtor(void* ptr);
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiKeyframeManager_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    NiTStringTemplateMap_dtor(self + 72);
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141c3bc00

// @f4 0x141c3bf70
// NiSequence::SetName   nisequence.inl:42
namespace f4m_141c3bf80 {
// src: PC_PDB_2019 0x141c3bf80 (NiSequence::SetName, NiKeyframeManager.cpp)

void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);

class NiSequence : public NiObject
{
protected:
    void SetName(const char* apcName);

    char* m_pcName;
};

void NiSequence::SetName(const char* apcName)
{
    NiFree(m_pcName);
    m_pcName = 0;
    if (apcName)
    {
        size_t stLen = strlen(apcName) + 1;
        m_pcName = (char*)NiMalloc(stLen);
        strcpy_s(m_pcName, stLen, apcName);
    }
}
}   // namespace f4m_141c3bf80

// @f4 0x142af1800
// `dynamic initializer for 'NiKeyframeManager::ms_RTTI''   nikeyframemanager.cpp:23
namespace f4m_142af1810 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiKeyframeManager_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiKeyframeManager type by name.  src: STRING "NiKeyframeManager"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiKeyframeManager_ms_RTTI, "NiKeyframeManager", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af1810
