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

// @f4 0x1402ca310
// BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>::ForEach<BSIAudioEffectVisitorBase>   bstarray.h:712
namespace f4m_1402ca320 {
class Item;

class Visitor
{
public:
    virtual uint32_t unknown000(Item* item);
};

class ItemArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        result = visitor->unknown000(*element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402ca320

// @f4 0x1402ca380
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBa   bstscattertable.h:342
namespace f4m_1402ca390 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1402ca390

// @f4 0x1402ca3f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase   bstscattertable.h:962
namespace f4m_1402ca400 {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1402ca400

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

// @f4 0x1402ca500
// BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>::BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402ca510 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402ca510

// @f4 0x1402ca630
// ConcreteFormFactory<BGSAudioEffectChain,149>::ConcreteFormFactory<BGSAudioEffectChain,149>   tesform.h:206
namespace f4m_1402ca640 {
class TESForm;
class BGSAudioEffectChain;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAudioEffectChain, 149>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(149, this);
}
}   // namespace f4m_1402ca640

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

// @f4 0x1402ca730
// BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>::~BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402ca740 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1402ca740

// @f4 0x1402ca7d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase   bstscattertable.h:1024
namespace f4m_1402ca7e0 {
// BSTScatterTableEntry layout: 24 bytes (0x18)  // src: reasoned
struct BSTScatterTableEntry {
    uint32_t Key;       // offset 0x00
    char     pad[4];    // offset 0x04
    void* Value;        // offset 0x08
    void* pNext;        // offset 0x10
};

// BSTScatterTableBase layout (template specialization fields)  // src: PDB 1.10.155
struct BSTScatterTableBase {
    char     pad[4];            // offset 0x00
    uint32_t uiSize;            // offset 0x04  // src: PDB 1.10.155
    uint32_t uiFree;            // offset 0x08  // src: PDB 1.10.155
    int32_t  uiLastFree;        // offset 0x0C  // src: PDB 1.10.155
    char     pad2[0xC8];        // offset 0x10 - 0xD7
    BSTScatterTableEntry* pTable; // offset 0xD8  // src: PDB 1.10.155
};

// NoOpFunctor: called to notify removal of an entry  // src: PDB 1.10.155
void __fastcall BSTScatterTableKernel_NoOpFunctor(uint32_t* key, void** value);

// BSTScatterTableBase destructor  // src: PDB 1.10.155
void __fastcall BSTScatterTableBase_dtor(BSTScatterTableBase* pScatterTable) {
    BSTScatterTableEntry* pTable = pScatterTable->pTable;
    if (pTable != nullptr) {
        uint32_t i = pScatterTable->uiSize;
        for (; i != 0; ++pTable) {
            --i;
            if (pTable->pNext != nullptr) {
                BSTScatterTableKernel_NoOpFunctor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
        }
        pScatterTable->uiSize = 0u;
        pScatterTable->uiFree = 0u;
        pScatterTable->pTable = nullptr;
        pScatterTable->uiLastFree = 0;
    }
    else {
        pScatterTable->uiSize = 0u;
        pScatterTable->uiFree = 0u;
        pScatterTable->uiLastFree = 0;
    }
}
}   // namespace f4m_1402ca7e0

// @f4 0x1402ca8a0
// ConcreteFormFactory<BGSAudioEffectChain,149>::~ConcreteFormFactory<BGSAudioEffectChain,149>   tesform.h:207
namespace f4m_1402ca8b0 {
class TESForm;
class BGSAudioEffectChain;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(149);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402ca8b0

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

// @f4 0x1402caa20
// BSTScatterTableEntry<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402caa30 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, IBSTCreator<BSIAudioEffectParameters>*>: one slot of the hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIAudioEffectParametersEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIAudioEffectParametersEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBSIAudioEffectParametersEntry* UintIBSTCreatorBSIAudioEffectParametersEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1402caa30

// @f4 0x1402caa70
// ConcreteFormFactory<BGSAudioEffectChain,149>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402caa80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAudioEffectChain;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSAudioEffectChain, 149>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSAudioEffectChain, 149>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402caa80
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402caae0
// ConcreteObjectFormFactory<BGSAudioEffectChain,149,117,8>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402caaf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAudioEffectChain;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSAudioEffectChain, 149>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSAudioEffectChain, 149>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402caaf0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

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

// @f4 0x1402cac10
// BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402cac20 {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSIAudioEffectParameters* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSIAudioEffectParametersPtrArray::BSTArray_Add(BSIAudioEffectParameters* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSIAudioEffectParameters*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSIAudioEffectParameters**>(data)[index]) BSIAudioEffectParameters*(item);
    }
    return index;
}
}   // namespace f4m_1402cac20

// @f4 0x1402cac70
// BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402cac80 {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSIAudioEffectParametersPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSIAudioEffectParameters*));
}
}   // namespace f4m_1402cac80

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

// @f4 0x1402cad00
// BSTArray<BSIAudioEffectParameters *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402cad10 {
struct BSIAudioEffectParameters;  // BSIAudioEffectParameters

// BSTArray<BSIAudioEffectParameters*, BSTArrayHeapAllocator>
struct BSIAudioEffectParametersPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSIAudioEffectParametersPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402cad10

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

// @f4 0x1402cae20
// BSTCreateFactoryManager<unsigned int,BSIAudioEffectParameters,3>::Destroy   bstcreatefactory.h:92
namespace f4m_1402cae30 {
// src: RTTI (class key)
class BSIAudioEffectParameters;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<uint32_t, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> BSIAudioEffectParametersFactoryManager;

template <>
class BSTFactoryManager<uint32_t, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BSIAudioEffectParameters>* BSTFactoryManager_GetFactory(uint32_t& key);
};

template <>
class BSTSingletonImplicit<BSIAudioEffectParametersFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BSIAudioEffectParametersFactoryManager* BSTSingletonImplicit_QInstance();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BSIAudioEffectParameters with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3>::Destroy(uint32_t& key, BSIAudioEffectParameters* object)
{
    IBSTCreator<BSIAudioEffectParameters>* factory = BSTSingletonImplicit<BSIAudioEffectParametersFactoryManager>::BSTSingletonImplicit_QInstance()->BSTFactoryManager_GetFactory(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace f4m_1402cae30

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

// @f4 0x1402caee0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBa   bstscattertable.h:301
namespace f4m_1402caef0 {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;

    Entry* BSTScatterTableKernel_GetAt_2(Entry* storage, uint32_t hash, const uint32_t& key) const;
};

Entry* EntryTable::BSTScatterTableKernel_GetAt_2(Entry* storage, uint32_t hash, const uint32_t& key) const
{
    Entry* found = 0;
    if (storage)
    {
        const size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
        Entry* entry = storage + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace f4m_1402caef0

// @f4 0x1402caf40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase   bstscattertable.h:1133
namespace f4m_1402caf50 {
struct HashEntry_1402caf50
{
    uint32_t key;                     // 0x00
    char pad04[4];
    void* value;                      // 0x08
    HashEntry_1402caf50* next;        // 0x10: null when the slot is empty
};

struct Map_1402caf50
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_1402caf50* sentinel;    // 0x10
    char pad18[0xd8 - 0x18];
    HashEntry_1402caf50* entries;     // 0xd8

    bool BSTScatterTableBase_GetAtImpl(const uint32_t* key, void** out);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_1402caf50* Find_1402caf50(Map_1402caf50* table, HashEntry_1402caf50* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_1402caf50* result = 0;
    if (entries)
    {
        HashEntry_1402caf50* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool Map_1402caf50::BSTScatterTableBase_GetAtImpl(const uint32_t* key, void** out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1402caf50* entry = Find_1402caf50(this, entries, hash, key);
    bool found = entry ? true : false;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_1402caf50

// @f4 0x1402cafe0
// BSTFactoryManager<unsigned int,IBSTCreator<BSIAudioEffectParameters>,3,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_1402caff0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1402caff0 { uint32_t key; void* value; Entry_1402caff0* next; };

struct Table_1402caff0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1402caff0* sentinel;
    uint8_t pad18[0xc0];
    Entry_1402caff0* entries;

    __forceinline Entry_1402caff0* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1402caff0* result = 0;
        if (entries) {
            Entry_1402caff0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1402caff0 {
    uint8_t pad0[0x8];
    Table_1402caff0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1402caff0(Owner_1402caff0* table, const uint32_t& key)
{
    void* value = 0;
    Entry_1402caff0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1402caff0

// @f4 0x1402cb070
// ConcreteFormFactory<BGSAudioEffectChain,149>::GetFormID   tesform.h:219
namespace f4m_1402cb080 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAudioEffectChainFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x95);
}
}   // namespace f4m_1402cb080

// @f4 0x1402cb080
// ConcreteFormFactory<BGSAudioEffectChain,149>::GetFormName   tesform.h:215
namespace f4m_1402cb090 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402cb090

// @f4 0x1402cb090
// ConcreteObjectFormFactory<BGSAudioEffectChain,149,117,8>::GetObjectCategory   tesform.h:235
namespace f4m_1402cb0a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAudioEffectChainFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1402cb0a0

// @f4 0x1402cb0a0
// ConcreteObjectFormFactory<BGSAudioEffectChain,149,117,8>::GetObjectName   tesform.h:233
namespace f4m_1402cb0b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402cb0b0

// @f4 0x1402cb0b0
// ConcreteObjectFormFactory<BGSAudioEffectChain,149,117,8>::GetObjectType   tesform.h:234
namespace f4m_1402cb0c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAudioEffectChain factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAudioEffectChainFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x75);
}
}   // namespace f4m_1402cb0c0

// @f4 0x1402cb0c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBa   bstscattertable.h:215
namespace f4m_1402cb0d0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402cb0d0

// @f4 0x1402cb0e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBa   bstscattertable.h:213
namespace f4m_1402cb0f0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402cb0f0

// @f4 0x1402cb0f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSIAudioEffectParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBa   bstscattertable.h:148
namespace f4m_1402cb100 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402cb100

// @f4 0x1402cb100
// BSMemStorage::QBuffer   bsmemstorage.h:40
namespace f4m_1402cb110 {
struct Object_1402cb110
{
    uint8_t unk00[0x30];
    uint64_t value; // 0x30
};

// Returns the 64-bit field at offset 0x30.
uint64_t BSMemStorage_QBuffer(const Object_1402cb110* object)
{
    return object->value;
}
}   // namespace f4m_1402cb110

// @f4 0x1402cb110
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSIAudioEffectParameters>,3,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_1402cb120 {
// src: PC_PDB_2019 0x1402cb120
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSIAudioEffectParameters>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSIAudioEffectParameters;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436e0550;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436e0550), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e2bd0;
extern uint32_t DAT_1458e2cc8;
extern FactoryInstance DAT_1458e2be0;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e2bd0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e2bd0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e2bd0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e2cc8 & 1))
    {
        DAT_1458e2cc8 |= 1;
        new (&DAT_1458e2be0) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e2bd0 = 2;
    }
    return DAT_1458e2be0;
}
}   // namespace f4m_1402cb120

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

// @f4 0x142b623e0
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSIAudioEffectParameters>,3,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b623f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2be8;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_1458e2be8); }
}   // namespace f4m_142b623f0
