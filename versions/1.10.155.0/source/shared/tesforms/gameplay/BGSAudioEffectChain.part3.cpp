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
