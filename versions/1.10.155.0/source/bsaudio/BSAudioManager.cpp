#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include <emmintrin.h>
#include <new>
#include "Setting.h"
#include "NiRefObject.h"
#include <windows.h>
#include "MemoryManager.h"
#include <atomic>
#include <stddef.h>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSSimpleList.h"
#include <stdlib.h>
#include <math.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ac8b50
// BSAudioManager::SyncedPlaybackManager::GetSyncFamily   bsaudiomanager.cpp:4184
namespace f4m_141ac8b60 {
class FormTable;
struct EntryFinder { void** result; uint32_t key; };
void BSTArray_ForEach(FormTable* table, EntryFinder* finder);
void* BSAudioManager_SyncedPlaybackManager_GetSyncFamily(FormTable* table, uint32_t key) {
    void* result = 0;
    FormTable* t = table;
    EntryFinder finder = { &result, key };
    BSTArray_ForEach(t, &finder);
    return result;
}
}   // namespace f4m_141ac8b60

// @f4 0x141ac8b90
// BSAudioManager::SyncedPlaybackManager::GetSoundForID   bsaudiomanager.cpp:4203
namespace f4m_141ac8ba0 {
struct HashEntry_141ac8ba0
{
    uint32_t key;                     // 0x00
    char pad04[4];
    void* value;                      // 0x08
    HashEntry_141ac8ba0* next;        // 0x10: null when the slot is empty
};

struct Map_141ac8ba0
{
    char pad00[0x34];
    uint32_t capacity;                // 0x34: power of two
    char pad38[8];
    HashEntry_141ac8ba0* sentinel;    // 0x40
    char pad48[8];
    HashEntry_141ac8ba0* entries;     // 0x50
};

extern Map_141ac8ba0* DAT_145b0d208;
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

inline HashEntry_141ac8ba0* Find_141ac8ba0(Map_141ac8ba0* table, HashEntry_141ac8ba0* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_141ac8ba0* result = 0;
    if (entries)
    {
        HashEntry_141ac8ba0* entry = &entries[hash & (table->capacity - 1)];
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

inline bool Get_141ac8ba0(Map_141ac8ba0* table, const uint32_t& key, void*& out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry_141ac8ba0* found = Find_141ac8ba0(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

void* BSAudioManager_SyncedPlaybackManager_GetSoundForID(void* unused, uint32_t key)
{
    void* value = 0;
    Get_141ac8ba0(DAT_145b0d208, key, value);
    return value;
}
}   // namespace f4m_141ac8ba0

// @f4 0x141ac8c20
// BSAudioManager::SyncedPlaybackManager::PromoteNextBoss   bsaudiomanager.cpp:4215
namespace f4m_141ac8c30 {
class BSISoundCategory;
class BSISoundOutputModel;
class BSIAudioEffectChain;

class BSGameSound {
public:
    virtual ~BSGameSound();

    // MonitorsA: BSTSmallArray<BSAudioMonitor::Request, 3> (0x08..0x2F)
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 vBeamEnd;              // 0x30
    NiPoint3 BackupPosition;        // 0x3C
    uint32_t fileId0;               // 0x48: BSResource::ID File
    uint32_t fileId1;               // 0x4C
    uint32_t fileId2;               // 0x50
    uint32_t fileId3;               // 0x54
    void* pQueuedMessagesHead;      // 0x58: SoundMessageList QueuedMessages
    void* pQueuedMessagesTail;      // 0x60
    void* spSource;                 // 0x68: BSTSmartPointer<BSAudioDataSrcBase>
    const BSISoundCategory* pCategory;       // 0x70
    const BSISoundOutputModel* pOutputModel; // 0x78
    const BSIAudioEffectChain* pEffectChain; // 0x80
    uint64_t uiLastPositionSetTime; // 0x88
    uint32_t uiSoundID;             // 0x90
    uint32_t uiSoundTypeFlags;      // 0x94
    uint32_t uiStateFlags;          // 0x98
    uint32_t uiSourceID;            // 0x9C
    uint32_t uiAlternateID;         // 0xA0
    float fCurrentVolume;           // 0xA4
    float fDistanceToListener;      // 0xA8
    float fInitialFrequencyMult;    // 0xAC
    float fCurrentFreqModifier;     // 0xB0
    uint16_t usStaticAttenuation;   // 0xB4
    uint16_t usSystemAttenuation;   // 0xB6
    uint16_t usDistanceAttenuation; // 0xB8
    uint16_t usFaderAttenuation;    // 0xBA
    uint8_t ucFreqBase;             // 0xBC
    uint8_t ucFreqVariance;         // 0xBD
    uint8_t ucPriority;             // 0xBE
    uint8_t ucMaxDistCoeff;         // 0xBF
    uint8_t ucReverbIndex;          // 0xC0

    bool GetStateFlag(unsigned int auiBit) const {
        return ((uiStateFlags >> auiBit) & 1) != 0;
    }

    void SetStateFlag(unsigned int auiBit, bool abValue) {
        if (abValue) {
            uiStateFlags |= (1u << auiBit);
        } else {
            uiStateFlags &= ~(1u << auiBit);
        }
    }
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union {
        T* pHeap;
        T aLocal[N];
    };
    BSTArrayBase base;

    T* QBuffer() {
        return bLocal ? aLocal : pHeap;
    }

    T& operator[](unsigned int auiIndex) {
        return QBuffer()[auiIndex];
    }

    unsigned int QSize() const {
        return base.size;
    }
};

namespace BSTArrayInternal {

// 4-byte specialization of BSTArrayInternal::SwapItems<T, sizeof(T)>::Swap
template <class T>
void SwapFourByteItems(T* apFirst, T* apSecond)
{
    // Q14: typed pointer locals reproduce the r8/ecx register assignment in the swap
    uint32_t* pFirst = (uint32_t*)apFirst;
    uint32_t* pSecond = (uint32_t*)apSecond;
    uint32_t uiTemp = *pFirst;
    *pFirst = *pSecond;
    *pSecond = uiTemp;
}

}

namespace BSAudioManager {

class SyncedPlaybackManager {
public:
    BSTArrayHeapAllocator syncFamiliesAlloc;
    BSTArrayBase syncFamiliesBase;

private:
    BSGameSound* GetSoundForID(unsigned int auiSoundID);
    bool PromoteNextBoss(BSTSmallArray<unsigned int, 2>& arFamily, BSGameSound& arOldBoss);
};

// src: PC_PDB_2019 0x141ac8c30
bool SyncedPlaybackManager::PromoteNextBoss(BSTSmallArray<unsigned int, 2>& arFamily, BSGameSound& arOldBoss)
{
    bool bPromoted = false;
    unsigned int uiCount = arFamily.QSize();
    unsigned int uiOldBossID = arOldBoss.uiSoundID;
    unsigned int uiNewBossID = 0xFFFFFFFFu;
    unsigned int uiNewBossIndex = 0xFFFFFFFFu;

    for (unsigned int i = 0; i < uiCount && uiNewBossIndex == 0xFFFFFFFFu; ++i) {
        unsigned int uiSoundID = arFamily[i];
        if (uiSoundID != uiOldBossID) {
            BSGameSound* pSound = GetSoundForID(uiSoundID);
            if (pSound->GetStateFlag(7)) {
                uiNewBossID = pSound->uiSoundID;
                uiNewBossIndex = i;
            }
        }
    }

    if (uiNewBossIndex != 0xFFFFFFFFu) {
        bPromoted = true;
        BSTArrayInternal::SwapFourByteItems(&arFamily[uiNewBossIndex], &arFamily[0]);
        if (arOldBoss.GetStateFlag(18)) {
            BSGameSound* pNewBoss = GetSoundForID(uiNewBossID);
            arOldBoss.SetStateFlag(18, false);
            pNewBoss->SetStateFlag(18, true);
        }
    }

    return bPromoted;
}

}
}   // namespace f4m_141ac8c30

// @f4 0x141ac8d50
// BSAudioManager::SyncedPlaybackManager::~SyncedPlaybackManager   bsaudiomanager.cpp:4176
namespace f4m_141ac8d60 {
// Tears down an array: every element is visited by BSTArray_ForEach_2 with an empty functor, the heap block is freed
// (the clear is inlined twice, once from the owner and once from the array), then the count and the allocator are
// destroyed through their placeholder destructors.
struct ElementDestroyer
{
	ElementDestroyer() {}
};

struct ArrayOwner
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase m_base;                // 10

	void Clear()
	{
		if (m_allocator.data)
		{
			m_allocator.Deallocate();
			BSTArrayBase& base = m_base;
			base.size = 0;
		}
	}

	void BSAudioManager_SyncedPlaybackManager_dtor();
};

void BSTArray_ForEach_2(ArrayOwner* a_array, const ElementDestroyer& a_functor);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

void ArrayOwner::BSAudioManager_SyncedPlaybackManager_dtor()
{
	BSTArray_ForEach_2(this, ElementDestroyer());
	Clear();
	Clear();
	BSTArrayBase_dtor(&m_base);
	BSTArrayHeapAllocator_dtor(&m_allocator);
}
}   // namespace f4m_141ac8d60

// @f4 0x141ac8f40
// BSAudioManager::SyncedPlaybackManager::Remove   bsaudiomanager.cpp:4273
namespace f4m_141ac8f50 {
class BSGameSound {
public:
    unsigned char soundData[0x90];
    uint32_t soundID;
};

class MemoryManager {
public:
    void Deallocate(void* block, bool aligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* storage, uint32_t* initState);
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    uint32_t capacity;
};

template <unsigned InlineStorageSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* heapItems;
        unsigned char inlineItems[InlineStorageSize];
    } storage;

    void* GetData() const
    {
        return (capacity & 0x80000000u) ? const_cast<unsigned char*>(storage.inlineItems) : storage.heapItems;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(uint32_t index, uint32_t count)
    {
        const uint32_t remaining = size - index - count;
        const uint32_t moved = remaining < count ? remaining : count;
        const uint32_t source = size - moved;
        MoveItems(this->GetData(), index, source, moved, sizeof(T));
        size -= count;
    }
};

template <class T, unsigned InlineCapacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<InlineCapacity * sizeof(T)>> {
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    static void operator delete(void* block)
    {
        MemoryManager::GetSingleton().Deallocate(block, false);
    }
};

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        const uint32_t remaining = size - index - count;
        const uint32_t moved = remaining < count ? remaining : count;
        const uint32_t source = size - moved;
        MoveItems(data, index, source, moved, sizeof(T));
        size -= count;
    }
};

class BSAudioManager {
public:
    class SyncedPlaybackManager {
    public:
        void Remove(BSGameSound& sound);

    private:
        bool PromoteNextBoss(BSTSmallArray<uint32_t, 2>& family, BSGameSound& removedBoss);

        BSTArray<BSTSmallArray<uint32_t, 2>*, BSTArrayHeapAllocator> families;
    };
};

struct FindSyncFamily {
    BSTSmallArray<uint32_t, 2>*& result;
    uint32_t soundID;

    FindSyncFamily(BSTSmallArray<uint32_t, 2>*& result, uint32_t soundID) : result(result), soundID(soundID)
    {
        result = nullptr;
    }
};

extern "C" int BSTArray_ForEach(BSTArray<BSTSmallArray<uint32_t, 2>*, BSTArrayHeapAllocator>& families, FindSyncFamily& find);

// src: PC_PDB_2019 0x141ac8f50
void BSAudioManager::SyncedPlaybackManager::Remove(BSGameSound& sound)
{
    const uint32_t soundID = sound.soundID;
    BSTSmallArray<uint32_t, 2>* family;
    {
        BSTSmallArray<uint32_t, 2>* found;
        FindSyncFamily find(found, soundID);
        BSTArray_ForEach(families, find);
        family = found;
    }
    if (family) {
        uint32_t memberIndex = uint32_t(-1);
        int32_t i = 0;
        if (family->size) {
            do {
                if (memberIndex != uint32_t(-1)) {
                    break;
                }
                const auto* items = (family->capacity & 0x80000000u)
                                        ? family->storage.inlineItems
                                        : static_cast<const unsigned char*>(family->storage.heapItems);
                if (reinterpret_cast<const uint32_t*>(items)[i] == soundID) {
                    memberIndex = static_cast<uint32_t>(i);
                }
                ++i;
            } while (static_cast<uint32_t>(i) < family->size);
        }

        family->RemoveFast(memberIndex, 1);
        if (static_cast<const BSTArrayBase&>(*family).size == 0) {
            uint32_t familyIndex = uint32_t(-1);
            for (uint32_t i = 0; i < families.size && familyIndex == uint32_t(-1); ++i) {
                if (families[i] == family) {
                    familyIndex = i;
                }
            }

            families.RemoveFast(familyIndex, 1);
            delete family;
        } else if (memberIndex == 0) {
            PromoteNextBoss(*family, sound);
        }
    }
}
}   // namespace f4m_141ac8f50

// @f4 0x141ac9440
// BSAudioManager::SyncedPlaybackManager::HandlePauseUnpause   bsaudiomanager.cpp:4360
namespace f4m_141ac9450 {
// BSAudio/BSAudioManager.cpp
// src: PC_PDB_2019 0x141ac9450

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

class BSGameSound
{
public:
    virtual ~BSGameSound();

    void Pause(bool abFromCategory);
    void UnPause(bool abFromCategory);

    void* unk08;                          // 0x08: BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiPoint3 vBeamEnd;                    // 0x30
    NiPoint3 BackupPosition;              // 0x3c
    void* unk48;                          // 0x48: BSResource::ID File
    void* unk50;
    void* unk58;                          // 0x58: SoundMessageList QueuedMessages
    void* unk60;
    void* spSource;                       // 0x68
    const void* pCategory;                // 0x70
    const void* pOutputModel;             // 0x78
    const void* pEffectChain;             // 0x80
    unsigned __int64 uiLastPositionSetTime;   // 0x88
    unsigned int uiSoundID;               // 0x90
    unsigned int uiSoundTypeFlags;        // 0x94
    unsigned int uiStateFlags;            // 0x98
    unsigned int uiSourceID;              // 0x9c
    unsigned int uiAlternateID;           // 0xa0
    float fCurrentVolume;                 // 0xa4
    float fDistanceToListener;            // 0xa8
    float fInitialFrequencyMult;          // 0xac
    float fCurrentFreqModifier;           // 0xb0
    unsigned short usStaticAttenuation;   // 0xb4
    unsigned short usSystemAttenuation;   // 0xb6
    unsigned short usDistanceAttenuation; // 0xb8
    unsigned short usFaderAttenuation;    // 0xba
    unsigned char ucFreqBase;             // 0xbc
    unsigned char ucFreqVariance;         // 0xbd
    unsigned char ucPriority;             // 0xbe
    unsigned char ucMaxDistCoeff;         // 0xbf
    unsigned char ucReverbIndex;          // 0xc0
};

template <unsigned int T>
class BSTSmallArrayHeapAllocator;

template <>
class BSTSmallArrayHeapAllocator<8>
{
public:
    unsigned int m_uiCapacity;            // 0x00: high bit marks inline storage
    union                                 // 0x08
    {
        void* m_pvHeapData;
        unsigned char m_aucBuffer[8];
    };
};

template <class T, class T1>
class BSTArray;

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    // Q14: pointer-wrapper iterator matches the original register allocation (it in rbx, sound ID in esi, manager in rdi).
    struct iterator
    {
        T* p;
        iterator(T* apPtr) : p(apPtr) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& arOther) const { return p != arOther.p; }
    };

    T* QBuffer()
    {
        return (m_uiCapacity & 0x80000000) ? (T*)m_aucBuffer : (T*)m_pvHeapData;
    }

    bool empty() const { return size == 0; }

    iterator begin() { return iterator(empty() ? nullptr : QBuffer()); }
    iterator end() { return iterator(empty() ? nullptr : QBuffer() + size); }
};

// Closure of the GetSyncFamily search lambda passed to SyncFamilies.ForEach (0x141ad7260).
class lambda_5c0da07845efcd8ae3b243489e475e74
{
public:
    BSTSmallArray<unsigned int, 2>** ppFamily;   // 0x00
    unsigned int uiSoundID;                      // 0x08

    BSContainer::ForEachResult operator()(BSTSmallArray<unsigned int, 2>* apFamily) const;
};

template <class T, class T1>
class BSTArray : public T1, public BSTArrayBase
{
public:
    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& arFunc);
};

class BSAudioManager;

extern BSAudioManager* DAT_145b0d208;   // BSAudioManager* _tManagerInstanceS

class BSAudioManager
{
public:
    static BSAudioManager* GetInstance() { return DAT_145b0d208; }

    struct ActiveSoundEntry
    {
        unsigned int uiSoundID;           // 0x00
        BSGameSound* pSound;              // 0x08
        ActiveSoundEntry* pNext;          // 0x10
    };

    struct ActiveSoundMap
    {
        unsigned int m_uiSize;            // 0x30
        unsigned int m_uiBucketCount;     // 0x34
        ActiveSoundEntry* unk38;
        ActiveSoundEntry* m_pEndEntry;    // 0x40: sentinel terminating each chain
        void* unk48;
        ActiveSoundEntry* m_pBuckets;     // 0x50

        ActiveSoundEntry* Find(unsigned int uiCRC, unsigned int auiSoundID) const
        {
            ActiveSoundEntry* pResult = nullptr;

            if (m_pBuckets)
            {
                ActiveSoundEntry* pEntry = &m_pBuckets[uiCRC & (m_uiBucketCount - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->uiSoundID == auiSoundID)
                        {
                            pResult = pEntry;
                            break;
                        }

                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != m_pEndEntry);
                }
            }

            return pResult;
        }
    };

    class SyncedPlaybackManager
    {
    public:
        bool HandlePauseUnpause(BSGameSound& arSound, bool abPausing, bool abFromCategory);

    private:
        typedef BSTSmallArray<unsigned int, 2> SyncFamily;

        SyncFamily* GetSyncFamily(unsigned int auiSoundID)
        {
            SyncFamily* pFamily = nullptr;
            lambda_5c0da07845efcd8ae3b243489e475e74 kFind = { &pFamily, auiSoundID };
            SyncFamilies.ForEach(kFind);
            return pFamily;
        }

        BSGameSound* GetSoundForID(unsigned int auiSoundID)
        {
            BSAudioManager* pManager = BSAudioManager::GetInstance();
            BSGameSound* pSound = nullptr;
            unsigned int uiCRC;
            BSCRC32::GenerateCRC(uiCRC, auiSoundID, 0);

            BSAudioManager::ActiveSoundEntry* pEntry = pManager->m_SoundTable.Find(uiCRC, auiSoundID);
            if (pEntry)
                pSound = pEntry->pSound;

            return pSound;
        }

        BSTArray<SyncFamily*, BSTArrayHeapAllocator> SyncFamilies;   // 0x00
    };

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    ActiveSoundMap m_SoundTable;          // 0x30
};

bool BSAudioManager::SyncedPlaybackManager::HandlePauseUnpause(BSGameSound& arSound, bool abPausing, bool abFromCategory)
{
    // Q14: __restrict lets pFamily share home slot 0 ([rsp+0x60]) with uiCRC across the dereference *it.
    SyncFamily* __restrict pFamily = GetSyncFamily(arSound.uiSoundID);
    if (pFamily)
    {
        SyncFamily::iterator it = pFamily->begin();
        SyncFamily::iterator itEnd = pFamily->end();
        // Q14: explicit empty/non-empty returns keep the two separate return-true epilogues (+0x135 and +0x159).
        if (it != itEnd)
        {
            do
            {
                BSGameSound* pSound = GetSoundForID(*it);
                if (abPausing)
                    pSound->Pause(abFromCategory);
                else
                    pSound->UnPause(abFromCategory);
                ++it;
            } while (it != itEnd);
            return true;
        }
        return true;
    }

    return false;
}
}   // namespace f4m_141ac9450

// @f4 0x141ac95c0
// BSAudioManager::SyncedPlaybackManager::HandleStop   bsaudiomanager.cpp:4391
namespace f4m_141ac95d0 {
template <class T, unsigned int N>
class BSTSmallArray {
public:
    uint32_t uiCapacity;
    union {
        T* pHeap;
        T kLocal[N];
    };
    uint32_t uiSize;

    T* QData() { return (uiCapacity & 0x80000000) ? kLocal : pHeap; }
    T& operator[](unsigned int i) { return QData()[i]; }
};

typedef BSTSmallArray<unsigned int, 2> SyncFamily;

class BSGameSound;

struct FindFamilyFunctor {
    SyncFamily** ppFamily;
    unsigned int uiSoundID;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool BSTArray_ForEach(FindFamilyFunctor& arFunctor);
};

class BSGameSound {
public:
    void BSGameSound_StopSyncedPlayback(BSGameSound* apBoss);
    void* vtbl00;
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    unsigned int uiSoundID;
};

class BSAudioManager {
public:
    class SyncedPlaybackManager {
    public:
        bool HandleStop(BSGameSound& arSound);
    private:
        bool PromoteNextBoss(SyncFamily& arFamily, BSGameSound& arSound);
        BSGameSound* GetSoundForID(unsigned int auiID);
        SyncFamily* FindFamily(unsigned int auiID) {
            SyncFamily* pFamily = 0;
            FindFamilyFunctor kFunctor = { &pFamily, auiID };
            SyncFamilies.BSTArray_ForEach(kFunctor);
            return pFamily;
        }
        BSTArray<SyncFamily*, BSTArrayHeapAllocator> SyncFamilies;
    };
};

// src: PC_PDB_2019 0x141ac95d0
bool BSAudioManager::SyncedPlaybackManager::HandleStop(BSGameSound& arSound) {
    unsigned int uiID = arSound.uiSoundID;
    SyncFamily* pFamily = FindFamily(uiID);
    bool bResult = false;
    if (pFamily) {
        int iIndex = -1;
        for (unsigned int i = 0; i < pFamily->uiSize && iIndex == -1; ++i) {
            if ((*pFamily)[i] == uiID)
                iIndex = i;
        }
        bool bFailed = false;
        if (iIndex == 0)
            bFailed = !PromoteNextBoss(*pFamily, arSound);
        if (!bFailed) {
            arSound.BSGameSound_StopSyncedPlayback(GetSoundForID((*pFamily)[0]));
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141ac95d0

// @f4 0x141ac9a60
// BSAudioManager::QInstance   bsaudiomanager.cpp:1095
namespace f4m_141ac9a70 {
extern void* DAT_145b0d208;

void* BSAudioManager_QInstance()
{
    return DAT_145b0d208;
}
}   // namespace f4m_141ac9a70

// @f4 0x141ac9a70
// BSAudioManager::QPlatformInstance   bsaudiomanager.cpp:1102
namespace f4m_141ac9a80 {
extern void* DAT_145b0d210;

void* BSAudioManager_QPlatformInstance()
{
    return DAT_145b0d210;
}
}   // namespace f4m_141ac9a80

// @f4 0x141ac9a80
// BSAudioManager::QInitialized   bsaudiomanager.cpp:1109
namespace f4m_141ac9a90 {
extern void* DAT_145b0d208;
extern void* DAT_145b0d210;

bool BSAudioManager_QInitialized()
{
    if (DAT_145b0d208 != 0) {
        if (DAT_145b0d210 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141ac9a90

// @f4 0x141aca2d0
// BSAudioManager::SuspendAudioThread   bsaudiomanager.cpp:1340
namespace f4m_141aca2e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct BackgroundTaskThread {
    char pad00[0x58];
    void* finishedEvent;
    char pad60;
    bool stopped;
};

struct BackgroundTaskOwner {
    char pad000[0x1a0];
    BackgroundTaskThread* thread;
};

extern char NiPoint3_ZERO[];
void BSAudioManager_ComposeMessage(BackgroundTaskOwner* owner, int type, void* arg0, void* arg1, void* arg2, void* arg3, void* callback);

// src: reasoned name (posts a request to the worker thread, then waits on its event)
void BackgroundTaskOwner_PostAndWait(BackgroundTaskOwner* owner)
{
    if (owner->thread && !owner->thread->stopped) {
        BSAudioManager_ComposeMessage(owner, 0x20, 0, 0, 0, 0, NiPoint3_ZERO);
        WaitForSingleObject(owner->thread->finishedEvent, 0xFFFFFFFF);
    }
}
}   // namespace f4m_141aca2e0

// @f4 0x141aca340
// BSAudioManager::ResumeAudioThread   bsaudiomanager.cpp:1350
namespace f4m_141aca350 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

struct Worker_141aca350 {
    char unk00[0x40];
    int active;        // 40
    char unk44[0xc];
    void* semaphore;   // 50
    char unk58[9];
    bool waiting;      // 61
};

struct Object_141aca350 {
    char unk000[0x1a0];
    Worker_141aca350* worker;  // 1a0
};

// src: Windows import (ReleaseSemaphore); wakes the worker once when it is active and waiting. Name unknown.
void BSAudioManager_ResumeAudioThread(const Object_141aca350* object)
{
    Worker_141aca350* worker = object->worker;
    if (worker && worker->active && worker->waiting) {
        ReleaseSemaphore(worker->semaphore, 1, 0);
    }
}
}   // namespace f4m_141aca350

// @f4 0x141aca380
// BSAudioManager::SetAudioThreadSleepTime   bsaudiomanager.cpp:1378
namespace f4m_141aca390 {
// The part's setting at +0x64.  src: reasoned name
struct Part {
    char unknown000[0x64];
    uint32_t setting;
};

// An object with an optional part at +0x1a0.  src: reasoned name
struct Owner {
    char unknown000[0x1a0];
    Part* part;

    void BSAudioManager_SetAudioThreadSleepTime(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::BSAudioManager_SetAudioThreadSleepTime(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_141aca390

// @f4 0x141aca3a0
// BSAudioManager::GetAudioThreadSleepTime   bsaudiomanager.cpp:1385
namespace f4m_141aca3b0 {
struct Obj {
    char m_pad_0x0[0x1a0];
    char* m_value;
};

int BSAudioManager_GetAudioThreadSleepTime(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x64) : 0; }
}   // namespace f4m_141aca3b0

// @f4 0x141aca520
// BSAudioManager::GetSoundHandleByName   bsaudiomanager.cpp:3586
namespace f4m_141aca530 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x228];
    void* m228; // +0x228
};

struct Object2
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

struct StackObj50
{
    void* m0; // +0x0
};

void BSAudioManager_GetSoundHandle(Object*, void*, void*, float, int, void*);

void BSAudioManager_GetSoundHandleByName(Object* apArg1, Object2* apArg2, void* apArg3, float apArg4, int apArg5, void* apArg6)
{
    StackObj50 tmp;
    void* value = apArg1->m228;
    tmp.m0 = 0;
    if (value != 0)
    {
        if ((((unsigned char (*)(void*, void*))value)(apArg3, &tmp)) != 0)
        {
            BSAudioManager_GetSoundHandle(apArg1, apArg2, tmp.m0, apArg4, apArg5, apArg6);
            return;
        }
    }
    apArg2->m0 = 0xffffffff;
    apArg2->m4 = 0x0; apArg2->m4_hi = 0x0;
}
}   // namespace f4m_141aca530

// @f4 0x141aca780
// BSAudioManager::GetSoundHandleFromResolution   bsaudiomanager.cpp:3682
namespace f4m_141aca790 {
struct Request {
    uint8_t unk00[0x14];
    uint32_t type;
};

struct Task {
    uint8_t unk00[0x90];
    uint32_t id;
};

struct TaskHandle {
    uint32_t id;
    uint16_t generation;
    uint16_t unk06;
};

extern volatile long DAT_145b0d218;
extern uint8_t DAT_145b0d280;
extern uint8_t NiPoint3_ZERO;

Task* GetGameSoundFromResolution_f(Request* request, uint32_t flags, uint32_t serial);
void SetInitialMapEntry(uint32_t id, uint32_t type, void* table, void* list);

struct TaskQueue {
    bool BSAudioManager_GetSoundHandleFromResolution(TaskHandle* handle, Request* request, uint32_t flags);
    void BSAudioManager_ComposeMessage(uint32_t message, uint32_t id, void* data, Task* task, void* extra, void* tag);

    uint8_t unk00[0x58];
    uint8_t list[8];
};

// Creates a task for the request and posts its start message.
bool TaskQueue::BSAudioManager_GetSoundHandleFromResolution(TaskHandle* handle, Request* request, uint32_t flags) {
    uint32_t serial = _InterlockedIncrement(&DAT_145b0d218);
    Task* task = GetGameSoundFromResolution_f(request, flags, serial);
    if (task) {
        SetInitialMapEntry(task->id, request->type, &DAT_145b0d280, list);
        BSAudioManager_ComposeMessage(0x16, task->id, 0, task, 0, &NiPoint3_ZERO);
        TaskHandle result;
        result.id = task->id;
        result.generation = 0;
        *handle = result;
    }
    return task != 0;
}
}   // namespace f4m_141aca790

// @f4 0x141acab80
// BSAudioManager::RegisterObjectOutputOverride   bsaudiomanager.cpp:3518
namespace f4m_141acab90 {
class NiAVObject;              // src: PDB 1.10.155
class BSISoundOutputModel;     // src: PDB 1.10.155

// CRC of the object pointer, written to apCRC.  src: PC_PDB_2019 0x141b10830
void BSCRC32_GenerateCRC_2(unsigned int* apCRC, NiAVObject const* apValue, unsigned int auiSeed);

// Value functor that drops the value it replaced.  src: PC_PDB_2019
struct NoOpPreviousValueFunctor {};

// Stores aKey/aValue in the entry the hash selects.  src: PC_PDB_2019 0x141ada930
char BSTScatterTableKernel_SetAt(void* apKernel, void* apEntries, unsigned int auiHash,
                   NiAVObject const* const* apKey, BSISoundOutputModel const* const* apValue,
                   NoOpPreviousValueFunctor* apPreviousValueFunctor);

// Grows the entry table.  src: PC_PDB_2019 0x141ae7200
void BSTScatterTableBase_Rehash(void* apKernel);

// The table a scatter-table map keeps; its kernel follows the map's traits base.
class BSTScatterTableKernel {
public:
    unsigned char ucTraits;   // +0x00
    unsigned int uiSize;      // +0x04
    unsigned int uiFree;      // +0x08
    unsigned int uiLastFree;  // +0x0C
    void* pTerminator;        // +0x10
    void* pvAllocator;        // +0x18
    void* pTable;             // +0x20
};

// src: PC_PDB_2019 (BSTHashMap<Key,Value,BSTDefaultScatterTable>)
template <class Key, class Value>
class BSTHashMap {
public:
    void* pTraits;                 // +0x00
    BSTScatterTableKernel Table;   // +0x08
};

class BSGameSound;    // src: PDB 1.10.155
class BSSoundInfo;    // src: PDB 1.10.155

class BSAudioManager {
public:
    void RegisterObjectOutputOverride(NiAVObject const* apObj, BSISoundOutputModel const* apAlternateOutput);
    // src: PC_PDB_2019 0x141acab90

    int iMessageListIndex;                                     // 0x000
    int iMessageProcessingListIndex;                           // 0x004
    void* pMessages[2];                                        // 0x008
    void* pFreeMessages;                                       // 0x018
    void* pGarbageMessages;                                    // 0x020
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;           // 0x028
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;      // 0x058
    BSTHashMap<unsigned int, void*> MovingRefrMap;             // 0x088
    BSTHashMap<NiAVObject const*, BSISoundOutputModel const*> OutputOverrideMap;  // 0x0B8
};

// The lock the output override map is written under.  src: PC_PDB_2019 (anonymous namespace, 0x145b0d400)
extern BSSpinLock DAT_145b0d400;

void BSAudioManager::RegisterObjectOutputOverride(NiAVObject const* apObj, BSISoundOutputModel const* apAlternateOutput)
{
    if (!apObj)
        return;

    unsigned int uiCRC;
    NoOpPreviousValueFunctor previousValueFunctor;

    NiAVObject const* pObject = apObj;          // the object the hash is taken from
    DAT_145b0d400.Lock();
    BSTScatterTableKernel& table = OutputOverrideMap.Table;
    BSCRC32_GenerateCRC_2(&uiCRC, pObject, 0);
    unsigned int uiHash = uiCRC;                // the hash the table probes with
    while (!BSTScatterTableKernel_SetAt(&table, table.pTable, uiHash, &apObj, &apAlternateOutput, &previousValueFunctor))
        BSTScatterTableBase_Rehash(&table);
    DAT_145b0d400.Unlock();
}
}   // namespace f4m_141acab90

// @f4 0x141acac70
// BSAudioManager::UnRegisterObjectOutputOverride   bsaudiomanager.cpp:3529
namespace f4m_141acac80 {
// Acquires the global lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, unsigned int aUnused);

// Computes the lookup hash into the caller's slot.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aOut, unsigned long long aKey, bool aFlag);

// The global table lock.  src: reasoned name
extern "C" BSSpinLock DAT_145b0d400;

// One chained hash node: key, payload, next link.
// src: reasoned name
struct HashNode
{
    unsigned long long m_uiKey;  // +0x00
    void* m_pValue;              // +0x08
    HashNode* m_pNext;           // +0x10
};

// The chained hash table.
// src: reasoned name
struct HashTable
{
    char pad0[0xC4];
    unsigned int m_uiMask;       // +0xC4
    unsigned int m_uiCount;      // +0xC8
    char padCC[0x04];
    HashNode* m_pSentinel;       // +0xD0
    char padD8[0x08];
    HashNode* m_pBuckets;        // +0xE0
};

// Removes the node holding the key from the table's bucket chain.
// src: reasoned name
void BSAudioManager_UnRegisterObjectOutputOverride(HashTable* self, unsigned long long aKey)
{
    BSSpinLock_Lock(&DAT_145b0d400, 0);

    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, false);

    HashNode* buckets = self->m_pBuckets;
    if (buckets != NULL)
    {
        unsigned int index = hash & (self->m_uiMask - 1);
        HashNode* bucket = &buckets[index];
        if (bucket->m_pNext != NULL)
        {
            HashNode* previous = NULL;
            HashNode* node = bucket;
            do
            {
                if (node->m_uiKey == aKey)
                    goto found;
                previous = node;
                node = node->m_pNext;
            } while (node != self->m_pSentinel);
            goto unlock;

        found:

            HashNode* next = node->m_pNext;
            HashNode* sentinel = self->m_pSentinel;
            if (next == sentinel)
            {
                if (previous != NULL)
                    previous->m_pNext = sentinel;
                node->m_pNext = NULL;
            }
            else
            {
                node->m_pNext = NULL;
                memcpy_s(node, sizeof(HashNode), next, sizeof(HashNode));
                next->m_pNext = NULL;
            }
            ++self->m_uiCount;
        }
    }

unlock:
    uint32_t oldCount = DAT_145b0d400.lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        DAT_145b0d400.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145b0d400.lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145b0d400.lockCount);
    }
}
}   // namespace f4m_141acac80

// @f4 0x141acaed0
// BSAudioManager::GetOPMFrequencyOverride   bsaudiomanager.cpp:4535
namespace f4m_141acaee0 {
struct Member141acaee0 {
    uint64_t value;
};
struct Owner141acaee0 {
    uint8_t pad00[0xf0];
    Member141acaee0 member;   // f0
};
void BSTScatterTableBase_GetAtImpl(Member141acaee0* member, void* const* item);

void BSAudioManager_GetOPMFrequencyOverride(Owner141acaee0* owner, void* item)
{
    BSTScatterTableBase_GetAtImpl(&owner->member, &item);
}
}   // namespace f4m_141acaee0

// @f4 0x141acaf00
// BSAudioManager::SetLocationOverride   bsaudiomanager.cpp:4544
namespace f4m_141acaf10 {
uint64_t BSAudioManager_ComposeMessage(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

void BSAudioManager_SetLocationOverride(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == 0) {
        return;
    }
    BSAudioManager_ComposeMessage(arg1, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x32), 0, 0, arg2, 0, arg3);
    return;
}
}   // namespace f4m_141acaf10

// @f4 0x141acaf40
// BSAudioManager::ClearLocationOverride   bsaudiomanager.cpp:4554
namespace f4m_141acaf50 {
template <int N>
struct F4Skip {
    F4Skip<N / 2> a;
    F4Skip<N - N / 2> b;
};

template <>
struct F4Skip<1> {
    uint8_t x;
};

struct RenderCommand;

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

struct S141acaf50 {
    int32_t m_o0;
    F4Skip<4> s4;
    RenderCommandList* m_o8[1];
    F4Skip<0x1fc> s10;
    uint8_t m_o20c;
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t NiPoint3_ZERO;
RenderCommand* BSAudioManager_AcquireMessage(S141acaf50* a1, uint32_t a2, void* a3, void* a4, void* a5, uint64_t a6, void* a7);

void BSAudioManager_ClearLocationOverride(S141acaf50* a1, void* a2) {
    if (!a2) {
        return;
    }
    if (a1->m_o20c & 1) {
        DAT_145b0d300.Lock(nullptr);
        RenderCommand* cmd = BSAudioManager_AcquireMessage(a1, 0x33, nullptr, nullptr, a2, 0, &NiPoint3_ZERO);
        a1->m_o8[a1->m_o0]->PushBack(cmd);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acaf50

// @f4 0x141acb000
// BSAudioManager::Play   bsaudiomanager.cpp:1458
namespace f4m_141acb010 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char NiPoint3_ZERO[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_Play(uint32_t value);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x8 to the current target while posting is enabled.
void EventSource::BSAudioManager_Play(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = BSAudioManager_AcquireMessage(this, 0x8, value, 0, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace f4m_141acb010

// @f4 0x141acb0c0
// BSAudioManager::PlayAfter   bsaudiomanager.cpp:1464
namespace f4m_141acb0d0 {
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

struct RenderCommand {};
struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t NiPoint3_ZERO;

struct Self141acb0d0 {
    int32_t idx;
    uint32_t unk4;
    RenderCommandList* cmdLists[2];
    uint8_t unk18[0x20c - 0x18];
    uint8_t flags20c;
};

extern RenderCommand* BSAudioManager_AcquireMessage(Self141acb0d0* self, uint32_t op, uint32_t a, uint64_t t, uint64_t b, uint64_t c, void* d);

void BSAudioManager_PlayAfter(Self141acb0d0* self, uint32_t arg2, uint64_t arg3) {
    uint64_t now = GetTickCount64();
    uint64_t t = now + (arg3 < 10000 ? arg3 : 10000);
    if (self->flags20c & 1) {
        DAT_145b0d300.Lock();
        RenderCommand* cmd = BSAudioManager_AcquireMessage(self, 0xc, arg2, t, 0, 0, &NiPoint3_ZERO);
        self->cmdLists[self->idx]->PushBack(cmd);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acb0d0

// @f4 0x141acb190
// BSAudioManager::Pause   bsaudiomanager.cpp:1470
namespace f4m_141acb1a0 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char NiPoint3_ZERO[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_Pause(uint32_t value);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x9 to the current target while posting is enabled.
void EventSource::BSAudioManager_Pause(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = BSAudioManager_AcquireMessage(this, 0x9, value, 0, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace f4m_141acb1a0

// @f4 0x141acb250
// BSAudioManager::UnPause   bsaudiomanager.cpp:1476
namespace f4m_141acb260 {
struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct AttachPoint;
struct AttachRequest;
struct AttachSource;

extern SpinLock DAT_145b0d300;  // lock guarding the attach queue
extern AttachSource NiPoint3_ZERO;

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);
AttachRequest* BSAudioManager_AcquireMessage(void* owner, uint32_t kind, uint32_t value, uint32_t flags, uint64_t first,
                             uint64_t second, AttachSource* source);
void SoundMessageList_AddTail(AttachPoint* point, AttachRequest* request);

struct AttachOwner
{
    int32_t selectedIndex;
    uint32_t unk04;
    AttachPoint* points[0x40];
    uint32_t unk208;
    uint8_t flags;

    void BSAudioManager_UnPause(uint32_t value);
};

void AttachOwner::BSAudioManager_UnPause(uint32_t value)
{
    if (flags & 1)
    {
        BSSpinLock_Lock(&DAT_145b0d300, 0);
        AttachRequest* request = BSAudioManager_AcquireMessage(this, 10, value, 0, 0, 0, &NiPoint3_ZERO);
        SoundMessageList_AddTail(points[selectedIndex], request);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acb260

// @f4 0x141acb310
// BSAudioManager::Stop   bsaudiomanager.cpp:1482
namespace f4m_141acb320 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char NiPoint3_ZERO[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_Stop(uint32_t value);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0xb to the current target while posting is enabled.
void EventSource::BSAudioManager_Stop(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = BSAudioManager_AcquireMessage(this, 0xb, value, 0, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace f4m_141acb320

// @f4 0x141acb530
// BSAudioManager::FadeInPlay   bsaudiomanager.cpp:1668
namespace f4m_141acb540 {
// src: PC_PDB_2019 0x141acb540

extern BSSpinLock DAT_145b0d300;
extern unsigned char NiPoint3_ZERO;

class BSSoundMessage;
class NiAVObject;
class NiPoint3;

struct RenderCommand;
class RenderCommandList {
public:
    void PushBack(RenderCommand* cmd);
};

enum SOUND_MSG {
    SOUND_MSG_6 = 6,
    SOUND_MSG_8 = 8
};

class BSAudioManager {
protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG msg, unsigned int id, long long a3, void* a4, NiAVObject* obj, const NiPoint3& pt);
public:
    int activeIdx;
    unsigned int unk04;
    RenderCommandList* lists[2];
    unsigned char unk18[0x1F4];
    unsigned int flags20C;

    void FadeTo(unsigned int id, unsigned short a2, unsigned short vol, unsigned int a4);
    void FadeInPlay(unsigned int id, unsigned short vol);
};

void BSAudioManager::FadeInPlay(unsigned int id, unsigned short vol) {
    if (flags20C & 1) {
        DAT_145b0d300.Lock(nullptr);
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_6, id, 0, nullptr, nullptr, *reinterpret_cast<const NiPoint3*>(&NiPoint3_ZERO));
        lists[activeIdx]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        DAT_145b0d300.Unlock();
    }
    if (flags20C & 1) {
        DAT_145b0d300.Lock(nullptr);
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_8, id, 0, nullptr, nullptr, *reinterpret_cast<const NiPoint3*>(&NiPoint3_ZERO));
        lists[activeIdx]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        DAT_145b0d300.Unlock();
    }
    FadeTo(id, 0, vol, 0);
}
}   // namespace f4m_141acb540

// @f4 0x141acb670
// BSAudioManager::IsPlaying   bsaudiomanager.cpp:1710
namespace f4m_141acb680 {
struct BSReadWriteLock_141acb680
{
    void BSReadWriteLock_LockForRead() throw();     // LockForRead
    void BSReadWriteLock_UnlockRead() throw();     // UnlockRead

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_141acb680 DAT_145b0d280;

struct Key_141acb680 { uint32_t hash; };
Key_141acb680* BSCRC32_GenerateCRC(Key_141acb680* out, uint32_t id, int flag) throw();

struct Sound_141acb680
{
    char pad[0x24];
    bool flag;      // 0x24
};

struct Entry_141acb680
{
    uint32_t key;               // 0x00
    char pad04[4];
    Sound_141acb680* value;     // 0x08
    Entry_141acb680* next;      // 0x10
};

static Entry_141acb680* Find_141acb680(Entry_141acb680* sentinel, uint32_t mask, Entry_141acb680* table, uint32_t hash, uint32_t key)
{
    Entry_141acb680* result = 0;
    if (table)
    {
        Entry_141acb680* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

class BSAudioManager
{
public:
    bool IsPlaying(unsigned int auiSoundID) const;
    uint32_t BSAudioManager_GetMultisoundMasterID() const throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry_141acb680* sentinel;     // 0x70
    char pad78[8];
    Entry_141acb680* entries;      // 0x80
};

// src: PC_PDB_2019 0x141acb680
bool BSAudioManager::IsPlaying(unsigned int auiSoundID) const
{
    uint32_t id = BSAudioManager_GetMultisoundMasterID();
    DAT_145b0d280.BSReadWriteLock_LockForRead();
    Key_141acb680 k;
    BSCRC32_GenerateCRC(&k, id, 0);
    Entry_141acb680* found = Find_141acb680(sentinel, mask, entries, k.hash, id);
    bool result;
    if (found && found->value && found->value->flag)
        result = true;
    else
        result = false;
    DAT_145b0d280.BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace f4m_141acb680

// @f4 0x141acb7d0
// BSAudioManager::GetSoundType   bsaudiomanager.cpp:1732
namespace f4m_141acb7e0 {
struct LookupValue {
    uint8_t pad[0x1c];
    uint32_t result; // +0x1c
};

struct LookupEntry {
    uint32_t key;        // +0
    LookupValue* value;  // +8
    LookupEntry* next;   // +0x10
};

struct LookupTable {
    uint8_t pad0[0x64];
    uint32_t capacity;       // +0x64
    uint8_t pad1[4];
    LookupEntry* sentinel;   // +0x70
    uint8_t pad2[8];
    LookupEntry* entries;    // +0x80
};

struct LookupLock;
extern LookupLock DAT_145b0d280;
extern uint32_t BSAudioManager_GetMultisoundMasterID(LookupTable* table);
extern void BSReadWriteLock_LockForRead(LookupLock* lock);
extern void BSReadWriteLock_UnlockRead(LookupLock* lock);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline LookupEntry* Find(LookupTable* table, uint32_t key, uint32_t hash)
{
    if (table->entries) {
        LookupEntry* e = &table->entries[(uint64_t)hash & (table->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) return e;
                e = e->next;
            } while (e && e != table->sentinel);
        }
    }
    return 0;
}
static inline uint32_t FindResult(LookupTable* table, uint32_t key, uint32_t hash)
{
    LookupEntry* found = Find(table, key, hash);
    LookupValue* value = 0;
    if (found) value = found->value;
    if (value) return value->result;
    return 0;
}
uint32_t BSAudioManager_GetSoundType(LookupTable* table)
{
    uint32_t key = BSAudioManager_GetMultisoundMasterID(table);
    BSReadWriteLock_LockForRead(&DAT_145b0d280);
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    uint32_t result = FindResult(table, key, hash);
    BSReadWriteLock_UnlockRead(&DAT_145b0d280);
    return result;
}
}   // namespace f4m_141acb7e0

// @f4 0x141acbaf0
// BSAudioManager::SetSoundCategory   bsaudiomanager.cpp:1745
namespace f4m_141acbb00 {
uint64_t BSAudioManager_ComposeMessage(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

extern unsigned char NiPoint3_ZERO[];

void BSAudioManager_SetSoundCategory(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg3 == 0) {
        return;
    }
    BSAudioManager_ComposeMessage(arg1, 0x2a, static_cast<uint32_t>(arg2), static_cast<uint32_t>(static_cast<uint16_t>(arg4)), arg3, 0, reinterpret_cast<uintptr_t>(NiPoint3_ZERO));
    return;
}
}   // namespace f4m_141acbb00

// @f4 0x141acbb30
// BSAudioManager::SetSoundOutputModel   bsaudiomanager.cpp:1787
namespace f4m_141acbb40 {
uint64_t BSAudioManager_ComposeMessage(uint64_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t, uint64_t);

extern unsigned char NiPoint3_ZERO[];

void BSAudioManager_SetSoundOutputModel(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        return;
    }
    BSAudioManager_ComposeMessage(arg1, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2b), static_cast<uint32_t>(arg2), 0, arg3, 0, reinterpret_cast<uintptr_t>(NiPoint3_ZERO));
    return;
}
}   // namespace f4m_141acbb40

// @f4 0x141acbb70
// BSAudioManager::SetEffectChain   bsaudiomanager.cpp:1796
namespace f4m_141acbb80 {
struct RenderQueue;
struct RenderCommand;

struct RenderContext
{
    int32_t activeQueue;
    RenderQueue* queues[64];
    uint32_t queuedCommandCount;
    uint32_t flags;

    void BSAudioManager_SetEffectChain(uint32_t type, const void* data);
};

extern uint32_t DAT_145b0d300;
extern long DAT_145b0d304;
extern const char NiPoint3_ZERO[];

void BSSpinLock_Lock(uint32_t* lock, int32_t spinCount);
RenderCommand* BSAudioManager_AcquireMessage(RenderContext* context, size_t size, uint32_t type,
                             uint32_t options, const void* data, const void* userContext, const char* label);
void SoundMessageList_AddTail(RenderQueue* queue, RenderCommand* command);

inline void ReleaseQueueLock()
{
    uint32_t count = DAT_145b0d304;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145b0d300 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b0d304, 0, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145b0d304);
    }
}

void RenderContext::BSAudioManager_SetEffectChain(uint32_t type, const void* data)
{
    if (flags & 1)
    {
        BSSpinLock_Lock(&DAT_145b0d300, 0);
        RenderCommand* command = BSAudioManager_AcquireMessage(this, 0x2c, type, 0, data, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(queues[activeQueue], command);
        ReleaseQueueLock();
    }
}
}   // namespace f4m_141acbb80

// @f4 0x141acbc20
// BSAudioManager::GetVolume   bsaudiomanager.cpp:1700
namespace f4m_141acbc30 {
struct BSReadWriteLock_141acbc30
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_141acbc30 DAT_145b0d280;

struct Key_141acbc30 { uint32_t hash; };
Key_141acbc30* BSCRC32_GenerateCRC(Key_141acbc30* out, uint32_t id, int flag) throw();

struct Value_141acbc30
{
    char pad[0x14];
    float result;        // 0x14
};

struct Entry_141acbc30
{
    uint32_t key;               // 0x00
    char pad04[4];
    Value_141acbc30* value;     // 0x08
    Entry_141acbc30* next;      // 0x10
};

static Entry_141acbc30* Find_141acbc30(Entry_141acbc30* sentinel, uint32_t mask, Entry_141acbc30* table, uint32_t hash, uint32_t key)
{
    Entry_141acbc30* result = 0;
    if (table)
    {
        Entry_141acbc30* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

class Owner_141acbc30
{
public:
    float BSAudioManager_GetVolume() throw();
    uint32_t BSAudioManager_GetMultisoundMasterID() throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry_141acbc30* sentinel;     // 0x70
    char pad78[8];
    Entry_141acbc30* entries;      // 0x80
};

float Owner_141acbc30::BSAudioManager_GetVolume() throw()
{
    uint32_t id = BSAudioManager_GetMultisoundMasterID();
    DAT_145b0d280.BSReadWriteLock_LockForRead();
    Key_141acbc30 k;
    BSCRC32_GenerateCRC(&k, id, 0);
    Entry_141acbc30* found = Find_141acbc30(sentinel, mask, entries, k.hash, id);
    float result;
    if (found && found->value)
        result = found->value->result;
    else
        result = 0.0f;
    DAT_145b0d280.BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace f4m_141acbc30

// @f4 0x141acbcd0
// BSAudioManager::SetVolume   bsaudiomanager.cpp:1561
namespace f4m_141acbce0 {
struct RenderCommand;

struct RenderCommandList {
    void PushBack(RenderCommand* cmd);
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t NiPoint3_ZERO;
extern RenderCommand* BSAudioManager_AcquireMessage(void* ctx, uint32_t a1, uint32_t a2, int64_t a3, uint64_t a4, uint64_t a5, void* a6);

struct Class_141acbce0 {
    int32_t m_o00;
    uint32_t m_o04;
    RenderCommandList* m_o08[64];
    uint8_t m_o208[4];
    uint32_t m_o20c;

    void BSAudioManager_SetVolume(uint32_t arg1, float arg2);
};

void Class_141acbce0::BSAudioManager_SetVolume(uint32_t arg1, float arg2) {
    if ((m_o20c & 1) == 0) {
        return;
    }
    DAT_145b0d300.Lock(0);
    int32_t ms = (int32_t)(arg2 * 1000.0f);
    RenderCommand* cmd = BSAudioManager_AcquireMessage(this, 0xd, arg1, (int64_t)ms, 0, 0, &NiPoint3_ZERO);
    m_o08[m_o00]->PushBack(cmd);
    DAT_145b0d300.Unlock();
}
}   // namespace f4m_141acbce0

// @f4 0x141acc150
// BSAudioManager::SetFrequencyVariance   bsaudiomanager.cpp:1512
namespace f4m_141acc160 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t threadId);
extern "C" void* BSAudioManager_AcquireMessage(void* self, uint32_t a, uint32_t b, uint32_t c, void* d, void* e, void* f);
extern "C" void SoundMessageList_AddTail(void* a, void* b);
extern "C" BSSpinLock DAT_145b0d300;
extern "C" volatile long DAT_145b0d304;
extern "C" void* NiPoint3_ZERO;

struct Cls_141acc160 {
    uint8_t unk00[0x20c];
    uint8_t flags20c;
};

extern "C" void BSAudioManager_SetFrequencyVariance(Cls_141acc160* self, uint32_t a, uint8_t b)
{
    if ((self->flags20c & 1) == 0) {
        return;
    }
    BSSpinLock_Lock(&DAT_145b0d300, 0);
    void* r = BSAudioManager_AcquireMessage(self, 0x10, a, b, nullptr, nullptr, &NiPoint3_ZERO);
    int32_t idx = *reinterpret_cast<int32_t*>(self);
    void* slot = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
    SoundMessageList_AddTail(slot, r);
    long old = DAT_145b0d304;
    if (old - 1 == 0) {
        DAT_145b0d300.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b0d304, 0, old);
    } else {
        _InterlockedDecrement(&DAT_145b0d304);
    }
}
}   // namespace f4m_141acc160

// @f4 0x141acc210
// BSAudioManager::GetDuration   bsaudiomanager.cpp:1689
namespace f4m_141acc220 {
class BSReadWriteLock
{
public:
	void BSReadWriteLock_LockForRead() throw();  // lock for reading
	void BSReadWriteLock_UnlockRead() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSReadLockGuard
{
	explicit BSReadLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->BSReadWriteLock_LockForRead(); }
	~BSReadLockGuard() { lock->BSReadWriteLock_UnlockRead(); }

	BSReadWriteLock* lock;
};

extern BSReadWriteLock DAT_145b0d280;

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed) throw();  // CRC32 of the key

struct NamedObject
{
	uint64_t unk00;  // 00
	void*    data;   // 08
};

struct MapEntry
{
	uint32_t     key;    // 00
	uint32_t     pad04;  // 04
	NamedObject* value;  // 08
	MapEntry*    next;   // 10
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct ObjectMap
{
	MapIterator find(uint32_t a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(uint32_t a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint32_t  unk00;     // 00
	uint32_t  capacity;  // 04
	uint32_t  unk08;     // 08
	uint32_t  unk0C;     // 0C
	MapEntry* sentinel;  // 10
	uint64_t  unk18;     // 18
	MapEntry* entries;   // 20
};

// src: reasoned - under the registry read lock, the data of the object registered for this owner's id.
struct RegisteredOwner
{
	uint32_t BSAudioManager_GetMultisoundMasterID() throw();  // registry id
	void* BSAudioManager_GetDuration();

	uint8_t   unk00[0x60];
	ObjectMap objects;  // 60
};

void* RegisteredOwner::BSAudioManager_GetDuration()
{
	uint32_t key = BSAudioManager_GetMultisoundMasterID();
	BSReadLockGuard guard(&DAT_145b0d280);
	MapIterator it = objects.find(key);
	if (it.entry && it.entry->value)
		return it.entry->value->data;
	return 0;
}
}   // namespace f4m_141acc220

// @f4 0x141acc2c0
// BSAudioManager::SetPosition   bsaudiomanager.cpp:1519
namespace f4m_141acc2d0 {
void BSAudioManager_ComposeMessage(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x13 for the id with the pointer. Name unknown.
void BSAudioManager_SetPosition(void* manager, unsigned int id, void* pointer)
{
    BSAudioManager_ComposeMessage(manager, 0x13, id, 0, 0, 0, pointer);
}
}   // namespace f4m_141acc2d0

// @f4 0x141acc2f0
// BSAudioManager::SetBeamEnd   bsaudiomanager.cpp:1525
namespace f4m_141acc300 {
void BSAudioManager_ComposeMessage(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x14 for the id with the pointer. Name unknown.
void BSAudioManager_SetBeamEnd(void* manager, unsigned int id, void* pointer)
{
    BSAudioManager_ComposeMessage(manager, 0x14, id, 0, 0, 0, pointer);
}
}   // namespace f4m_141acc300

// @f4 0x141acc320
// BSAudioManager::SetStaticAttenuation   bsaudiomanager.cpp:1496
namespace f4m_141acc330 {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" void* BSAudioManager_AcquireMessage(void* self, uint32_t a, uint32_t b, uint32_t c, uint64_t d, uint64_t e, void* f);
extern "C" void SoundMessageList_AddTail(void* self, void* cmd);
extern "C" BSSpinLock DAT_145b0d300;
extern "C" volatile long DAT_145b0d304;
extern "C" uint8_t NiPoint3_ZERO;

struct Cls_141acc330 {
    uint8_t unk00[0x20c];
    uint8_t unk20c;
};

extern "C" void BSAudioManager_SetStaticAttenuation(Cls_141acc330* self, uint32_t a, uint16_t b)
{
    uint16_t count = 0x2710;
    if (b < count) {
        count = b;
    }
    if ((self->unk20c & 1) != 0) {
        BSSpinLock_Lock(&DAT_145b0d300, 0);
        void* cmd = BSAudioManager_AcquireMessage(self, 0x15, a, count, 0, 0, &NiPoint3_ZERO);
        int32_t idx = *reinterpret_cast<int32_t*>(self);
        void* list = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
        SoundMessageList_AddTail(list, cmd);
        long old = DAT_145b0d304;
        if (old - 1 == 0) {
            DAT_145b0d300.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&DAT_145b0d304, 0, old);
        } else {
            _InterlockedDecrement(&DAT_145b0d304);
        }
    }
}
}   // namespace f4m_141acc330

// @f4 0x141acc3e0
// BSAudioManager::IsValid   bsaudiomanager.cpp:1677
namespace f4m_141acc3f0 {
extern unsigned char DAT_145b0d280[];
int BSAudioManager_GetMultisoundMasterID();
void BSCRC32_GenerateCRC(__int64, int, int);
void BSReadWriteLock_LockForRead(__int64);
void BSReadWriteLock_UnlockRead(__int64);

int BSAudioManager_IsValid(__int64 a0)
{
    __int64 v1003;
    unsigned int v1008;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1032;
    unsigned int v1033;
    unsigned int v1034;
    __int64 v1048;
    unsigned int v1049;
    __int64 v1050;
    int v_lh0;
    __int64 v1051;
    __int64 v1041;
    __int64 v1052;
    __int64 v1053;
    unsigned char v1054;
    __int64 v1055;
    unsigned int v1069;
    __int64 v1072;
    __int64 t6;
    __int64 t7;
    v1003 = (__int64)((__int64)(a0));
    v1008 = (int)BSAudioManager_GetMultisoundMasterID();
    v1017 = (__int64)((__int64)DAT_145b0d280);
    v1018 = (unsigned int)(v1008);
    BSReadWriteLock_LockForRead((__int64)(v1017));
    v1032 = (__int64)((__int64)&v_lh0);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (unsigned int)(v1018);
    BSCRC32_GenerateCRC((__int64)(v1032), (int)((int)(v1034)), (int)((int)(v1033)));
    v1048 = (__int64)(*(__int64*)((char*)(v1003) + 128));
    if (v1048 != (__int64)0) {
        v1049 = (unsigned int)(*(int*)((char*)(v1003) + 100));
        v1050 = (unsigned int)(v_lh0);
        v1051 = (unsigned int)(v1049 - (unsigned int)1);
        v1041 = (__int64)(v1051 & v1050);
        t6 = (__int64)(v1041 << (int)1);
        v1052 = (__int64)(v1041 + t6);
        t7 = (__int64)(v1052 << (int)3);
        v1053 = (__int64)(v1048 + t7);
        if (v1053 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1053) + 16) != (__int64)0) {
                L141acc450:;
                if ((int)*(int*)((char*)(v1053)) == (int)(v1018)) goto L141acc47f;
                v1053 = (__int64)(*(__int64*)((char*)(v1053) + 16));
                if (v1053 != (__int64)0) {
                    if (v1053 != (__int64)*(__int64*)((char*)(v1003) + 112)) goto L141acc450;
                }
            }
        }
    }
    L141acc463:;
    v1054 = (unsigned char)((unsigned char)0);
    L141acc465:;
    v1055 = (__int64)((__int64)DAT_145b0d280);
    BSReadWriteLock_UnlockRead((__int64)(v1055));
    v1069 = (unsigned int)(v1054);
    return (int)((int)(v1069));
    L141acc47f:;
    if (v1053 <= (__int64)0 && v1053 >= (__int64)0) goto L141acc463;
    v1072 = (__int64)(*(__int64*)((char*)(v1053) + 8));
    if (v1072 == (__int64)0) goto L141acc463;
    if ((int)*(int*)((char*)(v1072) + 24) != (int)(v1018)) goto L141acc463;
    v1054 = (unsigned char)((unsigned char)1);
    goto L141acc465;
}
}   // namespace f4m_141acc3f0

// @f4 0x141acc490
// BSAudioManager::Release   bsaudiomanager.cpp:1534
namespace f4m_141acc4a0 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char NiPoint3_ZERO[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_Release(uint32_t value, bool option);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x18 to the current target while posting is enabled.
void EventSource::BSAudioManager_Release(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = BSAudioManager_AcquireMessage(this, 0x18, value, option, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace f4m_141acc4a0

// @f4 0x141acc550
// BSAudioManager::NonForwardingRelease   bsaudiomanager.cpp:1541
namespace f4m_141acc560 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char NiPoint3_ZERO[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_NonForwardingRelease(uint32_t value, bool option);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x19 to the current target while posting is enabled.
void EventSource::BSAudioManager_NonForwardingRelease(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = BSAudioManager_AcquireMessage(this, 0x19, value, option, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace f4m_141acc560

// @f4 0x141acc610
// BSAudioManager::SetCompletionCallback   bsaudiomanager.cpp:1551
namespace f4m_141acc620 {
extern char NiPoint3_ZERO[];
void BSAudioManager_ComposeMessage(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, void*);

void BSAudioManager_SetCompletionCallback(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSAudioManager_ComposeMessage(auiArg0, 0x24, (unsigned int)auiArg1, auiArg3, auiArg2, 0, NiPoint3_ZERO);
}
}   // namespace f4m_141acc620

// @f4 0x141acc650
// BSAudioManager::SetObjectToFollow   bsaudiomanager.cpp:1590
namespace f4m_141acc660 {
struct Obj_141acc660 {
    int32_t idx;
    uint32_t unk04;
    void* lists[2];
    uint8_t unk18[0x1f4];
    uint32_t flags20c;
};

extern "C" {
extern BSSpinLock DAT_145b0d300;
extern uint8_t NiPoint3_ZERO;
void* BSAudioManager_AcquireMessage(Obj_141acc660* self, uint32_t type, uint32_t a, uint32_t b, uint64_t z, void* c, void* d);
void SoundMessageList_AddTail(void* list, void* cmd);
}

void BSAudioManager_SetObjectToFollow(Obj_141acc660* self, uint32_t a, void* c) {
    if (self->flags20c & 1) {
        DAT_145b0d300.Lock();
        void* cmd = BSAudioManager_AcquireMessage(self, 0x1c, a, 0, 0, c, &NiPoint3_ZERO);
        SoundMessageList_AddTail(self->lists[self->idx], cmd);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141acc660

// @f4 0x141acc710
// BSAudioManager::ClearFollowedObject   bsaudiomanager.cpp:1597
namespace f4m_141acc720 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char NiPoint3_ZERO[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_ClearFollowedObject(uint32_t value);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x1d to the current target while posting is enabled.
void EventSource::BSAudioManager_ClearFollowedObject(uint32_t value)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = BSAudioManager_AcquireMessage(this, 0x1d, value, 0, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace f4m_141acc720

// @f4 0x141acc7d0
// BSAudioManager::FollowedObjectSwap   bsaudiomanager.cpp:1605
namespace f4m_141acc7e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();

// Holds a spin lock for the lifetime of the scope.
struct ScopedSpinLock
{
    BSSpinLock* lock;

    explicit ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t NiPoint3_ZERO;

struct Message;
struct OutputTarget;

// Logger with one output per mode, a current mode index first and an enabled bit at 0x20c.
struct Logger
{
    int32_t mode;
    uint32_t pad04;
    OutputTarget* outputs[0x40];  // 0x08
    uint8_t pad208[4];
    uint32_t flags;               // 0x20c

    void BSAudioManager_FollowedObjectSwap(void* first, void* second);
};

Message* BSAudioManager_AcquireMessage(Logger* logger, uint32_t kind, void* arg2, void* arg3, void* first, void* second, void* context) throw();
void SoundMessageList_AddTail(OutputTarget* target, Message* message) throw();

// When enabled, formats the message under the global lock and sends it to the current output.
void Logger::BSAudioManager_FollowedObjectSwap(void* first, void* second)
{
    if (flags & 1)
    {
        ScopedSpinLock locker(&DAT_145b0d300);
        Message* message = BSAudioManager_AcquireMessage(this, 0x1f, 0, 0, first, second, &NiPoint3_ZERO);
        SoundMessageList_AddTail(outputs[mode], message);
    }
}
}   // namespace f4m_141acc7e0

// @f4 0x141acc890
// BSAudioManager::Seek   bsaudiomanager.cpp:1613
namespace f4m_141acc8a0 {
// The global lock word and its waiter count.  src: reasoned names
extern "C" int32_t DAT_145b0d300;
extern "C" volatile long DAT_145b0d304;

// The event descriptor global placed in the stack argument.  src: reasoned name
extern "C" char NiPoint3_ZERO[];

// Acquires the global lock.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, int32_t flag);

// Builds and dispatches the event.  src: traced callee
extern "C" void* BSAudioManager_AcquireMessage(void* self, int32_t kind, int32_t arg2,
                               void* arg3, void* a5, void* a6, void* a7);

// Consumes the dispatched event.  src: traced callee
extern "C" void SoundMessageList_AddTail(void* target, void* event);

// The dispatcher object.  src: reasoned name
struct Dispatcher {
    int32_t field0;        // 0x000
    uint8_t pad04[0x04];   // 0x004
    void* slots[0x40];     // 0x008
    uint8_t pad208[0x04];  // 0x208
    uint8_t flag20c;       // 0x20c
};

// Dispatches the event while the flag is set, then releases the lock.
// src: reasoned name
void BSAudioManager_Seek(Dispatcher* self, int32_t arg2, void* arg3)
{
    if ((self->flag20c & 1) == 0)
        return;

    BSSpinLock_Lock(&DAT_145b0d300, 0);

    void* event = BSAudioManager_AcquireMessage(self, 0x25, arg2, arg3, NULL, NULL, NiPoint3_ZERO);
    SoundMessageList_AddTail(self->slots[self->field0], event);

    long old = DAT_145b0d304;
    if (old - 1 == 0) {
        DAT_145b0d300 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145b0d304, 0, old);
    } else {
        _InterlockedDecrement(&DAT_145b0d304);
    }
}
}   // namespace f4m_141acc8a0

// @f4 0x141acc940
// BSAudioManager::GetPlaybackPosition   bsaudiomanager.cpp:1622
namespace f4m_141acc950 {
struct BSReadWriteLock_141acc950
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_141acc950 DAT_145b0d280;

struct Key_141acc950 { uint32_t hash; };
Key_141acc950* BSCRC32_GenerateCRC(Key_141acc950* out, uint32_t id, int flag) throw();

struct Value_141acc950
{
    char pad[0x20];
    uint32_t result;     // 0x20
};

struct Entry_141acc950
{
    uint32_t key;               // 0x00
    char pad04[4];
    Value_141acc950* value;     // 0x08
    Entry_141acc950* next;      // 0x10
};

static Entry_141acc950* Find_141acc950(Entry_141acc950* sentinel, uint32_t mask, Entry_141acc950* table, uint32_t hash, uint32_t key)
{
    Entry_141acc950* result = 0;
    if (table)
    {
        Entry_141acc950* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

class Owner_141acc950
{
public:
    uint32_t BSAudioManager_GetPlaybackPosition() throw();
    uint32_t BSAudioManager_GetMultisoundMasterID() throw();

    char pad00[0x64];
    uint32_t mask;                 // 0x64
    char pad68[8];
    Entry_141acc950* sentinel;     // 0x70
    char pad78[8];
    Entry_141acc950* entries;      // 0x80
};

uint32_t Owner_141acc950::BSAudioManager_GetPlaybackPosition() throw()
{
    uint32_t id = BSAudioManager_GetMultisoundMasterID();
    DAT_145b0d280.BSReadWriteLock_LockForRead();
    Key_141acc950 k;
    BSCRC32_GenerateCRC(&k, id, 0);
    Entry_141acc950* found = Find_141acc950(sentinel, mask, entries, k.hash, id);
    uint32_t result;
    if (found && found->value)
        result = found->value->result;
    else
        result = 0;
    DAT_145b0d280.BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace f4m_141acc950

// @f4 0x141accab0
// BSAudioManager::InvalidateAudioSourceID   bsaudiomanager.cpp:1639
namespace f4m_141accac0 {
extern BSSpinLock DAT_145b0d300;
extern const void* NiPoint3_ZERO;

typedef long volatile AtomicLong;

void BSSpinLock_Lock(BSSpinLock* lock, unsigned int pauseAttempts);
void* BSAudioManager_AcquireMessage(void* self, unsigned int size, unsigned int value, void* first, void* second, void* third, const void* data);
void SoundMessageList_AddTail(void* list, void* node);

// Appends a node to the list selected by the index at offset 0, under the global lock.
// src: reasoned from the lock pair and the list link.
class ListOwner {
public:
    int32_t index;
    void BSAudioManager_InvalidateAudioSourceID(unsigned int value);
};

void ListOwner::BSAudioManager_InvalidateAudioSourceID(unsigned int value) {
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<unsigned char*>(this) + 0x20c) & 1) == 0)
        return;

    BSSpinLock_Lock(&DAT_145b0d300, 0);

    void* node = BSAudioManager_AcquireMessage(this, 0x28, value, 0, 0, 0, &NiPoint3_ZERO);
    int32_t slot = index;
    void* list = reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(this) + 8)[slot];
    SoundMessageList_AddTail(list, node);

    unsigned int count = DAT_145b0d300.lockCount;
    if (count - 1 == 0) {
        DAT_145b0d300.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((AtomicLong*)&DAT_145b0d300.lockCount, 0, static_cast<long>(count));
    } else {
        _InterlockedDecrement((AtomicLong*)&DAT_145b0d300.lockCount);
    }
}
}   // namespace f4m_141accac0

// @f4 0x141accb70
// BSAudioManager::SetPriority   bsaudiomanager.cpp:1647
namespace f4m_141accb80 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char NiPoint3_ZERO[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_SetPriority(uint32_t value, bool option);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x27 to the current target while posting is enabled.
void EventSource::BSAudioManager_SetPriority(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = BSAudioManager_AcquireMessage(this, 0x27, value, option, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace f4m_141accb80

// @f4 0x141acccf0
// BSAudioManager::SetReverbIndex   bsaudiomanager.cpp:1829
namespace f4m_141accd00 {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// The lock that guards every event post.  src: reasoned name
extern BSSpinLock DAT_145b0d300;
// src: reasoned name
extern char NiPoint3_ZERO[];

// src: reasoned name
struct EventTarget;

// An event source with per-slot targets.  src: reasoned name
struct EventSource {
    int current;
    uint32_t unknown004;
    EventTarget* targets[0x40];
    char unknown208[4];
    uint8_t flags;

    void BSAudioManager_SetReverbIndex(uint32_t value, bool option);
};

void* BSAudioManager_AcquireMessage(EventSource* source, int type, uint32_t value, uint32_t option, void* a, void* b, void* c) throw();
void SoundMessageList_AddTail(EventTarget* target, void* event) throw();

// Posts an event of type 0x2d to the current target while posting is enabled.
void EventSource::BSAudioManager_SetReverbIndex(uint32_t value, bool option)
{
    if (flags & 1) {
        AutoLock guard(&DAT_145b0d300);
        void* event = BSAudioManager_AcquireMessage(this, 0x2d, value, option, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(targets[current], event);
    }
}
}   // namespace f4m_141accd00

// @f4 0x141accdb0
// BSAudioManager::StopMovingSounds   bsaudiomanager.cpp:1488
namespace f4m_141accdc0 {
extern char NiPoint3_ZERO[];
void BSAudioManager_ComposeMessage(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, void*);

void BSAudioManager_StopMovingSounds(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, unsigned int auiArg3)
{
	BSAudioManager_ComposeMessage(auiArg0, 0x1e, 0, (__int64)(afArg2 * 1000.0f), (unsigned __int64)((unsigned int)auiArg3), auiArg1, NiPoint3_ZERO);
}
}   // namespace f4m_141accdc0

// @f4 0x141acce00
// BSAudioManager::PositionListener   bsaudiomanager.cpp:2412
namespace f4m_141acce10 {
void BSAudioManager_ComposeMessage(void* manager, unsigned int message, unsigned int id, unsigned long long a, void* b, void* c, void* d);

// src: reasoned; posts message 0x21 (no id) with the pointer. Name unknown.
void BSAudioManager_PositionListener(void* manager, void* pointer)
{
    BSAudioManager_ComposeMessage(manager, 0x21, 0, 0, 0, 0, pointer);
}
}   // namespace f4m_141acce10

// @f4 0x141acce30
// BSAudioManager::OrientListener   bsaudiomanager.cpp:2420
namespace f4m_141acce40 {
void BSAudioManager_ComposeMessage(void*, uint32_t, int, int, int64_t, int64_t, void*);

void BSAudioManager_OrientListener(void* object, void* object2, void* object3)
{
    BSAudioManager_ComposeMessage(object, 34, 0, 0, 0, 0, object2);
    BSAudioManager_ComposeMessage(object, 35, 0, 0, 0, 0, object3);
}
}   // namespace f4m_141acce40

// @f4 0x141accea0
// BSAudioManager::GetListenerPosition   bsaudiomanager.cpp:2428
namespace f4m_141acceb0 {
extern void* DAT_145b0d210;
void BSAudio_GetListenerPosition(void*);

void BSAudioManager_GetListenerPosition()
{
    BSAudio_GetListenerPosition(DAT_145b0d210);
}
}   // namespace f4m_141acceb0

// @f4 0x141accec0
// BSAudioManager::GetListenerFront   bsaudiomanager.cpp:2435
namespace f4m_141acced0 {
extern void* DAT_145b0d210;
void BSAudio_GetListenerFront(void*);

void BSAudioManager_GetListenerFront()
{
    BSAudio_GetListenerFront(DAT_145b0d210);
}
}   // namespace f4m_141acced0

// @f4 0x141accee0
// BSAudioManager::GetListenerTop   bsaudiomanager.cpp:2442
namespace f4m_141accef0 {
extern void* DAT_145b0d210;
void BSAudio_GetListenerTop(void*);

void BSAudioManager_GetListenerTop()
{
    BSAudio_GetListenerTop(DAT_145b0d210);
}
}   // namespace f4m_141accef0

// @f4 0x141accf60
// BSAudioManager::GetListenerDistanceSq   bsaudiomanager.cpp:2459
namespace f4m_141accf70 {
extern "C" void* DAT_145b0d210;
extern "C" float* BSAudio_GetListenerPosition(void* self);

extern "C" float BSAudioManager_GetListenerDistanceSq(void* self, float* pos)
{
    float* origin = BSAudio_GetListenerPosition(DAT_145b0d210);
    float dx = pos[0] - origin[0];
    float dy = pos[1] - origin[1];
    float dz = pos[2] - origin[2];
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace f4m_141accf70

// @f4 0x141accfc0
// BSAudioManager::ApplyReverbType   bsaudiomanager.cpp:2469
namespace f4m_141accfd0 {
class Type_145b0d210;

class Type_145b0d210
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
};

extern Type_145b0d210* DAT_145b0d210;

void BSAudioManager_ApplyReverbType()
{
	DAT_145b0d210->V6();
}
}   // namespace f4m_141accfd0

// @f4 0x141accfe0
// BSAudioManager::SetMasterVolume   bsaudiomanager.cpp:2476
namespace f4m_141accff0 {
// The master-volume change notification.  src: PC_PDB_2019 type
namespace BSAudioUtil {
    struct MasterVolumeChangedEvent {
        float fVolume;   // +0x00
    };
}

// The generic event source.  src: shared BSTEventSource
template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

// src: PC_PDB_2019 0x141accff0 (BSAudioManager)
class BSAudioManager {
public:
    void SetMasterVolume(float afNewVol);

private:
    uint8_t m_pad000[0x210];
    float fMasterVolume;   // +0x210
};

// The audio-side apply step (no arguments, this in rcx).  src: traced callee
extern "C" void BSAudioManager_VolumeChanged(BSAudioManager* self);

// The global audio notification source.  src: traced global
extern "C" BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent> DAT_145b0d390;

// Clamps the new volume to [0, 1], stores it and notifies the audio system.
void BSAudioManager::SetMasterVolume(float afNewVol)
{
    if (afNewVol > 1.0f)
        afNewVol = 1.0f;
    if (!(afNewVol >= 0.0f))
        afNewVol = 0.0f;

    fMasterVolume = afNewVol;

    BSAudioManager_VolumeChanged(this);

    BSAudioUtil::MasterVolumeChangedEvent ev;
    ev.fVolume = afNewVol;
    DAT_145b0d390.Notify(ev);
}
}   // namespace f4m_141accff0

// @f4 0x141acd040
// BSAudioManager::MasterVolumeChangedSinkRegistrar   bsaudiomanager.cpp:2488
namespace f4m_141acd050 {
extern uint8_t DAT_145b0d390[]; // the shared table

void BSTEventSource_RegisterSink(void* table, void* item);
void BSTEventSource_UnregisterSink(void* table, void* item);

// src: reasoned
struct Owner_141acd050
{
    void BSAudioManager_MasterVolumeChangedSinkRegistrar(bool add, void* item);
};

// Adds the item to the shared table, or removes it.
void Owner_141acd050::BSAudioManager_MasterVolumeChangedSinkRegistrar(bool add, void* item)
{
    if (add)
        BSTEventSource_RegisterSink(DAT_145b0d390, item);
    else
        BSTEventSource_UnregisterSink(DAT_145b0d390, item);
}
}   // namespace f4m_141acd050

// @f4 0x141acd060
// BSAudioManager::SetAudioCacheSize   bsaudiomanager.cpp:3773
namespace f4m_141acd070 {
extern "C" void BSAudioManager_ClearCache(void* self);

struct FUN_141acd070_Struct {
    uint8_t unk000[0x200];
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
};

extern "C" void BSAudioManager_SetAudioCacheSize(FUN_141acd070_Struct* self, uint32_t value)
{
    if (value == 0) {
        self->unk20c &= 0xFFFFFFF7;
        BSAudioManager_ClearCache(self);
    }
    uint32_t limit = self->unk204;
    self->unk200 = (value <= limit) ? value : limit;
}
}   // namespace f4m_141acd070

// @f4 0x141acd0c0
// BSAudioManager::SetCacheEnabled   bsaudiomanager.cpp:3797
namespace f4m_141acd0d0 {
// src: reasoned layout: flag word at +0x20c
struct Object_141acd0d0 {
    char unk000[0x20c];
    unsigned int flags;  // 20c
};

void BSAudioManager_ClearCache(Object_141acd0d0* object);

// src: reasoned; sets flag 8, or clears it and calls BSAudioManager_ClearCache. Name unknown.
void BSAudioManager_SetCacheEnabled(Object_141acd0d0* object, bool set)
{
    if (set) {
        object->flags |= 8;
        return;
    }
    object->flags &= ~8u;
    BSAudioManager_ClearCache(object);
}
}   // namespace f4m_141acd0d0

// @f4 0x141acd0e0
// BSAudioManager::GetCacheEnabled   bsaudiomanager.cpp:3811
namespace f4m_141acd0f0 {
// An object with packed flags at +0x20c.  src: reasoned name
struct Flags {
    char unknown000[0x20c];
    uint32_t bits;

    uint32_t BSAudioManager_GetCacheEnabled() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::BSAudioManager_GetCacheEnabled() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_141acd0f0

// @f4 0x141acd100
// BSAudioManager::ComposeMessage   bsaudiomanager.cpp:1426
namespace f4m_141acd110 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
extern "C" void* BSAudioManager_AcquireMessage(void* self, int a, uint32_t b, void* c, void* d, void* e, void* f);
extern "C" void SoundMessageList_AddTail(void* self, void* cmd);
extern "C" BSSpinLock DAT_145b0d300;
extern "C" volatile long DAT_145b0d304;

struct Cls_141acd110 {
    uint8_t unk00[0x20c];
    uint8_t unk20c;
};

extern "C" void BSAudioManager_ComposeMessage(Cls_141acd110* self, int a, uint32_t b, void* c, void* d, void* e, void* f)
{
    if ((self->unk20c & 1) != 0 || (uint32_t)(a - 1) <= 1U) {
        BSSpinLock_Lock(&DAT_145b0d300, 0);
        void* cmd = BSAudioManager_AcquireMessage(self, a, b, c, d, e, f);
        int32_t idx = *reinterpret_cast<int32_t*>(self);
        void* list = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
        SoundMessageList_AddTail(list, cmd);
        long val = DAT_145b0d304;
        long next = val - 1;
        if (next == 0) {
            DAT_145b0d300.owningThread = (uint32_t)next;
            _mm_mfence();
            _InterlockedCompareExchange(&DAT_145b0d304, next, val);
        } else {
            _InterlockedDecrement(&DAT_145b0d304);
        }
    }
}
}   // namespace f4m_141acd110

// @f4 0x141acd440
// BSAudioManager::IsInCache   bsaudiomanager.cpp:1992
namespace f4m_141acd450 {
extern BSSpinLock DAT_145b0d380;

// Holds the spin lock for its scope.
struct BSAutoLock_141acd450
{
    explicit BSAutoLock_141acd450(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_141acd450() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Key_141acd450
{
    uint64_t Id() const { return ((uint64_t)high << 32) | low; }

    char pad00[0x48];
    uint32_t low;               // 0x48
    char pad4c[4];
    uint32_t high;              // 0x50
};

struct Node_141acd450
{
    Node_141acd450* next;       // 0x00
    Node_141acd450* prev;       // 0x08
    Key_141acd450* key;         // 0x10
};

// Circular list with a sentinel node.
struct List_141acd450
{
    struct iterator
    {
        iterator(Node_141acd450* n) throw() : node(n) {}
        Key_141acd450* operator*() const throw() { return node->key; }
        iterator& operator++() throw() { node = node->next; return *this; }
        bool operator!=(const iterator& other) const throw() { return node != other.node; }

        Node_141acd450* node;
    };

    iterator begin() const throw() { return iterator(sentinel ? sentinel->next : 0); }
    iterator end() const throw() { return iterator(sentinel); }

    Node_141acd450* sentinel;
};

struct Owner_141acd450
{
    char pad000[0x190];
    List_141acd450 list;        // 0x190
    char pad198[0x20c - 0x198];
    uint32_t flags;             // 0x20c

    bool IsX() const { return (flags >> 3) & 1; }

    bool BSAudioManager_IsInCache(uint64_t id);
};

// Under the global lock, reports whether the list holds an entry with this id.
bool Owner_141acd450::BSAudioManager_IsInCache(uint64_t id)
{
    bool found = false;
    if (id && IsX())
    {
        BSAutoLock_141acd450 guard(&DAT_145b0d380);
        List_141acd450::iterator last = list.end();
        for (List_141acd450::iterator it = list.begin(); it != last; ++it)
        {
            if (id == (*it)->Id())
            {
                found = true;
                break;
            }
        }
    }
    return found;
}
}   // namespace f4m_141acd450

// @f4 0x141acd520
// BSAudioManager::SetSpeedOfSound   bsaudiomanager.cpp:3818
namespace f4m_141acd530 {
extern BSSpinLock DAT_145b0d300;
extern const float DAT_142c54438;        // 1000.0f
extern const NiPoint3 NiPoint3_ZERO;     // zero point

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);   // BSSpinLock lock

struct CommandBuffer {
    void SoundMessageList_AddTail(void* command);
};

struct CommandState {
    uint32_t flags;        // 0x00 (+0x20c)
    uint32_t unk04;        // 0x04
    uint32_t unk08;        // 0x08
    float frameTime;       // 0x0C (+0x218)
};

struct CommandQueue {
    int32_t current;                // 0x00
    CommandBuffer* buffers[2];      // 0x08

    CommandState& GetState() { return *reinterpret_cast<CommandState*>(reinterpret_cast<uint8_t*>(this) + 0x20c); }
    void* BSAudioManager_AcquireMessage(uint32_t type, uint32_t flags, int64_t value, void* data, void* extra, const NiPoint3* point);
    void BSAudioManager_SetSpeedOfSound(float rate);
};

// Stores the frame time for a rate above 1000 and queues a rate command.
void CommandQueue::BSAudioManager_SetSpeedOfSound(float rate)
{
    if (rate > DAT_142c54438) {
        CommandState& state = GetState();
        state.frameTime = DAT_142c54438 / rate;
        if (state.flags & 1) {
            BSSpinLock_Lock(&DAT_145b0d300, 0);
            void* command = BSAudioManager_AcquireMessage(0x29, 0, static_cast<int>(rate), 0, 0, &NiPoint3_ZERO);
            buffers[current]->SoundMessageList_AddTail(command);
            DAT_145b0d300.Unlock();
        }
    }
}
}   // namespace f4m_141acd530

// @f4 0x141acd600
// BSAudioManager::OutstandingIOTasks   bsaudiomanager.cpp:4160
namespace f4m_141acd610 {
extern unsigned int DAT_145b0d21c;
unsigned int BSAudioManager_OutstandingIOTasks()
{
    return DAT_145b0d21c;
}
}   // namespace f4m_141acd610

// @f4 0x141acd8a0
// BSAudioManager::BSAudioManager   bsaudiomanager.cpp:1161
namespace f4m_141acd8b0 {
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  void *MemoryManager_Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
struct AudioAllocation {
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    return DAT_1438cc980.MemoryManager_Allocate(size, 0, false);
  }
};
struct MessagePool : AudioAllocation {
  void *free;
  MessagePool *FreeSoundInfoStack_ctor(unsigned);
};
extern MessagePool *DAT_145b0d200;
struct SoundMessageList : AudioAllocation {
  void *head;
  void *tail;
  SoundMessageList() : head(0), tail(0) {}
};
struct SoundMessageStack : AudioAllocation {
  void *head;
  void *tail;
  unsigned count;
  bool active;
  SoundMessageStack() : head(0), tail(0), count(0), active(false) {}
};
extern unsigned DAT_143841bb0, DAT_143841bb4, DAT_143841bb8, DAT_143841bbc;
extern unsigned DAT_143841bc0, DAT_143841bc4, DAT_143841bc8;
struct SoundMap {
  unsigned long long storage;
  unsigned flags, capacity, freeCount, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  SoundMap(void *end)
      : capacity(0), freeCount(0), freeIndex(0), sentinel(end), entries(0) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct SyncFamilies {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  SyncFamilies() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
  }
};
struct BSFixedString {
  const char *text;
  void BSFixedString_ctor();
};
extern void BSAudioCallbacks_DoNothingPostProcessFunc();
struct BSAudioCallbacks {
  void *byID;
  void *byName;
  void (*postProcess)();
  BSAudioCallbacks() : byID(0), byName(0), postProcess(BSAudioCallbacks_DoNothingPostProcessFunc) {}
};
struct BSAudioInit {
  BSAudioCallbacks callbacks;
  BSFixedString systemName, missingAssetSoundFile;
  void *io;
  unsigned initialCacheSize, maxAudioCacheSize, maxSizeForCachedSound,
      audioHWThread, streamingThreshold;
  float defaultMasterVolume;
  bool runDisabled, enableAudioCache, enableAsyncLoads;
  BSAudioInit() {
    systemName.BSFixedString_ctor();
    missingAssetSoundFile.BSFixedString_ctor();
    io = 0;
    initialCacheSize = 0;
    maxAudioCacheSize = 0;
    maxSizeForCachedSound = 0;
    audioHWThread = 0;
    streamingThreshold = ~0u;
    defaultMasterVolume = 1;
    runDisabled = false;
    enableAudioCache = false;
    enableAsyncLoads = false;
  }
};
class BSAudioManager {
  int messageListIndex, messageProcessingListIndex;
  SoundMessageList *messages[2];
  SoundMessageStack *freeMessages;
  SoundMessageStack *garbageMessages;
  SoundMap soundMap, soundStateMap, movingRefrMap, outputOverrideMap,
      opmFrequencyOverrideMap, multisoundMap, locationOverrideMap;
  SyncFamilies syncManager;
  void *cachedSoundList;
  unsigned currentCacheSize, audioThreadID;
  void *updateThread;
  unsigned audioThreadSleepTime, audioHWThread;
  BSAudioInit initSettings;
  unsigned audioCacheSize, maxAudioCacheSize, maxSizeForCachedSound, stateFlags;
  float masterVolume;
  unsigned char asyncPriorityThreshold;
  float invSpeedInUnitsPerMS;
  BSAudioCallbacks audioCallbacks;

public:
  BSAudioManager();
};

// src: BSAudioManager member layout and audio initialization caller
BSAudioManager::BSAudioManager()
    : messageListIndex(0), messageProcessingListIndex(1),
      soundMap(&DAT_143841bb0), soundStateMap(&DAT_143841bb4),
      movingRefrMap(&DAT_143841bb8), outputOverrideMap(&DAT_143841bbc),
      opmFrequencyOverrideMap(&DAT_143841bc0), multisoundMap(&DAT_143841bc4),
      locationOverrideMap(&DAT_143841bc8), cachedSoundList(0),
      currentCacheSize(0), audioThreadID(0), updateThread(0),
      audioThreadSleepTime(1), audioHWThread(0), audioCacheSize(0),
      maxAudioCacheSize(0), maxSizeForCachedSound(0), stateFlags(0),
      masterVolume(0), asyncPriorityThreshold(64),
      invSpeedInUnitsPerMS(1.0f / 24.0f) {
  void *buffer = AudioAllocation::operator new(sizeof(MessagePool));
  DAT_145b0d200 =
      buffer ? static_cast<MessagePool *>(buffer)->FreeSoundInfoStack_ctor(256) : 0;
  for (unsigned i = 0; i < 2; ++i)
    messages[i] = new SoundMessageList;
  freeMessages = new SoundMessageStack;
  garbageMessages = new SoundMessageStack;
}
}   // namespace f4m_141acd8b0

// @f4 0x141ad0a30
// BSAudioManager::DropOrDeferMessage   bsaudiomanager.cpp:2506
namespace f4m_141ad0a40 {
struct Object;
struct Arg2;
struct Arg1;
struct Arg3;
struct Value4;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value4* value;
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

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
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

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value4*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x28];
	HashTable0 k28;
};
#pragma pack(pop)

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

struct Arg3
{
	unsigned int u0;
};

struct Value4
{
	char pad00[0x98];
	unsigned int u98;
};

void BSGameSound_QueueMessage(unsigned __int64, Arg1*);

unsigned char BSAudioManager_DropOrDeferMessage(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	apArg3->u0 = 0;
	unsigned int v0 = apArg1->u38;
	Value4* hv0;
	bool r0 = Get(apThis->k28, v0, hv0);
	if (r0)
	{
	apArg2->u0 = (unsigned __int64)hv0;
	unsigned int v1 = hv0->u98 >> 4;
	if (((unsigned char)(v1) & 1))
	{
	return 0;
	}
	apArg3->u0 = 1;
	BSGameSound_QueueMessage(apArg2->u0, apArg1);
	}
	return 1;
}
}   // namespace f4m_141ad0a40

// @f4 0x141ad1190
// BSAudioManager::UpdateSound   bsaudiomanager.cpp:4060
namespace f4m_141ad11a0 {
class BSGameSound
{
public:
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Unk02() {}
    virtual void Unk03() {}
    virtual void Unk04() {}
    virtual void Unk05() {}
    virtual void Unk06() {}
    virtual void Unk07() {}
    virtual void Unk08() {}
    virtual void Unk09() {}
    virtual bool Unk10() { return false; }
    virtual void Unk11() {}
    virtual void Unk12() {}
    virtual void Unk13() {}

    char pad08[0x98 - 8];
    unsigned int flags;
};

class BSAudioManager
{
protected:
    // src: PC_PDB_2019 0x141ad11a0
    bool UpdateSound(BSGameSound& sound);
};

extern "C" void PendingIOComplete(BSGameSound* sound, bool stop);
extern "C" void BSAudioManager_AddToCache(BSAudioManager* manager, BSGameSound* sound);
extern "C" void BSAudioManager_PostPrepareStuff(BSAudioManager* manager, BSGameSound& sound);
extern "C" bool BSGameSound_IsFinishedOneShot(const BSGameSound* sound);

struct TLSValueScope
{
    __forceinline TLSValueScope(unsigned int value) : previous(etMemContextS) { etMemContextS = value; }
    unsigned int previous;
};

// src: PC_PDB_2019 0x141ad11a0
bool BSAudioManager::UpdateSound(BSGameSound& sound)
{
    TLSValueScope scope(0x2f);

    bool result = true;
    unsigned int flags = sound.flags;
    unsigned char bit3 = (unsigned char)(flags >> 3);
    if (!(result & (bool)(bit3 & 1))) {
        PendingIOComplete(&sound, false);
        result = false;
    } else {
        unsigned char bit2 = (unsigned char)(flags >> 2);
        if ((bit2 & 1) != 0) {
            unsigned char bit4 = (unsigned char)(flags >> 4);
            if ((bit4 & 1) == 0) {
                PendingIOComplete(&sound, true);
                BSAudioManager_AddToCache(this, &sound);
                if (sound.Unk10())
                    BSAudioManager_PostPrepareStuff(this, sound);
            } else {
                sound.Unk13();
                if (BSGameSound_IsFinishedOneShot(&sound))
                    sound.flags |= 0x400;
                unsigned int fresh = sound.flags;
                if (((unsigned char)(fresh >> 10) & 1) != 0) {
                    if ((fresh & 1) == 0) {
                        if (((unsigned char)(fresh >> 16) & 1) == 0) {
                            unsigned char bit17 = (unsigned char)(fresh >> 17);
                            result = (bit17 & 1) ? result : 0;
                        }
                    }
                }            }
        }
    }

    etMemContextS = scope.previous;
    return result;
}
}   // namespace f4m_141ad11a0

// @f4 0x141ad12c0
// BSAudioManager::PostPrepareStuff   bsaudiomanager.cpp:4464
namespace f4m_141ad12d0 {
extern "C" void SoundMessageList_SwapContents(uint64_t* a, uint64_t* b);
extern "C" void* SoundMessageList_RemoveHead(void* self);
extern "C" void SoundMessageList_dtor(void* self);
extern "C" int BSAudioManager_ProcessMessage(void* self, void* item);
extern "C" void BSAudioManager_FreeMessage(void* self, void* item);

struct Cls_141ad12d0 {
    uint8_t unk00[0x58];
    uint64_t unk58;
    uint64_t unk60;
};

extern "C" void BSAudioManager_PostPrepareStuff(Cls_141ad12d0* self, Cls_141ad12d0* other)
{
    uint64_t* p = &other->unk58;
    if (p[0] != 0 || p[1] != 0) {
        uint64_t pair[2];
        pair[0] = 0;
        pair[1] = 0;
        SoundMessageList_SwapContents(p, pair);
        while (pair[0] != 0 || pair[1] != 0) {
            void* item = SoundMessageList_RemoveHead(pair);
            if (BSAudioManager_ProcessMessage(self, item) == 0) {
                BSAudioManager_FreeMessage(self, item);
            }
        }
        SoundMessageList_dtor(pair);
    }
    void** vtbl = *reinterpret_cast<void***>(other);
    reinterpret_cast<void(*)(Cls_141ad12d0*)>(vtbl[0xd])(other);
}
}   // namespace f4m_141ad12d0

// @f4 0x141ad1b70
// BSAudioManager::HandleUnRegisterMovingSound   bsaudiomanager.cpp:3503
namespace f4m_141ad1b80 {
struct RefObject_141ad1b80
{
    virtual void unk00();
    virtual void unk08();

    long refCount;              
};

struct RefHolder_141ad1b80
{
    RefObject_141ad1b80* object; 
};

struct ScatterTable_141ad1b80
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    void* unk20;                 
};

struct AudioManager_141ad1b80
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    ScatterTable_141ad1b80 movingTable; 
};

static inline void release_ref_141ad1b80(RefObject_141ad1b80* object)
{
    if (object != 0)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->unk08();
    }
}

void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable_141ad1b80* table, void* tableData, uint32_t crc, const uint32_t& key, RefObject_141ad1b80** outputSlot);
bool NiObjectGarbage_Add(const RefHolder_141ad1b80& holder);


// src: PC_PDB_2019 0x141ad1b80
void BSAudioManager_HandleUnRegisterMovingSound(AudioManager_141ad1b80* manager, uint32_t auiID)
{
    ScatterTable_141ad1b80* table = &manager->movingTable;
    uint32_t crc;
    RefObject_141ad1b80* output = 0;
    RefHolder_141ad1b80 holder;

    BSCRC32_GenerateCRC(crc, auiID, 0);

    RefObject_141ad1b80** outputSlot = &output;

    if (BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, crc, auiID, (RefObject_141ad1b80 **)(&outputSlot)))
    {
        holder.object = output;
        if (output != 0)
            _InterlockedIncrement(&output->refCount);

        NiObjectGarbage_Add(holder);
        release_ref_141ad1b80(holder.object);

        if (output != 0)
        {
            RefObject_141ad1b80* previous = output;
            output = 0;
            release_ref_141ad1b80(previous);
        }
    }

    release_ref_141ad1b80(output);
}
}   // namespace f4m_141ad1b80

// @f4 0x141ad1c50
// BSAudioManager::HandleStopMovingSoundOnTarget   bsaudiomanager.cpp:3537
namespace f4m_141ad1c60 {
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class SoundMessageList;
class SoundMessageStack;
class BSGameSound;
class BSSoundInfo;

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    struct iterator
    {
        Entry* pCur;
        Entry* pEnd;

        iterator() : pCur(0), pEnd(0) {}
        explicit iterator(Entry* apEnd) : pCur(apEnd), pEnd(apEnd) {}

        void operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
        }

        bool Done() const { return pCur >= pEnd || pCur->pNext; }

        bool operator!=(const iterator& arOther) const
        {
            return pCur != arOther.pCur;
        }
    };

    iterator begin()
    {
        iterator it;
        if (pTable)
        {
            it.pCur = pTable;
            it.pEnd = pTable + uiSize;
            while (!it.Done())
                ++it.pCur;
        }
        return it;
    }

    iterator end()
    {
        iterator it;
        if (pTable)
        {
            it.pCur = pTable + uiSize;
            it.pEnd = pTable + uiSize;
        }
        return it;
    }

    uint64_t uiTraits;
    uint32_t uiAlign;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;
    Entry* pTable;
};

class BSSoundMessage
{
public:
    union
    {
        float vector3[3];
        unsigned short curve[5];
    };
    int64_t iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

extern "C" BSContainer::ForEachResult lambda_5d82e822_op_call(void* apFunctor, uint32_t auiKey, NiPointer<NiAVObject>& arValue);

class BSAudioManager
{
protected:
    void HandleStopMovingSoundOnTarget(BSSoundMessage* apMsg);

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;
    BSTHashMap<unsigned int, NiPointer<NiAVObject> > MovingRefrMap;
};

namespace
{
    struct StopMovingSoundFunctor
    {
        NiPointer<NiAVObject>* pTarget;
        BSAudioManager* pManager;
        uint32_t* pFadeTime;

        BSContainer::ForEachResult operator()(uint32_t auiKey, NiPointer<NiAVObject>& arValue)
        {
            return lambda_5d82e822_op_call(this, auiKey, arValue);
        }
    };
}

// src: PC_PDB_2019 0x141ad1c60
void BSAudioManager::HandleStopMovingSoundOnTarget(BSSoundMessage* apMsg)
{
    NiPointer<NiAVObject> spTarget = apMsg->spData;
    uint32_t uiFadeTime = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apMsg->pData));
    if (spTarget)
    {
        StopMovingSoundFunctor functor;
        functor.pTarget = &spTarget;
        functor.pManager = this;
        functor.pFadeTime = &uiFadeTime;
        BSTHashMap<unsigned int, NiPointer<NiAVObject> >::iterator it = MovingRefrMap.begin();
        BSTHashMap<unsigned int, NiPointer<NiAVObject> >::iterator itEnd = MovingRefrMap.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        {
            eResult = functor(it.pCur->key, it.pCur->value);
        }
    }
}
}   // namespace f4m_141ad1c60

// @f4 0x141ad1d60
// BSAudioManager::UpdateMovingSounds   bsaudiomanager.cpp:2315
namespace f4m_141ad1d70 {
// Inside the thread's memory context 0x2f: when the system in DAT_145b0d210 has its +8 entry, the part at +0x90 is
// told about this object (BSTScatterTableBase_ConditionalRemoveImpl, object passed by reference). Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope141ad1d70
{
    MemoryContextScope141ad1d70(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope141ad1d70() { etMemContextS = saved; }

    uint32_t saved;
};

struct System141ad1d70
{
    void* unk00;   // 00
    void* entry;   // 08
};

extern System141ad1d70* DAT_145b0d210;

struct Owner141ad1d70;

struct Part141ad1d70
{
    void BSTScatterTableBase_ConditionalRemoveImpl(Owner141ad1d70* const& owner) throw();
};

struct Owner141ad1d70
{
    void Run();

    char unk00[0x90];
    Part141ad1d70 part;   // 90
};

void Owner141ad1d70::Run()
{
    MemoryContextScope141ad1d70 scope(0x2f);
    if (DAT_145b0d210->entry)
        part.BSTScatterTableBase_ConditionalRemoveImpl(this);
}
}   // namespace f4m_141ad1d70

// @f4 0x141ad1dd0
// BSAudioManager::DoStartPlayback   bsaudiomanager.cpp:4485
namespace f4m_141ad1de0 {
// Stand-in for the array-like member at offset 0x178 of the owner.
struct OwnerArray {
    void* data;
    uint32_t count;
    uint32_t reserved;
};

// Stand-in for the object referenced by the field at offset 0x70 of Subject.
// The call in the target uses vtable slot 8 (offset 0x40).  src: vtable layout
struct SubObject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual bool shouldNotify() = 0;
};

// The second argument of the target.  vtable slot 14 (offset 0x70) is invoked.
// src: call site / vtable layout
struct Subject {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void onUpdate() = 0;

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    SubObject* sub;          // +0x70
    uint64_t unk78, unk80, unk88, unk90;
    uint32_t flags;          // +0x98
    uint32_t unk9c;
    uint32_t unka0;
    float weight;            // +0xa4
};

// The owner (`this`) of the target.  src: member offset 0x178
struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    OwnerArray entries;      // +0x178
};

// External routines, by address.
void BSGameSound_SetVolume(Subject* subject, float weight);
bool BSAudioManager_SyncedPlaybackManager_HandlePlayStart(OwnerArray* entries, Subject* subject);
void BSGameSound_CalcInitialFrequency(Subject* subject);
void BSGameSound_Play(Subject* subject);
void BSGameSound_Pause(Subject* subject, bool flag);

void BSAudioManager_DoStartPlayback(Owner* self, Subject* subject) {
    BSGameSound_SetVolume(subject, subject->weight);
    if (!BSAudioManager_SyncedPlaybackManager_HandlePlayStart(&self->entries, subject)) {
        BSGameSound_CalcInitialFrequency(subject);
        subject->onUpdate();
        BSGameSound_Play(subject);
        if (subject->sub && subject->sub->shouldNotify()) {
            BSGameSound_Pause(subject, true);
        }
    }
    subject->flags |= 0x100;
}
}   // namespace f4m_141ad1de0

// @f4 0x141ad1e60
// BSAudioManager::DoApplySeek   bsaudiomanager.cpp:4509
namespace f4m_141ad1e70 {
bool BSAudioManager_SyncedPlaybackManager_HandleSeek(void* list);

class Sound_141ad1e70 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15(unsigned int value);
};

struct Owner_141ad1e70 {
    char unk000[0x178];
    char list[8];  // 178
};

// src: reasoned; passes the value to slot 15 of the sound unless BSAudioManager_SyncedPlaybackManager_HandleSeek holds for the +0x178 list. Name unknown.
void BSAudioManager_DoApplySeek(Owner_141ad1e70* owner, Sound_141ad1e70* sound, unsigned int value)
{
    if (!BSAudioManager_SyncedPlaybackManager_HandleSeek(owner->list)) {
        sound->Slot15(value);
    }
}
}   // namespace f4m_141ad1e70

// @f4 0x141ad1f50
// BSAudioManager::FreeMessage   bsaudiomanager.cpp:1409
namespace f4m_141ad1f60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141ad1f60
{
    explicit ScopedMemoryContext_141ad1f60(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141ad1f60() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct RefCounted_141ad1f60;

struct Flags_141ad1f60
{
    uint32_t value : 31;
    uint32_t flag : 1;
};

extern char NullMessageC_f[12];
extern uint64_t DAT_145b0d2b0;
extern uint64_t DAT_145b0d2b8;
extern RefCounted_141ad1f60* DAT_145b0d2c0;
extern uint32_t DAT_145b0d2d8;

extern BSSpinLock DAT_145b0d300;

extern Flags_141ad1f60 DAT_145b0d2dc;

struct Settings_141ad1f60
{
    char data[12];                  // 0x00
    char pad0c[4];
    uint64_t field10;               // 0x10
    uint64_t field18;               // 0x18
    RefCounted_141ad1f60* object;   // 0x20
    char pad28[0x10];
    uint32_t field38;               // 0x38
    Flags_141ad1f60 flags;          // 0x3c

    void BSSoundMessage_SetSPData(RefCounted_141ad1f60** source) throw();
    void SetDefaults()
    {
        flags.value = DAT_145b0d2dc.value;
        flags.flag = DAT_145b0d2dc.flag;
        field38 = DAT_145b0d2d8;
        field10 = DAT_145b0d2b0;
        field18 = DAT_145b0d2b8;
        BSSoundMessage_SetSPData(&DAT_145b0d2c0);
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

void SoundMessageStack_Push(void* list, Settings_141ad1f60** settings) throw();

struct Manager_141ad1f60
{
    char pad00[0x18];
    void* list;     // 0x18

    void BSAudioManager_FreeMessage(Settings_141ad1f60* settings);
};

void Manager_141ad1f60::BSAudioManager_FreeMessage(Settings_141ad1f60* settings)
{
    ScopedMemoryContext_141ad1f60 memoryContext(0x2e);
    Settings_141ad1f60* target = settings;
    target->SetDefaults();
    memcpy_s(target->data, sizeof(target->data), NullMessageC_f, sizeof(NullMessageC_f));
    BSSpinLock_Lock(&DAT_145b0d300, 0);
    SoundMessageStack_Push(list, &settings);
    DAT_145b0d300.Unlock();
}
}   // namespace f4m_141ad1f60

// @f4 0x141ad2180
// BSAudioManager::StartAudioThread   bsaudiomanager.cpp:1318
namespace f4m_141ad2190 {
struct AudioThread {
    uint8_t unk00[0x40];
    uint32_t threadID;
    uint8_t unk44[0xc];
    HANDLE semaphore;
    uint8_t unk58[9];
    bool signal;
};
void BSThread_Initialize(AudioThread* thread, uint32_t stackSize, const char* name);
void BSThread_SetThreadProcessor(AudioThread* thread, uint32_t affinity);
void BSThread_SetName(AudioThread* thread, const char* name);
void BSThread_SetThreadPriority(AudioThread* thread, uint32_t priority);

struct AudioSystem {
    void BSAudioManager_StartAudioThread();

    uint8_t unk00[0x19c];
    uint32_t threadID;
    AudioThread* thread;
    uint32_t unk1a8;
    uint32_t affinity;
};

// Starts the audio update thread on first use and signals it.
void AudioSystem::BSAudioManager_StartAudioThread() {
    if (!thread) {
        return;
    }
    if (thread->threadID == 0) {
        BSThread_Initialize(thread, 0x8000, "LibAudioUpdate");
        threadID = thread->threadID;
        BSThread_SetThreadProcessor(thread, affinity);
        BSThread_SetName(thread, "LibAudioUpdate");
        BSThread_SetThreadPriority(thread, 2);
    }
    if (thread->signal) {
        ReleaseSemaphore(thread->semaphore, 1, 0);
    }
}
}   // namespace f4m_141ad2190

// @f4 0x141ad23a0
// BSAudioManager::ClearMaps   bsaudiomanager.cpp:1300
namespace f4m_141ad23b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *instance, unsigned *fence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *mem, bool aligned);
extern void BSTArray_dtor(void *array);
extern void BSTScatterTableKernel_NoOpFunctor(unsigned const &key, void const *value);
extern void BSTScatterTableKernel_NoOpFunctor_2(unsigned const &key, void const *value);
extern void BSTScatterTableKernel_NoOpFunctor_3(void const *const &key, void const *const &value);
extern void BSTScatterTableKernel_NoOpFunctor_4(void const *const &key, float const &value);
extern void BSTScatterTableKernel_NoOpFunctor_5(void const *const &key, void const *value);

static __forceinline void FreeMemory(void *mem) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(&DAT_1438cc980, mem, false);
}

class SoundReleaser {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Release(void *sound);
};
extern SoundReleaser *DAT_145b0d210;

class NiAVObject {
public:
  virtual void v0();
  virtual void DeleteThis();
  long refCount;
};

struct BSMultisound {
  void *components[3];
  ~BSMultisound() { BSTArray_dtor(this); }
  static void operator delete(void *mem) { FreeMemory(mem); }
};

struct SoundEntry {
  unsigned key;
  void *value;
  SoundEntry *next;
  __forceinline void Visit() { DAT_145b0d210->Release(value);
    next = 0;
  }
};
struct StateEntry {
  unsigned key;
  void *value;
  StateEntry *next;
  __forceinline void Visit() {
    FreeMemory(value);
    next = 0;
  }
};
struct MultisoundEntry {
  unsigned key;
  BSMultisound *value;
  MultisoundEntry *next;
  __forceinline void Visit() {
    if (value)
      delete value;
    next = 0;
  }
};
struct CallbackEntry {
  unsigned key;
  void *value[2];
  CallbackEntry *next;
  __forceinline void Visit() { BSTScatterTableKernel_NoOpFunctor(key, &value); 
    next = 0;
  }
};
struct MovingEntry {
  unsigned key;
  NiAVObject *value;
  MovingEntry *next;
  __forceinline void Visit() {
    BSTScatterTableKernel_NoOpFunctor_2(key, &value);
    NiAVObject *old = value;
    next = 0;
    if (old) {
      unsigned count = _InterlockedDecrement(&old->refCount);
      if (count == 0)
        old->DeleteThis();
    }
  }
};
struct OutputEntry {
  const void *key;
  const void *value;
  OutputEntry *next;
  __forceinline void Visit() { BSTScatterTableKernel_NoOpFunctor_3(key, value); 
    next = 0;
  }
};
struct FrequencyEntry {
  const void *key;
  float value;
  FrequencyEntry *next;
  __forceinline void Visit() { BSTScatterTableKernel_NoOpFunctor_4(key, value); 
    next = 0;
  }
};
struct LocationEntry {
  const void *key;
  float value[3];
  LocationEntry *next;
  __forceinline void Visit() { BSTScatterTableKernel_NoOpFunctor_5(key, &value); 
    next = 0;
  }
};

template <class E> struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  void *sentinel, *allocator;
  E *entries;
  __forceinline void Clear() {
    if (entries) {
      E *entry = entries;
      unsigned n = capacity;
      if (n)
        do {
          --n;
          if (entry->next)
            entry->Visit();
          ++entry;
        } while (n);
    } else {
      capacity = 0;
    }
    freeList = capacity;
    freeCount = capacity;
  }
};
template <class E> struct ScatterTable {
  void *pad00;
  ScatterBase<E> table;
};

struct CallbackTable {
  void *pad00;
  unsigned pad08, capacity;
  unsigned long long freeSlots;
  void *sentinel, *allocator;
  CallbackEntry *entries;
};
extern CallbackTable DAT_143841b80;

class BSAudioManager {
  char pad00[0x28];
  ScatterTable<SoundEntry> SoundMap;
  ScatterTable<StateEntry> SoundStateMap;
  ScatterTable<MovingEntry> MovingRefrMap;
  ScatterTable<OutputEntry> OutputOverrideMap;
  ScatterTable<FrequencyEntry> OPMFrequencyOverrideMap;
  ScatterTable<MultisoundEntry> MultisoundMap;
  ScatterTable<LocationEntry> LocationOverrideMap;

protected:
  void ClearMaps();
};

// src: PC_PDB_2019 0x141ad23b0
void BSAudioManager::ClearMaps() {
  SoundMap.table.Clear();
  SoundStateMap.table.Clear();
  MultisoundMap.table.Clear();
  CallbackTable &global = DAT_143841b80;
  if (global.entries) {
    CallbackEntry *entry = global.entries;
    unsigned n = global.capacity;
    if (n)
      do {
        --n;
        if (entry->next)
          entry->Visit();
        ++entry;
      } while (n);
    FreeMemory(global.entries);
    global.entries = 0;
  }
  global.capacity = 0;
  global.freeSlots = 0;
  MovingRefrMap.table.Clear();
  OutputOverrideMap.table.Clear();
  OPMFrequencyOverrideMap.table.Clear();
  LocationOverrideMap.table.Clear();
}
}   // namespace f4m_141ad23b0

// @f4 0x141ad26f0
// BSAudioManager::AddToCache   bsaudiomanager.cpp:1854
namespace f4m_141ad2700 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* apInstance, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSTListHeapAllocator
{
};

template <class T, class Allocator>
class BSTList
{
public:
    struct Node
    {
        Node* pNext;
        Node* pPrev;
        T Item;
    };

    __declspec(noalias) bool AddFront(const T& arItem);

    bool IsEmpty() const { return !pSentinel || pSentinel->pNext == pSentinel; }

    void RemoveNode(Node* apNode)
    {
        apNode->pPrev->pNext = apNode->pNext;
        apNode->pNext->pPrev = apNode->pPrev;
        apNode->pPrev = 0;
        apNode->pNext = 0;
        GetMemoryManager().Deallocate(apNode, false);
    }

    Node* pSentinel;
};

class BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetDataSize() const;

    unsigned int uiRefCount;
    unsigned int uiStateFlags;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

namespace BSResource
{
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
}


class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual void ReservedSlot03();
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual void ReservedSlot10();
    virtual void CopyFrom(BSGameSound* apSource, bool abFull);

    unsigned int GetCachedSize() const
    {
        if (spSource && (spSource->uiStateFlags & 0x3000000))
            return spSource->GetDataSize();
        return 0;
    }

    void* pMonitors;
    unsigned int uiMonitorCapacity;
    unsigned int uiMonitorSize;
    void* pMonitorBuffer[3];
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSResource::ID File;
    void* pQueuedMessagesHead;
    void* pQueuedMessagesTail;
    BSTSmartPointer<BSAudioDataSrcBase> spSource;
    const void* pCategory;
    const void* pOutputModel;
    const void* pEffectChain;
    unsigned __int64 uiLastPositionSetTime;
    unsigned int uiSoundID;
    unsigned int uiSoundTypeFlags;
    unsigned int uiStateFlags;
    unsigned int uiSourceID;
    unsigned int uiAlternateID;
    float fCurrentVolume;
    float fDistanceToListener;
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    unsigned short usStaticAttenuation;
    unsigned short usSystemAttenuation;
    unsigned short usDistanceAttenuation;
    unsigned short usFaderAttenuation;
    unsigned char ucFreqBase;
    unsigned char ucFreqVariance;
    unsigned char ucPriority;
    unsigned char ucMaxDistCoeff;
    unsigned char ucReverbIndex;
};

class BSGameSoundFactory
{
public:
    virtual ~BSGameSoundFactory();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual BSGameSound* Create(const void* apType);
    virtual void Destroy(BSGameSound* apSound);
};

extern BSGameSoundFactory* DAT_145b0d210;
extern volatile long DAT_145b0d218;
extern const char DAT_145b0d248;
extern BSSpinLock DAT_145b0d380;

struct ScatterTableStorage
{
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    unsigned int uiReserved0c;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    void* pReserved28;
};

struct BSAudioInitStorage
{
    void* pReserved[10];
};

class BSAudioManager
{
public:
    bool IsInCache(unsigned __int64 auiFileKey) const;
    void AddToCache(BSGameSound* apToCache);

    void AddCachedSound(BSGameSound* apSound) { CachedSoundList.AddFront(apSound); }

    bool QStateFlag(unsigned int auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    void* pMessages[2];
    void* pFreeMessages;
    void* pGarbageMessages;
    ScatterTableStorage SoundMap;
    ScatterTableStorage SoundStateMap;
    ScatterTableStorage MovingRefrMap;
    ScatterTableStorage OutputOverrideMap;
    ScatterTableStorage OPMFrequencyOverrideMap;
    ScatterTableStorage MultisoundMap;
    ScatterTableStorage LocationOverrideMap;
    void* SyncManager[3];
    BSTList<BSGameSound*, BSTListHeapAllocator> CachedSoundList;
    unsigned int uiCurrentCacheSize;
    unsigned int uiAudioThreadID;
    void* pUpdateThread;
    unsigned int uiAudioThreadSleepTime;
    unsigned int uiAudioHWThread;
    BSAudioInitStorage InitSettings;
    unsigned int uiAudioCacheSize;
    unsigned int uiMaxAudioCacheSize;
    unsigned int uiMaxSizeForCachedSound;
    unsigned int uiStateFlags;
};

void BSAudioManager::AddToCache(BSGameSound* apToCache)
{
    if (QStateFlag(3))
    {
        const unsigned int uiMaxSize = uiMaxSizeForCachedSound;
        if (apToCache && apToCache->GetCachedSize() <= uiMaxSize &&
            !(apToCache->uiSoundTypeFlags & 0x80) && apToCache->ucPriority <= 0x80)
        {
            DAT_145b0d380.Lock();
            if (!IsInCache((static_cast<unsigned __int64>(apToCache->File.uiDir) << 32) | apToCache->File.uiFile))
            {
                BSGameSound* pnewCopy = DAT_145b0d210->Create(&DAT_145b0d248);
                pnewCopy->uiSoundTypeFlags = apToCache->uiSoundTypeFlags;
                pnewCopy->CopyFrom(apToCache, false);
                pnewCopy->uiSoundID = _InterlockedIncrement(&DAT_145b0d218);
                BSGameSound* pCopy = pnewCopy;
                pnewCopy->uiSoundTypeFlags = apToCache->uiSoundTypeFlags | 0x40;
                CachedSoundList.AddFront(pnewCopy);
                uiCurrentCacheSize += pCopy->GetCachedSize();
                while (uiCurrentCacheSize > uiAudioCacheSize && !CachedSoundList.IsEmpty())
                {
                    BSTList<BSGameSound*, BSTListHeapAllocator>::Node* pNode = CachedSoundList.pSentinel->pPrev;
                    if (pCopy == pNode->Item)
                        break;
                    BSGameSound* poldCachedSound = pNode->Item;
                    pNode->pPrev->pNext = pNode->pNext;
                    pNode->pNext->pPrev = pNode->pPrev;
                    pNode->pPrev = 0;
                    pNode->pNext = 0;
                    GetMemoryManager().Deallocate(pNode, false);
                    if (poldCachedSound->uiSoundTypeFlags & 0x200)
                    {
                        CachedSoundList.AddFront(poldCachedSound);
                    }
                    else
                    {
                        uiCurrentCacheSize -= poldCachedSound->GetCachedSize();
                        DAT_145b0d210->Destroy(poldCachedSound);
                    }
                }
            }
            DAT_145b0d380.Unlock();
        }
    }
}
}   // namespace f4m_141ad2700

// @f4 0x141ad2ea0
// BSAudioManager::Precache   bsaudiomanager.cpp:2048
namespace f4m_141ad2eb0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141ad2eb0
{
    explicit ScopedMemoryContext_141ad2eb0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141ad2eb0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Node_141ad2eb0
{
    char pad00[0x48];
    uint32_t idLow;         // 0x48
    uint32_t idHigh;        // 0x4c? placeholder
    uint32_t idHigh2;       // 0x50
    char pad54[0x94 - 0x54];
    uint32_t flags94;       // 0x94
    uint32_t flags98;       // 0x98
};

struct Owner_141ad2eb0
{
    char pad00[0x208];
    uint32_t key;           // 0x208
    bool BSAudioManager_Precache(Node_141ad2eb0* node);
};

struct Queue_141ad2eb0;
extern Queue_141ad2eb0* pIOManager;

bool BSSystemFileStreamer_QEnabled() throw();
bool ShouldCache_f(Node_141ad2eb0* node, uint32_t key) throw();
bool BSAudioManager_IsInCache(Owner_141ad2eb0* owner, uint64_t id) throw();
void* AllocateDefaultAlignedBytes(size_t size) throw();
void* AudioLoadToCacheTask_ctor(void* memory, Node_141ad2eb0* node) throw();
void IOManager_AddTask(Queue_141ad2eb0* queue, void* item) throw();

bool Owner_141ad2eb0::BSAudioManager_Precache(Node_141ad2eb0* node)
{
    ScopedMemoryContext_141ad2eb0 context(0x2f);
    bool result = false;
    if (!BSSystemFileStreamer_QEnabled() && pIOManager && ShouldCache_f(node, key)
        && !BSAudioManager_IsInCache(this, ((uint64_t)node->idHigh2 << 32) | node->idLow))
    {
        node->flags94 |= 0x40;
        void* memory = AllocateDefaultAlignedBytes(0x68);
        void* item = memory ? AudioLoadToCacheTask_ctor(memory, node) : 0;
        node->flags98 |= 1;
        IOManager_AddTask(pIOManager, item);
        result = true;
    }
    return result;
}
}   // namespace f4m_141ad2eb0

// @f4 0x141ad3270
// BSAudioManager::GetMultisoundMasterID   bsaudiomanager.cpp:3749
namespace f4m_141ad3280 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSize);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSMultisound
{
public:
    unsigned int QMasterID() const;
};

template <class TKey, class TValue>
class BSTScatterTable
{
public:
    struct Entry
    {
        TKey key;
        TValue value;
        Entry* pNext;
    };

    bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    const Entry* pSentinel;
    uint64_t unk20;
    const Entry* pEntries;
};

extern BSReadWriteLock DAT_145b0d480;

class BSAudioManager
{
public:
    unsigned int GetMultisoundMasterID(unsigned int auiMultisoundID) const;

    uint8_t unk00[0x118];
    BSTScatterTable<unsigned int, BSMultisound*> MultisoundMap;
};

// src: PC_PDB_2019 0x141ad3280
unsigned int BSAudioManager::GetMultisoundMasterID(unsigned int auiMultisoundID) const
{
    DAT_145b0d480.LockForRead();
    BSMultisound* pMultisound;
    if (MultisoundMap.GetAt(auiMultisoundID, pMultisound))
        auiMultisoundID = pMultisound->QMasterID();
    DAT_145b0d480.UnlockRead();
    return auiMultisoundID;
}
}   // namespace f4m_141ad3280

// @f4 0x141ad3480
// `anonymous namespace'::AudioLoadTask::AudioLoadTask   bsaudiomanager.cpp:3956
namespace f4m_141ad3490 {
extern "C" void QueuedFile_ctor(void* self, uint32_t a, uint32_t b, uint8_t c);
extern "C" void* DAT_142e09198;
extern "C" volatile long DAT_145b0d21c;

struct AudioLoadTask_141ad3490 {
    void* vtable;
    uint8_t unk08[0x58];
    void* unk60;
};

extern "C" AudioLoadTask_141ad3490* AudioLoadTask_ctor(AudioLoadTask_141ad3490* self, void* param)
{
    uint8_t* p = static_cast<uint8_t*>(param);
    uint32_t edx = 0;
    if (p[0xbe] > 0x80) {
        edx = 4;
    }
    QueuedFile_ctor(self, edx, 0, 1);
    self->unk60 = param;
    self->vtable = &DAT_142e09198;
    _InterlockedIncrement(&DAT_145b0d21c);
    return self;
}
}   // namespace f4m_141ad3490

// @f4 0x141ad36f0
// `anonymous namespace'::FindPendingAudioIO   bsaudiomanager.cpp:762
namespace f4m_141ad3700 {
// A 64-byte entry of the registry: its owner and an identifier.
struct RegistryEntry
{
	void* owner;     // 00
	uint32_t id;     // 08
	uint32_t unk0C;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// An iterator over the registry's entries.
struct EntryIterator
{
	RegistryEntry* entry;

	EntryIterator(RegistryEntry* a_entry) : entry(a_entry) {}
	~EntryIterator() {}
};

struct EntryArray
{
	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10

	bool empty() const { return base.size == 0; }
	RegistryEntry* begin() const { return empty() ? 0 : static_cast<RegistryEntry*>(allocator.data); }
	RegistryEntry* endptr() const { return empty() ? 0 : static_cast<RegistryEntry*>(allocator.data) + base.size; }
};

extern EntryArray DAT_145b0d288;

// Finds the registry entry of an owner, or (with a non-zero id) of that id; the entry found, or the end, is left in
// a_entry.
bool FindPendingAudioIO_f(void* a_owner, uint32_t a_id, RegistryEntry** a_entry)
{
	bool found = false;
	*a_entry = DAT_145b0d288.begin();
	while (!found && *a_entry != EntryIterator(DAT_145b0d288.endptr()).entry)
	{
		RegistryEntry* entry = *a_entry;
		if (a_owner == entry->owner || (a_id && entry->id == a_id))
			found = true;
		else
			*a_entry = entry + 1;
	}
	return found;
}
}   // namespace f4m_141ad3700

// @f4 0x141ad3c20
// `anonymous namespace'::ApplyResolutionToGameSound   bsaudiomanager.cpp:831
namespace f4m_141ad3c30 {
// src: PC_PDB_2019 0x141ad3c30

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* data;
        unsigned char inlineData[N];
    };
};

namespace BSAudioMonitor {
class Request {};
}

template <class T, class Allocator>
class BSTArray {
public:
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& destination) const;

    unsigned char storage[40];
};

class BSISoundCategory;
class BSISoundOutputModel;

class BSISoundDescriptor {
public:
    class BSIPlaybackCharacteristics {
    public:
        virtual void Unknown0() = 0;
        virtual signed char GetFrequencyVariance() const = 0;
        virtual unsigned char GetFrequencyBase() const = 0;
        virtual unsigned char GetPriority() const = 0;
        virtual unsigned short GetStaticAttenuation() const = 0;
        virtual unsigned char GetAttenuationVariance() const = 0;
    };

    struct Resolution {
        unsigned char file[12];
        unsigned int uiSourceID;
        unsigned int uiAlternateID;
        unsigned int uiFlags;
        BSIPlaybackCharacteristics const* pPlayback;
        BSISoundOutputModel const* pOutput;
        BSISoundCategory const* pCategory;
        BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>> MonitorsA;
    };
};

class BSGameSound {
public:
    void* vtable;
    BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>> MonitorsA;
    unsigned char pad30[0x40];
    BSISoundCategory const* pCategory;
    unsigned char pad78[0x24];
    unsigned int uiSourceID;
    unsigned int uiAlternateID;
    float fCurrentVolume;
    unsigned char padA8[0xc];
    unsigned short usDistanceAttenuation;
    unsigned char padB6[7];
    unsigned char ucFreqBase;
    unsigned char ucFreqVariance;

    void SetFrequency(float value);
    void SetVolume(float value);
    void SetOutputModel(BSISoundOutputModel const* model);
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int value);
}

extern float const DAT_142c4b198;
extern float const DAT_142c48d60;
extern float const DAT_142c4b7a8;

namespace {
void ApplyResolutionToGameSound(
    BSGameSound* apSound,
    BSISoundDescriptor::Resolution const& arResolution)
{
    if (!apSound)
        return;

    apSound->uiSourceID = arResolution.uiSourceID;
    apSound->uiAlternateID = arResolution.uiAlternateID;
    apSound->pCategory = arResolution.pCategory;

    if (arResolution.pPlayback) {
        apSound->ucFreqBase = arResolution.pPlayback->GetFrequencyBase();
        signed char variance = arResolution.pPlayback->GetFrequencyVariance();
        apSound->SetFrequency((float)variance * DAT_142c4b198 + DAT_142c48d60);

        unsigned short attenuation = arResolution.pPlayback->GetStaticAttenuation();
        unsigned char randomRange = arResolution.pPlayback->GetAttenuationVariance();
        if (randomRange) {
            unsigned int random = BSRandom::UnsignedInt(
                (unsigned int)((float)randomRange * DAT_142c4b7a8));
            unsigned int maximum = 0xffffu;
            unsigned int value = random + attenuation;
            attenuation = (unsigned short)((value < maximum) ? value : maximum);
        }
        apSound->ucFreqVariance = arResolution.pPlayback->GetPriority();
        apSound->usDistanceAttenuation = attenuation;
        apSound->SetVolume(apSound->fCurrentVolume);
    }
    apSound->SetOutputModel(arResolution.pOutput);
    arResolution.MonitorsA.CopyTo(apSound->MonitorsA);
}
}
}   // namespace f4m_141ad3c30

// @f4 0x141ad3d40
// `anonymous namespace'::GetGameSoundFromResolution   bsaudiomanager.cpp:924
namespace f4m_141ad3d50 {
extern "C" void* ApplyResolutionToGameSound_f(void* self, void* a);
extern "C" void* DAT_145b0d210;

struct Cls_141ad3d50 {
    uint8_t unk00[0x14];
    uint32_t flags;
};

extern "C" void* GetGameSoundFromResolution_f(Cls_141ad3d50* self, uint32_t edx, uint32_t r8d)
{
    void* mgr = DAT_145b0d210;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    void* result = reinterpret_cast<void*(*)(void*, void*)>(vtbl[3])(mgr, self);
    void* rbx = result;
    if (result != nullptr) {
        uint32_t r9d = self->flags;
        if ((edx & 7) != 0) {
            r9d &= 0xfffffff8U;
        }
        if ((edx & 0x3800) != 0) {
            r9d &= 0xffffc7ffU;
        }
        r9d |= edx;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x94) = r9d;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x90) = r8d;
        ApplyResolutionToGameSound_f(result, self);
        return rbx;
    }
    return nullptr;
}
}   // namespace f4m_141ad3d50

// @f4 0x141ad3dd0
// AudioLoadForPlaybackTask::Run   bsaudiomanager.cpp:3963
namespace f4m_141ad3de0 {
// src: reasoned 0x141ad3de0
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
    int32_t saved;
};
struct Sys_x { char pad[0x20c]; unsigned char flags; };
extern Sys_x* DAT_145b0d208;
struct Inner_x { virtual void v0(); virtual void v1(); char pad[4]; unsigned int flags; };
struct Src_x {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual bool s5();
    char pad[0x60]; Inner_x* inner;
};
namespace { class AudioLoadTask { public: virtual void r0(); char pad[0x58]; Src_x* src; }; }
class AudioLoadForPlaybackTask : public AudioLoadTask { public: virtual void Run(); };
void AudioLoadForPlaybackTask::Run() {
    MemoryContextScope scope(0x2f);
    if (DAT_145b0d208->flags & 1) {
        if (src->s5()) {
            Inner_x* i = src->inner;
            if (i && (i->flags & 0x3000000))
                i->v1();
        }
    }
    scope.Restore();
}
}   // namespace f4m_141ad3de0

// @f4 0x141ad3e60
// AudioLoadForPlaybackTask::Cancel   bsaudiomanager.cpp:3972
namespace f4m_141ad3e70 {
// The object whose active-state flags are updated.  src: reasoned name
struct Target
{
    uint8_t m_auGap00[0x98];
    uint32_t m_uiFlags98;   // 0x98
};

// The object that owns the target.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0x60];
    Target* m_pTarget;      // 0x60
};

// The engine settings object holding the relevant feature flag.  src: reasoned name
struct Settings
{
    uint8_t m_auGap000[0x20c];
    uint8_t m_ucFlag20c;    // 0x20c
};

extern "C" Settings* DAT_145b0d208;

// Applies the target's active-state flag.  src: reasoned name
extern "C" bool BSGameSound_OpenResult(Target* target, bool active);

// src: reasoned name — clears the target's active state when the feature is on.
void AudioLoadForPlaybackTask_Cancel(Owner* self)
{
    if (self->m_pTarget != NULL && (DAT_145b0d208->m_ucFlag20c & 1) != 0)
    {
        BSGameSound_OpenResult(self->m_pTarget, false);
        self->m_pTarget->m_uiFlags98 &= ~0x800u;
        self->m_pTarget->m_uiFlags98 |= 0x400u;
    }
}
}   // namespace f4m_141ad3e70

// @f4 0x141ad40e0
// BSAudioManagerThread::ThreadProc   bsaudiomanager.cpp:4019
namespace f4m_141ad40f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

// src: reasoned layout from this function: the audio manager (an update callback at +0x230)
struct AudioThreadManager {
    uint8_t unk000[0x230];
    void (*update)();   // 230
};

// src: RTTI (.?AVBSAudioManagerThread@@, a BSThread); fields from this function
struct BSAudioManagerThreadView {
    uint8_t unk00[0x50];
    void* startEvent;      // 50
    void* doneSemaphore;   // 58
    bool stop;             // 60 (1 ends the loop)
    bool unk61;            // 61
    uint8_t unk62[2];
    uint32_t interval;     // 64 (milliseconds between rounds)
};

extern AudioThreadManager* DAT_145b0d208;   // the audio manager
void BSAudioManager_ProcessMessages(AudioThreadManager* manager);   // processes queued requests
void BSSystemFileStreamer_Signal();                              // a per-round update
void BSAudioManager_ProcessSoundUpdates(AudioThreadManager* manager);   // updates playing sounds

// src: RTTI (slot 1 of BSAudioManagerThread's vtable, its thread body); the function's name is not known. Waits for
// the start signal, then runs the audio manager's update rounds until told to stop, and signals that it is done.
uint32_t BSAudioManagerThread_ThreadProc(BSAudioManagerThreadView* thread)
{
    WaitForSingleObject(thread->startEvent, 0xFFFFFFFF);
    thread->unk61 = false;
    while (thread->stop != 1) {
        BSAudioManager_ProcessMessages(DAT_145b0d208);
        Sleep(0);
        BSSystemFileStreamer_Signal();
        BSAudioManager_ProcessSoundUpdates(DAT_145b0d208);
        DAT_145b0d208->update();
        Sleep(thread->interval);
    }
    ReleaseSemaphore(thread->doneSemaphore, 1, 0);
    return 0;
}
}   // namespace f4m_141ad40f0

// @f4 0x141ad4330
// <lambda_3aa5bda037818b9f6c698947e4c2ce30>::operator()   bsaudiomanager.cpp:2162
namespace f4m_141ad4340 {
// src: PC_PDB_2019 0x141ad4340 (declaration types; members are read and written at byte offsets)

struct Table_141ad4340
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;

    uint32_t size() const { return capacity - free; }
    bool empty() const { return size() == 0; }
};

struct Entry_141ad4340
{
    uint8_t pad00[0x10];
    Table_141ad4340 table;
};

struct InnerVisitor_141ad4340
{
    uint64_t context;
    uint64_t* key;
    uint64_t* data;
    uint64_t extra;
};

void BSTScatterTableBase_ConditionalRemoveImpl_2(Table_141ad4340*, InnerVisitor_141ad4340*);

struct Visitor_141ad4340
{
    uint64_t context;
    uint64_t data;
    uint64_t extra;

    uint32_t lambda_3aa5bda0_op_call(uint64_t key, Entry_141ad4340** entry, bool* empty);
};

uint32_t Visitor_141ad4340::lambda_3aa5bda0_op_call(uint64_t key, Entry_141ad4340** entry, bool* empty)
{
    *empty = true;
    if (*entry) {
        InnerVisitor_141ad4340 inner = { context, &key, &data, extra };
        BSTScatterTableBase_ConditionalRemoveImpl_2(&(*entry)->table, &inner);
        *empty = (*entry)->table.empty();
    }
    return 1;
}
}   // namespace f4m_141ad4340

// @f4 0x141ad44e0
// <lambda_971cc72a4f050b4f99a64069be6395d3>::operator()   bsaudiomanager.cpp:2225
namespace f4m_141ad44f0 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ad44f0 {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through BSGameSound_SetVolume; returns 1 (a visitor). Name unknown.
int lambda_971cc72a_op_call(void* unused, Sound_141ad44f0* sound)
{
    BSGameSound_SetVolume(sound, sound->volume);
    return 1;
}
}   // namespace f4m_141ad44f0

// @f4 0x141ad4510
// <lambda_971cc72a4f050b4f99a64069be6395d3>::<helper_func_cdecl>   bsaudiomanager.cpp:2228
namespace f4m_141ad4520 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ad4520 {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through BSGameSound_SetVolume; returns 1. Name unknown.
int lambda_971cc72a(Sound_141ad4520* sound)
{
    BSGameSound_SetVolume(sound, sound->volume);
    return 1;
}
}   // namespace f4m_141ad4520

// @f4 0x141ad47d0
// <lambda_71e87d4c082e3ac200a12252aea13e96>::operator()   bsaudiomanager.cpp:2189
namespace f4m_141ad47e0 {
extern void BSTBTreePolicy_SetAtImpl(uint64_t, uint64_t, uint64_t);
extern void BSGameSound_Pause(uint64_t, uint8_t);
extern void BSGameSound_UnPause(uint64_t, uint8_t);
extern uint64_t BSGameSound_IsInCategory(uint64_t, uint64_t, uint64_t);

uint64_t lambda_71e87d4c_op_call(uint64_t *argument1,uint64_t argument2,int64_t argument3)
{
  char value1;

  if (argument3 != 0) {
    value1 = (char)BSGameSound_IsInCategory((uint64_t)(argument3), (uint64_t)(*(uint64_t *)*argument1), (uint64_t)(*(uint8_t *)argument1[1]));
    if (value1 != '\0') {
      if (*(char *)argument1[2] != '\0') {
        BSGameSound_UnPause((uint64_t)(argument3), (uint8_t)(1));
      }
      BSTBTreePolicy_SetAtImpl((uint64_t)(argument1[3]), (uint64_t)(&argument3), (uint64_t)(&argument3));
      if (*(char *)argument1[4] != '\0') {
        BSGameSound_Pause((uint64_t)(argument3), (uint8_t)(1));
      }
    }
  }
  return 1;
}
}   // namespace f4m_141ad47e0

// @f4 0x141ad4870
// <lambda_09be600c4f0b885c0be3e595b00ff14a>::operator()   bsaudiomanager.cpp:2243
namespace f4m_141ad4880 {
class BSGameSound;

struct SoundListener_141ad4880 {
    virtual void vf00();
    virtual void Update();
    uint32_t unk08;
    uint32_t uiFlags;
};

class BSGameSound {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual bool vf38();
    virtual bool vf40();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    SoundListener_141ad4880* pListener;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint32_t uiFlags;
};

struct UpdateContext_141ad4880;
class BSAudioManager {
public:
    static int lambda_09be600c_op_call(UpdateContext_141ad4880* context, uint32_t auiKey, BSGameSound* apSound);
protected:
    bool UpdateSound(BSGameSound& arSound);
};

template <class T, class A, int N> class BSTObjectArena {
public:
private:
    void* Reserve();
    friend class BSAudioManager;
};
struct BSTObjectArenaScrapAlloc;

class ChunkedQueue1416fbf60 {
public:
    uint32_t* AddEntry_1416fbf60();
};

struct UpdateContext_141ad4880 {
    BSAudioManager* pManager;
    BSTObjectArena<BSGameSound*, BSTObjectArenaScrapAlloc, 32>* pUpdated;
    ChunkedQueue1416fbf60* pFailed;
};

// src: PC_PDB_2019 0x141ad4880
int BSAudioManager::lambda_09be600c_op_call(UpdateContext_141ad4880* context, uint32_t auiKey, BSGameSound* apSound)
{
    bool bShouldUpdate = (uint8_t)~(uint8_t)apSound->uiFlags & 1;
    if (!bShouldUpdate) {
        if ((bool)((apSound->uiFlags >> 1) & 1) && apSound->vf38() && apSound->vf40()) {
            SoundListener_141ad4880* listener = apSound->pListener;
            if (listener && (listener->uiFlags & 0x3000000))
                listener->Update();
            bShouldUpdate = true;
        }
    }
    if (bShouldUpdate) {
        if (context->pManager->UpdateSound(*apSound)) {
            void* slot = context->pUpdated->Reserve();
            if (slot)
                *static_cast<BSGameSound**>(slot) = apSound;
        } else {
            uint32_t* slot = context->pFailed->AddEntry_1416fbf60();
            if (slot)
                *slot = auiKey;
        }
    }
    return 1;
}
}   // namespace f4m_141ad4880

// @f4 0x141ad4b50
// <lambda_1be2ce7bab338814ae7bcab1dc2ad9f9>::operator()   bsaudiomanager.cpp:2371
namespace f4m_141ad4b60 {
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c4b1f0[];
__int64 BSTObjectArena_Reserve(__int64);
int BSMultisound_QMasterID(__int64);
__declspec(noalias) void BSMultisound_GetForwardingList(__int64, int, __int64);
__declspec(noalias) bool BSMultisound_Update(__int64, float);
void BSCRC32_GenerateCRC(__int64, int, int);
void BSTArrayBase_ctor(__int64);
bool BSTArrayBase_InsertUninitialized(__int64, __int64, __int64, int, int, int);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);

__forceinline bool GetAtEntry(__int64 entry, __int64& value) throw()
{
    bool valid = entry != 0;
    if (valid)
        value = *(__int64*)((char*)entry + 8);
    return valid;
}
struct U_lframe_141ad4b60 { __int64 q[6]; U_lframe_141ad4b60() {} }; int lambda_1be2ce7b_op_call(__int64 a0, unsigned int a1, __int64 a2)
{
    U_lframe_141ad4b60 lframe;
    __int64 v1011;
    float v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned __int64 v1016;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1046;
    unsigned int v1051;
    unsigned int v1060;
    __int64 v1061;
    unsigned int v1062;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    unsigned char v1071;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    struct { __int64 rz_v; } v1084;
    unsigned int v1085;
    __int64 v1086;
    __int64 v1087;
    unsigned int v1088;
    unsigned int v1089;
    __int64 v1094;
    __int64 v1103;
    __int64 v1104;
    unsigned int v1105;
    __int64 v1106;
    __int64 v_lh0;
    __int64 v1107;
    __int64 v1108;
    __int64 v1109;

    __int64 v1111;
    unsigned int v1112;
    unsigned int v1113;
    float v1116;
    __int64 v1117;
    unsigned char v1122;
    __int64 v1135;
    __int64 v1140;
    __int64 v1151;
    __int64 v1165;
    unsigned int v1179;
    __int64 t16;
    __int64 t22;
    __int64 t23;
    unsigned char t31;
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (float)((float)(*(float*)DAT_142c4b1f0));
    v1013 = (__int64)((__int64)(a0));
    v1014 = (__int64)((__int64)&lframe + (__int64)40);
    v1015 = (__int64)((__int64)(a2));
    v1016 = (unsigned int)((unsigned int)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1011));
    BSTArrayBase_ctor((__int64)(v1014));
    v1030 = (__int64)((__int64)&lframe + (__int64)16);
    v1031 = (unsigned int)(v1016);
    v1032 = (__int64)(v1015);
    BSMultisound_GetForwardingList((__int64)(v1032), (int)((int)(v1031)), (__int64)(v1030));
    v1046 = (__int64)(v1015);
    v1051 = (int)BSMultisound_QMasterID((__int64)(v1046));
    v1060 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 32));
    v1061 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    v1062 = (unsigned int)(v1051);
    v1063 = (__int64)((__int64)DAT_142c49db8);
    v1064 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1063);
    v1065 = (__int64)((__int64)&lframe + (__int64)16);
    v1066 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1065);
    v1071 = (unsigned char)BSTArrayBase_InsertUninitialized((__int64)(v1066), (__int64)(v1064), (__int64)(v1061), (int)((int)(v1060)), (int)((int)(v1011)), (int)((int)4));
    v1080 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1071 != (unsigned char)0) {
        std::atomic_signal_fence(std::memory_order_seq_cst); if (v1080 != (__int64)0) {
            *(int*)((char*)(v1080)) = (int)(v1062);
            v1080 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
        }
    }
    v1081 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
    v1082 = (__int64)(v1080);
    v1083 = (__int64)(v1011);
    v1084.rz_v = (__int64)(((unsigned int)(v1081) == (unsigned int)0) ? v1011 : v1082);
    if ((unsigned int)(v1081) != (unsigned int)0) {
        std::atomic_signal_fence(std::memory_order_seq_cst); t16 = (__int64)(v1081 << (int)2);
        v1083 = (__int64)(v1080 + t16);
    }
    if (v1084.rz_v != v1083) {
        do {
            v1085 = (unsigned int)(*(int*)((char*)(v1084.rz_v)));
            v1086 = (__int64)(*(__int64*)((char*)(v1013)));
            v1087 = (__int64)((__int64)&v_lh0);
            v1088 = (unsigned int)(v1085);
            v1089 = (unsigned int)((unsigned int)0);
            BSCRC32_GenerateCRC((__int64)(v1087), (int)((int)(v1088)), (int)((int)(v1089)));
            v1103 = (__int64)(*(__int64*)((char*)(v1086) + 80));
            v1104 = (__int64)(v1011);
            if (v1103 != (__int64)0) {
                v1105 = (unsigned int)(*(int*)((char*)(v1086) + 52));
                v1106 = (unsigned int)(v_lh0);
                v1107 = (unsigned int)(v1105 - (unsigned int)1);
                v1108 = (__int64)(v1107 & v1106);
                t22 = (__int64)(v1108 << (int)1);
                v1094 = (__int64)(v1108 + t22);
                t23 = (__int64)(v1094 << (int)3);
                v1109 = (__int64)(v1103 + t23);
                if (v1109 != (__int64)0) {
                    if ((__int64)*(__int64*)((char*)(v1109) + 16) != v1104) {
                        L141ad4c95:;
                        if ((int)*(int*)((char*)(v1109)) != (int)(v1085)) {
                            v1109 = (__int64)(*(__int64*)((char*)(v1109) + 16));
                            if (v1109 == (__int64)0) goto L141ad4cad;
                            if (v1109 != (__int64)*(__int64*)((char*)(v1086) + 64)) goto L141ad4c95;
                            goto L141ad4cad;
                        }
                        v1104 = (__int64)(v1109);
                    }
                }
            }
            L141ad4cad:;
            if (GetAtEntry(v1104, v1111)) {
                v1112 = (unsigned int)(*(int*)((char*)(v1111) + 152));
                v1113 = (unsigned int)(v1112 >> (unsigned char)5);
                t31 = (unsigned char)((unsigned char)(v1113) & (unsigned char)1);
                if (t31 != (unsigned char)0) goto L141ad4cd7;
            }
            v1084.rz_v = (__int64)(v1084.rz_v + (__int64)4);
        } while (v1084.rz_v != v1083);
        goto L141ad4cdf;
        L141ad4cd7:;
        v1012 = (float)(*(float*)((char*)(v1111) + 168));
        L141ad4cdf:;
    }
    v1116 = (float)(v1012);
    v1117 = (__int64)(v1015);
    v1122 = (unsigned char)BSMultisound_Update((__int64)(v1117), (float)(v1116));
    if (v1122 == (unsigned char)0) {
        v1135 = (__int64)(*(__int64*)((char*)(v1013) + 8));
        v1140 = (__int64)BSTObjectArena_Reserve((__int64)(v1135));
        if (v1140 != (__int64)0) {
            *(int*)((char*)(v1140)) = (int)(v1016);
        }
    }
    if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1011) {
        v1151 = (__int64)((__int64)&lframe + (__int64)16);
        BSScrapArrayAllocator_Deallocate((__int64)(v1151));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1011));
    }
    v1165 = (__int64)((__int64)&lframe + (__int64)40);
    BSTArrayBase_dtor((__int64)(v1165));
    v1179 = (unsigned int)((int)1);
    return (int)((int)(v1179));
}
}   // namespace f4m_141ad4b60

// @f4 0x141ad4d70
// <lambda_67678690c4638bbbbd354b2ca16faa40>::operator()   bsaudiomanager.cpp:2400
namespace f4m_141ad4d80 {
// src: PC_PDB_2019 0x141ad4d80
// Removes the multisound registered for one audio id from the manager's lookup table.

struct BSMultisoundComponent {};

template <class T, class A> class BSTArray;
template <> class BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> {
public:
    ~BSTArray();
};
typedef BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> MultisoundArray;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t init);
}

class MemoryManager {
    friend struct lambda_67678690c4638bbbbd354b2ca16faa40;
public:
    void Deallocate(void* block, bool release);
protected:
    static void UpdateInitState(char* context, unsigned int* state);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct MultisoundEntry {
    uint32_t handle;
    MultisoundArray* component;
    MultisoundEntry* next;
};

struct MultisoundTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t unk0c;
    MultisoundEntry* sentinel;
    char unk18[8];
    MultisoundEntry* buckets;
};

struct MultisoundManager {
    char base[0x120];
    MultisoundTable table;
};

struct lambda_67678690c4638bbbbd354b2ca16faa40 {
    MultisoundManager* manager;
    unsigned int operator()(unsigned int auiID);
};

// src: PC_PDB_2019 0x141ad4d80
unsigned int lambda_67678690c4638bbbbd354b2ca16faa40::operator()(unsigned int auiID)
{
    MultisoundTable& table = manager->table;
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiID, 0);

    MultisoundEntry* buckets = table.buckets;
    if (!buckets)
        return 1;

    size_t index = static_cast<size_t>(table.bucketCount - 1) & crc;
    MultisoundEntry* entry = &buckets[index];
    if (!entry->next)
        return 1;

    MultisoundEntry* prev = nullptr;
    do {
        if (entry->handle == auiID)
            goto found;
        prev = entry;
        entry = entry->next;
    } while (entry != table.sentinel);
    return 1;

found:
    MultisoundArray* component = entry->component;
    MultisoundEntry* next = entry->next;
    if (next == table.sentinel) {
        if (prev)
            prev->next = table.sentinel;
        entry->next = nullptr;
    } else {
        entry->next = nullptr;
        memcpy_s(entry, sizeof(MultisoundEntry), next, sizeof(MultisoundEntry));
        next->next = nullptr;
    }

    ++table.freeCount;
    if (component) {
        component->~MultisoundArray();
        if (DAT_1438cce00 != 2u)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        DAT_1438cc980.Deallocate(component, false);
    }
    return 1;
}
}   // namespace f4m_141ad4d80

// @f4 0x141ad4eb0
// <lambda_f892e5bfafb70d9bfaa1786740dfff0c>::operator()   bsaudiomanager.cpp:2379
namespace f4m_141ad4ec0 {
// src: PDB 1.10.155 0x141ad4ec0 (function name, parameter and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BSGameSound;
class BSISoundCategory;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form, the eight-byte form and the one that picks by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class BSGameSound: the members at their offsets, the flag accessors the code uses and the size, 0xc8;
// untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    bool IsPlaying() const { return (uiStateFlags >> 7) & 1; }
    bool QPositionSet() const { return (uiStateFlags >> 5) & 1; }
    bool QOwnsStream() const { return (uiStateFlags >> 18) & 1; }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    float GetLastDistanceToListener() const { return fDistanceToListener; }
    bool IsInCategory(const BSISoundCategory* apCategory, bool abExclusive) const;
    void SetVolume(float afNewVolume);

    unsigned char unknown000[0x90];
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

// src: PDB 1.10.155 (class BSAudioManager: the member SoundMap at its offset and the size, 0x238; the other members are one gap)
class BSAudioManager
{
public:
    unsigned char unknown000[0x28];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;  // 28
    unsigned char unknown058[0x1e0];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSAudioManager::UpdateMultisounds.
// src: PDB 1.10.155 (the lambda type lambda_f892e5bfafb70d9bfaa1786740dfff0c: its captures __this and fdist in order)
class lambda_f892e5bfafb70d9bfaa1786740dfff0c
{
public:
    BSContainer::ForEachResult operator()(unsigned int auiGSID) const;

    BSAudioManager* const& __this;
    float& fdist;
};

BSContainer::ForEachResult lambda_f892e5bfafb70d9bfaa1786740dfff0c::operator()(unsigned int auiGSID) const
{
    BSGameSound* pSound = 0;
    if (__this->SoundMap.GetAt(auiGSID, pSound) && pSound->QPositionSet())
    {
        fdist = pSound->GetLastDistanceToListener();
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_141ad4ec0

// @f4 0x141ad4f70
// `anonymous namespace'::IsPossibleMultiMessage   bsaudiomanager.cpp:2535
namespace f4m_141ad4f80 {
bool IsPossibleMultiMessage_f(int code)
{
    bool valid = false;
    switch (code)
    {
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
    case 24:
    case 28:
    case 29:
    case 37:
    case 38:
    case 39:
    case 42:
    case 43:
    case 44:
    case 45:
        valid = true;
        break;
    default:
        break;
    }
    return valid;
}
}   // namespace f4m_141ad4f80

// @f4 0x141ad4fe0
// <lambda_34468085d8e066e2adc2ef5df24779ca>::<lambda_34468085d8e066e2adc2ef5df24779ca>   bsaudiomanager.cpp:2597
namespace f4m_141ad4ff0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_34468085_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141ad4ff0

// @f4 0x141ad5000
// <lambda_34468085d8e066e2adc2ef5df24779ca>::operator()   bsaudiomanager.cpp:2585
namespace f4m_141ad5010 {
extern "C" void* BSAudioManager_GetFreeMessage(void* a, void* b);
extern "C" int BSAudioManager_ProcessMessage(void* self, void* ptr);
extern "C" void BSAudioManager_FreeMessage(void* self, void* ptr);

struct Cls_141ad5010 {
    void* field00;
    void** field08;
};

struct Node_141ad5010 {
    uint8_t unk00[0x38];
    uint32_t field38;
};

extern "C" int lambda_34468085_op_call(Cls_141ad5010* self, uint32_t value)
{
    void** p = self->field08;
    Node_141ad5010* node = static_cast<Node_141ad5010*>(BSAudioManager_GetFreeMessage(self->field00, *p));
    node->field38 = value;
    if (BSAudioManager_ProcessMessage(self->field00, node) != 1) {
        BSAudioManager_FreeMessage(self->field00, node);
    }
    return 1;
}
}   // namespace f4m_141ad5010

// @f4 0x141ad50e0
// <lambda_523efaabf235d37f32c24c779679d236>::operator()   bsaudiomanager.cpp:2856
namespace f4m_141ad50f0 {
void BSAudioManager_HandleRegisterMovingSound(void* a, void* item, void* b);

struct Visitor_141ad50f0 {
    void** key;   // 00
    void* a;      // 08
    void* b;      // 10
};

// src: reasoned; BSAudioManager_HandleRegisterMovingSound on items whose key matches; returns 1 (keep visiting). Name unknown.
int lambda_523efaab_op_call(const Visitor_141ad50f0* visitor, void* item, void* const* key)
{
    if (*visitor->key == *key) {
        BSAudioManager_HandleRegisterMovingSound(visitor->a, item, visitor->b);
    }
    return 1;
}
}   // namespace f4m_141ad50f0

// @f4 0x141ad5110
// <lambda_9a9c7dadf79dd0104f410385252f1103>::operator()   bsaudiomanager.cpp:3021
namespace f4m_141ad5120 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ad5120 {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through BSGameSound_SetVolume; returns 1 (a visitor, third argument). Name unknown.
int lambda_9a9c7dad_op_call(void* unused0, void* unused1, Sound_141ad5120* sound)
{
    BSGameSound_SetVolume(sound, sound->volume);
    return 1;
}
}   // namespace f4m_141ad5120

// @f4 0x141ad5140
// <lambda_9a9c7dadf79dd0104f410385252f1103>::<helper_func_cdecl>   bsaudiomanager.cpp:3024
namespace f4m_141ad5150 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ad5150 {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through BSGameSound_SetVolume; returns 1 (a second visitor). Name unknown.
int lambda_9a9c7dad(void* unused, Sound_141ad5150* sound)
{
    BSGameSound_SetVolume(sound, sound->volume);
    return 1;
}
}   // namespace f4m_141ad5150

// @f4 0x141ad51a0
// <lambda_12d2e65b93955454ad1ff7ee1d35f1d0>::operator()   bsaudiomanager.cpp:3289
namespace f4m_141ad51b0 {
struct Entry_141ad51b0 { char pad[0x38]; uint32_t value; };
struct Inner_141ad51b0 { void* p; };
struct Context_141ad51b0 { Inner_141ad51b0* inner; };
struct List_141ad51b0 { char data[8]; };
struct Obj_141ad51b0 { char data[8]; };

bool BSGameSound_IsInCategory(Obj_141ad51b0* obj, Inner_141ad51b0* inner, int flags);
Entry_141ad51b0* BSAudioManager_GetFreeMessage(List_141ad51b0* list, void* key);
int BSAudioManager_ProcessMessage(List_141ad51b0* list, Entry_141ad51b0* entry);
void BSAudioManager_FreeMessage(List_141ad51b0* list, Entry_141ad51b0* entry);

struct Owner_141ad51b0 {
    Inner_141ad51b0** context;    // 0x00
    List_141ad51b0* list;           // 0x08
    void** key;         // 0x10

    int lambda_12d2e65b_op_call(uint32_t value, Obj_141ad51b0* obj);
};

int Owner_141ad51b0::lambda_12d2e65b_op_call(uint32_t value, Obj_141ad51b0* obj)
{
    if (BSGameSound_IsInCategory(obj, *context, 0))
    {
        Entry_141ad51b0* entry = BSAudioManager_GetFreeMessage(list, *key);
        entry->value = value;
        if (BSAudioManager_ProcessMessage(list, entry) != 1)
            BSAudioManager_FreeMessage(list, entry);
    }
    return 1;
}
}   // namespace f4m_141ad51b0

// @f4 0x141ad5270
// `anonymous namespace'::GetSkipsOPMOverride   bsaudiomanager.cpp:3440
namespace f4m_141ad5280 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual bool Check() = 0;  // vtable +0x70
};

// An object with an optional part at +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x70];
    Part* part;

    bool GetSkipsOPMOverride_f() const;
};

// True when there is a part and it says yes.
bool Owner::GetSkipsOPMOverride_f() const
{
    return part && part->Check();
}
}   // namespace f4m_141ad5280

// @f4 0x141ad52c0
// <lambda_5d82e8227403745d9e18ba02523e0a7a>::operator()   bsaudiomanager.cpp:3547
namespace f4m_141ad52d0 {
struct Item_141ad52d0
{
    char pad00[0x94];
    uint32_t flags;                 // 0x94
};

struct Entry_141ad52d0
{
    uint32_t key;                   // 0x00
    char pad04[4];
    Item_141ad52d0* value;          // 0x08
    Entry_141ad52d0* next;          // 0x10: null when the slot is empty
};

struct Owner_141ad52d0
{
    char pad00[0x34];
    uint32_t capacity;              // 0x34
    char pad38[8];
    Entry_141ad52d0* sentinel;      // 0x40
    char pad48[8];
    Entry_141ad52d0* entries;       // 0x50
};

struct Source_141ad52d0
{
    void* id;
};

struct Handler_141ad52d0
{
    Source_141ad52d0* source;       // 0x00
    Owner_141ad52d0* owner;         // 0x08
    uint32_t* mask;                 // 0x10

    int lambda_5d82e822_op_call(uint32_t id, void** sender);
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed) throw();
bool BSAudioManager_SyncedPlaybackManager_HandleStop(void* list, Item_141ad52d0* item) throw();
void BSGameSound_Stop(Item_141ad52d0* item, uint32_t arg) throw();

static Entry_141ad52d0* FindEntry(Owner_141ad52d0* table, uint32_t hash, uint32_t id)
{
    Entry_141ad52d0* result = 0;
    Entry_141ad52d0* entries = table->entries;
    if (entries)
    {
        Entry_141ad52d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == id)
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

int Handler_141ad52d0::lambda_5d82e822_op_call(uint32_t id, void** sender)
{
    if (*sender == source->id)
    {
        Owner_141ad52d0* table = owner;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, id, 0);
        Entry_141ad52d0* found = FindEntry(table, hash, id);
        if (found)
        {
            Item_141ad52d0* item = found->value;
            if (item)
            {
                uint32_t m = *mask;
                if (m == 0 || (item->flags & m))
                {
                    if (!BSAudioManager_SyncedPlaybackManager_HandleStop((char*)owner + 0x178, item))
                        BSGameSound_Stop(item, 0);
                }
                uint32_t flags = item->flags;
                if (flags & 0x3000)
                    item->flags = flags | 0x10;
            }
        }
    }
    return 1;
}
}   // namespace f4m_141ad52d0

// @f4 0x141ad54c0
// <lambda_5c0da07845efcd8ae3b243489e475e74>::operator()   bsaudiomanager.cpp:4187
namespace f4m_141ad54d0 {
struct IdArray_141ad54d0 {
    int32_t unk00;             
    uint32_t unk04;             
    uint32_t* unk08;            
    uint32_t count;             
};

struct IdSearchContext_141ad54d0 {
    IdArray_141ad54d0** target; 
    uint32_t id;                
};

uint32_t lambda_5c0da078_op_call(IdSearchContext_141ad54d0* __restrict context, IdArray_141ad54d0* array)
{
    uint32_t ret_p2;
    union { uint32_t found; unsigned char pad_1[4]; }; found = UINT32_MAX;
    uint32_t count = (&array->count)[0];

    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index) {
        uint32_t* items = ((&array->unk00)[0] & 0x80000000u)
            ? reinterpret_cast<uint32_t*>(&array->unk08)
            : (&array->unk08)[0];
        if (items[index] == context->id)
            found = index;
    }

    if (found == UINT32_MAX)
        { ret_p2 = 1; goto exit_p2; }

    IdArray_141ad54d0** slot = context->target;
    found = 0;
    *slot = array;
    ret_p2 = found;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141ad54d0

// @f4 0x141ad5550
// <lambda_1b7da97398e3ff66986c74b98dd03a9e>::operator()   bsaudiomanager.cpp:4220
namespace f4m_141ad5560 {
// src: RTTI
class BSGameSound
{
public:
    bool QFlag(uint32_t auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }
    char pad00[0x90];
    uint32_t uiSoundID;
    char pad94[4];
    uint32_t uiStateFlags;
};

// src: PC_PDB_2019 BSAudioManager
class BSAudioManager
{
public:
    // src: PC_PDB_2019 BSAudioManager::SyncedPlaybackManager
    class SyncedPlaybackManager
    {
    private:
        // src: PC_PDB_2019 0x141ac8ba0
        BSGameSound* GetSoundForID(uint32_t auiSoundID);
        friend struct Lambda_141ad5560;
        friend bool lambda_1b7da973_op_call(struct Lambda_141ad5560*, uint32_t, void*);
    };
};

struct Lambda_141ad5560
{
    const uint32_t* puiSkipID;
    BSAudioManager::SyncedPlaybackManager* pManager;
    uint32_t* puiResult;
};

// src: PC_PDB_2019 0x141ad5560
bool lambda_1b7da973_op_call(Lambda_141ad5560* apThis, uint32_t auiSoundID, void*)
{
    bool bResult = false;
    if (auiSoundID != *apThis->puiSkipID)
    {
        BSGameSound* pSound = apThis->pManager->GetSoundForID(auiSoundID);
        if (pSound->QFlag(7))
        {
            *apThis->puiResult = pSound->uiSoundID;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141ad5560

// @f4 0x141ad55e0
// BSCRC32::CRC<BSISoundCategory *>   bscrc32.h:107
namespace f4m_141ad55f0 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141ad55f0

// @f4 0x141ad5600
// BSCRC32::CRC<BSISoundCategory *>   bscrc32.h:96
namespace f4m_141ad5610 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_141ad5610

// @f4 0x141ad5620
// BSCRC32::CRC<BSISoundOutputModel const *>   bscrc32.h:107
namespace f4m_141ad5630 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141ad5630

// @f4 0x141ad5640
// BSCRC32::CRC<BSISoundOutputModel const *>   bscrc32.h:96
namespace f4m_141ad5650 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_4(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_141ad5650

// @f4 0x141ad5660
// BSCRC32::CRC<NiAVObject const *>   bscrc32.h:107
namespace f4m_141ad5670 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_5: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_5(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141ad5670

// @f4 0x141ad5680
// BSCRC32::CRC<NiAVObject const *>   bscrc32.h:96
namespace f4m_141ad5690 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_6(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_141ad5690

// @f4 0x141ad56a0
// BSCRC32::CRC<enum BSISoundCategoryUtils::FadeType>   bscrc32.h:107
namespace f4m_141ad56b0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_7(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_141ad56b0

// @f4 0x141ad56c0
// BSCRC32::CRC<enum BSISoundCategoryUtils::FadeType>   bscrc32.h:88
namespace f4m_141ad56d0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_8(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_141ad56d0

// @f4 0x141ad56e0
// ClearArray<BSTSmallArray<unsigned int,2>,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_141ad56f0 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor_141ad56f0 {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_2(RecordArray* array, DestroyFunctor_141ad56f0* functor);

void ClearArray_f(RecordArray* array, bool freeMemory)
{
    DestroyFunctor_141ad56f0 functor;
    BSTArray_ForEach_2(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141ad56f0

// @f4 0x141ad5750
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry   bstbtree.h:359
namespace f4m_141ad5760 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_141ad5760

// @f4 0x141ad5820
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BST   bstbtree.h:1145
namespace f4m_141ad5830 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_141ad5830

// @f4 0x141ad5950
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_141ad5960 {
struct ScatterTableEntry141ad5960
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5960* next;
};

struct ScatterTable141ad5960
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5960* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141ad5960(ScatterTable141ad5960* table, ScatterTableEntry141ad5960* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5960* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5960* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ad5960* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5960

// @f4 0x141ad5a20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_141ad5a30 {
struct ScatterTableEntry141ad5a30
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5a30* next;
};

struct ScatterTable141ad5a30
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5a30* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141ad5a30(ScatterTable141ad5a30* table, ScatterTableEntry141ad5a30* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5a30* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5a30* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ad5a30* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5a30

// @f4 0x141ad5af0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_141ad5b00 {
struct HandleMapEntry
{
    uint32_t key;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t growthLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    HandleMapEntry* chainEnd;
};

struct RemovalOutput
{
    void** destination;

    void Store(void* value) const { *destination = value; }
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t& key, const RemovalOutput& output)
{
    bool removed = false;
    if (entries)
    {
        HandleMapEntry* entry = entries + ((map->capacity - 1) & hash);
        if (entry->next)
        {
            HandleMapEntry* previous = 0;
            do
            {
                if (entry->key == key)
                {
                    removed = true;
                    output.Store(entry->value);
                    HandleMapEntry* next = entry->next;
                    if (next == map->chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = map->chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++map->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5b00

// @f4 0x141ad5bc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:606
namespace f4m_141ad5bd0 {
extern "C" {
    void __fastcall SyncedSeekInfo_scalar_deleting_destructor(void* p, uint32_t flags);
}

struct RefObj_141ad5bd0 {
    volatile long refCount;
};

struct SmartPtr_141ad5bd0 {
    RefObj_141ad5bd0* ptr;

    __forceinline void operator=(const SmartPtr_141ad5bd0& o) {
        RefObj_141ad5bd0* np = o.ptr;
        RefObj_141ad5bd0* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    SyncedSeekInfo_scalar_deleting_destructor(op, 1);
                }
            }
        }
    }
};

struct RmEntry_141ad5bd0 {
    uint32_t key;
    uint32_t pad04;
    SmartPtr_141ad5bd0 val;
    RmEntry_141ad5bd0* next;

    __forceinline void DestroyEntry() {
        RefObj_141ad5bd0* p = val.ptr;
        next = 0;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                SyncedSeekInfo_scalar_deleting_destructor(p, 1);
            }
        }
    }
};

struct OutFunctor_141ad5bd0 {
    SmartPtr_141ad5bd0* outVal;
};

struct RmTable_141ad5bd0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_141ad5bd0* sentinel;

    // Removes a matching key from the scatter table, extracts its ref-counted pointer, and releases the entry.
    // src: PC_PDB_2019 0x141ad5bd0
    bool ConditionalRemoveAt(RmEntry_141ad5bd0* entries, uint32_t hash, const uint32_t& key, OutFunctor_141ad5bd0& out);
};

bool RmTable_141ad5bd0::ConditionalRemoveAt(RmEntry_141ad5bd0* entries, uint32_t hash, const uint32_t& key, OutFunctor_141ad5bd0& out) {
    bool removed = false;
    if (entries) {
        RmEntry_141ad5bd0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry_141ad5bd0* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry_141ad5bd0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry_141ad5bd0), next, sizeof(RmEntry_141ad5bd0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5bd0

// @f4 0x141ad5d20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:606
namespace f4m_141ad5d30 {
extern "C" {
    extern uint8_t DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void __fastcall BSTScatterTableKernel_DestructEntry(void* entry);
}

struct RefObj_141ad5d30 {
    volatile long refCount;
};

struct SmartPtr_141ad5d30 {
    RefObj_141ad5d30* ptr;

    __forceinline void operator=(const SmartPtr_141ad5d30& o) {
        RefObj_141ad5d30* np = o.ptr;
        RefObj_141ad5d30* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(DAT_1438cc980, op, false);
                }
            }
        }
    }
};

struct RmEntry_141ad5d30 {
    uint32_t key;
    uint32_t pad04;
    SmartPtr_141ad5d30 val;
    RmEntry_141ad5d30* next;
};

struct OutFunctor_141ad5d30 {
    SmartPtr_141ad5d30* outVal;
};

struct RmTable_141ad5d30 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_141ad5d30* sentinel;

    // Removes a matching key from the scatter table, extracts its ref-counted value, and frees the entry.
    // src: PC_PDB_2019 0x141ad5d30
    bool ConditionalRemoveAt(RmEntry_141ad5d30* entries, uint32_t hash, const uint32_t& key, OutFunctor_141ad5d30& out);
};

bool RmTable_141ad5d30::ConditionalRemoveAt(RmEntry_141ad5d30* entries, uint32_t hash, const uint32_t& key, OutFunctor_141ad5d30& out) {
    bool removed = false;
    if (entries) {
        RmEntry_141ad5d30* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry_141ad5d30* prev = 0;
            do {
                if (cur->key == k) {
                    *out.outVal = cur->val;
                    RmEntry_141ad5d30* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        BSTScatterTableKernel_DestructEntry(cur);
                    } else {
                        BSTScatterTableKernel_DestructEntry(cur);
                        memcpy_s(cur, sizeof(RmEntry_141ad5d30), next, sizeof(RmEntry_141ad5d30));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5d30

// @f4 0x141ad5e70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:606
namespace f4m_141ad5e80 {
struct RefObj_141ad5e80 {
    virtual ~RefObj_141ad5e80();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_141ad5e80 {
    RefObj_141ad5e80* ptr;

    __forceinline ~NiPtr_141ad5e80() {
        RefObj_141ad5e80* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

    __forceinline NiPtr_141ad5e80& operator=(const NiPtr_141ad5e80& o) {
        RefObj_141ad5e80* old = ptr;
        RefObj_141ad5e80* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_141ad5e80 {
    uint32_t key;
    NiPtr_141ad5e80 value;
    ScatterEntry_141ad5e80* next;

    __forceinline ~ScatterEntry_141ad5e80() {
        next = 0;
    }
};

struct ExtractFunctor_141ad5e80 {
    NiPtr_141ad5e80* outValue;
};

struct ScatterTable_141ad5e80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ad5e80* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141ad5e80* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_141ad5e80* pred);
};

// src: PC_PDB_2019 0x141ad5e80
bool ScatterTable_141ad5e80::ConditionalRemoveAt(ScatterEntry_141ad5e80* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_141ad5e80* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141ad5e80* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141ad5e80* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_141ad5e80* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141ad5e80();
                    } else {
                        cur->~ScatterEntry_141ad5e80();
                        memcpy_s(cur, sizeof(ScatterEntry_141ad5e80), next, sizeof(ScatterEntry_141ad5e80));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5e80

// @f4 0x141ad5fc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_141ad5fd0 {
struct ScatterTableEntry141ad5fd0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5fd0* next;
};

struct ScatterTable141ad5fd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5fd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_141ad5fd0(ScatterTable141ad5fd0* table, ScatterTableEntry141ad5fd0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5fd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5fd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141ad5fd0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5fd0

// @f4 0x141ad6090
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:606
namespace f4m_141ad60a0 {
struct ScatterTableEntry141ad60a0
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry141ad60a0* next;
};

struct ScatterTable141ad60a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad60a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141ad60a0(ScatterTable141ad60a0* table, ScatterTableEntry141ad60a0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad60a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad60a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141ad60a0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad60a0

// @f4 0x141ad6150
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:606
namespace f4m_141ad6160 {
extern "C" {
    void SyncedSeekInfo_scalar_deleting_destructor(void* p, int flag);
}

struct Entry_141ad6160 {
    uint32_t key;
    uint32_t pad04;
    void* val;
    Entry_141ad6160* next;
};

struct Table_141ad6160 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    Entry_141ad6160* sentinel;
    bool ConditionalRemoveAt(Entry_141ad6160* entries, uint32_t hash, const uint32_t& key, void* matchFn);
};

// Removes the first entry matching key from the bucket list and releases its ref-counted value.
// src: PC_PDB_2019 0x141ad6160
bool Table_141ad6160::ConditionalRemoveAt(Entry_141ad6160* entries, uint32_t hash, const uint32_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        uint32_t mask = capacity - 1;
        Entry_141ad6160* cur = &entries[hash & mask];
        if (cur->next) {
            uint32_t k = key;
            Entry_141ad6160* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    Entry_141ad6160* next = cur->next;
                    Entry_141ad6160* sentinel_val = sentinel;
                    if (next == sentinel_val) {
                        if (prev) {
                            prev->next = sentinel_val;
                        }
                        cur->next = 0;
                        void* val = cur->val;
                        if (val) {
                            long* ref = reinterpret_cast<long*>(val);
                            if (_InterlockedDecrement(ref) == 0) {
                                SyncedSeekInfo_scalar_deleting_destructor(val, 1);
                            }
                        }
                    } else {
                        cur->next = 0;
                        void* val = cur->val;
                        if (val) {
                            long* ref = reinterpret_cast<long*>(val);
                            if (_InterlockedDecrement(ref) == 0) {
                                SyncedSeekInfo_scalar_deleting_destructor(val, 1);
                            }
                        }
                        memcpy_s(cur, sizeof(Entry_141ad6160), next, sizeof(Entry_141ad6160));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad6160

// @f4 0x141ad6270
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:606
namespace f4m_141ad6280 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141ad6280(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad6280

// @f4 0x141ad6340
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:606
namespace f4m_141ad6350 {
struct ScatterTableEntry141ad6350
{
    uint64_t key;
    uint64_t value[2];
    ScatterTableEntry141ad6350* next;
};

struct ScatterTable141ad6350
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad6350* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141ad6350(ScatterTable141ad6350* table, ScatterTableEntry141ad6350* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad6350* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad6350* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141ad6350* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad6350

// @f4 0x141ad6400
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1181
namespace f4m_141ad6410 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& BSTScatterTableEntry_op_assign(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t lambda_003f823b_op_call(uint32_t key, const CategoryFadePtr& value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ConditionalRemoveImpl_3(const ConditionalRemoveFunctor& aFunctor);
};

// src: PC_PDB_2019 0x141ad6410 (the by-reference functor sibling of 0x141ad6bc0)
void FadeScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_3(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        uint32_t key = currentEntry->key;
        const CategoryFadePtr& value = currentEntry->value;
        bool bshouldDelete = false;
        result = aFunctor.lambda_003f823b_op_call(key, value, bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    entry->BSTScatterTableEntry_op_assign(*next);
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace f4m_141ad6410

// @f4 0x141ad65c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1181
namespace f4m_141ad65d0 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
}

struct NiPointer_141ad65d0 {
    NiRefObject* m_pObject;

    ~NiPointer_141ad65d0() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer_141ad65d0& operator=(const NiPointer_141ad65d0& rhs) {
        NiRefObject* pOld = m_pObject;
        NiRefObject* pNew = rhs.m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

extern "C" {
uint32_t __fastcall lambda_037b8cc2_op_call(void* visitor, uint32_t key, NiPointer_141ad65d0* val, bool* outErase);
}

struct ScatterEntry_141ad65d0 {
    uint32_t key;
    uint32_t pad04;
    NiPointer_141ad65d0 val;
    ScatterEntry_141ad65d0* next;
};

struct ScatterTable_141ad65d0 {
    struct iterator {
        ScatterEntry_141ad65d0* cur;
        ScatterEntry_141ad65d0* end;
    };

    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_141ad65d0* sentinel;
    uint64_t pad18;
    ScatterEntry_141ad65d0* entries;

    void VisitAndPrune(void* visitor);
};

struct ScatterEraser_141ad65d0 {
    ScatterTable_141ad65d0::iterator* pIt;

    void EraseAndAdvance(ScatterTable_141ad65d0* tbl, ScatterEntry_141ad65d0* end) {
        ScatterEntry_141ad65d0* next = pIt->cur->next;
        ScatterEntry_141ad65d0* ret = pIt->cur;
        if (next) {
            if (next == tbl->sentinel) {
                uint32_t h;
                BSCRC32::GenerateCRC(h, pIt->cur->key, 0);
                ScatterEntry_141ad65d0* bucket = &tbl->entries[h & (tbl->capacity - 1)];
                if (bucket != pIt->cur) {
                    while (bucket->next != pIt->cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = tbl->sentinel;
                }
                next = pIt->cur;
                ret = pIt->cur + 1;
            } else {
                pIt->cur->key = next->key;
                pIt->cur->val = next->val;
                pIt->cur->next = next->next;
                if (next < pIt->cur) {
                    ret = pIt->cur + 1;
                }
            }
            NiRefObject* pVal = next->val.m_pObject;
            next->next = 0;
            if (pVal) {
                pVal->DecRefCount();
            }
            ++tbl->freeCount;
        }
        ScatterEntry_141ad65d0* c = ret;
        bool go = true;
        while (go) {
            if (c >= end || c->next) {
                go = false;
            } else {
                ++c;
            }
        }
        pIt->cur = c;
    }
};

// src: reasoned (BSTScatterTable visit-and-prune loop over NiRefObject entries)
void ScatterTable_141ad65d0::VisitAndPrune(void* visitor) {
    ScatterEntry_141ad65d0* c = 0;
    ScatterEntry_141ad65d0* end = 0;
    if (entries) {
        c = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (c >= end || c->next) {
                go = false;
            } else {
                ++c;
            }
        }
    }
    iterator it;
    it.cur = c;
    ScatterEntry_141ad65d0* end2 = entries ? entries + capacity : 0;
    uint32_t st = 1;
    while (it.cur != end2) {
        if (st != 1) {
            break;
        }
        uint32_t k = it.cur->key;
        NiPointer_141ad65d0* pVal = &it.cur->val;
        bool doErase = false;
        st = lambda_037b8cc2_op_call(visitor, k, pVal, &doErase);
        if (doErase) {
            ScatterEraser_141ad65d0 eraser = { &it };
            eraser.EraseAndAdvance(this, end);
        } else {
            ScatterEntry_141ad65d0* c2 = it.cur;
            do {
                ++c2;
            } while (c2 < end && !c2->next);
            it.cur = c2;
        }
    }
}
}   // namespace f4m_141ad65d0

// @f4 0x141ad67c0
// BSTScatterTableBase<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1181
namespace f4m_141ad67d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

class MemoryManager
{
public:
    void Deallocate(void* ptr, bool aligned);

    static void Free(void* ptr)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(ptr, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct CategoryFadeDesc
{
    long refCount;
};

struct CategoryFadePtr
{
    CategoryFadeDesc* ptr;

    explicit CategoryFadePtr(CategoryFadeDesc* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    CategoryFadePtr(const CategoryFadePtr& other) : ptr(other.ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    void Release()
    {
        CategoryFadeDesc* old = ptr;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                MemoryManager::Free(old);
            }
        }
    }
};

struct FadeTableEntry
{
    uint32_t key;
    CategoryFadePtr value;
    FadeTableEntry* next;

    FadeTableEntry& BSTScatterTableEntry_op_assign_2(const FadeTableEntry& other);
};

struct ConditionalRemoveFunctor
{
    uint32_t lambda_1c3be51a_op_call(uint32_t key, CategoryFadePtr value, bool& shouldDelete) const;
};

struct FadeScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FadeTableEntry* sentinel;
    uint64_t pad18;
    FadeTableEntry* entries;

    struct Iterator
    {
        FadeTableEntry* current;
        FadeTableEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (entries)
        {
            it.current = entries;
            it.end = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    FadeTableEntry* EndPtr() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ConditionalRemoveImpl_4(const ConditionalRemoveFunctor& aFunctor);
};

void FadeScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_4(const ConditionalRemoveFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    FadeTableEntry* tableEnd = initial.end;
    FadeTableEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        FadeTableEntry* const& currentEntry = curr.current;
        CategoryFadeDesc* fadeDesc = currentEntry->value.ptr;
        bool bshouldDelete = false;
        result = aFunctor.lambda_1c3be51a_op_call(currentEntry->key, CategoryFadePtr(fadeDesc), bshouldDelete);
        if (bshouldDelete)
        {
            FadeTableEntry* entry = curr.current;
            FadeTableEntry* next = entry->next;
            if (next)
            {
                FadeTableEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    FadeTableEntry* bucket = entries + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    entry->BSTScatterTableEntry_op_assign_2(*next);
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            FadeTableEntry* entry = curr.current;
            do
            {
                ++entry;
            } while (entry < tableEnd && !entry->next);
            curr.current = entry;
        }
    }
}
}   // namespace f4m_141ad67d0

// @f4 0x141ad6e50
// Find<unsigned int,<lambda_1b7da97398e3ff66986c74b98dd03a9e>,BSTSmallArrayHeapAllocator<8>,int>   bstarrayalg.h:197
namespace f4m_141ad6e60 {
struct IdArray {
    uint32_t flags;
    uint32_t pad04;
    union {
        uint32_t* heapData;
        uint32_t inlineData[2];
    };
    uint32_t count;
};

struct IdQuery {
    const uint32_t* currentId;
    void* lookupTable;
    uint32_t* outValue;
};

struct LookupEntry {
    uint32_t pad00[0x24];
    uint32_t value;
    uint32_t unknown94;
    uint32_t flags98;
};

LookupEntry* BSAudioManager_SyncedPlaybackManager_GetSoundForID(void* table, uint32_t id);

uint32_t Find_f(IdArray* ids, uint32_t, uint32_t start, IdQuery* query)
{
    const uint32_t count = ids->count;
    int32_t found = -1;
    for (uint32_t i = start; i < count && found == -1; ++i) {
        const uint32_t* data = (ids->flags & 0x80000000u) ? ids->inlineData : ids->heapData;
        uint32_t id = data[i];
        if (id != *query->currentId) {
            LookupEntry* entry = BSAudioManager_SyncedPlaybackManager_GetSoundForID(query->lookupTable, id);
            if ((bool)((entry->flags98 >> 7) & 1u)) {
                *query->outValue = entry->value;
                found = i;
            }
        }
    }
    return found;
}
}   // namespace f4m_141ad6e60

// @f4 0x141ad6ef0
// Find<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>,BSTArrayHeapAl   bstarrayalg.h:197
namespace f4m_141ad6f00 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ad6f00

// @f4 0x141ad6f40
// Find<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>   bstarrayalg.h:220
namespace f4m_141ad6f50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ad6f50

// @f4 0x141ad6f90
// Find<BSTSmallArray<unsigned int,2> *,ArrayEqualFunctor<BSTSmallArray<unsigned int,2> *,BSTSmallArray<unsigned int,2> *>,BSTArrayHeapAllocator,BSTSmallArray<unsigned int,2> *>   bstarrayalg.h:197
namespace f4m_141ad6fa0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_4(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ad6fa0

// @f4 0x141ad6fe0
// Find<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator,BSTSmallArray<unsigned int,2> *>   bstarrayalg.h:220
namespace f4m_141ad6ff0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_5(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141ad6ff0

// @f4 0x141ad7030
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int,2> > >   bstarray.h:676
namespace f4m_141ad7040 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

// BSTArrayBase::~BSTArrayBase (shared code, called by placeholder as BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class and member names)
class BSTSmallArrayHeapAllocatorCore {
public:
    enum {
        kLocal = 0x80000000
    };

    void Deallocate();
    void* GetData() const { return (uiCapacity & kLocal) ? const_cast<void**>(&pHeapData) : pHeapData; }

    unsigned int uiCapacity;
    void* pHeapData;
};

// src: PC_PDB_2019 (class name)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
};

// src: PC_PDB_2019 0x141ad7040
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int, 2> >&);
}   // namespace f4m_141ad7040

// @f4 0x141ad74b0
// BSTScrapSet<BSGameSound *>::ForEach<<lambda_971cc72a4f050b4f99a64069be6395d3> >   bstscrapset.h:82
namespace f4m_141ad74c0 {
extern "C" int BSTBTreePolicy_IterateNode(void* self, void* arg);
extern "C" void BSGameSound_SetVolume(void* self, float value);

struct Cls_141ad74c0 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Sub_141ad74c0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[0x30];
    uint32_t unk68;
};

struct Inner_141ad74c0 {
    uint8_t unk00[0xa4];
    float unk_a4;
};

extern "C" void BSTScrapSet_ForEach(Cls_141ad74c0* self, void* arg)
{
    Sub_141ad74c0* sub = reinterpret_cast<Sub_141ad74c0*>(self->unk10);
    void* argHome = arg;
    if (sub == nullptr) {
        return;
    }
    uint32_t count = sub->unk68;
    if (count == 0) {
        return;
    }
    uint8_t* base = reinterpret_cast<uint8_t*>(sub);
    uint8_t* rbx = base + 0x30;
    ptrdiff_t delta = base - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (BSTBTreePolicy_IterateNode(rcx, &argHome) != 1) {
                return;
            }
        }
        Inner_141ad74c0* inner = *reinterpret_cast<Inner_141ad74c0**>(rbx + delta);
        BSGameSound_SetVolume(inner, inner->unk_a4);
        rbx += 8;
        --count;
    } while (count != 0);
    void* rcx = *reinterpret_cast<void**>(rbx);
    if (rcx != nullptr) {
        BSTBTreePolicy_IterateNode(rcx, &argHome);
    }
}
}   // namespace f4m_141ad74c0

// @f4 0x141ad7560
// BSTArray<unsigned int,BSScrapArrayAllocator>::ForEach<<lambda_f892e5bfafb70d9bfaa1786740dfff0c> >   bstarray.h:700
namespace f4m_141ad7570 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace BSContainer
{
    enum ForEachResult
    {
        Continue = 1
    };
}

class Visitor
{
public:
    BSContainer::ForEachResult lambda_f892e5bf_op_call(uint32_t value) const;
};

class BSTArray
{
public:
    BSContainer::ForEachResult BSTArray_ForEach_3(const Visitor& functor);

    uint8_t unknown000[0x8];
    uint32_t* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::BSTArray_ForEach_3(const Visitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor.lambda_f892e5bf_op_call(value);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace f4m_141ad7570

// @f4 0x141ad75f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1505
namespace f4m_141ad7600 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1,
    };
}

// src: PC_PDB_2019 (BSGameSound: its state flags at 0x98)
class BSGameSound
{
public:
    void Stop(bool abImmediate);

    char cData00[0x98];
    unsigned int uiFlagsLow : 10;   // 0x98
    unsigned int bStopped : 1;
    unsigned int bPlaying : 1;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

namespace
{
    // Stops every sound in the table at once and marks it stopped.
    // src: PC_PDB_2019 (anonymous SoundKiller)
    struct SoundKiller
    {
        BSContainer::ForEachResult operator()(const unsigned int& arKey, BSGameSound* apSound) const
        {
            apSound->Stop(true);
            apSound->bStopped = 1;
            apSound->bPlaying = 0;
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 (BSTScatterTableBase: the capacity at 0x04, the entries at 0x20; entry = key, value, next)
template <class Traits>
class BSTScatterTableBase;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    char cTableData[0x18];
    Entry* pEntries;        // 0x20
};

// Calls the functor on every entry until it asks to stop.
// src: PC_PDB_2019 0x141ad7600
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
template <class Functor>
void BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >::ForEachImpl(const Functor& aFunctor) const
{
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        if (aFunctor(it->kKey, it->kValue) == BSContainer::kStop)
            break;
    }
}

template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> >::ForEachImpl<SoundKiller>(const SoundKiller& aFunctor) const;
}   // namespace f4m_141ad7600

// @f4 0x141ad76a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1505
namespace f4m_141ad76b0 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_09be600c_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_09be600c_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_141ad76b0

// @f4 0x141ad7740
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1505
namespace f4m_141ad7750 {
class BSISoundCategory;

class BSGameSound {
public:
    bool IsInCategory(const BSISoundCategory* category, bool flag) const;
};

class BSSoundMessage {
public:
    uint8_t pad00[0x38];
    uint32_t soundID;
};

enum PROCESS_AUDIO_MESSAGE_RESULT {
    PROCESS_AUDIO_MESSAGE_HANDLED = 1
};

struct Table_141ad7750;
struct Visitor_141ad7750;

class BSAudioManager {
    friend struct Table_141ad7750;
protected:
    BSSoundMessage* GetFreeMessage(BSSoundMessage* msg);
    PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage* msg);
    void FreeMessage(BSSoundMessage* msg);
};

struct Entry_141ad7750 {
    uint32_t soundID;
    BSGameSound* sound;
    Entry_141ad7750* next;
};

// Q14: Single-pointer aggregate wrappers preserve original callee-saved register priority {rbx, rdi, rsi, rbp, r14, r15}.
struct EntryCursor_141ad7750 {
    Entry_141ad7750* ptr;
};

struct SoundMessageRef_141ad7750 {
    BSSoundMessage* ptr;
};

struct Visitor_141ad7750 {
    const BSISoundCategory** pCategory;
    BSAudioManager* pAudioMgr;
    BSSoundMessage** pMsg;
};

struct Table_141ad7750 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_141ad7750* entries;

    Entry_141ad7750* End() const {
        return entries ? entries + cap : 0;
    }

    // Iterates occupied hash-table entries, checks sound category, and processes audio messages.
    // src: PC_PDB_2019 0x141ad7750
    void ForEachImpl_141ad7750(Visitor_141ad7750* vis) const;
};

void Table_141ad7750::ForEachImpl_141ad7750(Visitor_141ad7750* vis) const {
    EntryCursor_141ad7750 cur = { 0 };
    EntryCursor_141ad7750 scanEnd = { 0 };
    if (entries) {
        cur.ptr = entries;
        scanEnd.ptr = entries + cap;
        bool searching = true;
        while (searching) {
            if (cur.ptr >= scanEnd.ptr || cur.ptr->next) {
                searching = false;
            } else {
                ++cur.ptr;
            }
        }
    }
    Entry_141ad7750* end = End();
    while (cur.ptr != end) {
        BSGameSound* sound = cur.ptr->sound;
        uint32_t soundID = cur.ptr->soundID;
        if (sound->IsInCategory(*vis->pCategory, false)) {
            SoundMessageRef_141ad7750 msg = { vis->pAudioMgr->GetFreeMessage(*vis->pMsg) };
            msg.ptr->soundID = soundID;
            PROCESS_AUDIO_MESSAGE_RESULT result = vis->pAudioMgr->ProcessMessage(msg.ptr);
            if (result != PROCESS_AUDIO_MESSAGE_HANDLED) {
                vis->pAudioMgr->FreeMessage(msg.ptr);
            }
        }
        do {
            ++cur.ptr;
        } while (cur.ptr < scanEnd.ptr && !cur.ptr->next);
    }
}
}   // namespace f4m_141ad7750

// @f4 0x141ad7820
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1505
namespace f4m_141ad7830 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_1be2ce7b_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_2(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_1be2ce7b_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_141ad7830

// @f4 0x141ad78c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1505
namespace f4m_141ad79c0 {
struct Entry_141ad79c0 {
    uint32_t key;
    uint32_t padKey;
    void* val;
    Entry_141ad79c0* next;
};

struct Iter_141ad79c0 {
    Entry_141ad79c0* cur;
    Entry_141ad79c0* end;

    Iter_141ad79c0(Entry_141ad79c0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_141ad79c0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_141ad79c0* entries;

    Iter_141ad79c0 Begin() const {
        return Iter_141ad79c0(entries, cap);
    }

    Entry_141ad79c0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor_141ad79c0 {
    void** pTarget;
    void* f08;
    void* f10;
};
extern "C" void __fastcall BSAudioManager_HandleRegisterMovingSound(void* f08, uint32_t key, void* f10);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x141ad79c0
void Traverse_141ad79c0(Table_141ad79c0* table, Visitor_141ad79c0* vis) {
    Iter_141ad79c0 it = table->Begin();
    Entry_141ad79c0* end = table->End();
    while (it.cur != end) {
        if (*vis->pTarget == it.cur->val) {
            BSAudioManager_HandleRegisterMovingSound(vis->f08, it.cur->key, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace f4m_141ad79c0

// @f4 0x141ad7970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1505
namespace f4m_141ad7a70 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// src: reasoned names (only the id halves at +0x48/+0x50 and the flags at +0x98 are used here)
class BSGameSound
{
public:
    char cSoundData[0x48];
    unsigned int uiIDLow;
    unsigned int uiPad4C;
    unsigned int uiIDHigh;
    char cStateData[0x44];
    unsigned int uiFlags;
};

// The lambda passed to ForEach (captures the id and the result by reference): find the first live sound with that id.
struct FindSoundByIDFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, BSGameSound* const& arpSound) const
    {
        const unsigned __int64 uiID = (static_cast<unsigned __int64>(arpSound->uiIDHigh) << 32) | arpSound->uiIDLow;
        if (uiID == ruiID && !(arpSound->uiFlags & 1))
            rpFound = arpSound;
        return rpFound ? BSContainer::kStop : BSContainer::kContinue;
    }
    const unsigned __int64& ruiID;
    BSGameSound*& rpFound;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FindSoundByIDFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141ad7a70
void BSTScatterTableBase_ForEachImpl_3(const TargetTable* apTable, const FindSoundByIDFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_141ad7a70

// @f4 0x141ad7a20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1505
namespace f4m_141ad7b20 {
int lambda_5d82e822_op_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_4(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = lambda_5d82e822_op_call(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_141ad7b20

// @f4 0x141ad7ac0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1505
namespace f4m_141ad78d0 {
class BSISoundCategory;
class BSGameSoundSet;

// src: PC_PDB_2019 (BSGameSound), the functions used here
class BSGameSound
{
public:
    bool IsInCategory(const BSISoundCategory* apCategory, bool abRecursive) const;
    void Pause(bool abFade);
    void UnPause(bool abFade);
};

// BSTBTreePolicy<BSGameSound*, BSGameSound*, BSTScrapSet<BSGameSound*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl
bool BSTBTreePolicy_SetAtImpl(BSGameSoundSet* apSet, BSGameSound* const& akKey, BSGameSound* const& akValue);

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage>)
struct SoundEntry
{
    unsigned int uiKey;     // 00
    BSGameSound* pValue;    // 08
    SoundEntry*  pNext;     // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase<... unsigned int -> BSGameSound* ...>), the fields used here
struct SoundTable
{
    unsigned int uiPad;      // 00
    unsigned int uiSize;     // 04
    unsigned int uiFree;     // 08
    unsigned int uiLastFree; // 0c
    SoundEntry*  pTerminator;// 10
    void*        pAllocator; // 18
    SoundEntry*  pTable;     // 20
};

// The captures of the lambda in BSAudioManager.cpp that pauses or resumes the sounds of one category.
struct PauseCategoryFunctor
{
    const BSISoundCategory* const& pCategory;
    const bool& bRecursive;
    const bool& bUnPause;
    BSGameSoundSet& kSounds;
    const bool& bPause;

    void operator()(BSGameSound* apSound) const
    {
        if (apSound && apSound->IsInCategory(pCategory, bRecursive))
        {
            if (bUnPause)
                apSound->UnPause(true);
            BSTBTreePolicy_SetAtImpl(&kSounds, apSound, apSound);
            if (bPause)
                apSound->Pause(true);
        }
    }
};

// src: PC_PDB_2019 0x141ad78d0 (BSTScatterTableBase<...>::ForEachImpl<lambda>): calls the functor on every value.
void BSTScatterTableBase_ForEachImpl_5(const SoundTable* apTable, const PauseCategoryFunctor& aFunctor)
{
    SoundEntry* pEntry = 0;
    SoundEntry* pTableEnd = 0;
    if (apTable->pTable)
    {
        pEntry = apTable->pTable;
        pTableEnd = apTable->pTable + apTable->uiSize;
        bool bFound = false;
        while (!bFound && pEntry < pTableEnd)
        {
            if (pEntry->pNext)
                bFound = true;
            else
                ++pEntry;
        }
    }
    SoundEntry* pEnd = apTable->pTable ? apTable->pTable + apTable->uiSize : 0;
    while (pEntry != pEnd)
    {
        aFunctor(pEntry->pValue);
        do
            ++pEntry;
        while (pEntry < pTableEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_141ad78d0

// @f4 0x141ad7bb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1505
namespace f4m_141ad7bc0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A playing sound.  src: RTTI; layout src: reasoned (volume at +0xa4)
class BSGameSound {
public:
    // BSGameSound::SetVolume  // src: modding community (Buffout 4 PDB)
    void BSGameSound_SetVolume(float volume);

    uint8_t pad00[0xa4];
    float volume;
};

// A hash table: sound ids to sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundTable {
public:
    struct Entry {
        uint32_t key;
        BSGameSound* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_9a9c7dadf79dd0104f410385252f1103_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_6(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_9a9c7dadf79dd0104f410385252f1103_: sets each sound's volume again (its type has no name in C++).
struct ResetVolumes9a9c7dad {
    BSContainer::ForEachResult operator()(uint32_t& id, BSGameSound*& sound)
    {
        sound->BSGameSound_SetVolume(sound->volume);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundTable::BSTScatterTableBase_ForEachImpl_6<ResetVolumes9a9c7dad>(ResetVolumes9a9c7dad& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_141ad7bc0

// @f4 0x141ad7c50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1505
namespace f4m_141ad7c60 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// src: reasoned names (only the owner at +0x78 and the flags at +0x98 are used here)
class BSGameSound
{
public:
    char cSoundData[0x78];
    const void* pOwner;
    char cStateData[0x18];
    unsigned int uiFlags;
};

// The lambda passed to ForEach (captures the owner by reference): flag every sound of that owner.
struct FlagSoundsOfOwnerFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, BSGameSound* const& arpSound) const
    {
        if (arpSound->pOwner == rpOwner)
            arpSound->uiFlags |= 0x8000;
        return BSContainer::kContinue;
    }
    const void* const& rpOwner;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FlagSoundsOfOwnerFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141ad7c60
void BSTScatterTableBase_ForEachImpl_7(const TargetTable* apTable, const FlagSoundsOfOwnerFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_141ad7c60

// @f4 0x141ad7ce0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ForEachImpl<BSTScrapSet<BSGameSound *>::SetForEachConstShimFunctor<<lambda_971cc72a4f050b4   bstbtree.h:380
namespace f4m_141ad7cf0 {
struct Part;
void BSTBTreePolicy_IterateNode(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BSTBTreePolicy_ForEachImpl();
};

// Hands the part on when there is one.
void Owner::BSTBTreePolicy_ForEachImpl()
{
    if (part)
        BSTBTreePolicy_IterateNode(part);
}
}   // namespace f4m_141ad7cf0

// @f4 0x141ad7cf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1520
namespace f4m_141ad7d00 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int SourceInvalidator_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_8(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = SourceInvalidator_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_141ad7d00

// @f4 0x141ad7df0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:342
namespace f4m_141ad7e00 {
// src: PDB 1.10.155
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSGameSound *, BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<unsigned int>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSGameSound *, BSTScatterTableDefaultKVStorage> >,
// 8> >::GetAt<BSGameSound *>

struct BSGameSound;

struct SoundEntry
{
  unsigned int Key;    // 0x00
  BSGameSound* Value;  // 0x08
  SoundEntry* pNext;   // 0x10
};

struct SoundTable
{
  char gap0;                // 0x00
  unsigned int uiSize;      // 0x04
  unsigned int uiFree;      // 0x08
  unsigned int uiLastFree;  // 0x0c
  SoundEntry* pTerminator;  // 0x10
};

bool BSTScatterTableKernel_GetAt(SoundTable* table, const SoundEntry* apTable, unsigned int auiHashValue,
                   const unsigned int* aKey, BSGameSound** aValue)
{
  const SoundEntry* found = nullptr;
  if (apTable != nullptr)
  {
    const SoundEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
    checkEntry:
      if (entry->Key == *aKey)
        goto foundEntry;
      entry = entry->pNext;
      if (entry == nullptr)
        goto done;
      if (entry != table->pTerminator)
        goto checkEntry;
      goto done;
    foundEntry:
      found = entry;
    }
  }
done:

  const bool result = found != nullptr;
  if (result)
    *aValue = found->Value;
  return result;
}
}   // namespace f4m_141ad7e00

// @f4 0x141ad7e60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_141ad7e70 {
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
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_141ad7e70

// @f4 0x141ad7ed0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:342
namespace f4m_141ad7ee0 {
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
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_141ad7ee0

// @f4 0x141ad7f40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:342
namespace f4m_141ad7f50 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_4(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_141ad7f50

// @f4 0x141ad7fb0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:342
namespace f4m_141ad7fc0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_5(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_141ad7fc0

// @f4 0x141ad8080
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:342
namespace f4m_141ad8090 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSTSmartPointer_op_assign(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_6(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSTSmartPointer_op_assign(destination, &found->value);
    }
    return result;
}
}   // namespace f4m_141ad8090

// @f4 0x141ad80f0
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:342
namespace f4m_141ad8100 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSTSmartPointer_op_assign_2(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_7(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSTSmartPointer_op_assign_2(destination, &found->value);
    }
    return result;
}
}   // namespace f4m_141ad8100

// @f4 0x141ad8160
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:342
namespace f4m_141ad8170 {
// Hash table lookup: finds a_key in the bucket chain for a_hash and, when found, copies the entry's value to a_value.
// Returns whether the key was found.

struct Value
{
	void BSTSmartPointer_op_assign_3(const uint64_t* a_source);
};

struct HashEntry
{
	uint64_t key;     // 00
	uint64_t value;   // 08
	HashEntry* next;  // 10
};

struct HashTable
{
	bool BSTScatterTableKernel_GetAt_8(HashEntry* a_entries, uint32_t a_hash, const uint64_t* a_key, Value* a_value);

	uint32_t unk00;     // 00
	uint32_t capacity;  // 04
	uint64_t unk08;     // 08
	HashEntry* sentinel;  // 10
};

bool HashTable::BSTScatterTableKernel_GetAt_8(HashEntry* a_entries, uint32_t a_hash, const uint64_t* a_key, Value* a_value)
{
	HashEntry* found = 0;
	if (a_entries) {
		HashEntry* entry = &a_entries[a_hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == *a_key) {
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != sentinel);
		}
	}
	bool result = found != 0;
	if (result)
		a_value->BSTSmartPointer_op_assign_3(&found->value);
	return result;
}
}   // namespace f4m_141ad8170

// @f4 0x141ad81d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:342
namespace f4m_141ad81e0 {
struct RefObject_141ad81e0 {
    long refCount;
};

struct Object_141ad81e0 {
    uint32_t key;
    uint32_t unk04;
    RefObject_141ad81e0* value;
    Object_141ad81e0* next;
};

struct HashTable_141ad81e0 {
    uint32_t unk00;
    uint32_t bucketMask;
    uint64_t unk08;
    Object_141ad81e0* end;
    uint64_t unk18;
    Object_141ad81e0* buckets;
};
void SyncedSeekInfo_scalar_deleting_destructor(void*,int);

bool BSTScatterTableKernel_GetAt_9(HashTable_141ad81e0* table, Object_141ad81e0* buckets, uint32_t hash, const uint32_t* key, RefObject_141ad81e0** slot)
{
    Object_141ad81e0* found = 0;
    if (buckets != 0)
    {
        uint64_t index = (uint64_t)(table->bucketMask - 1) & hash;
        Object_141ad81e0* node = &buckets[index];
        if (node != 0 && node->next != 0)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }

    bool any = found != 0;
    if (any)
    {
        RefObject_141ad81e0* incoming = found->value;
        RefObject_141ad81e0* previous = *slot;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            *slot = incoming;
            if (previous != 0)
            {
                if (!_InterlockedDecrement(&previous->refCount))
                    SyncedSeekInfo_scalar_deleting_destructor((void*)previous, 1);
            }
        }
    }
    return any;
}
}   // namespace f4m_141ad81e0

// @f4 0x141ad8270
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:342
namespace f4m_141ad8280 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSTSmartPointer_op_assign_4(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_10(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSTSmartPointer_op_assign_4(destination, &found->value);
    }
    return result;
}
}   // namespace f4m_141ad8280

// @f4 0x141ad82e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:342
namespace f4m_141ad82f0 {
struct Object_141ad82f0 {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct HashEntry_141ad82f0 {
    uint32_t key;             
    uint32_t unk04;           
    Object_141ad82f0* value;  
    HashEntry_141ad82f0* next;          
};

struct HashTable_141ad82f0 {
    uint32_t unk00;           
    uint32_t mask;            
    uint64_t field08;           
    HashEntry_141ad82f0* end;           
    uint64_t unk18;           
    HashEntry_141ad82f0* buckets;       
};

bool BSTScatterTableKernel_GetAt_11(HashTable_141ad82f0* table, HashEntry_141ad82f0* buckets, uint32_t hash, const uint32_t* key, Object_141ad82f0** out)
{
    HashEntry_141ad82f0* found = 0;
    if (buckets) {
        HashEntry_141ad82f0* entry = &buckets[(table->mask - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        Object_141ad82f0* incoming = found->value;
        Object_141ad82f0* current = *out;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->field08);
            *out = incoming;
            if (current && _InterlockedDecrement((long*)&current->field08) == 0)
                current->unk08();
        }
    }

    return result;
}
}   // namespace f4m_141ad82f0

// @f4 0x141ad83f0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,B   bstbtree.h:531
namespace f4m_141ad8400 {
class BSGameSound;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSGameSound *, BSGameSound *,
                       BSTScrapSet<BSGameSound *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BSGameSoundScrapTree;

template <>
class BSTBTreePolicy<BSGameSound *, BSGameSound *,
                     BSTScrapSet<BSGameSound *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSGameSound *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BSGameSound * scrap set.
template <>
bool BSGameSoundScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_141ad8400

// @f4 0x141ad86d0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,B   bstbtree.h:461
namespace f4m_141ad86e0 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node141ad86e0 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node141ad86e0* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls141ad86e0 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node141ad86e0* f18;   // +0x18
};

struct A141ad86e0 {
    void* f0;
    void* f8;
};

struct S141ad86e0 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls141ad86e0*, Node141ad86e0*, int*, A141ad86e0*, void*, void*, S141ad86e0*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls141ad86e0*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls141ad86e0* self, Node141ad86e0** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node141ad86e0* cur = *pp;
    A141ad86e0 a;
    a.f8 = 0;
    int status = 0;
    S141ad86e0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node141ad86e0* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node141ad86e0*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_141ad86e0

// @f4 0x141ad87b0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::E   bstbtree.h:507
namespace f4m_141ad87c0 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_141ad87c0

// @f4 0x141ad8850
// IsInArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>,BSTArrayH   bstarrayalg.h:305
namespace f4m_141ad8860 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* a, const BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray& array, BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*& key, BSTEventSinkBSAudioUtil_MasterVolumeChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141ad8860

// @f4 0x141ad88b0
// IsInArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>   bstarrayalg.h:310
namespace f4m_141ad88c0 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray& array, BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141ad88c0

// @f4 0x141ad8910
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<BSGameSound *>::SetForEachConstShimFunctor<<lambda_971cc72a4f050b4   bstbtree.h:1018
namespace f4m_141ad8920 {
namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};
}

class BSGameSound
{
public:
	void SetVolume(float afVolume);

	float VolumeAt0xA4() const { return *(const float*)((const char*)this + 0xa4); }
};

class BSTObjectArenaScrapAlloc;

template <class T> class BSTScrapSet
{
public:
	struct Entry
	{
		T Key;
	};

	template <class F> struct SetForEachConstShimFunctor
	{
		F& rFunctor;

		BSContainer::ForEachResult operator()(const Entry& arEntry) const
		{
			rFunctor(arEntry.Key);
			return BSContainer::Continue;
		}
	};
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Unused> class BSTBTreePolicy
{
public:
	enum
	{
		MAX_KEYS = 6
	};

	struct Node
	{
		Entry Keys[MAX_KEYS];
		Node* Children[MAX_KEYS + 1];
		unsigned int uiCount;
	};

	// src: PC_PDB_2019 0x141ad8920
	template <class F> static BSContainer::ForEachResult IterateNode(const Node* apNode, const F& arFunctor)
	{
		const unsigned int count = apNode->uiCount;
		if (count)
		{
			Node* const* ppChild = apNode->Children;
			const Entry* pKey = apNode->Keys;
			unsigned int i = count;
			do
			{
				if (*ppChild)
				{
					const BSContainer::ForEachResult result = IterateNode(*ppChild, arFunctor);
					if (result != BSContainer::Continue)
						return result;
				}
				const BSContainer::ForEachResult result = arFunctor(*pKey);
				if (result != BSContainer::Continue)
					return result;
				++ppChild;
				++pKey;
			} while (--i);
			return *ppChild ? IterateNode(*ppChild, arFunctor) : BSContainer::Continue;
		}
		return BSContainer::Continue;
	}
};

// Brings each playing sound's volume up to date.
struct RefreshSoundVolume
{
	void operator()(BSGameSound* apSound) const { apSound->SetVolume(apSound->VolumeAt0xA4()); }
};

typedef BSTBTreePolicy<BSGameSound*, BSGameSound*, BSTScrapSet<BSGameSound*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> SoundSetPolicy;
template BSContainer::ForEachResult SoundSetPolicy::IterateNode<BSTScrapSet<BSGameSound*>::SetForEachConstShimFunctor<const RefreshSoundVolume> >(
    const SoundSetPolicy::Node* apNode, const BSTScrapSet<BSGameSound*>::SetForEachConstShimFunctor<const RefreshSoundVolume>& arFunctor);
}   // namespace f4m_141ad8920

// @f4 0x141ad89b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_141ad89c0 {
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
}   // namespace f4m_141ad89c0

// @f4 0x141ad8a70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:962
namespace f4m_141ad8a80 {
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

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141ad8a80

// @f4 0x141ad8b30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_141ad8b40 {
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

void BSTScatterTableBase_KillTable_3(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141ad8b40

// @f4 0x141ad8bf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:962
namespace f4m_141ad8c00 {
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

void BSTScatterTableBase_KillTable_4(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_141ad8c00

// @f4 0x141ad8cb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:962
namespace f4m_141ad8cc0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct Cls_141ad8cc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_141ad8cc0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted_141ad8cc0 {
    volatile long refCount;
};

extern "C" void BSTScatterTableBase_KillTable_5(Cls_141ad8cc0* self, void (*callback)(void*, void*), uint8_t flag)
{
    Entry_141ad8cc0* entry = static_cast<Entry_141ad8cc0*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    void* ref = entry->unk08;
                    entry->unk10 = nullptr;
                    if (ref != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted_141ad8cc0*>(ref)->refCount) == 0) {
                            if (DAT_1438cce00 != 2) {
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(&DAT_1438cc980, ref, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry_141ad8cc0*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->unk20;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_141ad8cc0

// @f4 0x141ad8f00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:962
namespace f4m_141ad8f10 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct Cls_141ad8cc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_141ad8cc0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted_141ad8cc0 {
    volatile long refCount;
};

extern "C" void BSTScatterTableBase_KillTable_6(Cls_141ad8cc0* self, void (*callback)(void*, void*), uint8_t flag)
{
    Entry_141ad8cc0* entry = static_cast<Entry_141ad8cc0*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    void* ref = entry->unk08;
                    entry->unk10 = nullptr;
                    if (ref != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted_141ad8cc0*>(ref)->refCount) == 0) {
                            if (DAT_1438cce00 != 2) {
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(&DAT_1438cc980, ref, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry_141ad8cc0*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->unk20;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_141ad8f10

// @f4 0x141ad9010
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:962
namespace f4m_141ad9020 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_141ad9020()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_141ad9020
{
public:
	virtual ~RefObject_141ad9020();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_141ad9020
{
	RefObject_141ad9020* m_object;

	~RefPointer_141ad9020()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_141ad9020
{
	void* m_key;                        // 00
	RefPointer_141ad9020 m_value;       // 08
	HashMapEntry_141ad9020* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_141ad9020
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_141ad9020* m_entries;  // 20

	void BSTScatterTableBase_KillTable_7(void (*a_visit)(HashMapEntry_141ad9020*, RefPointer_141ad9020*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_141ad9020::BSTScatterTableBase_KillTable_7(void (*a_visit)(HashMapEntry_141ad9020*, RefPointer_141ad9020*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_141ad9020* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_141ad9020* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_141ad9020* entries = m_entries;
			GetMemoryManager_141ad9020().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_141ad9020

// @f4 0x141ad90e0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:962
namespace f4m_141ad90f0 {
extern char BSTScatterTableKernel_NoOpFunctor_6;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_8(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_9(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_8(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_6, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141ad90f0

// @f4 0x141ad9200
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:962
namespace f4m_141ad9210 {
struct MemoryManager;
struct TableValue;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct TableEntry {
    uint64_t key;
    TableValue* value;
    TableEntry* next;
};

typedef void (*EntryVisitor)(const uint64_t& key, TableValue*& value);

struct EntryTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

static inline void ReleaseStorage(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_KillTable_10(EntryTable* table, EntryVisitor visit, bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry) {
        for (uint32_t remaining = table->capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                visit(entry->key, entry->value);
                entry->next = 0;
            }
        }
        if (releaseStorage) {
            ReleaseStorage(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeHint = table->freeSlots = table->capacity;
}
}   // namespace f4m_141ad9210

// @f4 0x141ad92c0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:962
namespace f4m_141ad92d0 {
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

void BSTScatterTableBase_KillTable_11(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141ad92d0

// @f4 0x141ad9380
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:962
namespace f4m_141ad9390 {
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

void BSTScatterTableBase_KillTable_12(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_141ad9390

// @f4 0x141ad9440
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,   bstscattertable.h:962
namespace f4m_141ad9450 {
struct SlotEntry {
    void* field_0;
    char field_8[8];
    void* payload;
};

struct SlotTable {
    char field_0[4];
    uint32_t count;
    uint32_t field_8;
    uint32_t field_c;
    char field_10[200];
    SlotEntry* entries;
};

typedef void (*SlotCallback)(SlotEntry* entry, void* data);

extern void BSFixedString_dtor(SlotEntry* entry);

void BSTScatterTableBase_KillTable_13(SlotTable* table, SlotCallback callback, bool release)
{
    SlotEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                remaining--;
                if (entry->payload != 0) {
                    callback(entry, entry->field_8);
                    entry->payload = 0;
                    BSFixedString_dtor(entry);
                }
                entry++;
            } while (remaining != 0);
        }
        if (release) {
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_8 = table->count;
    table->field_c = table->count;
}
}   // namespace f4m_141ad9450

// @f4 0x141ad94e0
// BSTScatterTableBase<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:962
namespace f4m_141ad94f0 {
// Empties a scatter table, handing every live entry to a functor and releasing
// its value, then optionally returning the entry storage to the memory manager.
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategoryUtils::FadeType,
// BSTSmartPointer<CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,...>,8>::KillTable  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];   // MemoryManager::Instance::`2'::cbuffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;          // MemoryManager::Instance::`2'::uiinitFence  // src: PDB 1.10.155

void MemoryManager_Deallocate(unsigned char* pool, void* pPtr, bool abFree);   // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* pool, unsigned* pInitFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155

namespace BSISoundCategoryUtils {
enum FadeType {
};
}

// Fading description stored as the table value.
struct CategoryFadeDesc {
    long uiRefCount;                    // +0x00  // src: PDB 1.10.155
};

// Intrusive-reference-counted owning pointer.
template <class T>
struct BSTSmartPointer {
    T* pPtr;                            // +0x00
};

template <class TKey, class TValue>
struct BSTScatterTableEntry {
    TKey Key;                           // +0x00
    TValue Value;                       // +0x08
    BSTScatterTableEntry<TKey, TValue>* pNext;  // +0x10
};

typedef BSTScatterTableEntry<BSISoundCategoryUtils::FadeType, BSTSmartPointer<CategoryFadeDesc> > FadeEntry;

struct FadeTable {
    unsigned int uiUnused00;            // +0x00
    unsigned int uiSize;                // +0x04
    unsigned int uiFree;                // +0x08
    unsigned int uiLastFree;            // +0x0C
    unsigned char aucUnused10[0x10];    // +0x10
    FadeEntry* pTable;                  // +0x20
};

typedef void (__fastcall *FadeFunctor)(const BSISoundCategoryUtils::FadeType* pKey,
                                       const BSTSmartPointer<CategoryFadeDesc>* pValue);

void BSTScatterTableBase_KillTable_8(FadeTable* table, FadeFunctor functor, bool abFreeMemory)
{
    FadeEntry* pEntry = table->pTable;
    if (pEntry != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pEntry)
        {
            --i;
            if (pEntry->pNext != nullptr)
            {
                functor(&pEntry->Key, &pEntry->Value);
                CategoryFadeDesc* pPtr = pEntry->Value.pPtr;
                pEntry->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
                {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            FadeEntry* pTable = table->pTable;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pTable, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_141ad94f0

// @f4 0x141ad95f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_141ad9600 {
// One chained hash-table slot.
struct Entry_141ad9600
{
    void* key;              // 00
    void* value;            // 08
    Entry_141ad9600* next;  // 10
};

// The table: bucket array at 0x20.
struct Table_141ad9600
{
    int unk00;
    uint32_t count;      // 04
    uint32_t limit;      // 08
    uint32_t unk0C;      // 0C
    void* end;           // 10
    int unk18;
    Entry_141ad9600* buckets;  // 20
};

// Owner of the values the slots point at.
struct Owner_141ad9600
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* value);
};

extern Owner_141ad9600* DAT_145b0d210;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(void* global, void* flag);
void MemoryManager_Deallocate(void* global, void* block, int mode);

// Releases the value of every used slot and optionally frees the bucket array.
void BSTScatterTableBase_KillTable_14(Table_141ad9600* table, int unused, bool freeBuckets)
{
    Entry_141ad9600* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                DAT_145b0d210->unk20(entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            entry = table->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, entry, 0);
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
}   // namespace f4m_141ad9600

// @f4 0x141ad96c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:962
namespace f4m_141ad96d0 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSTArray_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_15(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSTArray_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_141ad96d0

// @f4 0x141ad97c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_141ad97d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// One slot of a hash map: key, an owned block and the chain link; a slot with no link is empty.
struct BlockSlot {
    uint64_t key;
    void* block;
    BlockSlot* next;
};

struct BlockMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    uint64_t unk18;
    BlockSlot* slots;
};

// Frees every block and empties the map; frees the slot table too when release is set.
uint32_t BSTScatterTableBase_KillTable_16(BlockMap* map, void* unused, bool release) {
    BlockSlot* slots = map->slots;
    if (slots) {
        uint32_t remaining = map->capacity;
        BlockSlot* slot = slots;
        while (remaining--) {
            if (slot->next) {
                void* block = slot->block;
                GetMemoryManager().Deallocate(block, false);
                slot->next = 0;
            }
            ++slot;
        }
        if (release) {
            BlockSlot* table = map->slots;
            GetMemoryManager().Deallocate(table, false);
            map->capacity = 0;
            map->slots = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
    return map->capacity;
}
}   // namespace f4m_141ad97d0

// @f4 0x141ad98a0
// RandomElement<BSGameSound *,BSScrapArrayAllocator>   bstarrayalg.inl:487
namespace f4m_141ad98b0 {
unsigned int BSRandom_UnsignedInt(unsigned int value);

struct Table_141ad98b0 {
    void* unk00;           // 00
    void** slots;          // 08
    void* unk10;           // 10
    unsigned int key;      // 18
};

// src: reasoned; the address of the slot BSRandom_UnsignedInt maps the key to. Name unknown.
void** RandomElement_f(const Table_141ad98b0* table)
{
    return &table->slots[BSRandom_UnsignedInt(table->key)];
}
}   // namespace f4m_141ad98b0

// @f4 0x141ad98d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_141ad98e0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ad98e0

// @f4 0x141ad9a40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_141ad9a50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ad9a50

// @f4 0x141ad9bb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_141ad9bc0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ad9bc0

// @f4 0x141ad9d20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:438
namespace f4m_141ad9d30 {
typedef uint32_t _Key_141ad9d30;
struct _Val_141ad9d30 { uint64_t a; uint64_t b; };
struct _Entry_141ad9d30 { _Key_141ad9d30 key; uint32_t pad04; _Val_141ad9d30 val; _Entry_141ad9d30* next; };

extern "C" {
    _Entry_141ad9d30* BSTScatterTableKernel_GetNewEntry_4(void* table, _Entry_141ad9d30* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, _Key_141ad9d30 key, uint32_t seed);
}

static inline void FillEntry_141ad9d30(_Entry_141ad9d30* dst, _Key_141ad9d30 key, const _Val_141ad9d30& val, _Entry_141ad9d30* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_141ad9d30 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_141ad9d30* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert_141ad9d30(_Entry_141ad9d30* entries, uint32_t hash, const _Key_141ad9d30& key, const _Val_141ad9d30& val);
};

bool _Table_141ad9d30::Insert_141ad9d30(_Entry_141ad9d30* entries, uint32_t hash, const _Key_141ad9d30& key, const _Val_141ad9d30& val) {
    bool inserted = false;
    if (entries) {
        _Entry_141ad9d30* slot = &entries[(capacity - 1) & hash];
        _Key_141ad9d30 k = key;
        if (!slot->next) {
            FillEntry_141ad9d30(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_141ad9d30* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                _Entry_141ad9d30* spare = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
                    _Entry_141ad9d30* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry_141ad9d30(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_141ad9d30* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_141ad9d30), slot, sizeof(_Entry_141ad9d30));
                        prev->next = spare;
                        FillEntry_141ad9d30(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ad9d30

// @f4 0x141ad9ec0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:438
namespace f4m_141ad9ed0 {
struct RefObj_141ad9ed0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr_141ad9ed0 {
    RefObj_141ad9ed0* ptr;

    __forceinline SmartPtr_141ad9ed0& operator=(const SmartPtr_141ad9ed0& other) {
        RefObj_141ad9ed0* old = ptr;
        RefObj_141ad9ed0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_141ad9ed0(const SmartPtr_141ad9ed0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141ad9ed0 {
    uint32_t key;
    SmartPtr_141ad9ed0 value;
    ScatterEntry_141ad9ed0* next;

    ScatterEntry_141ad9ed0(const uint32_t& newKey, const SmartPtr_141ad9ed0& newValue, ScatterEntry_141ad9ed0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ad9ed0;
extern ScatterEntry_141ad9ed0* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_141ad9ed0* table, ScatterEntry_141ad9ed0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141ad9ed0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ad9ed0* sentinel;

    bool SetAt(ScatterEntry_141ad9ed0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ad9ed0* value);
};

// src: PC_PDB_2019 0x141ad9ed0
bool ScatterTable_141ad9ed0::SetAt(ScatterEntry_141ad9ed0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ad9ed0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ad9ed0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ad9ed0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ad9ed0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141ad9ed0* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141ad9ed0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ad9ed0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ad9ed0), entry, sizeof(ScatterEntry_141ad9ed0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ad9ed0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ad9ed0

// @f4 0x141ada0a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:438
namespace f4m_141ada0b0 {
struct RefObj_141ada0b0 {
    volatile long refCount;
};

struct SmartPtr_141ada0b0;
extern "C" {
void SyncedSeekInfo_scalar_deleting_destructor(RefObj_141ada0b0* obj, uint32_t flags);
}

struct SmartPtr_141ada0b0 {
    RefObj_141ada0b0* ptr;
    __forceinline SmartPtr_141ada0b0& operator=(const SmartPtr_141ada0b0& other) {
        RefObj_141ada0b0* old = ptr;
        RefObj_141ada0b0* p = other.ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                SyncedSeekInfo_scalar_deleting_destructor(old, 1);
            }
        }
        return *this;
    }
    SmartPtr_141ada0b0(const SmartPtr_141ada0b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141ada0b0 {
    uint32_t key;
    SmartPtr_141ada0b0 value;
    ScatterEntry_141ada0b0* next;
    ScatterEntry_141ada0b0(const uint32_t& newKey, const SmartPtr_141ada0b0& newValue, ScatterEntry_141ada0b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ada0b0;
extern ScatterEntry_141ada0b0* BSTScatterTableKernel_GetNewEntry_6(ScatterTable_141ada0b0* table, ScatterEntry_141ada0b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141ada0b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ada0b0* sentinel;
    bool SetAt(ScatterEntry_141ada0b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ada0b0* value);
};

// src: PC_PDB_2019 0x141ada0b0
bool ScatterTable_141ada0b0::SetAt(ScatterEntry_141ada0b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ada0b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ada0b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ada0b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ada0b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141ada0b0* freeEntry = BSTScatterTableKernel_GetNewEntry_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141ada0b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ada0b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ada0b0), entry, sizeof(ScatterEntry_141ada0b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ada0b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada0b0

// @f4 0x141ada260
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:438
namespace f4m_141ada270 {
struct RefObj_141ada270 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr_141ada270 {
    RefObj_141ada270* ptr;

    __forceinline SmartPtr_141ada270& operator=(const SmartPtr_141ada270& other) {
        RefObj_141ada270* old = ptr;
        RefObj_141ada270* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_141ada270(const SmartPtr_141ada270& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141ada270 {
    uint32_t key;
    SmartPtr_141ada270 value;
    ScatterEntry_141ada270* next;

    ScatterEntry_141ada270(const uint32_t& newKey, const SmartPtr_141ada270& newValue, ScatterEntry_141ada270* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ada270;
extern ScatterEntry_141ada270* BSTScatterTableKernel_GetNewEntry_7(ScatterTable_141ada270* table, ScatterEntry_141ada270* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141ada270 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ada270* sentinel;

    bool SetAt(ScatterEntry_141ada270* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ada270* value);
};

// src: PC_PDB_2019 0x141ada270
bool ScatterTable_141ada270::SetAt(ScatterEntry_141ada270* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ada270* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ada270* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ada270(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ada270* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141ada270* freeEntry = BSTScatterTableKernel_GetNewEntry_7(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141ada270* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ada270(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ada270), entry, sizeof(ScatterEntry_141ada270));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ada270(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada270

// @f4 0x141ada440
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:438
namespace f4m_141ada450 {
struct NiRefObj_141ada450 {
    virtual ~NiRefObj_141ada450();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_141ada450 {
    NiRefObj_141ada450* ptr;

    __forceinline NiPtr_141ada450& operator=(const NiPtr_141ada450& other) {
        NiRefObj_141ada450* old = ptr;
        NiRefObj_141ada450* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_141ada450(const NiPtr_141ada450& other) : ptr(other.ptr) {
        NiRefObj_141ada450* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_141ada450 {
    uint32_t key;
    NiPtr_141ada450 value;
    ScatterEntry_141ada450* next;

    ScatterEntry_141ada450(const uint32_t& newKey, const NiPtr_141ada450& newValue, ScatterEntry_141ada450* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ada450;
extern ScatterEntry_141ada450* BSTScatterTableKernel_GetNewEntry_8(ScatterTable_141ada450* table, ScatterEntry_141ada450* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141ada450 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ada450* sentinel;

    bool SetAt(ScatterEntry_141ada450* entries, uint32_t hash, const uint32_t* key, const NiPtr_141ada450* value);
};

// src: PC_PDB_2019 0x141ada450
bool ScatterTable_141ada450::SetAt(ScatterEntry_141ada450* entries, uint32_t hash, const uint32_t* key, const NiPtr_141ada450* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ada450* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ada450(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ada450* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141ada450* freeEntry = BSTScatterTableKernel_GetNewEntry_8(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141ada450* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ada450(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ada450), entry, sizeof(ScatterEntry_141ada450));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ada450(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada450

// @f4 0x141ada610
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:438
namespace f4m_141ada620 {
struct RefObj_141ada620 {
    volatile long refCount;
};

struct SmartPtr_141ada620 {
    RefObj_141ada620* ptr;
    SmartPtr_141ada620(const SmartPtr_141ada620& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141ada620 {
    uint64_t key;
    SmartPtr_141ada620 value;
    ScatterEntry_141ada620* next;
    ScatterEntry_141ada620(const uint64_t& newKey, const SmartPtr_141ada620& newValue, ScatterEntry_141ada620* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ada620;
extern ScatterEntry_141ada620* BSTScatterTableKernel_GetNewEntry_9(ScatterTable_141ada620* table, ScatterEntry_141ada620* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_3(SmartPtr_141ada620* dst, const SmartPtr_141ada620* src);

struct ScatterTable_141ada620 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ada620* sentinel;
    bool SetAt(ScatterEntry_141ada620* entries, uint32_t hash, const uint64_t* key, const SmartPtr_141ada620* value);
};

// src: PC_PDB_2019 0x141ada620
bool ScatterTable_141ada620::SetAt(ScatterEntry_141ada620* entries, uint32_t hash, const uint64_t* key, const SmartPtr_141ada620* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ada620* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ada620(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ada620* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_3(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141ada620* freeEntry = BSTScatterTableKernel_GetNewEntry_9(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_141ada620* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ada620(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ada620), entry, sizeof(ScatterEntry_141ada620));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ada620(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada620

// @f4 0x141ada7b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:438
namespace f4m_141ada7c0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_10(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_10(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ada7c0

// @f4 0x141ada920
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:438
namespace f4m_141ada930 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_11(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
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
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_11(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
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
}   // namespace f4m_141ada930

// @f4 0x141adac30
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:438
namespace f4m_141adac40 {
struct RefObj_141adac40 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr_141adac40 {
    RefObj_141adac40* ptr;

    __forceinline SmartPtr_141adac40& operator=(const SmartPtr_141adac40& other) {
        RefObj_141adac40* old = ptr;
        RefObj_141adac40* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_141adac40(const SmartPtr_141adac40& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141adac40 {
    uint32_t key;
    SmartPtr_141adac40 value;
    ScatterEntry_141adac40* next;

    ScatterEntry_141adac40(const uint32_t& newKey, const SmartPtr_141adac40& newValue, ScatterEntry_141adac40* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141adac40;
extern ScatterEntry_141adac40* BSTScatterTableKernel_GetNewEntry_12(ScatterTable_141adac40* table, ScatterEntry_141adac40* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141adac40 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141adac40* sentinel;

    bool SetAt(ScatterEntry_141adac40* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141adac40* value);
};

// src: PC_PDB_2019 0x141adac40
bool ScatterTable_141adac40::SetAt(ScatterEntry_141adac40* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141adac40* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141adac40* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141adac40(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141adac40* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141adac40* freeEntry = BSTScatterTableKernel_GetNewEntry_12(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_141adac40* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141adac40(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141adac40), entry, sizeof(ScatterEntry_141adac40));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141adac40(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141adac40

// @f4 0x141adae10
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BST   bstbtree.h:251
namespace f4m_141adae20 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_141adae20

// @f4 0x141adae30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_141adae40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_141adae40

// @f4 0x141adaec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1058
namespace f4m_141adaed0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_141adaed0

// @f4 0x141adaf50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_141adaf60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_4(object);
}
}   // namespace f4m_141adaf60

// @f4 0x141adafe0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:1058
namespace f4m_141adaff0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_5(object);
}
}   // namespace f4m_141adaff0

// @f4 0x141adb070
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1058
namespace f4m_141adb080 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_6(object);
}
}   // namespace f4m_141adb080

// @f4 0x141adb100
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1058
namespace f4m_141adb110 {
struct SharedObject;

struct SharedObjectRef
{
    SharedObject* object;
};

struct FormEntry
{
    uint32_t id;
    SharedObjectRef value;
    FormEntry* next;
};

struct FormTable;

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t id, uint32_t seed);
bool BSTScatterTableKernel_SetAt_8(FormTable* table, FormEntry* storage, uint32_t hash,
                   const uint32_t& id, const SharedObjectRef& value, bool* inserted);
void BSTScatterTableBase_Rehash_7(FormTable* table);

struct FormTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormEntry* chainEnd;
    void* allocator;
    FormEntry* entries;

    void BSTScatterTableBase_SetAtImpl_6(const uint32_t& id, const SharedObjectRef& value, bool* inserted);
};

void FormTable::BSTScatterTableBase_SetAtImpl_6(const uint32_t& id, const SharedObjectRef& value, bool* inserted)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC(&hashOutput, id, 0);
    const uint32_t hash = hashOutput;
    while (!BSTScatterTableKernel_SetAt_8(this, entries, hash, id, value, inserted))
        BSTScatterTableBase_Rehash_7(this);
}
}   // namespace f4m_141adb110

// @f4 0x141adb190
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1058
namespace f4m_141adb1a0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_9(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_8(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_7(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_9(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_8(object);
}
}   // namespace f4m_141adb1a0

// @f4 0x141adb220
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1058
namespace f4m_141adb230 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_10(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_9(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_10(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_9(object);
}
}   // namespace f4m_141adb230

// @f4 0x141adb2b0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1058
namespace f4m_141adb2c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_10(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_9(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_11(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_10(table);
    }
}
}   // namespace f4m_141adb2c0

// @f4 0x141adb340
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1058
namespace f4m_141adb350 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_11(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_11(table);
    }
}
}   // namespace f4m_141adb350

// @f4 0x141adb3d0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:1058
namespace f4m_141adb3e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_11(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141adb3e0

// @f4 0x141adb460
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1058
namespace f4m_141adb470 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_12(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_12(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_12(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_12(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_12(table);
    }
}
}   // namespace f4m_141adb470

// @f4 0x141adb4f0
// BSTScatterTableBase<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1058
namespace f4m_141adb500 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_13(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_13(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_13(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_13(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_13(object);
}
}   // namespace f4m_141adb500

// @f4 0x141adb5a0
// BSScrapArray<BSGameSound *>::BSScrapArray<BSGameSound *>   bsscraparray.inl:35
namespace f4m_141adb5b0 {
class BSGameSound;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSGameSound*>: a BSTArray<BSGameSound*, BSScrapArrayAllocator>.
class BSGameSoundPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSGameSoundPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSGameSoundPtrScrapArray* BSGameSoundPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSGameSound*));
    return this;
}
}   // namespace f4m_141adb5b0

// @f4 0x141adb610
// BSScrapArray<BSISoundDescriptor::Resolution>::BSScrapArray<BSISoundDescriptor::Resolution>   bsscraparray.inl:23
namespace f4m_141adb620 {
struct InitializedOwner141adb620 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141adb620* BSScrapArray_ctor(InitializedOwner141adb620* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141adb620

// @f4 0x141adb640
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:56
namespace f4m_141adb650 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_142c4b9d0[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c4b9d0, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x4);
    return fields;
}
}   // namespace f4m_141adb650

// @f4 0x141adb6a0
// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141adb6b0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141adb6b0

// @f4 0x141adb6c0
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141adb6d0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141adb6d0

// @f4 0x141adb6e0
// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >::BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:102
namespace f4m_141adb6f0 {
extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c62ea8[];

void BSTArrayBase_ctor(void*);
bool BSTArrayBase_InitialReserve(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
uint32_t BSTArrayBase_AddUninitialized(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[24];
    BSTArrayBase m28;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x18];
    uint32_t m28;
};

struct FunctorStorage
{
    void* vtable;
    Object* allocator;
};

Object* BSTArray_ctor_3(Object* apArg1, Object2* apArg2)
{
    FunctorStorage functor;
    apArg1->m0 = 0x80000000;
    BSTArrayBase_ctor(&apArg1->m28);
    functor.vtable = DAT_142c62ea8;
    functor.allocator = apArg1;
    BSTArrayBase_InitialReserve(&apArg1->m28, *(BSTArrayBase::IAllocatorFunctor*)&functor, apArg2->m28, 8);
    uint32_t count;
    count = apArg2->m28;
    void* __restrict first;
    if (count == 0)
    {
        first = 0;
    }
    else
    {
        if (0 != (apArg2->m0 & 0x80000000))
        {
            first = (uint8_t*)apArg2 + 8;
        }
        else
        {
            first = *(void**)((uint8_t*)apArg2 + 8);
        }
    }
    void* last;
    last = 0;
    if (0 != count)
    {
        void* src = apArg2;
        if (!((apArg2->m0 & 0x80000000) == 0)) {
            src = (uint8_t*)apArg2 + 8;
        } else {
            src = *(void**)((uint8_t*)apArg2 + 8);
        }
        last = (uint8_t*)src + (uint64_t)count * 8;
    }
    if (first != last)
    {
        void* cur = first;
        do
        {
            uint32_t newCount = apArg1->m0 & 0x7fffffff;
            functor.vtable = DAT_142c62ea8;
            functor.allocator = apArg1;
            uint32_t index = BSTArrayBase_AddUninitialized(&apArg1->m28, *(BSTArrayBase::IAllocatorFunctor*)&functor, newCount, 8);
            functor.vtable = &DAT_142c496c8;
            if (index != 0xffffffff)
            {
                void* destBase = &apArg1->m8;
                if ((0x80000000 & apArg1->m0) != 0)
                {
                    destBase = &apArg1->m8;
                }
                else
                {
                    destBase = *(void**)((uint8_t*)apArg1 + 8);
                }
                void* dest;
                dest = (uint8_t*)destBase + (uint64_t)index * 8;
                if (dest != 0)
                {
                    *(void**)dest = *(void**)cur;
                }
            }
            cur = (uint8_t*)cur + 8;
        } while (last != cur);
    }
    return apArg1;
}
}   // namespace f4m_141adb6f0

// @f4 0x141adb800
// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >::BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:56
namespace f4m_141adb810 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_142c62ea8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c62ea8, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x8);
    return fields;
}
}   // namespace f4m_141adb810

// @f4 0x141adb860
// BSTArray<BSGameSound *,BSScrapArrayAllocator>::BSTArray<BSGameSound *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141adb870 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSTArray_ctor_4(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141adb870

// @f4 0x141adb8d0
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141adb8e0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor40ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x40);
    return fields;
}
}   // namespace f4m_141adb8e0

// @f4 0x141adb930
// BSTArray<BSISoundDescriptor::Resolution,BSScrapArrayAllocator>::BSTArray<BSISoundDescriptor::Resolution,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141adb940 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_5(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141adb940

// @f4 0x141adba20
// BSTBTree<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,   bstbtree.h:1212
namespace f4m_141adba30 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_141adba30

// @f4 0x141adba70
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectAren   bstbtree.h:212
namespace f4m_141adba80 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_141adba80

// @f4 0x141adbc60
// BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>   bstevent.h:126
namespace f4m_141adbc70 {
// BSTEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_141adbc70 {
    Array_141adbc70()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_141adbc70();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_141adbc70 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_141adbc70 {
    Object_141adbc70* BSTEventSource_ctor();

    Lock_141adbc70  lock;    // 00
    Array_141adbc70 first;   // 08
    Array_141adbc70 second;  // 20
    Array_141adbc70 third;   // 38
    bool            flag;    // 50
};

Object_141adbc70* Object_141adbc70::BSTEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_141adbc70::Array_141adbc70();
    second.Array_141adbc70::Array_141adbc70();
    third.Array_141adbc70::Array_141adbc70();
    flag = false;
    return this;
}
}   // namespace f4m_141adbc70

// @f4 0x141adbfb0
// BSTHashMapBase<BSTHashMapTraits<BSGameSound *,BSGameSound *,BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapT   bsthashmap.h:151
namespace f4m_141adbfc0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_141adbfc0

// @f4 0x141adc120
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141adc130 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141adc130

// @f4 0x141adcad0
// BSTScrapSet<BSGameSound *>::BSTScrapSet<BSGameSound *>   bstscrapset.h:48
namespace f4m_141adcae0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_141adcae0

// @f4 0x141adcb30
// BSTSmallArray<unsigned int,2>::BSTSmallArray<unsigned int,2>   bstsmallarray.inl:141
namespace f4m_141adcb40 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_142c4b9d0[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor4ByteEntries_141adcb40(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c4b9d0, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x4);
    return fields;
}
}   // namespace f4m_141adcb40

// @f4 0x141adcb90
// BSTSmallArray<BSGameSound *,4>::BSTSmallArray<BSGameSound *,4>   bstsmallarray.inl:165
namespace f4m_141adcba0 {
void BSTArray_ctor_3(void* apThis);

void* BSTSmallArray_ctor(void* apThis)
{
	BSTArray_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_141adcba0

// @f4 0x141adcbb0
// BSTSmallArray<BSGameSound *,4>::BSTSmallArray<BSGameSound *,4>   bstsmallarray.inl:141
namespace f4m_141adcbc0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_142c62ea8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries_141adcbc0(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c62ea8, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x8);
    return fields;
}
}   // namespace f4m_141adcbc0

// @f4 0x141adcdd0
// AudioLoadForPlaybackTask::AudioLoadForPlaybackTask   bsaudiomanager.cpp:1017
namespace f4m_141adcde0 {
extern "C" void QueuedFile_ctor(void* self, uint32_t a, uint32_t b, uint8_t c);
extern "C" void* DAT_142e09198;
extern "C" void* DAT_142e09228;
extern "C" volatile long DAT_145b0d21c;

struct AudioLoadForPlaybackTask_141adcde0 {
    void* vtable;
    uint8_t unk08[0x58];
    void* field60;
};

extern "C" AudioLoadForPlaybackTask_141adcde0* AudioLoadForPlaybackTask_ctor(AudioLoadForPlaybackTask_141adcde0* self, void* arg)
{
    uint32_t edx = 0;
    uint32_t eax = 4;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(arg) + 0xbe) > 0x80) {
        edx = eax;
    }
    QueuedFile_ctor(self, edx, 0, 1);
    self->field60 = arg;
    self->vtable = &DAT_142e09198;
    _InterlockedIncrement(&DAT_145b0d21c);
    self->vtable = &DAT_142e09228;
    return self;
}
}   // namespace f4m_141adcde0

// @f4 0x141adce30
// AudioLoadToCacheTask::AudioLoadToCacheTask   bsaudiomanager.cpp:1026
namespace f4m_141adce40 {
extern const unsigned char DAT_142e09198[];
extern const unsigned char DAT_142e09298[];
extern unsigned DAT_145b0d21c;

extern "C" void QueuedFile_ctor(void* queuedFile, int priority, void* source, bool blocking);

// src: PDB 1.10.155
struct BSGameSound
{
    char pad[0xbe];
    unsigned char ucPriority;
};

// src: PDB 1.10.155
struct AudioLoadToCacheTask
{
    void* vftable;
    char pad[0x58];
    BSGameSound* pSound;
};

// AudioLoadToCacheTask::AudioLoadToCacheTask  // src: PDB 1.10.155
AudioLoadToCacheTask* AudioLoadToCacheTask_ctor(AudioLoadToCacheTask* thisTask, BSGameSound* apSound)
{
    int priority = 0;
    if (apSound->ucPriority > 0x80)
        priority = 4;
    QueuedFile_ctor(thisTask, priority, nullptr, true);
    thisTask->pSound = apSound;
    thisTask->vftable = (void*)DAT_142e09198;
    _InterlockedIncrement((long*)&DAT_145b0d21c);
    thisTask->vftable = (void*)DAT_142e09298;
    return thisTask;
}
}   // namespace f4m_141adce40

// @f4 0x141adce90
// BSAudioManagerThread::BSAudioManagerThread   bsaudiomanager.cpp:1043
namespace f4m_141adcea0 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
                                                                  const char* name);

// The engine's thread wrapper.  src: RTTI
class BSThread {
public:
    // BSThread::BSThread  // src: PC_PDB_2019 0x141b15980
    BSThread();
    virtual ~BSThread();
    uint8_t pad008[0x48];  // src: reasoned (the base's fields)
};

// A Windows semaphore, created empty with a count of one.  src: PC_PDB_2019 (class name); body src: reasoned
class BSSemaphore {
public:
    BSSemaphore() : semaphore(CreateSemaphoreA(0, 0, 1, 0)) {}
    void* semaphore;
};

// The thread that runs the audio manager.  src: RTTI; fields src: PC_PDB_2019
class BSAudioManagerThread : public BSThread {
public:
    // src: PC_PDB_2019 0x141adcea0
    BSAudioManagerThread();

    BSSemaphore SuspendSema;
    BSSemaphore SuspendedSema;
    bool bExit;
    bool bSuspended;
    unsigned int iSleepTime;
};

BSAudioManagerThread::BSAudioManagerThread() : bExit(false), bSuspended(true), iSleepTime(1)
{
}
}   // namespace f4m_141adcea0

// @f4 0x141adcef0
// BSNullImplAudio::BSNullImplAudio
namespace f4m_141adcf00 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSAudio_ctor(ConstructedObject* object);

extern const char DAT_142e09128;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSNullImplAudio_ctor(ConstructedObject* object)
{
    BSAudio_ctor(object);
    object->vtable = &DAT_142e09128;
    return object;
}
}   // namespace f4m_141adcf00

// @f4 0x141add1c0
// `anonymous namespace'::FreeSoundInfoStack::FreeSoundInfoStack   bsaudiomanager.cpp:254
namespace f4m_141add1d0 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void* MemoryManager_Allocate(void* apState, unsigned int auiSize, unsigned int auiAlignment, bool abAligned);
void MemoryManager_UpdateInitState(void* apState, unsigned int* apuiInitFence);

// One entry of the free sound info stack.  // src: PDB 1.10.155
struct BSSoundInfo
{
    BSSoundInfo* pNext;
    uint64_t uiDuration;
    float fFrequency;
    float fVolume;
    unsigned int iID;
    unsigned int uiSoundType;
    unsigned int uiPlaybackPositionMS;
    bool bIsPlaying;
    bool bIsPaused;
};

// FreeSoundInfoStack constructor: pushes auiInitialSize zeroed entries.  // src: PDB 1.10.155
struct FreeSoundInfoStack
{
    BSSoundInfo* pTop;
};

FreeSoundInfoStack* FreeSoundInfoStack_ctor(FreeSoundInfoStack* apThis, unsigned int auiInitialSize)
{
    apThis->pTop = nullptr;
    if (auiInitialSize != 0)
    {
        uint64_t remaining = auiInitialSize;
        do
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

            BSSoundInfo* pAllocated =
                (BSSoundInfo*)MemoryManager_Allocate(DAT_1438cc980, sizeof(BSSoundInfo), 0, false);
            BSSoundInfo* pInfo;
            if (pAllocated != nullptr)
            {
                pAllocated->pNext = nullptr;
                pAllocated->uiDuration = 0;
                pAllocated->fFrequency = 0.0f;
                pAllocated->fVolume = 0.0f;
                pAllocated->iID = 0;
                pAllocated->uiSoundType = 0;
                pAllocated->uiPlaybackPositionMS = 0;
                pAllocated->bIsPlaying = false;
                pAllocated->bIsPaused = false;
                pInfo = pAllocated;
            }
            else
            {
                pInfo = nullptr;
            }

            pInfo->iID = 0;
            pInfo->pNext = apThis->pTop;
            apThis->pTop = pInfo;
        } while (--remaining != 0);
    }
    return apThis;
}
}   // namespace f4m_141add1d0

// @f4 0x141add310
// `anonymous namespace'::PendingAudioIO::PendingAudioIO
namespace f4m_141add320 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

void BSTArray_ctor_3(void*, void*);

Object* PendingAudioIO_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	BSTArray_ctor_3(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_141add320

// @f4 0x141add340
// `anonymous namespace'::PendingAudioIO::PendingAudioIO   bsaudiomanager.cpp:748
namespace f4m_141add350 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c62ea8;

struct Cls_141add350 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint8_t unk10[0x28];
    uint8_t unk38[0x28];
};

struct Functor_141add350 {
    void* vtable;
    void* allocator;
};

extern "C" Cls_141add350* PendingAudioIO_ctor_2(Cls_141add350* self, void* allocator, uint32_t count)
{
    uint8_t* rbx = self->unk10;
    self->unk00 = allocator;
    self->unk08 = count;
    *reinterpret_cast<uint32_t*>(rbx) = 0x80000000U;
    BSTArrayBase_ctor(rbx + 0x28);
    Functor_141add350 functor;
    functor.vtable = &DAT_142c62ea8;
    functor.allocator = rbx;
    BSTArrayBase_InitialReserve(rbx + 0x28, &functor, 4, 8);
    return self;
}
}   // namespace f4m_141add350

// @f4 0x141add410
// BSAudioManager::SyncedPlaybackManager::SyncedPlaybackManager   bsaudiomanager.h:95
namespace f4m_141add420 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSAudioManager_SyncedPlaybackManager_ctor: construct the array allocator and base, then return it.
void* BSAudioManager_SyncedPlaybackManager_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141add420

// @f4 0x141add4b0
// `anonymous namespace'::VolumeFadeDesc::VolumeFadeDesc   bsaudiomanager.cpp:363
namespace f4m_141add4c0 {
namespace {

// src: PC_PDB_2019 0x141add4c0
struct VolumeFadeDesc
{
    uint32_t uiRefCount;      // 0x00
    uint32_t uiFlags;         // 0x04
    uint64_t uiElapsedMS;     // 0x08
    float fStartVolume;       // 0x10
    float fTargetVolume;      // 0x14
    float fEndVolume;         // 0x18
    uint32_t uiFadeEndMS;     // 0x1c
    uint32_t uiDuckEndMS;     // 0x20
    uint32_t uiReturnEndMS;   // 0x24

    VolumeFadeDesc(
        float afStartVolume,
        float afTargetVolume,
        unsigned short ausFadeDurMS,
        unsigned short ausDuckDurMS,
        unsigned short ausReturnDurMS,
        float afEndVolume);
};

VolumeFadeDesc::VolumeFadeDesc(
    float afStartVolume,
    float afTargetVolume,
    unsigned short ausFadeDurMS,
    unsigned short ausDuckDurMS,
    unsigned short ausReturnDurMS,
    float afEndVolume)
{
    fStartVolume = afStartVolume;
    uiRefCount = 0;
    uiElapsedMS = 0;
    uiDuckEndMS = 0;
    uiReturnEndMS = 0;
    fTargetVolume = afTargetVolume;
    fEndVolume = afStartVolume;
    uiFadeEndMS = ausFadeDurMS;

    if (ausDuckDurMS != 0)
    {
        unsigned int uiDuckEnd = ausFadeDurMS + ausDuckDurMS;
        unsigned int uiReturnEnd;
        if (ausReturnDurMS != 0)
            uiReturnEnd = uiDuckEnd + ausReturnDurMS;
        else
            uiReturnEnd = uiDuckEnd + ausFadeDurMS;
        uiDuckEndMS = uiDuckEnd;
        uiReturnEndMS = uiReturnEnd;
        if (afEndVolume >= 0.0f)
            fEndVolume = afEndVolume;
    }
}

} // namespace
}   // namespace f4m_141add4c0

// @f4 0x141add520
// BSScrapArray<BSGameSound *>::~BSScrapArray<BSGameSound *>
namespace f4m_141add530 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141add530

// @f4 0x141add560
// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141add570 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141add570

// @f4 0x141add5a0
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::~BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141add5b0 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTSmallArrayUint2PtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141add5b0

// @f4 0x141add5e0
// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >::~BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:155
namespace f4m_141add5f0 {
// BSTArray_dtor_4: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141add5f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141add5f0 {
    void BSTArray_dtor_4();

    SmallArrayAllocator_141add5f0 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141add5f0::BSTArray_dtor_4()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141add5f0

// @f4 0x141add620
// BSTArray<BSGameSound *,BSScrapArrayAllocator>::~BSTArray<BSGameSound *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141add630 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_5();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_5()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141add630

// @f4 0x141add650
// BSTArray<BSMultisoundComponent,BSTArrayHeapAllocator>::~BSTArray<BSMultisoundComponent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141add660 {
// src: PC_PDB_2019 0x141add660
// BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys the
// components (each frees its small array), frees the heap block, then the BSTArrayBase and BSTArrayHeapAllocator
// parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSMultisoundComponent, reduced)
struct BSMultisoundComponent
{
    char unk00[0x30];
    BSTSmallArray<void*, 3> SoundsA;   // 30
    char unk58[0x68 - 0x58];
};

template class BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>;
}   // namespace f4m_141add660

// @f4 0x141add6f0
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141add700 {
// src: PC_PDB_2019 0x141add700
// BSTArray<(anonymous)::PendingAudioIO, BSTArrayHeapAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys
// the pending requests (each frees its small array), frees the heap block, then the BSTArrayBase and
// BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// A pending audio load (anonymous namespace in the original; reduced).
struct PendingAudioIO141add700
{
    char unk00[0x10];
    BSTSmallArray<void*, 4> CallbacksA;   // 10
};

template class BSTArray<PendingAudioIO141add700, BSTArrayHeapAllocator>;
}   // namespace f4m_141add700

// @f4 0x141add790
// BSTArray<BSISoundDescriptor::Resolution,BSScrapArrayAllocator>::~BSTArray<BSISoundDescriptor::Resolution,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141add7a0 {
// src: PC_PDB_2019 0x141add7a0
// BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::~BSTArray() (BSAudio/BSAudioManager.cpp): destroys
// the resolutions (each frees its small array), frees the scrap storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BSISoundDescriptor
{
public:
    // src: PC_PDB_2019 (BSISoundDescriptor::Resolution, reduced)
    struct Resolution
    {
        char unk00[0x30];
        BSTSmallArray<void*, 3> OutputsA;   // 30
    };
};

template class BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>;
}   // namespace f4m_141add7a0

// @f4 0x141add8b0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectAre   bstbtree.h:237
namespace f4m_141add8c0 {
struct Node_141add8c0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_141add8c0* next;
    };
    uint32_t count;
};

struct Tree_141add8c0;
extern "C" void BSTBTreePolicy_ClearNode(Tree_141add8c0* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_141add8c0* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_141add8c0* self);

struct Tree_141add8c0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_141add8c0* root;
    Node_141add8c0* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_141add8c0::BSTBTreePolicy_dtor() {
    Node_141add8c0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_141add8c0* cur = freeList; cur != nullptr; ) {
        Node_141add8c0* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141add8c0

// @f4 0x141adda40
// BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::~BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>
namespace f4m_141adda50 {
extern void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct HeapArray141adda50 {
    ~HeapArray141adda50()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ArrayOwner141adda50 {
public:
    ~ArrayOwner141adda50() throw();

    void* unk00;
    HeapArray141adda50 first;
    HeapArray141adda50 second;
    HeapArray141adda50 third;
};

// src: reasoned name (destroys the three member arrays)
ArrayOwner141adda50::~ArrayOwner141adda50() throw()
{
}
}   // namespace f4m_141adda50

// @f4 0x141addd60
// BSTList<BSGameSound *,BSTListHeapAllocator>::~BSTList<BSGameSound *,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_141addd70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor(void* apArg1)
{
    BSTList_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141addd70

// @f4 0x141addde0
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_141adddf0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_141adddf0

// @f4 0x141addfe0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1024
namespace f4m_141addff0 {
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

void BSTScatterTableKernel_NoOpFunctor_7(Entry* entry, void** owner);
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
                BSTScatterTableKernel_NoOpFunctor_7(entry, &entry->owner);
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
}   // namespace f4m_141addff0

// @f4 0x141ade0a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1024
namespace f4m_141ade0b0 {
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

void BSTScatterTableKernel_NoOpFunctor_8(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_8(entry, &entry->owner);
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
}   // namespace f4m_141ade0b0

// @f4 0x141ade160
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1024
namespace f4m_141ade170 {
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

void BSTScatterTableKernel_NoOpFunctor_9(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_9(entry, &entry->owner);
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
}   // namespace f4m_141ade170

// @f4 0x141ade220
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:1024
namespace f4m_141ade230 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_4(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_141ade230

// @f4 0x141ade310
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1024
namespace f4m_141ade320 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_2(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_5(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_2(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_141ade320

// @f4 0x141ade3f0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1024
namespace f4m_141ade400 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_4(void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_dtor_6(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_4(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
    }
    table->nextFree = 0;
}
}   // namespace f4m_141ade400

// @f4 0x141ade4b0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:1024
namespace f4m_141ade4c0 {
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

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_7(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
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
}   // namespace f4m_141ade4c0

// @f4 0x141ade570
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1024
namespace f4m_141ade580 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_5(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_8(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_5(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_141ade580

// @f4 0x141ade630
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,   bstscattertable.h:1024
namespace f4m_141ade640 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_141ade640 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_10(Entry_141ade640* entry, uint64_t* out);

struct Map_141ade640 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[25];
    Entry_141ade640* items;

    void BSTScatterTableBase_dtor_9();
};

void Map_141ade640::BSTScatterTableBase_dtor_9() {
    Entry_141ade640* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_10(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_141ade640

// @f4 0x141ade720
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartP
namespace f4m_141ade730 {
extern "C" int32_t DAT_1438cce00;
extern "C" int32_t DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct FUN_140426bf0_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor(FUN_140426bf0_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, refCount, false);
        }
    }
}
}   // namespace f4m_141ade730

// @f4 0x141ade790
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`a
namespace f4m_141ade7a0 {
extern "C" int32_t DAT_1438cce00;
extern "C" int32_t DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct FUN_140426bf0_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_2(FUN_140426bf0_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, refCount, false);
        }
    }
}
}   // namespace f4m_141ade7a0

// @f4 0x141ade800
// BSTScatterTableDefaultKVStorage<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSISoundCategory *,BST
namespace f4m_141ade810 {
// src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Iterates the container at +0x10, running the given hook on each element.
// src: reasoned name
extern "C" void BSTScatterTableBase_KillTable_8(void* container, void (*hook)(void*), bool flag);
extern "C" void BSTScatterTableKernel_NoOpFunctor_6(void* element);

// A reference-counted object; the count is the first word.  src: reasoned name
struct TrackedObject {
    volatile long refCount;  // +0x00
    char pad04[0x0c];
};

// The object holding an optional tracked instance.  src: reasoned name
struct TrackedHolder {
    char pad00[0x08];
    TrackedObject* tracked;  // +0x08
};

// Releases the tracked instance and destroys it when the last reference goes away.
void BSTScatterTableDefaultKVStorage_dtor_3(TrackedHolder* self)
{
    TrackedObject* tracked = self->tracked;
    if (tracked == NULL)
        return;

    long count = _InterlockedDecrement(&tracked->refCount);
    if (count != 0)
        return;

    BSTScatterTableBase_KillTable_8((char*)tracked + 0x10, BSTScatterTableKernel_NoOpFunctor_6, true);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(tracked, false);
}
}   // namespace f4m_141ade810

// @f4 0x141ade870
// BSTScatterTableDefaultKVStorage<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<enum
namespace f4m_141ade880 {
extern "C" int32_t DAT_1438cce00;
extern "C" int32_t DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct FUN_140426bf0_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_4(FUN_140426bf0_Struct* self)
{
    long* refCount = self->refCount;
    if (refCount != nullptr)
    {
        if (_InterlockedDecrement(refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, refCount, false);
        }
    }
}
}   // namespace f4m_141ade880

// @f4 0x141ade900
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,   bstscattertable.h:73
namespace f4m_141ade910 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

void BSTScatterTableEntry_dtor(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(object, false);
        }
    }
}
}   // namespace f4m_141ade910

// @f4 0x141ade990
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,BSTSmartP   bstscattertable.h:73
namespace f4m_141ade9a0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableEntry_dtor_2(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141ade9a0

// @f4 0x141adea10
// BSTScatterTableEntry<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSISoundCateg   bstscattertable.h:73
namespace f4m_141adea20 {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap_141adea20;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_6(void* entry, void* value);
void BSTScatterTableBase_KillTable_8(SharedMap_141adea20* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap_141adea20 {
    uint64_t unk00;
};

struct SharedMapBlock_141adea20 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap_141adea20 map;
};

struct SharedMapHandle_141adea20 {
    uint64_t unk00;
    SharedMapBlock_141adea20* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor_3(SharedMapHandle_141adea20* handle)
{
    SharedMapBlock_141adea20* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_8(&block->map, BSTScatterTableKernel_NoOpFunctor_6, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_141adea20

// @f4 0x141adeac0
// BSTScatterTableEntry<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEn   bstscattertable.h:73
namespace f4m_141adead0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableEntry_dtor_4(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141adead0

// @f4 0x141adec30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:753
namespace f4m_141adec40 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor()
{
}
}   // namespace f4m_141adec40

// @f4 0x141adec40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:753
namespace f4m_141adec50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_2()
{
}
}   // namespace f4m_141adec50

// @f4 0x141adec50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:753
namespace f4m_141adec60 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_3()
{
}
}   // namespace f4m_141adec60

// @f4 0x141adec60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:753
namespace f4m_141adec70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_4()
{
}
}   // namespace f4m_141adec70

// @f4 0x141adec70
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:753
namespace f4m_141adec80 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_5()
{
}
}   // namespace f4m_141adec80

// @f4 0x141adec80
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:753
namespace f4m_141adec90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_6()
{
}
}   // namespace f4m_141adec90

// @f4 0x141adec90
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:753
namespace f4m_141adeca0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_7()
{
}
}   // namespace f4m_141adeca0

// @f4 0x141adeca0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:753
namespace f4m_141adecb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_8()
{
}
}   // namespace f4m_141adecb0

// @f4 0x141adecb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:753
namespace f4m_141adecc0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_9()
{
}
}   // namespace f4m_141adecc0

// @f4 0x141adecc0
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:753
namespace f4m_141adecd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_10()
{
}
}   // namespace f4m_141adecd0

// @f4 0x141adecd0
// BSTScrapSet<BSGameSound *>::~BSTScrapSet<BSGameSound *>   bstscrapset.h:50
namespace f4m_141adece0 {
// src: PC_PDB_2019 0x141adece0
class BSGameSound;
struct BSTObjectArenaScrapAlloc;

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, bool AllowDuplicates>
class BSTBTreePolicy
{
public:
    ~BSTBTreePolicy();
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    ~BSTScrapSet();

private:
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, false> tree;
};

// src: PC_PDB_2019 0x141adece0
template <>
BSTScrapSet<BSGameSound*>::~BSTScrapSet()
{
}
}   // namespace f4m_141adece0

// @f4 0x141adece0
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<BSAudio>,4,BSTSingletonImplicit> >::~BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<BSAudio>,4,BSTSingletonImplicit>    bstsingleton.h:406
namespace f4m_141adecf0 {
// Does nothing (an empty override or callback).
void BSTSingletonImplicit_dtor()
{
}
}   // namespace f4m_141adecf0

// @f4 0x141adecf0
// BSTSmallArray<BSGameSound *,4>::~BSTSmallArray<BSGameSound *,4>
namespace f4m_141aded00 {
// Stand-in for the array base; its destructor is BSTArrayBase_dtor.
struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class SmallAllocator_141aded00
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();       // frees the block

    uint32_t capacity;                  // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[0x20];
    };                                  // 0x08
};

class SmallArray_141aded00 : public SmallAllocator_141aded00
{
public:
    void BSTSmallArray_dtor();

    ~SmallArray_141aded00() throw()
    {
        void* data = (capacity & 0x80000000) ? (void*)local : heap;
        if (data)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            base.size = 0;
        }
    }

    BSTArrayBase_FUN_141b10fc0 base;    // 0x28
};

void SmallArray_141aded00::BSTSmallArray_dtor()
{
    this->SmallArray_141aded00::~SmallArray_141aded00();
}
}   // namespace f4m_141aded00

// @f4 0x141aded30
// BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141aded40 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTSmartPointer_dtor(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_141aded40

// @f4 0x141aded80
// BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141aded90 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTSmartPointer_dtor_2(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_141aded90

// @f4 0x141adedd0
// BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141adede0 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_11[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_8(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_3(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_8(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_11, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_141adede0

// @f4 0x141adee50
// BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141adee60 {
struct SharedBuffer
{
    volatile long references;
};

struct BufferHandle
{
    SharedBuffer* buffer;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTSmartPointer_dtor_4(BufferHandle* handle)
{
    SharedBuffer* buffer = handle->buffer;
    if (buffer && !_InterlockedDecrement(&buffer->references)) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
    }
}
}   // namespace f4m_141adee60

// @f4 0x141adef20
// BSAudioManagerThread::~BSAudioManagerThread   bsaudiomanager.cpp:1046
namespace f4m_141adef30 {
extern "C" void* DAT_142e09308;
extern "C" void* imp_CloseHandle;
extern "C" void BSThread_dtor(void* self);

struct BSAudioManagerThread_141adef30 {
    void* vtable;
    uint8_t unk08[0x48];
    void* handle50;
    void* handle58;
    uint8_t unk60;
};

extern "C" void BSAudioManagerThread_dtor(BSAudioManagerThread_141adef30* self)
{
    self->unk60 = 1;
    self->vtable = &DAT_142e09308;
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle58);
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle50);
    BSThread_dtor(self);
}
}   // namespace f4m_141adef30

// @f4 0x141adef70
// BSMultisoundComponent::~BSMultisoundComponent
namespace f4m_141adef80 {
struct SmallArrayAllocator_141adef80
{
    uint32_t capacity;          // 0x00: high bit set = items stored inline
    uint32_t pad04;
    union
    {
        void* heap;             // 0x08
        char local[0x18];
    } storage;

    void* Data() { return (capacity & 0x80000000) ? (void*)storage.local : storage.heap; }
};

struct SmallArray_141adef80
{
    SmallArrayAllocator_141adef80 allocator;   // 0x00
    BSTArrayBase base;                         // 0x20
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator_141adef80* allocator);   // small-array allocator Deallocate
void BSTArrayBase_dtor(BSTArrayBase* base);                         // BSTArrayBase destructor (BSTArray.h)

struct Owner_141adef80
{
    ~Owner_141adef80();

    char pad00[0x30];
    SmallArray_141adef80 items;   // 0x30
};

// Destroys the small array: frees its storage when it has any, then runs the base destructor.
Owner_141adef80::~Owner_141adef80()
{
    SmallArray_141adef80* array = &items;
    if (array->allocator.Data())
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_141adef80

// @f4 0x141adefc0
// BSSoundMessage::~BSSoundMessage   bssoundmessage.h:44
namespace f4m_141adefd0 {
struct Counted {
    virtual void Dtor0();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder_FUN_141adefd0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Counted* object;
};

void NiObjectGarbage_Add(Counted** slot);

void BSSoundMessage_dtor(Holder_FUN_141adefd0* self)
{
    if (self->object) {
        Counted* held = self->object;
        _InterlockedIncrement((long*)&held->refCount);
        NiObjectGarbage_Add(&held);
        Counted* tmp = held;
        if (tmp) {
            if (_InterlockedDecrement((long*)&tmp->refCount) == 0)
                tmp->DeleteThis();
        }
        Counted* old = self->object;
        if (old) {
            self->object = 0;
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0)
                old->DeleteThis();
        }
    }
    Counted* last = self->object;
    if (last) {
        uint32_t remaining = _InterlockedDecrement((long*)&last->refCount);
        if (remaining == 0)
            last->DeleteThis();
    }
}
}   // namespace f4m_141adefd0

// @f4 0x141adf110
// `anonymous namespace'::FreeSoundInfoStack::~FreeSoundInfoStack   bsaudiomanager.cpp:263
namespace f4m_141adf120 {
struct FreeSoundInfoStack;
struct Object2;

struct FreeSoundInfoStack
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object2* FreeSoundInfoStack_dtor(FreeSoundInfoStack* apThis)
{
    void* value = apThis->m0;
    Object2* cur = (Object2*)value;
    void* cur2 = value;
    while (cur != 0)
    {
        apThis->m0 = cur->m0;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, cur2, 0);
        cur = (Object2*)apThis->m0;
        cur2 = apThis->m0;
    }
    return cur;
}
}   // namespace f4m_141adf120

// @f4 0x141adf1d0
// `anonymous namespace'::PendingAudioIO::~PendingAudioIO
namespace f4m_141adf1e0 {
struct Array_141adf1e0;
void BSTSmallArrayHeapAllocatorCore_Deallocate(Array_141adf1e0* array); // free
void BSTArrayBase_dtor(void* member);           // reset

// A small array: storage inline while bit 31 of the header is set.
struct Array_141adf1e0
{
    void* Data() { return (header & 0x80000000) ? (void*)&heap : heap; }

    void Clear()
    {
        if (Data())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }

    uint32_t header; // 0x00
    void*    heap;   // 0x08
    uint8_t  unk10[0x18];
    uint32_t count;  // 0x28
};

struct Object_141adf1e0
{
    void PendingAudioIO_dtor();

    uint8_t         unk00[0x10];
    Array_141adf1e0 array; // 0x10
};

void Object_141adf1e0::PendingAudioIO_dtor()
{
    array.Clear();
}
}   // namespace f4m_141adf1e0

// @f4 0x141adf210
// `anonymous namespace'::SyncedSeekInfo::~SyncedSeekInfo
namespace f4m_141adf220 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void SyncedSeekInfo_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace f4m_141adf220

// @f4 0x141adf290
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_141adf2a0 {
struct ReferenceBlock
{
    volatile long references;
};

struct SharedBuffer
{
    ReferenceBlock* block;

    void Assign(const SharedBuffer& other);
};

struct BufferView
{
    uint32_t count;
    SharedBuffer buffer;
    void* data;
};

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void SharedBuffer::Assign(const SharedBuffer& other)
{
    ReferenceBlock* incoming = other.block;
    ReferenceBlock* previous = block;
    if (incoming != previous)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->references);
        block = incoming;
        if (previous && !_InterlockedDecrement(&previous->references))
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
        }
    }
}

BufferView* BSTScatterTableEntry_op_assign(BufferView* view, const BufferView* other)
{
    view->count = other->count;
    view->buffer.Assign(other->buffer);
    view->data = other->data;
    return view;
}
}   // namespace f4m_141adf2a0

// @f4 0x141adf320
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_141adf330 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* status);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SharedAllocation
{
    volatile long references;
};

struct AllocationRef
{
    SharedAllocation* allocation;

    void Assign(SharedAllocation* replacement)
    {
        SharedAllocation* previous = allocation;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            allocation = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
            }
        }
    }
};

struct SharedBuffer
{
    uint32_t size;
    AllocationRef owner;
    void* data;

    SharedBuffer& BSTScatterTableEntry_op_assign_2(const SharedBuffer& source);
};

SharedBuffer& SharedBuffer::BSTScatterTableEntry_op_assign_2(const SharedBuffer& source)
{
    size = source.size;
    owner.Assign(source.owner.allocation);
    data = source.data;
    return *this;
}
}   // namespace f4m_141adf330

// @f4 0x141adf3b0
// BSTScatterTableEntry<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_141adf3c0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A 32-bit value, a reference-counted pointer at +8 and a pointer-sized value at +0x10; BSTScatterTableEntry_op_assign_3 is its copy
// assignment: the first value, the pointer as a counted assignment written out (new reference taken before the old
// one is dropped), then the last value; returns *this.
struct ValuePointerValuedf3c0
{
	unsigned int           m_first;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_last;    // 10

	ValuePointerValuedf3c0& BSTScatterTableEntry_op_assign_3(const ValuePointerValuedf3c0& a_source);
};

ValuePointerValuedf3c0& ValuePointerValuedf3c0::BSTScatterTableEntry_op_assign_3(const ValuePointerValuedf3c0& a_source)
{
	m_first = a_source.m_first;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_last = a_source.m_last;
	return *this;
}
}   // namespace f4m_141adf3c0

// @f4 0x141adf410
// BSTScatterTableEntry<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_141adf420 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_op_assign_3(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_op_assign_4(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_op_assign_3(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_141adf420

// @f4 0x141adf450
// BSTScatterTableEntry<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_141adf460 {
// BSTScatterTableEntry_op_assign_5: assigns one record to another, member by member: a 32-bit value, a counted pointer (the new block
// gains a reference first; a block that loses its last reference goes back to the heap) and a 64-bit value. The record,
// the pointer and the block are private stand-ins (the count at +0; fields that are only copied are named by offset);
// MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct CountedBlock
{
    long refCount;
};

class CountedPointer
{
public:
    CountedPointer& operator=(const CountedPointer& other)
    {
        CountedBlock* ptr = other._ptr;
        CountedBlock* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                GetMemoryManager().Deallocate(old, false);
        }
        return *this;
    }

    CountedBlock* _ptr;
};

struct SharedRecord
{
    SharedRecord& BSTScatterTableEntry_op_assign_5(const SharedRecord& other);

    uint32_t unknown000;
    CountedPointer pointer;
    uint64_t unknown010;
};

SharedRecord& SharedRecord::BSTScatterTableEntry_op_assign_5(const SharedRecord& other)
{
    unknown000 = other.unknown000;
    pointer = other.pointer;
    unknown010 = other.unknown010;
    return *this;
}
}   // namespace f4m_141adf460

// @f4 0x141adf4e0
// BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141adf4f0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

Reference* BSTSmartPointer_op_assign(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace f4m_141adf4f0

// @f4 0x141adf550
// BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141adf560 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

Reference* BSTSmartPointer_op_assign_2(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace f4m_141adf560

// @f4 0x141adf5c0
// BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141adf5d0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141adf5d0 {
    volatile long refCount;
};

extern "C" void** BSTSmartPointer_op_assign_5(void** self, RefCounted_141adf5d0* ptr)
{
    RefCounted_141adf5d0* old = reinterpret_cast<RefCounted_141adf5d0*>(*self);
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_141adf5d0

// @f4 0x141adf630
// BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141adf640 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_6;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_8(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_3(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_8(previous->payload, &BSTScatterTableKernel_NoOpFunctor_6, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141adf640

// @f4 0x141adf6b0
// BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141adf6c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);


struct SharedPayload;
struct SharedContents
{
    volatile long references;
    uint32_t flags;
    void* allocator;

    SharedPayload* GetPayload()
    {
        return reinterpret_cast<SharedPayload*>(this + 1);
    }
};

struct SharedPointer
{
    SharedContents* contents;
};

void BSTScatterTableKernel_NoOpFunctor_6(void* element);
void BSTScatterTableBase_KillTable_8(SharedPayload* payload, void (*destroyElement)(void*), bool releaseStorage);

SharedPointer* BSTSmartPointer_op_assign_6(SharedPointer* pointer, SharedContents* replacement)
{
    SharedContents* previous = pointer->contents;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        pointer->contents = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
        {
            BSTScatterTableBase_KillTable_8(previous->GetPayload(), BSTScatterTableKernel_NoOpFunctor_6, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
        }
    }
    return pointer;
}
}   // namespace f4m_141adf6c0

// @f4 0x141adf730
// BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141adf740 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void SyncedSeekInfo_scalar_deleting_destructor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_op_assign_7(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                SyncedSeekInfo_scalar_deleting_destructor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_141adf740

// @f4 0x141adf770
// BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141adf780 {
void SyncedSeekInfo_scalar_deleting_destructor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_op_assign_8(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                SyncedSeekInfo_scalar_deleting_destructor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_141adf780

// @f4 0x141adf7b0
// BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141adf7c0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

Reference* BSTSmartPointer_op_assign_4(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace f4m_141adf7c0

// @f4 0x141adf820
// BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141adf830 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141adf5d0 {
    volatile long refCount;
};

extern "C" void** BSTSmartPointer_op_assign_9(void** self, RefCounted_141adf5d0* ptr)
{
    RefCounted_141adf5d0* old = reinterpret_cast<RefCounted_141adf5d0*>(*self);
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_141adf830

// @f4 0x141adf8a0
// BSAudioInit::operator=
namespace f4m_141adf8b0 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Arg1 k18;
	Member20_Arg1 k20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned char u48;
	unsigned char u49;
	unsigned char u4a;
};

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
	Member20_Object k20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned char u48;
	unsigned char u49;
	unsigned char u4a;
};

void BSFixedString_op_assign(void*, void*);

Object* BSAudioInit_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	BSFixedString_op_assign(&apThis->k18, &apArg1->k18);
	BSFixedString_op_assign(&apThis->k20, &apArg1->k20);
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	apThis->u3c = apArg1->u3c;
	apThis->u40 = apArg1->u40;
	apThis->u44 = apArg1->u44;
	apThis->u48 = (unsigned char)apArg1->u48;
	apThis->u49 = (unsigned char)apArg1->u49;
	apThis->u4a = (unsigned char)apArg1->u4a;
	return apThis;
}
}   // namespace f4m_141adf8b0

// @f4 0x141adf930
// BSSoundMessage::operator=   bssoundmessage.h:79
namespace f4m_141adf940 {
struct Flags_141adf940 {
    uint32_t low31 : 31;
    uint32_t high : 1;
};

struct Node_141adf940 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
    uint64_t field18;
    uint64_t sub20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t field38;
    Flags_141adf940 field3c;
};

void BSSoundMessage_SetSPData(Node_141adf940* self, uint64_t* sub);

Node_141adf940* BSSoundMessage_op_assign(Node_141adf940* self, Node_141adf940* other)
{
    self->field3c.low31 = other->field3c.low31;
    self->field3c.high = other->field3c.high;
    self->field38 = other->field38;
    self->field10 = other->field10;
    self->field18 = other->field18;
    BSSoundMessage_SetSPData(self, &other->sub20);
    memcpy_s(self, 12, other, 12);
    return self;
}
}   // namespace f4m_141adf940

// @f4 0x141adff50
// BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int,2> >::operator()   bstarrayalg.h:114
namespace f4m_141adff60 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141adff60 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint32_t unk10;
};

extern "C" int BSContainer_ArrayElementDeleter_op_call(void* self, Cls_141adff60* obj)
{
    if (obj != nullptr) {
        void* rax;
        if (obj->flags & 0x80000000U) {
            rax = &obj->data;
        } else {
            rax = obj->data;
        }
        if (rax != nullptr) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(obj);
            obj->unk10 = 0;
        }
        BSTArrayBase_dtor(&obj->unk10);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_141adff60

// @f4 0x141adfff0
// BSContainer::HashMapDeleter<unsigned int,BSMultisound *>::operator()   bsthashmaputils.h:36
namespace f4m_141ae0000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSTArray_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141ae0000

// @f4 0x141ae0040
// BSContainer::HashMapDeleter<unsigned int,BSSoundInfo *>::operator()   bsthashmaputils.h:36
namespace f4m_141ae0050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00, apArg3);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    return 1;
}
}   // namespace f4m_141ae0050

// @f4 0x141ae0090
// BSTScrapSet<BSGameSound *>::SetForEachConstShimFunctor<<lambda_971cc72a4f050b4f99a64069be6395d3> >::operator()   bstscrapset.h:125
namespace f4m_141ae00a0 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ae00a0 {
    char unk00[0xa4];
    float volume;  // a4
};

void BSGameSound_SetVolume(Sound_141ae00a0* sound, float value);

// src: reasoned; reapplies the +0xa4 value of the sound the argument points to; returns 1. Name unknown.
int BSTScrapSet_SetForEachConstShimFunctor_op_call(void* unused, Sound_141ae00a0** sound)
{
    BSGameSound_SetVolume(*sound, (*sound)->volume);
    return 1;
}
}   // namespace f4m_141ae00a0

// @f4 0x141ae00e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:137
namespace f4m_141ae00f0 {
// A reference-counted object; the count is the first word of the block.
// src: reasoned name
struct RefCountedObject
{
    long m_lRefCount;   // 0x00
};

// A holder whose first field points at the destination slot.  src: reasoned name
struct SlotHolder
{
    RefCountedObject** m_ppSlot;   // 0x00
};

// The holder whose first field is the new object.  src: reasoned name
struct SourceHolder
{
    RefCountedObject* m_pValue;    // 0x00
};

// Destroys an object whose count reached zero.  src: reasoned name
extern "C" void SyncedSeekInfo_scalar_deleting_destructor(RefCountedObject* object, int flags);

// src: reasoned name — assigns the source object into the destination slot with
// the intrusive reference-count protocol.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(SlotHolder* dst, void* unused, SourceHolder* src)
{
    RefCountedObject** slot = dst->m_ppSlot;
    RefCountedObject* pNew = src->m_pValue;
    RefCountedObject* pOld = *slot;
    if (pNew != pOld)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_lRefCount);
        *slot = pNew;
        if (pOld != NULL)
        {
            if (_InterlockedDecrement(&pOld->m_lRefCount) == 0)
                SyncedSeekInfo_scalar_deleting_destructor(pOld, 1);
        }
    }
    return true;
}
}   // namespace f4m_141ae00f0

// @f4 0x141ae0120
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:137
namespace f4m_141ae0130 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_141ae0130 {
    volatile long refCount;
};

struct Cls_141ae0130 {
    RefCounted_141ae0130** unk00;
};

extern "C" bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call_2(Cls_141ae0130* self, void* a2, RefCounted_141ae0130** a3)
{
    RefCounted_141ae0130** rdx = self->unk00;
    RefCounted_141ae0130* rax = *a3;
    RefCounted_141ae0130* rbx = *rdx;
    if (rax != rbx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        *rdx = rax;
        if (rbx != nullptr) {
            long old = _InterlockedExchangeAdd(&rbx->refCount, -1);
            if (old - 1 == 0) {
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
            }
        }
    }
    return true;
}
}   // namespace f4m_141ae0130

// @f4 0x141ae0190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:137
namespace f4m_141ae01a0 {
struct RefCountedObject_141ae01a0 {
    virtual void unk00();
    virtual void Release();

    long refCount;     
};

struct RefHandle_141ae01a0 {
    RefCountedObject_141ae01a0* object;
};

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call_3(RefHandle_141ae01a0** handle, void* unused, RefCountedObject_141ae01a0** source)
{
    RefHandle_141ae01a0* holder = *handle;
    RefCountedObject_141ae01a0* incoming = *source;
    RefCountedObject_141ae01a0* current = holder->object;

    if (current != incoming) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        holder->object = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release();
            }
        }
    }
    return true;
}
}   // namespace f4m_141ae01a0

// @f4 0x141ae0230
// `anonymous namespace'::SoundKiller::operator()   bsaudiomanager.cpp:242
namespace f4m_141ae0240 {
extern "C" void BSGameSound_Stop(void* obj, bool flag);

struct Obj { uint8_t g[0x98]; volatile uint32_t m_uField98; };

int SoundKiller_op_call(void* self, void* a2, Obj* a3)
{
    BSGameSound_Stop(a3, true);
    uint32_t v = a3->m_uField98;
    v = (v & ~0x800u) | 0x400u;
    a3->m_uField98 = v;
    return 1;
}
}   // namespace f4m_141ae0240

// @f4 0x141ae0420
// BSTScatterTableEntry<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0430 {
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
}   // namespace f4m_141ae0430

// @f4 0x141ae0470
// BSTScatterTableEntry<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0480 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ae0480

// @f4 0x141ae04c0
// BSTScatterTableEntry<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae04d0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141ae04d0

// @f4 0x141ae0510
// BSTScatterTableEntry<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_destructor_4(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_141ae0520

// @f4 0x141ae0560
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0570 {
// A reference-counted block whose count is the first dword.  src: reasoned name
struct RefCountedBlock {
    volatile long refCount;  // +0x00
};

// The object holding the block and a slot cleared on destruction.
// src: reasoned name
struct RefOwner {
    char pad00[8];              // +0x00
    RefCountedBlock* block;     // +0x08
    void* cleared;              // +0x10
};

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);

// Releases a block through the manager.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Releases the referenced block and frees the owner when requested.
// src: reasoned name
RefOwner* DestroyRefOwner(RefOwner* self, uint32_t flags)
{
    RefCountedBlock* block = self->block;
    self->cleared = NULL;

    if (block != NULL) {
        if (_InterlockedDecrement(&block->refCount) == 0) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, block, false);
        }
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_141ae0570

// @f4 0x141ae0600
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0610 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void SyncedSeekInfo_scalar_deleting_destructor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_5(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        void* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m0) == 0)
        {
            SyncedSeekInfo_scalar_deleting_destructor(value, 1);
        }
    }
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
}   // namespace f4m_141ae0610

// @f4 0x141ae0680
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0690 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* heap, int32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, int32_t zero);

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void* self, int flags) {
    void** fields = static_cast<void**>(self);
    long* ref = static_cast<long*>(fields[1]);

    fields[2] = NULL;
    if (ref != NULL && _InterlockedDecrement(ref) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, ref, 0);
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141ae0690

// @f4 0x141ae0720
// BSTScatterTableEntry<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0730 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_7(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ae0730

// @f4 0x141ae0790
// BSTScatterTableEntry<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae07a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_8(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_141ae07a0

// @f4 0x141ae07f0
// BSTScatterTableEntry<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0800 {
// Deleting destructor: clears the held pointer and frees the object to the game heap when asked to.  The class name is
// a stand-in (the real one is unknown); it is a template only so that instantiating its constructor emits the vtable
// and the deleting destructor here.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class __declspec(novtable) HeldPointerBase
{
public:
	virtual ~HeldPointerBase() { held = 0; }

	uint64_t unk08;  // 08
	void* held;      // 10
};

template <int SIZE>
class HeldPointerObject : public HeldPointerBase
{
public:
	HeldPointerObject() {}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(a_memory, false);
	}
};

template HeldPointerObject<0x18>::HeldPointerObject();
}   // namespace f4m_141ae0800

// @f4 0x141ae0840
// BSTScatterTableEntry<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae0850 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_9(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ae0850

// @f4 0x141ae0890
// BSTScatterTableEntry<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae08a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_destructor_10(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_141ae08a0

// @f4 0x141ae08e0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141ae08f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_11(void* apArg1, int apArg2)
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
}   // namespace f4m_141ae08f0

// @f4 0x141ae0940
// BSTScatterTableEntry<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting d
namespace f4m_141ae0950 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSTScatterTableEntry_scalar_deleting_destructor_12(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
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
}   // namespace f4m_141ae0950

// @f4 0x141ae09e0
// BSTSmallArray<unsigned int,2>::`scalar deleting destructor'
namespace f4m_141ae09f0 {
struct OwnedObject;

struct InnerArray_141ae09f0
{
    uint32_t size;                   
    uint32_t unk04;                  
    void* data;                      
};

struct DataOwner_141ae09f0
{
    uint32_t flags;                  
    uint32_t unk04;                  
    void* data;                      
    InnerArray_141ae09f0 array;      
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void BSTSmallArrayHeapAllocatorCore_Deallocate(DataOwner_141ae09f0*);
void BSTArrayBase_dtor(InnerArray_141ae09f0*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

DataOwner_141ae09f0* BSTSmallArray_scalar_deleting_destructor(DataOwner_141ae09f0* object, uint32_t flags)
{
    void* data = (object->flags & 0x80000000u) ? (void*)&object->data : object->data;
    if (data != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->array.size = 0;
    }
    BSTArrayBase_dtor(&object->array);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        MemoryManager_Deallocate((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace f4m_141ae09f0

// @f4 0x141ae0a60
// AudioLoadForPlaybackTask::`scalar deleting destructor'
namespace f4m_141ae0a70 {
// A queued audio load task; only its vtable slot is touched here.  src: RTTI
struct AudioLoadTask
{
    void* m_pVtable;  // +0x00
};

extern "C" unsigned char DAT_142e09198[];   // ??_7AudioLoadTask@?A0xc58fb183@@6B@
extern "C" volatile long DAT_145b0d21c;     // live task count
extern "C" uint32_t DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* p, bool aFlag);
extern "C" void QueuedFile_dtor(AudioLoadTask* self);

// Scalar deleting destructor: publishes the task's vtable, drops the live-task
// count, runs the teardown and, when flag bit 0 is set, frees the task.
// src: RTTI (??_7AudioLoadTask@@6B@) + reasoned name
AudioLoadTask* AudioLoadTask_Delete(AudioLoadTask* self, uint32_t aFlags)
{
    *(void**)self = DAT_142e09198;
    _InterlockedDecrement(&DAT_145b0d21c);
    QueuedFile_dtor(self);
    if (aFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141ae0a70

// @f4 0x141ae0ad0
// `anonymous namespace'::AudioLoadTask::`scalar deleting destructor'
namespace f4m_141ae0ae0 {
extern "C" void QueuedFile_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142e09198;
extern "C" volatile long DAT_145b0d21c;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct AudioLoadTask_141ae0ae0 {
    void* vtable;
};

extern "C" void* AudioLoadTask_scalar_deleting_destructor(AudioLoadTask_141ae0ae0* self, uint32_t flags)
{
    self->vtable = &DAT_142e09198;
    _InterlockedDecrement(&DAT_145b0d21c);
    QueuedFile_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141ae0ae0

// @f4 0x141ae0b40
// AudioLoadToCacheTask::`scalar deleting destructor'
namespace f4m_141ae0b50 {
extern "C" void QueuedFile_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142e09198;
extern "C" volatile long DAT_145b0d21c;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct AudioLoadTask_141ae0ae0 {
    void* vtable;
};

extern "C" void* AudioLoadToCacheTask_scalar_deleting_destructor(AudioLoadTask_141ae0ae0* self, uint32_t flags)
{
    self->vtable = &DAT_142e09198;
    _InterlockedDecrement(&DAT_145b0d21c);
    QueuedFile_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141ae0b50

// @f4 0x141ae0bb0
// BSAudioManager::`scalar deleting destructor'
namespace f4m_141ae0bc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSAudioManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSAudioManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSAudioManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141ae0bc0

// @f4 0x141ae0c10
// BSAudioManagerThread::`scalar deleting destructor'
namespace f4m_141ae0c20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
    void* m58; // +0x58
    unsigned char m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e09308[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* BSAudioManagerThread_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m60 = 1;
    apArg1->m0 = DAT_142e09308;
    CloseHandle(apArg1->m58);
    CloseHandle(apArg1->m50);
    BSThread_dtor(apArg1);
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
}   // namespace f4m_141ae0c20

// @f4 0x141ae0c90
// BSMultisound::`scalar deleting destructor'
namespace f4m_141ae0ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSMultisound_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTArray_dtor(apArg1, apArg2);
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
}   // namespace f4m_141ae0ca0

// @f4 0x141ae0cf0
// BSMultisoundComponent::`scalar deleting destructor'
namespace f4m_141ae0d00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayBase_dtor(uint32_t* count) throw();

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[3];
    };

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct EntryValues
{
    InlineArrayStorage storage;
    uint32_t count;

    __forceinline ~EntryValues() throw()
    {
        if (storage.Data())
        {
            storage.BSTSmallArrayHeapAllocatorCore_Deallocate();
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct TableEntry
{
    uint64_t payload[6];
    EntryValues values;

    TableEntry* BSMultisoundComponent_scalar_deleting_destructor(uint32_t flags);
};

TableEntry* TableEntry::BSMultisoundComponent_scalar_deleting_destructor(uint32_t flags)
{
    values.EntryValues::~EntryValues();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141ae0d00

// @f4 0x141ae0d80
// BSNullImplAudio::`scalar deleting destructor'
namespace f4m_141ae0d90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSNullImplAudio;

void BSAudio_dtor(BSNullImplAudio* object);  // BSNullImplAudio's destructor

// src: RTTI (slot 0 of BSNullImplAudio's vtable, .?AVBSNullImplAudio@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNullImplAudio* object, unsigned int flags)
{
    BSAudio_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141ae0d90

// @f4 0x141ae0de0
// `anonymous namespace'::CategoryChangeCrossfade::`scalar deleting destructor'
namespace f4m_141ae0df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CategoryChangeCrossfade_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_141ae0df0

// @f4 0x141ae0e30
// `anonymous namespace'::CategoryFadeDesc::`scalar deleting destructor'
namespace f4m_141ae0e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CategoryFadeDesc_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_141ae0e40

// @f4 0x141ae0e80
// `anonymous namespace'::CategoryFadeEntry::`scalar deleting destructor'
namespace f4m_141ae0e90 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_6(void* member);
void BSTScatterTableBase_KillTable_8(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* CategoryFadeEntry_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_8(object->members, BSTScatterTableKernel_NoOpFunctor_6, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141ae0e90

// @f4 0x141ae0ef0
// BSTScrapSet<BSGameSound *>::Entry::`scalar deleting destructor'
namespace f4m_141ae0f00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_141ae0f00

// @f4 0x141ae0f40
// `anonymous namespace'::FreeSoundInfoStack::`scalar deleting destructor'
namespace f4m_141ae0f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FreeSoundInfoStack_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FreeSoundInfoStack_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FreeSoundInfoStack_dtor(apArg1, apArg2);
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
}   // namespace f4m_141ae0f50

// @f4 0x141ae0fa0
// `anonymous namespace'::PendingAudioIO::`scalar deleting destructor'
namespace f4m_141ae0fb0 {
// The scalar deleting destructor of the anonymous-namespace PendingAudioIO record
// (BSAudio/BSAudioManager.cpp): destroys the small array of pending entries, then frees
// the record through the engine's memory manager when bit 0 of the flags is set.

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayBase_dtor(uint32_t* count) throw();

struct PendingEntryStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapEntries;
        void* inlineEntries[4];
    };

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();

    void* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

struct PendingEntries
{
    PendingEntryStorage storage;
    uint32_t count;

    __forceinline ~PendingEntries() throw()
    {
        if (storage.Data())
        {
            storage.BSTSmallArrayHeapAllocatorCore_Deallocate();
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct PendingAudioIORecord
{
    uint64_t header[2];
    PendingEntries entries;

    PendingAudioIORecord* PendingAudioIO_scalar_deleting_destructor(uint32_t flags);
};

// src: PC_PDB_2019 0x141ae0fb0
PendingAudioIORecord* PendingAudioIORecord::PendingAudioIO_scalar_deleting_destructor(uint32_t flags)
{
    entries.PendingEntries::~PendingEntries();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141ae0fb0

// @f4 0x141ae1030
// SoundMessageList::`scalar deleting destructor'
namespace f4m_141ae1040 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void SoundMessageList_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SoundMessageList_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    SoundMessageList_dtor(apArg1, apArg2);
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
}   // namespace f4m_141ae1040

// @f4 0x141ae1090
// SoundMessageStack::`scalar deleting destructor'
namespace f4m_141ae10a0 {
// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Object_141ae10a0
{
    void* SoundMessageStack_scalar_deleting_destructor(uint32_t flags);
};

void SoundMessageStack_dtor(Object_141ae10a0* object); // the destructor proper

// The deleting destructor (vtable slot 0), written out by hand.
void* Object_141ae10a0::SoundMessageStack_scalar_deleting_destructor(uint32_t flags)
{
    SoundMessageStack_dtor(this);
    if (flags & 1)
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    return this;
}
}   // namespace f4m_141ae10a0

// @f4 0x141ae10f0
// `anonymous namespace'::SyncedSeekInfo::`scalar deleting destructor'
namespace f4m_141ae1100 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_141ae1100 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_141ae1100() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_141ae1100
{
public:
    void* SyncedSeekInfo_scalar_deleting_destructor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_141ae1100<void*> items;    // 0x08
};

void* Holder_141ae1100::SyncedSeekInfo_scalar_deleting_destructor(uint32_t flags)
{
    this->Holder_141ae1100::~Holder_141ae1100();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141ae1100

// @f4 0x141ae1180
// `anonymous namespace'::VolumeFadeDesc::`scalar deleting destructor'
namespace f4m_141ae1190 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VolumeFadeDesc_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_141ae1190

// @f4 0x141ae1220
// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141ae1230 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::Add(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent**>(data)[index]) BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_141ae1230

// @f4 0x141ae1280
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141ae1290 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTSmallArrayUint2* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTSmallArrayUint2PtrArray::Add(BSTSmallArrayUint2* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTSmallArrayUint2*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTSmallArrayUint2**>(data)[index]) BSTSmallArrayUint2*(item);
    }
    return index;
}
}   // namespace f4m_141ae1290

// @f4 0x141ae12e0
// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_141ae12f0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_141ae12f0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_141ae12f0> SmallPointerAllocator_141ae12f0;

// An array of up to four pointers held inline, growing to a heap block as needed.
class SmallPointerArray_141ae12f0 : public SmallPointerStorage_141ae12f0
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(SmallPointerArray_141ae12f0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_141ae12f0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_141ae12f0

// @f4 0x141ae1360
// BSTArray<BSGameSound *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141ae1370 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_141ae1370

// @f4 0x141ae13c0
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141ae13d0 {
// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];
// `vftable' of BSTArrayBase::IAllocatorFunctor  // src: PDB 1.10.155
extern const unsigned char DAT_142c496c8[];

// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> > (48 bytes)  // src: PDB 1.10.155
struct SoundList
{
    unsigned char storage[48];
};

namespace {

// PendingAudioIO (64 bytes)  // src: PDB 1.10.155
struct PendingAudioIO
{
    uint64_t uiHash;     // +0x00
    uint32_t uiSource;   // +0x08
    uint32_t reserved;   // +0x0c
    SoundList WaitingA;  // +0x10
};

}  // namespace

// BSTArray<T,Allocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t Add(T&& aValue);

    T* pBuffer;           // +0x00
    uint32_t iAllocSize;  // +0x08
    uint32_t pad;         // +0x0c
    BSTArrayBase base;    // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    void* allocator;
};

// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> > copy constructor  // src: PDB 1.10.155
void BSTArray_ctor_3(void* destination, const void* source);

// BSTArray<PendingAudioIO,BSTArrayHeapAllocator>::Add  // src: PC_PDB_2019 0x141ae13d0
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(T&& aValue)
{
    uint32_t allocSize = iAllocSize;
    HeapAllocatorFunctor arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = this;
    uint32_t index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), allocSize, sizeof(T));
    arFunctor.vftable = DAT_142c496c8;
    T* element = &pBuffer[index];
    if (element != nullptr)
    {
        element->uiHash = aValue.uiHash;
        element->uiSource = aValue.uiSource;
        BSTArray_ctor_3(&element->WaitingA, &aValue.WaitingA);
    }
    return index;
}

template class BSTArray<PendingAudioIO, BSTArrayHeapAllocator>;
}   // namespace f4m_141ae13d0

// @f4 0x141ae1450
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141ae1460 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_2(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_2(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_141ae1460

// @f4 0x141ae14c0
// BSTList<BSGameSound *,BSTListHeapAllocator>::AddFront   bstlist.inl:156
namespace f4m_141ae14d0 {
// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager& Instance();
    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x1400048a0
inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x141ae14d0
class BSGameSound;
class BSTListHeapAllocator {
protected:
    static void* Allocate(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

// src: reasoned names for the two links and stored value
template <class T>
class BSTListNode {
public:
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};

// src: PC_PDB_2019 0x141ae14d0
template <class T, class Allocator>
class BSTList : private Allocator {
public:
    bool AddFront(const T& aValue);

private:
    bool CreateList()
    {
        sentinel = static_cast<BSTListNode<T>*>(Allocator::Allocate(sizeof(BSTListNode<T>)));
        if (sentinel) {
            sentinel->next = sentinel;
            sentinel->previous = sentinel;
        }
        return sentinel != nullptr;
    }

    BSTListNode<T>* sentinel;  // src: reasoned name for the circular list anchor
};

// src: PC_PDB_2019 0x141ae14d0
template <>
bool BSTList<BSGameSound*, BSTListHeapAllocator>::AddFront(BSGameSound* const& aValue)
{
    bool inserted = false;
    if (sentinel || CreateList()) {
        BSTListNode<BSGameSound*>* node =
            static_cast<BSTListNode<BSGameSound*>*>(Allocate(sizeof(BSTListNode<BSGameSound*>)));
        if (node) {
            new (&node->value) BSGameSound*(aValue);
            node->previous = sentinel;
            node->next = sentinel->next;
            sentinel->next->previous = node;
            sentinel->next = node;
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141ae14d0

// @f4 0x141ae15b0
// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ae15c0 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*));
}
}   // namespace f4m_141ae15c0

// @f4 0x141ae15f0
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ae1600 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmallArrayUint2PtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTSmallArrayUint2*));
}
}   // namespace f4m_141ae1600

// @f4 0x141ae1630
// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_141ae1640 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141ae1640

// @f4 0x141ae1670
// BSTArray<BSGameSound *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ae1680 {
struct BSGameSound;  // BSGameSound
class ScrapHeap;

// BSTArray<BSGameSound*, BSScrapArrayAllocator>
struct BSGameSoundPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGameSoundPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGameSound*));
}
}   // namespace f4m_141ae1680

// @f4 0x141ae16b0
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ae16c0 {
struct Anonymous_namespace_PendingAudioIO;  // `anonymous_namespace'::PendingAudioIO

// BSTArray<`anonymous_namespace'::PendingAudioIO, BSTArrayHeapAllocator>
struct Anonymous_namespace_PendingAudioIOArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_PendingAudioIOArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(`anonymous_namespace'::PendingAudioIO) */);
}
}   // namespace f4m_141ae16c0

// @f4 0x141ae16f0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_141ae1700 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_141ae1700

// @f4 0x141ae1790
// BSTListHeapAllocator<BSGameSound *>::Allocate   bstlist.inl:1306
namespace f4m_141ae17a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_141ae17a0

// @f4 0x141ae17d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae17e0 {
class MemoryManager;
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
}   // namespace f4m_141ae17e0

// @f4 0x141ae1820
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1830 {
class MemoryManager;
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
}   // namespace f4m_141ae1830

// @f4 0x141ae1870
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1880 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1880

// @f4 0x141ae18c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae18d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae18d0

// @f4 0x141ae1910
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allo   bstscattertable.h:1665
namespace f4m_141ae1920 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1920

// @f4 0x141ae1960
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1970 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1970

// @f4 0x141ae19b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae19c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae19c0

// @f4 0x141ae1a00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1a10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_8(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1a10

// @f4 0x141ae1a50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allo   bstscattertable.h:1665
namespace f4m_141ae1a60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_9(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1a60

// @f4 0x141ae1aa0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1ab0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1ab0

// @f4 0x141ae1af0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1b00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_11(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1b00

// @f4 0x141ae1b40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1b50 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_12(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1b50

// @f4 0x141ae1b90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:1665
namespace f4m_141ae1ba0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_13(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1ba0

// @f4 0x141ae1c20
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141ae1c30 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141ae1c30

// @f4 0x141ae1ed0
// `anonymous namespace'::VolumeFadeDesc::CalcCurrentVolume   bsaudiomanager.cpp:392
namespace f4m_141ae1ee0 {
// VolumeFadeDesc_CalcCurrentVolume: piecewise-linear interpolation over an index; src: unknown original name, accepted placeholder.
struct InterpState {
    uint64_t reserved0;
    uint64_t index;
    float startValue;
    float midValue;
    float endValue;
    uint32_t firstCount;
    uint32_t secondStart;
    uint32_t secondEnd;
};
static inline float lerp3(float a, float b, float t) { return a + (b - a) * t; }
float VolumeFadeDesc_CalcCurrentVolume(const InterpState* s)
{
    float mid = s->midValue;
    if (s->index < s->firstCount)
        return lerp3(s->startValue, mid, (float)s->index / (float)s->firstCount);
    if (s->secondStart != 0 && s->index > s->secondStart) {
        if (s->index < s->secondEnd)
            return lerp3(s->midValue, s->endValue, ((float)s->index - (float)s->secondStart) / ((float)s->secondEnd - (float)s->secondStart));
        return s->endValue;
    }
    return mid;
}
}   // namespace f4m_141ae1ee0

// @f4 0x141ae1f80
// `anonymous namespace'::SndCallbackEntry::Call   bsaudiomanager.cpp:995
namespace f4m_141ae1f90 {
// src: reasoned layout: a callback and its context
struct Callback_141ae1f90 {
    void (*function)(void* context);  // 00
    void* context;                    // 08
};

// src: reasoned; calls the callback with its context when it is set. Name unknown.
void SndCallbackEntry_Call(const Callback_141ae1f90* callback)
{
    if (callback->function) {
        callback->function(callback->context);
    }
}
}   // namespace f4m_141ae1f90

// @f4 0x141ae1fa0
// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ae1fb0 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ae1fb0

// @f4 0x141ae1fd0
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ae1fe0 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTSmallArrayUint2PtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ae1fe0

// @f4 0x141ae2000
// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >::Clear   bstarray.inl:1188
namespace f4m_141ae2010 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141ae2010 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_141ae2010 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_141ae2010 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141ae2010::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141ae2010

// @f4 0x141ae2040
// BSTArray<BSGameSound *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ae2050 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141ae2050

// @f4 0x141ae2070
// BSTArray<BSMultisoundComponent,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ae2080 {
// src: PC_PDB_2019 0x141ae2080
// void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) (BSAudio/BSAudioManager.cpp):
// destroys the components (each frees its small array) and, when asked, frees the heap block.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSMultisoundComponent, reduced)
struct BSMultisoundComponent
{
    char unk00[0x30];
    BSTSmallArray<void*, 3> SoundsA;   // 30
    char unk58[0x68 - 0x58];
};

template void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::Clear(bool abFreeMemory);
}   // namespace f4m_141ae2080

// @f4 0x141ae2110
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ae2120 {
struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class SmallAllocator_141ae2120
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();       // frees the block

    uint32_t capacity;                  // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[0x20];
    };                                  // 0x08
};

class SmallArray_141ae2120 : public SmallAllocator_141ae2120
{
public:
    ~SmallArray_141ae2120() throw()
    {
        void* data = (capacity & 0x80000000) ? (void*)local : heap;
        if (data)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            base.size = 0;
        }
    }

    BSTArrayBase_FUN_141b10fc0 base;    // 0x28
};

struct Element_141ae2120
{
    char pad00[0x10];
    SmallArray_141ae2120 array;         // 0x10
};

struct ElementArray_141ae2120
{
    void BSTArray_Clear_3(bool freeMemory);

    BSTArrayHeapAllocator allocator;    // 0x00
    uint32_t size;                      // 0x10
};

void ElementArray_141ae2120::BSTArray_Clear_3(bool freeMemory)
{
    Element_141ae2120* elements = (Element_141ae2120*)allocator.data;
    if (elements)
    {
        uint32_t count = size;
        if (count != 0)
        {
            uint64_t n = count;
            do { elements->array.~SmallArray_141ae2120(); ++elements; --n; } while (n != 0);
        }
        if (freeMemory)
            allocator.Deallocate();
        size = 0;
    }
}
}   // namespace f4m_141ae2120

// @f4 0x141ae2250
// BSTList<BSGameSound *,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_141ae2260 {
struct ListNode
{
    ListNode* next;
    ListNode* previous;
};

struct IntrusiveList
{
    ListNode* sentinel;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTList_Clear(IntrusiveList* list)
{
    if (list->sentinel)
    {
        for (ListNode* node = list->sentinel->next; node != list->sentinel;)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
            node = next;
        }
        list->sentinel->previous = list->sentinel;
        list->sentinel->next = list->sentinel;
    }
}
}   // namespace f4m_141ae2260

// @f4 0x141ae22d0
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_141ae22e0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_141ae22e0

// @f4 0x141ae2440
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_141ae2450 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141ae2450

// @f4 0x141ae24d0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_141ae24e0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_141ae24e0

// @f4 0x141ae27a0
// BSTCreateFactoryManager<BSFixedString,BSAudio,4>::Create   bstcreatefactory.h:79
namespace f4m_141ae27b0 {
class BSFixedString;
class FactoryManager_141ae27b0;

class FactoryCreator_141ae27b0
{
public:
    virtual ~FactoryCreator_141ae27b0();
    virtual void* Create();
};

FactoryManager_141ae27b0* BSTSingletonImplicit_QInstance();
FactoryCreator_141ae27b0* BSTFactoryManager_GetFactory(FactoryManager_141ae27b0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_141ae27b0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_141ae27b0* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_141ae27b0

// @f4 0x141ae27e0
// BSTList<BSGameSound *,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_141ae27f0 {
// One node of the list: the forward and backward links plus its item.
// src: reasoned name
struct ListNode
{
    ListNode* next;  // 0x00
    ListNode* prev;  // 0x08
    void* item;      // 0x10
};

// A list that owns a self-linked sentinel node.  src: reasoned name
struct LinkedList
{
    ListNode* head;  // 0x00

    bool Init();
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

// Allocates a block from the engine heap (the debug check reports an unexpected
// heap state first).  src: reasoned name
inline void* AllocBlock(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, 0);
}

// Allocates the sentinel node and links it to itself.
// src: reasoned name
bool LinkedList::Init()
{
    ListNode* node = (ListNode*)AllocBlock(sizeof(ListNode));
    this->head = node;
    if (node)
    {
        node->next = node;
        this->head->prev = this->head;
    }
    return this->head != 0;
}
}   // namespace f4m_141ae27f0

// @f4 0x141ae2840
// BSAudio::CreateMonitor   bsaudio.h:118
namespace f4m_141ae2850 {
class BSNullImplAudio;

int BSAudio_CreateMonitor(const BSNullImplAudio*)
{
    return 0;
}
}   // namespace f4m_141ae2850

// @f4 0x141ae2850
// BSTList<BSGameSound *,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_141ae2860 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Capture
{
    void* target;
};

struct CaptureStorage
{
    void* dispatch;
    void* allocator;
    Capture capture;
};

struct CaptureFactory
{
    CaptureStorage* BSTList_CreateNode(const Capture& source);
};

CaptureStorage* CaptureFactory::BSTList_CreateNode(const Capture& source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    CaptureStorage* storage = static_cast<CaptureStorage*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(CaptureStorage), 0, false));
    if (storage)
    {
        Capture* capture = &storage->capture;
        if (capture)
            *capture = source;
    }
    return storage;
}
}   // namespace f4m_141ae2860

// @f4 0x141ae28b0
// BSTListHeapAllocator<BSGameSound *>::Deallocate   bstlist.inl:1314
namespace f4m_141ae28c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae28c0

// @f4 0x141ae28f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2900 {
class MemoryManager;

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
}   // namespace f4m_141ae2900

// @f4 0x141ae2930
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2940 {
class MemoryManager;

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
}   // namespace f4m_141ae2940

// @f4 0x141ae2970
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2980 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2980

// @f4 0x141ae29b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae29c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae29c0

// @f4 0x141ae29f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deal   bstscattertable.h:1666
namespace f4m_141ae2a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2a00

// @f4 0x141ae2a30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2a40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2a40

// @f4 0x141ae2a70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2a80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2a80

// @f4 0x141ae2ab0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2ac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2ac0

// @f4 0x141ae2af0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deal   bstscattertable.h:1666
namespace f4m_141ae2b00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_9(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2b00

// @f4 0x141ae2b30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2b40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2b40

// @f4 0x141ae2b70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2b80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_11(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2b80

// @f4 0x141ae2bb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141ae2bc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_12(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2bc0

// @f4 0x141ae2bf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:1666
namespace f4m_141ae2c00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_13(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2c00

// @f4 0x141ae2c40
// `anonymous namespace'::DeferMessage   bsaudiomanager.cpp:670
namespace f4m_141ae2c50 {
struct RenderCommand {
    char pad0[4];
    uint16_t word4;
    char pad6[0x22];
    RenderCommand* next;
    char pad30[8];
    uint32_t key;
    uint32_t flags;
};

class RenderCommandList {
public:
    RenderCommand* head;
    void PushBack(RenderCommand* cmd);
};

extern RenderCommandList DAT_145b0d238;

void DeferMessage_f(RenderCommand* cmd) {
    if ((cmd->flags & 0x7fffffff) != 0x17) {
        RenderCommand* node = DAT_145b0d238.head;
        bool done = false;
        while (!done) {
            if (!node)
                done = true;
            else {
                if (node->key == cmd->key) {
                    uint32_t type = node->flags & 0x7fffffff;
                    if (type == (cmd->flags & 0x7fffffff)) {
                        if (type == 0x12 && node->word4 == 0x18)
                            node->flags = (node->flags & 0x80000018) | 0x18;
                        else
                            node->flags = node->flags & 0x80000000;
                    }
                }
                node = node->next;
            }
        }
    }
    DAT_145b0d238.PushBack(cmd);
}
}   // namespace f4m_141ae2c50

// @f4 0x141ae2cc0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_141ae2cd0 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_141ae2cd0

// @f4 0x141ae2d00
// BSTCreateFactoryManager<BSFixedString,BSAudio,4>::Destroy   bstcreatefactory.h:92
namespace f4m_141ae2d10 {
// src: RTTI (class key)
class BSAudio;

// class key unknown (no RTTI)
class BSFixedString;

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

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> BSAudioFactoryManager;

template <>
class BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BSAudio>* BSTFactoryManager_GetFactory(BSFixedString& key);
};

template <>
class BSTSingletonImplicit<BSAudioFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BSAudioFactoryManager* BSTSingletonImplicit_QInstance();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BSAudio with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<BSFixedString, BSAudio, 4>::Destroy(BSFixedString& key, BSAudio* object)
{
    IBSTCreator<BSAudio>* factory = BSTSingletonImplicit<BSAudioFactoryManager>::BSTSingletonImplicit_QInstance()->BSTFactoryManager_GetFactory(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace f4m_141ae2d10

// @f4 0x141ae2d40
// BSTList<BSGameSound *,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_141ae2d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_141ae2d50

// @f4 0x141ae2de0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:211
namespace f4m_141ae2df0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableKernel_DestructEntry_2(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141ae2df0

// @f4 0x141ae2e70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:211
namespace f4m_141ae2e80 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableKernel_DestructEntry(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141ae2e80

// @f4 0x141ae2f40
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:211
namespace f4m_141ae2f50 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableKernel_DestructEntry_3(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141ae2f50

// @f4 0x141ae2fe0
// BSTArray<BSMultisoundComponent,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141ae2ff0 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<24>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BSISoundDescriptor {
public:
    struct Resolution {
        unsigned char resolutionData[0x30];
        BSTArray<unsigned char, BSTSmallArrayHeapAllocator<24> > extraData;
    };
};

struct SoundPlaybackSettings {
    int index;
    unsigned char volume;
    unsigned char frequency;
    unsigned short settings;
    bool enabled;
    unsigned char playbackState[7];

};

struct BSMultisoundComponent {
    BSISoundDescriptor::Resolution sound;
    SoundPlaybackSettings playback;
};

template<>
// src: PC_PDB_2019 0x141ae2ff0
void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSMultisoundComponent* next = static_cast<BSMultisoundComponent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSMultisoundComponent();
}
}   // namespace f4m_141ae2ff0

// @f4 0x141ae3060
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141ae3070 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<32>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace {
struct PendingAudioIO {
    unsigned char requestData[0x10];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<32> > extraData;
};
}

template<>
// src: PC_PDB_2019 0x141ae3070
void BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    PendingAudioIO* next = static_cast<PendingAudioIO*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~PendingAudioIO();
}
}   // namespace f4m_141ae3070

// @f4 0x141ae32c0
// `anonymous namespace'::AudioLoadTask::GenerateKey   bsaudiomanager.cpp:222
namespace f4m_141ae32d0 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class QueuedResourceTask {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ae32d0
void QueuedResourceTask::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(3) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141ae32d0

// @f4 0x141ae3310
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::GetAt   bstarray.inl:481
namespace f4m_141ae3320 {
// name: inline/heap storage flag 0x80000000

struct BSSimpleArray {
    uint32_t flags;
    uint32_t size;
    void* data;
};

// src: reasoned name (returns a pointer to element `index`, inline or heap storage)
void* SmallArray_GetElementPtr_141ae3320(BSSimpleArray* array, uint32_t index)
{
    char* base;
    if (array->flags & 0x80000000) {
        base = reinterpret_cast<char*>(array) + 8;
    } else {
        base = static_cast<char*>(array->data);
    }
    return base + static_cast<size_t>(index) * 4;
}
}   // namespace f4m_141ae3320

// @f4 0x141ae3330
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGameSound *,BSTDefaultScatterTable<unsigned int,BSGameSound *> > >::GetAt   bsthashmap.h:211
namespace f4m_141ae3340 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_2(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_141ae3340

// @f4 0x141ae3340
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSMultisound *,BSTDefaultScatterTable<unsigned int,BSMultisound *> > >::GetAt   bsthashmap.h:211
namespace f4m_141ae3350 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_3(void*);

void BSTHashMapBase_GetAt_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_3(&apArg1->m8);
}
}   // namespace f4m_141ae3350

// @f4 0x141ae3350
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSoundInfo *,BSTDefaultScatterTable<unsigned int,BSSoundInfo *> > >::GetAt   bsthashmap.h:211
namespace f4m_141ae3360 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_4(void*);

void BSTHashMapBase_GetAt_3(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_4(&apArg1->m8);
}
}   // namespace f4m_141ae3360

// @f4 0x141ae3360
// BSTHashMapBase<BSTHashMapTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTDefaultScatterTable<unsigned int,`anonymous namespace'::SndCallbackEntry> > >::GetAt   bsthashmap.h:211
namespace f4m_141ae3370 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_5(void*);

void BSTHashMapBase_GetAt_4(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_5(&apArg1->m8);
}
}   // namespace f4m_141ae3370

// @f4 0x141ae3370
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<`anony   bsthashmap.h:211
namespace f4m_141ae3380 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_6(void*);

void BSTHashMapBase_GetAt_5(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_6(&apArg1->m8);
}
}   // namespace f4m_141ae3380

// @f4 0x141ae3380
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<`anonymous name   bsthashmap.h:211
namespace f4m_141ae3390 {
// BSTHashMapBase_GetAt_6: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_141ae3390
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_9(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_141ae3390
{
	void*           vtbl;   // 00
	Table_141ae3390 table;  // 08

	void BSTHashMapBase_GetAt_6(const uint32_t& a_key, void* a_value);
};
void Owner_141ae3390::BSTHashMapBase_GetAt_6(const uint32_t& a_key, void* a_value)
{
	Table_141ae3390* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_9(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141ae3390

// @f4 0x141ae33f0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<NiAVObject>,BSTDefaultScatterTable<unsigned int,NiPointer<NiAVObject> > > >::GetAt   bsthashmap.h:211
namespace f4m_141ae3400 {
// BSTHashMapBase_GetAt_7: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_141ae3400
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_11(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_141ae3400
{
	void*           vtbl;   // 00
	Table_141ae3400 table;  // 08

	void BSTHashMapBase_GetAt_7(const uint32_t& a_key, void* a_value);
};
void Owner_141ae3400::BSTHashMapBase_GetAt_7(const uint32_t& a_key, void* a_value)
{
	Table_141ae3400* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_11(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141ae3400

// @f4 0x141ae34b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:301
namespace f4m_141ae34c0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_12(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_12(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141ae34c0

// @f4 0x141ae3510
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_141ae3520 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_13(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_13(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141ae3520

// @f4 0x141ae3570
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:301
namespace f4m_141ae3580 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_14(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_14(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141ae3580

// @f4 0x141ae3620
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:301
namespace f4m_141ae3630 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_15(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_15(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141ae3630

// @f4 0x141ae3680
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:301
namespace f4m_141ae3690 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_16(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_16(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141ae3690

// @f4 0x141ae36e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:301
namespace f4m_141ae36f0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_17(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_17(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141ae36f0

// @f4 0x141ae3740
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:301
namespace f4m_141ae3750 {
// One entry of the hash map: key, value, chain link.
struct Entry141ae3750 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry141ae3750* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable141ae3750 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry141ae3750* sentinel;   // 10 (end of chain)

    Entry141ae3750* BSTScatterTableKernel_GetAt_18(Entry141ae3750* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry141ae3750* ScatterTable141ae3750::BSTScatterTableKernel_GetAt_18(Entry141ae3750* entries, uint32_t hash, const uint32_t& key)
{
    Entry141ae3750* result = NULL;
    if (entries != NULL)
    {
        Entry141ae3750* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141ae3750

// @f4 0x141ae37a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:301
namespace f4m_141ae37b0 {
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

    TableEntry* BSTScatterTableKernel_GetAt_19(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_19(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141ae37b0

// @f4 0x141ae3800
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:301
namespace f4m_141ae3810 {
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

    TableEntry* BSTScatterTableKernel_GetAt_20(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_20(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141ae3810

// @f4 0x141ae3860
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:301
namespace f4m_141ae3870 {
struct FUN_141ae3870_Entry {
    uint64_t key;
    uint64_t value;
    FUN_141ae3870_Entry* next;
};

struct FUN_141ae3870_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_141ae3870_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
FUN_141ae3870_Entry* BSTScatterTableKernel_GetAt_21(FUN_141ae3870_Table* table, FUN_141ae3870_Entry* entries, uint32_t hash, const uint64_t* key)
{
    FUN_141ae3870_Entry* result = 0;
    if (entries) {
        FUN_141ae3870_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141ae3870

// @f4 0x141ae3910
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:301
namespace f4m_141ae3920 {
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

    TableEntry* BSTScatterTableKernel_GetAt_22(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_22(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141ae3920

// @f4 0x141ae3970
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:301
namespace f4m_141ae3980 {
struct ScatterEntry141ae3980 {
    uint32_t key;
    void* value;
    ScatterEntry141ae3980* next;
};

struct ScatterTableBase141ae3980 {
    ScatterEntry141ae3980* FindEntry(ScatterEntry141ae3980* entries, uint32_t hash, const uint32_t& key);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t grow;
    ScatterEntry141ae3980* sentinel;
};

// src: reasoned name (finds the entry for a key in a scatter table's hashed bucket chain)
ScatterEntry141ae3980* ScatterTableBase141ae3980::FindEntry(ScatterEntry141ae3980* entries, uint32_t hash,
                                                            const uint32_t& key)
{
    ScatterEntry141ae3980* result = 0;
    if (entries) {
        ScatterEntry141ae3980* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141ae3980

// @f4 0x141ae39d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_141ae39e0 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// One slot of a hash map keyed by 32-bit values; an unused slot has a null next.
struct HashEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint8_t pad08[8];
    HashEntry* sentinel;  // 0x10 (end of chain)
    uint8_t pad18[8];
    HashEntry* entries;   // 0x20

    bool BSTScatterTableBase_GetAtImpl_2(const uint32_t& key, void*& value);
};

// Looks the key up; on success copies its value out.
bool HashMap::BSTScatterTableBase_GetAtImpl_2(const uint32_t& key, void*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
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
                if (!entry)
                    break;
            } while (entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result)
        value = found->value;
    return result;
}
}   // namespace f4m_141ae39e0

// @f4 0x141ae3a60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1133
namespace f4m_141ae3a70 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141ae3a70
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141ae3a70* next;
};

struct HashMap_141ae3a70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141ae3a70* sentinel;
    uint64_t unk18;
    HashMapEntry_141ae3a70* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(const HashMap_141ae3a70* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_141ae3a70* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141ae3a70* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_141ae3a70

// @f4 0x141ae3af0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_141ae3b00 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141ae3b00
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141ae3b00* next;
};

struct HashMap_141ae3b00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141ae3b00* sentinel;
    uint64_t unk18;
    HashMapEntry_141ae3b00* entries;
};

bool BSTScatterTableBase_GetAtImpl_4(const HashMap_141ae3b00* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_141ae3b00* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141ae3b00* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_141ae3b00

// @f4 0x141ae3b80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:1133
namespace f4m_141ae3b90 {
// Computes the hash of a 32-bit key into an out parameter.
extern void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t unk18;      // +0x18
    uint32_t unk1C;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct HashValue {
    void* first;
    void* second;
};

bool BSTScatterTableBase_GetAtImpl_5(HashTable* table, const uint32_t& key, HashValue* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        out->first = found->first;
        out->second = found->second;
    }
    return ok;
}
}   // namespace f4m_141ae3b90

// @f4 0x141ae3c20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1133
namespace f4m_141ae3c30 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_6(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141ae3c30

// @f4 0x141ae3cc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1133
namespace f4m_141ae3cd0 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Table_141ae3cd0
{
    char pad00[0x20];
    void* entries;                  // 0x20
};

bool BSTScatterTableKernel_GetAt_9(Table_141ae3cd0* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

bool BSTScatterTableBase_GetAtImpl_7(Table_141ae3cd0* table, const uint32_t* key, void** out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_9(table, table->entries, hash, key, out);
}
}   // namespace f4m_141ae3cd0

// @f4 0x141ae3d10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1133
namespace f4m_141ae3d20 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_4(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_8(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_4(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141ae3d20

// @f4 0x141ae3db0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1133
namespace f4m_141ae3dc0 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Table_141ae3dc0
{
    char pad00[0x20];
    void* entries;                  // 0x20
};

bool BSTScatterTableKernel_GetAt_11(Table_141ae3dc0* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

bool BSTScatterTableBase_GetAtImpl_9(Table_141ae3dc0* table, const uint32_t* key, void** out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_11(table, table->entries, hash, key, out);
}
}   // namespace f4m_141ae3dc0

// @f4 0x141ae3e00
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1133
namespace f4m_141ae3e10 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_3(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_10(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign_3(destination, &found->value);
    return result;
}
}   // namespace f4m_141ae3e10

// @f4 0x141ae3ea0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1133
namespace f4m_141ae3eb0 {
class BSISoundOutputModel
{
public:
    void* vtable;
};

struct ScatterEntry141ae3eb0
{
    const BSISoundOutputModel* key;
    float value;
    ScatterEntry141ae3eb0* next;
};

struct ScatterTable141ae3eb0
{
    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x8];
    ScatterEntry141ae3eb0* sentinel;
    uint8_t pad18[0x8];
    ScatterEntry141ae3eb0* entries;

    bool GetAtImpl(const BSISoundOutputModel* const& aKey, float& aValue) const;
};

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, const void* key, uint32_t seed);

// src: PC_PDB_2019 0x141ae3eb0
bool ScatterTable141ae3eb0::GetAtImpl(const BSISoundOutputModel* const& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    ScatterEntry141ae3eb0* found = 0;
    ScatterEntry141ae3eb0* entry = entries;
    if (entry)
    {
        entry += static_cast<size_t>((capacity - 1) & hash);
        if (entry)
        {
            if (entry->next)
            {
                const BSISoundOutputModel* target = aKey;
                do
                {
                    if (entry->key == target)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace f4m_141ae3eb0

// @f4 0x141ae3f40
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:1133
namespace f4m_141ae3f50 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_11(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141ae3f50

// @f4 0x141ae3fe0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1133
namespace f4m_141ae3ff0 {
class NiAVObject;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

struct ScatterEntry
{
    const NiAVObject* key;      // 0x00
    NiPoint3 value;             // 0x08
    unsigned int pad14;         // 0x14
    ScatterEntry* next;         // 0x18
};

struct ScatterTable
{
    unsigned int pad00;         // 0x00
    unsigned int uiSize;        // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    ScatterEntry* terminator;   // 0x10
    unsigned __int64 pad18;     // 0x18
    ScatterEntry* entries;      // 0x20

    bool BSTScatterTableBase_GetAtImpl_12(const NiAVObject* const& aKey, NiPoint3& aValue) const; // src: PC_PDB_2019 0x141ae3ff0
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_12(const NiAVObject* const& aKey, NiPoint3& aValue) const // src: PC_PDB_2019 0x141ae3ff0
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)aKey, 0u);

    ScatterEntry* found = nullptr;
    ScatterEntry* entries = this->entries;
    if (entries != nullptr)
    {
        ScatterEntry* entry = &entries[crc & (this->uiSize - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != this->terminator);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        float* destination = &aValue.x;
        const float* source = &found->value.x;
        destination[0] = source[0];
        destination[1] = source[1];
        destination[2] = source[2];
    }
    return result;
}
}   // namespace f4m_141ae3ff0

// @f4 0x141ae4080
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,   bstscattertable.h:1133
namespace f4m_141ae4090 {
struct ResourceKey;
struct ResourceValue;

struct ResourceEntry
{
    ResourceKey* key;
    ResourceValue* value;
    ResourceEntry* next;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, ResourceKey* key, uint32_t seed);

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResourceEntry* sentinel;
    ResourceEntry inlineEntries[8];
    ResourceEntry* entries;

    bool Find(const ResourceKey* const& key, uint32_t hash, ResourceValue*& value) const;
};

inline bool ResourceTable::Find(const ResourceKey* const& key, uint32_t hash, ResourceValue*& value) const
{
    ResourceEntry* found = 0;
    if (entries)
    {
        size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
        ResourceEntry* entry = entries + index;
        if (entry && entry->next)
        {
            const ResourceKey* expected = key;
            do
            {
                if (entry->key == expected)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool matched = found != 0;
    if (matched)
        value = found->value;
    return matched;
}

bool BSTScatterTableBase_GetAtImpl_13(ResourceTable* table, ResourceKey* const& key, ResourceValue*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return table->Find(key, hash, value);
}
}   // namespace f4m_141ae4090

// @f4 0x141ae4120
// BSTScatterTableBase<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1133
namespace f4m_141ae4130 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_14(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_2(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141ae4130

// @f4 0x141ae4250
// BSGameSound::GetBeamEnd   bsgamesound.h:306
namespace f4m_141ae4260 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSGameSound_GetBeamEnd(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_141ae4260

// @f4 0x141ae4260
// `anonymous namespace'::CategoryChangeCrossfade::GetCurrentAttenuation   bsaudiomanager.cpp:548
namespace f4m_141ae4270 {
struct Source_141ae4270 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual uint16_t Get(uint32_t id);
};
struct Interp_141ae4270 {
    char pad0[8];
    Source_141ae4270* from;
    Source_141ae4270* to;
    float elapsed;
    float duration;

    int64_t CategoryChangeCrossfade_GetCurrentAttenuation();
};

int64_t Interp_141ae4270::CategoryChangeCrossfade_GetCurrentAttenuation() {
    float b = 0.0f;
    float a = from ? (float)from->Get(6) : 0.0f;
    if (to)
        b = (float)to->Get(6);
    return (int64_t)(elapsed / duration * (b - a) + a);
}
}   // namespace f4m_141ae4270

// @f4 0x141ae4300
// `anonymous namespace'::AudioLoadTask::GetDescription   bsaudiomanager.cpp:226
namespace f4m_141ae4310 {
struct Object_141ae4310
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    uint64_t unk38;                   
    uint64_t unk40;                   
    uint64_t unk48;                   
    uint64_t unk50;                   
    uint64_t unk58;                   
    uint64_t unk60;                   
};

struct Object2_141ae4310
{
    void* unk00;                      
};

extern Object2_141ae4310 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83[];
extern uint64_t QEmptyString_2_destroy_empty;
extern char DAT_142c52d90[];
extern char DAT_142e09200[];

void BSFixedString_ctor_2(void* object, const char* text);
void atexit_f(void* arg);
const char* BSFixedString_QString(void* str);
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

bool AudioLoadTask_GetDescription(Object_141ae4310* task, char* buffer, uint32_t size)
{
    const char* name;
    if (task->unk60 != 0)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
        name = BSFixedString_QString(&DAT_1458d4170);
    }
    else
    {
        name = DAT_142c52d90;
    }
    FormatTextBuffer(buffer, size, DAT_142e09200, name);
    return false;
}
}   // namespace f4m_141ae4310

// @f4 0x141ae43b0
// BSTFactoryManager<BSFixedString,IBSTCreator<BSAudio>,4,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_141ae43c0 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_141ae43c0 { uint64_t key; void* value; Entry_141ae43c0* next; };

struct Table_141ae43c0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_141ae43c0* sentinel;
    uint8_t pad18[0xc0];
    Entry_141ae43c0* entries;

    __forceinline Entry_141ae43c0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry_141ae43c0* result = 0;
        if (entries) {
            Entry_141ae43c0* e = &entries[hash & (capacity - 1)];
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

struct Owner_141ae43c0 {
    uint8_t pad0[0x8];
    Table_141ae43c0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_141ae43c0(Owner_141ae43c0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_141ae43c0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_141ae43c0

// @f4 0x141ae4500
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_141ae4510 {
// BSTScatterTableEntry<uint, BSGameSound*>: one slot of the hash table.
struct UintBSGameSoundEntry {
    uint32_t key;
    void* value;
    UintBSGameSoundEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGameSound*: the counts of a hash table.
struct UintBSGameSoundEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGameSoundEntry* GetNewEntry(UintBSGameSoundEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGameSoundEntry* UintBSGameSoundEntryKernel::GetNewEntry(UintBSGameSoundEntry* entries)
{
    UintBSGameSoundEntry* entry = nullptr;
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
}   // namespace f4m_141ae4510

// @f4 0x141ae4560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_141ae4570 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace f4m_141ae4570

// @f4 0x141ae45c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_141ae45d0 {
// BSTScatterTableEntry<uint, BSSoundInfo*>: one slot of the hash table.
struct UintBSSoundInfoEntry {
    uint32_t key;
    void* value;
    UintBSSoundInfoEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSoundInfo*: the counts of a hash table.
struct UintBSSoundInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSoundInfoEntry* GetNewEntry(UintBSSoundInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSoundInfoEntry* UintBSSoundInfoEntryKernel::GetNewEntry(UintBSSoundInfoEntry* entries)
{
    UintBSSoundInfoEntry* entry = nullptr;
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
}   // namespace f4m_141ae45d0

// @f4 0x141ae4620
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:236
namespace f4m_141ae4630 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141ae4630

// @f4 0x141ae4670
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:236
namespace f4m_141ae4680 {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141ae4680

// @f4 0x141ae46d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:236
namespace f4m_141ae46e0 {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141ae46e0

// @f4 0x141ae4730
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:236
namespace f4m_141ae4740 {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141ae4740

// @f4 0x141ae4790
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:236
namespace f4m_141ae47a0 {
// BSTScatterTableEntry<uint, NiPointer<NiAVObject>>: one slot of the hash table.
struct UintNiPointerNiAVObjectEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiAVObjectEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<NiAVObject>: the counts of a hash table.
struct UintNiPointerNiAVObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerNiAVObjectEntry* GetNewEntry(UintNiPointerNiAVObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerNiAVObjectEntry* UintNiPointerNiAVObjectEntryKernel::GetNewEntry(UintNiPointerNiAVObjectEntry* entries)
{
    UintNiPointerNiAVObjectEntry* entry = nullptr;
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
}   // namespace f4m_141ae47a0

// @f4 0x141ae47f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:236
namespace f4m_141ae4800 {
// BSTScatterTableEntry<BSISoundCategory*, BSTSmartPointer<`anonymous_namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSISoundCategory* and values BSTSmartPointer<`anonymous_namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141ae4800

// @f4 0x141ae4850
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:236
namespace f4m_141ae4860 {
// BSTScatterTableEntry<BSISoundOutputModel*, float>: one slot of the hash table.
struct BSISoundOutputModelFloatEntry {
    void* key;
    float value;
    BSISoundOutputModelFloatEntry* next;
};

// BSTScatterTableKernel for keys BSISoundOutputModel* and values float: the counts of a hash table.
struct BSISoundOutputModelFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSISoundOutputModelFloatEntry* GetNewEntry(BSISoundOutputModelFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSISoundOutputModelFloatEntry* BSISoundOutputModelFloatEntryKernel::GetNewEntry(BSISoundOutputModelFloatEntry* entries)
{
    BSISoundOutputModelFloatEntry* entry = nullptr;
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
}   // namespace f4m_141ae4860

// @f4 0x141ae48b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:236
namespace f4m_141ae48c0 {
// BSTScatterTableEntry<NiAVObject*, BSISoundOutputModel*>: one slot of the hash table.
struct NiAVObjectBSISoundOutputModelEntry {
    void* key;
    void* value;
    NiAVObjectBSISoundOutputModelEntry* next;
};

// BSTScatterTableKernel for keys NiAVObject* and values BSISoundOutputModel*: the counts of a hash table.
struct NiAVObjectBSISoundOutputModelEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiAVObjectBSISoundOutputModelEntry* GetNewEntry(NiAVObjectBSISoundOutputModelEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiAVObjectBSISoundOutputModelEntry* NiAVObjectBSISoundOutputModelEntryKernel::GetNewEntry(NiAVObjectBSISoundOutputModelEntry* entries)
{
    NiAVObjectBSISoundOutputModelEntry* entry = nullptr;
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
}   // namespace f4m_141ae48c0

// @f4 0x141ae4910
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:236
namespace f4m_141ae4920 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_13(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141ae4920

// @f4 0x141ae4960
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:236
namespace f4m_141ae4970 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_12(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_12(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_141ae4970

// @f4 0x141ae4b00
// BSAudio::GetReceiver   bsaudio.h:120
namespace f4m_141ae4b10 {
extern void* BSAudioMonitor_Receiver_NoMonitor;

// src: reasoned; copies the global default handle into *result and returns result. Name unknown.
void** BSAudio_GetReceiver(void* unused, void** result)
{
    *result = BSAudioMonitor_Receiver_NoMonitor;
    return result;
}
}   // namespace f4m_141ae4b10

// @f4 0x141ae4b10
// BSGameSound::GetSize   bsgamesound.h:223
namespace f4m_141ae4b20 {
class Voice_141ae4b20 {
public:
    virtual void Slot00();
    virtual void* Slot01();
    unsigned int unk08;  // 08
    unsigned int flags;  // 0c
};

struct Owner_141ae4b20 {
    char unk00[0x68];
    Voice_141ae4b20* voice;  // 68
};

// src: reasoned; slot 1 of the voice when it has one of the 0x3000000 flags, else null. Name unknown.
void* BSGameSound_GetSize(const Owner_141ae4b20* owner)
{
    Voice_141ae4b20* voice = owner->voice;
    if (voice && (voice->flags & 0x3000000)) {
        return voice->Slot01();
    }
    return 0;
}
}   // namespace f4m_141ae4b20

// @f4 0x141ae4b30
// BSAudioManagerThread::GetSleepTime   bsaudiomanager.cpp:1080
namespace f4m_141ae4b40 {
struct Object_141ae4b40
{
    uint8_t unk00[0x64];
    uint32_t value; // 0x64
};

// Returns the 32-bit field at offset 0x64.
uint32_t BSAudioManagerThread_GetSleepTime(const Object_141ae4b40* object)
{
    return object->value;
}
}   // namespace f4m_141ae4b40

// @f4 0x141ae4b40
// BSGameSound::GetSoundHash   bsgamesound.h:422
namespace f4m_141ae4b50 {
// src: reasoned layout: a 64-bit id stored as two 32-bit halves
struct Object_141ae4b50 {
    char unk00[0x48];
    unsigned int low;   // 48
    unsigned int unk4c; // 4c
    unsigned int high;  // 50
};

// src: reasoned; the 64-bit id (high half at +0x50, low half at +0x48). Name unknown.
unsigned long long BSGameSound_GetSoundHash(const Object_141ae4b50* object)
{
    return ((unsigned long long)object->high << 32) | object->low;
}
}   // namespace f4m_141ae4b50

// @f4 0x141ae4b50
// BSGameSound::GetSoundType   bsgamesound.h:253
namespace f4m_141ae4b60 {
struct Obj {
    char m_pad[0x94];
    int m_value;
};

int BSGameSound_GetSoundType(Obj* self) { return self->m_value; }
}   // namespace f4m_141ae4b60

// @f4 0x141ae4b60
// BSGameSound::GetStaticAttenuation   bsgamesound.h:277
namespace f4m_141ae4b70 {
// BSGameSound_GetStaticAttenuation: returns the 16-bit value at +0xB4.
// src: reasoned (name unknown)
struct Object_141ae4b70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint32_t unkB0;  // B0
    uint16_t value;  // B4

    uint16_t BSGameSound_GetStaticAttenuation();
};

uint16_t Object_141ae4b70::BSGameSound_GetStaticAttenuation()
{
    return value;
}
}   // namespace f4m_141ae4b70

// @f4 0x141ae4b70
// BSGameSound::GetSystemAttenuation   bsgamesound.h:287
namespace f4m_141ae4b80 {
struct Object_141ae4b80
{
    uint16_t BSGameSound_GetSystemAttenuation() const;

    uint8_t unk00[0xB6];
    uint16_t value; // 0xB6
};

// Returns the field at 0xB6.
uint16_t Object_141ae4b80::BSGameSound_GetSystemAttenuation() const
{
    return value;
}
}   // namespace f4m_141ae4b80

// @f4 0x141ae4b80
// BSAudioListener::GetTopOrientation   bsaudiolistener.h:60
namespace f4m_141ae4b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSAudioListener_GetTopOrientation(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_141ae4b90

// @f4 0x141ae4b90
// BSSoundInfo::GetType   bssoundinfo.h:40
namespace f4m_141ae4ba0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
};
int BSSoundInfo_GetType(const UnknownRecord* record)
{
    return record->unk1c;
}
}   // namespace f4m_141ae4ba0

// @f4 0x141ae4ba0
// BSISoundOutputModel::GetUseSoSDelay   bsisoundoutputmodel.h:65
namespace f4m_141ae4bb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void BSISoundOutputModel_GetUseSoSDelay(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace f4m_141ae4bb0

// @f4 0x141ae4bb0
// BSSoundMessage::GetVector3   bssoundmessage.h:73
namespace f4m_141ae4bc0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4And8To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    return dest;
}
}   // namespace f4m_141ae4bc0

// @f4 0x141ae4bd0
// BSGameSound::GetVolume   bsgamesound.h:190
namespace f4m_141ae4be0 {
float BSGameSound_GetVolume(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}
}   // namespace f4m_141ae4be0

// @f4 0x141ae4be0
// BSSoundInfo::GetVolume   bssoundinfo.h:39
namespace f4m_141ae4bf0 {
// Stand-in for the object whose float field at 0x14 this getter returns.
struct FloatAt14 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    float unk14;
};

float BSSoundInfo_GetVolume(FloatAt14* self)
{
    return self->unk14;
}
}   // namespace f4m_141ae4bf0

// @f4 0x141ae4bf0
// BSGameSound::HasBeenOpened   bsgamesound.h:153
namespace f4m_141ae4c00 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_HasBeenOpened() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::BSGameSound_HasBeenOpened() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_141ae4c00

// @f4 0x141ae4c00
// BSGameSound::HasPlayed   bsgamesound.h:209
namespace f4m_141ae4c10 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_HasPlayed() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::BSGameSound_HasPlayed() const
{
    return (bits >> 8) & 1;
}
}   // namespace f4m_141ae4c10

// @f4 0x141ae4c10
// BSGameSound::HasQueuedMessages   bsgamesound.h:136
namespace f4m_141ae4c20 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

struct MonitorRequestArray
{
    uint32_t capacity;
    void* local[3];
    uint32_t size;
};

class SoundMessage;

class SoundMessageList : public BSSimpleList<SoundMessage*>
{
public:
    bool IsEmpty() const { return m_item == 0 && m_pkNext == 0; }
};

class BSGameSound
{
public:
    virtual ~BSGameSound();

    bool HasQueuedMessages() const;

    MonitorRequestArray MonitorsA;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSResource::ID File;
    SoundMessageList QueuedMessages;
};

// src: PC_PDB_2019 0x141ae4c20
bool BSGameSound::HasQueuedMessages() const
{
    return !QueuedMessages.IsEmpty();
}
}   // namespace f4m_141ae4c20

// @f4 0x141ae4c30
// BSTScatterTableDefaultHashPolicy<BSISoundCategory *>::Hash   bstscattertable.h:1634
namespace f4m_141ae4c40 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c40

// @f4 0x141ae4c50
// BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>::Hash   bstscattertable.h:1634
namespace f4m_141ae4c60 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c60

// @f4 0x141ae4c70
// BSTScatterTableDefaultHashPolicy<NiAVObject const *>::Hash   bstscattertable.h:1634
namespace f4m_141ae4c80 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_3(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c80

// @f4 0x141ae4c90
// BSTScatterTableDefaultHashPolicy<enum BSISoundCategoryUtils::FadeType>::Hash   bstscattertable.h:1634
namespace f4m_141ae4ca0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash_4(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_141ae4ca0

// @f4 0x141ae50f0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::InitialReserve   bstarray.inl:1486
namespace f4m_141ae5100 {
extern const void* const DAT_142c4b9d0[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor4ByteEntries_141ae5100(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c4b9d0, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x4);
}
}   // namespace f4m_141ae5100

// @f4 0x141ae5130
// BSTArray<BSGameSound *,BSTSmallArrayHeapAllocator<32> >::InitialReserve   bstarray.inl:1486
namespace f4m_141ae5140 {
extern const void* const DAT_142c62ea8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c62ea8, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x28), callback, count, 0x8);
}
}   // namespace f4m_141ae5140

// @f4 0x141ae5170
// BSTArray<BSGameSound *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141ae5180 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141ae5180 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141ae5180::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_141ae5180

// @f4 0x141ae51b0
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141ae51c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 64);
}
}   // namespace f4m_141ae51c0

// @f4 0x141ae53f0
// BSTArray<unsigned int,BSScrapArrayAllocator>::Insert   bstarray.inl:763
namespace f4m_141ae5400 {
// Hands out array blocks from the thread's scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase with the insert entry point (not in the shared header yet).
struct BSTArrayBaseInsert : BSTArrayBase {
    // Opens a gap of one item at index, growing the block through the functor when needed.  src: modding community
    bool BSTArrayBase_InsertUninitialized(const IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBaseInsert {
public:
    bool Insert(uint32_t aiIndex, T&& amValue);
};

// Inserts amValue at aiIndex.  src: PC_PDB_2019 0x141ae5400
template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(uint32_t aiIndex, T&& amValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    bool inserted = this->BSTArrayBase_InsertUninitialized(functor, this->data, this->capacity, aiIndex, sizeof(T));
    if (inserted)
        new (static_cast<T*>(this->data) + aiIndex) T(static_cast<T&&>(amValue));
    return inserted;
}

template bool BSTArray<uint32_t, BSScrapArrayAllocator>::Insert(uint32_t aiIndex, uint32_t&& amValue);
}   // namespace f4m_141ae5400

// @f4 0x141ae5470
// SoundMessageList::IsEmpty   bssoundmessagecontainers.h:55
namespace f4m_141ae5480 {
// src: reasoned; two pointers
struct Pair_141ae5480 {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned; true when both pointers are null. Name unknown.
bool SoundMessageList_IsEmpty(const Pair_141ae5480* pair)
{
    return pair->first == 0 && pair->second == 0;
}
}   // namespace f4m_141ae5480

// @f4 0x141ae5490
// BSGameSound::IsFinishedOneShot   bsgamesound.h:319
namespace f4m_141ae54a0 {
struct Object;

struct Object
{
	char pad00[0x94];
	unsigned int u94;
	unsigned int u98;
};



unsigned char BSGameSound_IsFinishedOneShot(Object* apThis)
{
	if (((unsigned char)(apThis->u94 >> 4) & 1))
	{
	unsigned int v0 = apThis->u98;
	if (((unsigned char)(v0 >> 8) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	if (!((unsigned char)(v0 >> 9) & 1))
	{
	if (!((unsigned char)(v0 >> 0xd) & 1))
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_141ae54a0

// @f4 0x141ae54d0
// BSGameSound::IsInaudible   bsgamesound.h:192
namespace f4m_141ae54e0 {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned BSGameSound_IsInaudible(Obj* self) { return (self->m_value >> 13) & 1; }
}   // namespace f4m_141ae54e0

// @f4 0x141ae54e0
// BSAudioManager::IsInitializationMessage   bsaudiomanager.h:375
namespace f4m_141ae54f0 {
// src: reasoned - checks whether the unsigned value is one or two.
bool IsOneOrTwo(const void*, unsigned int value)
{
    return value - 1u <= 1u;
}
}   // namespace f4m_141ae54f0

// @f4 0x141ae54f0
// BSGameSound::IsOneShot   bsgamesound.h:234
namespace f4m_141ae5500 {
// An object with packed flags at +0x94.  src: reasoned name
struct Flags {
    char unknown000[0x94];
    uint32_t bits;

    uint32_t BSGameSound_IsOneShot() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::BSGameSound_IsOneShot() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_141ae5500

// @f4 0x141ae5500
// BSGameSound::IsOpening   bsgamesound.h:156
namespace f4m_141ae5510 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt98By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[38]) & 0x1;
}
}   // namespace f4m_141ae5510

// @f4 0x141ae5510
// BSGameSound::IsPaused   bsgamesound.h:186
namespace f4m_141ae5520 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsPaused() const;
};

// The 1-bit field at bit 9.
uint32_t Flags::BSGameSound_IsPaused() const
{
    return (bits >> 9) & 1;
}
}   // namespace f4m_141ae5520

// @f4 0x141ae5520
// BSSoundInfo::IsPaused   bssoundinfo.h:43
namespace f4m_141ae5530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
};

unsigned int BSSoundInfo_IsPaused(UnkObject* self) {
    return self->unk25;
}
}   // namespace f4m_141ae5530

// @f4 0x141ae5530
// BSGameSound::IsPlayable   bsgamesound.h:164
namespace f4m_141ae5540 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsPlayable() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::BSGameSound_IsPlayable() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_141ae5540

// @f4 0x141ae5540
// BSGameSound::IsPlaying   bsgamesound.h:172
namespace f4m_141ae5550 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsPlaying() const;
};

// The 1-bit field at bit 7.
uint32_t Flags::BSGameSound_IsPlaying() const
{
    return (bits >> 7) & 1;
}
}   // namespace f4m_141ae5550

// @f4 0x141ae5550
// BSSoundInfo::IsPlaying   bssoundinfo.h:42
namespace f4m_141ae5560 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

unsigned int BSSoundInfo_IsPlaying(UnkObject* self) {
    return self->unk24;
}
}   // namespace f4m_141ae5560

// @f4 0x141ae5560
// BSGameSound::IsSoundFinished   bsgamesound.h:205
namespace f4m_141ae5570 {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned BSGameSound_IsSoundFinished(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace f4m_141ae5570

// @f4 0x141ae5570
// BSAudioManagerThread::IsSuspended   bsaudiomanager.cpp:1060
namespace f4m_141ae5580 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
    uint8_t unk61;
};

unsigned int BSAudioManagerThread_IsSuspended(UnkObject* self) {
    return self->unk61;
}
}   // namespace f4m_141ae5580

// @f4 0x141ae5580
// BSGameSound::IsValid   bsgamesound.h:168
namespace f4m_141ae5590 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsValid() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::BSGameSound_IsValid() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_141ae5590

// @f4 0x141ae5590
// BSGameSound::IsValidBeam   bsgamesound.h:309
namespace f4m_141ae55a0 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t BSGameSound_IsValidBeam() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::BSGameSound_IsValidBeam() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_141ae55a0

// @f4 0x141ae55a0
// BSGameSound::MakeOneShot   bsgamesound.h:235
namespace f4m_141ae55b0 {
void BSGameSound_MakeOneShot(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint32_t *>(bytes + 0x94) |= 0x10;
}
}   // namespace f4m_141ae55b0

// @f4 0x141ae55b0
// BSGameSound::MatchesSoundHash   bsgamesound.h:421
namespace f4m_141ae55c0 {
// src: reasoned
struct Object_141ae55c0
{
    bool BSGameSound_MatchesSoundHash(uint64_t id) const;

    uint8_t  unk00[0x48];
    uint32_t idLow;  // 0x48
    uint32_t unk4C;
    uint32_t idHigh; // 0x50
};

// Whether the 64-bit id (high word at 0x50, low word at 0x48) equals the given id.
bool Object_141ae55c0::BSGameSound_MatchesSoundHash(uint64_t id) const
{
    return id == (((uint64_t)idHigh << 32) | idLow);
}
}   // namespace f4m_141ae55c0

// @f4 0x141ae55d0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::MoveItems   bstarray.inl:1478
namespace f4m_141ae55e0 {
struct SmallArray_141ae55e0
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[8];
    };
    BSTArrayBase base;          // 0x10

    void BSTArray_MoveItems(uint32_t a, uint32_t b, uint32_t c);
};

void SmallArray_141ae55e0::BSTArray_MoveItems(uint32_t a, uint32_t b, uint32_t c)
{
    void* data = (flags & 0x80000000) ? (void*)inlineData : heapData;
    base.MoveItems(data, a, b, c, 4);
}
}   // namespace f4m_141ae55e0

// @f4 0x141ae5610
// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141ae5620 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*));
}
}   // namespace f4m_141ae5620

// @f4 0x141ae5640
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141ae5650 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmallArrayUint2PtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTSmallArrayUint2*));
}
}   // namespace f4m_141ae5650

// @f4 0x141ae5670
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141ae5680 {
struct Anonymous_namespace_PendingAudioIO;  // `anonymous_namespace'::PendingAudioIO

// BSTArray<`anonymous_namespace'::PendingAudioIO, BSTArrayHeapAllocator>
struct Anonymous_namespace_PendingAudioIOArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PendingAudioIOArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 64  /* sizeof(`anonymous_namespace'::PendingAudioIO) */);
}
}   // namespace f4m_141ae5680

// @f4 0x141ae56a0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_141ae56b0 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_141ae56b0

// @f4 0x141ae5720
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_141ae5730 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_141ae5730

// @f4 0x141ae5770
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_141ae5780 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_141ae5780

// @f4 0x141ae5780
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_141ae5790 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_8()
{
}
}   // namespace f4m_141ae5790

// @f4 0x141ae5790
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_141ae57a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_9()
{
}
}   // namespace f4m_141ae57a0

// @f4 0x141ae57a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:148
namespace f4m_141ae57b0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141ae57b0

// @f4 0x141ae57b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:148
namespace f4m_141ae57c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_12()
{
}
}   // namespace f4m_141ae57c0

// @f4 0x141ae57c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:148
namespace f4m_141ae57d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_13()
{
}
}   // namespace f4m_141ae57d0

// @f4 0x141ae57d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:148
namespace f4m_141ae57e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_14()
{
}
}   // namespace f4m_141ae57e0

// @f4 0x141ae57e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:148
namespace f4m_141ae57f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141ae57f0

// @f4 0x141ae57f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:148
namespace f4m_141ae5800 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_15()
{
}
}   // namespace f4m_141ae5800

// @f4 0x141ae5800
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:148
namespace f4m_141ae5810 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_141ae5810

// @f4 0x141ae5810
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:148
namespace f4m_141ae5820 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_141ae5820

// @f4 0x141ae5820
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:148
namespace f4m_141ae5830 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_141ae5830

// @f4 0x141ae5830
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<BSAudio> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStrin   bstscattertable.h:148
namespace f4m_141ae5840 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_10()
{
}
}   // namespace f4m_141ae5840

// @f4 0x141ae5840
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:148
namespace f4m_141ae5850 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_141ae5850

// @f4 0x141ae5850
// BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::Notify   bstevent.h:207
namespace f4m_141ae5860 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141ae5860Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141ae5860Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141ae5860;
class Unknown141ae5860;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141ae5860 {
public:
    virtual ~UnknownSink141ae5860();
    virtual int ProcessEvent(const UnknownEvent141ae5860* event, Unknown141ae5860* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141ae5860 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141ae5860*> sinks;
    BSTArray<UnknownSink141ae5860*> pendingRegisters;
    BSTArray<UnknownSink141ae5860*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141ae5860* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141ae5860::BSTEventSource_Notify(const UnknownEvent141ae5860* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141ae5860

// @f4 0x141ae5c50
// BSGameSound::QDebugIdentifier   bsgamesound.h:144
namespace f4m_141ae5c60 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void* BSGameSound_QDebugIdentifier()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_141ae5c60

// @f4 0x141ae5e00
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<BSAudio>,4,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_141ae5e10 {
// src: PC_PDB_2019 0x141ae5e10
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSAudio>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSAudio;
class BSFixedString { const char* m_data; };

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
extern char DAT_143841be4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143841be4), pEntries(0) {}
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

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145b0d494;
extern uint32_t DAT_145b0d588;
extern FactoryInstance DAT_145b0d4a0;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145b0d494;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145b0d494, 1, 0);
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
                uiBarrier = DAT_145b0d494;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145b0d588 & 1))
    {
        DAT_145b0d588 |= 1;
        new (&DAT_145b0d4a0) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145b0d494 = 2;
    }
    return DAT_145b0d4a0;
}
}   // namespace f4m_141ae5e10

// @f4 0x141ae65a0
// BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_141ae65b0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141ae65b0

// @f4 0x141ae6750
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:916
namespace f4m_141ae6760 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae6760
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae6760* next;
};

struct Table_FUN_141ae6760
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae6760* entries;
};

void BSTScatterTableKernel_SetAt_14(Table_FUN_141ae6760* table, Entry_FUN_141ae6760* entries, unsigned int hash, Entry_FUN_141ae6760* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_141ae6760* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae6760* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae6760* entries = (Entry_FUN_141ae6760*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae6760), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae6760* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_14(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae6760

// @f4 0x141ae6860
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:916
namespace f4m_141ae6870 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae6870
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae6870* next;
};

struct Table_FUN_141ae6870
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae6870* entries;
};

void BSTScatterTableKernel_SetAt_15(Table_FUN_141ae6870* table, Entry_FUN_141ae6870* entries, unsigned int hash, Entry_FUN_141ae6870* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_141ae6870* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae6870* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae6870* entries = (Entry_FUN_141ae6870*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae6870), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae6870* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_15(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae6870

// @f4 0x141ae6970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:916
namespace f4m_141ae6980 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae6980
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae6980* next;
};

struct Table_FUN_141ae6980
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae6980* entries;
};

void BSTScatterTableKernel_SetAt_16(Table_FUN_141ae6980* table, Entry_FUN_141ae6980* entries, unsigned int hash, Entry_FUN_141ae6980* source);

void BSTScatterTableBase_Rehash_4(Table_FUN_141ae6980* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae6980* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae6980* entries = (Entry_FUN_141ae6980*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae6980), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae6980* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_16(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae6980

// @f4 0x141ae6a80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:916
namespace f4m_141ae6a90 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae6a90
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_FUN_141ae6a90* next;
};

struct Table_FUN_141ae6a90
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae6a90* entries;
};

void BSTScatterTableKernel_SetAt_17(Table_FUN_141ae6a90* table, Entry_FUN_141ae6a90* entries, unsigned int hash, Entry_FUN_141ae6a90* source);

void BSTScatterTableBase_Rehash_5(Table_FUN_141ae6a90* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae6a90* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae6a90* entries = (Entry_FUN_141ae6a90*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae6a90), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae6a90* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_17(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae6a90

// @f4 0x141ae6b90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:916
namespace f4m_141ae6ba0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae6ba0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae6ba0* next;
};

struct Table_FUN_141ae6ba0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae6ba0* entries;
};

void BSTScatterTableKernel_SetAt_18(Table_FUN_141ae6ba0* table, Entry_FUN_141ae6ba0* entries, unsigned int hash, Entry_FUN_141ae6ba0* source);

void BSTScatterTableBase_Rehash_6(Table_FUN_141ae6ba0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae6ba0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae6ba0* entries = (Entry_FUN_141ae6ba0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae6ba0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae6ba0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_18(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae6ba0

// @f4 0x141ae6ca0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:916
namespace f4m_141ae6cb0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae6cb0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae6cb0* next;
};

struct Table_FUN_141ae6cb0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae6cb0* entries;
};

void BSTScatterTableKernel_SetAt_19(Table_FUN_141ae6cb0* table, Entry_FUN_141ae6cb0* entries, unsigned int hash, Entry_FUN_141ae6cb0* source);

void BSTScatterTableBase_Rehash_7(Table_FUN_141ae6cb0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae6cb0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae6cb0* entries = (Entry_FUN_141ae6cb0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae6cb0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae6cb0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_19(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae6cb0

// @f4 0x141ae6db0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:916
namespace f4m_141ae6dc0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae6dc0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae6dc0* next;
};

struct Table_FUN_141ae6dc0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae6dc0* entries;
};

void BSTScatterTableKernel_SetAt_20(Table_FUN_141ae6dc0* table, Entry_FUN_141ae6dc0* entries, unsigned int hash, Entry_FUN_141ae6dc0* source);

void BSTScatterTableBase_Rehash_8(Table_FUN_141ae6dc0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae6dc0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae6dc0* entries = (Entry_FUN_141ae6dc0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae6dc0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae6dc0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_20(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae6dc0

// @f4 0x141ae6ec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:916
namespace f4m_141ae6ed0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae6ed0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae6ed0* next;
};

struct Table_FUN_141ae6ed0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae6ed0* entries;
};

void BSTScatterTableKernel_SetAt_21(Table_FUN_141ae6ed0* table, Entry_FUN_141ae6ed0* entries, unsigned int hash, Entry_FUN_141ae6ed0* source);

void BSTScatterTableBase_Rehash_9(Table_FUN_141ae6ed0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae6ed0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae6ed0* entries = (Entry_FUN_141ae6ed0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae6ed0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae6ed0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_21(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae6ed0

// @f4 0x141ae6fd0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:916
namespace f4m_141ae6fe0 {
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
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_22(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_10(ScatterTable* table)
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
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_22(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141ae6fe0

// @f4 0x141ae70e0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:916
namespace f4m_141ae70f0 {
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
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_23(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_11(ScatterTable* table)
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
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_23(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141ae70f0

// @f4 0x141ae71f0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:916
namespace f4m_141ae7200 {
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
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_24(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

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
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_24(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141ae7200

// @f4 0x141ae7300
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:916
namespace f4m_141ae7310 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(uint32_t& hash, const void* key, uint32_t seed);

struct ScatterEntry
{
    const void* key;
    uint64_t value08;
    uint64_t value10;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_25(ScatterEntry* table, uint32_t hash, const ScatterEntry* entry);
    void BSTScatterTableBase_Rehash_12();
};

// Doubles the table (eight entries when empty) and re-inserts every used entry.
void ScatterTable::BSTScatterTableBase_Rehash_12()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ScatterEntry) * newCapacity, 0, false));
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;
    if (newEntries) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        while (remaining) {
            entry->next = 0;
            ++entry;
            --remaining;
        }
    }
    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_25(entries, hash, entry);
            }
            ++entry;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae7310

// @f4 0x141ae7410
// BSTScatterTableBase<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:916
namespace f4m_141ae7420 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae7420
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae7420* next;
};

struct Table_FUN_141ae7420
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae7420* entries;
};

void BSTScatterTableKernel_SetAt_26(Table_FUN_141ae7420* table, Entry_FUN_141ae7420* entries, unsigned int hash, Entry_FUN_141ae7420* source);

void BSTScatterTableBase_Rehash_13(Table_FUN_141ae7420* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae7420* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae7420* entries = (Entry_FUN_141ae7420*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae7420), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae7420* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_26(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae7420

// @f4 0x141ae7520
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::CategoryChangeCrossfade>::Release   bstsmartpointer.h:428
namespace f4m_141ae7530 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_141ae7530

// @f4 0x141ae7570
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::CategoryFadeDesc>::Release   bstsmartpointer.h:428
namespace f4m_141ae7580 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_2(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_141ae7580

// @f4 0x141ae75c0
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::CategoryFadeEntry>::Release   bstsmartpointer.h:428
namespace f4m_141ae75d0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_8(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_11(void* item);

// A BSIntrusiveRefCounted container.
struct Shared141ae75d0 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_3(Shared141ae75d0* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_8(shared->contents, BSTScatterTableKernel_NoOpFunctor_11, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141ae75d0

// @f4 0x141ae7640
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::VolumeFadeDesc>::Release   bstsmartpointer.h:428
namespace f4m_141ae7650 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_4(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_141ae7650

// @f4 0x141ae7690
// BSAudio::ReleaseMonitor   bsaudio.h:119
namespace f4m_141ae76a0 {
class BSNullImplAudio;

void BSAudio_ReleaseMonitor(BSNullImplAudio*)
{
}
}   // namespace f4m_141ae76a0

// @f4 0x141ae76a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGameSound *,BSTDefaultScatterTable<unsigned int,BSGameSound *> > >::Remove   bsthashmap.h:238
namespace f4m_141ae76b0 {
struct UnkMap_141ae76b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141ae76b0
{
    uint64_t unk00;
    UnkMap_141ae76b0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_141ae76b0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_141ae76b0* a_this, const uint32_t* a_key)
{
    UnkMap_141ae76b0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae76b0

// @f4 0x141ae76f0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTDefaultScatterTable<unsigned int,`anonymous namespace'::SndCallbackEntry> > >::Remove   bsthashmap.h:238
namespace f4m_141ae7700 {
struct UnkMap_141ae7700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141ae7700
{
    uint64_t unk00;
    UnkMap_141ae7700 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_141ae7700* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_141ae7700* a_this, const uint32_t* a_key)
{
    UnkMap_141ae7700* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae7700

// @f4 0x141ae7740
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<`anonymous name   bsthashmap.h:238
namespace f4m_141ae7750 {
struct UnkMap_141ae7750
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141ae7750
{
    uint64_t unk00;
    UnkMap_141ae7750 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_5(UnkMap_141ae7750* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_3(UnkOwner_141ae7750* a_this, const uint32_t* a_key)
{
    UnkMap_141ae7750* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_5(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae7750

// @f4 0x141ae7790
// BSTHashMapBase<BSTHashMapTraits<NiAVObject const *,BSISoundOutputModel const *,BSTDefaultScatterTable<NiAVObject const *,BSISoundOutputModel const *> > >::Remove   bsthashmap.h:238
namespace f4m_141ae77a0 {
struct UnkTable_141ae77a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141ae77a0
{
    uint64_t unk00;
    UnkTable_141ae77a0 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_6(UnkTable_141ae77a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_4(UnkOwner_141ae77a0* owner, uint64_t* key)
{
    UnkTable_141ae77a0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_6(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141ae77a0

// @f4 0x141ae77e0
// BSTHashMapBase<BSTHashMapTraits<NiAVObject const *,NiPoint3,BSTDefaultScatterTable<NiAVObject const *,NiPoint3> > >::Remove   bsthashmap.h:238
namespace f4m_141ae77f0 {
struct UnkTable_141ae77f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141ae77f0
{
    uint64_t unk00;
    UnkTable_141ae77f0 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_7(UnkTable_141ae77f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_5(UnkOwner_141ae77f0* owner, uint64_t* key)
{
    UnkTable_141ae77f0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_7(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141ae77f0

// @f4 0x141ae7850
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:691
namespace f4m_141ae7860 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_141ae7860

// @f4 0x141ae7870
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:691
namespace f4m_141ae7880 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_4(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_4(self, a, b, c, scratch);
}
}   // namespace f4m_141ae7880

// @f4 0x141ae7890
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:691
namespace f4m_141ae78a0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_5(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_5(self, a, b, c, scratch);
}
}   // namespace f4m_141ae78a0

// @f4 0x141ae78b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:691
namespace f4m_141ae78c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_6(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_4(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_6(self, a, b, c, scratch);
}
}   // namespace f4m_141ae78c0

// @f4 0x141ae78d0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:691
namespace f4m_141ae78e0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_7(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_5(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_7(self, a, b, c, scratch);
}
}   // namespace f4m_141ae78e0

// @f4 0x141ae78f0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGameSound *,BSTDefaultScatterTable<unsigned int,BSGameSound *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ae7900 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7900
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_8(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7900
{
	void*           vtbl;   // 00
	Table_141ae7900 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7900::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_141ae7900* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_8(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7900

// @f4 0x141ae7950
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSMultisound *,BSTDefaultScatterTable<unsigned int,BSMultisound *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ae7960 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7960
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_9(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7960
{
	void*           vtbl;   // 00
	Table_141ae7960 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7960::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_141ae7960* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_9(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7960

// @f4 0x141ae79b0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSoundInfo *,BSTDefaultScatterTable<unsigned int,BSSoundInfo *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ae79c0 {
// BSTHashMapBase_RemoveAt_3: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae79c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae79c0
{
	void*           vtbl;   // 00
	Table_141ae79c0 table;  // 08

	void BSTHashMapBase_RemoveAt_3(const uint32_t& a_key, void* a_value);
};
void Owner_141ae79c0::BSTHashMapBase_RemoveAt_3(const uint32_t& a_key, void* a_value)
{
	Table_141ae79c0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae79c0

// @f4 0x141ae7a10
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<`anonymous name   bsthashmap.h:228
namespace f4m_141ae7a20 {
// BSTHashMapBase_RemoveAt_4: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7a20
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_10(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7a20
{
	void*           vtbl;   // 00
	Table_141ae7a20 table;  // 08

	void BSTHashMapBase_RemoveAt_4(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7a20::BSTHashMapBase_RemoveAt_4(const uint32_t& a_key, void* a_value)
{
	Table_141ae7a20* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_10(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7a20

// @f4 0x141ae7a70
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<`anonymous name   bsthashmap.h:228
namespace f4m_141ae7a80 {
// BSTHashMapBase_RemoveAt_5: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7a80
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_11(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7a80
{
	void*           vtbl;   // 00
	Table_141ae7a80 table;  // 08

	void BSTHashMapBase_RemoveAt_5(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7a80::BSTHashMapBase_RemoveAt_5(const uint32_t& a_key, void* a_value)
{
	Table_141ae7a80* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_11(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7a80

// @f4 0x141ae7ad0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<NiAVObject>,BSTDefaultScatterTable<unsigned int,NiPointer<NiAVObject> > > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ae7ae0 {
// BSTHashMapBase_RemoveAt_6: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7ae0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7ae0
{
	void*           vtbl;   // 00
	Table_141ae7ae0 table;  // 08

	void BSTHashMapBase_RemoveAt_6(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7ae0::BSTHashMapBase_RemoveAt_6(const uint32_t& a_key, void* a_value)
{
	Table_141ae7ae0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7ae0

// @f4 0x141ae7b30
// BSTList<BSGameSound *,BSTListHeapAllocator>::RemoveAt   bstlist.inl:892
namespace f4m_141ae7b40 {
struct ListNode_141ae7b40 {
    ListNode_141ae7b40* next;
    ListNode_141ae7b40* prev;
};

struct ListIter_141ae7b40 {
    ListNode_141ae7b40* node;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* a, void* b) throw();
void MemoryManager_Deallocate(void* a, void* node, int z) throw();

ListIter_141ae7b40* BSTList_RemoveAt(void* self, ListIter_141ae7b40* out, ListIter_141ae7b40* it)
{
    ListNode_141ae7b40* node = it->node;
    ListNode_141ae7b40* next = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, node, 0);
    out->node = next;
    return out;
}
}   // namespace f4m_141ae7b40

// @f4 0x141ae7bb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:681
namespace f4m_141ae7bc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_8(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_8(a, b, c, d, &value);
}
}   // namespace f4m_141ae7bc0

// @f4 0x141ae7be0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:681
namespace f4m_141ae7bf0 {
struct Handle_141ae7bf0
{
    Handle_141ae7bf0(uint64_t value) : value(value) {}

    uint64_t value;
};

void* BSTScatterTableKernel_ConditionalRemoveAt_9(void* a1, void* a2, void* a3, void* a4, const Handle_141ae7bf0& handle);

// Forwards to the form that takes the last argument by reference.
void* BSTScatterTableKernel_RemoveAt_2(void* a1, void* a2, void* a3, void* a4, uint64_t handle)
{
    return BSTScatterTableKernel_ConditionalRemoveAt_9(a1, a2, a3, a4, handle);
}
}   // namespace f4m_141ae7bf0

// @f4 0x141ae7c10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:681
namespace f4m_141ae7c20 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_3(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_141ae7c20

// @f4 0x141ae7c40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:681
namespace f4m_141ae7c50 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_10(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_4(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_10(a, b, c, d, &value);
}
}   // namespace f4m_141ae7c50

// @f4 0x141ae7c70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:681
namespace f4m_141ae7c80 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_11(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_5(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_11(a, b, c, d, &value);
}
}   // namespace f4m_141ae7c80

// @f4 0x141ae7ca0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:681
namespace f4m_141ae7cb0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_6(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_141ae7cb0

// @f4 0x141ae7cd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1150
namespace f4m_141ae7ce0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_8(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_8(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7ce0

// @f4 0x141ae7d30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1150
namespace f4m_141ae7d40 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_9(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_2(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_9(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7d40

// @f4 0x141ae7d90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1150
namespace f4m_141ae7da0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_2(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_3(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7da0

// @f4 0x141ae7df0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1442
namespace f4m_141ae7e00 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    HashEntry* field_18;
    HashEntry* entries;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_op_assign(HashEntry* destination, HashEntry* source);
extern void BSTScatterTableKernel_DestructEntry_2(HashEntry* entry);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_4(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* current = position->current;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, current->key, 0);
                HashEntry* home = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                next = current;
                ++current;
            } else {
                BSTScatterTableEntry_op_assign(current, next);
                if (next < current)
                    ++current;
            }
            BSTScatterTableKernel_DestructEntry_2(next);
            ++table->freeCount;
        }
        while (IsEmptySlot(current, position->end))
            ++current;
    }
    result->end = position->end;
    result->current = current;
    return result;
}
}   // namespace f4m_141ae7e00

// @f4 0x141ae7ee0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1150
namespace f4m_141ae7ef0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_10(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_5(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_10(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7ef0

// @f4 0x141ae7f40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1442
namespace f4m_141ae7f50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    HashEntry* field_18;
    HashEntry* entries;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_op_assign_2(HashEntry* destination, HashEntry* source);
extern void BSTScatterTableKernel_DestructEntry(HashEntry* entry);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_6(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* current = position->current;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, current->key, 0);
                HashEntry* home = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                next = current;
                ++current;
            } else {
                BSTScatterTableEntry_op_assign_2(current, next);
                if (next < current)
                    ++current;
            }
            BSTScatterTableKernel_DestructEntry(next);
            ++table->freeCount;
        }
        while (IsEmptySlot(current, position->end))
            ++current;
    }
    result->end = position->end;
    result->current = current;
    return result;
}
}   // namespace f4m_141ae7f50

// @f4 0x141ae8030
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1150
namespace f4m_141ae8040 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_11(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_7(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_11(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae8040

// @f4 0x141ae8090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1442
namespace f4m_141ae80a0 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, int seed);
    void BSTScatterTableEntry_op_assign_3(void* dst, const void* src);
}

struct ValObj_141ae80a0 {
    void (**vtbl)(...);
    volatile long uiRefCount;
    void Destroy() {
        reinterpret_cast<void (*)(ValObj_141ae80a0*)>(vtbl[1])(this);
    }
};
struct Entry_141ae80a0 {
    uint32_t key;
    uint32_t pad04;
    ValObj_141ae80a0* val;
    Entry_141ae80a0* next;
};

struct Iter_141ae80a0 {
    Entry_141ae80a0* cur;
    Entry_141ae80a0* end;
};

struct Table_141ae80a0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141ae80a0* sentinel;
    uint64_t pad18;
    Entry_141ae80a0* entries;

    Iter_141ae80a0 RemoveAtImpl(Iter_141ae80a0 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141ae80a0
Iter_141ae80a0 Table_141ae80a0::RemoveAtImpl(Iter_141ae80a0 pos)
{
    Entry_141ae80a0* cur = pos.cur;
    if (cur) {
        Entry_141ae80a0* next = cur->next;
        if (next) {
            Entry_141ae80a0* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_141ae80a0* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_op_assign_3(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            ValObj_141ae80a0* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy();
            }
            ++freeCount;
        }
        bool go = true;
        Entry_141ae80a0* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141ae80a0 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141ae80a0

// @f4 0x141ae8190
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1150
namespace f4m_141ae81a0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_8(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae81a0

// @f4 0x141ae81f0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1442
namespace f4m_141ae8200 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_dtor_3(HashEntry* entry);
extern void BSTSmartPointer_op_assign_3(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_9(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                BSTSmartPointer_op_assign_3(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_3(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_141ae8200

// @f4 0x141ae82f0
// BSTScatterTableBase<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1442
namespace f4m_141ae8300 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    HashEntry* field_18;
    HashEntry* entries;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_op_assign_5(HashEntry* destination, HashEntry* source);
extern void BSTScatterTableKernel_DestructEntry_3(HashEntry* entry);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_10(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* current = position->current;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, current->key, 0);
                HashEntry* home = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                next = current;
                ++current;
            } else {
                BSTScatterTableEntry_op_assign_5(current, next);
                if (next < current)
                    ++current;
            }
            BSTScatterTableKernel_DestructEntry_3(next);
            ++table->freeCount;
        }
        while (IsEmptySlot(current, position->end))
            ++current;
    }
    result->end = position->end;
    result->current = current;
    return result;
}
}   // namespace f4m_141ae8300

// @f4 0x141ae83e0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::RemoveFast   bstarray.inl:1146
namespace f4m_141ae83f0 {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        unsigned int Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    BSTArrayBase Base;
};

// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::RemoveFast  // src: PDB 1.10.155
void BSTArray_RemoveFast(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t uOriginalCount = aiHowMany;
    uint32_t uRemaining = pThis->Base.size - aiIndex;
    uint32_t uAvailable = uRemaining - aiHowMany;
    if (uAvailable < aiHowMany)
        aiHowMany = uAvailable;
    uint32_t uSrcIndex = pThis->Base.size - aiHowMany;

    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;

    pThis->Base.MoveItems(pBuffer, aiIndex, uSrcIndex, aiHowMany, 4u);
    pThis->Base.size -= uOriginalCount;
}
}   // namespace f4m_141ae83f0

// @f4 0x141ae8440
// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141ae8450 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141ae8450

// @f4 0x141ae84a0
// BSTArray<BSTSmallArray<unsigned int,2> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141ae84b0 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141ae84b0

// @f4 0x141ae8500
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141ae8510 {
uint8_t BSTArray_RemoveFast_4(int64_t *, uint32_t, uint64_t);

int64_t * BSTArray_RemoveFast_5(int64_t *a1,int64_t *a2,int64_t *a3)
{
    struct { uint64_t v; } w_v1;

    w_v1.v = (*a3 - *a1) >> 6;
    BSTArray_RemoveFast_4(a1,w_v1.v & 0xffffffff,1);
    if ((int)a1[2] == 0) {
        *a2 = 0;
        return a2;
    }
    *a2 = (w_v1.v & 0xffffffff) * 0x40 + *a1;
    return a2;
}
}   // namespace f4m_141ae8510

// @f4 0x141ae8570
// BSTArray<`anonymous namespace'::PendingAudioIO,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141ae8580 {
extern void BSTArray_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_4(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x40);
    base->size -= count;
}
}   // namespace f4m_141ae8580

// @f4 0x141ae85f0
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141ae8600 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_141ae8600

// @f4 0x141ae8670
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1159
namespace f4m_141ae8680 {
struct UnkMap_141ae8680
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_141ae8680* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_141ae8680* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141ae8680

// @f4 0x141ae86c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:1159
namespace f4m_141ae86d0 {
struct UnkMap_141ae86d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_141ae86d0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_2(UnkMap_141ae86d0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141ae86d0

// @f4 0x141ae8710
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1159
namespace f4m_141ae8720 {
struct UnkMap_141ae8720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_5(UnkMap_141ae8720* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_3(UnkMap_141ae8720* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_5(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141ae8720

// @f4 0x141ae8760
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:1159
namespace f4m_141ae8770 {
struct HashMap_141ae8770
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_6(HashMap_141ae8770* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_4(HashMap_141ae8770* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_6(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae8770

// @f4 0x141ae87b0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1159
namespace f4m_141ae87c0 {
struct HashMap_141ae87c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_7(HashMap_141ae87c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_5(HashMap_141ae87c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_7(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae87c0

// @f4 0x141ae8800
// BSTList<BSGameSound *,BSTListHeapAllocator>::RemoveLast   bstlist.inl:946
namespace f4m_141ae8810 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_141ae8810 {
    Node_141ae8810* prev;
    Node_141ae8810* next;
};

extern "C" void BSTList_RemoveLast(void* self)
{
    Node_141ae8810* node = *reinterpret_cast<Node_141ae8810**>(static_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 8);
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = nullptr;
    node->prev = nullptr;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
}
}   // namespace f4m_141ae8810

// @f4 0x141ae8860
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141ae8870 {
struct PoolBlock_141ae8870
{
    void* items[32];
    PoolBlock_141ae8870* next;
};

struct BlockPool_141ae8870
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_141ae8870** tailLink;
    PoolBlock_141ae8870* current;
    PoolBlock_141ae8870* freeList;
    void** cursor;
    PoolBlock_141ae8870* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_141ae8870* pool, size_t size);

void** BSTObjectArena_Reserve_2(BlockPool_141ae8870* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_141ae8870* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_141ae8870*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_141ae8870));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141ae8870

// @f4 0x141ae8930
// `anonymous namespace'::VolumeFadeDesc::Reset   bsaudiomanager.cpp:370
namespace f4m_141ae8940 {
struct Target
{
    uint8_t unknown000[8];
    void* unknown008;
    float unknown010;
    float unknown014;
    float unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
};

void VolumeFadeDesc_Reset(Target* object, float first, float second, uint16_t countA, uint16_t countB, uint16_t countC, float threshold)
{
    object->unknown010 = first;
    object->unknown008 = nullptr;
    object->unknown020 = 0;
    object->unknown024 = 0;
    uint16_t primaryCount = countB;
    object->unknown014 = second;
    object->unknown018 = first;
    object->unknown01c = countA;
    if (primaryCount == 0)
        return;
    uint16_t extraCount = countC;
    uint32_t sum = (uint32_t)primaryCount + (uint32_t)countA;
    uint32_t total;
    if (extraCount != 0)
        total = (uint32_t)extraCount + sum;
    else
        total = (uint32_t)countA + sum;
    object->unknown020 = sum;
    object->unknown024 = total;
    if (threshold >= 0.0f)
        object->unknown018 = threshold;
}
}   // namespace f4m_141ae8940

// @f4 0x141ae89a0
// BSAudioManagerThread::Resume   bsaudiomanager.cpp:1063
namespace f4m_141ae89b0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

// src: reasoned layout: a semaphore handle at +0x50 and a flag at +0x61
struct Object_141ae89b0 {
    char unk00[0x50];
    void* semaphore;   // 50
    char unk58[9];
    bool waiting;      // 61
};

// src: Windows import (ReleaseSemaphore); releases the semaphore once when the flag is set. Name unknown.
void BSAudioManagerThread_Resume(const Object_141ae89b0* object)
{
    if (object->waiting) {
        ReleaseSemaphore(object->semaphore, 1, 0);
    }
}
}   // namespace f4m_141ae89b0

// @f4 0x141ae89c0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_141ae89d0 {
// BSTScatterTableDefaultKVStorage_Set
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Shared_141ae89d0
{
    volatile long refCount;
};

struct SharedPtr_141ae89d0
{
    Shared_141ae89d0* ptr;

    SharedPtr_141ae89d0& operator=(const SharedPtr_141ae89d0& other)
    {
        Shared_141ae89d0* incoming = other.ptr;
        Shared_141ae89d0* old = ptr;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            ptr = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                ((MemoryManager*)&DAT_1438cc980)->Deallocate(old, false);
            }
        }
        return *this;
    }
};

struct Holder_141ae89d0
{
    int value;
    SharedPtr_141ae89d0 shared;
};

void BSTScatterTableDefaultKVStorage_Set(Holder_141ae89d0* self, const int& value, const SharedPtr_141ae89d0& source)
{
    self->value = value;
    self->shared = source;
}
}   // namespace f4m_141ae89d0

// @f4 0x141ae8a30
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_141ae8a40 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* pState);

struct Ref_141ae8a40 {
    volatile long refCount;
};

struct SmartPtr_141ae8a40 {
    Ref_141ae8a40* ptr;

    SmartPtr_141ae8a40& operator=(const SmartPtr_141ae8a40& rhs) {
        Ref_141ae8a40* r = rhs.ptr;
        Ref_141ae8a40* old = ptr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->refCount);
            }
            ptr = r;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair_141ae8a40 {
    uint32_t val;
    uint32_t unk04;
    SmartPtr_141ae8a40 ptr;
};

void target_141ae8a40(Pair_141ae8a40* self, const Pair_141ae8a40& rhs) {
    self->val = rhs.val;
    self->ptr = rhs.ptr;
}
}   // namespace f4m_141ae8a40

// @f4 0x141ae8aa0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_141ae8ab0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct SharedData
{
    long refCount;  // 00
};

class SharedDataPtr
{
public:
    SharedDataPtr& operator=(const SharedDataPtr& a_rhs)
    {
        SharedData* newData = a_rhs.data;
        SharedData* oldData = data;
        if (newData != oldData) {
            if (newData) {
                _InterlockedIncrement(&newData->refCount);
            }
            data = newData;
            if (oldData && _InterlockedDecrement(&oldData->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(oldData, false);
            }
        }
        return *this;
    }

private:
    SharedData* data;  // 00
};

struct KeyedHandle
{
    uint32_t key;         // 00
    SharedDataPtr data;   // 08

    void BSTScatterTableDefaultKVStorage_Set_2(const uint32_t& a_key, const SharedDataPtr& a_data);
};

void KeyedHandle::BSTScatterTableDefaultKVStorage_Set_2(const uint32_t& a_key, const SharedDataPtr& a_data)
{
    key = a_key;
    data = a_data;
}
}   // namespace f4m_141ae8ab0

// @f4 0x141ae8b10
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_141ae8b20 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* pState);

struct Ref_141ae8a40 {
    volatile long refCount;
};

struct SmartPtr_141ae8a40 {
    Ref_141ae8a40* ptr;

    SmartPtr_141ae8a40& operator=(const SmartPtr_141ae8a40& rhs) {
        Ref_141ae8a40* r = rhs.ptr;
        Ref_141ae8a40* old = ptr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->refCount);
            }
            ptr = r;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair_141ae8a40 {
    uint32_t val;
    uint32_t unk04;
    SmartPtr_141ae8a40 ptr;
};

void BSTScatterTableDefaultKVStorage_Set_3(Pair_141ae8a40* self, const Pair_141ae8a40& rhs) {
    self->val = rhs.val;
    self->ptr = rhs.ptr;
}
}   // namespace f4m_141ae8b20

// @f4 0x141ae8c40
// BSTScatterTableDefaultKVStorage<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_141ae8c50 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* pState);

struct Ref_141ae8a40 {
    volatile long refCount;
};

struct SmartPtr_141ae8a40 {
    Ref_141ae8a40* ptr;

    SmartPtr_141ae8a40& operator=(const SmartPtr_141ae8a40& rhs) {
        Ref_141ae8a40* r = rhs.ptr;
        Ref_141ae8a40* old = ptr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->refCount);
            }
            ptr = r;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair_141ae8a40 {
    uint32_t val;
    uint32_t unk04;
    SmartPtr_141ae8a40 ptr;
};

void BSTScatterTableDefaultKVStorage_Set_4(Pair_141ae8a40* self, const Pair_141ae8a40& rhs) {
    self->val = rhs.val;
    self->ptr = rhs.ptr;
}
}   // namespace f4m_141ae8c50

// @f4 0x141ae8cb0
// BSTScatterTableDefaultKVStorage<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_141ae8cc0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct SharedData_141ae8cc0
{
    long refCount;  // 00
};

class SharedDataPtr_141ae8cc0
{
public:
    SharedDataPtr_141ae8cc0& operator=(const SharedDataPtr_141ae8cc0& a_rhs)
    {
        SharedData_141ae8cc0* newData = a_rhs.data;
        SharedData_141ae8cc0* oldData = data;
        if (newData != oldData) {
            if (newData) {
                _InterlockedIncrement(&newData->refCount);
            }
            data = newData;
            if (oldData && _InterlockedDecrement(&oldData->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(oldData, false);
            }
        }
        return *this;
    }

private:
    SharedData_141ae8cc0* data;  // 00
};

struct KeyedHandle_141ae8cc0
{
    uint32_t key;         // 00
    SharedDataPtr_141ae8cc0 data;   // 08

    void BSTScatterTableDefaultKVStorage_Set_5(const uint32_t& a_key, const SharedDataPtr_141ae8cc0& a_data);
};

void KeyedHandle_141ae8cc0::BSTScatterTableDefaultKVStorage_Set_5(const uint32_t& a_key, const SharedDataPtr_141ae8cc0& a_data)
{
    key = a_key;
    data = a_data;
}
}   // namespace f4m_141ae8cc0

// @f4 0x141ae8e60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_141ae8e70 {
struct ScatterEntry
{
    uint32_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_14(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_141ae8e70

// @f4 0x141ae8fb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_141ae8fc0 {
struct ScatterEntry
{
    uint32_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_141ae8fc0

// @f4 0x141ae9100
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_141ae9110 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_16(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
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
}   // namespace f4m_141ae9110

// @f4 0x141ae9250
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:370
namespace f4m_141ae9260 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_17(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141ae9260

// @f4 0x141ae93e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:370
namespace f4m_141ae93f0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_18(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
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
}   // namespace f4m_141ae93f0

// @f4 0x141ae9530
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:370
namespace f4m_141ae9540 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_19(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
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
}   // namespace f4m_141ae9540

// @f4 0x141ae9680
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultH   bstscattertable.h:370
namespace f4m_141ae9690 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_20(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_7(table, entries);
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
}   // namespace f4m_141ae9690

// @f4 0x141ae97d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:370
namespace f4m_141ae97e0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_8(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_21(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_8(table, entries);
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
}   // namespace f4m_141ae97e0

// @f4 0x141ae9920
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:370
namespace f4m_141ae9930 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_9(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_22(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_9(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141ae9930

// @f4 0x141ae9a70
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:370
namespace f4m_141ae9a80 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_10(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_23(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_10(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141ae9a80

// @f4 0x141ae9bc0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:370
namespace f4m_141ae9bd0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_11(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_24(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_11(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141ae9bd0

// @f4 0x141ae9d10
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:370
namespace f4m_141ae9d20 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_25(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141ae9d20

// @f4 0x141ae9eb0
// BSTScatterTableKernel<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:370
namespace f4m_141ae9ec0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_12(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_26(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_12(table, entries);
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
}   // namespace f4m_141ae9ec0

// @f4 0x141aea000
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_141aea010 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_141aea010

// @f4 0x141aea120
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_141aea130 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141aea130* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_141aea130* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_14(HashMap_141aea130* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_141aea130

// @f4 0x141aea1b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1077
namespace f4m_141aea1c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea1c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_141aea1c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_141aea1c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_15(HashMap_141aea1c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_141aea1c0

// @f4 0x141aea240
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_141aea250 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea250
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_141aea250* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_141aea250* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_16(HashMap_141aea250* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_141aea250

// @f4 0x141aea2d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,`anonymous namespace'::SndCallbackEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocat   bstscattertable.h:1077
namespace f4m_141aea2e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea2e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_141aea2e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_141aea2e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_17(HashMap_141aea2e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_141aea2e0

// @f4 0x141aea360
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1077
namespace f4m_141aea370 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea370
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_7(HashMap_141aea370* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_6(HashMap_141aea370* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_18(HashMap_141aea370* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_6(map);
    }
}
}   // namespace f4m_141aea370

// @f4 0x141aea3f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1077
namespace f4m_141aea400 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea400
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_8(HashMap_141aea400* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_7(HashMap_141aea400* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_19(HashMap_141aea400* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_8(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_7(map);
    }
}
}   // namespace f4m_141aea400

// @f4 0x141aea480
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1077
namespace f4m_141aea490 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea490
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_9(HashMap_141aea490* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_8(HashMap_141aea490* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_20(HashMap_141aea490* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_9(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_8(map);
    }
}
}   // namespace f4m_141aea490

// @f4 0x141aea510
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1077
namespace f4m_141aea520 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea520
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_10(HashMap_141aea520* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_9(HashMap_141aea520* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_21(HashMap_141aea520* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_10(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_9(map);
    }
}
}   // namespace f4m_141aea520

// @f4 0x141aea5a0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundCategory *,BSTSmartPointer<`anonymous namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:1077
namespace f4m_141aea5b0 {
struct HashMap_141aea5b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_11(HashMap_141aea5b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_10(HashMap_141aea5b0* map);

void BSTScatterTableBase_SetAtImpl_22(HashMap_141aea5b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_11(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_10(map);
}
}   // namespace f4m_141aea5b0

// @f4 0x141aea630
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1077
namespace f4m_141aea640 {
struct HashMap_141aea640
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_141aea640* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_11(HashMap_141aea640* map);

void BSTScatterTableBase_SetAtImpl_23(HashMap_141aea640* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_11(map);
}
}   // namespace f4m_141aea640

// @f4 0x141aea6c0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:1077
namespace f4m_141aea6d0 {
struct MapEntry
{
    const void* key;
    void* value;
    MapEntry* next;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;

    bool BSTScatterTableKernel_SetAt(MapEntry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl_24(const void* const& key, void* const& value);
};

void PointerTable::BSTScatterTableBase_SetAtImpl_24(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_2(&hashValue, key, 0);
    const uint32_t hash = hashValue;

    bool inserted;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, &inserted))
    {
        BSTScatterTableBase_Rehash();
    }
}
}   // namespace f4m_141aea6d0

// @f4 0x141aea750
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1077
namespace f4m_141aea760 {
struct HashMap_141aea760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_12(HashMap_141aea760* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_12(HashMap_141aea760* map);

void BSTScatterTableBase_SetAtImpl_25(HashMap_141aea760* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_12(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_12(map);
}
}   // namespace f4m_141aea760

// @f4 0x141aea7e0
// BSTScatterTableBase<BSTScatterTableTraits<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:1077
namespace f4m_141aea7f0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea7f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_13(HashMap_141aea7f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_13(HashMap_141aea7f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_26(HashMap_141aea7f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_13(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_13(map);
    }
}
}   // namespace f4m_141aea7f0

// @f4 0x141aeabb0
// BSSoundMessage::SetSPData   bssoundmessage.h:66
namespace f4m_141aeabc0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141aeabc0_6e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t NiObjectGarbage_Add(uint64_t);
class DispatchInterface141aeabc0_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSSoundMessage_SetSPData(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value151 == 0)) {
        outputValue1 = value151;
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value151)->value);
        NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value491 = outputValue1;
        if (!(value491 == 0)) {
            const uint32_t atomicValue591 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value491)->value));
            if (!(atomicValue591 != 0)) {
                const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value491);
                reinterpret_cast<DispatchInterface141aeabc0_44*>(value491)->Invoke();
            }
        }
    }
    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value711 == value751) {
        return value751;
    } else {
        if (!(value751 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value751)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value751;
        if (value711 == 0) {
            return value751;
        } else {
            const uint32_t atomicValue1011 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value711)->value));
            if (atomicValue1011 != 0) {
                return value751;
            } else {
                const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value711);
                const uint64_t callResult1101 = reinterpret_cast<DispatchInterface141aeabc0_6e*>(value711)->Invoke();
                return callResult1101;
            }
        }
    }
}
}   // namespace f4m_141aeabc0

// @f4 0x141aeae00
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount> >::SetValue   bstscattertable.h:1617
namespace f4m_141aeae10 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableDefaultKVStorage_SetValue(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeae10

// @f4 0x141aeaeb0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount> >::SetValue   bstscattertable.h:1617
namespace f4m_141aeaec0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableDefaultKVStorage_SetValue_2(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeaec0

// @f4 0x141aeafa0
// BSTScatterTableDefaultKVStorage<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount> >::SetValue   bstscattertable.h:1617
namespace f4m_141aeafb0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableDefaultKVStorage_SetValue_3(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeafb0

// @f4 0x141aeb050
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141aeb060 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_SetValue(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeb060

// @f4 0x141aeb100
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<`anonymous namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141aeb110 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_SetValue_2(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_141aeb110

// @f4 0x141aeb1f0
// BSTScatterTableEntry<enum BSISoundCategoryUtils::FadeType,BSTSmartPointer<`anonymous namespace'::CategoryFadeDesc,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141aeb200 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct SharedBuffer
{
    long referenceCount;
};

struct BufferReference
{
    SharedBuffer* buffer;
};

struct BufferBinding
{
    void* owner;
    BufferReference activeBuffer;

    void BSTScatterTableEntry_SetValue_3(const BufferReference& newBuffer);
};

void BufferBinding::BSTScatterTableEntry_SetValue_3(const BufferReference& newBuffer)
{
    SharedBuffer* replacement = newBuffer.buffer;
    SharedBuffer* previous = activeBuffer.buffer;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);

        activeBuffer.buffer = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
        }
    }
}
}   // namespace f4m_141aeb200

// @f4 0x141aeb2b0
// BSTBTreePolicy<BSGameSound *,BSGameSound *,BSTScrapSet<BSGameSound *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_141aeb2c0 {
struct Entry;

void BSTBTreePolicy_ShiftRight(Entry** entries, uint32_t first, uint32_t last)
{
    const uint32_t count = last - first;
    if (count != 0)
    {
        const size_t index = first;
        const size_t bytes = count * sizeof(*entries);
        Entry** source = entries + index;
        memmove_s(source + 1, bytes, source, bytes);
        memmove_s(entries + (index + 8), bytes, entries + (index + 7), bytes);
    }
}
}   // namespace f4m_141aeb2c0

// @f4 0x141aeb320
// `anonymous namespace'::ShouldCache   bsaudiomanager.cpp:1843
namespace f4m_141aeb330 {
// An owned sub-object with a virtual getter and a flag word at +0xC.
struct Unk141aeb330Inner
{
	virtual void Unk00();
	virtual unsigned int Unk08();
	int unk08;
	unsigned int flags;
};

struct Unk141aeb330Obj
{
	char pad00[0x68];
	Unk141aeb330Inner* unk68;
	char pad70[0x94 - 0x70];
	unsigned char flags94;
	char pad95[0xbe - 0x95];
	unsigned char unkBE;
};

// True when obj is set, its sub-object (if flagged) does not exceed limit, bit 0x80 at +0x94 is clear and +0xBE is at most 0x80.
bool ShouldCache_f(Unk141aeb330Obj* obj, unsigned int limit)
{
	if (obj) {
		Unk141aeb330Inner* inner = obj->unk68;
		if (!inner || !(inner->flags & 0x3000000) || inner->Unk08() <= limit) {
			if (!(obj->flags94 & 0x80) && obj->unkBE <= 0x80)
				return true;
		}
	}
	return false;
}
}   // namespace f4m_141aeb330

// @f4 0x141aeb380
// BSAudioManagerThread::Suspend   bsaudiomanager.cpp:1054
namespace f4m_141aeb390 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Worker_141aeb390 {
    char unk00[0x50];
    void* done;        // 50
    void* wake;        // 58
    char unk60;        // 60
    bool waiting;      // 61
};

// src: Windows import (ReleaseSemaphore, WaitForSingleObject); wakes the worker and waits until it signals done. Name unknown.
void BSAudioManagerThread_Suspend(Worker_141aeb390* worker)
{
    worker->waiting = true;
    ReleaseSemaphore(worker->wake, 1, 0);
    WaitForSingleObject(worker->done, 0xffffffff);
    worker->waiting = false;
}
}   // namespace f4m_141aeb390

// @f4 0x141aeb400
// BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_141aeb410 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_2(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_2(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141aeb410

// @f4 0x141aeb6e0
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141aeb6f0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_141aeb6f0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141aeb6f0

// @f4 0x141aeb750
// BSTObjectArena<BSGameSound *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141aeb760 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141aeb760

// @f4 0x142aeb2d0
// `anonymous namespace'::`dynamic initializer for 'CacheSpinLock''   bsaudiomanager.cpp:724
namespace f4m_142aeb2e0 {
extern uint32_t DAT_145b0d384;

void init_CacheSpinLock()
{
    DAT_145b0d384 = 0;
}
}   // namespace f4m_142aeb2e0

// @f4 0x142aeb2e0
// `anonymous namespace'::`dynamic initializer for 'CallBackMap''   bsaudiomanager.cpp:1005
namespace f4m_142aeb2f0 {
void destroy_CallBackMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CallBackMap()
{
    atexit_f(destroy_CallBackMap);
}
}   // namespace f4m_142aeb2f0

// @f4 0x142aeb2f0
// `anonymous namespace'::`dynamic initializer for 'CategoryChangeCrossfadeM''   bsaudiomanager.cpp:556
namespace f4m_142aeb300 {
void destroy_CategoryChangeCrossfadeM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CategoryChangeCrossfadeM()
{
    atexit_f(destroy_CategoryChangeCrossfadeM);
}
}   // namespace f4m_142aeb300

// @f4 0x142aeb300
// `anonymous namespace'::`dynamic initializer for 'CategoryFadeMap''   bsaudiomanager.cpp:514
namespace f4m_142aeb310 {
void destroy_CategoryFadeMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CategoryFadeMap()
{
    atexit_f(destroy_CategoryFadeMap);
}
}   // namespace f4m_142aeb310

// @f4 0x142aeb310
// `anonymous namespace'::`dynamic initializer for 'DeferredMessages''   bsaudiomanager.cpp:664
namespace f4m_142aeb320 {
void destroy_DeferredMessages();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DeferredMessages()
{
    atexit_f(destroy_DeferredMessages);
}
}   // namespace f4m_142aeb320

// @f4 0x142aeb320
// `anonymous namespace'::`dynamic initializer for 'MasterVolumeChangedEventSource''   bsaudiomanager.cpp:1008
namespace f4m_142aeb330 {
extern void *volatile DAT_145b0d390;
extern volatile uint32_t DAT_145b0d394;
extern char DAT_145b0d398;
extern char DAT_145b0d3a8;
extern char DAT_145b0d3b0;
extern char DAT_145b0d3c0;
extern char DAT_145b0d3c8;
extern char DAT_145b0d3d8;
extern bool DAT_145b0d3e0;
extern char destroy_MasterVolumeChangedEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_f(void *object);

// src: reasoned name: initializes a group of global engine objects.
void init_MasterVolumeChangedEventSource() {
  DAT_145b0d394 = 0;
  (void)DAT_145b0d390;
  BSTArrayHeapAllocator_ctor(&DAT_145b0d398);
  BSTArrayBase_ctor(&DAT_145b0d3a8);
  BSTArrayHeapAllocator_ctor(&DAT_145b0d3b0);
  BSTArrayBase_ctor(&DAT_145b0d3c0);
  BSTArrayHeapAllocator_ctor(&DAT_145b0d3c8);
  BSTArrayBase_ctor(&DAT_145b0d3d8);
  DAT_145b0d3e0 = false;
  atexit_f(&destroy_MasterVolumeChangedEventSource);
}
}   // namespace f4m_142aeb330

// @f4 0x142aeb3a0
// `anonymous namespace'::`dynamic initializer for 'MessageSpinLock''   bsaudiomanager.cpp:723
namespace f4m_142aeb3b0 {
extern uint32_t DAT_145b0d304;

void init_MessageSpinLock()
{
    DAT_145b0d304 = 0;
}
}   // namespace f4m_142aeb3b0

// @f4 0x142aeb3b0
// `anonymous namespace'::`dynamic initializer for 'MultisoundMapRWLock''   bsaudiomanager.cpp:726
namespace f4m_142aeb3c0 {
extern unsigned char DAT_145b0d480[];
void BSReadWriteLock_ctor(void*);

void init_MultisoundMapRWLock()
{
    BSReadWriteLock_ctor(DAT_145b0d480);
}
}   // namespace f4m_142aeb3c0

// @f4 0x142aeb3c0
// `anonymous namespace'::`dynamic initializer for 'NullAudioPlatform''   bsaudiomanager.cpp:194
namespace f4m_142aeb3d0 {
extern unsigned char DAT_142e09128[];
extern void* DAT_145b0d220;
void BSAudio_ctor(void*);
void atexit_f(void (*)());
void destroy_NullAudioPlatform();

void init_NullAudioPlatform()
{
    BSAudio_ctor(&DAT_145b0d220);
    DAT_145b0d220 = DAT_142e09128;
    atexit_f(destroy_NullAudioPlatform);
}
}   // namespace f4m_142aeb3d0

// @f4 0x142aeb3f0
// `anonymous namespace'::`dynamic initializer for 'NullMessageC''   bsaudiomanager.cpp:737
namespace f4m_142aeb400 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float NullMessageC_f;
extern float DAT_145c08da8;
extern float DAT_145b0d2a4;
extern float DAT_145b0d2a8;
void destroy_NullMessageC();
void atexit_f(void*);

void init_NullMessageC()
{
	float v0 = DAT_145c08da4;
	NullMessageC_f = NiPoint3_ZERO;
	float v1 = DAT_145c08da8;
	DAT_145b0d2a4 = v0;
	DAT_145b0d2a8 = v1;
	atexit_f(destroy_NullMessageC);
}
}   // namespace f4m_142aeb400

// @f4 0x142aeb430
// `anonymous namespace'::`dynamic initializer for 'OutputOverrideLock''   bsaudiomanager.cpp:725
namespace f4m_142aeb440 {
extern uint32_t DAT_145b0d404;

void init_OutputOverrideLock()
{
    DAT_145b0d404 = 0;
}
}   // namespace f4m_142aeb440

// @f4 0x142aeb440
// `anonymous namespace'::`dynamic initializer for 'PendingIOA''   bsaudiomanager.cpp:756
namespace f4m_142aeb450 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145b0d288[];
extern unsigned char DAT_145b0d298[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_PendingIOA();

void init_PendingIOA()
{
    BSTArrayHeapAllocator_ctor(DAT_145b0d288);
    BSTArrayBase_ctor(DAT_145b0d298);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145b0d288;
        BSTArrayBase_InitialReserve(DAT_145b0d298, &tmp, 0x40 - 0x30, 0x40);
    }
    atexit_f(destroy_PendingIOA);
}
}   // namespace f4m_142aeb450

// @f4 0x142aeb4a0
// `anonymous namespace'::`dynamic initializer for 'StateMapRWLock''   bsaudiomanager.cpp:722
namespace f4m_142aeb4b0 {
extern unsigned char DAT_145b0d280[];
void BSReadWriteLock_ctor(void*);

void init_StateMapRWLock()
{
    BSReadWriteLock_ctor(DAT_145b0d280);
}
}   // namespace f4m_142aeb4b0

// @f4 0x142aeb4b0
// `anonymous namespace'::`dynamic initializer for 'SyncedSeeksM''   bsaudiomanager.cpp:574
namespace f4m_142aeb4c0 {
void destroy_SyncedSeeksM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_SyncedSeeksM()
{
    atexit_f(destroy_SyncedSeeksM);
}
}   // namespace f4m_142aeb4c0

// @f4 0x142aeb4c0
// `anonymous namespace'::`dynamic initializer for 'VolumeFadeMap''   bsaudiomanager.cpp:410
namespace f4m_142aeb4d0 {
void destroy_VolumeFadeMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_VolumeFadeMap()
{
    atexit_f(destroy_VolumeFadeMap);
}
}   // namespace f4m_142aeb4d0

// @f4 0x142bfcb40
// `anonymous namespace'::`dynamic atexit destructor for 'CallBackMap''
namespace f4m_142bfcb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143841b88;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_CallBackMap() { BSTScatterTableBase_dtor_4(&DAT_143841b88); }
}   // namespace f4m_142bfcb50

// @f4 0x142bfcb50
// `anonymous namespace'::`dynamic atexit destructor for 'CategoryChangeCrossfadeM''
namespace f4m_142bfcb60 {
extern unsigned char DAT_143841b28[];
void BSTScatterTableBase_KillTable_5(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor(void*);
void BSTScatterTableKernel_NoOpFunctor_12();

void destroy_CategoryChangeCrossfadeM()
{
    BSTScatterTableBase_KillTable_5(DAT_143841b28, BSTScatterTableKernel_NoOpFunctor_12, 1);
    BSTScatterTableKernel_dtor(DAT_143841b28);
}
}   // namespace f4m_142bfcb60

// @f4 0x142bfcb80
// `anonymous namespace'::`dynamic atexit destructor for 'CategoryFadeMap''
namespace f4m_142bfcb90 {
extern unsigned char DAT_143841af8[];
void BSTScatterTableBase_KillTable_9(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_5(void*);
void BSTScatterTableKernel_NoOpFunctor_15();

void destroy_CategoryFadeMap()
{
    BSTScatterTableBase_KillTable_9(DAT_143841af8, BSTScatterTableKernel_NoOpFunctor_15, 1);
    BSTScatterTableKernel_dtor_5(DAT_143841af8);
}
}   // namespace f4m_142bfcb90

// @f4 0x142bfcbb0
// `anonymous namespace'::`dynamic atexit destructor for 'DeferredMessages''
namespace f4m_142bfcbc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d238;
void SoundMessageList_dtor(void *object);

void destroy_DeferredMessages() { SoundMessageList_dtor(&DAT_145b0d238); }
}   // namespace f4m_142bfcbc0

// @f4 0x142bfcbc0
// `anonymous namespace'::`dynamic atexit destructor for 'MasterVolumeChangedEventSource''
namespace f4m_142bfcbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d390;
void BSTEventSource_dtor(void *object);

void destroy_MasterVolumeChangedEventSource_2() { BSTEventSource_dtor(&DAT_145b0d390); }
}   // namespace f4m_142bfcbd0

// @f4 0x142bfcbd0
// `anonymous namespace'::`dynamic atexit destructor for 'NullAudioPlatform''
namespace f4m_142bfcbe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d220;
void BSAudio_dtor(void *object);

void destroy_NullAudioPlatform() { BSAudio_dtor(&DAT_145b0d220); }
}   // namespace f4m_142bfcbe0

// @f4 0x142bfcc70
// `anonymous namespace'::`dynamic atexit destructor for 'PendingIOA''
namespace f4m_142bfcc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d288;
void BSTArray_dtor_6(void *object);

void destroy_PendingIOA() { BSTArray_dtor_6(&DAT_145b0d288); }
}   // namespace f4m_142bfcc80

// @f4 0x142bfcc80
// `anonymous namespace'::`dynamic atexit destructor for 'SyncedSeeksM''
namespace f4m_142bfcc90 {
extern unsigned char DAT_143841b58[];
void BSTScatterTableBase_KillTable_17(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_2(void*);
void BSTScatterTableKernel_NoOpFunctor_13();

void destroy_SyncedSeeksM()
{
    BSTScatterTableBase_KillTable_17(DAT_143841b58, BSTScatterTableKernel_NoOpFunctor_13, 1);
    BSTScatterTableKernel_dtor_2(DAT_143841b58);
}
}   // namespace f4m_142bfcc90

// @f4 0x142bfccb0
// `anonymous namespace'::`dynamic atexit destructor for 'VolumeFadeMap''
namespace f4m_142bfccc0 {
extern unsigned char DAT_143841ac8[];
void BSTScatterTableBase_KillTable_6(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_3(void*);
void BSTScatterTableKernel_NoOpFunctor_14();

void destroy_VolumeFadeMap()
{
    BSTScatterTableBase_KillTable_6(DAT_143841ac8, BSTScatterTableKernel_NoOpFunctor_14, 1);
    BSTScatterTableKernel_dtor_3(DAT_143841ac8);
}
}   // namespace f4m_142bfccc0

// @f4 0x142bfcce0
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<BSAudio>,4,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bfccf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d4a8;
void BSTScatterTableBase_dtor_9(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor_9(&DAT_145b0d4a8); }
}   // namespace f4m_142bfccf0
