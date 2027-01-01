#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df12b0
// finishLoadedObjecthknpStaticCompoundShape   hknpstaticcompoundshapereflection.cpp:77
namespace f4m_141df12c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpStaticCompoundShape_ctor(void* apThis);

void finishLoadedObjecthknpStaticCompoundShape_f(void* apThis)
{
	if (apThis)
		hknpStaticCompoundShape_ctor(apThis);
}
}   // namespace f4m_141df12c0

// @f4 0x141df12d0
// cleanupLoadedObjecthknpStaticCompoundShape   hknpstaticcompoundshapereflection.cpp:83
namespace f4m_141df12e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpStaticCompoundShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df12e0

// @f4 0x141df12e0
// getVtablehknpStaticCompoundShape   hknpstaticcompoundshapereflection.cpp:87
namespace f4m_141df12f0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xc8];
};

void hknpStaticCompoundShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpStaticCompoundShape_f()
{
    Result result;
    hknpStaticCompoundShape_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df12f0

// @f4 0x142b07020
// `dynamic initializer for 'hknpStaticCompoundShapeClass''   hknpstaticcompoundshapereflection.cpp:67
namespace f4m_142b07030 {
extern char hknpStaticCompoundShapeClass_f[];
extern char DAT_142e776a8[];
extern char hknpCompoundShapeClass[];
extern char hknpStaticCompoundShape_Members[];
extern char hknpStaticCompoundShape_Attributes[];
void hkClass_ctor(void*, void*, void*, unsigned int, unsigned __int64, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, unsigned __int64, void*, unsigned int, unsigned int);

void init_hknpStaticCompoundShapeClass()
{
	hkClass_ctor(hknpStaticCompoundShapeClass_f, DAT_142e776a8, hknpCompoundShapeClass, 0xd0, 0, 0, 0, 0, hknpStaticCompoundShape_Members, 1, 0, hknpStaticCompoundShape_Attributes, 0, 1);
}
}   // namespace f4m_142b07030

// @f4 0x142b07090
// `dynamic initializer for 'hknpStaticCompoundShapeTypeInfo''   hknpstaticcompoundshapereflection.cpp:109
namespace f4m_142b070a0 {
extern const void* hknpStaticCompoundShapeTypeInfo_f;
extern const void* DAT_14656e3a8;
extern void (*DAT_14656e3b0)();
extern void (*DAT_14656e3b8)();
extern void* DAT_14656e3c0;
extern unsigned __int64 DAT_14656e3c8;
extern char DAT_142e776a8[];
extern char DAT_142e776c0[];
void* getVtablehknpStaticCompoundShape_f();
void finishLoadedObjecthknpStaticCompoundShape_f();
void cleanupLoadedObjecthknpStaticCompoundShape_f();

void init_hknpStaticCompoundShapeTypeInfo()
{
	void* pResult = getVtablehknpStaticCompoundShape_f();
	hknpStaticCompoundShapeTypeInfo_f = DAT_142e776a8;
	DAT_14656e3a8 = DAT_142e776c0;
	DAT_14656e3b0 = finishLoadedObjecthknpStaticCompoundShape_f;
	DAT_14656e3b8 = cleanupLoadedObjecthknpStaticCompoundShape_f;
	DAT_14656e3c0 = pResult;
	DAT_14656e3c8 = 0xd0;
}
}   // namespace f4m_142b070a0
