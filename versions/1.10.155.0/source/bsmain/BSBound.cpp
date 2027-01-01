#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"

// @f4 0x141cd76d0
// BSBound::CreateClone   bsbound.cpp:39
namespace f4m_141cd76e0 {
class BSBound;

BSBound* BSBound_CreateClone(BSBound* self)
{
    return self;
}
}   // namespace f4m_141cd76e0

// @f4 0x141cd76e0
// BSBound::CopyMembers   bsbound.cpp:48
namespace f4m_141cd76f0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

void NiExtraData_CopyMembers();

void BSBound_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	apArg1->u24 = apThis->u24;
	apArg1->u28 = apThis->u28;
	unsigned int v0 = apThis->u2c;
	apArg1->u2c = v0;
}
}   // namespace f4m_141cd76f0

// @f4 0x141cd7730
// BSBound::LoadBinary   bsbound.cpp:63
namespace f4m_141cd7740 {
// Reads a bound extra data: its base data, then its center and its dimensions.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void NiPoint3_LoadBinary(NiStream& stream);   // reads the point

    float x;
    float y;
    float z;
};

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (BSBound); its fields as the NIF format names them (NifTools nif.xml).
class BSBound : public NiExtraData
{
public:
    void BSBound_LoadBinary(NiStream& stream);

    NiPoint3 center;
    NiPoint3 dimensions;
};

void BSBound::BSBound_LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    center.NiPoint3_LoadBinary(stream);
    dimensions.NiPoint3_LoadBinary(stream);
}
}   // namespace f4m_141cd7740

// @f4 0x141cd7770
// BSBound::LinkObject   bsbound.cpp:75
namespace f4m_141cd7780 {
void NiExtraData_LinkObject();

void BSBound_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141cd7780

// @f4 0x141cd7780
// BSBound::RegisterStreamables   bsbound.cpp:87
namespace f4m_141cd7790 {
unsigned char NiExtraData_RegisterStreamables();

bool BSBound_RegisterStreamables()
{
    unsigned char result = NiExtraData_RegisterStreamables();
    return result == 0;
}
}   // namespace f4m_141cd7790

// @f4 0x141cd77a0
// BSBound::SaveBinary   bsbound.cpp:96
namespace f4m_141cd77b0 {
uint64_t NiExtraData_SaveBinary();
uint64_t NiPoint3_SaveBinary(uint64_t, uint64_t);

uint64_t BSBound_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiExtraData_SaveBinary();
    NiPoint3_SaveBinary(arg1 + 0x18, arg2);
    return NiPoint3_SaveBinary(arg1 + 0x24, arg2);
}
}   // namespace f4m_141cd77b0

// @f4 0x141cd7870
// BSBound::CreateObject   bsbound.cpp:127
namespace f4m_141cd7880 {
extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor(void*, void*);
void* NiExtraData_SetName(void*, void*);
void* BSBound_ctor(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* BSBound_CreateObject()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x30, 0, 0);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = BSBound_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(value5, DAT_1458d4170);
    return value5;
}
}   // namespace f4m_141cd7880

// @f4 0x141cd7910
// BSBound::Find   bsbound.cpp:163
namespace f4m_141cd7920 {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cd7920 (BSBound* BSBound::Find(const NiObjectNET*))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSBound_ms_RTTI;
extern NiFixedName BSBound_TagS;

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
            if (entry == &BSBound_ms_RTTI)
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

ListOwner* BSBound_Find(NiObjectNET* object)
{
    ListOwner* result = 0;

    if (object)
        result = DynamicCast(NiObjectNET_GetExtraData(object, &BSBound_TagS));

    return result;
}
}   // namespace f4m_141cd7920

// @f4 0x141cd7990
// CreateNS_BSBound::Create   bsbound.cpp:135
namespace f4m_141cd79a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBound_CreateObject();

void CreateNS_BSBound_Create(void)
{
    BSBound_CreateObject();
    return;
}
}   // namespace f4m_141cd79a0

// @f4 0x141cd79a0
// BSBound::BSBound   bsbound.h:57
namespace f4m_141cd79b0 {
// The bounding volume constructed here.  src: RTTI (BSBound)
struct BSBound {
    void* vtable;      // +0x00
    char pad08[0x10];
    float minX;        // +0x18
    float minY;        // +0x1c
    float minZ;        // +0x20
    float maxX;        // +0x24
    float maxY;        // +0x28
    float maxZ;        // +0x2c
};

// BSBound vtable.  src: RTTI
extern "C" void* DAT_142e31ac8[];

// The bound name passed to the base constructor.  src: reasoned name
extern "C" char BSBound_TagS[];

// The unit-extent values.  src: reasoned name
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

void NiExtraData_ctor(void* self, void* name);

// Constructs a unit bounding box.  src: reasoned name
BSBound* BSBound_ctor(BSBound* self)
{
    NiExtraData_ctor(self, BSBound_TagS);
    self->vtable = DAT_142e31ac8;

    self->minX = NiPoint3_ZERO;
    self->minY = DAT_145c08da4;
    self->minZ = DAT_145c08da8;
    self->maxX = NiPoint3_ZERO;
    self->maxY = DAT_145c08da4;
    self->maxZ = DAT_145c08da8;
    return self;
}
}   // namespace f4m_141cd79b0

// @f4 0x141cd7a30
// BSBound::`scalar deleting destructor'
namespace f4m_141cd7a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(void*, int);

void* BSBound_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiExtraData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cd7a40

// @f4 0x141cd7ab0
// BSBound::GetRTTI   bsbound.h:50
namespace f4m_141cd7ac0 {
struct NiRTTI;
extern const NiRTTI BSBound_ms_RTTI;

class BSBound {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBound::GetRTTI() const
{
    return &BSBound_ms_RTTI;
}
}   // namespace f4m_141cd7ac0

// @f4 0x141cd7ac0
// BSBound::KeepForExport   bsbound.h:97
namespace f4m_141cd7ad0 {
class BSBound;

bool BSBound_KeepForExport(const BSBound*)
{
    return true;
}
}   // namespace f4m_141cd7ad0

// @f4 0x141cd7ad0
// BSBound::SetCenter   bsbound.h:65
namespace f4m_141cd7ae0 {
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

extern "C" void BSBound_SetCenter(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}
}   // namespace f4m_141cd7ae0

// @f4 0x141cd7af0
// BSBound::SetExtents   bsbound.h:69
namespace f4m_141cd7b00 {
// src: REASONED copies the observed fields in order.
void CopyDword0To24And4To28And8To2C(uint32_t* dest, const uint32_t* src) {
    dest[9] = src[0];
    dest[10] = src[1];
    dest[11] = src[2];
}
}   // namespace f4m_141cd7b00

// @f4 0x142af4d70
// `dynamic initializer for 'BSBound::TagS''   bsbound.cpp:29
namespace f4m_142af4d80 {
class BSFixedString;

extern BSFixedString BSBound_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBBXFixedString()
{
    BSFixedString_ctor(&BSBound_TagS, "BBX");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af4d80

// @f4 0x142af4da0
// `dynamic initializer for 'BSBound::ms_RTTI''   bsbound.cpp:24
namespace f4m_142af4db0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBound_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBound type by name.  src: STRING "BSBound"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBound_ms_RTTI, "BSBound", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af4db0

// @f4 0x142bfe720
// `dynamic atexit destructor for 'BSBound::TagS''
namespace f4m_142bfe730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBound_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSBound_TagS); }
}   // namespace f4m_142bfe730
