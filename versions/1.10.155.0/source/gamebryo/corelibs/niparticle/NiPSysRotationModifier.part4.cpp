#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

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
