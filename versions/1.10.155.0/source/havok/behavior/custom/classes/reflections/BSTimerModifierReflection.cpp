#include "f4_common.h"


// @f4 0x141df2b90
// finishLoadedObjectBSTimerModifier   bstimermodifierreflection.cpp:129
namespace f4m_141df2ba0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSTimerModifier_ctor(void* apThis);

void finishLoadedObjectBSTimerModifier_f(void* apThis)
{
	if (apThis)
		BSTimerModifier_ctor(apThis);
}
}   // namespace f4m_141df2ba0

// @f4 0x141df2bb0
// cleanupLoadedObjectBSTimerModifier   bstimermodifierreflection.cpp:135
namespace f4m_141df2bc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSTimerModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2bc0

// @f4 0x141df2bc0
// getVtableBSTimerModifier   bstimermodifierreflection.cpp:139
namespace f4m_141df2bd0 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class BSTimerModifier {
public:
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    BSTimerModifier(hkFinishLoadedObjectFlag flag) throw();
    char pad[0x80];
};

// src: PC_PDB_2019 0x141df2bd0
const void* getVtableBSTimerModifier() {
    union {
        void* ptr;
        char buf[sizeof(BSTimerModifier)];
    } u;
    new (u.buf) BSTimerModifier(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace f4m_141df2bd0

// @f4 0x142b08e50
// `dynamic initializer for 'BSTimerModifierClass''   bstimermodifierreflection.cpp:119
namespace f4m_142b08e60 {
extern unsigned char BSTimerModifierClass_Members[];
extern unsigned char BSTimerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSTimerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSTimerModifierClass()
{
    hkClass_ctor(BSTimerModifierClass_f, "BSTimerModifier", hkbModifierClass, 120, 0, 0, 0, 0, BSTimerModifierClass_Members, 4, BSTimerModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142b08e60

// @f4 0x142b08ec0
// `dynamic initializer for 'BSTimerModifierTypeInfo''   bstimermodifierreflection.cpp:161
namespace f4m_142b08ed0 {
extern const void* BSTimerModifierTypeInfo_f;
extern const void* DAT_14656f6d8;
extern void (*DAT_14656f6e0)();
extern void (*DAT_14656f6e8)();
extern void* DAT_14656f6f0;
extern unsigned __int64 DAT_14656f6f8;
extern char DAT_142e7ee30[];
extern char DAT_142e7ee40[];
void* getVtableBSTimerModifier_f();
void finishLoadedObjectBSTimerModifier_f();
void cleanupLoadedObjectBSTimerModifier_f();

void init_BSTimerModifierTypeInfo()
{
	void* pResult = getVtableBSTimerModifier_f();
	BSTimerModifierTypeInfo_f = DAT_142e7ee30;
	DAT_14656f6d8 = DAT_142e7ee40;
	DAT_14656f6e0 = finishLoadedObjectBSTimerModifier_f;
	DAT_14656f6e8 = cleanupLoadedObjectBSTimerModifier_f;
	DAT_14656f6f0 = pResult;
	DAT_14656f6f8 = 0x78;
}
}   // namespace f4m_142b08ed0
