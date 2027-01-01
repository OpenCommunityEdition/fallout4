#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df8e40
// finishLoadedObjecthclClothContainer   hclclothcontainerreflection.cpp:72
namespace f4m_141df8e50 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hclClothContainer_ctor(void* apThis);

void finishLoadedObjecthclClothContainer_f(void* apThis)
{
	if (apThis)
		hclClothContainer_ctor(apThis);
}
}   // namespace f4m_141df8e50

// @f4 0x141df8e60
// cleanupLoadedObjecthclClothContainer   hclclothcontainerreflection.cpp:78
namespace f4m_141df8e70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclClothContainer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df8e70

// @f4 0x141df8e70
// getVtablehclClothContainer   hclclothcontainerreflection.cpp:82
namespace f4m_141df8e80 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hclClothContainer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehclClothContainer_f()
{
    Result result;
    hclClothContainer_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df8e80

// @f4 0x142b0bbf0
// `dynamic initializer for 'hclClothContainerClass''   hclclothcontainerreflection.cpp:62
namespace f4m_142b0bc00 {
extern unsigned char hclClothContainerClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclClothContainerClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothContainerClass()
{
    hkClass_ctor(hclClothContainerClass_f, "hclClothContainer", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hclClothContainerClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0bc00

// @f4 0x142b0bc60
// `dynamic initializer for 'hclClothContainerTypeInfo''   hclclothcontainerreflection.cpp:104
namespace f4m_142b0bc70 {
extern "C" void* getVtablehclClothContainer_f();
extern const char* hclClothContainerTypeInfo_f;
extern const char* DAT_146571588;
extern void* DAT_146571590;
extern void* DAT_146571598;
extern void* DAT_1465715a0;
extern uint64_t DAT_1465715a8;
extern char finishLoadedObjecthclClothContainer_2;
extern char cleanupLoadedObjecthclClothContainer_2;
// Initialize the hclClothContainer type descriptor. src: RTTI symbol ??_R0?AUhclClothContainer@@@8
// and the string literals "hclClothContainer" / "!hclClothContainer" in the image.
void InitHclClothContainerTypeInfo() {
    void* v = getVtablehclClothContainer_f();
    DAT_1465715a8 = 0x30;
    hclClothContainerTypeInfo_f = "hclClothContainer";
    DAT_146571588 = "!hclClothContainer";
    DAT_146571590 = (void*)&finishLoadedObjecthclClothContainer_2;
    DAT_146571598 = (void*)&cleanupLoadedObjecthclClothContainer_2;
    DAT_1465715a0 = v;
}
}   // namespace f4m_142b0bc70
