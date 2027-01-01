#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dffb20
// hclScratchBufferDefinition::staticClass   hclscratchbufferdefinitionreflection.cpp:82
namespace f4m_141dffb30 {
extern char hclScratchBufferDefinitionClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclScratchBufferDefinition_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclScratchBufferDefinition_staticClass() const
{
    return &hclScratchBufferDefinitionClass_f;
}
}   // namespace f4m_141dffb30

// @f4 0x141dffb30
// finishLoadedObjecthclScratchBufferDefinition   hclscratchbufferdefinitionreflection.cpp:89
namespace f4m_141dffb40 {
extern "C" void* DAT_142e868c8;
extern "C" void* DAT_142e8a830;
extern "C" void hkStringPtr_ctor(void* self);

extern "C" void finishLoadedObjecthclScratchBufferDefinition_f(void* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e868c8;
    hkStringPtr_ctor(p + 0x10);
    *reinterpret_cast<void**>(p) = &DAT_142e8a830;
}
}   // namespace f4m_141dffb40

// @f4 0x141dffb70
// cleanupLoadedObjecthclScratchBufferDefinition   hclscratchbufferdefinitionreflection.cpp:95
namespace f4m_141dffb80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclScratchBufferDefinition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dffb80

// @f4 0x141dffb80
// getVtablehclScratchBufferDefinition   hclscratchbufferdefinitionreflection.cpp:99
namespace f4m_141dffb90 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e868c8[];
extern const void* const DAT_142e8a830[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dffb90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x50];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclScratchBufferDefinition_f()
{
    ConstraintSet141dffb90 object;
    object.vftable = DAT_142e868c8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e8a830;
}
}   // namespace f4m_141dffb90

// @f4 0x142b0d9c0
// `dynamic initializer for 'hclScratchBufferDefinitionClass''   hclscratchbufferdefinitionreflection.cpp:79
namespace f4m_142b0d9d0 {
extern unsigned char hclScratchBufferDefinitionClass_Members[];
extern unsigned char hclScratchBufferDefinition_Default[];
extern unsigned char hclBufferDefinitionClass[];
extern unsigned char hclScratchBufferDefinitionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hclScratchBufferDefinitionClass()
{
    hkClass_ctor(hclScratchBufferDefinitionClass_f, "hclScratchBufferDefinition", hclBufferDefinitionClass, 96, 0, 0, 0, 0, hclScratchBufferDefinitionClass_Members, 3, hclScratchBufferDefinition_Default, 0, 0, 0);
}
}   // namespace f4m_142b0d9d0

// @f4 0x142b0da30
// `dynamic initializer for 'hclScratchBufferDefinitionTypeInfo''   hclscratchbufferdefinitionreflection.cpp:121
namespace f4m_142b0da40 {
extern const char* hclScratchBufferDefinitionTypeInfo_f;
extern const char* DAT_1465728d8;
extern void* DAT_1465728e0;
extern void* DAT_1465728e8;
extern void* DAT_1465728f0;
extern unsigned __int64 DAT_1465728f8;
void* getVtablehclScratchBufferDefinition_f();
void finishLoadedObjecthclScratchBufferDefinition_f(void* apObject);
void cleanupLoadedObjecthclScratchBufferDefinition_f(void* apObject);

void init_hclScratchBufferDefinitionTypeInfo()
{
	void* pType = getVtablehclScratchBufferDefinition_f();
	hclScratchBufferDefinitionTypeInfo_f = "hclScratchBufferDefinition";
	DAT_1465728d8 = "!hclScratchBufferDefinition";
	DAT_1465728e0 = finishLoadedObjecthclScratchBufferDefinition_f;
	DAT_1465728e8 = cleanupLoadedObjecthclScratchBufferDefinition_f;
	DAT_1465728f0 = pType;
	DAT_1465728f8 = 0x60;
}
}   // namespace f4m_142b0da40
