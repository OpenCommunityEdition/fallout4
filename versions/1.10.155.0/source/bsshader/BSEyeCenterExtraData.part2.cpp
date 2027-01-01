#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1428a2950
// BSEyeCenterExtraData::CreateObject   bseyecenterextradata.cpp:43
namespace f4m_1428a2960 {
struct MemoryManager;
struct EyeCenterExtraData;
struct ExtraDataHeader
{
    const void* vtable;
    uint64_t referenceState;
    const char* name;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern __declspec(thread) int32_t etMemContextS;
extern const void* const DAT_14309b0b8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor(ExtraDataHeader* extra) throw();

struct EyeCenterExtraData : ExtraDataHeader
{
    uint32_t centerIndex;
    void* centerNode;

    EyeCenterExtraData() throw()
    {
        NiExtraData_ctor(this);
        centerNode = 0;

        vtable = DAT_14309b0b8;
        centerIndex = 0;
    }
};

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

EyeCenterExtraData* BSEyeCenterExtraData_CreateObject()
{
    AllocationContext context;
    context.Enter(0x3b);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(EyeCenterExtraData), 0, false);
    EyeCenterExtraData* extra = storage ? new (storage) EyeCenterExtraData : 0;
    context.Leave();
    return extra;
}
}   // namespace f4m_1428a2960

// @f4 0x1428a2a10
// BSEyeCenterExtraData::BSEyeCenterExtraData   bseyecenterextradata.cpp:71
namespace f4m_1428a2a20 {
// src: RTTI NiFloatsExtraData
class NiFloatsExtraData : public NiExtraData {
public:
    NiFloatsExtraData() { values = nullptr; size = 0; }

    uint32_t size;
    float* values;
};

// src: RTTI BSEyeCenterExtraData (a float-array extra data holding two eye centers)
class BSEyeCenterExtraData : public NiFloatsExtraData {
public:
    virtual ~BSEyeCenterExtraData();
};

void NiExtraData_ctor(BSEyeCenterExtraData* data);                                // NiExtraData constructor
void NiFloatsExtraData_SetArray(BSEyeCenterExtraData* data, uint32_t size, float* values);  // copies the float array

// src: RTTI (BSEyeCenterExtraData constructor from the left and right eye centers)
BSEyeCenterExtraData* BSEyeCenterExtraData_Construct(BSEyeCenterExtraData* data, const NiPoint3& left, const NiPoint3& right)
{
    NiExtraData_ctor(data);
    data->BSEyeCenterExtraData::BSEyeCenterExtraData();
    float values[6] = {left.x, left.y, left.z, right.x, right.y, right.z};
    NiFloatsExtraData_SetArray(data, 6, values);
    return data;
}
}   // namespace f4m_1428a2a20

// @f4 0x142b4f650
// `dynamic initializer for 'BSEyeCenterExtraData::Key''   bseyecenterextradata.cpp:76
namespace f4m_142b4f660 {
class BSFixedString;

extern BSFixedString BSEyeCenterExtraData_Key;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_Key();

// src: The initializer's string literal supplies the name.
void InitializeECEDFixedString()
{
    BSFixedString_ctor(&BSEyeCenterExtraData_Key, "ECED");
    atexit_f(destroy_Key);
}
}   // namespace f4m_142b4f660

// @f4 0x142b4f680
// `dynamic initializer for 'BSEyeCenterExtraData::ms_RTTI''   bseyecenterextradata.cpp:20
namespace f4m_142b4f690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEyeCenterExtraData_ms_RTTI;
extern TypeInfo NiFloatsExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEyeCenterExtraData type by name.  src: STRING "BSEyeCenterExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSEyeCenterExtraData_ms_RTTI, "BSEyeCenterExtraData", &NiFloatsExtraData_ms_RTTI);
}
}   // namespace f4m_142b4f690

// @f4 0x142c0b6c0
// `dynamic atexit destructor for 'BSEyeCenterExtraData::Key''
namespace f4m_142c0b6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSEyeCenterExtraData_Key;
void BSFixedString_dtor(void *object);

void destroy_Key() { BSFixedString_dtor(&BSEyeCenterExtraData_Key); }
}   // namespace f4m_142c0b6d0
