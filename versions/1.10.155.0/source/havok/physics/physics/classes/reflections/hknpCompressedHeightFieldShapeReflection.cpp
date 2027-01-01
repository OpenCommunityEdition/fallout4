#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05010
// finishLoadedObjecthknpCompressedHeightFieldShape   hknpcompressedheightfieldshapereflection.cpp:71
namespace f4m_141e05020 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpCompressedHeightFieldShape_ctor(void* apThis);

void finishLoadedObjecthknpCompressedHeightFieldShape_f(void* apThis)
{
	if (apThis)
		hknpCompressedHeightFieldShape_ctor(apThis);
}
}   // namespace f4m_141e05020

// @f4 0x141e05030
// cleanupLoadedObjecthknpCompressedHeightFieldShape   hknpcompressedheightfieldshapereflection.cpp:77
namespace f4m_141e05040 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompressedHeightFieldShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05040

// @f4 0x141e05040
// getVtablehknpCompressedHeightFieldShape   hknpcompressedheightfieldshapereflection.cpp:81
namespace f4m_141e05050 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x118];
};

void hknpCompressedHeightFieldShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpCompressedHeightFieldShape_f()
{
    Result result;
    hknpCompressedHeightFieldShape_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e05050

// @f4 0x142b10030
// `dynamic initializer for 'hknpCompressedHeightFieldShapeClass''   hknpcompressedheightfieldshapereflection.cpp:61
namespace f4m_142b10040 {
extern unsigned char hknpCompressedHeightFieldShapeClass_Members[];
extern unsigned char hknpHeightFieldShapeClass[];
extern unsigned char hknpCompressedHeightFieldShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompressedHeightFieldShapeClass()
{
    hkClass_ctor(hknpCompressedHeightFieldShapeClass_f, "hknpCompressedHeightFieldShape", hknpHeightFieldShapeClass, 288, 0, 0, 0, 0, hknpCompressedHeightFieldShapeClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b10040

// @f4 0x142b100a0
// `dynamic initializer for 'hknpCompressedHeightFieldShapeTypeInfo''   hknpcompressedheightfieldshapereflection.cpp:103
namespace f4m_142b100b0 {
extern const void* hknpCompressedHeightFieldShapeTypeInfo_f;
extern const void* DAT_1465742c8;
extern void (*DAT_1465742d0)();
extern void (*DAT_1465742d8)();
extern void* DAT_1465742e0;
extern unsigned __int64 DAT_1465742e8;
extern char DAT_142e8fac8[];
extern char DAT_142e8fae8[];
void* getVtablehknpCompressedHeightFieldShape_f();
void finishLoadedObjecthknpCompressedHeightFieldShape_f();
void cleanupLoadedObjecthknpCompressedHeightFieldShape_f();

void init_hknpCompressedHeightFieldShapeTypeInfo()
{
	void* pResult = getVtablehknpCompressedHeightFieldShape_f();
	hknpCompressedHeightFieldShapeTypeInfo_f = DAT_142e8fac8;
	DAT_1465742c8 = DAT_142e8fae8;
	DAT_1465742d0 = finishLoadedObjecthknpCompressedHeightFieldShape_f;
	DAT_1465742d8 = cleanupLoadedObjecthknpCompressedHeightFieldShape_f;
	DAT_1465742e0 = pResult;
	DAT_1465742e8 = 0x120;
}
}   // namespace f4m_142b100b0
