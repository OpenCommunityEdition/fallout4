#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x141cfccf0
// BSWArray::CreateClone   bswarray.cpp:55
namespace f4m_141cfcd00 {
class BSWArray;

BSWArray* BSWArray_CreateClone(BSWArray* self)
{
    return self;
}
}   // namespace f4m_141cfcd00

// @f4 0x141cfcd00
// BSWArray::CopyMembers   bswarray.cpp:62
namespace f4m_141cfcd10 {
void NiIntegersExtraData_CopyMembers();

void BSWArray_CopyMembers(void)
{
    NiIntegersExtraData_CopyMembers();
    return;
}
}   // namespace f4m_141cfcd10

// @f4 0x141cfcd10
// BSWArray::LoadBinary   bswarray.cpp:72
namespace f4m_141cfcd20 {
void NiIntegersExtraData_LoadBinary();

void BSWArray_LoadBinary(void)
{
    NiIntegersExtraData_LoadBinary();
    return;
}
}   // namespace f4m_141cfcd20

// @f4 0x141cfcd20
// BSWArray::LinkObject   bswarray.cpp:79
namespace f4m_141cfcd30 {
void NiIntegersExtraData_LinkObject();

void BSWArray_LinkObject(void)
{
    NiIntegersExtraData_LinkObject();
    return;
}
}   // namespace f4m_141cfcd30

// @f4 0x141cfcd30
// BSWArray::RegisterStreamables   bswarray.cpp:89
namespace f4m_141cfcd40 {
unsigned char NiIntegersExtraData_RegisterStreamables();

bool BSWArray_RegisterStreamables()
{
    unsigned char result = NiIntegersExtraData_RegisterStreamables();
    return result == 0;
}
}   // namespace f4m_141cfcd40

// @f4 0x141cfcd50
// BSWArray::SaveBinary   bswarray.cpp:96
namespace f4m_141cfcd60 {
void NiIntegersExtraData_SaveBinary();

void BSWArray_SaveBinary(void)
{
    NiIntegersExtraData_SaveBinary();
    return;
}
}   // namespace f4m_141cfcd60

// @f4 0x141cfcd60
// BSWArray::IsEqual   bswarray.cpp:104
namespace f4m_141cfcd70 {
void NiIntegersExtraData_IsEqual();

void BSWArray_IsEqual(void)
{
    NiIntegersExtraData_IsEqual();
    return;
}
}   // namespace f4m_141cfcd70

// @f4 0x141cfcd70
// BSWArray::CreateObject   bswarray.cpp:113
namespace f4m_141cfcd80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142e341f8[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
extern unsigned char BSWArray_TagS[];
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*, void*);
void* NiExtraData_ctor(Object*);
void* NiExtraData_SetName(Object*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

Object* BSWArray_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x28, 0, 0));
    Object* value6;
    if (result2 != 0)
    {
        NiExtraData_ctor(result2);
        result2->m0 = DAT_142e341f8;
        result2->m20 = 0;
        result2->m18 = 0;
        NiExtraData_SetName(result2, BSWArray_TagS);
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(value6, DAT_1458d4170);
    return value6;
}
}   // namespace f4m_141cfcd80

// @f4 0x141cfce40
// BSWArray::BSWArray   bswarray.cpp:33
namespace f4m_141cfce50 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};

extern char BSWArray_TagS[];
extern void* DAT_142e341f8[];
void NiExtraData_ctor();
void NiExtraData_SetName(Object*, void*);

Object* BSWArray_ctor(Object* apThis)
{
	NiExtraData_ctor();
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->pVtable = DAT_142e341f8;
	NiExtraData_SetName(apThis, BSWArray_TagS);
	return apThis;
}
}   // namespace f4m_141cfce50

// @f4 0x141cfce80
// BSWArray::BSWArray   bswarray.cpp:40
namespace f4m_141cfce90 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char BSWArray_TagS[];
extern void* DAT_142e341f8[];
void NiIntegersExtraData_ctor();
void NiExtraData_SetName(Object*, void*);

Object* BSWArray_ctor_2(Object* apThis)
{
	NiIntegersExtraData_ctor();
	apThis->pVtable = DAT_142e341f8;
	NiExtraData_SetName(apThis, BSWArray_TagS);
	return apThis;
}
}   // namespace f4m_141cfce90

// @f4 0x141cfcec0
// BSWArray::~BSWArray   bswarray.cpp:46
namespace f4m_141cfced0 {
extern "C" void* DAT_142e17dd8;
extern "C" void NiFree(void* ptr);
extern "C" void NiExtraData_dtor(void* self);

struct NiIntegersExtraData_141bc4970 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void BSWArray_dtor(NiIntegersExtraData_141bc4970* self)
{
    self->vtable = &DAT_142e17dd8;
    NiFree(self->unk20);
    self->unk20 = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace f4m_141cfced0

// @f4 0x141cfcf00
// BSWArray::Find   bswarray.cpp:150
namespace f4m_141cfcf10 {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cfcf10 (BSWArray* BSWArray::Find(NiObjectNET* apObject))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSWArray_ms_RTTI;
extern NiFixedName BSWArray_TagS;

struct ListOwner
{
    virtual void*      Unknown0();
    virtual void*      Unknown1() throw();
    virtual RTTIEntry* GetList();
};

ListOwner* NiObjectNET_GetExtraData(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(ListOwner* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &BSWArray_ms_RTTI)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline ListOwner* DynamicCast(ListOwner* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

ListOwner* BSWArray_Find(NiObjectNET* object)
{
    ListOwner* result = 0;

    if (object)
        result = DynamicCast(NiObjectNET_GetExtraData(object, &BSWArray_TagS));

    return result;
}
}   // namespace f4m_141cfcf10

// @f4 0x141cfcfa0
// CreateNS_BSWArray::Create   bswarray.cpp:120
namespace f4m_141cfcfb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSWArray_CreateObject();

void CreateNS_BSWArray_Create(void)
{
    BSWArray_CreateObject();
    return;
}
}   // namespace f4m_141cfcfb0

// @f4 0x141cfcfb0
// BSWArray::`scalar deleting destructor'
namespace f4m_141cfcfc0 {
extern "C" void* DAT_142e17dd8;
extern "C" void NiFree(void* ptr);
extern "C" void NiExtraData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct NiIntegersExtraData_141bc49b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" NiIntegersExtraData_141bc49b0* BSWArray_scalar_deleting_destructor(NiIntegersExtraData_141bc49b0* self, uint32_t flags)
{
    self->vtable = &DAT_142e17dd8;
    NiFree(self->unk20);
    self->unk20 = nullptr;
    NiExtraData_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141cfcfc0

// @f4 0x141cfd030
// BSWArray::GetRTTI   bswarray.h:43
namespace f4m_141cfd040 {
class NiRTTI;
class BSWArray;
extern const NiRTTI BSWArray_ms_RTTI;

// src: RTTI identifies the receiver of BSWArray_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSWArray_GetRTTI(const BSWArray*)
{
    return &BSWArray_ms_RTTI;
}
}   // namespace f4m_141cfd040

// @f4 0x141cfd040
// BSWArray::Tag   bswarray.h:55
namespace f4m_141cfd050 {
extern char BSWArray_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSWArray_Tag() const;
};

const void* BGSProcedureRangeExecState::BSWArray_Tag() const
{
    return &BSWArray_TagS;
}
}   // namespace f4m_141cfd050

// @f4 0x142af5900
// `dynamic initializer for 'BSWArray::TagS''   bswarray.cpp:29
namespace f4m_142af5910 {
class BSFixedString;

extern BSFixedString BSWArray_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSWFixedString()
{
    BSFixedString_ctor(&BSWArray_TagS, "BSW");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af5910

// @f4 0x142af5930
// `dynamic initializer for 'BSWArray::ms_RTTI''   bswarray.cpp:24
namespace f4m_142af5940 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSWArray_ms_RTTI;
extern TypeInfo NiIntegersExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSWArray type by name.  src: STRING "BSWArray"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSWArray_ms_RTTI, "BSWArray", &NiIntegersExtraData_ms_RTTI);
}
}   // namespace f4m_142af5940

// @f4 0x142bfec30
// `dynamic atexit destructor for 'BSWArray::TagS''
namespace f4m_142bfec40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSWArray_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSWArray_TagS); }
}   // namespace f4m_142bfec40
