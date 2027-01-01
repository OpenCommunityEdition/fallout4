#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141f93360
// hknpBridgeConstraintAtom::hknpBridgeConstraintAtom   hknpbridgeconstraintatom.cpp:17
namespace f4m_141f93370 {
struct Object;

struct Object
{
    unsigned short m0;
    uint8_t pad2[0x6];
    unsigned char m8[8];
};

Object* hknpBridgeConstraintAtom_ctor(Object* apArg1)
{
    apArg1->m0 = 1;
    apArg1->m8[0] = 0;
    apArg1->m8[1] = 0;
    apArg1->m8[2] = 0;
    apArg1->m8[3] = 0;
    apArg1->m8[4] = 0;
    apArg1->m8[5] = 0;
    apArg1->m8[6] = 0;
    apArg1->m8[7] = 0;
    return apArg1;
}
}   // namespace f4m_141f93370

// @f4 0x141f93380
// hknpBridgeConstraintAtom::init   hknpbridgeconstraintatom.cpp:21
namespace f4m_141f93390 {
struct Target_141f93390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90(uint8_t flag, void* out);
};

struct Holder_141f93390 {
    uint32_t unk00;
    uint32_t unk04;
    Target_141f93390* target;
};

void hknpBridgeConstraintAtom_init(Holder_141f93390* holder, Target_141f93390* target, uint8_t flag)
{
    holder->target = target;
    uint32_t out[2];
    target->unk90(flag, out);
    holder->unk04 = out[1];
}
}   // namespace f4m_141f93390

// @f4 0x141f93530
// hknpMalleableConstraintData::getConstraintInfo   hknpbridgeconstraintatom.cpp:50
namespace f4m_141f93540 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
};


void* hknpMalleableConstraintData_getConstraintInfo(Object* apArg1, Object3* apArg2)
{
    apArg1->m18->vf5(apArg2);
    apArg2->m10 = &apArg1->m20;
    apArg2->m18 = 0x18;
    return &apArg1->m20;
}
}   // namespace f4m_141f93540
