#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c46270
// NiSequenceStreamHelper::CreateObject   nisequencestreamhelper.cpp:25
namespace f4m_141c46280 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e23d78[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiObjectNET_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c46280 {
    uint32_t prev;
    AutoTag_141c46280(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c46280() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c46280 {
    void* vtbl;
};

static inline void* GetMemMgr_141c46280() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiSequenceStreamHelper instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiSequenceStreamHelper_141c46280()
{
    AutoTag_141c46280 guard(0x74);
    CreatedObj_141c46280* obj = (CreatedObj_141c46280*)MemoryManager_Allocate(GetMemMgr_141c46280(), 0x28, 0, false);
    if (obj) {
        NiObjectNET_ctor(obj);
        obj->vtbl = DAT_142e23d78;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c46280

// @f4 0x142af1cc0
// `dynamic initializer for 'NiSequenceStreamHelper::ms_RTTI''   nisequencestreamhelper.cpp:20
namespace f4m_142af1cd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSequenceStreamHelper_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSequenceStreamHelper type by name.  src: STRING "NiSequenceStreamHelper"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiSequenceStreamHelper_ms_RTTI, "NiSequenceStreamHelper", &NiObjectNET_ms_RTTI);
}
}   // namespace f4m_142af1cd0
