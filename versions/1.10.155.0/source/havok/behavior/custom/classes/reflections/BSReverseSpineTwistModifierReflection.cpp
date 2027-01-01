#include "f4_common.h"


// @f4 0x141df2650
// finishLoadedObjectBSReverseSpineTwistModifier   bsreversespinetwistmodifierreflection.cpp:330
namespace f4m_141df2660 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSReverseSpineTwistModifier_ctor(void* apThis);

void finishLoadedObjectBSReverseSpineTwistModifier_f(void* apThis)
{
	if (apThis)
		BSReverseSpineTwistModifier_ctor(apThis);
}
}   // namespace f4m_141df2660

// @f4 0x141df2670
// cleanupLoadedObjectBSReverseSpineTwistModifier   bsreversespinetwistmodifierreflection.cpp:336
namespace f4m_141df2680 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSReverseSpineTwistModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2680

// @f4 0x141df2680
// getVtableBSReverseSpineTwistModifier   bsreversespinetwistmodifierreflection.cpp:340
namespace f4m_141df2690 {
// src: PC_PDB_2019 0x141df2690

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSReverseSpineTwistModifier
{
public:
    BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x100];
};

void* getVtableBSReverseSpineTwistModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSReverseSpineTwistModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df2690

// @f4 0x141df26b0
// finishLoadedObjectBSSpringState   bsreversespinetwistmodifierreflection.cpp:447
namespace f4m_141df26c0 {
class BSSpringState;

// The state's finish-loading entry (no name in the shared symbol map).
void BSSpringState_ctor(BSSpringState* p, bool finishing);

// src: REASONED (the recorded name for this entry is the BSSpringState one; the
// constructor it forwards to has no name in the shared symbol map)
void finishLoadedObjectBSSpringState(BSSpringState* p, bool finishing)
{
    if (p)
        BSSpringState_ctor(p, finishing);
}
}   // namespace f4m_141df26c0

// @f4 0x141df26d0
// cleanupLoadedObjectBSSpringState   bsreversespinetwistmodifierreflection.cpp:453
namespace f4m_141df26e0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjectBSSpringState_f() {
}
}   // namespace f4m_141df26e0

// @f4 0x141df26e0
// BSReverseSpineTwistModifier::operator new   bsreversespinetwistmodifier.h:67
namespace f4m_141df26f0 {
// src: PC_PDB_2019 0x141df26f0
class BSSpringState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * BSSpringState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141df26f0

// @f4 0x141df26f0
// BSSpringState::operator new   bsreversespinetwistmodifier.h:27
namespace f4m_141df2700 {
void* BSSpringState_op_new(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141df2700

// @f4 0x142b08950
// `dynamic initializer for 'BSReverseSpineTwistModifierClass''   bsreversespinetwistmodifierreflection.cpp:320
namespace f4m_142b08960 {
extern const char BSReverseSpineTwistModifier_Default[];
extern unsigned char BSReverseSpineTwistModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSReverseSpineTwistModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_BSReverseSpineTwistModifierClass()
{
    hkClass_ctor(BSReverseSpineTwistModifierClass_f, "BSReverseSpineTwistModifier", hkbModifierClass, 256, 0, 0, 0, 0, BSReverseSpineTwistModifier_Members, 18, BSReverseSpineTwistModifier_Default, 0, 0, 2);
}
}   // namespace f4m_142b08960

// @f4 0x142b089c0
// `dynamic initializer for 'BSReverseSpineTwistModifierTypeInfo''   bsreversespinetwistmodifierreflection.cpp:362
namespace f4m_142b089d0 {
extern const void* BSReverseSpineTwistModifierTypeInfo_f;
extern const void* DAT_14656f398;
extern void (*DAT_14656f3a0)();
extern void (*DAT_14656f3a8)();
extern void* DAT_14656f3b0;
extern unsigned __int64 DAT_14656f3b8;
extern char DAT_142e7e108[];
extern char DAT_142e7e128[];
void* getVtableBSReverseSpineTwistModifier_f();
void finishLoadedObjectBSReverseSpineTwistModifier_f();
void cleanupLoadedObjectBSReverseSpineTwistModifier_f();

void init_BSReverseSpineTwistModifierTypeInfo()
{
	void* pResult = getVtableBSReverseSpineTwistModifier_f();
	BSReverseSpineTwistModifierTypeInfo_f = DAT_142e7e108;
	DAT_14656f398 = DAT_142e7e128;
	DAT_14656f3a0 = finishLoadedObjectBSReverseSpineTwistModifier_f;
	DAT_14656f3a8 = cleanupLoadedObjectBSReverseSpineTwistModifier_f;
	DAT_14656f3b0 = pResult;
	DAT_14656f3b8 = 0x100;
}
}   // namespace f4m_142b089d0

// @f4 0x142b08a20
// `dynamic initializer for 'BSSpringStateClass''   bsreversespinetwistmodifierreflection.cpp:437
namespace f4m_142b08a30 {
extern uint8_t       BSSpringStateClass_f; // src: reasoned
extern const uint8_t BSSpringStateClass_Members; // src: reasoned
extern const uint8_t BSSpringState_Default; // src: reasoned

// Havok reflection hkClass descriptor constructor for BSSpringState.
void hkClass_ctor(
    void*       classOut,
    const char* name,
    const void* parentClass,
    int32_t     objectSizeInBytes,
    const void* implementedInterfaces,
    int32_t     numImplementedInterfaces,
    const void* declaredEnums,
    int32_t     numDeclaredEnums,
    const void* declaredMembers,
    int32_t     numDeclaredMembers,
    const void* defaults,
    const void* attributes,
    uint32_t    flags,
    uint32_t    describedVersion ); // src: reasoned

void init_BSSpringStateClass() // src: reasoned
{
    hkClass_ctor(
        &BSSpringStateClass_f,
        "BSSpringState",
        nullptr,
        0x14,
        nullptr,
        0,
        nullptr,
        0,
        &BSSpringStateClass_Members,
        5,
        &BSSpringState_Default,
        nullptr,
        0,
        2 );
}
}   // namespace f4m_142b08a30
