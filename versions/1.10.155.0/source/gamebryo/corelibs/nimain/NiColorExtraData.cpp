#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141bd0e70
// NiColorExtraData::CopyMembers   nicolorextradata.cpp:54
namespace f4m_141bd0e80 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

void NiExtraData_CopyMembers();

void NiColorExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	unsigned int v0 = apThis->u24;
	apArg1->u24 = v0;
}
}   // namespace f4m_141bd0e80

// @f4 0x141bd0eb0
// NiColorExtraData::LoadBinary   nicolorextradata.cpp:67
namespace f4m_141bd0ec0 {
extern "C" {
    void NiExtraData_LoadBinary(void* self, void* stream);
    void NiColorA_LoadBinary(void* param1, void* param2);
}

struct NiExtraData {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    void* data_field;
};

void NiColorExtraData_LoadBinary(NiExtraData* self, void* stream) {
    NiExtraData_LoadBinary(self, stream);
    NiColorA_LoadBinary((uint8_t*)self + 0x18, stream);
}
}   // namespace f4m_141bd0ec0

// @f4 0x141bd0ef0
// NiColorExtraData::LinkObject   nicolorextradata.cpp:73
namespace f4m_141bd0f00 {
void NiExtraData_LinkObject();

void NiColorExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141bd0f00

// @f4 0x141bd0f00
// NiColorExtraData::RegisterStreamables   nicolorextradata.cpp:78
namespace f4m_141bd0f10 {
void NiExtraData_RegisterStreamables();

void NiColorExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd0f10

// @f4 0x141bd0f10
// NiColorExtraData::SaveBinary   nicolorextradata.cpp:83
namespace f4m_141bd0f20 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void NiColorExtraData_SaveBinary(Arg* arg);
};

void NiExtraData_SaveBinary(Owner* owner, Arg* arg);
void NiColorA_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiColorExtraData_SaveBinary(Arg* arg)
{
    NiExtraData_SaveBinary(this, arg);
    NiColorA_SaveBinary(&member, arg);
}
}   // namespace f4m_141bd0f20

// @f4 0x141bd1070
// NiColorExtraData::NiColorExtraData   nicolorextradata.cpp:24
namespace f4m_141bd1080 {
// A colour with four floating-point channels.  src: reasoned name
struct NiColor {
    float red;    // 0x00
    float green;  // 0x04
    float blue;   // 0x08
    float alpha;  // 0x0c
};

// The extra-data object carrying a colour.  src: RTTI
struct NiColorExtraData {
    void* vtable;         // 0x00
    uint8_t pad08[0x10];  // 0x08
    NiColor color;        // 0x18
};

// The derived vtable of the colour extra data.  src: RTTI
extern "C" char DAT_142e19d28[];

// Initialises the base extra-data part.  src: traced callee
extern "C" void NiExtraData_ctor(void* self);

// Builds the colour extra data from the source colour.
// src: reasoned name
NiColorExtraData* NiColorExtraData_Construct(NiColorExtraData* self, const NiColor* source)
{
    NiExtraData_ctor(self);
    self->vtable = DAT_142e19d28;

    memset(&self->color, 0, sizeof(self->color));
    self->color.red = source->red;
    self->color.green = source->green;
    self->color.blue = source->blue;
    self->color.alpha = source->alpha;

    return self;
}
}   // namespace f4m_141bd1080

// @f4 0x141bd10d0
// NiColorExtraData::NiColorExtraData   nicolorextradata.cpp:29
namespace f4m_141bd10e0 {
// src: PC_PDB_2019 0x141bd10e0 (declaration types; members are read and written at byte offsets)
// NiColorExtraData::NiColorExtraData(class NiColor) (symbols file)

// src: RTTI
class NiColor
{
public:
    float r;
    float g;
    float b;
};

// src: RTTI
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f)
        : r(fR), g(fG), b(fB), a(fA)
    {
    }
};

// src: RTTI
class NiExtraData
{
public:
    NiExtraData();
    virtual ~NiExtraData();

    uint32_t unk08;
    void* m_kName;
};

// src: RTTI
class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData(NiColor kColor);
    virtual ~NiColorExtraData();

    void SetValue(const NiColor kColor)
    {
        m_kColor.r = kColor.r;
        m_kColor.g = kColor.g;
        m_kColor.b = kColor.b;
        m_kColor.a = 1.0f;
    }

    NiColorA m_kColor;
};

NiColorExtraData::NiColorExtraData(NiColor kColor)
{
    SetValue(kColor);
}
}   // namespace f4m_141bd10e0

// @f4 0x141bd1140
// NiColorExtraData::SetValue   nicolorextradata.cpp:35
namespace f4m_141bd1150 {
// src: REASONED copies the observed fields in order.
void CopyDword0To18And4To1CAnd8To20AndCTo24(uint32_t* dest, const uint32_t* src) {
    dest[6] = src[0];
    dest[7] = src[1];
    dest[8] = src[2];
    dest[9] = src[3];
}
}   // namespace f4m_141bd1150

// @f4 0x141bd1160
// NiColorExtraData::SetValue   nicolorextradata.cpp:40
namespace f4m_141bd1170 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void NiColorExtraData_SetValue(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}
}   // namespace f4m_141bd1170

// @f4 0x141bd1180
// CreateNS_NiColorExtraData::Create   nicolorextradata.cpp:64
namespace f4m_141bd1190 {
void NiColorExtraData_CreateObject();

void CreateNS_NiColorExtraData_Create(void)
{
    NiColorExtraData_CreateObject();
    return;
}
}   // namespace f4m_141bd1190

// @f4 0x141bd1190
// NiColorExtraData::NiColorExtraData   nicolorextradata.inl:18
namespace f4m_141bd11a0 {
uint64_t NiExtraData_ctor();

extern unsigned char DAT_142e19d28[];
extern uint32_t NiColorA_BLACK;
extern uint32_t DAT_143848cb4;
extern uint32_t DAT_143848cb8;
extern uint32_t DAT_143848cbc;

uint64_t NiColorExtraData_ctor(uint64_t arg1)
{
    NiExtraData_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e19d28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint32_t value5 = NiColorA_BLACK;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value5;
    const uint32_t value7 = DAT_143848cb4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value7;
    const uint32_t value9 = DAT_143848cb8;
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    const uint32_t value11 = DAT_143848cbc;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value11;
    return arg1;
}
}   // namespace f4m_141bd11a0

// @f4 0x141bd11f0
// NiColorExtraData::`scalar deleting destructor'
namespace f4m_141bd1200 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiColorExtraData, vtable slot 0 is its scalar deleting destructor)
class NiColorExtraData
{
public:
	virtual ~NiColorExtraData() { NiExtraData_dtor(this); }

	void* NiColorExtraData_scalar_deleting_destructor(unsigned int flags);
};

void* NiColorExtraData::NiColorExtraData_scalar_deleting_destructor(unsigned int flags)
{
	this->NiColorExtraData::~NiColorExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bd1200

// @f4 0x141bd1250
// NiColorExtraData::GetRTTI   nicolorextradata.h:26
namespace f4m_141bd1260 {
struct NiRTTI;
extern const NiRTTI NiColorExtraData_ms_RTTI;

class NiColorExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorExtraData::GetRTTI() const
{
    return &NiColorExtraData_ms_RTTI;
}
}   // namespace f4m_141bd1260

// @f4 0x142aefed0
// `dynamic initializer for 'NiColorExtraData::ms_RTTI''   nicolorextradata.cpp:19
namespace f4m_142aefee0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorExtraData type by name.  src: STRING "NiColorExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiColorExtraData_ms_RTTI, "NiColorExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aefee0
