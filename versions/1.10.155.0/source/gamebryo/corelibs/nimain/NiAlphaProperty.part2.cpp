#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x141bab170
// NiAlphaProperty::IsEqual   nialphaproperty.cpp:79
namespace f4m_141bab180 {
// src: RTTI (.?AVNiAlphaProperty@@); fields from this function, flag layout from the modding community (Gamebryo)
class NiAlphaProperty {
public:
    virtual ~NiAlphaProperty();

    bool GetAlphaBlending() const { return (flags & 0x0001) != 0; }
    uint16_t GetSrcBlendMode() const { return (flags & 0x001e) >> 1; }
    uint16_t GetDestBlendMode() const { return (flags & 0x01e0) >> 5; }
    bool GetAlphaTesting() const { return (flags & 0x0200) != 0; }
    uint16_t GetTestMode() const { return (flags & 0x1c00) >> 10; }
    bool GetNoSorter() const { return (flags & 0x2000) != 0; }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t flags;       // 28
    uint8_t testRef;      // 2A
};

bool NiProperty_IsEqual(NiAlphaProperty* property, NiAlphaProperty* other);  // NiProperty::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiAlphaProperty) and RTTI. Equal when the property
// base is equal and every alpha setting matches.
bool IsEqual(NiAlphaProperty* property, NiAlphaProperty* other)
{
    if (!NiProperty_IsEqual(property, other)) {
        return false;
    }
    if (property->GetAlphaBlending() != other->GetAlphaBlending() ||
        property->GetSrcBlendMode() != other->GetSrcBlendMode() ||
        property->GetDestBlendMode() != other->GetDestBlendMode() ||
        property->GetAlphaTesting() != other->GetAlphaTesting() ||
        property->GetTestMode() != other->GetTestMode() ||
        property->testRef != other->testRef ||
        property->GetNoSorter() != other->GetNoSorter()) {
        return false;
    }
    return true;
}
}   // namespace f4m_141bab180

// @f4 0x141bab220
// NiAlphaProperty::CreateObject   nialphaproperty.cpp:50
namespace f4m_141bab230 {
// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// Memory-manager state and the block it hands out.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool flags);
extern "C" void NiObjectNET_ctor(void* object);

// The vtable of the object that is created.  src: RTTI (NiAlphaProperty)
extern "C" char DAT_142c5e0f8[];

// A NiObjectNET-derived render property.  src: RTTI (NiAlphaProperty)
struct NiAlphaProperty
{
    void* m_pVtable;        // +0x00
    uint8_t m_unknown08[0x20];
    uint16_t m_usField28;   // +0x28
    uint8_t m_ucField2a;    // +0x2a
};

// Saves the thread flag for the duration of the call.  src: reasoned name
struct ThreadFlagGuard
{
    int32_t m_saved;
};

// Creates an alpha-blending property with the thread marked busy.  src: reasoned name
NiAlphaProperty* NiAlphaProperty_CreateObject()
{
    ThreadFlagGuard guard;
    guard.m_saved = etMemContextS;
    etMemContextS = 0x3b;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    NiAlphaProperty* property = (NiAlphaProperty*)MemoryManager_Allocate(DAT_1438cc980, 0x30, 0, 0);
    if (property)
    {
        NiObjectNET_ctor(property);
        property->m_pVtable = DAT_142c5e0f8;
        uint8_t* fields = (uint8_t*)property + 0x28;
        *(uint16_t*)fields = 0xec;
        fields[2] = 0;

        etMemContextS = guard.m_saved;
        return property;
    }

    etMemContextS = guard.m_saved;
    return NULL;
}
}   // namespace f4m_141bab230

// @f4 0x142aeefb0
// `dynamic initializer for 'NiAlphaProperty::ms_RTTI''   nialphaproperty.cpp:20
namespace f4m_142aeefc0 {
// Run-time type information of a Gamebryo class: its name and the information of its base class.
struct NiRTTI;

NiRTTI* NiRTTI_ctor(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// NiAlphaProperty's type information (the object NiAlphaProperty::GetRTTI returns), and its base class's.
extern NiRTTI NiAlphaProperty_ms_RTTI;
extern NiRTTI NiProperty_ms_RTTI;

// Static initializer of the NiAlphaProperty type information.
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiAlphaProperty_ms_RTTI, "NiAlphaProperty", &NiProperty_ms_RTTI);
}
}   // namespace f4m_142aeefc0

// @f4 0x142aeefd0
// `dynamic initializer for 'NiAlphaProperty::ms_spDefault''   nialphaproperty.cpp:22
namespace f4m_142aeefe0 {
void destroy_ms_spDefault();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ms_spDefault()
{
    atexit_f(destroy_ms_spDefault);
}
}   // namespace f4m_142aeefe0

// @f4 0x142bfe050
// `dynamic atexit destructor for 'NiAlphaProperty::ms_spDefault''
namespace f4m_142bfe060 {
struct RefObject_142bfe060
{
    virtual ~RefObject_142bfe060();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bfe060* NiAlphaProperty_ms_spDefault;

void destroy_ms_spDefault()
{
    RefObject_142bfe060* object = NiAlphaProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bfe060
