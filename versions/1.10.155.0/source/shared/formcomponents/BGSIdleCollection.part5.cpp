#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include "TESObjectREFR.h"
#include <new>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <intrin.h>

// @f4 0x140140520
// BGSIdleCollection::SetPickType   bgsidlecollection.cpp:265
namespace f4m_140140530 {
// Object whose two selectable state bits live in the byte at offset 8.
// Bits 0 and 1 are cleared first, then bit 0 is set for state 1.
struct StateFlags {
    uint64_t reserved;
    uint8_t flags;
};

void BGSIdleCollection_SetPickType(StateFlags* self, int state) {
    self->flags &= 0xFC;
    uint8_t flags = self->flags;
    switch (state) {
    case 1:
        flags |= 1;
        self->flags = flags;
        break;
    default:
        break;
    }
}
}   // namespace f4m_140140530

// @f4 0x140140890
// BGSIdleCollection::HasIdleForActor   bgsidlecollection.cpp:819
namespace f4m_1401408a0 {
class TESIdleForm
{
public:
	bool CheckConditions(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool abForceTest) const;
};

class Actor : public TESObjectREFR
{
public:
	bool CanUseIdle(TESIdleForm* apIdle) const;
};

class BaseFormComponent
{
public:
	virtual ~BaseFormComponent();
};

class BGSIdleCollection : public BaseFormComponent
{
public:
	bool HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef);

	unsigned char cIdleFlags;
	unsigned char cIdleCount;
	TESIdleForm** pIdleArray;
	float fTimerCheckForIdle;
};

// src: PC_PDB_2019 0x1401408a0
bool BGSIdleCollection::HasIdleForActor(Actor* apActor, TESObjectREFR* apTargetRef)
{
	bool bFound = (cIdleCount == 0);
	if (apActor)
	{
		for (int i = 0; i < cIdleCount && !bFound; ++i)
		{
			TESIdleForm* idle = pIdleArray[i];
			if (idle && apActor->CanUseIdle(idle))
			{
				if (idle->CheckConditions(apActor, apTargetRef, true))
				{
					bFound = true;
				}
			}
		}
	}
	return bFound;
}
}   // namespace f4m_1401408a0

// @f4 0x140140980
// BGSIdleCollection::GetIdlesForActor   bgsidlecollection.cpp:847
namespace f4m_140140990 {
// addr: 0x140140990
// src: reasoned from PC_PDB_2019 0x140140990

class Actor;
class TESObjectREFR;

struct TESIdleForm_140140990 {
    char dummy;
};

struct Actor_140140990 {
    char dummy;
};

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c496c8[];

extern "C" bool Actor_CanUseIdle(void* aActor, TESIdleForm_140140990* aIdle);
extern "C" bool TESIdleForm_CheckConditions(TESIdleForm_140140990* aIdle, void* aTarget, TESObjectREFR* aSelf, bool aBool);

struct AllocatorFunctor_140140990 {
    void* vtbl;
    void* allocator;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, AllocatorFunctor_140140990& allocator, uint32_t capacity, uint32_t itemSize);

struct ScrapArray_140140990 {
    void* allocator;
    TESIdleForm_140140990** data;
    uint32_t capacity;
    uint32_t pad014;
    uint32_t size;
};

struct BGSIdleCollection_140140990 {
    char pad00[8];
    unsigned char cIdleFlags;
    unsigned char cIdleCount;
    char pad0a[6];
    TESIdleForm_140140990** pIdleArray;
    float fTimerCheckForIdle;
    char pad1c[4];
};

unsigned int BGSIdleCollection_GetIdlesForActor(BGSIdleCollection_140140990* apCollection, void* apActor,
    TESObjectREFR* apTargetRef, ScrapArray_140140990* apOutIdleArray)
{
    unsigned int count = 0;
    while (true) {
        if (!apActor)
            break;
        for (int i = 0; i < apCollection->cIdleCount; ++i) {
            TESIdleForm_140140990* idle = apCollection->pIdleArray[i];
            if (!idle)
                continue;
            if (!Actor_CanUseIdle(apActor, idle))
                continue;
            if (!TESIdleForm_CheckConditions(idle, apActor, apTargetRef, true))
                continue;
            if (apOutIdleArray) {
                uint32_t capacity = apOutIdleArray->capacity;
                AllocatorFunctor_140140990 functor;
                functor.vtbl = DAT_142c49db8;
                functor.allocator = apOutIdleArray;
                uint32_t index = BSTArrayBase_AddUninitialized(&apOutIdleArray->size, functor, capacity, sizeof(TESIdleForm_140140990*));
                functor.vtbl = DAT_142c496c8;
                if (index != 0xffffffff) {
                    TESIdleForm_140140990** slot = &apOutIdleArray->data[index];
                    if (slot)
                        *slot = idle;
                }
            }
            ++count;
        }
        break;
    }
    return count;
}
}   // namespace f4m_140140990

// @f4 0x140140aa0
// LoadBGSIdleCollectionHelper::LoadIdleArray   bgsidlecollection.cpp:36
namespace f4m_140140ab0 {
class TESIdleForm;

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment) throw();
        ~AutoScrapBuffer() throw();

        void* GetBuffer() const throw() { return buffer; }

    private:
        void* buffer;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    char pad00[0x2b8];
    uint32_t m_actualChunkSize;     // 0x2b8
};

namespace LoadBGSIdleCollectionHelper
{
    void LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray);
}

// src: PC_PDB_2019 0x140140ab0
void LoadBGSIdleCollectionHelper::LoadIdleArray(TESFile* apFile, unsigned char acIdleCountC, TESIdleForm**& arpIdleArray)
{
    if (!arpIdleArray)
        return;
    MemoryManager::AutoScrapBuffer buf((size_t)acIdleCountC * 4, 8);
    uint32_t* ids = (uint32_t*)buf.GetBuffer();
    if (apFile->m_actualChunkSize == (uint32_t)acIdleCountC * 4)
    {
        apFile->GetChunkData(ids, (uint32_t)acIdleCountC * 4);
        for (uint32_t i = 0; i < acIdleCountC; ++i)
            arpIdleArray[i] = (TESIdleForm*)(uint64_t)ids[i];
    }
}
}   // namespace f4m_140140ab0

// @f4 0x1429aab60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429aab70 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429aab70

// @f4 0x1429aab90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429aaba0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429aaba0

// @f4 0x142b572c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b572d0 {
class BSHandleRefObject142b572d0 {
public:
    virtual ~BSHandleRefObject142b572d0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b572d0 {
    BSHandleRefObject142b572d0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b572d0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b572d0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b572d0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b572d0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b572d0
