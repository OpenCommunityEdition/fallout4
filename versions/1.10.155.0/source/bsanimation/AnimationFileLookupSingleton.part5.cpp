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
