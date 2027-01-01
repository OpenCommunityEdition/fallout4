#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0e00
// finishLoadedObjecthkSkinBinding   hkskinbindingreflection.cpp:73
namespace f4m_141df0e10 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkSkinBinding_ctor(void* apThis);

void finishLoadedObjecthkSkinBinding_f(void* apThis)
{
	if (apThis)
		hkSkinBinding_ctor(apThis);
}
}   // namespace f4m_141df0e10

// @f4 0x141df0e20
// cleanupLoadedObjecthkSkinBinding   hkskinbindingreflection.cpp:79
namespace f4m_141df0e30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkSkinBinding_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0e30

// @f4 0x141df0e30
// getVtablehkSkinBinding   hkskinbindingreflection.cpp:83
namespace f4m_141df0e40 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hkSkinBinding_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkSkinBinding_f()
{
    Result result;
    hkSkinBinding_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0e40

// @f4 0x142b06740
// `dynamic initializer for 'hkSkinBindingClass''   hkskinbindingreflection.cpp:63
namespace f4m_142b06750 {
extern unsigned char hkSkinBinding_Members[];
extern unsigned char hkMeshShapeClass[];
extern unsigned char hkSkinBindingClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSkinBindingClass()
{
    hkClass_ctor(hkSkinBindingClass_f, "hkSkinBinding", hkMeshShapeClass, 56, 0, 0, 0, 0, hkSkinBinding_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b06750

// @f4 0x142b067b0
// `dynamic initializer for 'hkSkinBindingTypeInfo''   hkskinbindingreflection.cpp:105
namespace f4m_142b067c0 {
extern const void* hkSkinBindingTypeInfo_f;
extern const void* DAT_14656de58;
extern void (*DAT_14656de60)();
extern void (*DAT_14656de68)();
extern void* DAT_14656de70;
extern unsigned __int64 DAT_14656de78;
extern char DAT_142e74748[];
extern char DAT_142e74758[];
void* getVtablehkSkinBinding_f();
void finishLoadedObjecthkSkinBinding_f();
void cleanupLoadedObjecthkSkinBinding_f();

void init_hkSkinBindingTypeInfo()
{
	void* pResult = getVtablehkSkinBinding_f();
	hkSkinBindingTypeInfo_f = DAT_142e74748;
	DAT_14656de58 = DAT_142e74758;
	DAT_14656de60 = finishLoadedObjecthkSkinBinding_f;
	DAT_14656de68 = cleanupLoadedObjecthkSkinBinding_f;
	DAT_14656de70 = pResult;
	DAT_14656de78 = 0x38;
}
}   // namespace f4m_142b067c0
