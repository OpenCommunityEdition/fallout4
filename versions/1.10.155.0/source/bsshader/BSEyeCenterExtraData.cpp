#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1428a28e0
// BSEyeCenterExtraData::CreateClone   bseyecenterextradata.cpp:26
namespace f4m_1428a28f0 {
class BSEyeCenterExtraData;

BSEyeCenterExtraData* BSEyeCenterExtraData_CreateClone(BSEyeCenterExtraData* self)
{
    return self;
}
}   // namespace f4m_1428a28f0

// @f4 0x1428a28f0
// BSEyeCenterExtraData::CopyMembers   bseyecenterextradata.cpp:35
namespace f4m_1428a2900 {
void NiFloatsExtraData_CopyMembers();

void BSEyeCenterExtraData_CopyMembers(void)
{
    NiFloatsExtraData_CopyMembers();
    return;
}
}   // namespace f4m_1428a2900

// @f4 0x1428a2900
// BSEyeCenterExtraData::LoadBinary   bseyecenterextradata.cpp:46
namespace f4m_1428a2910 {
void NiFloatsExtraData_LoadBinary();

void BSEyeCenterExtraData_LoadBinary(void)
{
    NiFloatsExtraData_LoadBinary();
    return;
}
}   // namespace f4m_1428a2910

// @f4 0x1428a2910
// BSEyeCenterExtraData::LinkObject   bseyecenterextradata.cpp:51
namespace f4m_1428a2920 {
void NiFloatsExtraData_LinkObject();

void BSEyeCenterExtraData_LinkObject(void)
{
    NiFloatsExtraData_LinkObject();
    return;
}
}   // namespace f4m_1428a2920

// @f4 0x1428a2920
// BSEyeCenterExtraData::RegisterStreamables   bseyecenterextradata.cpp:56
namespace f4m_1428a2930 {
void NiFloatsExtraData_RegisterStreamables();

void BSEyeCenterExtraData_RegisterStreamables(void)
{
    NiFloatsExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_1428a2930

// @f4 0x1428a2930
// BSEyeCenterExtraData::SaveBinary   bseyecenterextradata.cpp:61
namespace f4m_1428a2940 {
void NiFloatsExtraData_SaveBinary();

void BSEyeCenterExtraData_SaveBinary(void)
{
    NiFloatsExtraData_SaveBinary();
    return;
}
}   // namespace f4m_1428a2940

// @f4 0x1428a2940
// BSEyeCenterExtraData::IsEqual   bseyecenterextradata.cpp:66
namespace f4m_1428a2950 {
// src: PC_PDB_2019 0x1428a2950
class NiObject;

class NiFloatsExtraData
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class BSEyeCenterExtraData : public NiFloatsExtraData
{
public:
    virtual bool IsEqual(NiObject* pkObject) override;
};

// src: PC_PDB_2019 0x1428a2950
bool BSEyeCenterExtraData::IsEqual(NiObject* pkObject)
{
    return NiFloatsExtraData::IsEqual(pkObject);
}
}   // namespace f4m_1428a2950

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

// @f4 0x1428a2ab0
// CreateNS_BSEyeCenterExtraData::Create   bseyecenterextradata.cpp:43
namespace f4m_1428a2ac0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSEyeCenterExtraData_CreateObject();

void CreateNS_BSEyeCenterExtraData_Create(void)
{
    BSEyeCenterExtraData_CreateObject();
    return;
}
}   // namespace f4m_1428a2ac0

// @f4 0x1428a2ac0
// BSEyeCenterExtraData::BSEyeCenterExtraData   bseyecenterextradata.h:35
namespace f4m_1428a2ad0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};
void NiExtraData_ctor(Object* apThis);
extern void* DAT_14309b0b8[];

Object* BSEyeCenterExtraData_ctor(Object* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->pVtable = DAT_14309b0b8;
	return apThis;
}
}   // namespace f4m_1428a2ad0

// @f4 0x1428a2af0
// BSEyeCenterExtraData::~BSEyeCenterExtraData
namespace f4m_1428a2b00 {
uint64_t NiFree(uint64_t);
uint64_t NiExtraData_dtor(uint64_t);

extern unsigned char DAT_142e1a008[];

uint64_t BSEyeCenterExtraData_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1a008);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    NiFree(value2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    return NiExtraData_dtor(arg1);
}
}   // namespace f4m_1428a2b00

// @f4 0x1428a2b30
// BSEyeCenterExtraData::`scalar deleting destructor'
namespace f4m_1428a2b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e1a008[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree(void*, int);
void* NiExtraData_dtor(void*);

void* BSEyeCenterExtraData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e1a008;
    NiFree(apArg1->m20, apArg2);
    apArg1->m20 = 0;
    NiExtraData_dtor(apArg1);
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
}   // namespace f4m_1428a2b40

// @f4 0x1428a2bb0
// BSEyeCenterExtraData::GetRTTI   bseyecenterextradata.h:31
namespace f4m_1428a2bc0 {
class NiRTTI;
class BSEyeCenterExtraData;
extern const NiRTTI BSEyeCenterExtraData_ms_RTTI;

// src: RTTI identifies the receiver of BSEyeCenterExtraData_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEyeCenterExtraData_GetRTTI(const BSEyeCenterExtraData*)
{
    return &BSEyeCenterExtraData_ms_RTTI;
}
}   // namespace f4m_1428a2bc0

// @f4 0x1428a2bc0
// BSEyeCenterExtraData::KeepForExport   bseyecenterextradata.h:42
namespace f4m_1428a2bd0 {
class BSEyeCenterExtraData;

bool BSEyeCenterExtraData_KeepForExport(const BSEyeCenterExtraData*)
{
    return true;
}
}   // namespace f4m_1428a2bd0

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
