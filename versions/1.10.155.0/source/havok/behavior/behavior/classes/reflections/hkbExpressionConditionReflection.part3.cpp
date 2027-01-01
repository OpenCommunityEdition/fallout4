#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3370
// finishLoadedObjecthkbExpressionCondition   hkbexpressionconditionreflection.cpp:81
namespace f4m_1419b3380 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142de4428[];

void finishLoadedObjecthkbExpressionCondition_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142de4428);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_1419b3380

// @f4 0x1419b33a0
// cleanupLoadedObjecthkbExpressionCondition   hkbexpressionconditionreflection.cpp:87
namespace f4m_1419b33b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExpressionCondition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b33b0

// @f4 0x1419b33b0
// getVtablehkbExpressionCondition   hkbexpressionconditionreflection.cpp:91
namespace f4m_1419b33c0 {
class hkFinishLoadedObjectFlag {
public:
    int value;
    hkFinishLoadedObjectFlag() : value(0) {}
};

class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbExpressionCondition {
public:
    hkbExpressionCondition()
        : m_expression(hkFinishLoadedObjectFlag())
    {
    }
    virtual ~hkbExpressionCondition() {}
    char pad[8];
    hkStringPtr m_expression;
};

void* getVtablehkbExpressionCondition_f()
{
    hkbExpressionCondition obj;
    return *(void**)&obj;
}
}   // namespace f4m_1419b33c0

// @f4 0x142ae4740
// `dynamic initializer for 'hkbExpressionConditionClass''   hkbexpressionconditionreflection.cpp:71
namespace f4m_142ae4750 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbExpressionConditionClass_f;
extern const hkClass hkbConditionClass;
extern hkClassMember const hkbExpressionCondition_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbExpressionCondition"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbExpressionCondition()
{
    hkClass_ctor(&hkbExpressionConditionClass_f, "hkbExpressionCondition", &hkbConditionClass, 0x20, 0, 0,
                  0, 0, hkbExpressionCondition_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142ae4750

// @f4 0x142ae47b0
// `dynamic initializer for 'hkbExpressionConditionTypeInfo''   hkbexpressionconditionreflection.cpp:113
namespace f4m_142ae47c0 {
struct TypeInfo_142ae47c0
{
    const char* name;           // 0xbf0
    const char* nameInverted;   // 0xbf8
    void* construct;            // 0xc00
    void* destruct;             // 0xc08
    void* parent;               // 0xc10
    size_t size;                // 0xc18
};

extern TypeInfo_142ae47c0 hkbExpressionConditionTypeInfo_f;

void* getVtablehkbExpressionCondition_f();
void finishLoadedObjecthkbExpressionCondition_2();
void cleanupLoadedObjecthkbExpressionCondition_2();

void init_hkbExpressionConditionTypeInfo()
{
    void* parent = getVtablehkbExpressionCondition_f();
    hkbExpressionConditionTypeInfo_f.name = "hkbExpressionCondition";
    hkbExpressionConditionTypeInfo_f.nameInverted = "!hkbExpressionCondition";
    hkbExpressionConditionTypeInfo_f.construct = (void*)finishLoadedObjecthkbExpressionCondition_2;
    hkbExpressionConditionTypeInfo_f.destruct = (void*)cleanupLoadedObjecthkbExpressionCondition_2;
    hkbExpressionConditionTypeInfo_f.parent = parent;
    hkbExpressionConditionTypeInfo_f.size = 0x20;
}
}   // namespace f4m_142ae47c0
