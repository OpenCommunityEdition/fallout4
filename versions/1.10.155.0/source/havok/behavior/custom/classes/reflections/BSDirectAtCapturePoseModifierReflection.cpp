#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1070
// BSDirectAtCapturePoseModifier::staticClass   bsdirectatcaptureposemodifierreflection.cpp:106
namespace f4m_141df1080 {
extern char BSDirectAtCapturePoseModifierClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* BSDirectAtCapturePoseModifier_staticClass() const;
};

const void* BGSProcedureRangeExecState::BSDirectAtCapturePoseModifier_staticClass() const
{
    return &BSDirectAtCapturePoseModifierClass_f;
}
}   // namespace f4m_141df1080

// @f4 0x141df1080
// finishLoadedObjectBSDirectAtCapturePoseModifier   bsdirectatcaptureposemodifierreflection.cpp:113
namespace f4m_141df1090 {
void BSDirectAtCapturePoseModifier_ctor(void* apThis);

void finishLoadedObjectBSDirectAtCapturePoseModifier_f(void* apThis)
{
	if (apThis)
		BSDirectAtCapturePoseModifier_ctor(apThis);
}
}   // namespace f4m_141df1090

// @f4 0x141df10a0
// cleanupLoadedObjectBSDirectAtCapturePoseModifier   bsdirectatcaptureposemodifierreflection.cpp:119
namespace f4m_141df10b0 {
struct Object_141df10b0
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSDirectAtCapturePoseModifier_f();
};

// Calls virtual function 0 with 0.
void Object_141df10b0::cleanupLoadedObjectBSDirectAtCapturePoseModifier_f()
{
    Call(0);
}
}   // namespace f4m_141df10b0

// @f4 0x141df10b0
// getVtableBSDirectAtCapturePoseModifier   bsdirectatcaptureposemodifierreflection.cpp:123
namespace f4m_141df10c0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void BSDirectAtCapturePoseModifier_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDirectAtCapturePoseModifier_f()
{
    Result result;
    BSDirectAtCapturePoseModifier_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df10c0

// @f4 0x142b06be0
// `dynamic initializer for 'BSDirectAtCapturePoseModifierClass''   bsdirectatcaptureposemodifierreflection.cpp:103
namespace f4m_142b06bf0 {
// Registers the BSDirectAtCapturePoseModifier type with the pose-modifier registry.
extern "C" {
extern char BSDirectAtCapturePoseModifierClass_f[];
extern char hkbModifierClass[];
extern char BSDirectAtCapturePoseModifier_Members[];
extern char BSDirectAtCapturePoseModifier_Default[];
void hkClass_ctor(void*, const char*, void*, int,
                   void*, int, void*, int, void*, int, void*, void*, int, int);
}

void init_BSDirectAtCapturePoseModifierClass()
{
    hkClass_ctor(BSDirectAtCapturePoseModifierClass_f, "BSDirectAtCapturePoseModifier", hkbModifierClass, 0x60,
                  nullptr, 0, nullptr, 0, BSDirectAtCapturePoseModifier_Members, 3, BSDirectAtCapturePoseModifier_Default, nullptr, 0, 0);
}
}   // namespace f4m_142b06bf0

// @f4 0x142b06c50
// `dynamic initializer for 'BSDirectAtCapturePoseModifierTypeInfo''   bsdirectatcaptureposemodifierreflection.cpp:145
namespace f4m_142b06c60 {
// init_BSDirectAtCapturePoseModifierTypeInfo: static initialiser of the BSDirectAtCapturePoseModifier type info: records the
// type name, the scoped name, the finish/clean-up callbacks, the vtable and the object size.

struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void*, int);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    unsigned long long size;
};

const void* getVtableBSDirectAtCapturePoseModifier_f();
void finishLoadedObjectBSDirectAtCapturePoseModifier_f(void* a_object, int a_finishing);
void cleanupLoadedObjectBSDirectAtCapturePoseModifier_f(void* a_object);

extern hkTypeInfo BSDirectAtCapturePoseModifierTypeInfo_f;

void init_BSDirectAtCapturePoseModifierTypeInfo()
{
    const void* vtable = getVtableBSDirectAtCapturePoseModifier_f();
    BSDirectAtCapturePoseModifierTypeInfo_f.typeName = "BSDirectAtCapturePoseModifier";
    BSDirectAtCapturePoseModifierTypeInfo_f.scopedName = "!BSDirectAtCapturePoseModifier";
    BSDirectAtCapturePoseModifierTypeInfo_f.finishLoadedObject = finishLoadedObjectBSDirectAtCapturePoseModifier_f;
    BSDirectAtCapturePoseModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjectBSDirectAtCapturePoseModifier_f;
    BSDirectAtCapturePoseModifierTypeInfo_f.vtable = vtable;
    BSDirectAtCapturePoseModifierTypeInfo_f.size = 0x60;
}
}   // namespace f4m_142b06c60
