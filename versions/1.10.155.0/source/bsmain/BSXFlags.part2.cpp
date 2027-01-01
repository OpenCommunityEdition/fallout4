#include "f4_common.h"
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141cadcf0
// BSXFlags::CreateClone   bsxflags.cpp:63
namespace f4m_141cadd00 {
class BSXFlags;

BSXFlags* BSXFlags_CreateClone(BSXFlags* self)
{
    return self;
}
}   // namespace f4m_141cadd00

// @f4 0x141cadd00
// BSXFlags::CopyMembers   bsxflags.cpp:72
namespace f4m_141cadd10 {
void NiIntegerExtraData_CopyMembers();

void BSXFlags_CopyMembers(void)
{
    NiIntegerExtraData_CopyMembers();
    return;
}
}   // namespace f4m_141cadd10

// @f4 0x141cadd10
// BSXFlags::LoadBinary   bsxflags.cpp:84
namespace f4m_141cadd20 {
void NiIntegerExtraData_LoadBinary();

void BSXFlags_LoadBinary(void)
{
    NiIntegerExtraData_LoadBinary();
    return;
}
}   // namespace f4m_141cadd20

// @f4 0x141cadd20
// BSXFlags::LinkObject   bsxflags.cpp:93
namespace f4m_141cadd30 {
void NiIntegerExtraData_LinkObject();

void BSXFlags_LinkObject(void)
{
    NiIntegerExtraData_LinkObject();
    return;
}
}   // namespace f4m_141cadd30

// @f4 0x141cadd30
// BSXFlags::RegisterStreamables   bsxflags.cpp:105
namespace f4m_141cadd40 {
unsigned char NiIntegerExtraData_RegisterStreamables();

bool BSXFlags_RegisterStreamables()
{
    unsigned char result = NiIntegerExtraData_RegisterStreamables();
    return result == 0;
}
}   // namespace f4m_141cadd40

// @f4 0x141cadd50
// BSXFlags::SaveBinary   bsxflags.cpp:114
namespace f4m_141cadd60 {
void NiIntegerExtraData_SaveBinary();

void BSXFlags_SaveBinary(void)
{
    NiIntegerExtraData_SaveBinary();
    return;
}
}   // namespace f4m_141cadd60

// @f4 0x141cadd60
// BSXFlags::IsEqual   bsxflags.cpp:124
namespace f4m_141cadd70 {
void NiIntegerExtraData_IsEqual();

void BSXFlags_IsEqual(void)
{
    NiIntegerExtraData_IsEqual();
    return;
}
}   // namespace f4m_141cadd70

// @f4 0x141cadd70
// BSXFlags::CreateObject   bsxflags.cpp:135
namespace f4m_141cadd80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142e2eb88[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
extern unsigned char BSXFlags_TagS[];
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*, void*);
void* NiExtraData_ctor(Object*);
void* NiExtraData_SetName(Object*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

Object* BSXFlags_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value6;
    if (result2 != 0)
    {
        NiExtraData_ctor(result2);
        result2->m0 = DAT_142e2eb88;
        result2->m18 = 0;
        NiExtraData_SetName(result2, BSXFlags_TagS);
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
}   // namespace f4m_141cadd80

// @f4 0x141cade30
// BSXFlags::BSXFlags   bsxflags.cpp:35
namespace f4m_141cade40 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern char BSXFlags_TagS[];
extern void* DAT_142e2eb88[];
void NiExtraData_ctor();
void NiExtraData_SetName(Object*, void*);

Object* BSXFlags_ctor(Object* apThis)
{
	NiExtraData_ctor();
	apThis->u18 = 0;
	apThis->pVtable = DAT_142e2eb88;
	NiExtraData_SetName(apThis, BSXFlags_TagS);
	return apThis;
}
}   // namespace f4m_141cade40

// @f4 0x141cade70
// BSXFlags::BSXFlags   bsxflags.cpp:44
namespace f4m_141cade80 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern char BSXFlags_TagS[];
extern void* DAT_142e2eb88[];
void NiExtraData_ctor();
void NiExtraData_SetName(Object*, void*);

Object* BSXFlags_ctor_2(Object* apThis, unsigned int auiArg1)
{
	NiExtraData_ctor();
	apThis->pVtable = DAT_142e2eb88;
	apThis->u18 = (unsigned int)auiArg1;
	NiExtraData_SetName(apThis, BSXFlags_TagS);
	return apThis;
}
}   // namespace f4m_141cade80

// @f4 0x141cadee0
// BSXFlags::Find   bsxflags.cpp:188
namespace f4m_141cadef0 {
extern char BSXFlags_TagS;

void* NiObjectNET_GetExtraData(void* object, void* table);

// src: reasoned; NiObjectNET_GetExtraData against the global table, or null without an object. Name unknown.
void* BSXFlags_Find(void* object)
{
    if (object) {
        return NiObjectNET_GetExtraData(object, &BSXFlags_TagS);
    }
    return 0;
}
}   // namespace f4m_141cadef0

// @f4 0x141cadf00
// BSXFlags::Init   bsxflags.cpp:178
namespace f4m_141cadf10 {
extern unsigned char BSXFlags_TagS[];
void NiExtraData_SetName(void*, void*);

void BSXFlags_Init(void* apArg1)
{
    NiExtraData_SetName(apArg1, BSXFlags_TagS);
}
}   // namespace f4m_141cadf10

// @f4 0x141cadf20
// CreateNS_BSXFlags::Create   bsxflags.cpp:143
namespace f4m_141cadf30 {
void BSXFlags_CreateObject();

void CreateNS_BSXFlags_Create(void)
{
    BSXFlags_CreateObject();
    return;
}
}   // namespace f4m_141cadf30

// @f4 0x141cadf30
// NiIntegerExtraData::NiIntegerExtraData   niintegerextradata.inl:23
namespace f4m_141cadf40 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern void* DAT_142e16748[];
void NiExtraData_ctor();

Object* NiIntegerExtraData_ctor(Object* apThis, unsigned int auiArg1)
{
	NiExtraData_ctor();
	apThis->u18 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142e16748;
	return apThis;
}
}   // namespace f4m_141cadf40

// @f4 0x141cadf60
// BSXFlags::`scalar deleting destructor'
namespace f4m_141cadf70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiIntegerExtraData, vtable slot 0 is its scalar deleting destructor)
class NiIntegerExtraData
{
public:
	virtual ~NiIntegerExtraData() { NiExtraData_dtor(this); }

	void* BSXFlags_scalar_deleting_destructor(unsigned int flags);
};

void* NiIntegerExtraData::BSXFlags_scalar_deleting_destructor(unsigned int flags)
{
	this->NiIntegerExtraData::~NiIntegerExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141cadf70

// @f4 0x141cadfc0
// BSXFlags::GetRTTI   bsxflags.h:44
namespace f4m_141cadfd0 {
struct NiRTTI;
extern const NiRTTI BSXFlags_ms_RTTI;

class BSXFlags {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSXFlags::GetRTTI() const
{
    return &BSXFlags_ms_RTTI;
}
}   // namespace f4m_141cadfd0

// @f4 0x141cadfd0
// BSXFlags::KeepForExport   bsxflags.h:143
namespace f4m_141cadfe0 {
class BSXFlags;

bool BSXFlags_KeepForExport(const BSXFlags*)
{
    return true;
}
}   // namespace f4m_141cadfe0

// @f4 0x142af4650
// `dynamic initializer for 'BSXFlags::TagS''   bsxflags.cpp:29
namespace f4m_142af4660 {
class BSFixedString;

extern BSFixedString BSXFlags_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSXFixedString()
{
    BSFixedString_ctor(&BSXFlags_TagS, "BSX");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af4660

// @f4 0x142af4680
// `dynamic initializer for 'BSXFlags::ms_RTTI''   bsxflags.cpp:24
namespace f4m_142af4690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSXFlags_ms_RTTI;
extern TypeInfo NiIntegerExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSXFlags type by name.  src: STRING "BSXFlags"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSXFlags_ms_RTTI, "BSXFlags", &NiIntegerExtraData_ms_RTTI);
}
}   // namespace f4m_142af4690

// @f4 0x142bfe4d0
// `dynamic atexit destructor for 'BSXFlags::TagS''
namespace f4m_142bfe4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSXFlags_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSXFlags_TagS); }
}   // namespace f4m_142bfe4e0
