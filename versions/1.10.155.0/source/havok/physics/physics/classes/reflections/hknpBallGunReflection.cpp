#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02aa0
// finishLoadedObjecthknpBallGun   hknpballgunreflection.cpp:166
namespace f4m_141e02ab0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpBallGun_ctor(void* apThis);

void finishLoadedObjecthknpBallGun_f(void* apThis)
{
	if (apThis)
		hknpBallGun_ctor(apThis);
}
}   // namespace f4m_141e02ab0

// @f4 0x141e02ac0
// cleanupLoadedObjecthknpBallGun   hknpballgunreflection.cpp:172
namespace f4m_141e02ad0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpBallGun_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02ad0

// @f4 0x141e02ad0
// getVtablehknpBallGun   hknpballgunreflection.cpp:176
namespace f4m_141e02ae0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void hknpBallGun_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpBallGun_f()
{
    Result result;
    hknpBallGun_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e02ae0

// @f4 0x142b0ef90
// `dynamic initializer for 'hknpBallGunClass''   hknpballgunreflection.cpp:156
namespace f4m_142b0efa0 {
extern unsigned char hknpBallGun_Members[];
extern const char hknpBallGun_Default[];
extern unsigned char hknpBallGunClass_f[];
extern unsigned char hknpFirstPersonGunClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hknpBallGunClass()
{
    hkClass_ctor(hknpBallGunClass_f, "hknpBallGun", hknpFirstPersonGunClass, 144, 0, 0, 0, 0, hknpBallGun_Members, 11, hknpBallGun_Default, 0, 0, 0);
}
}   // namespace f4m_142b0efa0

// @f4 0x142b0f000
// `dynamic initializer for 'hknpBallGunTypeInfo''   hknpballgunreflection.cpp:198
namespace f4m_142b0f010 {
void finishLoadedObjecthknpBallGun_f(void* object);
void cleanupLoadedObjecthknpBallGun_f(void* object);
void* getVtablehknpBallGun_f();

struct TypeInfo_142b0f010
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142b0f010 hknpBallGunTypeInfo_f;

// Registers the Havok type info for hknpBallGun (src: STRING "hknpBallGun").
void init_hknpBallGunTypeInfo()
{
    void* classInfo = getVtablehknpBallGun_f();
    hknpBallGunTypeInfo_f.name = "hknpBallGun";
    hknpBallGunTypeInfo_f.scopedName = "!hknpBallGun";
    hknpBallGunTypeInfo_f.finishLoaded = finishLoadedObjecthknpBallGun_f;
    hknpBallGunTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthknpBallGun_f;
    hknpBallGunTypeInfo_f.classInfo = classInfo;
    hknpBallGunTypeInfo_f.size = 0x90;
}
}   // namespace f4m_142b0f010
