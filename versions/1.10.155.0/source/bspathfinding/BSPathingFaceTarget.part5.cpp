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
