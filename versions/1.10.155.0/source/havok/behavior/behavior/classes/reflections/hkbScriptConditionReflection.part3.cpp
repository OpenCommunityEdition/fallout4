#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6330
// finishLoadedObjecthkbScriptCondition   hkbscriptconditionreflection.cpp:79
namespace f4m_141de6340 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e5aaa8[];

void finishLoadedObjecthkbScriptCondition_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e5aaa8);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141de6340

// @f4 0x141de6360
// cleanupLoadedObjecthkbScriptCondition   hkbscriptconditionreflection.cpp:85
namespace f4m_141de6370 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbScriptCondition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de6370

// @f4 0x141de6370
// getVtablehkbScriptCondition   hkbscriptconditionreflection.cpp:89
namespace f4m_141de6380 {
// src: PC_PDB_2019 0x141de6380

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbScriptCondition
{
public:
    hkbScriptCondition(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x8];
    hkStringPtr m_name;

};

const void* getVtablehkbScriptCondition()
{
    hkbScriptCondition u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de6380

// @f4 0x141de63a0
// hkbScriptCondition::hkbScriptCondition   hkbscriptcondition.h:45
namespace f4m_141de63b0 {
// src: PC_PDB_2019 0x141de63b0
// hkbScriptCondition constructor: installs the vtable and starts the string member empty.

class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class __declspec(align(16)) hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbScriptCondition
{
public:
	hkbScriptCondition(hkFinishLoadedObjectFlag flag);

	virtual ~hkbScriptCondition();

	hkStringPtr m_string;   // 0x10
};

hkbScriptCondition::hkbScriptCondition(hkFinishLoadedObjectFlag flag)
	: m_string(flag)
{
}
}   // namespace f4m_141de63b0

// @f4 0x142afecb0
// `dynamic initializer for 'hkbScriptConditionClass''   hkbscriptconditionreflection.cpp:69
namespace f4m_142afecc0 {
extern unsigned char hkbScriptConditionClass_Members[];
extern unsigned char hkbConditionClass[];
extern unsigned char hkbScriptConditionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbScriptConditionClass()
{
    hkClass_ctor(hkbScriptConditionClass_f, "hkbScriptCondition", hkbConditionClass, 24, 0, 0, 0, 0, hkbScriptConditionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afecc0

// @f4 0x142afed20
// `dynamic initializer for 'hkbScriptConditionTypeInfo''   hkbscriptconditionreflection.cpp:111
namespace f4m_142afed30 {
extern const char* hkbScriptConditionTypeInfo_f;
extern const char* DAT_146568d38;
extern void* DAT_146568d40;
extern void* DAT_146568d48;
extern void* DAT_146568d50;
extern unsigned __int64 DAT_146568d58;
void* getVtablehkbScriptCondition_f();
void finishLoadedObjecthkbScriptCondition_f(void* apObject);
void cleanupLoadedObjecthkbScriptCondition_f(void* apObject);

void init_hkbScriptConditionTypeInfo()
{
	void* pType = getVtablehkbScriptCondition_f();
	hkbScriptConditionTypeInfo_f = "hkbScriptCondition";
	DAT_146568d38 = "!hkbScriptCondition";
	DAT_146568d40 = finishLoadedObjecthkbScriptCondition_f;
	DAT_146568d48 = cleanupLoadedObjecthkbScriptCondition_f;
	DAT_146568d50 = pType;
	DAT_146568d58 = 0x18;
}
}   // namespace f4m_142afed30
