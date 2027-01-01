#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1425345a0
// BSPathingFaceTarget::Write   bspathingfacetarget.cpp:28
namespace f4m_1425345b0 {
class DispatchInterface1425345b0_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1425345b0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_5e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_76 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t BSPathingFaceTarget_Write(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    reinterpret_cast<DispatchInterface1425345b0_18*>(arg2)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface1425345b0_26*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    reinterpret_cast<DispatchInterface1425345b0_34*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface1425345b0_42*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0xc);
    reinterpret_cast<DispatchInterface1425345b0_50*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x14);
    reinterpret_cast<DispatchInterface1425345b0_5e*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return reinterpret_cast<DispatchInterface1425345b0_76*>(arg2)->Invoke(value20);
}
}   // namespace f4m_1425345b0

// @f4 0x142534620
// BSPathingFaceTarget::Read   bspathingfacetarget.cpp:40
namespace f4m_142534630 {
class BSPathingStreamRead
{
public:
    virtual void unk00();
    virtual void Read(void* value);
    virtual void unk10();
    virtual void unk18();
    virtual void ReadType(uint32_t* value);
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE : uint32_t
    {
        FACE_TARGET_TYPE_NONE = 0
    };

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;

    void Read(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x142534630
void BSPathingFaceTarget::Read(BSPathingStreamRead& arStream)
{
    uint32_t type;
    arStream.ReadType(&type);
    eType = static_cast<FACE_TARGET_TYPE>(type);
    NiPoint3* pPoint = &Point;
    arStream.Read(&fAngle);
    arStream.Read(&pPoint->x);
    arStream.Read(&pPoint->y);
    arStream.Read(&pPoint->z);
    arStream.Read(&fAngleToleranceCCW);
    arStream.Read(&fAngleToleranceCW);
}
}   // namespace f4m_142534630

// @f4 0x1425346b0
// BSPathingFaceTarget::HasFaceTarget   bspathingfacetarget.cpp:53
namespace f4m_1425346c0 {
struct Object_1425346c0
{
    bool BSPathingFaceTarget_HasFaceTarget() const;

    uint32_t value; // 0x00
};

// Compares the field with zero.
bool Object_1425346c0::BSPathingFaceTarget_HasFaceTarget() const
{
    return value != 0;
}
}   // namespace f4m_1425346c0

// @f4 0x1425346c0
// BSPathingFaceTarget::ComputeTargetAngle   bspathingfacetarget.cpp:62
namespace f4m_1425346d0 {
struct Source_1425346d0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(void* out) = 0;
    virtual void unk20(void* out, void* tag) = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual float unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0(void* out1, void* out2) = 0;
    virtual bool unkd8() = 0;
};

struct FloatData_1425346d0 {
    uint64_t unk00;   
    float value;     
};

struct OpaqueData_1425346d0 {
    uint64_t unk00;   
    uint64_t unk08;   
};

void BSPathingFaceTarget_ComputeTargetAngle(void* result, void* out1, void* out2, void* out3, void* out4, void* tag, bool valid);

void BSPathingFaceTarget_ComputeTargetAngle_2(void* result, Source_1425346d0* source, void* tag)
{
    FloatData_1425346d0 first;
    OpaqueData_1425346d0 second;
    OpaqueData_1425346d0 third;
    OpaqueData_1425346d0 fourth;

    source->unk20(&second, tag);
    source->unk18(&first);
    first.value += source->unk80();
    source->unkd0(&fourth, &third);
    bool valid = source->unkd8();

    BSPathingFaceTarget_ComputeTargetAngle(result, &fourth, &third, &first, &second, tag, valid);
}
}   // namespace f4m_1425346d0

// @f4 0x142b3c2a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3c2b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3c2b0

// @f4 0x142b3c2c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3c2d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3c2d0

// @f4 0x142b3c2e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3c2f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3c2f0

// @f4 0x142b3c370
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3c380 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3c380

// @f4 0x142b3c390
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3c3a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3c3a0
