#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05a50
// finishLoadedObjecthknpDecoratorShape   hknpdecoratorshapereflection.cpp:70
namespace f4m_141e05a60 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpDecoratorShape_ctor(void* apThis);

void finishLoadedObjecthknpDecoratorShape_f(void* apThis)
{
	if (apThis)
		hknpDecoratorShape_ctor(apThis);
}
}   // namespace f4m_141e05a60

// @f4 0x141e05a70
// cleanupLoadedObjecthknpDecoratorShape   hknpdecoratorshapereflection.cpp:76
namespace f4m_141e05a80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDecoratorShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e05a80

// @f4 0x141e05a80
// getVtablehknpDecoratorShape   hknpdecoratorshapereflection.cpp:80
namespace f4m_141e05a90 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpDecoratorShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpDecoratorShape_f()
{
    Result result;
    hknpDecoratorShape_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e05a90

// @f4 0x142b10420
// `dynamic initializer for 'hknpDecoratorShapeClass''   hknpdecoratorshapereflection.cpp:60
namespace f4m_142b10430 {
// Globals used to register the decorator shape type with the Havok type registry.
extern char hknpDecoratorShapeClass_Members;
extern char hknpShapeClass;
extern char hknpDecoratorShapeClass_f;

// Registers a shape type: the registry, the type name, its virtual table, the
// instance size, and the type's descriptor fields passed as individual values.
extern void hkClass_ctor(void* registry, const char* typeName, const void* vtable,
                          uint32_t instanceSize,
                          void* parentType, uint32_t flagsA,
                          void* allocator, uint32_t flagsB,
                          void* typeData, uint32_t variant,
                          void* defaultShape, void* factory,
                          uint32_t flagsC, uint32_t flagsD);

// Registers the hknpDecoratorShape type with the global shape registry.
void init_hknpDecoratorShapeClass()
{
    hkClass_ctor(&hknpDecoratorShapeClass_f, "hknpDecoratorShape", &hknpShapeClass, 0x40,
                  0, 0, 0, 0,
                  &hknpDecoratorShapeClass_Members, 2,
                  0, 0, 0, 0);
}
}   // namespace f4m_142b10430

// @f4 0x142b10490
// `dynamic initializer for 'hknpDecoratorShapeTypeInfo''   hknpdecoratorshapereflection.cpp:102
namespace f4m_142b104a0 {
// One Havok class-registration record: the type name, its negated name, the two
// registration hooks, the class vtable and the class size.  src: reasoned name
struct ClassRecord
{
    const char* m_pName;      // 0x00
    const char* m_pNegName;   // 0x08
    void* m_pHook1;           // 0x10
    void* m_pHook2;           // 0x18
    void* m_pVtable;          // 0x20
    uint64_t m_uiSize;        // 0x28
};

// The record the hknpDecoratorShape registration fills.  src: reasoned name
extern "C" uint8_t hknpDecoratorShapeTypeInfo_f[];

// Builds the class vtable.  src: reasoned name
extern "C" uint64_t getVtablehknpDecoratorShape_f();

// Registration hooks stored in the record.  src: reasoned name
extern "C" uint8_t finishLoadedObjecthknpDecoratorShape_2[];
extern "C" uint8_t cleanupLoadedObjecthknpDecoratorShape_2[];

// src: reasoned name — registers hknpDecoratorShape with the Havok type system.
void init_hknpDecoratorShapeTypeInfo()
{
    void* vtable = (void*)getVtablehknpDecoratorShape_f();

    ClassRecord* record = (ClassRecord*)hknpDecoratorShapeTypeInfo_f;
    record->m_pName = "hknpDecoratorShape";
    record->m_pNegName = "!hknpDecoratorShape";
    record->m_pHook1 = finishLoadedObjecthknpDecoratorShape_2;
    record->m_pHook2 = cleanupLoadedObjecthknpDecoratorShape_2;
    record->m_pVtable = vtable;
    record->m_uiSize = 0x40;
}
}   // namespace f4m_142b104a0
