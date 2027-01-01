#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfcaf0
// cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair   hclmoveparticlesoperatorreflection.cpp:80
namespace f4m_141dfcb00 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair_f()
{
}
}   // namespace f4m_141dfcb00

// @f4 0x141dfcb40
// cleanupLoadedObjecthclMoveParticlesOperator   hclmoveparticlesoperatorreflection.cpp:136
namespace f4m_141dfcb50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMoveParticlesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfcb50

// @f4 0x141dfcb50
// getVtablehclMoveParticlesOperator   hclmoveparticlesoperatorreflection.cpp:140
namespace f4m_141dfcb60 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e89188[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfcb60 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclMoveParticlesOperator_f()
{
    ConstraintSet141dfcb60 object;
    object.vftable = DAT_142e858f8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e89188;
}
}   // namespace f4m_141dfcb60

// @f4 0x141dfcbb0
// hclMoveParticlesOperator::hclMoveParticlesOperator   hclmoveparticlesoperator.h:109
namespace f4m_141dfcbc0 {
// The default constructor of hclMoveParticlesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (11).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfcbc0 {
    NameString_141dfcbc0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfcbc0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMoveParticlesOperator : public hclOperator {
public:
    hclMoveParticlesOperator();
    virtual ~hclMoveParticlesOperator();
};

hclMoveParticlesOperator::hclMoveParticlesOperator()
{
    type = 11;
}
}   // namespace f4m_141dfcbc0

// @f4 0x142b0ccc0
// `dynamic initializer for 'hclMoveParticlesOperatorClass''   hclmoveparticlesoperatorreflection.cpp:120
namespace f4m_142b0ccd0 {
extern char hclMoveParticlesOperatorClass_f;
extern char hclOperatorClass;
extern char hclMoveParticlesOperatorEnums;
extern char hclMoveParticlesOperatorClass_Members;

extern void hkClass_ctor(void* registry, const char* name, void* owner, int size,
                          void* a5, int a6, void* a7, int a8, void* a9, int a10,
                          void* a11, void* a12, int a13, int a14);

void init_hclMoveParticlesOperatorClass(void)
{
    hkClass_ctor(&hclMoveParticlesOperatorClass_f, "hclMoveParticlesOperator", &hclOperatorClass, 0x38,
                  nullptr, 0, &hclMoveParticlesOperatorEnums, 1, &hclMoveParticlesOperatorClass_Members, 3,
                  nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b0ccd0

// @f4 0x142b0cd30
// `dynamic initializer for 'hclMoveParticlesOperatorTypeInfo''   hclmoveparticlesoperatorreflection.cpp:162
namespace f4m_142b0cd40 {
extern const void* hclMoveParticlesOperatorTypeInfo_f;
extern const void* DAT_1465720a8;
extern void (*DAT_1465720b0)();
extern void (*DAT_1465720b8)();
extern void* DAT_1465720c0;
extern unsigned __int64 DAT_1465720c8;
extern char DAT_142ddf970[];
extern char DAT_142e89220[];
void* getVtablehclMoveParticlesOperator_f();
void finishLoadedObjecthclMoveParticlesOperator();
void cleanupLoadedObjecthclMoveParticlesOperator_f();

void init_hclMoveParticlesOperatorTypeInfo()
{
	void* pResult = getVtablehclMoveParticlesOperator_f();
	hclMoveParticlesOperatorTypeInfo_f = DAT_142ddf970;
	DAT_1465720a8 = DAT_142e89220;
	DAT_1465720b0 = finishLoadedObjecthclMoveParticlesOperator;
	DAT_1465720b8 = cleanupLoadedObjecthclMoveParticlesOperator_f;
	DAT_1465720c0 = pResult;
	DAT_1465720c8 = 0x38;
}
}   // namespace f4m_142b0cd40

// @f4 0x142b0cd90
// `dynamic initializer for 'hclMoveParticlesOperatorVertexParticlePairClass''   hclmoveparticlesoperatorreflection.cpp:70
namespace f4m_142b0cda0 {
extern unsigned char hclMoveParticlesOperator_VertexParticlePairClass_Members[];
extern unsigned char hclMoveParticlesOperatorVertexParticlePairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMoveParticlesOperatorVertexParticlePairClass()
{
    hkClass_ctor(hclMoveParticlesOperatorVertexParticlePairClass_f, "hclMoveParticlesOperatorVertexParticlePair", 0, 4, 0, 0, 0, 0, hclMoveParticlesOperator_VertexParticlePairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0cda0
