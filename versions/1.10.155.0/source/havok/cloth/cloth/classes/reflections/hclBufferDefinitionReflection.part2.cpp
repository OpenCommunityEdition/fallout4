#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141df7f80
// finishLoadedObjecthclBufferDefinition   hclbufferdefinitionreflection.cpp:100
namespace f4m_141df7f90 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e868c8[];

void finishLoadedObjecthclBufferDefinition_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e868c8);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141df7f90

// @f4 0x141df7fb0
// cleanupLoadedObjecthclBufferDefinition   hclbufferdefinitionreflection.cpp:106
namespace f4m_141df7fc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBufferDefinition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df7fc0

// @f4 0x141df7fc0
// getVtablehclBufferDefinition   hclbufferdefinitionreflection.cpp:110
namespace f4m_141df7fd0 {
// The hclBufferDefinition vtable, used as the class's key.  src: RTTI
extern "C" char DAT_142e868c8[];

// Returns the pointer it is given.  src: reasoned name
extern "C" char* hkStringPtr_ctor(char* object, int value);

// The temporary the class registration builds: its vtable slot and the buffer
// the helper fills.  src: reasoned name
struct TempDefinition {
    void* vtable;       // +0x00
    char pad08[8];
    char storage[0x40]; // +0x10
};

// Produces the vtable pointer the class registration stores.  src: reasoned name
void* getVtablehclBufferDefinition_f()
{
    TempDefinition temp;
    temp.vtable = DAT_142e868c8;

    hkStringPtr_ctor(temp.storage, 0);

    return temp.vtable;
}
}   // namespace f4m_141df7fd0

// @f4 0x142b0ba50
// `dynamic initializer for 'hclBufferDefinitionClass''   hclbufferdefinitionreflection.cpp:90
namespace f4m_142b0ba60 {
extern const char DAT_142ddff60[];          // "hclBufferDefinition"
extern const unsigned char hclBufferDefinitionClass_Members[]; // member descriptions
extern unsigned char hkReferencedObjectClass_f[];       // hkReferencedObjectClass
extern unsigned char hclBufferDefinitionClass_f[];       // hclBufferDefinitionClass

extern "C" void* hkClass_ctor(const void* cls, const char* name, const void* parent,
                               int size, const void* a5, int a6, const void* a7, int a8,
                               const void* members, int memberCount, const void* a11,
                               const void* a12, int a13, unsigned int a14);

void* init_hclBufferDefinitionClass() // src: PDB 1.10.155 dynamic initializer for 'hclBufferDefinitionClass'
{
    return hkClass_ctor(hclBufferDefinitionClass_f, DAT_142ddff60, hkReferencedObjectClass_f, 72,
                         nullptr, 0, nullptr, 0, hclBufferDefinitionClass_Members, 6,
                         nullptr, nullptr, 0, 1u);
}
}   // namespace f4m_142b0ba60

// @f4 0x142b0bac0
// `dynamic initializer for 'hclBufferDefinitionTypeInfo''   hclbufferdefinitionreflection.cpp:132
namespace f4m_142b0bad0 {
extern const void* hclBufferDefinitionTypeInfo_f;
extern const void* DAT_146571488;
extern void (*DAT_146571490)();
extern void (*DAT_146571498)();
extern void* DAT_1465714a0;
extern unsigned __int64 DAT_1465714a8;
extern char DAT_142ddff60[];
extern char DAT_142e868f8[];
void* getVtablehclBufferDefinition_f();
void finishLoadedObjecthclBufferDefinition_f();
void cleanupLoadedObjecthclBufferDefinition_f();

void init_hclBufferDefinitionTypeInfo()
{
	void* pResult = getVtablehclBufferDefinition_f();
	hclBufferDefinitionTypeInfo_f = DAT_142ddff60;
	DAT_146571488 = DAT_142e868f8;
	DAT_146571490 = finishLoadedObjecthclBufferDefinition_f;
	DAT_146571498 = cleanupLoadedObjecthclBufferDefinition_f;
	DAT_1465714a0 = pResult;
	DAT_1465714a8 = 0x48;
}
}   // namespace f4m_142b0bad0
