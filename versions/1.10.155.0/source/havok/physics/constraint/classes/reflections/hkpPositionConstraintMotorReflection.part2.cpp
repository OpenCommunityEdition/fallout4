#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf570
// hkpPositionConstraintMotor::staticClass   hkppositionconstraintmotorreflection.cpp:63
namespace f4m_141ddf580 {
extern unsigned char hkpPositionConstraintMotorClass_f[];

void* hkpPositionConstraintMotor_staticClass()
{
    return hkpPositionConstraintMotorClass_f;
}
}   // namespace f4m_141ddf580

// @f4 0x141ddf580
// finishLoadedObjecthkpPositionConstraintMotor   hkppositionconstraintmotorreflection.cpp:70
namespace f4m_141ddf590 {
extern uint8_t DAT_142e478c8;

void finishLoadedObjecthkpPositionConstraintMotor_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e478c8;
    }
}
}   // namespace f4m_141ddf590

// @f4 0x141ddf5a0
// cleanupLoadedObjecthkpPositionConstraintMotor   hkppositionconstraintmotorreflection.cpp:76
namespace f4m_141ddf5b0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkpPositionConstraintMotor_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddf5b0

// @f4 0x141ddf5b0
// getVtablehkpPositionConstraintMotor   hkppositionconstraintmotorreflection.cpp:80
namespace f4m_141ddf5c0 {
extern unsigned char DAT_142e478c8[];

void* getVtablehkpPositionConstraintMotor_f()
{
    return DAT_142e478c8;
}
}   // namespace f4m_141ddf5c0

// @f4 0x141ddf5d0
// hkpConstraintMotor::hkpConstraintMotor   hkpconstraintmotor.h:41
namespace f4m_141ddf5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e47868[];

Object* hkpConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e47868;
    return apArg1;
}
}   // namespace f4m_141ddf5e0

// @f4 0x141ddf5e0
// hkpLimitedForceConstraintMotor::hkpLimitedForceConstraintMotor   hkplimitedforceconstraintmotor.h:35
namespace f4m_141ddf5f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e47898[];

Object* hkpLimitedForceConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e47898;
    return apArg1;
}
}   // namespace f4m_141ddf5f0

// @f4 0x141ddf5f0
// hkpPositionConstraintMotor::hkpPositionConstraintMotor   hkppositionconstraintmotor.h:35
namespace f4m_141ddf600 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e478c8[];

Object* hkpPositionConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e478c8;
    return apArg1;
}
}   // namespace f4m_141ddf600

// @f4 0x142af95b0
// `dynamic initializer for 'hkpPositionConstraintMotorClass''   hkppositionconstraintmotorreflection.cpp:60
namespace f4m_142af95c0 {
extern unsigned char hkpPositionConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpPositionConstraintMotorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPositionConstraintMotorClass()
{
    hkClass_ctor(hkpPositionConstraintMotorClass_f, "hkpPositionConstraintMotor", hkpLimitedForceConstraintMotorClass, 48, 0, 0, 0, 0, hkpPositionConstraintMotorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142af95c0

// @f4 0x142af9620
// `dynamic initializer for 'hkpPositionConstraintMotorTypeInfo''   hkppositionconstraintmotorreflection.cpp:102
namespace f4m_142af9630 {
extern const char* hkpPositionConstraintMotorTypeInfo_f;
extern const char* DAT_146565758;
extern void* DAT_146565760;
extern void* DAT_146565768;
extern void* DAT_146565770;
extern unsigned __int64 DAT_146565778;
void* getVtablehkpPositionConstraintMotor_f();
void finishLoadedObjecthkpPositionConstraintMotor_f(void* apObject);
void cleanupLoadedObjecthkpPositionConstraintMotor_f(void* apObject);

void init_hkpPositionConstraintMotorTypeInfo()
{
	void* pType = getVtablehkpPositionConstraintMotor_f();
	hkpPositionConstraintMotorTypeInfo_f = "hkpPositionConstraintMotor";
	DAT_146565758 = "!hkpPositionConstraintMotor";
	DAT_146565760 = finishLoadedObjecthkpPositionConstraintMotor_f;
	DAT_146565768 = cleanupLoadedObjecthkpPositionConstraintMotor_f;
	DAT_146565770 = pType;
	DAT_146565778 = 0x30;
}
}   // namespace f4m_142af9630
