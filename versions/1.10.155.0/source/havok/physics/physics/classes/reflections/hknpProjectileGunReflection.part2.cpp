#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03230
// finishLoadedObjecthknpProjectileGun   hknpprojectilegunreflection.cpp:117
namespace f4m_141e03240 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpProjectileGun_ctor(void* apThis);

void finishLoadedObjecthknpProjectileGun_f(void* apThis)
{
	if (apThis)
		hknpProjectileGun_ctor(apThis);
}
}   // namespace f4m_141e03240

// @f4 0x141e03250
// cleanupLoadedObjecthknpProjectileGun   hknpprojectilegunreflection.cpp:123
namespace f4m_141e03260 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpProjectileGun_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03260

// @f4 0x141e03260
// getVtablehknpProjectileGun   hknpprojectilegunreflection.cpp:127
namespace f4m_141e03270 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void hknpProjectileGun_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpProjectileGun_f()
{
    Result result;
    hknpProjectileGun_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e03270

// @f4 0x142b0f350
// `dynamic initializer for 'hknpProjectileGunClass''   hknpprojectilegunreflection.cpp:107
namespace f4m_142b0f360 {
extern unsigned char hknpProjectileGunClass_Members[];
extern unsigned char hknpProjectileGun_Default[];
extern unsigned char hknpFirstPersonGunClass[];
extern unsigned char hknpProjectileGunClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hknpProjectileGunClass()
{
    hkClass_ctor(hknpProjectileGunClass_f, "hknpProjectileGun", hknpFirstPersonGunClass, 104, 0, 0, 0, 0, hknpProjectileGunClass_Members, 5, hknpProjectileGun_Default, 0, 0, 0);
}
}   // namespace f4m_142b0f360

// @f4 0x142b0f3c0
// `dynamic initializer for 'hknpProjectileGunTypeInfo''   hknpprojectilegunreflection.cpp:149
namespace f4m_142b0f3d0 {
extern "C" void* getVtablehknpProjectileGun_f();
extern "C" unsigned char finishLoadedObjecthknpProjectileGun_2[];
extern "C" unsigned char cleanupLoadedObjecthknpProjectileGun_2[];
extern "C" void* hknpProjectileGunTypeInfo_f;
extern "C" void* DAT_146573a68;
extern "C" void* DAT_146573a70;
extern "C" void* DAT_146573a78;
extern "C" void* DAT_146573a80;
extern "C" size_t DAT_146573a88;

// Registers the hknpProjectileGun Havok class.  src: string "hknpProjectileGun"
void* RegisterProjectileGun()
{
    void* pClass = getVtablehknpProjectileGun_f();
    DAT_146573a88 = 0x68;
    hknpProjectileGunTypeInfo_f = (void*)"hknpProjectileGun";
    DAT_146573a80 = pClass;
    DAT_146573a68 = (void*)"!hknpProjectileGun";
    DAT_146573a70 = finishLoadedObjecthknpProjectileGun_2;
    DAT_146573a78 = cleanupLoadedObjecthknpProjectileGun_2;
    return pClass;
}
}   // namespace f4m_142b0f3d0
