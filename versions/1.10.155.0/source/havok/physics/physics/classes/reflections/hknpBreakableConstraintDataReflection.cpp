#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03cc0
// finishLoadedObjecthknpBreakableConstraintData   hknpbreakableconstraintdatareflection.cpp:67
namespace f4m_141e03cd0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpBreakableConstraintData_ctor(void* apThis);

void finishLoadedObjecthknpBreakableConstraintData_f(void* apThis)
{
	if (apThis)
		hknpBreakableConstraintData_ctor(apThis);
}
}   // namespace f4m_141e03cd0

// @f4 0x141e03ce0
// cleanupLoadedObjecthknpBreakableConstraintData   hknpbreakableconstraintdatareflection.cpp:73
namespace f4m_141e03cf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpBreakableConstraintData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03cf0

// @f4 0x141e03cf0
// getVtablehknpBreakableConstraintData   hknpbreakableconstraintdatareflection.cpp:77
namespace f4m_141e03d00 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpBreakableConstraintData_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpBreakableConstraintData_f()
{
    Result result;
    hknpBreakableConstraintData_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e03d00

// @f4 0x142b0f8f0
// `dynamic initializer for 'hknpBreakableConstraintDataClass''   hknpbreakableconstraintdatareflection.cpp:57
namespace f4m_142b0f900 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpBreakableConstraintData_Members[];
extern unsigned char hkpWrappedConstraintDataClass[];
extern unsigned char hknpBreakableConstraintDataClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpBreakableConstraintDataClass()
{
    hkClass_ctor(hknpBreakableConstraintDataClass_f, "hknpBreakableConstraintData", hkpWrappedConstraintDataClass, 40,
                  0, 0, 0, 0, hknpBreakableConstraintData_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f900

// @f4 0x142b0f960
// `dynamic initializer for 'hknpBreakableConstraintDataTypeInfo''   hknpbreakableconstraintdatareflection.cpp:99
namespace f4m_142b0f970 {
extern uint64_t DAT_146573e28;
extern const char* hknpBreakableConstraintDataTypeInfo_f;
extern void* DAT_146573e20;
extern const char* DAT_146573e08;
extern void (*DAT_146573e10)();
extern void (*DAT_146573e18)();

void* getVtablehknpBreakableConstraintData_f();
void finishLoadedObjecthknpBreakableConstraintData_2();
void cleanupLoadedObjecthknpBreakableConstraintData_2();

// Fills a global class descriptor record.
void init_hknpBreakableConstraintDataTypeInfo()
{
    void* parent = getVtablehknpBreakableConstraintData_f();
    DAT_146573e28 = 0x28;
    hknpBreakableConstraintDataTypeInfo_f = "hknpBreakableConstraintData";
    DAT_146573e08 = "!hknpBreakableConstraintData";
    DAT_146573e10 = finishLoadedObjecthknpBreakableConstraintData_2;
    DAT_146573e18 = cleanupLoadedObjecthknpBreakableConstraintData_2;
    DAT_146573e20 = parent;
}
}   // namespace f4m_142b0f970
