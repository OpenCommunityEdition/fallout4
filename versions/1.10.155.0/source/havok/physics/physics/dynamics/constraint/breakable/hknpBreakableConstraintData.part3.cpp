#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x1418de6c0
// hknpBreakableConstraintData::hknpBreakableConstraintData   hknpbreakableconstraintdata.cpp:15
namespace f4m_1418de6d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

extern unsigned char DAT_142dd1d58[];
void hkpWrappedConstraintData_ctor(void*);

void* hknpBreakableConstraintData_ctor(Object* apArg1)
{
    hkpWrappedConstraintData_ctor(apArg1);
    apArg1->m0 = DAT_142dd1d58;
    apArg1->m20 = 0x41200000;
    return apArg1;
}
}   // namespace f4m_1418de6d0

// @f4 0x1418de6f0
// hknpBreakableConstraintData::hknpBreakableConstraintData   hknpbreakableconstraintdata.cpp:20
namespace f4m_1418de700 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1d58[];
void hkpWrappedConstraintData_ctor_2(void*);

void* hknpBreakableConstraintData_ctor_2(Object* apArg1)
{
    hkpWrappedConstraintData_ctor_2(apArg1);
    apArg1->m0 = DAT_142dd1d58;
    return apArg1;
}
}   // namespace f4m_1418de700

// @f4 0x1418de720
// hknpBreakableConstraintData::getBreakingThreshold   hknpbreakableconstraintdata.cpp:24
namespace f4m_1418de730 {
// Unknown class; hknpBreakableConstraintData_getBreakingThreshold returns the float stored at offset 0x20.  src: placeholder
struct Unk_140563960
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float hknpBreakableConstraintData_getBreakingThreshold(Unk_140563960* object)
{
    return object->unk20;
}
}   // namespace f4m_1418de730

// @f4 0x1418de730
// hknpBreakableConstraintData::setBreakingThreshold   hknpbreakableconstraintdata.cpp:30
namespace f4m_1418de740 {
// Object touched by this setter; only the field at offset 0x20 is known.
struct Unk563990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
};

static_assert(offsetof(Unk563990, unk20) == 0x20, "field offset");

// Stores the float argument into the object's field at offset 0x20.
void hknpBreakableConstraintData_setBreakingThreshold(Unk563990* obj, float value)
{
    obj->unk20 = value;
}
}   // namespace f4m_1418de740

// @f4 0x1418de740
// hknpBreakableConstraintData::getType   hknpbreakableconstraintdata.cpp:35
namespace f4m_1418de750 {
struct Obj_1418de750
{
    int hknpBreakableConstraintData_getType();
};

int Obj_1418de750::hknpBreakableConstraintData_getType()
{
    return 0xc;
}
}   // namespace f4m_1418de750

// @f4 0x1418dea10
// hkpConstraintData::isBuildJacobianCallbackRequired   hkpconstraintdata.h:206
namespace f4m_1418dea20 {
struct hkBool
{
    char m_bool;
    hkBool() : m_bool(0) {}
};

class hkpConstraintData
{
public:
    virtual hkBool isBuildJacobianCallbackRequired() const;
};

// src: PC_PDB_2019 0x1418dea20
hkBool hkpConstraintData::isBuildJacobianCallbackRequired() const
{
    hkBool result;
    result.m_bool = 0;
    return result;
}
}   // namespace f4m_1418dea20
