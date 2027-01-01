#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cff580
// BSNonUniformScaleExtraData::CreateClone   bsnonuniformscaleextradata.cpp:34
namespace f4m_141cff590 {
class BSNonUniformScaleExtraData;

BSNonUniformScaleExtraData* BSNonUniformScaleExtraData_CreateClone(BSNonUniformScaleExtraData* self)
{
    return self;
}
}   // namespace f4m_141cff590

// @f4 0x141cff590
// BSNonUniformScaleExtraData::CopyMembers   bsnonuniformscaleextradata.cpp:42
namespace f4m_141cff5a0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void NiExtraData_CopyMembers();

void BSNonUniformScaleExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	unsigned int v0 = apThis->u20;
	apArg1->u20 = v0;
}
}   // namespace f4m_141cff5a0

// @f4 0x141cff5d0
// BSNonUniformScaleExtraData::LoadBinary   bsnonuniformscaleextradata.cpp:57
namespace f4m_141cff5e0 {
extern "C" {
    void NiExtraData_LoadBinary(void* self, void* stream);
    void NiPoint3_LoadBinary(void* param1, void* param2);
}

void BSNonUniformScaleExtraData_LoadBinary(NiExtraData* self, void* stream) {
    NiExtraData_LoadBinary(self, stream);
    NiPoint3_LoadBinary((uint8_t*)self + 0x18, stream);
}
}   // namespace f4m_141cff5e0

// @f4 0x141cff610
// BSNonUniformScaleExtraData::LinkObject   bsnonuniformscaleextradata.cpp:67
namespace f4m_141cff620 {
void NiExtraData_LinkObject();

void BSNonUniformScaleExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141cff620

// @f4 0x141cff620
// BSNonUniformScaleExtraData::RegisterStreamables   bsnonuniformscaleextradata.cpp:77
namespace f4m_141cff630 {
void NiExtraData_RegisterStreamables();

void BSNonUniformScaleExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141cff630

// @f4 0x141cff630
// BSNonUniformScaleExtraData::SaveBinary   bsnonuniformscaleextradata.cpp:84
namespace f4m_141cff640 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void BSNonUniformScaleExtraData_SaveBinary(Arg* arg);
};

void NiExtraData_SaveBinary(Owner* owner, Arg* arg);
void NiPoint3_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::BSNonUniformScaleExtraData_SaveBinary(Arg* arg)
{
    NiExtraData_SaveBinary(this, arg);
    NiPoint3_SaveBinary(&member, arg);
}
}   // namespace f4m_141cff640

// @f4 0x141cff700
// BSNonUniformScaleExtraData::CreateObject   bsnonuniformscaleextradata.cpp:108
namespace f4m_141cff710 {
struct MemoryManager;
struct FixedString;
struct ScaleExtraData;

struct Scale3
{
    float x;
    float y;
    float z;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142e34b08[];
extern const FixedString BSNonUniformScaleExtraData_TagS;
extern const Scale3 NiPoint3_UNIT_ALL;
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor(ScaleExtraData* extra);
void NiExtraData_SetName(ScaleExtraData* extra, const FixedString& name);
void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());
void QEmptyString_2_destroy_empty();

struct ScaleExtraData
{
    const void* dispatch;
    uint32_t references;
    void* name;
    Scale3 scale;

    ScaleExtraData* Initialize()
    {
        NiExtraData_ctor(this);
        dispatch = DAT_142e34b08;
        scale.x = NiPoint3_UNIT_ALL.x;
        scale.y = NiPoint3_UNIT_ALL.y;
        scale.z = NiPoint3_UNIT_ALL.z;
        NiExtraData_SetName(this, BSNonUniformScaleExtraData_TagS);
        return this;
    }
};

ScaleExtraData* BSNonUniformScaleExtraData_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    ScaleExtraData* storage = static_cast<ScaleExtraData*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ScaleExtraData), 0, false));
    ScaleExtraData* extra = storage ? storage->Initialize() : 0;

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(extra, DAT_1458d4170);
    return extra;
}
}   // namespace f4m_141cff710

// @f4 0x141cff800
// CreateNS_BSNonUniformScaleExtraData::Create   bsnonuniformscaleextradata.cpp:116
namespace f4m_141cff810 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSNonUniformScaleExtraData_CreateObject();

void CreateNS_BSNonUniformScaleExtraData_Create(void)
{
    BSNonUniformScaleExtraData_CreateObject();
    return;
}
}   // namespace f4m_141cff810

// @f4 0x141cff810
// BSNonUniformScaleExtraData::BSNonUniformScaleExtraData   bsnonuniformscaleextradata.h:45
namespace f4m_141cff820 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	float f18;
	float f1c;
	float f20;
};

extern float NiPoint3_UNIT_ALL;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern char BSNonUniformScaleExtraData_TagS[];
extern void* DAT_142e34b08[];
void NiExtraData_ctor();
void NiExtraData_SetName(Object*, void*);

Object* BSNonUniformScaleExtraData_ctor(Object* apThis)
{
	NiExtraData_ctor();
	apThis->pVtable = DAT_142e34b08;
	apThis->f18 = NiPoint3_UNIT_ALL;
	float v0 = DAT_1438487d4;
	apThis->f1c = v0;
	float v1 = DAT_1438487d8;
	apThis->f20 = v1;
	NiExtraData_SetName(apThis, BSNonUniformScaleExtraData_TagS);
	return apThis;
}
}   // namespace f4m_141cff820

// @f4 0x141cff880
// BSNonUniformScaleExtraData::`scalar deleting destructor'
namespace f4m_141cff890 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (BSNonUniformScaleExtraData, vtable slot 0 is its scalar deleting destructor)
class BSNonUniformScaleExtraData
{
public:
	virtual ~BSNonUniformScaleExtraData() { NiExtraData_dtor(this); }

	void* BSNonUniformScaleExtraData_scalar_deleting_destructor(unsigned int flags);
};

void* BSNonUniformScaleExtraData::BSNonUniformScaleExtraData_scalar_deleting_destructor(unsigned int flags)
{
	this->BSNonUniformScaleExtraData::~BSNonUniformScaleExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141cff890

// @f4 0x141cff8e0
// BSNonUniformScaleExtraData::GetRTTI   bsnonuniformscaleextradata.h:39
namespace f4m_141cff8f0 {
class NiRTTI;
class BSNonUniformScaleExtraData;
extern const NiRTTI BSNonUniformScaleExtraData_ms_RTTI;

// src: RTTI identifies the receiver of BSNonUniformScaleExtraData_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNonUniformScaleExtraData_GetRTTI(const BSNonUniformScaleExtraData*)
{
    return &BSNonUniformScaleExtraData_ms_RTTI;
}
}   // namespace f4m_141cff8f0

// @f4 0x141cff8f0
// BSNonUniformScaleExtraData::QTag   bsnonuniformscaleextradata.h:50
namespace f4m_141cff900 {
extern char BSNonUniformScaleExtraData_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSNonUniformScaleExtraData_QTag() const;
};

const void* BGSProcedureRangeExecState::BSNonUniformScaleExtraData_QTag() const
{
    return &BSNonUniformScaleExtraData_TagS;
}
}   // namespace f4m_141cff900

// @f4 0x142af59f0
// `dynamic initializer for 'BSNonUniformScaleExtraData::TagS''   bsnonuniformscaleextradata.cpp:27
namespace f4m_142af5a00 {
class BSFixedString;

extern BSFixedString BSNonUniformScaleExtraData_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSNUScaleFixedString()
{
    BSFixedString_ctor(&BSNonUniformScaleExtraData_TagS, "BSNUScale");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af5a00

// @f4 0x142af5a20
// `dynamic initializer for 'BSNonUniformScaleExtraData::ms_RTTI''   bsnonuniformscaleextradata.cpp:24
namespace f4m_142af5a30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNonUniformScaleExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNonUniformScaleExtraData type by name.  src: STRING "BSNonUniformScaleExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSNonUniformScaleExtraData_ms_RTTI, "BSNonUniformScaleExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af5a30

// @f4 0x142bfec40
// `dynamic atexit destructor for 'BSNonUniformScaleExtraData::TagS''
namespace f4m_142bfec50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSNonUniformScaleExtraData_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSNonUniformScaleExtraData_TagS); }
}   // namespace f4m_142bfec50
