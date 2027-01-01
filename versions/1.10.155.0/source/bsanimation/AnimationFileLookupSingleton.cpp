#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>
#include <string.h>
#include "MemoryManager.h"
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416e8760
// AnimationFileLookupSingleton::InitSDM   animationfilelookupsingleton.cpp:197
namespace f4m_1416e8770 {
extern unsigned char DAT_145b03170[];
extern void* DAT_145b03168;
void* AnimationFileLookupSingletonHelper_ctor(void*);

void AnimationFileLookupSingleton_InitSDM()
{
    if (DAT_145b03168 == 0)
    {
        DAT_145b03168 = AnimationFileLookupSingletonHelper_ctor(DAT_145b03170);
    }
}
}   // namespace f4m_1416e8770

// @f4 0x1416e8790
// AnimationFileLookupSingleton::KillSDM   animationfilelookupsingleton.cpp:202
namespace f4m_1416e87a0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b03168;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AnimationFileLookupSingleton_KillSDM() {
    if (DAT_145b03168) {
        DAT_145b03168->Destroy(false);
        DAT_145b03168 = nullptr;
    }
}
}   // namespace f4m_1416e87a0

// @f4 0x1416e87c0
// AnimationFileLookupSingleton::GetProjectRootBehavior   animationfilelookupsingleton.cpp:218
namespace f4m_1416e87d0 {
struct Manager;

extern Manager* DAT_145b03168;

void AnimationFileLookupSingletonHelper_GetProjectRootBehavior(Manager* manager, void* first, void* second);

// Forwards both arguments to the global manager.
void AnimationFileLookupSingleton_GetProjectRootBehavior(void* first, void* second)
{
    AnimationFileLookupSingletonHelper_GetProjectRootBehavior(DAT_145b03168, first, second);
}
}   // namespace f4m_1416e87d0

// @f4 0x1416e87e0
// AnimationFileLookupSingleton::GetBehaviorProjectFilenames   animationfilelookupsingleton.cpp:225
namespace f4m_1416e87f0 {
extern void* DAT_145b03168;
void AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(void*, void*);

void AnimationFileLookupSingleton_GetBehaviorProjectFilenames(void* apArg1)
{
    AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(DAT_145b03168, apArg1);
}
}   // namespace f4m_1416e87f0

// @f4 0x1416e8800
// AnimationFileLookupSingleton::GetSubgraphFilenames   animationfilelookupsingleton.cpp:232
namespace f4m_1416e8810 {
extern void* DAT_145b03168;
void AnimationFileLookupSingletonHelper_GetSubgraphFilenames(void*, void*);

void AnimationFileLookupSingleton_GetSubgraphFilenames(void* apArg1)
{
    AnimationFileLookupSingletonHelper_GetSubgraphFilenames(DAT_145b03168, apArg1);
}
}   // namespace f4m_1416e8810

// @f4 0x1416e8820
// `anonymous namespace'::AnimationFileLookupSingletonHelper::AnimationFileLookupSingletonHelper   animationfilelookupsingleton.cpp:97
namespace f4m_1416e8830 {
struct EightBytes_1416e8830 {
    uint32_t unk00;   
    uint32_t unk04;   
};

struct SinkManager_1416e8830 {
    uint64_t unk00;     
    uint64_t unk08;     
    void* dispatcher;   
};

struct HelperObject_1416e8830 {
    void* setupSinkVtable;            
    void* cleanupSinkVtable;          
    EightBytes_1416e8830 unk10;       
    EightBytes_1416e8830 unk18;       
    uint32_t unk20;                   
    EightBytes_1416e8830 unk24;       
    uint32_t unk2c;                   
    void* dataPtr30;                  
    EightBytes_1416e8830 unk38;       
    EightBytes_1416e8830 unk40;       
    EightBytes_1416e8830 unk48;       
    uint32_t unk50;                   
    EightBytes_1416e8830 unk54;       
    uint32_t unk5c;                   
    void* dataPtr60;                  
    EightBytes_1416e8830 unk68;       
    EightBytes_1416e8830 unk70;       
};

static inline void zeroEight_1416e8830(EightBytes_1416e8830* field)
{
    *(uint64_t*)field = 0;
}

extern uint64_t DAT_142dc13f0;
extern uint64_t DAT_142dc1408;
extern uint64_t DAT_14382c9dc;
extern uint64_t DAT_14382c9e0;
extern void* DAT_145b03168;
extern uint8_t* DAT_1458cec18;
extern uint64_t DAT_1458cec90;
extern uint64_t DAT_1458ced00;
extern SinkManager_1416e8830* DAT_1458cec78;
extern SinkManager_1416e8830* DAT_1458cec80;

extern "C" SinkManager_1416e8830* BSTGlobalEvent_EventSource_ctor(void* type, void* context);
extern "C" SinkManager_1416e8830* BSTGlobalEvent_EventSource_ctor_2(void* type, void* context);
extern "C" void BSTEventSource_RegisterSink(void* dispatcher, void* sink);
extern "C" void BSTEventSource_RegisterSink_2(void* dispatcher, void* sink);

HelperObject_1416e8830* AnimationFileLookupSingletonHelper_ctor(HelperObject_1416e8830* self)
{
    void* base = &self->unk10;
    if (base != 0)
        DAT_145b03168 = (char*)base - 0x10;
    else
        DAT_145b03168 = 0;

    self->setupSinkVtable = &DAT_142dc13f0;
    (&self->cleanupSinkVtable)[0] = &DAT_142dc1408;
    zeroEight_1416e8830(&self->unk24);
    self->unk2c = 0;
    zeroEight_1416e8830(&self->unk40);
    (&self->dataPtr30)[0] = &DAT_14382c9dc;
    zeroEight_1416e8830(&self->unk54);
    self->unk5c = 0;
    zeroEight_1416e8830(&self->unk70);
    (&self->dataPtr60)[0] = &DAT_14382c9e0;

    SinkManager_1416e8830* manager = DAT_1458cec78;
    if (manager == 0) {
        manager = BSTGlobalEvent_EventSource_ctor(&DAT_1458cec90, DAT_1458cec18 + 0x10);
        DAT_1458cec78 = manager;
    }
    BSTEventSource_RegisterSink(&manager->dispatcher, self);

    SinkManager_1416e8830* manager2 = DAT_1458cec80;
    if (manager2 == 0) {
        manager2 = BSTGlobalEvent_EventSource_ctor_2(&DAT_1458ced00, DAT_1458cec18 + 0x10);
        DAT_1458cec80 = manager2;
    }
    BSTEventSource_RegisterSink_2(&manager2->dispatcher, &self->cleanupSinkVtable);

    return self;
}
}   // namespace f4m_1416e8830

// @f4 0x1416e8a70
// `anonymous namespace'::AnimationFileLookupSingletonHelper::ProcessEvent   animationfilelookupsingleton.cpp:112
namespace f4m_1416e8a80 {
struct EventSource;
struct EventListener;
struct FixedString;
struct EventRegistry
{
    // Only the registry address is used here.
};

struct EventBinding
{
    EventSource* source;
    EventListener* listener;

    EventBinding(EventSource* eventSource, EventListener* eventListener)
        : source(eventSource), listener(eventListener) {}
};

struct StringView
{
    const char* text;
    uint32_t length;
};

struct Registration
{
    StringView key;
    EventBinding binding;

    Registration(EventSource* source, EventListener* listener) : binding(source, listener) {}
};

struct EventManager
{
    uint8_t managerHeader[0x100];
    EventRegistry registry;
};

extern FixedString ProjectFileInfoRootPathSC_f;
extern EventManager* DAT_1438ccfd0;

EventSource* AnimationSystemUtils_GetDirectoryFileID();
const char* BSFixedString_QString(const FixedString* string);
StringView* BSResource_ID_ctor(StringView* view, const char* text);
void BSResource_EntryDBBase_DirectoryForEachStream(EventRegistry* registry, uint32_t key, const EventBinding& binding);

uint32_t AnimationFileLookupSingletonHelper_ProcessEvent(EventListener* listener)
{
    Registration registration(AnimationSystemUtils_GetDirectoryFileID(), listener);
    const char* text = BSFixedString_QString(&ProjectFileInfoRootPathSC_f);
    StringView* key = BSResource_ID_ctor(&registration.key, text);
    BSResource_EntryDBBase_DirectoryForEachStream(&DAT_1438ccfd0->registry, key->length, registration.binding);
    return 0;
}
}   // namespace f4m_1416e8a80

// @f4 0x1416e8ad0
// `anonymous namespace'::AnimationFileLookupSingletonHelper::ProcessEvent   animationfilelookupsingleton.cpp:155
namespace f4m_1416e8ae0 {
uint8_t * BSTArray_scalar_deleting_destructor(uint8_t *, uint32_t);
void BSFixedString_dtor(uint8_t *);

struct Pool_FUN_1416e8ae0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t used;
    uint32_t free;
    uint8_t pad10[0x10];
    uint8_t *data;
};

static __forceinline void ClearA(Pool_FUN_1416e8ae0 *pool)
{
    uint8_t *item = pool->data;
    if (item != 0) {
        int n = pool->count;
        while (n != 0) {
            n = n - 1;
            if (*(int64_t *)(item + 0x10) != 0) {
                if (*(uint8_t **)(item + 8) != 0) {
                    BSTArray_scalar_deleting_destructor(*(uint8_t **)(item + 8), 1);
                }
                *(uint64_t *)(item + 0x10) = 0;
                BSFixedString_dtor(item);
            }
            item = item + 0x18;
        }
    }
    else {
        pool->count = 0;
    }
    pool->used = pool->count;
    pool->free = pool->count;
}

static __forceinline void ClearB(Pool_FUN_1416e8ae0 *pool)
{
    if (pool->data != 0) {
        int n = pool->count;
        if (n != 0) {
            int64_t *v1 = (int64_t *)(pool->data + 0x10);
            do {
                n = n - 1;
                if (*v1 != 0) {
                    if ((uint8_t *)v1[-1] != 0) {
                        BSTArray_scalar_deleting_destructor((uint8_t *)v1[-1], 1);
                    }
                    *v1 = 0;
                }
                v1 = v1 + 3;
            } while (n != 0);
        }
    }
    else {
        pool->count = 0;
    }
    pool->used = pool->count;
    pool->free = pool->count;
}

uint64_t AnimationFileLookupSingletonHelper_ProcessEvent_2(int64_t a1)
{
    ClearA((Pool_FUN_1416e8ae0 *)(a1 + 0x18));
    ClearB((Pool_FUN_1416e8ae0 *)(a1 + 0x48));
    return 0;
}
}   // namespace f4m_1416e8ae0

// @f4 0x1416e8bb0
// `anonymous namespace'::AnimationFileLookupSingletonHelper::GetProjectRootBehavior   animationfilelookupsingleton.cpp:165
namespace f4m_1416e8bc0 {
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: a pooled string, compared by its entry)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// The behavior files of an animation project (its root behavior first).
typedef BSTArray<BSFixedString> BehaviorList;

namespace
{
    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BehaviorList*>: the capacity at 0x0c, the end marker at
    // 0x18, the entries at 0x28)
    class BehaviorListMap
    {
    public:
        struct Entry
        {
            BSFixedString kKey;                  // 0x00
            BehaviorList* pValue;   // 0x08
            Entry* pNext;                        // 0x10
        };

        const Entry* Find(const BSFixedString& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
            }
            return pFound;
        }

        bool GetAt(const BSFixedString& arKey, BehaviorList*& arpValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
            const Entry* pEntry = Find(arKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arpValue = pEntry->pValue;
            return bFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };

    // src: PC_PDB_2019 (AnimationFileLookupSingletonHelper: the behavior files by project name at 0x18)
    class AnimationFileLookupSingletonHelper
    {
    public:
        bool GetProjectRootBehavior(const BSFixedString& arProject, BSFixedString& arRootBehavior);

        char cData00[0x18];
        BehaviorListMap kBehaviorsByProject;   // 0x18
    };
}

// Gives the root behavior of an animation project: the first of its behavior files.
// src: PC_PDB_2019 0x1416e8bc0
bool AnimationFileLookupSingletonHelper::GetProjectRootBehavior(const BSFixedString& arProject, BSFixedString& arRootBehavior)
{
    bool bFound = false;
    BehaviorList* pBehaviors;
    if (kBehaviorsByProject.GetAt(arProject, pBehaviors) && pBehaviors && pBehaviors->size)
    {
        arRootBehavior = (*pBehaviors)[0];
        bFound = true;
    }
    return bFound;
}
}   // namespace f4m_1416e8bc0

// @f4 0x1416e8c70
// `anonymous namespace'::AnimationFileLookupSingletonHelper::GetBehaviorProjectFilenames   animationfilelookupsingleton.cpp:179
namespace f4m_1416e8c80 {
struct Arg1;
struct Object;

void BSCRC32_GenerateCRC(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Arg1
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x18];
	HashTable0 k18;
};
#pragma pack(pop)

extern char DAT_145b03150[];

unsigned __int64 AnimationFileLookupSingletonHelper_GetBehaviorProjectFilenames(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 hv0;
	hv0 = 0;
	Get(apThis->k18, apArg1->u0, hv0);
	return hv0 ? hv0 : (unsigned __int64)DAT_145b03150;
}
}   // namespace f4m_1416e8c80

// @f4 0x1416e8d10
// `anonymous namespace'::AnimationFileLookupSingletonHelper::GetSubgraphFilenames   animationfilelookupsingleton.cpp:188
namespace f4m_1416e8d20 {
struct Entry_1416e8d20
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry_1416e8d20* next;            // 0x10: null when the slot is empty
};

extern char DAT_145b03150[];

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, int arg) throw();

struct Table_1416e8d20
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry_1416e8d20* sentinel;        // 0x10
    uint64_t pad18;
    Entry_1416e8d20* entries;         // 0x20
};

inline Entry_1416e8d20* Find_1416e8d20(Table_1416e8d20* table, Entry_1416e8d20* entries, uint32_t hash, const uint64_t* key)
{
    Entry_1416e8d20* result = 0;
    if (entries)
    {
        Entry_1416e8d20* entry = &entries[hash & (table->capacity - 1)];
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

inline bool Get_1416e8d20(Table_1416e8d20* table, const uint64_t& key, void*& out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Entry_1416e8d20* found = Find_1416e8d20(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

struct Owner_1416e8d20
{
    char pad00[0x50];
    Table_1416e8d20 table;            // 0x50

    void* AnimationFileLookupSingletonHelper_GetSubgraphFilenames(const uint64_t& key);
};

void* Owner_1416e8d20::AnimationFileLookupSingletonHelper_GetSubgraphFilenames(const uint64_t& key)
{
    void* value = 0;
    Get_1416e8d20(&table, key, value);
    return value ? value : DAT_145b03150;
}
}   // namespace f4m_1416e8d20

// @f4 0x1416e8db0
// `anonymous namespace'::ReadAnimiationFileData   animationfilelookupsingleton.cpp:63
namespace f4m_1416e8dc0 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// src: PDB 1.10.155 - only the vtable slots this function calls are modelled.
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream() {}
    virtual operator bool();
};

// BSResourceNiBinaryStream::GetLine  // src: PDB 1.10.155
void BSResourceNiBinaryStream_GetLine(BSResourceNiBinaryStream* stream, char* buffer, uint32_t size, uint32_t delimiter);

// BSStringUtilities::Rstrip  // src: PDB 1.10.155
char* BSStringUtilities_Rstrip(char* text);

// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t uiAllocSize, uint32_t aiAllocSize, uint32_t itemSize);

// Constructs a fixed string from a C string.  // src: PDB 1.10.155
void BSFixedString_ctor(void* aString, const char* aText);

// A fixed string held in one array slot.  // src: PDB 1.10.155
struct BSFixedStringSlot
{
    void* data;
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>: allocator at 0, common base at 0x10.  // src: PDB 1.10.155
struct FixedStringArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation callback passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    FixedStringArray* allocator;

    HeapAllocatorFunctor(FixedStringArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// 'anonymous namespace'::ReadAnimiationFileData  // src: PDB 1.10.155
bool ReadAnimiationFileData_f(BSResourceNiBinaryStream* arGeneratorDataFile, uint32_t* arVersion,
                   FixedStringArray* arFilesInProjectA, bool* arbForSubgraph, char* aReadFilename)
{
    if (arGeneratorDataFile->operator bool())
    {
        char readData[1024];
        BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, readData, 0x400, 10);
        *arVersion = atoi(readData);
        if (*arVersion >= 2)
        {
            BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, readData, 0x400, 10);
            *arbForSubgraph = atoi(readData) > 0;
        }
        else
        {
            *arbForSubgraph = false;
        }
        if (*arVersion >= 3)
            BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, aReadFilename, 0x400, 10);
        BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, readData, 0x400, 10);
        unsigned int uiNumFiles = atoi(readData);

        {
            HeapAllocatorFunctor arFunctor(arFilesInProjectA);
            BSTArrayBase_SetAllocSize(&arFilesInProjectA->base,
                          *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                          arFilesInProjectA->allocator.capacity, uiNumFiles, 8);
        }

        bool bResult = uiNumFiles != 0;
        if (uiNumFiles != 0)
        {
            int64_t iNumFiles = uiNumFiles;
            do
            {
                BSResourceNiBinaryStream_GetLine(arGeneratorDataFile, readData, 0x400, 10);
                char* stripped = BSStringUtilities_Rstrip(readData);
                HeapAllocatorFunctor functor(arFilesInProjectA);
                uint32_t index = arFilesInProjectA->base.AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
                    arFilesInProjectA->allocator.capacity, 8);
                functor.vftable = DAT_142c496c8;
                if (index != 0xFFFFFFFFu)
                {
                    BSFixedStringSlot* slot = reinterpret_cast<BSFixedStringSlot*>(arFilesInProjectA->allocator.data) + index;
                    if (slot != nullptr)
                        BSFixedString_ctor(slot, stripped);
                }
            }
            while (--iNumFiles != 0);
            return bResult;
        }
        return bResult;
    }
    return false;
}
}   // namespace f4m_1416e8dc0

// @f4 0x1416e93b0
// <lambda_bbdb697421b624078f20810cf714d253>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416e93c0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_bbdb6974_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416e93c0

// @f4 0x1416e9440
// <lambda_5da2a4ecf9a69f5a0e3fff632d99ce07>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1416e9450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5da2a4ec_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416e9450

// @f4 0x1416e9490
// <lambda_5da2a4ecf9a69f5a0e3fff632d99ce07>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1416e94a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5da2a4ec(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416e94a0

// @f4 0x1416e94f0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add<char *>   bstarray.inl:629
namespace f4m_1416e9500 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable

// Constructs a fixed string from a C string.  // src: PDB 1.10.155
void BSFixedString_ctor(void* aString, const char* aText);

// A fixed string held in one array slot.  // src: PDB 1.10.155
struct BSFixedStringSlot
{
    void* data;
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>: allocator at 0, common base at 0x10.  // src: PDB 1.10.155
struct FixedStringArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation callback passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    FixedStringArray* allocator;

    HeapAllocatorFunctor(FixedStringArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add<char *>  // src: PDB 1.10.155
uint32_t BSTArray_Add(FixedStringArray* aArray, char* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 8);
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFFu)
    {
        BSFixedStringSlot* slot = reinterpret_cast<BSFixedStringSlot*>(aArray->allocator.data) + index;
        if (slot != nullptr)
            BSFixedString_ctor(slot, aValue);
    }
    return index;
}
}   // namespace f4m_1416e9500

// @f4 0x1416e9740
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier   bstscattertable.h:342
namespace f4m_1416e9750 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1416e9750

// @f4 0x1416e97b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:342
namespace f4m_1416e97c0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1416e97c0

// @f4 0x1416e9820
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,   bstscattertable.h:962
namespace f4m_1416e9830 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1416e9830

// @f4 0x1416e98e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatter   bstscattertable.h:962
namespace f4m_1416e98f0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_2(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1416e98f0

// @f4 0x1416e99a0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,   bstscattertable.h:962
namespace f4m_1416e99b0 {
struct HeldObject_1416e99b0;
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_1416e99b0
{
    void* key;                      // 0x00
    HeldObject_1416e99b0* value;    // 0x08
    HashEntry_1416e99b0* next;      // 0x10
};

// The table: bucket array at 0x20.
struct HashTable_1416e99b0
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_1416e99b0* buckets;   // 0x20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTArray_scalar_deleting_destructor(HeldObject_1416e99b0* object, uint32_t flags);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Releases every node of the table and optionally frees its bucket array.
void BSTScatterTableBase_KillTable_3(HashTable_1416e99b0* table, void* unused, bool freeBuckets)
{
    HashEntry_1416e99b0* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                if (entry->value != 0)
                    BSTArray_scalar_deleting_destructor(entry->value, 1);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_1416e99b0* block = table->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_1416e99b0

// @f4 0x1416e9a70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatter   bstscattertable.h:962
namespace f4m_1416e9a80 {
struct MemoryManager;
struct StringData;
struct StringArray;

struct FixedString {
    StringData* data;
};

StringArray* BSTArray_scalar_deleting_destructor(StringArray* array, uint32_t destructionFlags);
void BSFixedString_dtor(FixedString* string);

struct StringBucket {
    FixedString key;
    StringArray* values;
    StringBucket* next;

    void Clear()
    {
        if (values)
            BSTArray_scalar_deleting_destructor(values, 1);
        next = 0;
        BSFixedString_dtor(&key);
    }
};

struct StringTable {
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringBucket* chainEnd;
    void* allocator;
    StringBucket* buckets;

    void BSTScatterTableBase_KillTable_4(void*, bool releaseBuckets);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseBuckets(StringBucket* buckets)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, buckets, false);
}

void StringTable::BSTScatterTableBase_KillTable_4(void*, bool releaseBuckets)
{
    StringBucket* bucket = buckets;
    if (bucket)
    {
        for (uint32_t remaining = capacity; remaining; ++bucket)
        {
            --remaining;
            if (bucket->next)
                bucket->Clear();
        }
        if (releaseBuckets)
        {
            ReleaseBuckets(buckets);
            capacity = 0;
            buckets = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeHint = capacity;
}
}   // namespace f4m_1416e9a80

// @f4 0x1416e9b40
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier   bstscattertable.h:438
namespace f4m_1416e9b50 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable::InsertEntry  // src: reasoned
    bool InsertEntry(
        ScatterTableEntry* entries,
        uint32_t hash,
        const uint64_t* key,
        const uint64_t* value);
};

bool BSTScatterTable::InsertEntry(
    ScatterTableEntry* entries,
    uint32_t hash,
    const uint64_t* key,
    const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterTableEntry), entry, sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1416e9b50

// @f4 0x1416e9cb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:438
namespace f4m_1416e9cc0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1416e9cc0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1416e9cc0* m_next;     // 10

	ScatterEntry_1416e9cc0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1416e9cc0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1416e9cc0* a_entry, ScatterEntry_1416e9cc0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1416e9cc0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1416e9cc0* m_eolPtr;   // 10

	ScatterEntry_1416e9cc0* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_1416e9cc0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1416e9cc0* Find(ScatterEntry_1416e9cc0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1416e9cc0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1416e9cc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1416e9cc0::BSTScatterTableKernel_SetAt(ScatterEntry_1416e9cc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1416e9cc0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1416e9cc0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1416e9cc0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1416e9cc0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1416e9cc0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1416e9cc0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1416e9cc0), entry, sizeof(ScatterEntry_1416e9cc0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416e9cc0

// @f4 0x1416e9e20
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,   bstscattertable.h:1058
namespace f4m_1416e9e30 {
struct ScatterTableEntry;

struct FUN_1416e9e30_Table {
    uint8_t base[0x20];
    ScatterTableEntry* entries;
};

struct FUN_1416e9e30_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_1416e9e30_Hash* result, uint64_t key, int seed);
bool BSTScatterTableKernel_SetAt_2(FUN_1416e9e30_Table* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, const uint64_t* extra);
void BSTScatterTableBase_Rehash(FUN_1416e9e30_Table* table);

// Hashes the key and inserts it into the scatter table, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(FUN_1416e9e30_Table* table, const uint64_t* key, const uint64_t* value, const uint64_t* extra)
{
    FUN_1416e9e30_Hash result;
    BSCRC32_GenerateCRC(&result, *key, 0);
    uint32_t hash = result.value;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1416e9e30

// @f4 0x1416e9eb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatter   bstscattertable.h:1058
namespace f4m_1416e9ec0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1416e9ec0

// @f4 0x1416ea0a0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const    bstscattertable.h:1611
namespace f4m_1416ea0b0 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1416ea0b0

// @f4 0x1416ea0f0
// BSTScatterTableEntry<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocat   bstscattertable.h:70
namespace f4m_1416ea100 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1416ea100

// @f4 0x1416ea280
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,   bstscattertable.h:1024
namespace f4m_1416ea290 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1416ea290

// @f4 0x1416ea340
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatter   bstscattertable.h:1024
namespace f4m_1416ea350 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_2(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1416ea350

// @f4 0x1416ea4d0
// BSContainer::HashMapDeleter<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *>::operator()   bsthashmaputils.h:36
namespace f4m_1416ea4e0 {
void BSTArray_scalar_deleting_destructor(void*, int, void*);

int BSContainer_HashMapDeleter_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSTArray_scalar_deleting_destructor(apArg3, 1, apArg3);
    }
    return 1;
}
}   // namespace f4m_1416ea4e0

// @f4 0x1416ea4f0
// BSContainer::HashMapDeleter<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *>::operator()   bsthashmaputils.h:36
namespace f4m_1416ea500 {
void BSTArray_scalar_deleting_destructor(void*, int, void*);

int BSContainer_HashMapDeleter_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSTArray_scalar_deleting_destructor(apArg3, 1, apArg3);
    }
    return 1;
}
}   // namespace f4m_1416ea500

// @f4 0x1416ea510
// ??_EAnimationFileLookupSingletonHelper@?A0x7f5200bb@@W7EAAPEAXI@Z
namespace f4m_1416ea520 {
struct PrimaryBase_1416ea520 {
    virtual ~PrimaryBase_1416ea520();
};

struct SecondaryBase_1416ea520 {
    virtual ~SecondaryBase_1416ea520();
};

namespace {
class AnimationFileLookupSingletonHelper : public PrimaryBase_1416ea520, public SecondaryBase_1416ea520 {
public:
    // src: RTTI 0x1416ea520
    virtual ~AnimationFileLookupSingletonHelper();
};
}

template <int>
void InstantiateVtable_1416ea520() {
    AnimationFileLookupSingletonHelper obj;
    (void)&obj;
}

template void InstantiateVtable_1416ea520<0>();
}   // namespace f4m_1416ea520

// @f4 0x1416ea520
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1416ea530 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);
void* BSTArrayHeapAllocator_dtor(Object*);
void* BSFixedString_dtor(void*);

Object* BSTArray_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value8 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value6 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            void* cur = value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value8 = value6;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace f4m_1416ea530

// @f4 0x1416ea5d0
// BSTScatterTableEntry<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416ea5e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1416ea5e0

// @f4 0x1416ea620
// BSTScatterTableEntry<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416ea630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416ea630

// @f4 0x1416ea680
// `anonymous namespace'::AnimationFileLookupSingletonHelper::`scalar deleting destructor'
namespace f4m_1416ea690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AnimationFileLookupSingletonHelper_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationFileLookupSingletonHelper_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AnimationFileLookupSingletonHelper_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416ea690

// @f4 0x1416ea6e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1416ea6f0 {
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1416ea6f0

// @f4 0x1416ea730
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1416ea740 {
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1416ea740

// @f4 0x1416ea7a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:209
namespace f4m_1416ea7b0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1416ea7b0

// @f4 0x1416ea800
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1416ea810 {

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1416ea810

// @f4 0x1416ea840
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1416ea850 {

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1416ea850

// @f4 0x1416ea8d0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier   bstscattertable.h:301
namespace f4m_1416ea8e0 {
struct Bucket
{
    const void* key;
    void* value;
    Bucket* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    Bucket* buckets;
    Bucket* end;
};

Bucket* BSTScatterTableKernel_GetAt_3(const HashTable* table, Bucket* buckets, uint32_t hash, const void* const& key)
{
    Bucket* found = 0;
    if (buckets)
    {
        const size_t index = (table->capacity - 1) & static_cast<size_t>(hash);
        Bucket* bucket = buckets + index;
        if (bucket && bucket->next)
        {
            do
            {
                if (bucket->key == key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket && bucket != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1416ea8e0

// @f4 0x1416ea930
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:301
namespace f4m_1416ea940 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416ea940

// @f4 0x1416ea990
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,   bstscattertable.h:1133
namespace f4m_1416ea9a0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1416ea9a0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1416ea9a0* next;
};

struct HashMap_1416ea9a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1416ea9a0* sentinel;
    uint64_t unk18;
    HashEntry_1416ea9a0* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1416ea9a0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1416ea9a0* found = nullptr;
    if (map->entries) {
        HashEntry_1416ea9a0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1416ea9a0

// @f4 0x1416eaa30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatter   bstscattertable.h:1133
namespace f4m_1416eaa40 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1416eaa40
{
    uint64_t key;
    uint64_t value;
    HashEntry_1416eaa40* next;
};

struct HashMap_1416eaa40
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1416eaa40* sentinel;
    uint64_t unk18;
    HashEntry_1416eaa40* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_1416eaa40* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1416eaa40* found = nullptr;
    if (map->entries) {
        HashEntry_1416eaa40* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1416eaa40

// @f4 0x1416eaad0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier   bstscattertable.h:236
namespace f4m_1416eaae0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1416eaae0

// @f4 0x1416eab30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:236
namespace f4m_1416eab40 {
// One entry of the animation file lookup scatter table: the interned file name, the
// file's animation list and the chain link used by the free-entry search.
// src: PDB 1.10.155 BSTScatterTableEntry<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const *, BSTScatterTableDefaultKVStorage>
struct AnimationFileLookupEntry {
    void* Key;                                  // BSFixedString
    const void* Value;                          // animation list of the file
    AnimationFileLookupEntry* pNext;            // next entry of the bucket chain
};

// The animated-file map itself: bucket count, number of free buckets and where the
// probe for a free bucket starts. The leading gap is taken by the empty traits and
// hash-policy bases.
// src: PDB 1.10.155 BSTScatterTable<BSFixedString, BSTArray<BSFixedString, BSTArrayHeapAllocator> const *>
struct AnimationFileLookupScatterTable {
    unsigned char gap0[4];                      // empty traits and hash policy bases
    unsigned int uiSize;                        // bucket count
    unsigned int uiFree;                        // buckets left to hand out
    unsigned int uiLastFree;                    // probe start of the next search
};

// Hands out the next free bucket, stepping backwards over the buckets that are taken.
// src: PDB 1.10.155 BSTScatterTableKernel<...>::GetNewEntry
AnimationFileLookupEntry* BSTScatterTableKernel_GetNewEntry_2(AnimationFileLookupScatterTable* thisptr, AnimationFileLookupEntry* apTable)
{
    unsigned int uiFree = thisptr->uiFree;
    AnimationFileLookupEntry* result = nullptr;
    if (uiFree != 0)
    {
        unsigned int uiMask = thisptr->uiSize - 1;
        do
        {
            thisptr->uiLastFree = (thisptr->uiLastFree - 1) & uiMask;
            if (apTable[thisptr->uiLastFree].pNext == nullptr)
                result = &apTable[thisptr->uiLastFree];
        } while (result == nullptr);
        thisptr->uiFree = uiFree - 1;
    }
    return result;
}
}   // namespace f4m_1416eab40

// @f4 0x1416eac30
// BSTSingletonSDM<`anonymous namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1416eac40 {
extern unsigned char DAT_145b03170[];
extern void* DAT_145b03168;
void* AnimationFileLookupSingletonHelper_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145b03168 == 0)
    {
        DAT_145b03168 = AnimationFileLookupSingletonHelper_ctor(DAT_145b03170);
    }
}
}   // namespace f4m_1416eac40

// @f4 0x1416eac60
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::AnimationFileLookupSingletonHelper> > >::InitSDM   bstsingleton.h:101
namespace f4m_1416eac70 {
// Creates the animation file lookup singleton helper in its static storage on first use.
struct AnimationFileLookupSingletonHelper;

AnimationFileLookupSingletonHelper* AnimationFileLookupSingletonHelper_ctor(void* storage);

extern AnimationFileLookupSingletonHelper* DAT_145b03168;
extern uint8_t DAT_145b03170;

void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145b03168)
        DAT_145b03168 = AnimationFileLookupSingletonHelper_ctor(&DAT_145b03170);
}
}   // namespace f4m_1416eac70

// @f4 0x1416eacd0
// BSTSingletonSDM<`anonymous namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1416eace0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b03168;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145b03168) {
        DAT_145b03168->Destroy(false);
        DAT_145b03168 = nullptr;
    }
}
}   // namespace f4m_1416eace0

// @f4 0x1416ead00
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::AnimationFileLookupSingletonHelper> > >::KillSDM   bstsingleton.h:128
namespace f4m_1416ead10 {
// `anonymous_namespace'::AnimationFileLookupSingletonHelper: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_AnimationFileLookupSingletonHelper {
public:
    virtual ~Anonymous_namespace_AnimationFileLookupSingletonHelper();
};

extern Anonymous_namespace_AnimationFileLookupSingletonHelper* g_145b03168;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::AnimationFileLookupSingletonHelper>>>
struct Anonymous_namespace_AnimationFileLookupSingletonHelperSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileLookupSingletonHelperSDMBase::KillSDM()
{
    if (g_145b03168) {
        g_145b03168->~Anonymous_namespace_AnimationFileLookupSingletonHelper();
        g_145b03168 = nullptr;
    }
}
}   // namespace f4m_1416ead10

// @f4 0x1416ead30
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier   bstscattertable.h:148
namespace f4m_1416ead40 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1416ead40

// @f4 0x1416ead40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:148
namespace f4m_1416ead50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1416ead50

// @f4 0x1416ead50
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::AnimationFileLookupSingletonHelper>::QBuffer   bstsingleton.h:212
namespace f4m_1416ead60 {
extern char DAT_145b03170;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_145b03170;
}
}   // namespace f4m_1416ead60

// @f4 0x1416ead60
// BSTSingletonSDM<`anonymous namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1416ead70 {
extern void* DAT_145b03168;

void* BSTSingletonSDM_QInstance()
{
    return DAT_145b03168;
}
}   // namespace f4m_1416ead70

// @f4 0x1416ead70
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::AnimationFileLookupSingletonHelper> > >::QInstance   bstsingleton.h:138
namespace f4m_1416ead80 {
extern void* DAT_145b03168;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145b03168;
}
}   // namespace f4m_1416ead80

// @f4 0x1416ead80
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::AnimationFileLookupSingletonHelper,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::AnimationFileLookupSingletonHelper> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1416ead90 {
extern char DAT_145b03168;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145b03168;
}
}   // namespace f4m_1416ead90

// @f4 0x1416ead90
// BSTScatterTableDefaultKVStorage<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *>::QKey   bstscattertable.h:1615
namespace f4m_1416eada0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1416eada0

// @f4 0x1416eada0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *>::QKey   bstscattertable.h:1615
namespace f4m_1416eadb0 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1416eadb0

// @f4 0x1416eadb0
// BSTScatterTableEntry<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1416eadc0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1416eadc0

// @f4 0x1416eadc0
// BSTScatterTableEntry<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1416eadd0 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1416eadd0

// @f4 0x1416eadd0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier   bstscattertable.h:163
namespace f4m_1416eade0 {
extern char DAT_14382c9e0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14382c9e0;
}
}   // namespace f4m_1416eade0

// @f4 0x1416eade0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:163
namespace f4m_1416eadf0 {
extern char DAT_14382c9dc;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14382c9dc;
}
}   // namespace f4m_1416eadf0

// @f4 0x1416eadf0
// BSTScatterTableDefaultKVStorage<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *>::QValue   bstscattertable.h:1616
namespace f4m_1416eae00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1416eae00

// @f4 0x1416eae00
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *>::QValue   bstscattertable.h:1616
namespace f4m_1416eae10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1416eae10

// @f4 0x1416eae10
// BSTScatterTableEntry<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1416eae20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1416eae20

// @f4 0x1416eae20
// BSTScatterTableEntry<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1416eae30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1416eae30

// @f4 0x1416eae30
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,   bstscattertable.h:916
namespace f4m_1416eae40 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1416eae40

// @f4 0x1416eaf40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatter   bstscattertable.h:916
namespace f4m_1416eaf50 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1416eaf50

// @f4 0x1416eb070
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier   bstscattertable.h:370
namespace f4m_1416eb080 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416eb080

// @f4 0x1416eb1c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:370
namespace f4m_1416eb1d0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416eb1d0

// @f4 0x1416eb310
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,   bstscattertable.h:1077
namespace f4m_1416eb320 {
struct HashMap_1416eb320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1416eb320* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1416eb320* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_1416eb320* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1416eb320

// @f4 0x1416eb3a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatter   bstscattertable.h:1077
namespace f4m_1416eb3b0 {
struct HashMap_1416eb3b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1416eb3b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1416eb3b0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1416eb3b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1416eb3b0

// @f4 0x142ae0c70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ae0c80 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ae0c80

// @f4 0x142ae0c80
// `anonymous namespace'::`dynamic initializer for 'EmptyAS''   animationfilelookupsingleton.cpp:30
namespace f4m_142ae0c90 {
extern unsigned char DAT_145b03150[];
extern unsigned char DAT_145b03160[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_EmptyAS();

void init_EmptyAS()
{
    BSTArrayHeapAllocator_ctor(DAT_145b03150);
    BSTArrayBase_ctor(DAT_145b03160);
    atexit_f(destroy_EmptyAS);
}
}   // namespace f4m_142ae0c90

// @f4 0x142ae0cb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae0cc0 {
struct StaticObject_145b03140;
extern StaticObject_145b03140 EmptyIdentifierSC_f;

void SubgraphIdentifier_ctor(StaticObject_145b03140* object, void* argument);

// Start-up initialiser: constructs a static object with a null argument.
void SubgraphDataUtils_init_EmptyIdentifierSC()
{
    SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, NULL);
}
}   // namespace f4m_142ae0cc0

// @f4 0x142ae0cc0
// `anonymous namespace'::`dynamic initializer for 'ProjectFileInfoRootPathSC''   animationfilelookupsingleton.cpp:27
namespace f4m_142ae0cd0 {
class BSFixedString;

extern BSFixedString ProjectFileInfoRootPathSC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ProjectFileInfoRootPathSC();
extern int atexit_f(void (*cleanup)());

void init_ProjectFileInfoRootPathSC()
{
    BSFixedString_ctor(&ProjectFileInfoRootPathSC_f, "Meshes/AnimTextData/AnimationFileData/");
    atexit_f(destroy_ProjectFileInfoRootPathSC);
}
}   // namespace f4m_142ae0cd0

// @f4 0x142bfc6e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfc6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfc6f0

// @f4 0x142bfc6f0
// `anonymous namespace'::`dynamic atexit destructor for 'EmptyAS''
namespace f4m_142bfc700 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* DAT_145b03150;
extern "C" uint32_t DAT_145b03160;

extern "C" void destroy_EmptyAS()
{
    void* data = DAT_145b03150;
    if (data != nullptr) {
        uint32_t size = DAT_145b03160;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&DAT_145b03150)->Deallocate();
        DAT_145b03160 = 0;
    }
    BSTArrayBase_dtor(&DAT_145b03160);
    BSTArrayHeapAllocator_dtor(&DAT_145b03150);
}
}   // namespace f4m_142bfc700

// @f4 0x142bfc760
// `anonymous namespace'::`dynamic atexit destructor for 'ProjectFileInfoRootPathSC''
namespace f4m_142bfc770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ProjectFileInfoRootPathSC_f;
void BSFixedString_dtor(void *object);

void destroy_ProjectFileInfoRootPathSC() { BSFixedString_dtor(&ProjectFileInfoRootPathSC_f); }
}   // namespace f4m_142bfc770
