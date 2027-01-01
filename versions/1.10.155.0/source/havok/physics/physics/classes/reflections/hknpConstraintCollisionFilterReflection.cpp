#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e059e0
// finishLoadedObjecthknpConstraintCollisionFilter   hknpconstraintcollisionfilterreflection.cpp:70
namespace f4m_141e059f0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpConstraintCollisionFilter_ctor(void* apThis);

void finishLoadedObjecthknpConstraintCollisionFilter_f(void* apThis)
{
	if (apThis)
		hknpConstraintCollisionFilter_ctor(apThis);
}
}   // namespace f4m_141e059f0

// @f4 0x141e05a00
// cleanupLoadedObjecthknpConstraintCollisionFilter   hknpconstraintcollisionfilterreflection.cpp:76
namespace f4m_141e05a10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpConstraintCollisionFilter_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05a10

// @f4 0x141e05a10
// getVtablehknpConstraintCollisionFilter   hknpconstraintcollisionfilterreflection.cpp:80
namespace f4m_141e05a20 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpConstraintCollisionFilter_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpConstraintCollisionFilter_f()
{
    Result result;
    hknpConstraintCollisionFilter_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e05a20

// @f4 0x142b10350
// `dynamic initializer for 'hknpConstraintCollisionFilterClass''   hknpconstraintcollisionfilterreflection.cpp:60
namespace f4m_142b10360 {
extern unsigned char hknpConstraintCollisionFilter_Members[];
extern unsigned char hknpPairCollisionFilterClass[];
extern unsigned char hknpConstraintCollisionFilterClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConstraintCollisionFilterClass()
{
    hkClass_ctor(hknpConstraintCollisionFilterClass_f, "hknpConstraintCollisionFilter", hknpPairCollisionFilterClass, 56, 0, 0, 0, 0, hknpConstraintCollisionFilter_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b10360

// @f4 0x142b103c0
// `dynamic initializer for 'hknpConstraintCollisionFilterTypeInfo''   hknpconstraintcollisionfilterreflection.cpp:102
namespace f4m_142b103d0 {
extern const void* hknpConstraintCollisionFilterTypeInfo_f;
extern const void* DAT_146574508;
extern void (*DAT_146574510)();
extern void (*DAT_146574518)();
extern void* DAT_146574520;
extern unsigned __int64 DAT_146574528;
extern char DAT_142dc4890[];
extern char DAT_142e90000[];
void* getVtablehknpConstraintCollisionFilter_f();
void finishLoadedObjecthknpConstraintCollisionFilter_f();
void cleanupLoadedObjecthknpConstraintCollisionFilter_f();

void init_hknpConstraintCollisionFilterTypeInfo()
{
	void* pResult = getVtablehknpConstraintCollisionFilter_f();
	hknpConstraintCollisionFilterTypeInfo_f = DAT_142dc4890;
	DAT_146574508 = DAT_142e90000;
	DAT_146574510 = finishLoadedObjecthknpConstraintCollisionFilter_f;
	DAT_146574518 = cleanupLoadedObjecthknpConstraintCollisionFilter_f;
	DAT_146574520 = pResult;
	DAT_146574528 = 0x38;
}
}   // namespace f4m_142b103d0
