#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"

// @f4 0x1404c1ab0
// BGSStandardSoundDef::~BGSStandardSoundDef   bgsstandardsounddef.cpp:95
namespace f4m_1404c1ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x8];
    void* m40; // +0x40
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c92ae8[];
extern unsigned char DAT_142c92b58[];
extern unsigned char DAT_1438cc980[];
void BGSSoundDescriptor_dtor(Object*);
void* TESCondition_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void BGSStandardSoundDef_dtor(Object* apArg1)
{
    void* value = apArg1->m40;
    apArg1->m0 = DAT_142c92b58;
    if (0 != value)
    {
        TESCondition_dtor(value);
        if (2 != DAT_1438cce00)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    apArg1->m40 = 0;
    apArg1->m30 = DAT_142c92ae8;
    if ((&apArg1->m18)[0])
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m18);
        apArg1->m28 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m28);
    BSTArrayHeapAllocator_dtor(&apArg1->m18);
    BGSSoundDescriptor_dtor(apArg1);
}
}   // namespace f4m_1404c1ac0

// @f4 0x1404c1b60
// BGSStandardSoundDef::InitItem   bgsstandardsounddef.cpp:104
namespace f4m_1404c1b70 {
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d14b0[];
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern uint64_t TESForm_GetFile(uint64_t, uint32_t);
extern void TESForm_AddCompileIndex(uint64_t, uint64_t);
extern void BGSSoundDescriptor_InitItem(void);
extern void TESCondition_InitItem(uint64_t, uint64_t);

void BGSStandardSoundDef_InitItem(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  int buffer8 [2];

  BGSSoundDescriptor_InitItem();
  buffer8[0] = 0;
  if (((*(int64_t *)(argument1 + 0x48) != 0) &&
      (buffer8[0] = *(int *)(argument1 + 0x48), buffer8[0] != 0)) && (argument2 != 0)) {
    value1 = TESForm_GetFile((uint64_t)(argument2), (uint32_t)(0xffffffff));
    TESForm_AddCompileIndex((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = TESForm_GetFormByNumericID((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d14b0), (int)(0));
    *(uint64_t *)(argument1 + 0x48) = value1;
  }
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    TESCondition_InitItem((uint64_t)(*(int64_t *)(argument1 + 0x40)), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1404c1b70

// @f4 0x1404c1ef0
// BGSStandardSoundDef::GetTypeS   bgsstandardsounddef.cpp:75
namespace f4m_1404c1f00 {
extern int DAT_1459d9c30;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSStandardSoundDef_GetTypeS()
{
    if (DAT_1459d9c30 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    return DAT_1459d9c30;
}
}   // namespace f4m_1404c1f00

// @f4 0x1404c1f80
// BGSStandardSoundDef::DoGetMaxAudibleDistance   bgsstandardsounddef.cpp:318
namespace f4m_1404c1f90 {
extern float DAT_142c48d68;

struct VirtualObject
{
    virtual void unknown000();
    virtual float unknown008();
};

struct Inner
{
    uint8_t unknown000[0x28];
    VirtualObject* unknown028;
    uint8_t unknown030[0x10];
    uint8_t unknown040;
};

struct Outer
{
    uint8_t unknown000[0x48];
    Inner* unknown048;
};

float BGSStandardSoundDef_DoGetMaxAudibleDistance(Outer* outer)
{
    Inner* inner = outer->unknown048;
    float result = DAT_142c48d68;
    if (inner != NULL && (inner->unknown040 & 1) != 0)
    {
        VirtualObject* object = inner->unknown028;
        if (object != NULL)
            result = object->unknown008();
    }
    return result;
}
}   // namespace f4m_1404c1f90

// @f4 0x1404c1fd0
// BGSStandardSoundDef::DoGetType   bgsstandardsounddef.cpp:286
namespace f4m_1404c1fe0 {
extern int DAT_1459d9c30;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSStandardSoundDef_DoGetType()
{
    if (DAT_1459d9c30 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    return DAT_1459d9c30;
}
}   // namespace f4m_1404c1fe0

// @f4 0x1404c2010
// BGSStandardSoundDef::DoAudibilityTest   bgsstandardsounddef.cpp:294
namespace f4m_1404c2020 {
struct SoundSub_1404c2020 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool v7();
};

struct SoundRef_1404c2020 {
    char pad[0x20];
    SoundSub_1404c2020 sub;
};

extern void* pPlayer;
bool TESCondition_IsTrue(void* self, void* a, void* b);

class BGSStandardSoundDef {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool BGSStandardSoundDef_DoAudibilityTest();
    char pad[0x40 - 8];
    void* ref40;
    SoundRef_1404c2020* ref48;
};

bool BGSStandardSoundDef::BGSStandardSoundDef_DoAudibilityTest()
{
    if (ref48 && ref48->sub.v7()) {
        if (ref40 && !TESCondition_IsTrue(ref40, pPlayer, pPlayer))
            return false;
        return true;
    }
    return false;
}
}   // namespace f4m_1404c2020

// @f4 0x1429d0a00
// `anonymous namespace'::`dynamic initializer for 'registerBGSSoundDescriptorStandard''   bgsstandardsounddef.cpp:35
namespace f4m_1429d0a10 {
extern uint32_t DAT_1459d9c30;
extern void* DAT_1459d9c58;
extern char DAT_142c92bd8;
extern char DAT_142c92bf8;
extern char destroy_registerBGSSoundDescriptorStandard;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash(Registry* registry);
int atexit_f(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSSoundDescriptorStandard() {
    if (DAT_1459d9c30 == 0) {
        BSCRC32_GenerateCRC(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9c30;
        DAT_1459d9c58 = &DAT_142c92bd8;
        void* factory = &DAT_1459d9c58;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash(registry);
        }
    }
    DAT_1459d9c58 = &DAT_142c92bf8;
    return atexit_f(&destroy_registerBGSSoundDescriptorStandard);
}
}   // namespace f4m_1429d0a10

// @f4 0x142b6c070
// `anonymous namespace'::`dynamic atexit destructor for 'registerBGSSoundDescriptorStandard''
namespace f4m_142b6c080 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c6c318;
extern void* DAT_1459d9c58;

void destroy_registerBGSSoundDescriptorStandard_2()
{
    DAT_1459d9c58 = &DAT_142c6c318;
}
}   // namespace f4m_142b6c080
