#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>

// @f4 0x1401e6bc0
// ActorUtils::GetBodyPart3D   tesactorutils.cpp:68
namespace f4m_1401e6bd0 {
struct Object;

struct Object
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x19d];
	unsigned __int64 u1b8;
};

unsigned __int64 TESRace_GetBodyPartData(unsigned __int64);
unsigned __int64 ActorUtils_GetBodyPart3D(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 ActorUtils_GetBodyPart3D_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	unsigned __int64 v2;
	v2 = 0;
	if (apThis->u1a == 0x2d)
	{
	unsigned __int64 v0 = apThis->u1b8;
	unsigned __int64 v1;
	v1 = 0;
	if (v0)
	{
	unsigned __int64 r0 = TESRace_GetBodyPartData(v0);
	v1 = r0;
	}
	unsigned __int64 r1 = ActorUtils_GetBodyPart3D(v1, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3));
	v2 = r1;
	}
	return v2;
}
}   // namespace f4m_1401e6bd0

// @f4 0x1401e6c20
// ActorUtils::GetWeaponBoneName   tesactorutils.cpp:86
namespace f4m_1401e6c30 {
extern uint32_t DAT_1458d4178;
extern uint8_t DAT_1458d4170[];
extern const char DAT_142c4bb83;
extern void BSFixedString_ctor(void* str, const char* text);
extern void __cdecl QEmptyString_2_destroy_empty();
extern int __cdecl atexit(void (*func)());
extern uint32_t BSFixedString_QLength(const void* str);
extern uint32_t BGSEquipIndex_DEFAULT;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESRace
{
public:
    char pad000[0x5d8];
    uint8_t* EquipSlotArray;
    char pad5e0[8];
    uint32_t EquipSlotArraySize;
};

class BSFixedString;

namespace ActorUtils
{
    const BSFixedString& GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex);
}

extern const BSFixedString FixedStrings_strWeapon;
extern const BSFixedString FixedStrings_strWeaponLeft;

// src: PC_PDB_2019 0x1401e6c30
const BSFixedString& ActorUtils::GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex)
{
    uint8_t* name;
    if (aEquipIndex.uiIndex < arRace.EquipSlotArraySize)
    {
        name = arRace.EquipSlotArray;
        uint64_t offset = aEquipIndex.uiIndex;
        name += 8;
        offset <<= 4;
        name += offset;
    }
    else
    {
        uint32_t guard = DAT_1458d4178;
        name = DAT_1458d4170;
        if (!(guard & 1))
        {
            DAT_1458d4178 = guard | 1;
            BSFixedString_ctor(name, &DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
    }
    if (BSFixedString_QLength(name))
        return *(const BSFixedString*)name;
    const BSFixedString* result;
    if (aEquipIndex.uiIndex == BGSEquipIndex_DEFAULT)
        result = &FixedStrings_strWeapon;
    else
        result = &FixedStrings_strWeaponLeft;
    return *result;
}
}   // namespace f4m_1401e6c30
