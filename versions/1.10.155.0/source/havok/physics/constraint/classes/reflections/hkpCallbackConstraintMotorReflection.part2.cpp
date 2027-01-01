#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1a60
// finishLoadedObjecthkpCallbackConstraintMotor   hkpcallbackconstraintmotorreflection.cpp:110
namespace f4m_141df1a70 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e7aeb8;

void finishLoadedObjecthkpCallbackConstraintMotor_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e7aeb8;
    }
}
}   // namespace f4m_141df1a70

// @f4 0x141df1a80
// cleanupLoadedObjecthkpCallbackConstraintMotor   hkpcallbackconstraintmotorreflection.cpp:116
namespace f4m_141df1a90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpCallbackConstraintMotor_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1a90

// @f4 0x141df1a90
// getVtablehkpCallbackConstraintMotor   hkpcallbackconstraintmotorreflection.cpp:120
namespace f4m_141df1aa0 {
// src: reasoned name

extern unsigned char DAT_142e7aeb8[];

void* getVtablehkpCallbackConstraintMotor_f()
{
    return DAT_142e7aeb8;
}
}   // namespace f4m_141df1aa0

// @f4 0x141df1ab0
// hkpCallbackConstraintMotor::hkpCallbackConstraintMotor   hkpcallbackconstraintmotor.h:43
namespace f4m_141df1ac0 {
struct DispatchObject141df1ac0 { const void* dispatch; };
extern const char DAT_142e7aeb8[];

DispatchObject141df1ac0* hkpCallbackConstraintMotor_ctor(DispatchObject141df1ac0* self)
{
    self->dispatch = DAT_142e7aeb8;
    return self;
}
}   // namespace f4m_141df1ac0

// @f4 0x142b07d00
// `dynamic initializer for 'hkpCallbackConstraintMotorClass''   hkpcallbackconstraintmotorreflection.cpp:100
namespace f4m_142b07d10 {
extern unsigned char hkpCallbackConstraintMotorEnums[];
extern unsigned char hkpCallbackConstraintMotor_Default[];
extern unsigned char hkpCallbackConstraintMotorClass_Members_f[];
extern unsigned char hkpCallbackConstraintMotorClass_f[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkpCallbackConstraintMotorClass()
{
    hkClass_ctor(hkpCallbackConstraintMotorClass_f, "hkpCallbackConstraintMotor", hkpLimitedForceConstraintMotorClass, 72, 0, 0, hkpCallbackConstraintMotorEnums, 1, hkpCallbackConstraintMotorClass_Members_f, 5, hkpCallbackConstraintMotor_Default, 0, 0, 0);
}
}   // namespace f4m_142b07d10

// @f4 0x142b07d80
// `dynamic initializer for 'hkpCallbackConstraintMotorClass_Members''   hkpcallbackconstraintmotorreflection.cpp:60
namespace f4m_142b07d90 {
extern uint64_t hkpCallbackConstraintMotorCallbackTypeEnum;
extern uint64_t DAT_14385e2c8;

// src: REASONED; Copies the static scalar value.
void init_hkpCallbackConstraintMotorClass_Members() {
    DAT_14385e2c8 = hkpCallbackConstraintMotorCallbackTypeEnum;
}
}   // namespace f4m_142b07d90

// @f4 0x142b07d90
// `dynamic initializer for 'hkpCallbackConstraintMotorTypeInfo''   hkpcallbackconstraintmotorreflection.cpp:142
namespace f4m_142b07da0 {
extern const void* hkpCallbackConstraintMotorTypeInfo_f;
extern const void* DAT_14656eb68;
extern void (*DAT_14656eb70)();
extern void (*DAT_14656eb78)();
extern void* DAT_14656eb80;
extern unsigned __int64 DAT_14656eb88;
extern char DAT_142e7af10[];
extern char DAT_142e7af30[];
void* getVtablehkpCallbackConstraintMotor_f();
void finishLoadedObjecthkpCallbackConstraintMotor_f();
void cleanupLoadedObjecthkpCallbackConstraintMotor_f();

void init_hkpCallbackConstraintMotorTypeInfo()
{
	void* pResult = getVtablehkpCallbackConstraintMotor_f();
	hkpCallbackConstraintMotorTypeInfo_f = DAT_142e7af10;
	DAT_14656eb68 = DAT_142e7af30;
	DAT_14656eb70 = finishLoadedObjecthkpCallbackConstraintMotor_f;
	DAT_14656eb78 = cleanupLoadedObjecthkpCallbackConstraintMotor_f;
	DAT_14656eb80 = pResult;
	DAT_14656eb88 = 0x48;
}
}   // namespace f4m_142b07da0
