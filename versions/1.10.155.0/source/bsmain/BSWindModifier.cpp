#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141cbb860
// BSWindModifier::CreateClone   bswindmodifier.cpp:86
namespace f4m_141cbb870 {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void MemoryManager_UpdateInitState(int* state);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142e2f118[];

class NiCloningProcess;

class BSWindModifier
{
public:
    const void* const* vtable;
    void* unk08;
    void* name;
    uint32_t order;
    uint32_t unk1c;
    void* target;
    bool active;
    uint32_t unk2c;
    float strength;

    BSWindModifier* NiPSysModifier_ctor();
    void NiPSysModifier_CopyMembers(BSWindModifier* clone, NiCloningProcess& process);

    void CopyMembers(BSWindModifier* clone, NiCloningProcess& process)
    {
        NiPSysModifier_CopyMembers(clone, process);
        clone->strength = strength;
    }

    BSWindModifier* CreateClone(NiCloningProcess& process);
};

// src: RTTI (BSWindModifier vtable, slot 26 = NiObject::CreateClone)
// Clones the wind modifier: builds a new one and copies the base modifier data and the strength.
BSWindModifier* BSWindModifier::CreateClone(NiCloningProcess& process)
{
    if (DAT_1438cce00 != 2)
        DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    BSWindModifier* clone;
    void* memory = DAT_1438cc980.Allocate(0x38, 0, false);
    if (memory)
    {
        clone = static_cast<BSWindModifier*>(memory);
        clone->NiPSysModifier_ctor();
        clone->strength = 1.0f;
        clone->vtable = DAT_142e2f118;
        clone->order = 0xfa0;
    }
    else
    {
        clone = 0;
    }
    CopyMembers(clone, process);
    return clone;
}
}   // namespace f4m_141cbb870

// @f4 0x141cbb900
// BSWindModifier::CopyMembers   bswindmodifier.cpp:97
namespace f4m_141cbb910 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
};

void NiPSysModifier_CopyMembers();

void BSWindModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	unsigned int v0 = apThis->u30;
	apArg1->u30 = v0;
}
}   // namespace f4m_141cbb910

// @f4 0x141cbb930
// BSWindModifier::LoadBinary   bswindmodifier.cpp:126
namespace f4m_141cbb940 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x30.  src: reasoned name
struct Record {
    char unknown000[0x30];
    uint32_t value;

    void BSWindModifier_LoadBinary(File* file);
};

void NiPSysModifier_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSWindModifier_LoadBinary(File* file)
{
    NiPSysModifier_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cbb940

// @f4 0x141cbb980
// BSWindModifier::LinkObject   bswindmodifier.cpp:137
namespace f4m_141cbb990 {
void NiPSysModifier_LinkObject();

void BSWindModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141cbb990

// @f4 0x141cbb990
// BSWindModifier::RegisterStreamables   bswindmodifier.cpp:147
namespace f4m_141cbb9a0 {
void NiPSysModifier_RegisterStreamables();

void BSWindModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141cbb9a0

// @f4 0x141cbb9a0
// BSWindModifier::SaveBinary   bswindmodifier.cpp:156
namespace f4m_141cbb9b0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x30.  src: reasoned name
struct Record {
    char unknown000[0x30];
    uint32_t value;

    void BSWindModifier_SaveBinary(File* file);
};

void NiPSysModifier_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSWindModifier_SaveBinary(File* file)
{
    NiPSysModifier_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cbb9b0

// @f4 0x141cbba40
// BSWindModifier::CreateObject   bswindmodifier.cpp:116
namespace f4m_141cbba50 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x14];
	unsigned int u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2f118[];
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_ctor(Result1*);

Result1* BSWindModifier_CreateObject()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	NiPSysModifier_ctor(r1);
	r1->u30 = 0x3f800000;
	r1->pVtable = DAT_142e2f118;
	r1->u18 = 0xfa0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cbba50

// @f4 0x141cbbac0
// BSWindModifier::BSWindModifier   bswindmodifier.cpp:37
namespace f4m_141cbbad0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x14];
	unsigned int u30;
};
extern void* DAT_142e2f118[];
void NiPSysModifier_ctor(Object* apThis);

Object* BSWindModifier_ctor(Object* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = DAT_142e2f118;
	apThis->u30 = 0x3f800000;
	apThis->u18 = 0xfa0;
	return apThis;
}
}   // namespace f4m_141cbbad0

// @f4 0x141cbbb00
// BSWindModifier::SetWind   bswindmodifier.cpp:190
namespace f4m_141cbbb10 {
// A point or direction in space.  src: Gamebryo naming
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    float x;
    float y;
    float z;
};

float sinf(float angle);
float cosf(float angle);

// The wind: its direction scaled by its strength.
extern NiPoint3 BSWindModifier_WindDir;
// The height component used for the wind direction.
extern float DAT_145c08da8;

// Sets the wind from a speed and a compass angle in radians.
void BSWindModifier_SetWind(float speed, float angle)
{
    float strength = speed * 100.0f;
    float y = sinf(angle);
    float x = cosf(angle);
    BSWindModifier_WindDir = NiPoint3(x, y, DAT_145c08da8) * strength;
}
}   // namespace f4m_141cbbb10

// @f4 0x141cbbb90
// BSWindModifier::Update   bswindmodifier.cpp:53
namespace f4m_141cbbba0 {
// src: reasoned layout. One particle of a particle system (32 bytes).
struct ParticleRecord {
    NiPoint3 position;  // 00
    float unk0C;
    float unk10;
    float birthTime;    // 14
    float unk18;
    float unk1C;
};

// src: reasoned layout. The particle data a modifier updates.
struct ParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;       // 14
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
    ParticleRecord* particles;  // 90
};

extern float BSWindModifier_WindDir;  // the wind direction: x
extern float DAT_146098bf4;  // y
extern float DAT_146098bf8;  // z

// src: RTTI (.?AVBSWindModifier@@); fields from this function
class BSWindModifier {
public:
    virtual ~BSWindModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float strength;  // 30
};

// src: RTTI (slot 40 of BSWindModifier's vtable) and a reasoned name. Pushes every active particle along the wind by
// its age times the modifier's strength.
bool Update(BSWindModifier* modifier, float time, ParticleData* data)
{
    uint16_t count = data->activeCount;
    if (count) {
        ParticleRecord* particle = data->particles;
        uint32_t i = count;
        while (i) {
            --i;
            float age = time - particle->birthTime;
            float push = (age >= 0.0f ? age : 0.0f) * modifier->strength;
            float wx = BSWindModifier_WindDir * push;
            float wy = DAT_146098bf4 * push;
            float wz = DAT_146098bf8 * push;
            NiPoint3 moved = { wx + particle->position.x, wy + particle->position.y, wz + particle->position.z };
            particle->position = moved;
            ++particle;
        }
    }
    return true;
}
}   // namespace f4m_141cbbba0

// @f4 0x141cbbc20
// CreateNS_BSWindModifier::Create   bswindmodifier.cpp:119
namespace f4m_141cbbc30 {
void BSWindModifier_CreateObject();

void CreateNS_BSWindModifier_Create(void)
{
    BSWindModifier_CreateObject();
    return;
}
}   // namespace f4m_141cbbc30

// @f4 0x141cbbc30
// BSWindModifier::~BSWindModifier
namespace f4m_141cbbc40 {
void NiPSysModifier_dtor();

void BSWindModifier_dtor(void)
{
    NiPSysModifier_dtor();
    return;
}
}   // namespace f4m_141cbbc40

// @f4 0x141cbbc40
// BSWindModifier::`scalar deleting destructor'
namespace f4m_141cbbc50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* BSWindModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cbbc50

// @f4 0x141cbbca0
// BSWindModifier::GetRTTI   bswindmodifier.h:45
namespace f4m_141cbbcb0 {
struct NiRTTI;
extern const NiRTTI BSWindModifier_ms_RTTI;

class BSWindModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSWindModifier::GetRTTI() const
{
    return &BSWindModifier_ms_RTTI;
}
}   // namespace f4m_141cbbcb0

// @f4 0x141cbbcb0
// BSWindModifier::QStrength   bswindmodifier.h:56
namespace f4m_141cbbcc0 {
struct Self141cbbcc0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - float accessor at offset 0x30
float BSWindModifier_QStrength(Self141cbbcc0* self)
{
    return self->value;
}
}   // namespace f4m_141cbbcc0

// @f4 0x141cbbcc0
// BSWindModifier::SetStrength   bswindmodifier.h:54
namespace f4m_141cbbcd0 {
struct Self141cbbcd0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - float accessor at offset 0x30
void BSWindModifier_SetStrength(Self141cbbcd0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141cbbcd0

// @f4 0x142af4760
// `dynamic initializer for 'BSWindModifier::WindDir''   bswindmodifier.cpp:30
namespace f4m_142af4770 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float BSWindModifier_WindDir;
extern float DAT_146098bf4;
extern float DAT_146098bf8;

void init_WindDir()
{
    BSWindModifier_WindDir = NiPoint3_ZERO;
    DAT_146098bf4 = DAT_145c08da4;
    DAT_146098bf8 = DAT_145c08da8;
}
}   // namespace f4m_142af4770

// @f4 0x142af47a0
// `dynamic initializer for 'BSWindModifier::ms_RTTI''   bswindmodifier.cpp:24
namespace f4m_142af47b0 {
extern uint8_t BSWindModifier_ms_RTTI;
extern uint8_t NiPSysModifier_ms_RTTI;

void NiRTTI_ctor(void* owner, const char* name, void* info);

// Tail-calls NiRTTI_ctor with two static records and the class name "BSWindModifier".
void init_ms_RTTI() {
    return NiRTTI_ctor(&BSWindModifier_ms_RTTI, "BSWindModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af47b0
