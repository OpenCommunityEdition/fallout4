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

// @f4 0x141de63d0
// hkbScriptCondition::~hkbScriptCondition
namespace f4m_141de63e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

void* hkbScriptCondition_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de63e0

// @f4 0x141de6410
// hkbScriptCondition::operator delete   hkbscriptcondition.h:22
namespace f4m_141de6420 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbScriptCondition_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de6420

// @f4 0x141de64d0
// hkbScriptCondition::requiresLua   hkbscriptcondition.h:35
namespace f4m_141de64e0 {
// Constant affirmative answer for the interior-cell world location query.
bool hkbScriptCondition_requiresLua()
{
    return true;
}
}   // namespace f4m_141de64e0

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
