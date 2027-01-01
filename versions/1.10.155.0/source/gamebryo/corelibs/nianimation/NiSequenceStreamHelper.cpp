#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c46220
// NiSequenceStreamHelper::LoadBinary   nisequencestreamhelper.cpp:28
namespace f4m_141c46230 {
void NiObjectNET_LoadBinary();

void NiSequenceStreamHelper_LoadBinary(void)
{
    NiObjectNET_LoadBinary();
    return;
}
}   // namespace f4m_141c46230

// @f4 0x141c46230
// NiSequenceStreamHelper::LinkObject   nisequencestreamhelper.cpp:33
namespace f4m_141c46240 {
void NiObjectNET_LinkObject();

void NiSequenceStreamHelper_LinkObject(void)
{
    NiObjectNET_LinkObject();
    return;
}
}   // namespace f4m_141c46240

// @f4 0x141c46240
// NiSequenceStreamHelper::RegisterStreamables   nisequencestreamhelper.cpp:38
namespace f4m_141c46250 {
void NiObjectNET_RegisterStreamables();

void NiSequenceStreamHelper_RegisterStreamables(void)
{
    NiObjectNET_RegisterStreamables();
    return;
}
}   // namespace f4m_141c46250

// @f4 0x141c46250
// NiSequenceStreamHelper::SaveBinary   nisequencestreamhelper.cpp:43
namespace f4m_141c46260 {
void NiObjectNET_SaveBinary();

void NiSequenceStreamHelper_SaveBinary(void)
{
    NiObjectNET_SaveBinary();
    return;
}
}   // namespace f4m_141c46260

// @f4 0x141c46260
// NiSequenceStreamHelper::IsEqual   nisequencestreamhelper.cpp:48
namespace f4m_141c46270 {
void NiObjectNET_IsEqual();

void NiSequenceStreamHelper_IsEqual(void)
{
    NiObjectNET_IsEqual();
    return;
}
}   // namespace f4m_141c46270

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

// @f4 0x141c46320
// CreateNS_NiSequenceStreamHelper::Create   nisequencestreamhelper.cpp:25
namespace f4m_141c46330 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiSequenceStreamHelper_CreateObject();

void CreateNS_NiSequenceStreamHelper_Create(void)
{
    NiSequenceStreamHelper_CreateObject();
    return;
}
}   // namespace f4m_141c46330

// @f4 0x141c46330
// NiSequenceStreamHelper::NiSequenceStreamHelper   nisequencestreamhelper.h:30
namespace f4m_141c46340 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiObjectNET_ctor(ConstructedObject* object);

extern const char DAT_142e23d78;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiSequenceStreamHelper_ctor(ConstructedObject* object)
{
    NiObjectNET_ctor(object);
    object->vtable = &DAT_142e23d78;
    return object;
}
}   // namespace f4m_141c46340

// @f4 0x141c46370
// NiSequenceStreamHelper::`scalar deleting destructor'
namespace f4m_141c46380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiObjectNET_dtor(void*, int);

void* NiSequenceStreamHelper_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiObjectNET_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c46380

// @f4 0x141c463d0
// NiSequenceStreamHelper::GetRTTI   nisequencestreamhelper.h:26
namespace f4m_141c463e0 {
struct NiRTTI;
extern const NiRTTI NiSequenceStreamHelper_ms_RTTI;

class NiSequenceStreamHelper {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSequenceStreamHelper::GetRTTI() const
{
    return &NiSequenceStreamHelper_ms_RTTI;
}
}   // namespace f4m_141c463e0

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
