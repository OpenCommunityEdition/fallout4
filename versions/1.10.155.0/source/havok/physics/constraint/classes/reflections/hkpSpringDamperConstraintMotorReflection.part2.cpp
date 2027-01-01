#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2870
// finishLoadedObjecthkpSpringDamperConstraintMotor   hkpspringdamperconstraintmotorreflection.cpp:68
namespace f4m_141de2880 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e50518;

void finishLoadedObjecthkpSpringDamperConstraintMotor_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e50518;
    }
}
}   // namespace f4m_141de2880

// @f4 0x141de2890
// cleanupLoadedObjecthkpSpringDamperConstraintMotor   hkpspringdamperconstraintmotorreflection.cpp:74
namespace f4m_141de28a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpSpringDamperConstraintMotor_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de28a0

// @f4 0x141de28a0
// getVtablehkpSpringDamperConstraintMotor   hkpspringdamperconstraintmotorreflection.cpp:78
namespace f4m_141de28b0 {
extern unsigned char DAT_142e50518[];

void* getVtablehkpSpringDamperConstraintMotor_f()
{
    return DAT_142e50518;
}
}   // namespace f4m_141de28b0

// @f4 0x141de28b0
// hkpSpringDamperConstraintMotor::hkpSpringDamperConstraintMotor   hkpspringdamperconstraintmotor.h:36
namespace f4m_141de28c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e50518[];

Object* hkpSpringDamperConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e50518;
    return apArg1;
}
}   // namespace f4m_141de28c0

// @f4 0x142afbc60
// `dynamic initializer for 'hkpSpringDamperConstraintMotorClass''   hkpspringdamperconstraintmotorreflection.cpp:58
namespace f4m_142afbc70 {
extern unsigned char hkpSpringDamperConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpSpringDamperConstraintMotorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpSpringDamperConstraintMotorClass()
{
    hkClass_ctor(hkpSpringDamperConstraintMotorClass_f, "hkpSpringDamperConstraintMotor", hkpLimitedForceConstraintMotorClass, 40, 0, 0, 0, 0, hkpSpringDamperConstraintMotorClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afbc70

// @f4 0x142afbcd0
// `dynamic initializer for 'hkpSpringDamperConstraintMotorTypeInfo''   hkpspringdamperconstraintmotorreflection.cpp:100
namespace f4m_142afbce0 {
extern uint64_t DAT_146566f18;
extern const char* hkpSpringDamperConstraintMotorTypeInfo_f;
extern void* DAT_146566f10;
extern const char* DAT_146566ef8;
extern void (*DAT_146566f00)();
extern void (*DAT_146566f08)();

void* getVtablehkpSpringDamperConstraintMotor_f();
void finishLoadedObjecthkpSpringDamperConstraintMotor_2();
void cleanupLoadedObjecthkpSpringDamperConstraintMotor_2();

// Fills a global class descriptor record.
void init_hkpSpringDamperConstraintMotorTypeInfo()
{
    void* parent = getVtablehkpSpringDamperConstraintMotor_f();
    DAT_146566f18 = 0x28;
    hkpSpringDamperConstraintMotorTypeInfo_f = "hkpSpringDamperConstraintMotor";
    DAT_146566ef8 = "!hkpSpringDamperConstraintMotor";
    DAT_146566f00 = finishLoadedObjecthkpSpringDamperConstraintMotor_2;
    DAT_146566f08 = cleanupLoadedObjecthkpSpringDamperConstraintMotor_2;
    DAT_146566f10 = parent;
}
}   // namespace f4m_142afbce0
