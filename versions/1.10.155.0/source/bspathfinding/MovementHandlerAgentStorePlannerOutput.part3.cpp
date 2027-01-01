#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x1425509a0
// MovementHandlerAgentStorePlannerOutput::MovementHandlerAgentStorePlannerOutput   movementhandleragentstoreplanneroutput.cpp:26
namespace f4m_1425509b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    uint8_t pad3c[0x4];
    int m40; // +0x40
    uint8_t pad44[0xc];
    float m50; // +0x50
    float m54; // +0x54
    float m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_143035838[];
extern unsigned char DAT_1430358b0[];
extern unsigned char DAT_1430358d8[];
void MovementHandlerAgent_ctor(void*);

void* MovementHandlerAgentStorePlannerOutput_ctor(Object* apArg1)
{
    MovementHandlerAgent_ctor(apArg1);
    apArg1->m0 = DAT_143035838;
    apArg1->m18 = DAT_1430358b0;
    apArg1->m20 = DAT_1430358d8;
    apArg1->m30 = NiPoint3_ZERO;
    apArg1->m34 = DAT_145c08da4;
    apArg1->m38 = DAT_145c08da8;
    (&apArg1->m40)[0] = 0;
    apArg1->m50 = NiPoint3_ZERO;
    apArg1->m54 = DAT_145c08da4;
    (&apArg1->m58)[0] = DAT_145c08da8;
    apArg1->m60 = 0;
    return apArg1;
}
}   // namespace f4m_1425509b0

// @f4 0x142550b90
// MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta   movementhandleragentstoreplanneroutput.cpp:94
namespace f4m_142550ba0 {
// MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta  // src: PC_PDB_2019 0x142550ba0


// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).
// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator-)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (constructors, the conversion to __m128, operator-, operator=)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
    }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }

    const NiPoint3A& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QEulerAngles, QSpeed, SetEulerAnglesAndSpeed and its parameters)
class MovementVector
{
public:
    const NiPoint3A& QEulerAngles() const { return EulerAngles; }
    float QSpeed() const { return fSpeed; }
    void SetEulerAnglesAndSpeed(const NiPoint3& arEulerAngles, float afSpeed)
    {
        EulerAngles = arEulerAngles;
        fSpeed = afSpeed;
    }

    NiPoint3A EulerAngles;
    float fSpeed;
};

class BSPathingLocation;

// src: PDB 1.10.155 (virtual slots 0-4, GetEulerAngles and its parameter)
struct IMovementState
{
    void GetEulerAngles(NiPoint3& arRetEulerAngles) const { DoGetEulerAngles(arRetEulerAngles); }

    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, member, destructor)
class MovementAgent : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// src: PDB 1.10.155 (destructor)
struct IPipelineStageInterface
{
    virtual ~IPipelineStageInterface();
};

class BSFixedString;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;

// src: PDB 1.10.155 (members)
struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

struct MovementHandlerAgentUpdateDataLargeDelta;

// src: PDB 1.10.155 (base, virtual slots 1-3)
struct IMovementHandlerAgent : public IPipelineStageInterface
{
    virtual const BSFixedString& GetHandlerAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta&) = 0;
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta&) = 0;
};

// src: PDB 1.10.155 (bases)
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent
{
};

// src: PDB 1.10.155 (destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base)
class IMovementQueryDesiredDeltas : public IMovementInterface
{
};

// src: PDB 1.10.155 (members; the two arenas before Translation are one gap)
struct MovementHandlerUpdateDataSmallDelta
{
    uint8_t unknown000[0x80];
    MovementVector Translation;
    NiPoint3 Angle;
};

class IMovementControllerRegisterInterface;

// src: PDB 1.10.155 (bases, members, UpdateSmallDelta's access)
class MovementHandlerAgentStorePlannerOutput : public MovementHandlerAgent, public IMovementQueryDesiredDeltas
{
public:
    struct StateData
    {
        MovementVector Translation;
        NiPoint3 Angle;
    };

private:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

public:
    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

void MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiPoint3 eulerAngles;
    pMovementState->GetEulerAngles(eulerAngles);
    State.Angle = arUpdateData.rUpdateData.Angle - eulerAngles;
    State.Translation.SetEulerAnglesAndSpeed(arUpdateData.rUpdateData.Translation.QEulerAngles() - eulerAngles,
                                             arUpdateData.rUpdateData.Translation.QSpeed());
}
}   // namespace f4m_142550ba0

// @f4 0x142550c60
// MovementHandlerAgentStorePlannerOutput::GetDesiredMovementSpeed   movementhandleragentstoreplanneroutput.cpp:112
namespace f4m_142550c70 {
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float MovementHandlerAgentStorePlannerOutput_GetDesiredMovementSpeed(Obj* self) { return self->m_value; }
}   // namespace f4m_142550c70

// @f4 0x142550c70
// MovementHandlerAgentStorePlannerOutput::GetDesiredMovementAngle   movementhandleragentstoreplanneroutput.cpp:118
namespace f4m_142550c80 {
struct FUN_142550c80_Sub {
    void* vtable;
};

struct FUN_142550c80_Out {
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

extern "C" void MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle(void* self, FUN_142550c80_Out* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    FUN_142550c80_Sub* sub = *reinterpret_cast<FUN_142550c80_Sub**>(base - 0x10);
    void** vtable = *reinterpret_cast<void***>(sub);
    typedef void (*VFunc)(FUN_142550c80_Sub*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[4]);
    uint8_t local[8];
    func(sub, local);
    out->unk00 = *reinterpret_cast<uint32_t*>(base + 0x10);
    out->unk04 = *reinterpret_cast<uint32_t*>(base + 0x14);
    out->unk08 = *reinterpret_cast<float*>(base + 0x18) - *reinterpret_cast<float*>(local + 8);
}
}   // namespace f4m_142550c80

// @f4 0x142550cc0
// MovementHandlerAgentStorePlannerOutput::GetDesiredAngle   movementhandleragentstoreplanneroutput.cpp:127
namespace f4m_142550cd0 {
struct Vec3_142550cd0 {
    float x;
    float y;
    float z;
};

struct Cls_142550cd0 {
    uint8_t unk00[0x30];
    float f30;
    float f34;
    float f38;
};

extern "C" void MovementHandlerAgentStorePlannerOutput_GetDesiredAngle(Cls_142550cd0* self, Vec3_142550cd0* out)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 0x10);
    void** vtable = *reinterpret_cast<void***>(obj);
    Vec3_142550cd0 tmp;
    reinterpret_cast<void(__fastcall*)(void*, Vec3_142550cd0*)>(vtable[4])(obj, &tmp);
    out->x = self->f30;
    out->y = self->f34;
    out->z = self->f38;
    out->x -= tmp.x;
    out->y -= tmp.y;
    out->z -= tmp.z;
}
}   // namespace f4m_142550cd0

// @f4 0x142550d30
// MovementHandlerAgentStorePlannerOutput::SaveGame   movementhandleragentstoreplanneroutput.cpp:136
namespace f4m_142550d40 {
class Writer_142550d40 {
public:
    virtual void Entry00();
    virtual void WriteFloat(float value);
};

struct Settings_142550d40 {
    uint8_t unk00[0x30];
    float value30;
    float value34;
    float value38;
    uint32_t unk3c;
    float value40;
    uint8_t unk44[0xc];
    float value50;
    float value54;
    float value58;
};

void MovementHandlerAgentStorePlannerOutput_SaveGame(Settings_142550d40* self, Writer_142550d40* writer)
{
    writer->WriteFloat(self->value30);
    writer->WriteFloat(self->value34);
    writer->WriteFloat(self->value38);
    writer->WriteFloat(self->value40);
    writer->WriteFloat(self->value50);
    writer->WriteFloat(self->value54);
    writer->WriteFloat(self->value58);
}
}   // namespace f4m_142550d40

// @f4 0x142550dc0
// MovementHandlerAgentStorePlannerOutput::LoadGame   movementhandleragentstoreplanneroutput.cpp:144
namespace f4m_142550dd0 {
class Stream_142550dd0
{
public:
    virtual void v00();
    virtual void Value(void* value);
};

struct Output_142550dd0
{
    char pad00[0x30];
    float a;            // 0x30
    float b;            // 0x34
    float c;            // 0x38
    char pad3c[4];
    float d;            // 0x40
    char pad44[0x50 - 0x44];
    uint32_t e;         // 0x50
    uint32_t f;         // 0x54
    uint32_t g;         // 0x58

    void MovementHandlerAgentStorePlannerOutput_LoadGame(Stream_142550dd0* stream);
};

void Output_142550dd0::MovementHandlerAgentStorePlannerOutput_LoadGame(Stream_142550dd0* stream)
{
    struct V3 { float x, y, z; } v; float w;
    stream->Value(&v.x);
    stream->Value(&v.y);
    stream->Value(&v.z);
    stream->Value(&w);
    a = v.x; b = v.y; c = v.z; d = w;
    stream->Value(&e);
    stream->Value(&f);
    stream->Value(&g);
}
}   // namespace f4m_142550dd0

// @f4 0x142551030
// MovementHandlerAgentStorePlannerOutput::~MovementHandlerAgentStorePlannerOutput
namespace f4m_142551040 {
// MovementHandlerAgentStorePlannerOutput_dtor: runs IMovementQueryDesiredDeltas_dtor on its part at +0x20, then MovementHandlerAgent_dtor on itself.
// src: reasoned (name unknown)
struct Inner_142551040 {
    uint64_t unk00;  // 00

    void IMovementQueryDesiredDeltas_dtor();
};

struct Object_142551040 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_142551040 part;  // 20

    void MovementHandlerAgent_dtor();
    void MovementHandlerAgentStorePlannerOutput_dtor();
};

void Object_142551040::MovementHandlerAgentStorePlannerOutput_dtor()
{
    part.IMovementQueryDesiredDeltas_dtor();
    MovementHandlerAgent_dtor();
}
}   // namespace f4m_142551040

// @f4 0x1425511b0
// MovementHandlerAgentStorePlannerOutput::`scalar deleting destructor'
namespace f4m_1425511c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void IMovementQueryDesiredDeltas_dtor(void* ptr);
void MovementHandlerAgent_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementHandlerAgentStorePlannerOutput_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    IMovementQueryDesiredDeltas_dtor(self + 32);
    MovementHandlerAgent_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425511c0

// @f4 0x142c03cb0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentStorePlannerOutput''
namespace f4m_142c03cc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594f58;

void destroy_autoRegisterMovementHandlerAgentStorePlannerOutput()
{
    DAT_146594f58 = &DAT_142c69048;
}
}   // namespace f4m_142c03cc0
