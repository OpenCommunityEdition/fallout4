#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb690
// cleanupLoadedObjecthclCopyVerticesOperator   hclcopyverticesoperatorreflection.cpp:78
namespace f4m_141dfb6a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCopyVerticesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfb6a0

// @f4 0x141dfb6a0
// getVtablehclCopyVerticesOperator   hclcopyverticesoperatorreflection.cpp:82
namespace f4m_141dfb6b0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e88458[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfb6b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclCopyVerticesOperator_f()
{
    ConstraintSet141dfb6b0 object;
    object.vftable = DAT_142e858f8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e88458;
}
}   // namespace f4m_141dfb6b0

// @f4 0x141dfb6d0
// hclCopyVerticesOperator::hclCopyVerticesOperator   hclcopyverticesoperator.h:119
namespace f4m_141dfb6e0 {
// The default constructor of hclCopyVerticesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfb6e0 {
    NameString_141dfb6e0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfb6e0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCopyVerticesOperator : public hclOperator {
public:
    hclCopyVerticesOperator();
    virtual ~hclCopyVerticesOperator();
};

hclCopyVerticesOperator::hclCopyVerticesOperator()
{
    type = 4;
}
}   // namespace f4m_141dfb6e0

// @f4 0x142b0c550
// `dynamic initializer for 'hclCopyVerticesOperatorClass''   hclcopyverticesoperatorreflection.cpp:62
namespace f4m_142b0c560 {
extern unsigned char hclCopyVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclCopyVerticesOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCopyVerticesOperatorClass()
{
    hkClass_ctor(hclCopyVerticesOperatorClass_f, "hclCopyVerticesOperator", hclOperatorClass, 56, 0, 0, 0, 0, hclCopyVerticesOperatorClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c560

// @f4 0x142b0c5c0
// `dynamic initializer for 'hclCopyVerticesOperatorTypeInfo''   hclcopyverticesoperatorreflection.cpp:104
namespace f4m_142b0c5d0 {
extern const void* hclCopyVerticesOperatorTypeInfo_f;
extern const void* DAT_146571b98;
extern void (*DAT_146571ba0)();
extern void (*DAT_146571ba8)();
extern void* DAT_146571bb0;
extern unsigned __int64 DAT_146571bb8;
extern char DAT_142ddf320[];
extern char DAT_142e884c0[];
void* getVtablehclCopyVerticesOperator_f();
void finishLoadedObjecthclCopyVerticesOperator();
void cleanupLoadedObjecthclCopyVerticesOperator_f();

void init_hclCopyVerticesOperatorTypeInfo()
{
	void* pResult = getVtablehclCopyVerticesOperator_f();
	hclCopyVerticesOperatorTypeInfo_f = DAT_142ddf320;
	DAT_146571b98 = DAT_142e884c0;
	DAT_146571ba0 = finishLoadedObjecthclCopyVerticesOperator;
	DAT_146571ba8 = cleanupLoadedObjecthclCopyVerticesOperator_f;
	DAT_146571bb0 = pResult;
	DAT_146571bb8 = 0x38;
}
}   // namespace f4m_142b0c5d0
