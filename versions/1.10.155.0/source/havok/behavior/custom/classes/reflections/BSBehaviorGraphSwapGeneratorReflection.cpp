#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df09a0
// BSBehaviorGraphSwapGenerator::staticClass   bsbehaviorgraphswapgeneratorreflection.cpp:92
namespace f4m_141df09b0 {
extern char BSBehaviorGraphSwapGeneratorClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* BSBehaviorGraphSwapGenerator_staticClass() const;
};

const void* BGSProcedureRangeExecState::BSBehaviorGraphSwapGenerator_staticClass() const
{
    return &BSBehaviorGraphSwapGeneratorClass_f;
}
}   // namespace f4m_141df09b0

// @f4 0x141df09b0
// finishLoadedObjectBSBehaviorGraphSwapGenerator   bsbehaviorgraphswapgeneratorreflection.cpp:99
namespace f4m_141df09c0 {
// src: reasoned — in-place construction wrapper for the behaviour-graph swap
// generator: it only builds the object when a destination block was supplied,
// otherwise it does nothing. BSBehaviorGraphSwapGenerator_ctor is the constructor that fills the
// block in place and hands it back.
void *BSBehaviorGraphSwapGenerator_ctor(void *object, int mode);

void finishLoadedObjectBSBehaviorGraphSwapGenerator_f(void *object, int mode)
{
    if (object != nullptr)
        BSBehaviorGraphSwapGenerator_ctor(object, mode);
}
}   // namespace f4m_141df09c0

// @f4 0x141df09d0
// cleanupLoadedObjectBSBehaviorGraphSwapGenerator   bsbehaviorgraphswapgeneratorreflection.cpp:105
namespace f4m_141df09e0 {
struct Object_141df09e0
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSBehaviorGraphSwapGenerator_f();
};

// Calls virtual function 0 with 0.
void Object_141df09e0::cleanupLoadedObjectBSBehaviorGraphSwapGenerator_f()
{
    Call(0);
}
}   // namespace f4m_141df09e0

// @f4 0x141df09e0
// getVtableBSBehaviorGraphSwapGenerator   bsbehaviorgraphswapgeneratorreflection.cpp:109
namespace f4m_141df09f0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void BSBehaviorGraphSwapGenerator_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSBehaviorGraphSwapGenerator_f()
{
    Result result;
    BSBehaviorGraphSwapGenerator_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df09f0

// @f4 0x142b06210
// `dynamic initializer for 'BSBehaviorGraphSwapGeneratorClass''   bsbehaviorgraphswapgeneratorreflection.cpp:89
namespace f4m_142b06220 {
struct HavokClass142b06220;

extern HavokClass142b06220 BSBehaviorGraphSwapGeneratorClass_f;
extern HavokClass142b06220 hkbGeneratorClass;
extern uint8_t BSBehaviorGraphSwapGeneratorClass_Members;
extern uint8_t BSBehaviorGraphSwapGenerator_Default;

void hkClass_ctor(HavokClass142b06220* klass, const char* name, const HavokClass142b06220* parent, uint32_t size,
                   const void* interfaces, uint32_t interfaceCount, const void* enums, uint32_t enumCount,
                   const void* members, uint32_t memberCount, const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

// Sets up the reflection class of BSBehaviorGraphSwapGenerator.
void init_BSBehaviorGraphSwapGeneratorClass()
{
    hkClass_ctor(&BSBehaviorGraphSwapGeneratorClass_f, "BSBehaviorGraphSwapGenerator", &hkbGeneratorClass, 0xa0, nullptr, 0, nullptr, 0,
                  &BSBehaviorGraphSwapGeneratorClass_Members, 1, &BSBehaviorGraphSwapGenerator_Default, nullptr, 0, 1);
}
}   // namespace f4m_142b06220

// @f4 0x142b06280
// `dynamic initializer for 'BSBehaviorGraphSwapGeneratorTypeInfo''   bsbehaviorgraphswapgeneratorreflection.cpp:131
namespace f4m_142b06290 {
extern const void* BSBehaviorGraphSwapGeneratorTypeInfo_f;
extern const void* DAT_14656dad8;
extern void (*DAT_14656dae0)();
extern void (*DAT_14656dae8)();
extern void* DAT_14656daf0;
extern unsigned __int64 DAT_14656daf8;
extern char DAT_142e73c60[];
extern char DAT_142e73c80[];
void* getVtableBSBehaviorGraphSwapGenerator_f();
void finishLoadedObjectBSBehaviorGraphSwapGenerator_f();
void cleanupLoadedObjectBSBehaviorGraphSwapGenerator_f();

void init_BSBehaviorGraphSwapGeneratorTypeInfo()
{
	void* pResult = getVtableBSBehaviorGraphSwapGenerator_f();
	BSBehaviorGraphSwapGeneratorTypeInfo_f = DAT_142e73c60;
	DAT_14656dad8 = DAT_142e73c80;
	DAT_14656dae0 = finishLoadedObjectBSBehaviorGraphSwapGenerator_f;
	DAT_14656dae8 = cleanupLoadedObjectBSBehaviorGraphSwapGenerator_f;
	DAT_14656daf0 = pResult;
	DAT_14656daf8 = 0xa0;
}
}   // namespace f4m_142b06290
