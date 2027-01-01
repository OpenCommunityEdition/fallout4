#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141cfc610
// InvMarkerData::ClampRotation   bsinvmarker.cpp:180
namespace f4m_141cfc620 {
class InvMarkerData {
    float zoom;
    uint16_t rotationX;
    uint16_t rotationY;
    uint16_t rotationZ;

public:
    uint16_t ClampRotation(float radians);
};

// src: PC_PDB_2019 0x141cfc620
uint16_t InvMarkerData::ClampRotation(float radians)
{
    const float fullTurn = 6.2831853071795864769f;
    while (!(radians >= 0.0f))
        radians += fullTurn;
    while (radians >= fullTurn)
        radians -= fullTurn;
    return static_cast<uint16_t>(radians * 1000.0f);
}
}   // namespace f4m_141cfc620

// @f4 0x141cfc650
// InvMarkerData::SetXRot   bsinvmarker.cpp:203
namespace f4m_141cfc660 {
// A game object that caches an angle as a 16-bit milliradian count.
struct AngleStorage {
    uint32_t reserved;
    int16_t angle;  // offset 4
    void InvMarkerData_SetXRot(float radians);
};

void AngleStorage::InvMarkerData_SetXRot(float radians) {
    const float kFullTurn = 6.283185307179586f;  // 2*pi
    const float kUnitsPerRadian = 1000.0f;
    while (!(radians >= 0.0f))
        radians += kFullTurn;
    while (radians >= kFullTurn)
        radians -= kFullTurn;
    angle = static_cast<int16_t>(static_cast<int64_t>(radians * kUnitsPerRadian));
}
}   // namespace f4m_141cfc660

// @f4 0x141cfc6a0
// InvMarkerData::SetYRot   bsinvmarker.cpp:213
namespace f4m_141cfc6b0 {
extern float NI_TWO_PI; // two pi

// InvMarkerData  // src: PDB 1.10.155
struct InvMarkerData
{
    void SetYRot(float afRot);

    float    fScale; // 0x00
    uint16_t usXRot; // 0x04
    uint16_t usYRot; // 0x06
    uint16_t usZRot; // 0x08
};

// InvMarkerData::SetYRot  // src: PDB 1.10.155
void InvMarkerData::SetYRot(float afRot)
{
    const float twoPi = NI_TWO_PI;
    while (!(afRot >= 0.0f))
        afRot += twoPi;
    while (afRot >= twoPi)
        afRot -= twoPi;
    usYRot = (uint16_t)(afRot * 1000.0f);
}
}   // namespace f4m_141cfc6b0

// @f4 0x141cfc6f0
// InvMarkerData::SetZRot   bsinvmarker.cpp:223
namespace f4m_141cfc700 {
class InvMarkerData {
    float zoom;
    uint16_t rotationX;
    uint16_t rotationY;
    uint16_t rotationZ;

    uint16_t ClampRotation(float radians)
    {
        const float fullTurn = 6.2831853071795864769f;
        while (!(radians >= 0.0f))
            radians += fullTurn;
        while (radians >= fullTurn)
            radians -= fullTurn;
        return static_cast<uint16_t>(radians * 1000.0f);
    }

public:
    void SetZRot(float radians);
};

// src: PC_PDB_2019 0x141cfc700
void InvMarkerData::SetZRot(float radians)
{
    rotationZ = ClampRotation(radians);
}
}   // namespace f4m_141cfc700

// @f4 0x141cfc740
// InvMarkerData::SetScale   bsinvmarker.cpp:232
namespace f4m_141cfc750 {
// Stores a float value through the destination pointer.
void InvMarkerData_SetScale(float* dst, float value)
{
    *dst = value;
}
}   // namespace f4m_141cfc750

// @f4 0x141cfc750
// InvMarkerData::LoadBinary   bsinvmarker.cpp:241
namespace f4m_141cfc760 {
class Stream_141cfc760
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;      // 0x08
};

struct Context_141cfc760
{
    char pad[0x398];
    Stream_141cfc760* stream;   // 0x398
};

struct Record_141cfc760
{
    uint32_t a;     // 0x00
    uint16_t b;     // 0x04
    uint16_t c;     // 0x06
    uint16_t d;     // 0x08
};

void InvMarkerData_LoadBinary(Record_141cfc760* record, Context_141cfc760* context)
{
    Stream_141cfc760* s = context->stream;
    s->position += s->Write(&record->b, 2);
    s = context->stream;
    s->position += s->Write(&record->c, 2);
    s = context->stream;
    s->position += s->Write(&record->d, 2);
    s = context->stream;
    s->position += s->Write(&record->a, 4);
}
}   // namespace f4m_141cfc760

// @f4 0x141cfc800
// InvMarkerData::SaveBinary   bsinvmarker.cpp:254
namespace f4m_141cfc810 {
// Binary input stream; Read returns the number of bytes read.
class InputStream_141cfc810
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t Read(void* buffer, size_t size);   // 0x30

    uint64_t position;                                // 0x08
};

struct LoadStream_141cfc810
{
    char pad000[0x3A0];
    InputStream_141cfc810* input;                     // 0x3A0

    template <class T>
    void LoadBinary(T& value)
    {
        InputStream_141cfc810* stream = input;
        stream->position += stream->Read(&value, sizeof(T));
    }
};

struct Record_141cfc810
{
    uint32_t value;      // 0x00
    uint16_t first;      // 0x04
    uint16_t second;     // 0x06
    uint16_t third;      // 0x08
};

// Loads the record's fields from the stream (the three shorts first, then the value).
void InvMarkerData_SaveBinary(Record_141cfc810* record, LoadStream_141cfc810* stream)
{
    stream->LoadBinary(record->first);
    stream->LoadBinary(record->second);
    stream->LoadBinary(record->third);
    stream->LoadBinary(record->value);
}
}   // namespace f4m_141cfc810

// @f4 0x141cfc8b0
// BSInvMarker::CreateClone   bsinvmarker.cpp:52
namespace f4m_141cfc8c0 {
class BSInvMarker;

BSInvMarker* BSInvMarker_CreateClone(BSInvMarker* self)
{
    return self;
}
}   // namespace f4m_141cfc8c0

// @f4 0x141cfc8c0
// BSInvMarker::CopyMembers   bsinvmarker.cpp:61
namespace f4m_141cfc8d0 {
struct InvMarkerData
{
    float yaw; // +0x0
    uint16_t pitch; // +0x4
    uint16_t roll; // +0x6
    uint16_t zoom; // +0x8

    InvMarkerData(const InvMarkerData& other)
        : yaw(other.yaw), pitch(other.pitch), roll(other.roll), zoom(other.zoom)
    {
    }

    InvMarkerData& operator=(const InvMarkerData& other)
    {
        yaw = other.yaw;
        pitch = other.pitch;
        roll = other.roll;
        zoom = other.zoom;
        return *this;
    }
};

void NiExtraData_CopyMembers(void) throw();

void BSInvMarker_CopyMembers(int64_t a1, int64_t a2)
{
    NiExtraData_CopyMembers();
    InvMarkerData data = *(InvMarkerData*)((uint8_t*)a1 + 0x18);
    *(InvMarkerData*)((uint8_t*)a2 + 0x18) = data;
}
}   // namespace f4m_141cfc8d0

// @f4 0x141cfc910
// BSInvMarker::LoadBinary   bsinvmarker.cpp:75
namespace f4m_141cfc920 {
// Byte source the stream reads from: slot 5 reads a block, position at 0x08.
class StreamReader_141cfc920 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream_141cfc920 {
public:
    uint64_t unk000[115];
    StreamReader_141cfc920* reader;     // 0x398
};

static inline void ReadBytes_141cfc920(Stream_141cfc920* stream, void* buffer, uint64_t size)
{
    StreamReader_141cfc920* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

struct Object_141cfc920 {
    uint8_t unk00[0x18];
    float unk18;
    uint16_t unk1c;
    uint16_t unk1e;
    uint16_t unk20;
};

extern float DAT_142c48d60;

struct Payload_141cfc920 {
    float value;
    uint16_t first;
    uint16_t second;
    uint16_t third;

    Payload_141cfc920() : value(DAT_142c48d60), first(0), second(0), third(0) {}
};

void NiExtraData_LoadBinary(Object_141cfc920* self, Stream_141cfc920* stream);

void BSInvMarker_LoadBinary(Object_141cfc920* self, Stream_141cfc920* stream)
{
    NiExtraData_LoadBinary(self, stream);
    Payload_141cfc920 payload;
    ReadBytes_141cfc920(stream, &payload.first, 2);
    ReadBytes_141cfc920(stream, &payload.second, 2);
    ReadBytes_141cfc920(stream, &payload.third, 2);
    ReadBytes_141cfc920(stream, &payload.value, 4);
    self->unk18 = payload.value;
    self->unk1c = payload.first;
    self->unk1e = payload.second;
    self->unk20 = payload.third;
}
}   // namespace f4m_141cfc920

// @f4 0x141cfca00
// BSInvMarker::LinkObject   bsinvmarker.cpp:88
namespace f4m_141cfca10 {
void NiExtraData_LinkObject();

void BSInvMarker_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141cfca10

// @f4 0x141cfca10
// BSInvMarker::RegisterStreamables   bsinvmarker.cpp:100
namespace f4m_141cfca20 {
void NiExtraData_RegisterStreamables();

void BSInvMarker_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141cfca20

// @f4 0x141cfca20
// BSInvMarker::SaveBinary   bsinvmarker.cpp:109
namespace f4m_141cfca30 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void BSInvMarker_SaveBinary(Arg* arg);
};

void NiExtraData_SaveBinary(Owner* owner, Arg* arg);
void InvMarkerData_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::BSInvMarker_SaveBinary(Arg* arg)
{
    NiExtraData_SaveBinary(this, arg);
    InvMarkerData_SaveBinary(&member, arg);
}
}   // namespace f4m_141cfca30

// @f4 0x141cfca60
// BSInvMarker::IsEqual   bsinvmarker.cpp:121
namespace f4m_141cfca70 {
void NiExtraData_IsEqual();

void BSInvMarker_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}
}   // namespace f4m_141cfca70

// @f4 0x141cfca70
// BSInvMarker::CreateObject   bsinvmarker.cpp:134
namespace f4m_141cfca80 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint8_t QEmptyString_2_destroy_empty;
extern uint8_t BSInvMarker_TagS;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Marker_141cfca80
{
    const void* const* vtable;  
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint16_t unk20;             
};

void NiExtraData_ctor(Marker_141cfca80* marker);
extern const void* const DAT_142e34088[];
void NiExtraData_SetName(Marker_141cfca80* marker, const void* arg);

struct Object_141cfca80
{
    const char* value;  
};

extern Object_141cfca80 DAT_1458d4170;
void BSFixedString_ctor(Object_141cfca80* str, const char* value);
void atexit_f(const void* obj);

Marker_141cfca80* BSInvMarker_CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Marker_141cfca80* marker = (Marker_141cfca80*)MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, 0);
    if (marker)
    {
        NiExtraData_ctor(marker);
        marker->vtable = DAT_142e34088;
        marker->unk20 = 0;
        marker->unk18 = 0x3f800000;
        NiExtraData_SetName(marker, &BSInvMarker_TagS);
    }
    else
    {
        marker = 0;
    }

    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    NiExtraData_SetName(marker, &DAT_1458d4170);
    return marker;
}
}   // namespace f4m_141cfca80

// @f4 0x141cfcb40
// BSInvMarker::BSInvMarker   bsinvmarker.cpp:34
namespace f4m_141cfcb50 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned short u20;
};

extern char BSInvMarker_TagS[];
extern void* DAT_142e34088[];
void NiExtraData_ctor();
void NiExtraData_SetName(Object*, void*);

Object* BSInvMarker_ctor(Object* apThis)
{
	NiExtraData_ctor();
	apThis->pVtable = DAT_142e34088;
	apThis->u18 = 0x3f800000;
	apThis->u20 = 0;
	NiExtraData_SetName(apThis, BSInvMarker_TagS);
	return apThis;
}
}   // namespace f4m_141cfcb50

// @f4 0x141cfcbd0
// CreateNS_BSInvMarker::Create   bsinvmarker.cpp:141
namespace f4m_141cfcbe0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSInvMarker_CreateObject();

void CreateNS_BSInvMarker_Create(void)
{
    BSInvMarker_CreateObject();
    return;
}
}   // namespace f4m_141cfcbe0

// @f4 0x141cfcc50
// BSInvMarker::`scalar deleting destructor'
namespace f4m_141cfcc60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (BSInvMarker, vtable slot 0 is its scalar deleting destructor)
class BSInvMarker
{
public:
	virtual ~BSInvMarker() { NiExtraData_dtor(this); }

	void* BSInvMarker_scalar_deleting_destructor(unsigned int flags);
};

void* BSInvMarker::BSInvMarker_scalar_deleting_destructor(unsigned int flags)
{
	this->BSInvMarker::~BSInvMarker();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141cfcc60

// @f4 0x141cfccb0
// BSInvMarker::GetRTTI   bsinvmarker.h:96
namespace f4m_141cfccc0 {
class NiRTTI;
class BSInvMarker;
extern const NiRTTI BSInvMarker_ms_RTTI;

// src: RTTI identifies the receiver of BSInvMarker_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSInvMarker_GetRTTI(const BSInvMarker*)
{
    return &BSInvMarker_ms_RTTI;
}
}   // namespace f4m_141cfccc0

// @f4 0x141cfccc0
// BSInvMarker::SetMark   bsinvmarker.h:112
namespace f4m_141cfccd0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
};

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned short u1c;
	unsigned short u1e;
	unsigned short u20;
};



void BSInvMarker_SetMark(Object* apThis, Arg1* apArg1)
{
	apThis->u1c = (unsigned short)apArg1->u4;
	apThis->u1e = (unsigned short)apArg1->u6;
	apThis->u20 = (unsigned short)apArg1->u8;
	unsigned int v0 = apArg1->u0;
	apThis->u18 = v0;
}
}   // namespace f4m_141cfccd0

// @f4 0x141cfcce0
// BSInvMarker::Tag   bsinvmarker.h:106
namespace f4m_141cfccf0 {
extern char BSInvMarker_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSInvMarker_Tag() const;
};

const void* BGSProcedureRangeExecState::BSInvMarker_Tag() const
{
    return &BSInvMarker_TagS;
}
}   // namespace f4m_141cfccf0

// @f4 0x142af58b0
// `dynamic initializer for 'BSInvMarker::TagS''   bsinvmarker.cpp:28
namespace f4m_142af58c0 {
class BSFixedString;

extern BSFixedString BSInvMarker_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeINVFixedString()
{
    BSFixedString_ctor(&BSInvMarker_TagS, "INV");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af58c0

// @f4 0x142af58e0
// `dynamic initializer for 'BSInvMarker::ms_RTTI''   bsinvmarker.cpp:25
namespace f4m_142af58f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSInvMarker_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInvMarker type by name.  src: STRING "BSInvMarker"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSInvMarker_ms_RTTI, "BSInvMarker", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af58f0

// @f4 0x142bfec20
// `dynamic atexit destructor for 'BSInvMarker::TagS''
namespace f4m_142bfec30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSInvMarker_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSInvMarker_TagS); }
}   // namespace f4m_142bfec30
