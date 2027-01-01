#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x1402c9b10
// BGSAudioEffectChain::BGSAudioEffectChain   bgsaudioeffectchain.cpp:27
namespace f4m_1402c9b20 {
// The class's three vtables and the second base's vtable.  src: RTTI
// ??_7BGSAudioEffectChain@@6B@ / ??_7BGSAudioEffectChain@@6BBSIAudioEffectChain@@@
extern "C" char DAT_142c6beb8[];
extern "C" char DAT_142c6c110[];

// Finishes the base form setup.  src: traced callee
extern "C" void TESForm_ctor(void* object);
// Constructs the heap-allocator part of the array member.  src: traced callee
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
// Constructs the count part of the array member.  src: traced callee
extern "C" void BSTArrayBase_ctor(void* base);
// Finishes the form setup.  src: traced callee
extern "C" void TESForm_InitializeData(void* object);

// The audio-effect-chain base installed at +0x20.  src: RTTI
class BSIAudioEffectChain
{
public:
    virtual void Slot00();
};

// The form base.  Its constructor is the out-of-line initialiser at 0x140151e30;
// novtable keeps that initialiser as the only writer of the base vtable (the
// function below is not the real base constructor).
// src: reasoned name
class __declspec(novtable) TESForm
{
public:
    TESForm() { TESForm_ctor(this); }
    virtual void Slot00();

    uint8_t m_auGap08[0x12]; // 0x08
    uint8_t m_byte1a;        // 0x1a
    uint8_t m_auGap1b[0x05]; // 0x1b
};

// The heap-allocated array member at +0x28.  src: reasoned name
struct EffectArray
{
    void* m_pData;        // 0x00
    uint32_t m_uCapacity; // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint32_t m_uSize;     // 0x10

    EffectArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&m_uSize);
    }
};

// The audio effect chain form.  src: RTTI
class BGSAudioEffectChain : public TESForm, public BSIAudioEffectChain
{
public:
    BGSAudioEffectChain();
    virtual void Slot00();
    EffectArray m_kArray;  // 0x28
};

// src: reasoned name — constructs the audio effect chain form.
BGSAudioEffectChain::BGSAudioEffectChain()
{
    m_byte1a = 0x95;
    TESForm_InitializeData(this);
}
}   // namespace f4m_1402c9b20

// @f4 0x1402c9bf0
// BGSAudioEffectChain::QEffectCount   bgsaudioeffectchain.cpp:40
namespace f4m_1402c9c00 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402c9c00 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int BGSAudioEffectChain_QEffectCount(Owner_1402c9c00* p) { return p->value; }
}   // namespace f4m_1402c9c00

// @f4 0x1402c9c00
// BGSAudioEffectChain::GetDebugID   bgsaudioeffectchain.cpp:127
namespace f4m_1402c9c10 {
struct VirtualTable_1402c9c10 {
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    void* unk28;   
    void* unk30;   
    void* unk38;   
    void* unk40;   
    void* unk48;   
    void* unk50;   
    void* unk58;   
    void* unk60;   
    void* unk68;   
    void* unk70;   
    void* unk78;   
    void* unk80;   
    void* unk88;   
    void* unk90;   
    void* unk98;   
    void* unkA0;   
    void* unkA8;   
    void* unkB0;   
    void* unkB8;   
    void* unkC0;   
    void* unkC8;   
    void* unkD0;   
    void* unkD8;   
    void* unkE0;   
    void* unkE8;   
    void* unkF0;   
    void* unkF8;   
    void* unk100;  
    void* unk108;  
    void* unk110;  
    void* unk118;  
    void* unk120;  
    void* unk128;  
    void* unk130;  
    void* unk138;  
    void* unk140;  
    void* unk148;  
    void* unk150;  
    void* unk158;  
    void* unk160;  
    void* unk168;  
    void* unk170;  
    void* unk178;  
    void* unk180;  
    void* unk188;  
    void* unk190;  
    void* unk198;  
    void* unk1A0;  
    void* unk1A8;  
    void* unk1B0;  
    void* unk1B8;  
    void* unk1C0;  
    void* unk1C8;  
    void* unk1D0;  
};

struct VirtualObject_1402c9c10 {
    VirtualTable_1402c9c10* vtable;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
};

void BGSAudioEffectChain_GetDebugID(VirtualObject_1402c9c10* self)
{
    VirtualObject_1402c9c10* base = reinterpret_cast<VirtualObject_1402c9c10*>(reinterpret_cast<char*>(self) - 0x20);
    typedef void (*VirtualMethod)(VirtualObject_1402c9c10*);
    reinterpret_cast<VirtualMethod>(base->vtable->unk1D0)(base);
}
}   // namespace f4m_1402c9c10

// @f4 0x1402c9c20
// BGSAudioEffectChain::ClearData   bgsaudioeffectchain.cpp:52
namespace f4m_1402c9c30 {
// addr: 0x1402c9c30
// src: public symbol name, PC_PDB_2019 0x1402c9c30

struct BSIAudioEffectParameters_1402c9c30;

void BSCRC32_GenerateCRC(unsigned int& arHash, unsigned int auiKey, unsigned int auiSeed);

struct IBSTCreator_1402c9c30 {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Destroy(const BSIAudioEffectParameters_1402c9c30* apEffect) const = 0;
};

struct BSIAudioEffectParameters_1402c9c30 {
    virtual void Unk00();
    virtual unsigned int GetKey() const = 0;
};

struct FactoryEntry_1402c9c30 {
    unsigned int Key;
    unsigned int pad;
    const IBSTCreator_1402c9c30* Value;
    FactoryEntry_1402c9c30* Next;
};

class BSTFactoryManager_1402c9c30 {
public:
    __forceinline const FactoryEntry_1402c9c30* FindEntry(unsigned int auiKey, unsigned int& auiHash) const
    {
        BSCRC32_GenerateCRC(auiHash, auiKey, 0);
        const FactoryEntry_1402c9c30* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[auiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->Next)
                {
                    do
                    {
                        if (pEntry->Key == auiKey)
                            return pEntry;
                        pEntry = pEntry->Next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;
    unsigned int m_uiUnk08;
    unsigned int m_uiCapacity;
    void* m_pUnk10;
    FactoryEntry_1402c9c30* m_pSentinel;
    char m_Entries[0xc0];
    FactoryEntry_1402c9c30* m_pTable;
};

BSTFactoryManager_1402c9c30& BSTSingletonImplicit_QInstance();
void BSTArrayHeapAllocator_Deallocate(void* apArray);

struct EffectArray_1402c9c30 {
    __forceinline const BSIAudioEffectParameters_1402c9c30** Items() { return (const BSIAudioEffectParameters_1402c9c30**)m_pData; }
    void* m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPad;
    unsigned int m_uiSize;
};

struct EffectIter_1402c9c30 {
    const BSIAudioEffectParameters_1402c9c30** p;
    __forceinline const BSIAudioEffectParameters_1402c9c30* operator*() const { return *p; }
    __forceinline void operator++() { ++p; }
    __forceinline bool operator!=(const EffectIter_1402c9c30& a) const { return p != a.p; }
};

struct BGSAudioEffectChain_1402c9c30 {
    void BGSAudioEffectChain_ClearData();
    void* m_pVftable;
    char m_Pad[0x20];
    EffectArray_1402c9c30 m_Effects;
};

void BGSAudioEffectChain_1402c9c30::BGSAudioEffectChain_ClearData()
{
    EffectArray_1402c9c30* pEffectA = &m_Effects;
    unsigned int uiSize = pEffectA->m_uiSize;

    const BSIAudioEffectParameters_1402c9c30** pBuffer = (uiSize == 0) ? (const BSIAudioEffectParameters_1402c9c30**)nullptr : pEffectA->Items();

    const BSIAudioEffectParameters_1402c9c30** pEnd;
    if (uiSize == 0)
    {
        pEnd = nullptr;
    }
    else
    {
        pEnd = (const BSIAudioEffectParameters_1402c9c30**)((char*)pEffectA->m_pData + uiSize * sizeof(void*));
    }

    EffectIter_1402c9c30 it = { pBuffer };
    EffectIter_1402c9c30 itEnd = { pEnd };
    for (; it != itEnd; ++it)
    {
        const BSIAudioEffectParameters_1402c9c30* pEffect = *it;
        unsigned int uiKey = pEffect->GetKey();
        unsigned int uiHash;
        const FactoryEntry_1402c9c30* pEntry = BSTSingletonImplicit_QInstance().FindEntry(uiKey, uiHash);
        if (pEntry)
        {
            const IBSTCreator_1402c9c30* pCreator = pEntry->Value;
            if (pCreator)
                pCreator->Destroy(pEffect);
        }
    }

    if (pEffectA->m_pData)
    {
        BSTArrayHeapAllocator_Deallocate(pEffectA);
        pEffectA->m_uiSize = 0;
    }
}
}   // namespace f4m_1402c9c30

// @f4 0x1402ca190
// BGSAudioEffectChain::ForEachEffectImpl   bgsaudioeffectchain.cpp:46
namespace f4m_1402ca1a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTArray_ForEach(void*);

void BGSAudioEffectChain_ForEachEffectImpl(Object* apArg1)
{
    BSTArray_ForEach(&apArg1->m8);
}
}   // namespace f4m_1402ca1a0

// @f4 0x1402ca1a0
// <lambda_9ca40b5cf082949fca1fe4ce76529231>::operator()   bgsaudioeffectchain.cpp:54
namespace f4m_1402ca1b0 {
// Effect parameter interface: every effect is identified by a hash key. // src: PDB 1.10.155
struct BSIAudioEffectParameters {
    virtual void dtr();
    virtual unsigned int GetKey() const;
    virtual const void* GetName() const;
};

// Factory creator of one parameter type. // src: PDB 1.10.155
struct IBSTCreator {
    virtual void dtr();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(const BSIAudioEffectParameters* apParams) const;
};

// One chained hash slot: key, its creator and the continuation of the chain. // src: PDB 1.10.155
struct BSTScatterTableEntry {
    unsigned int Key;
    const IBSTCreator* Value;
    BSTScatterTableEntry* pNext;
};

// Static scatter table over the creators, sized for three entries.
// src: PDB 1.10.155 BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit>
struct BSTFactoryManager {
    unsigned char gap0[0xc]; // empty traits and hash policy bases, size field alignment
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    unsigned char gap20[0xc0]; // static entry buffer of the allocator
    BSTScatterTableEntry* pTable;
};

// Factory manager singleton. // src: PDB 1.10.155 BSTSingletonImplicit::QInstance
BSTFactoryManager* __fastcall BSTSingletonImplicit_QInstance();

// 32-bit CRC of the key into a slot index hash. // src: PDB 1.10.155 BSCRC32::GenerateCRC
void __fastcall BSCRC32_GenerateCRC(unsigned int* puiHash, unsigned int uiKey, unsigned int uiCRC);

// Clears one effect: the creator registered under the effect's key is dropped.
// src: PDB 1.10.155 BGSAudioEffectChain::ClearData
struct BGSAudioEffectChainClearDataLambda {
    __int64 __fastcall operator()(const BSIAudioEffectParameters* a2);
};

__int64 __fastcall BGSAudioEffectChainClearDataLambda::operator()(const BSIAudioEffectParameters* a2)
{
    const unsigned int uiKey = a2->GetKey();
    BSTFactoryManager* pManager = BSTSingletonImplicit_QInstance();
    unsigned int uiHash;
    BSCRC32_GenerateCRC(&uiHash, uiKey, 0);

    BSTScatterTableEntry* pFound = NULL;
    BSTScatterTableEntry* pTable = pManager->pTable;
    if (pTable != NULL)
    {
        BSTScatterTableEntry* pEntry = &pTable[uiHash & (pManager->uiSize - 1)];
        if (pEntry != NULL && pEntry->pNext != NULL)
        {
            while (pFound == NULL)
            {
                if (pEntry->Key == uiKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (pEntry == NULL || pEntry == pManager->pTerminator)
                    break;
            }
        }
    }

    if (pFound != NULL)
    {
        const IBSTCreator* pCreator = pFound->Value;
        if (pCreator != NULL)
            pCreator->Destroy(a2);
    }
    return 1;
}
}   // namespace f4m_1402ca1b0

// @f4 0x1402ca2a0
// BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>::ForEach<<lambda_9ca40b5cf082949fca1fe4ce76529231> >   bstarray.h:700
namespace f4m_1402ca2b0 {
struct Item;
struct Context;

uint32_t lambda_9ca40b5c_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_2(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_9ca40b5c_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402ca2b0

// @f4 0x1402ca480
// BSMemStorageAllocated<BSMemStorageScrapAllocator>::BSMemStorageAllocated<BSMemStorageScrapAllocator>   bsmemstorage.h:73
namespace f4m_1402ca490 {
extern uint8_t DAT_142c6c1e0[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
uint64_t ScrapHeap_Allocate(uint64_t, uint64_t, uint64_t);

uint64_t * BSMemStorageAllocated_ctor(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  argument1[2] = 0;
  *(uint8_t *)(argument1 + 3) = 0;
  argument1[5] = 0;
  argument1[6] = 0;
  *argument1 = (uint64_t)DAT_142c6c1e0;
  argument1[4] = argument2;
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value1 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
  value1 = ScrapHeap_Allocate((uint64_t)(value1),(uint64_t)(argument2),(uint64_t)(8));
  argument1[6] = value1;
  return argument1;
}
}   // namespace f4m_1402ca490

// @f4 0x1402ca6d0
// BSMemStorageAllocated<BSMemStorageScrapAllocator>::~BSMemStorageAllocated<BSMemStorageScrapAllocator>   bsmemstorage.h:79
namespace f4m_1402ca6e0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory) throw();

class BSMemStorageScrapAllocator
{
};

class Base_FUN_141b58f10
{
public:
    ~Base_FUN_141b58f10() throw();
    virtual void Dummy0();

    char pad08[0x30 - 0x8];
    void* storage;                  // 0x30
};

inline void FreeScrap_1402ca6e0(void* memory) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
    ScrapHeap_Deallocate(heap, memory);
}

template <class Allocator>
class BSMemStorageAllocated : public Base_FUN_141b58f10
{
public:
    virtual ~BSMemStorageAllocated() throw()
    {
        FreeScrap_1402ca6e0(storage);
    }

    void BSMemStorageAllocated_dtor();
};

template <class Allocator>
void BSMemStorageAllocated<Allocator>::BSMemStorageAllocated_dtor()
{
    this->BSMemStorageAllocated<Allocator>::~BSMemStorageAllocated();
}

template class BSMemStorageAllocated<BSMemStorageScrapAllocator>;
}   // namespace f4m_1402ca6e0

// @f4 0x1402ca970
// BSMemStorageAllocated<BSMemStorageScrapAllocator>::`scalar deleting destructor'
namespace f4m_1402ca980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6c1e0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ScrapHeap_Deallocate(void*, void*);
void* BSMemStorage_dtor(Object*);

Object* BSMemStorageAllocated_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m30;
    apArg1->m0 = DAT_142c6c1e0;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    ScrapHeap_Deallocate(result2, value);
    BSMemStorage_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1402ca980

// @f4 0x1402cab50
// BGSAudioEffectChain::`scalar deleting destructor'
namespace f4m_1402cab60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAudioEffectChain_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAudioEffectChain_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAudioEffectChain_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402cab60

// @f4 0x1402cabb0
// BSIAudioEffectChain::`scalar deleting destructor'
namespace f4m_1402cabc0 {
struct BSIAudioEffectChain;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSIAudioEffectChain_dtor(BSIAudioEffectChain* chain);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSIAudioEffectChain* BSIAudioEffectChain_scalar_deleting_destructor(BSIAudioEffectChain* chain, uint32_t deletionFlags)
{
    BSIAudioEffectChain_dtor(chain);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, chain, false);
    }
    return chain;
}
}   // namespace f4m_1402cabc0

// @f4 0x1402cacb0
// BSMemStorageScrapAllocator::Allocate   bsmemstorage.h:97
namespace f4m_1402cacc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSMemStorageScrapAllocator_Allocate(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1402cacc0

// @f4 0x1402cad30
// BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3>::Create   bstcreatefactory.h:79
namespace f4m_1402cad40 {
class BSFixedString;
class FactoryManager_1402cad40;

class FactoryCreator_1402cad40
{
public:
    virtual ~FactoryCreator_1402cad40();
    virtual void* Create();
};

FactoryManager_1402cad40* BSTSingletonImplicit_QInstance();
FactoryCreator_1402cad40* BSTFactoryManager_GetFactory(FactoryManager_1402cad40* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1402cad40(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1402cad40* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1402cad40

// @f4 0x1402cae60
// BSMemStorageScrapAllocator::Destroy   bsmemstorage.h:102
namespace f4m_1402cae70 {
class MemoryManager;
class ScrapHeap;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* allocation);

// src: thread scrap heap lookup followed by deallocation through the returned heap.
void FreeThreadScrapAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace f4m_1402cae70

// @f4 0x1429c07c0
// `anonymous namespace'::`dynamic initializer for 'sAudioEffectChainFactory''   bgsaudioeffectchain.cpp:20
namespace f4m_1429c07d0 {
extern void* DAT_1436e0540;
extern void* DAT_142c6c188[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sAudioEffectChainFactory();
int atexit_f(void (*apFunc)());

void init_sAudioEffectChainFactory()
{
	IFormFactory_RegisterFormFactory(0x95, &DAT_1436e0540);
	DAT_1436e0540 = DAT_142c6c188;
	atexit_f(destroy_sAudioEffectChainFactory);
}
}   // namespace f4m_1429c07d0
