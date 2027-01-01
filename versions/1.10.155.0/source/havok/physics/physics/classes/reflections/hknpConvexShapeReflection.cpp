#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df15d0
// finishLoadedObjecthknpConvexShape   hknpconvexshapereflection.cpp:71
namespace f4m_141df15e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpConvexShape_ctor(void* apThis);

void finishLoadedObjecthknpConvexShape_f(void* apThis)
{
	if (apThis)
		hknpConvexShape_ctor(apThis);
}
}   // namespace f4m_141df15e0

// @f4 0x141df15f0
// cleanupLoadedObjecthknpConvexShape   hknpconvexshapereflection.cpp:77
namespace f4m_141df1600 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpConvexShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1600

// @f4 0x141df1600
// getVtablehknpConvexShape   hknpconvexshapereflection.cpp:81
namespace f4m_141df1610 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpConvexShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpConvexShape_f()
{
    Result result;
    hknpConvexShape_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1610

// @f4 0x142b074a0
// `dynamic initializer for 'hknpConvexShapeClass''   hknpconvexshapereflection.cpp:61
namespace f4m_142b074b0 {
extern unsigned char hknpConvexShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hknpConvexShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConvexShapeClass()
{
    hkClass_ctor(hknpConvexShapeClass_f, "hknpConvexShape", hknpShapeClass, 64, 0, 0, 0, 0, hknpConvexShape_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b074b0

// @f4 0x142b07510
// `dynamic initializer for 'hknpConvexShapeTypeInfo''   hknpconvexshapereflection.cpp:103
namespace f4m_142b07520 {
extern const char* hknpConvexShapeTypeInfo_f;
extern const char* DAT_14656e678;
extern void* DAT_14656e680;
extern void* DAT_14656e688;
extern void* DAT_14656e690;
extern unsigned __int64 DAT_14656e698;
void* getVtablehknpConvexShape_f();
void finishLoadedObjecthknpConvexShape_f(void* apObject);
void cleanupLoadedObjecthknpConvexShape_f(void* apObject);

void init_hknpConvexShapeTypeInfo()
{
	void* pType = getVtablehknpConvexShape_f();
	hknpConvexShapeTypeInfo_f = "hknpConvexShape";
	DAT_14656e678 = "!hknpConvexShape";
	DAT_14656e680 = finishLoadedObjecthknpConvexShape_f;
	DAT_14656e688 = cleanupLoadedObjecthknpConvexShape_f;
	DAT_14656e690 = pType;
	DAT_14656e698 = 0x40;
}
}   // namespace f4m_142b07520
