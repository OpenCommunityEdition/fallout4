#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142536d10
// MovementCorrection::MovementCorrection   movementcorrection.cpp:45
namespace f4m_142536d20 {
// Clears the first 32-bit field and the 20 bytes at +0x7C (two 64-bit values and a 32-bit value); returns the object.
char* MovementCorrection_ctor(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0;
    *reinterpret_cast<uint64_t*>(object + 0x7C) = 0;
    *reinterpret_cast<uint64_t*>(object + 0x84) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x8C) = 0;
    return object;
}
}   // namespace f4m_142536d20

// @f4 0x142536d30
// MovementCorrection::~MovementCorrection   movementcorrection.cpp:51
namespace f4m_142536d40 {
// Does nothing (an empty override or callback).
void MovementCorrection_dtor()
{
}
}   // namespace f4m_142536d40

// @f4 0x142536d40
// MovementCorrection::MovementCorrection   movementcorrection.cpp:63
namespace f4m_142536d50 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_142536d50 {
    uint32_t f00;
    uint8_t unk04[0x78];
    uint32_t f7c;
    uint32_t f80;
    uint32_t f84;
    uint32_t f88;
    uint32_t f8c;
};

extern "C" Cls_142536d50* MovementCorrection_ctor_2(Cls_142536d50* dst, Cls_142536d50* src)
{
    dst->f00 = src->f00;
    dst->f7c = src->f7c;
    dst->f80 = src->f80;
    dst->f84 = src->f84;
    dst->f88 = src->f88;
    dst->f8c = src->f8c;
    memcpy_s(&dst->f00 + 1, 0x78, &src->f00 + 1, 0x78);
    return dst;
}
}   // namespace f4m_142536d50

// @f4 0x142536db0
// MovementCorrection::operator=   movementcorrection.cpp:72
namespace f4m_142536dc0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_142536d50 {
    uint32_t f00;
    uint8_t unk04[0x78];
    uint32_t f7c;
    uint32_t f80;
    uint32_t f84;
    uint32_t f88;
    uint32_t f8c;
};

extern "C" Cls_142536d50* MovementCorrection_op_assign(Cls_142536d50* dst, Cls_142536d50* src)
{
    dst->f00 = src->f00;
    dst->f7c = src->f7c;
    dst->f80 = src->f80;
    dst->f84 = src->f84;
    dst->f88 = src->f88;
    dst->f8c = src->f8c;
    memcpy_s(&dst->f00 + 1, 0x78, &src->f00 + 1, 0x78);
    return dst;
}
}   // namespace f4m_142536dc0

// @f4 0x142536e20
// MovementCorrection::SetupCorrectionTargetPosVelAndIdle   movementcorrection.cpp:116
namespace f4m_142536e30 {
struct IdleResultMovementData {
    NiPoint3 p0; float pad0;
    NiPoint3 p1; float pad1;
    NiPoint3 p2; float pad2;
    NiPoint3 p3; float pad3;
    NiPoint3 p4; float pad4;
    NiPoint3 p5; float pad5;
    char pad6[0xa0 - 0x60];
    uint32_t fTotalTime;
    float fStartTime;
    float fEndTime;
    float fStartRotTime;
    float fEndRotTime;
};
class MovementCorrection {
public:
    void SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed);
    uint32_t eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    uint32_t fTotalTime;
};

void MovementCorrection::SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed) {
    Parameters[0] = arTargetLocation;
    Parameters[1] = arTargetOrientation;
    Parameters[2] = arTargetVelocity;
    Parameters[3] = arAnimData.p0;
    Parameters[4] = arAnimData.p1;
    Parameters[5] = arAnimData.p2;
    Parameters[6] = arAnimData.p3;
    Parameters[7] = arTargetRotSpeed;
    Parameters[8] = arAnimData.p4;
    Parameters[9] = arAnimData.p5;
    fCorrectionStartTime = arAnimData.fStartTime;
    fCorrectionEndTime = arAnimData.fEndTime;
    fCorrectionStartRotateTime = arAnimData.fStartRotTime;
    fCorrectionEndRotateTime = arAnimData.fEndRotTime;
    uint32_t t = arAnimData.fTotalTime;
    eCorrectionType = 1;
    fTotalTime = t;
}
}   // namespace f4m_142536e30

// @f4 0x142536f50
// MovementCorrection::SetupCorrectionFixedDelta   movementcorrection.cpp:92
namespace f4m_142536f60 {
// Three-component float vector (NiPoint3).
struct Point3
{
    float x;
    float y;
    float z;
};

// Rotation stored as a quaternion.
struct Quaternion
{
    float w;
    float x;
    float y;
    float z;
};

// Source transform: two points, a scale and a rotation.
struct SourceTransform
{
    Point3 origin;          // 0x00
    float pad0c;
    Point3 direction;       // 0x10
    uint8_t pad1c[0x84];
    float scale;            // 0xa0
    Quaternion rotation;    // 0xa4
};

// A typed shape record built from a source transform and two endpoints.
struct ShapeRecord
{
    uint32_t type;
    Point3 start;           // 0x04
    Point3 end;             // 0x10
    uint8_t pad1c[0xc];
    Point3 origin;          // 0x28
    Point3 direction;       // 0x34
    uint8_t pad40[0x3c];
    Quaternion rotation;    // 0x7c
    float scale;            // 0x8c
};

// Fills the record as a type-2 shape between start and end.
void MovementCorrection_SetupCorrectionFixedDelta(ShapeRecord* record, const SourceTransform* source, const Point3* start, const Point3* end)
{
    record->start = *start;
    record->end = *end;
    record->origin = source->origin;
    record->direction = source->direction;
    record->rotation = source->rotation;
    record->scale = source->scale;
    record->type = 2;
}
}   // namespace f4m_142536f60

// @f4 0x142536ff0
// MovementCorrection::SetupCorrectionUpdateToFaceTarget   movementcorrection.cpp:146
namespace f4m_142537000 {
struct IdleResultMovementData {
    NiPoint3 p0; float pad0;
    NiPoint3 p1; float pad1;
    NiPoint3 p2; float pad2;
    NiPoint3 p3; float pad3;
    NiPoint3 p4; float pad4;
    NiPoint3 p5; float pad5;
    char pad6[0xa0 - 0x60];
    uint32_t fTotalTime;
    float fStartTime;
    float fEndTime;
    float fStartRotTime;
    float fEndRotTime;
};
class MovementCorrection {
public:
    void SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed);
    uint32_t eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    uint32_t fTotalTime;
};

void MovementCorrection::SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed) {
    Parameters[0] = arTargetLocation;
    Parameters[1] = arTargetOrientation;
    Parameters[2] = arTargetVelocity;
    Parameters[3] = arAnimData.p0;
    Parameters[4] = arAnimData.p1;
    Parameters[5] = arAnimData.p2;
    Parameters[6] = arAnimData.p3;
    Parameters[7] = arTargetRotSpeed;
    Parameters[8] = arAnimData.p4;
    Parameters[9] = arAnimData.p5;
    fCorrectionStartTime = arAnimData.fStartTime;
    fCorrectionEndTime = arAnimData.fEndTime;
    fCorrectionStartRotateTime = arAnimData.fStartRotTime;
    fCorrectionEndRotateTime = arAnimData.fEndRotTime;
    uint32_t t = arAnimData.fTotalTime;
    eCorrectionType = 3;
    fTotalTime = t;
}
}   // namespace f4m_142537000

// @f4 0x142537120
// MovementCorrection::ClearCorrection   movementcorrection.cpp:168
namespace f4m_142537130 {
struct Obj {
    int m_value;
};

void MovementCorrection_ClearCorrection(Obj* self) { self->m_value = 0; }
}   // namespace f4m_142537130

// @f4 0x142537130
// MovementCorrection::ComputeCorrection   movementcorrection.cpp:178
namespace f4m_142537140 {
bool MovementCorrection_ComputeCorrectionTargetPosVelAndIdle(void* object, void* first, void* second);
bool MovementCorrection_ComputeCorrectionFixedDelta(void* object, void* first, void* second);

// Dispatches on the kind in the first field: kinds 1 and 3 go to MovementCorrection_ComputeCorrectionTargetPosVelAndIdle, kind 2 to MovementCorrection_ComputeCorrectionFixedDelta; any other
// kind answers false.
bool MovementCorrection_ComputeCorrection(uint32_t* object, void* first, void* second)
{
    switch (*object) {
    case 1:
    case 3:
        return MovementCorrection_ComputeCorrectionTargetPosVelAndIdle(object, first, second);
    case 2:
        return MovementCorrection_ComputeCorrectionFixedDelta(object, first, second);
    }
    return false;
}
}   // namespace f4m_142537140

// @f4 0x142537160
// MovementCorrection::Write   movementcorrection.cpp:382
namespace f4m_142537170 {
struct Cls_142537170 {
    uint8_t unk00[0xc];
    float f0c[28];
    float f7c;
    float f80;
    float f84;
    float f88;
    float f8c;
};

struct Vtbl_142537170 {
    uint8_t unk00[8];
    void (*fn08)(void* self, float value);
    uint8_t unk10[0x10];
    void (*fn20)(void* self, uint32_t value);
};

extern "C" void MovementCorrection_Write(Cls_142537170* self, void* writer)
{
    Vtbl_142537170* vtbl = *reinterpret_cast<Vtbl_142537170**>(writer);
    vtbl->fn20(writer, *reinterpret_cast<uint32_t*>(self));
    float* p = self->f0c;
    for (int i = 0; i < 10; ++i) {
        Vtbl_142537170* v = *reinterpret_cast<Vtbl_142537170**>(writer);
        v->fn08(writer, *(p - 2));
        v = *reinterpret_cast<Vtbl_142537170**>(writer);
        v->fn08(writer, *(p - 1));
        v = *reinterpret_cast<Vtbl_142537170**>(writer);
        v->fn08(writer, *p);
        p += 3;
    }
    Vtbl_142537170* v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f7c);
    v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f80);
    v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f8c);
    v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f84);
    v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f88);
}
}   // namespace f4m_142537170

// @f4 0x142537240
// MovementCorrection::Read   movementcorrection.cpp:399
namespace f4m_142537250 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_142537250;
struct MovementCorrection;

struct Object_142537250
{
    virtual void vf0();
    virtual void vf1(void*);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct MovementCorrection
{
    void Read(Object_142537250* arStream);
    int m0; // +0x0
    uint8_t pad4[0x8];
    unsigned char mc; // +0xc
    uint8_t padd[0x6f];
    unsigned char m7c; // +0x7c
    uint8_t pad7d[0x3];
    unsigned char m80; // +0x80
    uint8_t pad81[0x3];
    unsigned char m84; // +0x84
    uint8_t pad85[0x3];
    unsigned char m88; // +0x88
    uint8_t pad89[0x3];
    unsigned char m8c; // +0x8c
};


// src: PC_PDB_2019 0x142537250
void MovementCorrection::Read(Object_142537250* arStream)
{
    {
        int tmp;
        arStream->vf4(&tmp);
        this->m0 = tmp;
    }
    void* cur = &this->mc;
    __int64 cur2 = 0xa;
    do
    {
        arStream->vf1((uint8_t*)cur - 8);
        arStream->vf1((uint8_t*)cur - 4);
        arStream->vf1(cur);
        cur = (uint8_t*)cur + 0xc;
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    arStream->vf1(&this->m7c);
    arStream->vf1(&this->m80);
    arStream->vf1(&this->m8c);
    arStream->vf1(&this->m84);
    arStream->vf1(&this->m88);
}
}   // namespace f4m_142537250

// @f4 0x142537320
// MovementCorrection::SetTargetLocation   movementcorrection.cpp:421
namespace f4m_142537330 {
struct Source_142537330 { int value0, value1, value2; };
struct Target_142537330 { int status, value0, value1, value2; };

bool MovementCorrection_SetTargetLocation(Target_142537330* self, const Source_142537330* src)
{
    bool ok = (self->status == 1 || self->status == 3);
    if (ok)
    {
        self->value0 = src->value0;
        self->value1 = src->value1;
        self->value2 = src->value2;
    }
    return ok;
}
}   // namespace f4m_142537330

// @f4 0x142537df0
// BSPathingStreamRead::ReadEnum<enum MovementCorrection::CORRECTION_TYPE>   bspathingstream.h:142
namespace f4m_142537e00 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142537e00 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source142537e00* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142537e00

// @f4 0x142b3c590
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3c5a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3c5a0

// @f4 0x142b3c5b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3c5c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3c5c0

// @f4 0x142b3c5d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3c5e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3c5e0

// @f4 0x142b3c5f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3c600 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3c600

// @f4 0x142b3c610
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3c620 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3c620
