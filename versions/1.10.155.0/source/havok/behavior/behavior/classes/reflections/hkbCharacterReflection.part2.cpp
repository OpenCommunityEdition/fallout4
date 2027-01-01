#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0960
// finishLoadedObjecthkbCharacter   hkbcharacterreflection.cpp:130
namespace f4m_141de0970 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacter_ctor(void* apThis);

void finishLoadedObjecthkbCharacter_f(void* apThis)
{
	if (apThis)
		hkbCharacter_ctor(apThis);
}
}   // namespace f4m_141de0970

// @f4 0x141de0980
// cleanupLoadedObjecthkbCharacter   hkbcharacterreflection.cpp:136
namespace f4m_141de0990 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacter_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0990

// @f4 0x141de0990
// getVtablehkbCharacter   hkbcharacterreflection.cpp:140
namespace f4m_141de09a0 {
// src: PC_PDB_2019 0x141de09a0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbCharacter
{
public:
    hkbCharacter(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbCharacter()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbCharacter shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de09a0

// @f4 0x142afa110
// `dynamic initializer for 'hkbCharacterClass''   hkbcharacterreflection.cpp:120
namespace f4m_142afa120 {
extern unsigned char hkbCharacter_Members[];
extern unsigned char hkbCharacterEnums[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbCharacterClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterClass()
{
    hkClass_ctor(hkbCharacterClass_f, "hkbCharacter", hkReferencedObjectClass_f, 216, 0, 0, hkbCharacterEnums, 1, hkbCharacter_Members, 25, 0, 0, 0, 4);
}
}   // namespace f4m_142afa120

// @f4 0x142afa190
// `dynamic initializer for 'hkbCharacterTypeInfo''   hkbcharacterreflection.cpp:162
namespace f4m_142afa1a0 {
// Havok type registration record.  src: Havok SDK naming (hkTypeInfo)
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int32_t finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t      size;
};

extern hkTypeInfo hkbCharacterTypeInfo_f; // hkbCharacterTypeInfo

void        finishLoadedObjecthkbCharacter_2(void* object, int32_t finishing);
void        cleanupLoadedObjecthkbCharacter_2(void* object);
const void* getVtablehkbCharacter_f(); // returns the hkbCharacter vtable

// Start-up initialiser of the type registration record for hkbCharacter.
void init_hkbCharacterTypeInfo()
{
    const void* vtable = getVtablehkbCharacter_f();
    hkbCharacterTypeInfo_f.typeName = "hkbCharacter";
    hkbCharacterTypeInfo_f.scopedName = "!hkbCharacter";
    hkbCharacterTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbCharacter_2;
    hkbCharacterTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbCharacter_2;
    hkbCharacterTypeInfo_f.vtable = vtable;
    hkbCharacterTypeInfo_f.size = 0xD8;
}
}   // namespace f4m_142afa1a0
