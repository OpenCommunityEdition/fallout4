#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <windows.h>
#include <cstdint>

// @f4 0x140779ce0
// PathingLockData::PathingLockData   pathinglockdata.cpp:38
namespace f4m_140779cf0 {
uint8_t* InitializeFields0And8And10And18And20(uint8_t* fields) throw();

struct RefHolder_140779cf0
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

struct Found_140779cf0
{
    uint8_t pad[0x20];
    RefHolder_140779cf0 holder;     // 0x20
};

struct Temp_FUN_14030afc0
{
    ~Temp_FUN_14030afc0() throw();
    uint8_t data[0x30];
};

Temp_FUN_14030afc0* ActorLockData_ctor_2(Temp_FUN_14030afc0* self, Found_140779cf0* found) throw();
void ActorLockData_op_assign(void* dest, Temp_FUN_14030afc0* src) throw();
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* id, Found_140779cf0** out) throw();

struct Head_140779cf0
{
    Head_140779cf0() throw() : field08(0) {}
    uint32_t field08;               // 0x08
};

class PathingLockData : public Head_140779cf0
{
public:
    PathingLockData(const uint32_t* id, bool locked) throw();
    virtual void Dummy0();

    uint32_t pad0c;
    uint32_t field10;               // 0x10
    uint32_t pad14;
    uint8_t fields18[0x28];         // 0x18
    bool locked;                    // 0x40
};

PathingLockData::PathingLockData(const uint32_t* id, bool lockedFlag) throw() : field10(*id)
{
    InitializeFields0And8And10And18And20(fields18);
    locked = lockedFlag;
    Found_140779cf0* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(id, &found);
    Found_140779cf0* f = found;
    if (f)
    {
        {
            Temp_FUN_14030afc0 tmp;
            ActorLockData_op_assign(fields18, ActorLockData_ctor_2(&tmp, f));
        }
        RefHolder_140779cf0* h = &f->holder;
        if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
            h->Destroy();
    }
}
}   // namespace f4m_140779cf0

// @f4 0x140779de0
// PathingLockData::GetType   pathinglockdata.cpp:62
namespace f4m_140779df0 {
void BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* a, void* b);

// Reasoned: the id registered for "PathingLockData".
uint32_t PathingLockData_GetType(void* unused)
{
    uint32_t id;
    BSCRC32_GenerateCRC(&id, "PathingLockData", NULL, NULL);
    return id;
}
}   // namespace f4m_140779df0

// @f4 0x140779e10
// PathingLockData::GetClassType   pathinglockdata.cpp:53
namespace f4m_140779e20 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142cffe38[];

uint32_t PathingLockData_GetClassType()
{
    uint32_t outputValue1;
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(DAT_142cffe38), 0, 0);
    const uint32_t value2 = outputValue1;
    return value2;
}
}   // namespace f4m_140779e20

// @f4 0x140779e40
// PathingLockData::Copy   pathinglockdata.cpp:69
namespace f4m_140779e50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142cffd78[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);
void ActorLockData_ctor(void*);
void ActorLockData_op_assign(void*, void*);

struct Source {
    uint8_t pad0[0x10];
    uint32_t value;
};

void* PathingLockData_Copy(Source* src)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    uint8_t* mem = (uint8_t*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
    uint8_t* obj;
    if (mem)
    {
        *(uint32_t*)(mem + 8) = 0;
        ((void**)mem)[0] = (void*)DAT_142cffd78;
        *(uint32_t*)(mem + 0x10) = 0;
        ActorLockData_ctor(mem + 0x18);
        mem[0x40] = 1;
        obj = mem;
    }
    else
    {
        obj = nullptr;
    }
    *(uint32_t*)(obj + 0x10) = src->value;
    ActorLockData_op_assign(obj + 0x18, (uint8_t*)src + 0x18);
    return obj;
}
}   // namespace f4m_140779e50

// @f4 0x14077a1f0
// PathingLockData::Read   pathinglockdata.cpp:170
namespace f4m_14077a200 {
extern uint32_t BSUntypedPointerHandle_hNull;

struct Handle_14077a200
{
    uint32_t value;                     
};

struct Object_14077a200
{
    uint64_t unk00;                     
};

struct Record_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint16_t unk18;                     
    uint8_t formType;                   
};

struct Block_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
};

struct Stream_14077a200
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(bool& value);
    virtual void unk58();
    virtual void unk60(uint32_t& value);
};

struct Part_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint32_t hActor;                    
    uint32_t unk14;                     
    Block_14077a200 LockData;   
    bool bRespectMinUse;                

// src: PC_PDB_2019 0x14077a200
    void PathingLockData_Read(Stream_14077a200* arStream);
};

Record_14077a200* TESForm_GetFormByNumericID(uint32_t id);
Handle_14077a200* Actor_GetActorHandle(Object_14077a200* actor, Handle_14077a200* handle);
Block_14077a200* ActorLockData_ctor(Block_14077a200* p);
void ActorLockData_op_assign(void* dest, const void* src);
void ActorLockData_dtor(void* p);

void Part_14077a200::PathingLockData_Read(Stream_14077a200* arStream)
{
    hActor = BSUntypedPointerHandle_hNull;
    ((Part_14077a200*)this)[0].bRespectMinUse = true;

    bool bhasActor = false;
    arStream->unk50(bhasActor);
    if (bhasActor)
    {
        uint32_t uiactorID = 0;
        arStream->unk60(uiactorID);

        Record_14077a200* form = TESForm_GetFormByNumericID(uiactorID);
        if (form != 0)
        {
            Object_14077a200* actor = (form->formType == 0x41) ? (Object_14077a200*)form : 0;
            if (actor != 0)
            {
                Handle_14077a200 handle;
                hActor = Actor_GetActorHandle(actor, &handle)->value;

                Block_14077a200 lockData;
                Block_14077a200* lockDataPtr = ActorLockData_ctor(&lockData);
                ActorLockData_op_assign(&LockData, lockDataPtr);
                ActorLockData_dtor(&lockData);
            }
        }
        arStream->unk50(bRespectMinUse);
    }
}
}   // namespace f4m_14077a200

// @f4 0x14077ae20
// BSTDerivedCreator<PathingLockData,BSPathingLockData>::Create   bstcreatefactory.h:110
namespace f4m_14077ae30 {
struct MemoryManager;
struct PathingLockStorage;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void ActorLockData_ctor(PathingLockStorage* storage) throw();

struct PathingLockStorage
{
    void* entries;
    uint64_t capacity;
    void* pendingEntries;
    uint64_t pendingCapacity;
    uint32_t count;

    PathingLockStorage() throw() { ActorLockData_ctor(this); }
};

struct RefCountedPathingData
{
    virtual void DeleteThis();
    uint32_t referenceCount;

    RefCountedPathingData() throw() : referenceCount(0) {}
};

struct PathingLockData : RefCountedPathingData
{
    virtual void DeleteThis();
    uint32_t ownerThread;
    PathingLockStorage storage;
    bool enabled;

    PathingLockData() throw() : ownerThread(0), enabled(true) {}
};

PathingLockData* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(PathingLockData), 0, false);
    return new (memory) PathingLockData;
}
}   // namespace f4m_14077ae30

// @f4 0x142a65920
// `dynamic initializer for 'registerPathingLockData''   pathinglockdata.cpp:25
namespace f4m_142a65930 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

extern unsigned char DAT_142cffe00[];
extern unsigned char DAT_142cffe20[];
extern void* registerPathingLockData_f;
unsigned char BSTScatterTableKernel_SetAt(Object2*, void*, int, void*, void*, void*);
Object* BSTSingletonImplicit_QInstance();
void* BSTScatterTableBase_Rehash(Object2*);
void* BSCRC32_GenerateCRC(void*, const char*, int, int);
void* BSCRC32_GenerateCRC_2(void*, int, int);
void atexit_f(void (*)());
void destroy_registerPathingLockData();

void init_registerPathingLockData()
{
    {
        int tmp;
        int tmp2;
        void* tmp3;
        int tmp4;
        BSCRC32_GenerateCRC(&tmp, "PathingLockData", 0, 0);
        tmp2 = tmp;
        registerPathingLockData_f = DAT_142cffe00;
        tmp3 = &registerPathingLockData_f;
        Object* result2 = (Object*)BSTSingletonImplicit_QInstance();
        Object2* __restrict sub = (Object2*)&result2->m8;
        BSCRC32_GenerateCRC_2(&tmp4, tmp2, 0);
        int value5 = tmp4;
        unsigned char result4 = BSTScatterTableKernel_SetAt(sub, (&sub->m618)[0], tmp4, &tmp2, &tmp3, &tmp);
        if (result4 == 0)
        {
            unsigned char result6;
            do
            {
                BSTScatterTableBase_Rehash(sub);
                result6 = BSTScatterTableKernel_SetAt(sub, sub->m618, value5, &tmp2, &tmp3, &tmp);
            } while (result6 == 0);
        }
    }
    registerPathingLockData_f = DAT_142cffe20;
    atexit_f(destroy_registerPathingLockData);
}
}   // namespace f4m_142a65930

// @f4 0x142bbe210
// `dynamic atexit destructor for 'registerPathingLockData''
namespace f4m_142bbe220 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cffdc0;
extern void* registerPathingLockData_f;

void destroy_registerPathingLockData()
{
    registerPathingLockData_f = &DAT_142cffdc0;
}
}   // namespace f4m_142bbe220
