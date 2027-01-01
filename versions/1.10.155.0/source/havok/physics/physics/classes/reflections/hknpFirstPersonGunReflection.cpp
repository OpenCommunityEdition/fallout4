#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02e00
// finishLoadedObjecthknpFirstPersonGun   hknpfirstpersongunreflection.cpp:158
namespace f4m_141e02e10 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpFirstPersonGun_ctor(void* apThis);

void finishLoadedObjecthknpFirstPersonGun_f(void* apThis)
{
	if (apThis)
		hknpFirstPersonGun_ctor(apThis);
}
}   // namespace f4m_141e02e10

// @f4 0x141e02e20
// cleanupLoadedObjecthknpFirstPersonGun   hknpfirstpersongunreflection.cpp:164
namespace f4m_141e02e30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpFirstPersonGun_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02e30

// @f4 0x141e02e30
// getVtablehknpFirstPersonGun   hknpfirstpersongunreflection.cpp:168
namespace f4m_141e02e40 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpFirstPersonGun_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpFirstPersonGun_f()
{
    Result result;
    hknpFirstPersonGun_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e02e40

// @f4 0x142b0f130
// `dynamic initializer for 'hknpFirstPersonGunClass''   hknpfirstpersongunreflection.cpp:148
namespace f4m_142b0f140 {
extern unsigned char hknpFirstPersonGunEnums[];
extern unsigned char hknpFirstPersonGun_Default[];
extern unsigned char hknpFirstPersonGunClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpFirstPersonGunClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hknpFirstPersonGunClass()
{
    hkClass_ctor(hknpFirstPersonGunClass_f, "hknpFirstPersonGun", hkReferencedObjectClass_f, 64, 0, 0, hknpFirstPersonGunEnums, 2, hknpFirstPersonGunClass_Members_f, 5, hknpFirstPersonGun_Default, 0, 0, 0);
}
}   // namespace f4m_142b0f140

// @f4 0x142b0f1b0
// `dynamic initializer for 'hknpFirstPersonGunClass_Members''   hknpfirstpersongunreflection.cpp:106
namespace f4m_142b0f1c0 {
extern uint64_t hknpFirstPersonGunKeyboardKeyEnum;
extern uint64_t DAT_1438613c0;

// src: REASONED; Copies the static scalar value.
void init_hknpFirstPersonGunClass_Members() {
    DAT_1438613c0 = hknpFirstPersonGunKeyboardKeyEnum;
}
}   // namespace f4m_142b0f1c0

// @f4 0x142b0f1c0
// `dynamic initializer for 'hknpFirstPersonGunTypeInfo''   hknpfirstpersongunreflection.cpp:190
namespace f4m_142b0f1d0 {
extern const char* hknpFirstPersonGunTypeInfo_f;
extern const char* DAT_146573918;
extern void* DAT_146573920;
extern void* DAT_146573928;
extern void* DAT_146573930;
extern unsigned __int64 DAT_146573938;
void* getVtablehknpFirstPersonGun_f();
void finishLoadedObjecthknpFirstPersonGun_f(void* apObject);
void cleanupLoadedObjecthknpFirstPersonGun_f(void* apObject);

void init_hknpFirstPersonGunTypeInfo()
{
	void* pType = getVtablehknpFirstPersonGun_f();
	hknpFirstPersonGunTypeInfo_f = "hknpFirstPersonGun";
	DAT_146573918 = "!hknpFirstPersonGun";
	DAT_146573920 = finishLoadedObjecthknpFirstPersonGun_f;
	DAT_146573928 = cleanupLoadedObjecthknpFirstPersonGun_f;
	DAT_146573930 = pType;
	DAT_146573938 = 0x40;
}
}   // namespace f4m_142b0f1d0
