#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0ee0
// finishLoadedObjecthkSkinnedRefMeshShape   hkskinnedrefmeshshapereflection.cpp:74
namespace f4m_141df0ef0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkSkinnedRefMeshShape_ctor(void* apThis);

void finishLoadedObjecthkSkinnedRefMeshShape_f(void* apThis)
{
	if (apThis)
		hkSkinnedRefMeshShape_ctor(apThis);
}
}   // namespace f4m_141df0ef0

// @f4 0x141df0f00
// cleanupLoadedObjecthkSkinnedRefMeshShape   hkskinnedrefmeshshapereflection.cpp:80
namespace f4m_141df0f10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkSkinnedRefMeshShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0f10

// @f4 0x141df0f10
// getVtablehkSkinnedRefMeshShape   hkskinnedrefmeshshapereflection.cpp:84
namespace f4m_141df0f20 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hkSkinnedRefMeshShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkSkinnedRefMeshShape_f()
{
    Result result;
    hkSkinnedRefMeshShape_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0f20

// @f4 0x142b068e0
// `dynamic initializer for 'hkSkinnedRefMeshShapeClass''   hkskinnedrefmeshshapereflection.cpp:64
namespace f4m_142b068f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkSkinnedRefMeshShape_Members[];
extern unsigned char hkMeshShapeClass[];
extern unsigned char hkSkinnedRefMeshShapeClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkSkinnedRefMeshShapeClass()
{
    hkClass_ctor(hkSkinnedRefMeshShapeClass_f, "hkSkinnedRefMeshShape", hkMeshShapeClass, 64,
                  0, 0, 0, 0, hkSkinnedRefMeshShape_Members, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b068f0

// @f4 0x142b06950
// `dynamic initializer for 'hkSkinnedRefMeshShapeTypeInfo''   hkskinnedrefmeshshapereflection.cpp:106
namespace f4m_142b06960 {
extern const char* hkSkinnedRefMeshShapeTypeInfo_f;
extern const char* DAT_14656df58;
extern void* DAT_14656df60;
extern void* DAT_14656df68;
extern void* DAT_14656df70;
extern unsigned __int64 DAT_14656df78;
void* getVtablehkSkinnedRefMeshShape_f();
void finishLoadedObjecthkSkinnedRefMeshShape_f(void* apObject);
void cleanupLoadedObjecthkSkinnedRefMeshShape_f(void* apObject);

void init_hkSkinnedRefMeshShapeTypeInfo()
{
	void* pType = getVtablehkSkinnedRefMeshShape_f();
	hkSkinnedRefMeshShapeTypeInfo_f = "hkSkinnedRefMeshShape";
	DAT_14656df58 = "!hkSkinnedRefMeshShape";
	DAT_14656df60 = finishLoadedObjecthkSkinnedRefMeshShape_f;
	DAT_14656df68 = cleanupLoadedObjecthkSkinnedRefMeshShape_f;
	DAT_14656df70 = pType;
	DAT_14656df78 = 0x40;
}
}   // namespace f4m_142b06960
