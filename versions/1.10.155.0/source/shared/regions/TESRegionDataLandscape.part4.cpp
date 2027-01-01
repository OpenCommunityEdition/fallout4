#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"

// @f4 0x14028cc60
// TESRegionDataLandscape::TESRegionDataLandscape   tesregiondatalandscape.cpp:28
namespace f4m_14028cc70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern __declspec(thread) int etMemContextS;
extern int DAT_1438cce00;
extern unsigned char DAT_142c6a148[];
extern unsigned char DAT_1438cc980[];
Object2* TESTexture_ctor(void*);
void* TESRegionData_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_op_shift_left(void*, const char*);

void* TESRegionDataLandscape_ctor(Object* apArg1)
{
    TESRegionData_ctor(apArg1);
    apArg1->m0 = DAT_142c6a148;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x10, 0, 0);
    Object2* value6;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)TESTexture_ctor(result3);
        value6 = result4;
    }
    else
    {
        value6 = 0;
    }
    apArg1->m10 = value6;
    int value7 = etMemContextS;
    etMemContextS = 0x62;
    BSFixedString_op_shift_left(&value6->m8, "Trees\\CanopyShadow.dds");
    etMemContextS = value7;
    return apArg1;
}
}   // namespace f4m_14028cc70

// @f4 0x14028cfc0
// TESRegionDataLandscape::SetCanopyShadowTexture   tesregiondatalandscape.cpp:110
namespace f4m_14028cfd0 {
// Stand-in owner for the RTTI class of virtual slot 10 (Q5 flagged until include/ has it).
class TESRegionDataLandscape_14028cfd0 {
public:
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    char* unk10;    // +0x10

    bool TESRegionDataLandscape_SetCanopyShadowTexture(const char** arg);
};

extern "C" int BSFixedString_QLength(char*);
extern "C" const char* BSFixedString_QString(char*);
extern "C" void BSFixedString_op_shift_left(char*, const char*);

extern "C" __declspec(thread) int etMemContextS;

bool TESRegionDataLandscape_14028cfd0::TESRegionDataLandscape_SetCanopyShadowTexture(const char** arg)
{
    if (!this->unk10
        || (BSFixedString_QLength(this->unk10 + 8)
            && _stricmp(BSFixedString_QString(this->unk10 + 8), *arg ? *arg : "") == 0))
        return false;

    const char* name = *arg ? *arg : "";
    char* lock = this->unk10;
    int saved = etMemContextS;
    etMemContextS = 0x62;
    BSFixedString_op_shift_left(lock + 8, name);
    etMemContextS = saved;
    return true;
}
}   // namespace f4m_14028cfd0

// @f4 0x14028d090
// TESRegionDataLandscape::Copy   tesregiondatalandscape.cpp:123
namespace f4m_14028d0a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void TESRegionDataLandscape_ctor_2(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void TESRegionDataLandscape_Copy(void* object)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 24, 0, 0);
    if (result != 0) {
        TESRegionDataLandscape_ctor_2(result, object);
    }
}
}   // namespace f4m_14028d0a0
