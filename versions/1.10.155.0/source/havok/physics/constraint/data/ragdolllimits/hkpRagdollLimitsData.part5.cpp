#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x14192c870
// hkpRagdollLimitsData::setConeLimitStabilization   hkpragdolllimitsdata.cpp:126
namespace f4m_14192c880 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkpRagdollLimitsData
{
public:
    uint8_t unknown000[0xb6];
    uint8_t unknown0b6;
};

void hkpRagdollLimitsData_setConeLimitStabilization(hkpRagdollLimitsData* object, uint8_t enabled)
{
    uint8_t value = (enabled != 0);
    value <<= 4;
    object->unknown0b6 = value;
}
}   // namespace f4m_14192c880

// @f4 0x14192c890
// hkpRagdollLimitsData::getType   hkpragdolllimitsdata.cpp:149
namespace f4m_14192c8a0 {
class hkpRagdollLimitsData { public: virtual int getType() const; };
// src: PC_PDB_2019 0x14192c8a0
int hkpRagdollLimitsData::getType() const { return 19; }
}   // namespace f4m_14192c8a0

// @f4 0x14192c9a0
// hkpRagdollLimitsData::getConstraintInfo   hkpragdolllimitsdata.cpp:92
namespace f4m_14192c9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRagdollLimitsData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xd0, apArg2);
}
}   // namespace f4m_14192c9b0

// @f4 0x14192c9c0
// hkpRagdollLimitsData::getRuntimeInfo   hkpragdolllimitsdata.cpp:97
namespace f4m_14192c9d0 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpRagdollLimitsData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 3;
    apArg3->m0 = 0x1c;
}
}   // namespace f4m_14192c9d0

// @f4 0x14192c9e0
// hkpRagdollLimitsData::Atoms::Atoms   hkpragdolllimitsdata.h:55
namespace f4m_14192c9f0 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x6e];
    unsigned short m70; // +0x70
    unsigned char m72; // +0x72
    uint8_t pad73[0x1d];
    unsigned short m90; // +0x90
    unsigned char m92; // +0x92
    uint8_t pad93[0x3];
    unsigned char m96; // +0x96
    uint8_t pad97[0x19];
    unsigned short mb0; // +0xb0
    unsigned char mb2; // +0xb2
    uint8_t padb3[0x3];
    unsigned char mb6; // +0xb6
};


Object* hkpRagdollLimitsData_Atoms_ctor(Object* apArg1)
{
    apArg1->m0 = 4;
    apArg1->m70 = 0xf;
    (&apArg1->m72)[0] = 1;
    apArg1->m90 = 0x10;
    apArg1->m92 = 1;
    apArg1->m96 = 0;
    (&apArg1->mb0)[0] = 0x10;
    apArg1->mb2 = 1;
    apArg1->mb6 = 0;
    return apArg1;
}
}   // namespace f4m_14192c9f0
