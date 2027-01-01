#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c780c0
// NiPSysRotationModifier::CopyMembers   nipsysrotationmodifier.cpp:154
namespace f4m_141c780d0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned char u4c;
	unsigned char u4d;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned char u4c;
	unsigned char u4d;
};

void NiPSysModifier_CopyMembers();

void NiPSysRotationModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u4d = (unsigned char)apThis->u4d;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u4c = (unsigned char)apThis->u4c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	unsigned int v0 = apThis->u48;
	apArg1->u48 = v0;
}
}   // namespace f4m_141c780d0

// @f4 0x141c78120
// NiPSysRotationModifier::LoadBinary   nipsysrotationmodifier.cpp:173
namespace f4m_141c78130 {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual size_t Read(void* buffer, size_t byteCount);

    size_t bytesRead;
};

struct NiStream {
    uint8_t padding_0[0x200];
    uint32_t nifVersion;
    uint8_t padding_204[0x194];
    NiBinaryStream* binaryStream;

    void ReadBytes(void* buffer, size_t byteCount) {
        NiBinaryStream* source = binaryStream;
        source->bytesRead += source->Read(buffer, byteCount);
    }
};

struct NiPSysRotationModifier;

void NiPSysModifier_LoadBinary(NiPSysRotationModifier* modifier, NiStream* stream);
void NiPoint3_LoadBinary(void* axis, NiStream* stream);

struct NiPSysRotationModifier {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void LoadBinary(NiStream* stream);

    uint8_t base_8[0x28];
    float initialRotSpeed;
    float initialRotSpeedVar;
    float initialRotAngle;
    float initialRotAngleVar;
    float initialAxis[3];
    bool randomRotSpeedSign;
    bool randomInitialAxis;
};

// src: RTTI (NiPSysRotationModifier, virtual function slot 27); field names from the New Vegas twin; the method name is reasoned from what the slot does (it reads the object from a stream)
void NiPSysRotationModifier::LoadBinary(NiStream* stream)
{
    NiPSysModifier_LoadBinary(this, stream);
    stream->ReadBytes(&initialRotSpeed, 4);
    if (stream->nifVersion >= 0x14000002) {
        stream->ReadBytes(&initialRotSpeedVar, 4);
        stream->ReadBytes(&initialRotAngle, 4);
        stream->ReadBytes(&initialRotAngleVar, 4);
        uint8_t flag;
        stream->ReadBytes(&flag, 1);
        randomInitialAxis = flag != 0;
    }
    uint8_t signFlag;
    stream->ReadBytes(&signFlag, 1);
    randomRotSpeedSign = signFlag != 0;
    NiPoint3_LoadBinary(initialAxis, stream);
}
}   // namespace f4m_141c78130

// @f4 0x141c78240
// NiPSysRotationModifier::LinkObject   nipsysrotationmodifier.cpp:196
namespace f4m_141c78250 {
void NiPSysModifier_LinkObject();

void NiPSysRotationModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141c78250

// @f4 0x141c78250
// NiPSysRotationModifier::RegisterStreamables   nipsysrotationmodifier.cpp:221
namespace f4m_141c78260 {
void NiPSysModifier_RegisterStreamables();

void NiPSysRotationModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c78260

// @f4 0x141c78260
// NiPSysRotationModifier::SaveBinary   nipsysrotationmodifier.cpp:226
namespace f4m_141c78270 {
class Stream_141c7fd90;

// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class StreamWriter_141c78270 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(const void* buffer, uint32_t size);

    uint64_t field08;
};

class Stream_141c78270 {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    StreamWriter_141c78270* writer;
};

static inline void WriteBytes_141c78270(Stream_141c78270* stream, const void* buffer, uint32_t size)
{
    StreamWriter_141c78270* writer = stream->writer;
    writer->field08 += writer->unk30(buffer, size);
}

static inline void WriteByte_141c78270(Stream_141c78270* stream, uint8_t value)
{
    WriteBytes_141c78270(stream, &value, 1);
}

struct Record_141c7fd90;

struct Object_141c78270 {
    uint8_t field00[0x30];
    uint32_t field30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint64_t unk40;
    uint8_t unk48[4];
    uint8_t unk4c;
    uint8_t unk4d;
};

void NiPSysModifier_SaveBinary(Object_141c78270* self, Stream_141c78270* stream);
void NiPoint3_SaveBinary(Record_141c7fd90*,Stream_141c7fd90*);

void NiPSysRotationModifier_SaveBinary(Object_141c78270* self, Stream_141c78270* stream)
{
    NiPSysModifier_SaveBinary(self, stream);
    WriteBytes_141c78270(stream, &self->field30, 4);
    WriteBytes_141c78270(stream, &self->unk34, 4);
    WriteBytes_141c78270(stream, &self->unk38, 4);
    WriteBytes_141c78270(stream, &self->unk3c, 4);
    WriteByte_141c78270(stream, self->unk4d);
    WriteByte_141c78270(stream, self->unk4c);
    NiPoint3_SaveBinary((Record_141c7fd90*)&self->unk40, (Stream_141c7fd90*)stream);
}
}   // namespace f4m_141c78270

// @f4 0x141c78b50
// NiPSysRotationModifier::PostLinkObject   nipsysrotationmodifier.cpp:201
namespace f4m_141c78b60 {
// src: modding community (Gamebryo NiPSysData: the active particle count and the per-particle rotation speeds)
struct NiPSysData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;     // 14
    uint16_t unk16;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    float* rotationSpeeds;    // 98
};

// src: modding community (NiParticleSystem: its particle data at +0x160)
struct NiParticleSystem {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    NiPSysData* data;         // 160
};

// src: modding community (NiStream: the version of the file being read at +0x200)
struct NiStream {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    uint32_t fileVersion;     // 200
};

// src: RTTI (.?AVNiPSysRotationModifier@@); fields from this function, names from the modding community (Gamebryo)
class NiPSysRotationModifier {
public:
    virtual ~NiPSysRotationModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    NiParticleSystem* target;      // 20
    void* unk28;
    float initialRotationSpeed;    // 30
};

void NiObject_PostLinkObject(NiPSysRotationModifier* modifier, NiStream& stream);  // the base PostLinkObject

// src: modding community (NiObject::PostLinkObject, slot 33, overridden by NiPSysRotationModifier) and RTTI. Files
// older than 20.0.0.2 have no per-particle rotation speeds, so every particle gets the initial speed.
void PostLinkObject(NiPSysRotationModifier* modifier, NiStream& stream)
{
    NiObject_PostLinkObject(modifier, stream);
    if (stream.fileVersion < 0x14000002) {
        float* speeds = modifier->target->data->rotationSpeeds;
        if (speeds) {
            for (uint16_t i = 0; i < modifier->target->data->activeCount; ++i) {
                speeds[i] = modifier->initialRotationSpeed;
            }
        }
    }
}
}   // namespace f4m_141c78b60

// @f4 0x141c78bc0
// NiPSysRotationModifier::NiPSysRotationModifier   nipsysrotationmodifier.cpp:43
namespace f4m_141c78bd0 {
// src: PC_PDB_2019 0x141c78bd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiPSysModifier
{
protected:
    NiPSysModifier();
    virtual ~NiPSysModifier();
    uint8_t pad08[0x28];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 NiPoint3_UNIT_X;

class NiPSysRotationModifier : public NiPSysModifier
{
public:
protected:
    NiPSysRotationModifier();

public:
    float m_fInitialRotSpeed;   // 30
    float m_fInitialRotSpeedVar;   // 34
    float m_fInitialRotAngle;   // 38
    float m_fInitialRotAngleVar;   // 3C
    NiPoint3 m_kInitialAxis;   // 40 NiPoint3
    bool m_bRandomInitialAxis;   // 4C
    bool m_bRandomRotSpeedSign;   // 4D
};

NiPSysRotationModifier::NiPSysRotationModifier()
    : NiPSysModifier(), m_fInitialRotSpeed(0.0f), m_fInitialRotSpeedVar(0.0f), m_fInitialRotAngle(0.0f), m_fInitialRotAngleVar(0.0f), m_kInitialAxis(NiPoint3_UNIT_X), m_bRandomInitialAxis(true), m_bRandomRotSpeedSign(false)
{
}
}   // namespace f4m_141c78bd0

// @f4 0x141c78c20
// CreateNS_NiPSysRotationModifier::Create   nipsysrotationmodifier.cpp:170
namespace f4m_141c78c30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysRotationModifier_CreateObject();

void CreateNS_NiPSysRotationModifier_Create(void)
{
    NiPSysRotationModifier_CreateObject();
    return;
}
}   // namespace f4m_141c78c30

// @f4 0x141c78c40
// NiPSysRotationModifier::`scalar deleting destructor'
namespace f4m_141c78c50 {
extern "C" void NiPSysModifier_dtor(void *obj);
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct ObjStub
{
    // src: reasoned name - runs the base teardown, then returns the block to the pool when the flag asks for it.
    void *DestroyAndRelease(unsigned int mode);
};

void *ObjStub::DestroyAndRelease(unsigned int mode)
{
    NiPSysModifier_dtor(this);

    if (mode & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_141c78c50

// @f4 0x141c78cb0
// NiPSysRotationModifier::GetRTTI   nipsysrotationmodifier.h:26
namespace f4m_141c78cc0 {
struct NiRTTI;
extern const NiRTTI NiPSysRotationModifier_ms_RTTI;

class NiPSysRotationModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysRotationModifier::GetRTTI() const
{
    return &NiPSysRotationModifier_ms_RTTI;
}
}   // namespace f4m_141c78cc0

// @f4 0x142af3c40
// `dynamic initializer for 'NiPSysRotationModifier::ms_RTTI''   nipsysrotationmodifier.cpp:21
namespace f4m_142af3c50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysRotationModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysRotationModifier type by name.  src: STRING "NiPSysRotationModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysRotationModifier_ms_RTTI, "NiPSysRotationModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af3c50
