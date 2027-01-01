#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0bd0
// finishLoadedObjecthkbCharacterSetup   hkbcharactersetupreflection.cpp:84
namespace f4m_141de0be0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterSetup_ctor(void* apThis);

void finishLoadedObjecthkbCharacterSetup_f(void* apThis)
{
	if (apThis)
		hkbCharacterSetup_ctor(apThis);
}
}   // namespace f4m_141de0be0

// @f4 0x141de0bf0
// cleanupLoadedObjecthkbCharacterSetup   hkbcharactersetupreflection.cpp:90
namespace f4m_141de0c00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterSetup_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0c00

// @f4 0x141de0c00
// getVtablehkbCharacterSetup   hkbcharactersetupreflection.cpp:94
namespace f4m_141de0c10 {
void hkbCharacterSetup_ctor(void* thisPtr, int flags);  // hkbCharacterSetup::hkbCharacterSetup

void* getVtablehkbCharacterSetup()  // src: PC_PDB_2019 0x141de0c10
{
    struct hkbCharacterSetupStorage
    {
        void* vtablePtr;
        char reserved[0x60];
    };

    hkbCharacterSetupStorage instance;
    hkbCharacterSetup_ctor(&instance, 0);
    return instance.vtablePtr;
}
}   // namespace f4m_141de0c10

// @f4 0x142afa430
// `dynamic initializer for 'hkbCharacterSetupClass''   hkbcharactersetupreflection.cpp:74
namespace f4m_142afa440 {
extern unsigned char hkbCharacterSetup_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbCharacterSetupClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterSetupClass()
{
    hkClass_ctor(hkbCharacterSetupClass_f, "hkbCharacterSetup", hkReferencedObjectClass_f, 104, 0, 0, 0, 0, hkbCharacterSetup_Members, 10, 0, 0, 0, 2);
}
}   // namespace f4m_142afa440

// @f4 0x142afa4a0
// `dynamic initializer for 'hkbCharacterSetupTypeInfo''   hkbcharactersetupreflection.cpp:116
namespace f4m_142afa4b0 {
extern const void* hkbCharacterSetupTypeInfo_f;
extern const void* DAT_146566088;
extern void (*DAT_146566090)();
extern void (*DAT_146566098)();
extern void* DAT_1465660a0;
extern unsigned __int64 DAT_1465660a8;
extern char DAT_142e4b100[];
extern char DAT_142e4b118[];
void* getVtablehkbCharacterSetup_f();
void finishLoadedObjecthkbCharacterSetup_f();
void cleanupLoadedObjecthkbCharacterSetup_f();

void init_hkbCharacterSetupTypeInfo()
{
	void* pResult = getVtablehkbCharacterSetup_f();
	hkbCharacterSetupTypeInfo_f = DAT_142e4b100;
	DAT_146566088 = DAT_142e4b118;
	DAT_146566090 = finishLoadedObjecthkbCharacterSetup_f;
	DAT_146566098 = cleanupLoadedObjecthkbCharacterSetup_f;
	DAT_1465660a0 = pResult;
	DAT_1465660a8 = 0x68;
}
}   // namespace f4m_142afa4b0
