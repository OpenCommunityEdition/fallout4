#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de1d50
// finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData   hkbevaluateexpressionmodifierreflection.cpp:71
namespace f4m_141de1d60 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData_f() {
}
}   // namespace f4m_141de1d60

// @f4 0x141de1d60
// cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData   hkbevaluateexpressionmodifierreflection.cpp:77
namespace f4m_141de1d70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData_f() {
}
}   // namespace f4m_141de1d70

// @f4 0x141de1d90
// cleanupLoadedObjecthkbEvaluateExpressionModifier   hkbevaluateexpressionmodifierreflection.cpp:146
namespace f4m_141de1da0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEvaluateExpressionModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1da0

// @f4 0x141de1da0
// getVtablehkbEvaluateExpressionModifier   hkbevaluateexpressionmodifierreflection.cpp:150
namespace f4m_141de1db0 {
// src: REASONED 0x141de1db0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEvaluateExpressionModifier
{
public:
    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEvaluateExpressionModifierName()
{
    hkbEvaluateExpressionModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de1db0

// @f4 0x141de1df0
// cleanupLoadedObjecthkbExpressionData   hkbevaluateexpressionmodifierreflection.cpp:289
namespace f4m_141de1e00 {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkbExpressionData_f(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace f4m_141de1e00

// @f4 0x141de1e00
// finishLoadedObjecthkbExpressionDataArray   hkbevaluateexpressionmodifierreflection.cpp:347
namespace f4m_141de1e10 {
extern uint8_t DAT_142e4f9e0;

void finishLoadedObjecthkbExpressionDataArray_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4f9e0;
    }
}
}   // namespace f4m_141de1e10

// @f4 0x141de1e20
// cleanupLoadedObjecthkbExpressionDataArray   hkbevaluateexpressionmodifierreflection.cpp:353
namespace f4m_141de1e30 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbExpressionDataArray_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1e30

// @f4 0x141de1e30
// getVtablehkbExpressionDataArray   hkbevaluateexpressionmodifierreflection.cpp:357
namespace f4m_141de1e40 {
extern unsigned char DAT_142e4f9e0[];

void* getVtablehkbExpressionDataArray_f()
{
    return DAT_142e4f9e0;
}
}   // namespace f4m_141de1e40

// @f4 0x142afb680
// `dynamic initializer for 'hkbEvaluateExpressionModifierClass''   hkbevaluateexpressionmodifierreflection.cpp:130
namespace f4m_142afb690 {
extern unsigned char hkbEvaluateExpressionModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEvaluateExpressionModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbEvaluateExpressionModifierClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierClass_f, "hkbEvaluateExpressionModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbEvaluateExpressionModifier_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afb690

// @f4 0x142afb6f0
// `dynamic initializer for 'hkbEvaluateExpressionModifierInternalExpressionDataClass''   hkbevaluateexpressionmodifierreflection.cpp:61
namespace f4m_142afb700 {
extern unsigned char hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members[];
extern unsigned char hkbEvaluateExpressionModifierInternalExpressionDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEvaluateExpressionModifierInternalExpressionDataClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierInternalExpressionDataClass_f, "hkbEvaluateExpressionModifierInternalExpressionData", 0, 2, 0, 0, 0, 0, hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afb700

// @f4 0x142afb750
// `dynamic initializer for 'hkbEvaluateExpressionModifierTypeInfo''   hkbevaluateexpressionmodifierreflection.cpp:172
namespace f4m_142afb760 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbEvaluateExpressionModifierTypeInfo_f;
void finishLoadedObjecthkbEvaluateExpressionModifier(void* object, int finishing);
void cleanupLoadedObjecthkbEvaluateExpressionModifier_f(void* object);
const void* getVtablehkbEvaluateExpressionModifier_f();

void init_hkbEvaluateExpressionModifierTypeInfo()
{
    const void* modifierVtable = getVtablehkbEvaluateExpressionModifier_f();
    hkbEvaluateExpressionModifierTypeInfo_f.name = "hkbEvaluateExpressionModifier";
    hkbEvaluateExpressionModifierTypeInfo_f.scopedName = "!hkbEvaluateExpressionModifier";
    hkbEvaluateExpressionModifierTypeInfo_f.finish = finishLoadedObjecthkbEvaluateExpressionModifier;
    hkbEvaluateExpressionModifierTypeInfo_f.cleanup = cleanupLoadedObjecthkbEvaluateExpressionModifier_f;
    hkbEvaluateExpressionModifierTypeInfo_f.vtable = modifierVtable;
    hkbEvaluateExpressionModifierTypeInfo_f.objectSize = 0x78;
}
}   // namespace f4m_142afb760

// @f4 0x142afb7b0
// `dynamic initializer for 'hkbExpressionDataArrayClass''   hkbevaluateexpressionmodifierreflection.cpp:337
namespace f4m_142afb7c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbExpressionDataArrayClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern const hkClassMember hkbExpressionDataArrayClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hkbExpressionDataArrayClass()
{
    hkClass_ctor(&hkbExpressionDataArrayClass_f, "hkbExpressionDataArray",
        &hkReferencedObjectClass_f, 0x20, 0, 0, 0, 0, &hkbExpressionDataArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afb7c0

// @f4 0x142afb820
// `dynamic initializer for 'hkbExpressionDataArrayTypeInfo''   hkbevaluateexpressionmodifierreflection.cpp:379
namespace f4m_142afb830 {
extern const char* hkbExpressionDataArrayTypeInfo_f;
extern const char* DAT_146566cc8;
extern void* DAT_146566cd0;
extern void* DAT_146566cd8;
extern void* DAT_146566ce0;
extern unsigned __int64 DAT_146566ce8;
void* getVtablehkbExpressionDataArray_f();
void finishLoadedObjecthkbExpressionDataArray_f(void* apObject);
void cleanupLoadedObjecthkbExpressionDataArray_f(void* apObject);

void init_hkbExpressionDataArrayTypeInfo()
{
	void* pType = getVtablehkbExpressionDataArray_f();
	hkbExpressionDataArrayTypeInfo_f = "hkbExpressionDataArray";
	DAT_146566cc8 = "!hkbExpressionDataArray";
	DAT_146566cd0 = finishLoadedObjecthkbExpressionDataArray_f;
	DAT_146566cd8 = cleanupLoadedObjecthkbExpressionDataArray_f;
	DAT_146566ce0 = pType;
	DAT_146566ce8 = 0x20;
}
}   // namespace f4m_142afb830

// @f4 0x142afb880
// `dynamic initializer for 'hkbExpressionDataClass''   hkbevaluateexpressionmodifierreflection.cpp:273
namespace f4m_142afb890 {
extern const char hkbExpressionDataEnums[];
extern unsigned char hkbExpressionData_Default[];
extern unsigned char hkbExpressionDataClass_Members_f[];
extern unsigned char hkbExpressionDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbExpressionDataClass()
{
    hkClass_ctor(hkbExpressionDataClass_f, "hkbExpressionData", 0, 24, 0, 0, hkbExpressionDataEnums, 1, hkbExpressionDataClass_Members_f, 6, hkbExpressionData_Default, 0, 0, 0);
}
}   // namespace f4m_142afb890

// @f4 0x142afb8f0
// `dynamic initializer for 'hkbExpressionDataClass_Members''   hkbevaluateexpressionmodifierreflection.cpp:234
namespace f4m_142afb900 {
extern uint64_t hkbExpressionDataExpressionEventModeEnum;
extern uint64_t DAT_1438572e8;

void init_hkbExpressionDataClass_Members()
{
    DAT_1438572e8 = hkbExpressionDataExpressionEventModeEnum;
}
}   // namespace f4m_142afb900
