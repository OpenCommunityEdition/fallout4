#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141349810
// GameScript::QuestCallbackMgr::~QuestCallbackMgr   bgsgamescriptquestcallbackmgr.cpp:630
namespace f4m_141349820 {
uint64_t TESObjectREFR_Events_UnregisterForQuestStageItemDone();
uint64_t TESObjectREFR_Events_UnregisterForQuestStartStop(uint64_t);
uint64_t TESObjectREFR_Events_UnregisterForEventProcessed(uint64_t);
uint64_t BSTScatterTableBase_KillTable(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_2(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_3(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_142d90f70[];
extern unsigned char DAT_142d90f88[];
extern unsigned char DAT_142d90fa0[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_2[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_3[];
extern unsigned char DAT_142d42448[];
extern unsigned char DAT_142d90f58[];
extern unsigned char DAT_142d04548[];
extern uint64_t DAT_145adcff0;

uint64_t GameScript_QuestCallbackMgr_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d90f70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d90f88);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d90fa0);
    TESObjectREFR_Events_UnregisterForQuestStageItemDone();
    TESObjectREFR_Events_UnregisterForQuestStartStop(arg1 + 0x8);
    TESObjectREFR_Events_UnregisterForEventProcessed(arg1 + 0x10);
    BSTScatterTableBase_KillTable(arg1 + 0xa0, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor), 1);
    BSTScatterTableBase_KillTable_2(arg1 + 0x68, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_2), 1);
    BSTScatterTableBase_KillTable_3(arg1 + 0x30, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_3), 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d42448);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d90f58);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d04548);
    DAT_145adcff0 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d04548);
}
}   // namespace f4m_141349820

// @f4 0x14134b740
// GameScript::`anonymous namespace'::ScriptWithStage::Load   bgsgamescriptquestcallbackmgr.cpp:74
namespace f4m_14134b750 {
// src: PC_PDB_2019 0x14134b750

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
extern GameVM* DAT_1458d3308; // GameVM::pinstanceS

namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const; // slot 4
    template <class T> BSStorageDefs::ErrorCode Load(T& arValue) const
    {
        T kTmp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), (char*)&kTmp);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kTmp;
        return eResult;
    }
    BSStorageDefs::ErrorCode Load(bool& arValue) const
    {
        unsigned char cValue = 0;
        unsigned char cTmp;
        BSStorageDefs::ErrorCode eResult = Read(1, (char*)&cTmp);
        if (eResult == BSStorageDefs::kSuccess)
            cValue = cTmp;
        arValue = cValue != 0;
        return eResult;
    }
};

namespace GameScript {
namespace {

class ScriptWithStage
{
public:
    bool Load(const BSStorage& akStorage);
    bool bFlag;                                       // +0x00
    unsigned int uiA;                                 // +0x04
    unsigned int uiB;                                 // +0x08
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;  // +0x10
};

bool ScriptWithStage::Load(const BSStorage& akStorage)
{
    spVM = DAT_1458d3308->spVM;
    if (akStorage.Load(bFlag) != BSStorageDefs::kSuccess)
        return false;
    if (akStorage.Load(uiA) != BSStorageDefs::kSuccess)
        return false;
    if (akStorage.Load(uiB) != BSStorageDefs::kSuccess)
        return false;
    return true;
}

}
}
}   // namespace f4m_14134b750

// @f4 0x14134bc30
// GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts::Save   bgsgamescriptquestcallbackmgr.cpp:204
namespace f4m_14134bc40 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pPos;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// A hash map from a key to a value: entries are 16 bytes, a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap<unsigned int,bool>, 48 bytes; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x04
        Entry* pNext;     // 0x08
    };

    class const_iterator
    {
    public:
        const_iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        const_iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        const Entry* operator->() const { return pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    unsigned int size() const { return uiCapacity - uiFree; }

    const_iterator begin() const
    {
        const_iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }

    const_iterator end() const
    {
        const_iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        const_iterator it = begin();
        const const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
            eResult = arFunctor(it->key, it->value);
        return eResult;
    }

    unsigned __int64 uiPad00;   // 0x00
    unsigned int uiPad08;       // 0x08
    unsigned int uiCapacity;    // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiGood;        // 0x14
    const Entry* pSentinel;     // 0x18
    unsigned __int64 uiPad20;   // 0x20
    Entry* pEntries;            // 0x28
};

namespace GameScript
{
    struct SuspendedScript;

    bool SaveSuspendedScriptArray(BSStorage& arStorage, const BSTArray<SuspendedScript>& arArray);

    namespace
    {
        // Writes each finished item and whether it is done; remembers whether every write worked.
        struct SaveItemsDoneFunctor
        {
            SaveItemsDoneFunctor(BSStorage& arStorage) : bSuccess(true), pStorage(&arStorage) {}

            BSContainer::ForEachResult operator()(unsigned int auiItem, bool abDone);

            bool bSuccess;          // 0x00
            BSStorage* pStorage;    // 0x08
        };

        // src: PC_PDB_2019 (WaitingOnQuestStageItemScripts; layout from its use)
        class WaitingOnQuestStageItemScripts
        {
        public:
            bool Save(BSStorage& arkStorage) const;

            char cData00[8];
            BSTArray<SuspendedScript> SuspendedScripts;   // 0x08
            BSTHashMap<unsigned int, bool> ItemsDone;     // 0x20
            unsigned int uiStage;                         // 0x50 (name assumed)
        };

        // Saves the waiting scripts, which items are done, and the stage.
        // src: PC_PDB_2019 0x14134bc40
        bool WaitingOnQuestStageItemScripts::Save(BSStorage& arkStorage) const
        {
            if (SaveSuspendedScriptArray(arkStorage, SuspendedScripts))
            {
                const unsigned int uiCount = ItemsDone.size();
                if (arkStorage.WriteValue(uiCount) == BSStorageDefs::kSuccess)
                {
                    SaveItemsDoneFunctor kfunctor(arkStorage);
                    ItemsDone.ForEach(kfunctor);
                    if (!kfunctor.bSuccess || arkStorage.Write(uiStage) != BSStorageDefs::kSuccess)
                        return false;
                    return true;
                }
            }
            return false;
        }
    }
}
}   // namespace f4m_14134bc40

// @f4 0x14134bd80
// GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts::Load   bgsgamescriptquestcallbackmgr.cpp:221
namespace f4m_14134bd90 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    // Reads into raw storage first, so a failed read leaves the destination alone.
    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        __declspec(align(8)) uint8_t aucBuffer[sizeof(T)];
        const BSStorageDefs::ErrorCode eResult = Read(sizeof(T), aucBuffer);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = *reinterpret_cast<T*>(aucBuffer);
        return eResult;
    }
    BSStorageDefs::ErrorCode Read(bool& arValue) const
    {
        uint8_t ucValue;
        const BSStorageDefs::ErrorCode eResult = Read(sizeof(ucValue), &ucValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = ucValue != 0;
        return eResult;
    }

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct NoOpPreviousValueFunctor
{
};

// The insert and the rehash of BSTScatterTable<unsigned int, bool>.
bool BSTScatterTableKernel_SetAt(void* apTable, void* apEntries, unsigned int auiHash, const unsigned int* apKey, const bool* apValue,
                   const NoOpPreviousValueFunctor* apFunctor);
void BSTScatterTableBase_Rehash(void* apTable);

// Which items of which quest stage are done: BSTScatterTable<unsigned int, bool>.
struct ItemsDoneTable
{
    uint8_t unknown000[0x20];
    void* pEntries;

    // Adds or replaces an entry, growing the table until the entry fits.
    void SetAt(unsigned int auiHashKey, const unsigned int& arKey, const bool& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, auiHashKey, 0);
        const unsigned int uiHash = uiCRC;
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt(this, pEntries, uiHash, &arKey, &arValue, &kFunctor))
            BSTScatterTableBase_Rehash(this);
    }
};

bool GameScript_LoadSuspendedScriptArray(const BSStorage& akStorage, void* apScripts);

namespace GameScript
{
    namespace
    {
        struct WaitingOnQuestStageItemScripts
        {
            uint8_t unknown000[8];
            uint8_t kScripts[0x20];
            ItemsDoneTable kItemsDone;
            unsigned int uiItemsLeft;

            bool Load(BSStorage const& akStorage);
        };

        // Reads back the waiting scripts, the state of each stage item and the number of items left.
        // src: PC_PDB_2019 0x14134bd90
        bool WaitingOnQuestStageItemScripts::Load(BSStorage const& akStorage)
        {
            unsigned int uiNumItems = 0;
            unsigned int uistageNum;
            bool bSuccess;
            if (GameScript_LoadSuspendedScriptArray(akStorage, kScripts) && akStorage.Read(uiNumItems) == BSStorageDefs::kSuccess)
                bSuccess = true;
            else
                bSuccess = false;

            for (unsigned int uiIndex = 0; uiIndex < uiNumItems && bSuccess; ++uiIndex)
            {
                unsigned int uiKey;
                bool bItemDone;
                bSuccess = akStorage.Read(uistageNum) == BSStorageDefs::kSuccess &&
                           (uiKey = uistageNum, akStorage.Read(bItemDone) == BSStorageDefs::kSuccess);
                if (bSuccess)
                    kItemsDone.SetAt(uistageNum, uiKey, bItemDone);
            }

            if (bSuccess && akStorage.Read(uiItemsLeft) == BSStorageDefs::kSuccess)
                return true;
            return false;
        }
    }
}
}   // namespace f4m_14134bd90

// @f4 0x14134bf30
// <lambda_9e2af23db2933c55cf8e6bebb29c49af>::operator()   bgsgamescriptquestcallbackmgr.cpp:152
namespace f4m_14134bf40 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// A hash table from a number to a flag, with its entries kept in one block.
class FlagTable {
public:
    struct Entry;
    struct NoOpPreviousValueFunctor {
    };

    bool BSTScatterTableKernel_SetAt(Entry* apEntries, unsigned int auiHash, const unsigned int& akKey, const bool& akValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash();

    static unsigned int GetHash(const unsigned int& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }

    void SetAt(const unsigned int& akKey, const bool& akValue)
    {
        const unsigned int uiHash = GetHash(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt(m_pEntries, uiHash, akKey, akValue, kFunctor)) {
            BSTScatterTableBase_Rehash();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* m_pEntries;
};

// The object the callback belongs to.
struct CallbackOwner {
    char unk00[0x28];
    FlagTable m_Flags;
    unsigned int m_uiCount;
};

// What is visited; only the byte used as the key is named.
struct VisitedItem {
    char unk00[0x15];
    unsigned char m_ucIndex;
};

// Stands for the unnamed function object of the game: counts the item and records its index with the flag off.
struct RecordItemFunctor {
    int operator()(const VisitedItem* apItem) const;

    CallbackOwner* m_pOwner;
};

// src: PC_PDB_2019 0x14134bf40
int RecordItemFunctor::operator()(const VisitedItem* apItem) const
{
    ++m_pOwner->m_uiCount;
    m_pOwner->m_Flags.SetAt(apItem->m_ucIndex, false);
    return 1;
}
}   // namespace f4m_14134bf40

// @f4 0x14134c190
// GameScript::QuestMgrInternal::WaitingOnQuestStartScripts::Save   bgsgamescriptquestcallbackmgr.cpp:403
namespace f4m_14134c1a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aData)
	{
		BSStorageDefs::ErrorCode eResult;
		if (UseStreamBuffer && upStreamBuffer)
		{
			eResult = BSStorage_PrepareStreamBuffer(sizeof(T));
			if (eResult == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			eResult = Write(sizeof(T), &aData);
		return eResult;
	}

protected:
	BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	namespace QuestMgrInternal
	{
		struct ScriptWithStage_14134b5e0
		{
			bool GameScript_ScriptWithStage_Save(BSStorage& arStorage) const;

			char pad[0x18];
		};

		struct ScriptIterator
		{
			ScriptIterator(ScriptWithStage_14134b5e0* ap) : p(ap) {}
			bool operator!=(const ScriptIterator& o) const { return p != o.p; }
			void operator++() { ++p; }
			ScriptWithStage_14134b5e0& operator*() const { return *p; }
			ScriptWithStage_14134b5e0* p;
		};

		struct ScriptArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			ScriptIterator begin() const { return ScriptIterator(!size ? 0 : (ScriptWithStage_14134b5e0*)data); }
			ScriptIterator end() const { return ScriptIterator(!size ? 0 : (ScriptWithStage_14134b5e0*)data + size); }
		};

		__forceinline bool SaveScripts(const ScriptArray& arArray, BSStorage& arStorage)
		{
			bool bSaved = true;
			ScriptIterator it = arArray.begin();
			ScriptIterator itEnd = arArray.end();
			if (it != itEnd)
			{
				bSaved = true;
				do
				{
					if (!(*it).GameScript_ScriptWithStage_Save(arStorage))
					{
						bSaved = false;
						break;
					}
					++it;
				} while (it != itEnd);
			}
			return bSaved;
		}
		class WaitingOnProcessEventScripts
		{
		public:
			bool Save_14134c1a0(BSStorage& arkStorage) const;

			unsigned int uiRefCount;
			ScriptArray kScripts;
		};

		// src: PC_PDB_2019 0x14134c1a0 (Game/Script/EventHandlers/BGSGameScriptQuestCallbackMgr.cpp)
		bool WaitingOnProcessEventScripts::Save_14134c1a0(BSStorage& arkStorage) const
		{
			bool bResult = arkStorage.WriteData(kScripts.size) == BSStorageDefs::kSuccess;
			if (bResult)
				bResult = SaveScripts(kScripts, arkStorage);
			return bResult;
		}
	}
}
}   // namespace f4m_14134c1a0

// @f4 0x14134c830
// GameScript::QuestMgrInternal::WaitingOnQuestStageScripts::Save   bgsgamescriptquestcallbackmgr.cpp:513
namespace f4m_14134c840 {
// The growable byte buffer owned by a stream.  src: the vtable layout in the executable
struct StreamBuffer {
    uint8_t* begin;   // +0x00
    uint8_t* end;     // +0x08
    uint8_t* pos;     // +0x10
};

struct Stream;

struct StreamVtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t (*write)(Stream* self, uint32_t size, void* data);  // +0x28
};

struct Stream {
    StreamVtbl* vtbl;     // +0x00
    uint32_t unk08;
    uint32_t unk0C;
    StreamBuffer* buffer; // +0x10
    bool flag18;          // +0x18
};

// The per-context record that tracks pending writes.  src: modding community
struct WriteRecord {
    uint32_t field00;   // +0x00
    uint32_t field04;   // +0x04
    uint32_t field08;   // +0x08
    uint32_t field0C;   // +0x0C
    uint32_t field10;   // +0x10
    uint32_t field14;   // +0x14
    uint32_t field18;   // +0x18
    uint32_t field1C;   // +0x1C
    void* entries;      // +0x20
};

struct WriteContext {
    uint64_t unk00;
    uint64_t unk08;
    WriteRecord record; // +0x10
};

struct NotifyArgs {
    bool flag0;     // +0x00
    bool flag1;     // +0x01
    uint16_t unk02;
    uint32_t unk04;
    Stream* stream; // +0x08
};

uint32_t BSStorage_PrepareStreamBuffer(Stream* stream, uint32_t size);
uint32_t BSTScatterTableBase_ForEachImpl(WriteRecord* record, NotifyArgs* args);

bool QuestMgrInternal_WaitingOnQuestStageScripts_Save(WriteContext* ctx, Stream* stream) {
    WriteRecord* rec = &ctx->record;
    uint32_t value = rec->field04 - rec->field08;
    uint32_t r;

    if (stream->flag18 && stream->buffer) {
        r = BSStorage_PrepareStreamBuffer(stream, 4);
        if (r == 0) {
            StreamBuffer* buf = stream->buffer;
            *(uint32_t*)buf->pos = value;
            buf->pos += 4;
        }
    } else {
        r = stream->vtbl->write(stream, 4, &value);
    }

    bool ok = (r == 0);
    if (ok) {
        NotifyArgs args;
        args.flag0 = true;
        args.flag1 = false;
        args.stream = stream;
        BSTScatterTableBase_ForEachImpl(rec, &args);
        ok = args.flag0;
    }
    return ok;
}
}   // namespace f4m_14134c840

// @f4 0x14134cc80
// GameScript::QuestMgrInternal::WaitingOnProcessEventScripts::Save   bgsgamescriptquestcallbackmgr.cpp:592
namespace f4m_14134cc90 {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aData)
	{
		BSStorageDefs::ErrorCode eResult;
		if (UseStreamBuffer && upStreamBuffer)
		{
			eResult = BSStorage_PrepareStreamBuffer(sizeof(T));
			if (eResult == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			eResult = Write(sizeof(T), &aData);
		return eResult;
	}

protected:
	BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	namespace QuestMgrInternal
	{
		struct ScriptWithStage_14134b5e0
		{
			bool GameScript_ScriptWithStage_Save(BSStorage& arStorage) const;

			char pad[0x18];
		};

		struct ScriptIterator
		{
			ScriptIterator(ScriptWithStage_14134b5e0* ap) : p(ap) {}
			bool operator!=(const ScriptIterator& o) const { return p != o.p; }
			void operator++() { ++p; }
			ScriptWithStage_14134b5e0& operator*() const { return *p; }
			ScriptWithStage_14134b5e0* p;
		};

		struct ScriptArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			ScriptIterator begin() const { return ScriptIterator(!size ? 0 : (ScriptWithStage_14134b5e0*)data); }
			ScriptIterator end() const { return ScriptIterator(!size ? 0 : (ScriptWithStage_14134b5e0*)data + size); }
		};

		__forceinline bool SaveScripts(const ScriptArray& arArray, BSStorage& arStorage)
		{
			bool bSaved = true;
			ScriptIterator it = arArray.begin();
			ScriptIterator itEnd = arArray.end();
			if (it != itEnd)
			{
				bSaved = true;
				do
				{
					if (!(*it).GameScript_ScriptWithStage_Save(arStorage))
					{
						bSaved = false;
						break;
					}
					++it;
				} while (it != itEnd);
			}
			return bSaved;
		}
		class WaitingOnProcessEventScripts
		{
		public:
			bool Save(BSStorage& arkStorage) const;

			unsigned int uiRefCount;
			ScriptArray kScripts;
		};

		// src: PC_PDB_2019 0x14134cc90 (Game/Script/EventHandlers/BGSGameScriptQuestCallbackMgr.cpp)
		bool WaitingOnProcessEventScripts::Save(BSStorage& arkStorage) const
		{
			bool bResult = arkStorage.WriteData(kScripts.size) == BSStorageDefs::kSuccess;
			if (bResult)
				bResult = SaveScripts(kScripts, arkStorage);
			return bResult;
		}
	}
}
}   // namespace f4m_14134cc90

// @f4 0x14134d630
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<<lambda_718d91b1b9efd3e7f3740e464c112dd4> >   bstarray.h:700
namespace f4m_14134d640 {
struct Item;
struct Context;

uint32_t lambda_718d91b1_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_718d91b1_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14134d640

// @f4 0x14134d6a0
// BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator>::ForEach<<lambda_9e2af23db2933c55cf8e6bebb29c49af> >   bstarray.h:712
namespace f4m_14134d6b0 {
struct Item;
struct Context;

uint32_t lambda_9e2af23d_op_call(Context* context, Item* item);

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
        result = lambda_9e2af23d_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14134d6b0

// @f4 0x14134d760
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::UnregisterAliasForEventsFunctor>   bstarray.h:676
namespace f4m_14134d770 {
struct Entry14134d770;
struct Result14134d770;
struct Manager14134d770;

extern Manager14134d770* DAT_1458d3308;

struct Source14134d770 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual Result14134d770* Create(uint32_t type, Entry14134d770* entry);
};

struct EntryArray14134d770 {
    Entry14134d770** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry14134d770** At(uint32_t index) const
    {
        Entry14134d770** entry = 0;
        if (size)
            entry = entries + index;
        return entry;
    }
};

void GameVM_UnregisterForAllEvents(Manager14134d770* manager, Result14134d770* result);

// Creates a type-0xA0 object from every entry and hands it to the manager.
uint32_t BSTArray_ForEach_3(EntryArray14134d770* array, Source14134d770** source)
{
    Entry14134d770** it = array->At(0);
    Entry14134d770** end = array->At(array->size);
    for (; it != end; ++it) {
        if (*it)
            GameVM_UnregisterForAllEvents(DAT_1458d3308, (*source)->Create(0xa0, *it));
    }
    return 1;
}
}   // namespace f4m_14134d770

// @f4 0x14134d7e0
// BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::WriteScriptsWithStageFunctor>   bstarray.h:688
namespace f4m_14134d7f0 {
struct ConditionEntry { void* object; void* data; void* context; };
struct ConditionArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct ConditionEvaluation { bool success; void* context; };
extern bool GameScript_ScriptWithStage_Save(ConditionEntry*, void*);
// src: reasoned name; visits conditions until the accumulated result fails.
int EvaluateConditionArray(ConditionArray* conditions, ConditionEvaluation* evaluation)
{
    ConditionEntry* entry = !conditions->base.size ? 0 : static_cast<ConditionEntry*>(conditions->allocator.data);
    ConditionEntry* end = !conditions->base.size ? 0 : static_cast<ConditionEntry*>(conditions->allocator.data) + conditions->base.size;
    if (entry != end) {
    int result;
    do {
        evaluation->success = evaluation->success && GameScript_ScriptWithStage_Save(entry, evaluation->context);
        result = evaluation->success ? 1 : 0;
        if (result != 1)
            break;
        ++entry;
    } while (entry != end);
    return result;
    }
    return 1;
}
}   // namespace f4m_14134d7f0

// @f4 0x14134d8a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1520
namespace f4m_14134d8b0 {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall QuestMgrInternal_WaitingOnProcessEventScripts_Save(void* val, void* stream);
}

struct WriteBuf_14134d8b0 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_14134d8b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    WriteBuf_14134d8b0* buf;
    bool buffered;

    bool WriteU32(uint32_t v) {
        if (buffered && buf) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != 0) {
                return false;
            }
            WriteBuf_14134d8b0* b = buf;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx_14134d8b0 {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    Stream_14134d8b0* stream;
};

struct Entry_14134d8b0 {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry_14134d8b0* next;
};

struct Table_14134d8b0 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_14134d8b0* entries;

    void ForEachSave(Ctx_14134d8b0* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: reasoned name
void Table_14134d8b0::ForEachSave(Ctx_14134d8b0* ctx)
{
    Entry_14134d8b0* cur = 0;
    Entry_14134d8b0* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14134d8b0* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (ctx->useAlt) {
            ctx->ok = ctx->ok && GameScript_WriteFormIDToSave(ctx->stream, k);
        } else {
            ctx->ok = ctx->ok && ctx->stream->WriteU32(k);
        }
        ctx->ok = ctx->ok && cur->val != 0 && QuestMgrInternal_WaitingOnProcessEventScripts_Save(cur->val, ctx->stream);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14134d8b0

// @f4 0x14134da00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:1520
namespace f4m_14134da10 {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_WaitingOnQuestStageItemScripts_Save(void* val, void* stream);
}

struct WriteBuf_14134da10 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_14134da10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    WriteBuf_14134da10* buf;
    bool buffered;

    bool WriteU32(uint32_t v) {
        if (buffered && buf) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != 0) {
                return false;
            }
            WriteBuf_14134da10* b = buf;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx_14134da10 {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    Stream_14134da10* stream;
};

struct Entry_14134da10 {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry_14134da10* next;
};

struct Table_14134da10 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_14134da10* entries;

    void ForEachSave(Ctx_14134da10* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134da10
void Table_14134da10::ForEachSave(Ctx_14134da10* ctx)
{
    Entry_14134da10* cur = 0;
    Entry_14134da10* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14134da10* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (ctx->useAlt) {
            ctx->ok = ctx->ok && GameScript_WriteFormIDToSave(ctx->stream, k);
        } else {
            ctx->ok = ctx->ok && ctx->stream->WriteU32(k);
        }
        ctx->ok = ctx->ok && cur->val != 0 && GameScript_WaitingOnQuestStageItemScripts_Save(cur->val, ctx->stream);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14134da10

// @f4 0x14134db60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1520
namespace f4m_14134db70 {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall QuestMgrInternal_WaitingOnQuestStageScripts_Save(void* val, void* stream);
}

struct WriteBuf_14134db70 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_14134db70 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    WriteBuf_14134db70* buf;
    bool buffered;

    bool WriteU32(uint32_t v) {
        if (buffered && buf) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != 0) {
                return false;
            }
            WriteBuf_14134db70* b = buf;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx_14134db70 {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    Stream_14134db70* stream;
};

struct Entry_14134db70 {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry_14134db70* next;
};

struct Table_14134db70 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_14134db70* entries;

    void ForEachSave(Ctx_14134db70* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134db70
void Table_14134db70::ForEachSave(Ctx_14134db70* ctx)
{
    Entry_14134db70* cur = 0;
    Entry_14134db70* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14134db70* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (ctx->useAlt) {
            ctx->ok = ctx->ok && GameScript_WriteFormIDToSave(ctx->stream, k);
        } else {
            ctx->ok = ctx->ok && ctx->stream->WriteU32(k);
        }
        ctx->ok = ctx->ok && cur->val != 0 && QuestMgrInternal_WaitingOnQuestStageScripts_Save(cur->val, ctx->stream);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14134db70

// @f4 0x14134dcc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1520
namespace f4m_14134dcd0 {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall QuestMgrInternal_WaitingOnQuestStartScripts_Save(void* val, void* stream);
}

struct WriteBuf_14134dcd0 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_14134dcd0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    WriteBuf_14134dcd0* buf;
    bool buffered;

    bool WriteU32(uint32_t v) {
        if (buffered && buf) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != 0) {
                return false;
            }
            WriteBuf_14134dcd0* b = buf;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx_14134dcd0 {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    Stream_14134dcd0* stream;
};

struct Entry_14134dcd0 {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry_14134dcd0* next;
};

struct Table_14134dcd0 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_14134dcd0* entries;

    void ForEachSave(Ctx_14134dcd0* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134dcd0
void Table_14134dcd0::ForEachSave(Ctx_14134dcd0* ctx)
{
    Entry_14134dcd0* cur = 0;
    Entry_14134dcd0* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14134dcd0* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (ctx->useAlt) {
            ctx->ok = ctx->ok && GameScript_WriteFormIDToSave(ctx->stream, k);
        } else {
            ctx->ok = ctx->ok && ctx->stream->WriteU32(k);
        }
        ctx->ok = ctx->ok && cur->val != 0 && QuestMgrInternal_WaitingOnQuestStartScripts_Save(cur->val, ctx->stream);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14134dcd0

// @f4 0x14134e4f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:438
namespace f4m_14134e500 {
struct RefObj_14134e500 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_dtor(uint64_t* m);
}

struct SmartPtr_14134e500 {
    RefObj_14134e500* ptr;

    __forceinline SmartPtr_14134e500& operator=(const SmartPtr_14134e500& other) {
        RefObj_14134e500* old = ptr;
        RefObj_14134e500* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArray_dtor(&old->member08);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_14134e500(const SmartPtr_14134e500& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_14134e500 {
    uint32_t key;
    SmartPtr_14134e500 value;
    ScatterEntry_14134e500* next;

    ScatterEntry_14134e500(const uint32_t& newKey, const SmartPtr_14134e500& newValue, ScatterEntry_14134e500* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14134e500;
extern ScatterEntry_14134e500* BSTScatterTableKernel_GetNewEntry(ScatterTable_14134e500* table, ScatterEntry_14134e500* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14134e500 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14134e500* sentinel;

    bool SetAt(ScatterEntry_14134e500* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e500* value);
};

// src: PC_PDB_2019 0x14134e500
bool ScatterTable_14134e500::SetAt(ScatterEntry_14134e500* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e500* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14134e500* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14134e500(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14134e500* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14134e500* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_14134e500* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14134e500(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14134e500), entry, sizeof(ScatterEntry_14134e500));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14134e500(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134e500

// @f4 0x14134e9f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:438
namespace f4m_14134ea00 {
struct RefObj_14134ea00 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_dtor(uint64_t* m);
}

struct SmartPtr_14134ea00 {
    RefObj_14134ea00* ptr;

    __forceinline SmartPtr_14134ea00& operator=(const SmartPtr_14134ea00& other) {
        RefObj_14134ea00* old = ptr;
        RefObj_14134ea00* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArray_dtor(&old->member08);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_14134ea00(const SmartPtr_14134ea00& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_14134ea00 {
    uint32_t key;
    SmartPtr_14134ea00 value;
    ScatterEntry_14134ea00* next;

    ScatterEntry_14134ea00(const uint32_t& newKey, const SmartPtr_14134ea00& newValue, ScatterEntry_14134ea00* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14134ea00;
extern ScatterEntry_14134ea00* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_14134ea00* table, ScatterEntry_14134ea00* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14134ea00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14134ea00* sentinel;

    bool SetAt(ScatterEntry_14134ea00* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134ea00* value);
};

// src: PC_PDB_2019 0x14134ea00
bool ScatterTable_14134ea00::SetAt(ScatterEntry_14134ea00* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134ea00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14134ea00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14134ea00(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14134ea00* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14134ea00* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_14134ea00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14134ea00(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14134ea00), entry, sizeof(ScatterEntry_14134ea00));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14134ea00(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134ea00

// @f4 0x14134f5a0
// GameScript::QuestMgrInternal::WaitingOnProcessEventScripts::WaitingOnProcessEventScripts   bgsgamescriptquestcallbackmgr.cpp:550
namespace f4m_14134f5b0 {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker14134f5b0 {
    uint32_t value;
    Array array;

    Tracker14134f5b0();
};

Tracker14134f5b0::Tracker14134f5b0()
    : value(0)
{
}
}   // namespace f4m_14134f5b0

// @f4 0x14134f5e0
// GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts   bgsgamescriptquestcallbackmgr.cpp:116
namespace f4m_14134f5f0 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436d5504;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace GameScript {
namespace {
// The scripts waiting for a quest stage to start, and their items.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned
class WaitingOnQuestStageItemScripts {
public:
    WaitingOnQuestStageItemScripts();

    uint32_t count;
    BSTArray scripts;
    BSTHashMap<&DAT_1436d5504> items;
    uint32_t pending;
};
}

// src: modding community (Buffout 4 PDB)
WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts() : count(0), pending(0)
{
}
}
}   // namespace f4m_14134f5f0

// @f4 0x14134f670
// GameScript::QuestMgrInternal::WaitingOnQuestStartScripts::WaitingOnQuestStartScripts   bgsgamescriptquestcallbackmgr.cpp:331
namespace f4m_14134f680 {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker14134f680 {
    uint32_t value;
    Array array;

    Tracker14134f680();
};

Tracker14134f680::Tracker14134f680()
    : value(0)
{
}
}   // namespace f4m_14134f680

// @f4 0x141350740
// GameScript::`anonymous namespace'::WriteIntMapFunctor<BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount> >::operator()   bgsgamescriptquestcallbackmgr.cpp:282
namespace f4m_141350750 {
// src: PC_PDB_2019 0x141350750
namespace BSStorageDefs { enum ErrorCode { kErrorNone = 0 }; }
class BSStorage
{
public:
    template <class T> BSStorageDefs::ErrorCode Write(T aValue);
};
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

namespace GameScript {

bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

namespace QuestMgrInternal {
class WaitingOnProcessEventScripts
{
public:
    bool Save(BSStorage& arStorage) const;
};
}

namespace {
template <class T> class WriteIntMapFunctor
{
public:
    bool bSuccess;
    bool bKeyIsFormID;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(unsigned int auiKey, const T& akItem)
    {
        if (bKeyIsFormID)
            bSuccess = bSuccess && WriteFormIDToSave(*pStorage, auiKey);
        else
            bSuccess = bSuccess && pStorage->Write(auiKey) == BSStorageDefs::kErrorNone;
        bSuccess = bSuccess && akItem && akItem->Save(*pStorage);
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template class WriteIntMapFunctor<BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts, BSTSmartPointerIntrusiveRefCount> >;

}
}   // namespace f4m_141350750

// @f4 0x1413507e0
// GameScript::`anonymous namespace'::WriteIntMapFunctor<BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount> >::operator()   bgsgamescriptquestcallbackmgr.cpp:282
namespace f4m_1413507f0 {
// src: PC_PDB_2019 0x1413507f0
namespace BSStorageDefs { enum ErrorCode { kErrorNone = 0 }; }
class BSStorage
{
public:
    template <class T> BSStorageDefs::ErrorCode Write(T aValue);
};
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

namespace GameScript {

bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

bool GameScript_WaitingOnQuestStageItemScripts_Save(void* self, BSStorage& arStorage);
namespace QuestMgrInternal {
class WaitingOnQuestStageItemScripts
{
public:
};
}

namespace {
template <class T> class WriteIntMapFunctor
{
public:
    bool bSuccess;
    bool bKeyIsFormID;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(unsigned int auiKey, const T& akItem)
    {
        if (bKeyIsFormID)
            bSuccess = bSuccess && WriteFormIDToSave(*pStorage, auiKey);
        else
            bSuccess = bSuccess && pStorage->Write(auiKey) == BSStorageDefs::kErrorNone;
        bSuccess = bSuccess && akItem && GameScript_WaitingOnQuestStageItemScripts_Save(akItem.pPtr, *pStorage);
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template class WriteIntMapFunctor<BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount> >;

}
}   // namespace f4m_1413507f0

// @f4 0x141350880
// GameScript::`anonymous namespace'::WriteIntMapFunctor<BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount> >::operator()   bgsgamescriptquestcallbackmgr.cpp:282
namespace f4m_141350890 {
// src: PC_PDB_2019 0x141350890
namespace BSStorageDefs { enum ErrorCode { kErrorNone = 0 }; }
class BSStorage
{
public:
    template <class T> BSStorageDefs::ErrorCode Write(T aValue);
};
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

namespace GameScript {

bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

namespace QuestMgrInternal {
class WaitingOnQuestStageScripts
{
public:
    bool Save(BSStorage& arStorage) const;
};
}

namespace {
template <class T> class WriteIntMapFunctor
{
public:
    bool bSuccess;
    bool bKeyIsFormID;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(unsigned int auiKey, const T& akItem)
    {
        if (bKeyIsFormID)
            bSuccess = bSuccess && WriteFormIDToSave(*pStorage, auiKey);
        else
            bSuccess = bSuccess && pStorage->Write(auiKey) == BSStorageDefs::kErrorNone;
        bSuccess = bSuccess && akItem && akItem->Save(*pStorage);
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template class WriteIntMapFunctor<BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount> >;

}
}   // namespace f4m_141350890

// @f4 0x141350920
// GameScript::`anonymous namespace'::WriteIntMapFunctor<BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount> >::operator()   bgsgamescriptquestcallbackmgr.cpp:282
namespace f4m_141350930 {
// src: PC_PDB_2019 0x141350930
namespace BSStorageDefs { enum ErrorCode { kErrorNone = 0 }; }
class BSStorage
{
public:
    template <class T> BSStorageDefs::ErrorCode Write(T aValue);
};
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

namespace GameScript {

bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

namespace QuestMgrInternal {
class WaitingOnQuestStartScripts
{
public:
    bool Save(BSStorage& arStorage) const;
};
}

namespace {
template <class T> class WriteIntMapFunctor
{
public:
    bool bSuccess;
    bool bKeyIsFormID;
    BSStorage* pStorage;

    BSContainer::ForEachResult operator()(unsigned int auiKey, const T& akItem)
    {
        if (bKeyIsFormID)
            bSuccess = bSuccess && WriteFormIDToSave(*pStorage, auiKey);
        else
            bSuccess = bSuccess && pStorage->Write(auiKey) == BSStorageDefs::kErrorNone;
        bSuccess = bSuccess && akItem && akItem->Save(*pStorage);
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template class WriteIntMapFunctor<BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts, BSTSmartPointerIntrusiveRefCount> >;

}
}   // namespace f4m_141350930

// @f4 0x141350a00
// GameScript::`anonymous namespace'::SaveItemsDoneFunctor::operator()   bgsgamescriptquestcallbackmgr.cpp:98
namespace f4m_141350a10 {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(T aValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = aValue;
            *reinterpret_cast<T*>(pBuffer->pCurrent) = kValue;
            pBuffer->pCurrent += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &aValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
} // namespace BSContainer

namespace GameScript
{
// Saves each completed quest stage.  src: PC_PDB_2019 (`anonymous namespace'::SaveItemsDoneFunctor)
struct SaveItemsDoneFunctor
{
    BSContainer::ForEachResult operator()(unsigned int auiStageID, bool abDoneFlag);

    bool bSuccess;
    BSStorage* pStorage;
};

// src: PC_PDB_2019 0x141350a10
BSContainer::ForEachResult SaveItemsDoneFunctor::operator()(unsigned int auiStageID, bool abDoneFlag)
{
    bSuccess = bSuccess && pStorage->Write(auiStageID) == BSStorageDefs::kSuccess;
    bSuccess = bSuccess && pStorage->Write(abDoneFlag != false) == BSStorageDefs::kSuccess;
    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
} // namespace GameScript
}   // namespace f4m_141350a10

// @f4 0x141350b00
// GameScript::`anonymous namespace'::UnregisterAliasForEventsFunctor::operator()   bgsgamescriptquestcallbackmgr.cpp:309
namespace f4m_141350b10 {
void GameVM_UnregisterForAllEvents(char*, char*);
extern char* DAT_1458d3308;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_UnregisterAliasForEventsFunctor_op_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t, char*)>(value1))[7](value1, 0xA0, arg1);
        char* value4 = DAT_1458d3308;
        GameVM_UnregisterForAllEvents(value4, result3);
    }
    return 1;
}
}   // namespace f4m_141350b10

// @f4 0x141350b40
// GameScript::`anonymous namespace'::WriteScriptsWithStageFunctor::operator()   bgsgamescriptquestcallbackmgr.cpp:251
namespace f4m_141350b50 {
bool GameScript_ScriptWithStage_Save(void* argument, void* item);

struct Condition {
    uint32_t GameScript_WriteScriptsWithStageFunctor_op_call(void* argument);

    bool enabled;
    void* item;
};

// Re-evaluates the condition: it stays enabled only while it already was and the probe of its item still holds.
// Returns the new state as an integer.
uint32_t Condition::GameScript_WriteScriptsWithStageFunctor_op_call(void* argument)
{
    enabled = enabled && GameScript_ScriptWithStage_Save(argument, item);
    return enabled != false;
}
}   // namespace f4m_141350b50

// @f4 0x141350e10
// GameScript::QuestCallbackMgr::`scalar deleting destructor'
namespace f4m_141350e20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_QuestCallbackMgr_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_QuestCallbackMgr_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_QuestCallbackMgr_dtor(apArg1, apArg2);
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
}   // namespace f4m_141350e20

// @f4 0x141351130
// BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141351140 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Type3_10* p10;
};

struct Elem2_0
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->u0 = (unsigned char)apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->p10 = apArg1->p10;
	Type3_10* v3 = (Type3_10*)apArg1->p10;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	}
	return v1;
}
}   // namespace f4m_141351140

// @f4 0x1413511b0
// BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1413511c0 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Type3_10* p10;
};

struct Elem2_0
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_2(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = (unsigned char)apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->p10 = apArg1->p10;
	Type3_10* v3 = (Type3_10*)apArg1->p10;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	}
	}
	return v1;
}
}   // namespace f4m_1413511c0

// @f4 0x141351330
// GameScript::QuestMgrInternal::WaitingOnProcessEventScripts::AddWaitingScript   bgsgamescriptquestcallbackmgr.cpp:556
namespace f4m_141351340 {
// The virtual machine handle retains a reference while it is queued.  src: PDB 1.10.155
namespace BSScript
{
    struct IVirtualMachine
    {
        virtual void Release(int flags) = 0;
        long refCount;
    };
}

// One queued script: a completion flag, a stage, the stack id and the VM.  src: PDB 1.10.155
struct ScriptWithStage
{
    uint8_t flag;
    uint32_t reserved;
    uint32_t stackID;
    BSScript::IVirtualMachine* vm;
};

// The block an array grows: its allocator followed by the shared array base.  src: PDB 1.10.155
struct ArrayBlock
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

// Callback value passed to AddUninitialized; points back at the array.  src: PDB 1.10.155
struct ArrayFunctor
{
    const void* vftable;
    BSTArrayHeapAllocator* allocator;
};

// vftable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: RTTI
extern const unsigned char DAT_142c4a948[];

namespace GameScript
{
    namespace QuestMgrInternal
    {
        struct WaitingOnProcessEventScripts // src: PC_PDB_2019 0x141351340
        {
            uint64_t refCountStorage;
            ArrayBlock kScripts;

            void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM); // src: PC_PDB_2019 0x141351340
        };

        void WaitingOnProcessEventScripts::AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
        {
            if (apVM)
                _InterlockedIncrement(&apVM->refCount);

            ArrayBlock* block = &kScripts;
            uint32_t iAllocSize = block->allocator.capacity;

            ArrayFunctor functor;
            functor.vftable = DAT_142c4a948;
            functor.allocator = &block->allocator;

            uint32_t index = block->array.AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), iAllocSize, 0x18);

            ScriptWithStage* entry = reinterpret_cast<ScriptWithStage*>(block->allocator.data) + index;
            if (entry)
            {
                entry->flag = 0;
                entry->reserved = 0;
                entry->stackID = auiStackID;
                entry->vm = apVM;

                if (apVM)
                    _InterlockedIncrement(&apVM->refCount);
            }

            if (apVM && _InterlockedDecrement(&apVM->refCount) == 0)
                apVM->Release(1);
        }
    }
}
}   // namespace f4m_141351340

// @f4 0x1413513d0
// GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts::AddWaitingScript   bgsgamescriptquestcallbackmgr.cpp:126
namespace f4m_1413513e0 {
// A reference-counted object (count at 0x08, deleting destructor first in the vtable).
class FUN_1413513e0_RefObject
{
public:
    virtual void DeleteThis(uint32_t flags) throw();
    volatile long refCount; // 0x08
};

// src: Gamebryo NiPointer
struct NiPointer_1413513e0
{
    NiPointer_1413513e0(FUN_1413513e0_RefObject* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    NiPointer_1413513e0(const NiPointer_1413513e0& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NiPointer_1413513e0()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_1413513e0_RefObject* object;
};

// An id with the object it names (16 bytes).
struct FUN_1413513e0_Entry
{
    FUN_1413513e0_Entry(uint32_t id, const NiPointer_1413513e0& object) throw() : id(id), object(object) {}
    uint32_t            id;     // 0x00
    NiPointer_1413513e0 object; // 0x08
};

// src: Bethesda's BSTArray of entries
class FUN_1413513e0_Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Add(uint32_t id, const NiPointer_1413513e0& object) throw()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(FUN_1413513e0_Entry));
        new (&static_cast<FUN_1413513e0_Entry*>(data)[index]) FUN_1413513e0_Entry(id, object);
    }
};

// Reasoned: a list of objects by id (the array at 0x08).
struct FUN_1413513e0_Registry
{
    void GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript(uint32_t id, FUN_1413513e0_RefObject* object);

    uint64_t            unk00;
    FUN_1413513e0_Array entries; // 0x08
};

void FUN_1413513e0_Registry::GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript(uint32_t id, FUN_1413513e0_RefObject* object)
{
    NiPointer_1413513e0 held(object);
    entries.Add(id, held);
}
}   // namespace f4m_1413513e0

// @f4 0x141351460
// GameScript::QuestMgrInternal::WaitingOnQuestStartScripts::AddWaitingScript   bgsgamescriptquestcallbackmgr.cpp:340
namespace f4m_141351470 {
namespace BSScript {
class IVirtualMachine {
public:
    void** vtbl;              // +0
    volatile long refCount;   // +8
};
} // namespace BSScript

namespace GameScript {
namespace QuestMgrInternal {

namespace {
struct ScriptWithStage {
    bool        bSetStageOnStart;  // +0x00
    uint32_t    uiStageToSet;      // +0x04
    uint32_t    uiStackID;         // +0x08
    void*       pVM;               // +0x10
};
struct BSIntrusiveRefCounted {
    uint32_t owningThread;
    volatile uint32_t refCount;
};
}

class WaitingOnQuestStartScripts {
    BSIntrusiveRefCounted refCountBase;  // +0x00
public:
    void AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet,
                          unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSTArrayHeapAllocator kScriptsAlloc;  // +0x08
    BSTArrayBase kScriptsBase;            // +0x18
};

} // namespace QuestMgrInternal
} // namespace GameScript

// src: PC_PDB_2019 0x141351470
void GameScript::QuestMgrInternal::WaitingOnQuestStartScripts::AddWaitingScript(
    bool abSetStageOnStart, unsigned int auiStageToSet,
    unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    if (apVM) _InterlockedIncrement(&apVM->refCount);

    BSTArrayHeapAllocator* alloc = (BSTArrayHeapAllocator*)((char*)this + 8);
    BSTArrayBase* base = (BSTArrayBase*)((char*)alloc + 0x10);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(alloc);
    uint32_t index = base->AddUninitialized(functor, alloc->capacity, sizeof(ScriptWithStage));
    ScriptWithStage* item = (ScriptWithStage*)alloc->data + index;
    if (item) {
        item->bSetStageOnStart = abSetStageOnStart;
        item->uiStageToSet = auiStageToSet;
        item->uiStackID = auiStackID;
        item->pVM = apVM;
        if (apVM) _InterlockedIncrement(&apVM->refCount);
    }
    if (apVM) {
        BSScript::IVirtualMachine* p = apVM;
        if (_InterlockedDecrement(&p->refCount) == 0)
            ((void (*)(BSScript::IVirtualMachine*, int))p->vtbl[0])(p, 1);
    }
}
}   // namespace f4m_141351470

// @f4 0x141352570
// GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts::QEmpty   bgsgamescriptquestcallbackmgr.cpp:120
namespace f4m_141352580 {
// src: reasoned - negated dword field test at 0x18
bool GameScript_WaitingOnQuestStageItemScripts_QEmpty(void* self)
{
    return !(*(int*)((char*)self + 0x18));
}
}   // namespace f4m_141352580

// @f4 0x141352580
// GameScript::QuestMgrInternal::WaitingOnQuestStageScripts::QEmpty   bgsgamescriptquestcallbackmgr.cpp:437
namespace f4m_141352590 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_141352590
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool QuestMgrInternal_WaitingOnQuestStageScripts_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter_141352590::QuestMgrInternal_WaitingOnQuestStageScripts_QEmpty() const
{
	return m_first - m_second == 0;
}
}   // namespace f4m_141352590

// @f4 0x1413526e0
// GameScript::`anonymous namespace'::WriteIntMapFunctor<BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount> >::QSuccess   bgsgamescriptquestcallbackmgr.cpp:275
namespace f4m_1413526f0 {
unsigned char GameScript_WriteIntMapFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1413526f0

// @f4 0x1413526f0
// GameScript::`anonymous namespace'::WriteIntMapFunctor<BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount> >::QSuccess   bgsgamescriptquestcallbackmgr.cpp:275
namespace f4m_141352700 {
unsigned char GameScript_WriteIntMapFunctor_QSuccess_2(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352700

// @f4 0x141352700
// GameScript::`anonymous namespace'::WriteIntMapFunctor<BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount> >::QSuccess   bgsgamescriptquestcallbackmgr.cpp:275
namespace f4m_141352710 {
unsigned char GameScript_WriteIntMapFunctor_QSuccess_3(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352710

// @f4 0x141352710
// GameScript::`anonymous namespace'::WriteIntMapFunctor<BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount> >::QSuccess   bgsgamescriptquestcallbackmgr.cpp:275
namespace f4m_141352720 {
unsigned char GameScript_WriteIntMapFunctor_QSuccess_4(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352720

// @f4 0x141352720
// GameScript::`anonymous namespace'::SaveItemsDoneFunctor::QSuccess   bgsgamescriptquestcallbackmgr.cpp:91
namespace f4m_141352730 {
unsigned char GameScript_SaveItemsDoneFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352730

// @f4 0x141352730
// GameScript::`anonymous namespace'::WriteScriptsWithStageFunctor::QSuccess   bgsgamescriptquestcallbackmgr.cpp:245
namespace f4m_141352740 {
unsigned char GameScript_WriteScriptsWithStageFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352740

// @f4 0x142ad41c0
// GameScript::`anonymous namespace'::`dynamic initializer for 'OnAliasShutdownEventC''   bgsgamescriptquestcallbackmgr.cpp:24
namespace f4m_142ad41d0 {
class BSFixedString;
extern BSFixedString OnAliasShutdownEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void GameScript_destroy_OnAliasShutdownEventC();
int atexit_f(void (*cleanup)());

void GameScript_init_OnAliasShutdownEventC()
{
    BSFixedString_ctor(&OnAliasShutdownEventC_f, "OnAliasShutdown");
    atexit_f(GameScript_destroy_OnAliasShutdownEventC);
}
}   // namespace f4m_142ad41d0

// @f4 0x142ad41f0
// GameScript::`anonymous namespace'::`dynamic initializer for 'OnQuestShutdownEventC''   bgsgamescriptquestcallbackmgr.cpp:25
namespace f4m_142ad4200 {
class BSFixedString;
extern BSFixedString OnQuestShutdownEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void GameScript_destroy_OnQuestShutdownEventC();
int atexit_f(void (*cleanup)());

void GameScript_init_OnQuestShutdownEventC()
{
    BSFixedString_ctor(&OnQuestShutdownEventC_f, "OnQuestShutdown");
    atexit_f(GameScript_destroy_OnQuestShutdownEventC);
}
}   // namespace f4m_142ad4200

// @f4 0x142bf7910
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'OnAliasShutdownEventC''
namespace f4m_142bf7920 {
class BSFixedString;
extern BSFixedString OnAliasShutdownEventC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING GameScript_destroy_OnAliasShutdownEventC destroys the static string. The paired initializer constructs the "OnAliasShutdown" fixed string.
void DestroyOnAliasShutdownString()
{
    BSFixedString_dtor(&OnAliasShutdownEventC_f);
}
}   // namespace f4m_142bf7920

// @f4 0x142bf7920
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'OnQuestShutdownEventC''
namespace f4m_142bf7930 {
class BSFixedString;
extern BSFixedString OnQuestShutdownEventC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING GameScript_destroy_OnQuestShutdownEventC destroys the static string. The paired initializer constructs the "OnQuestShutdown" fixed string.
void DestroyOnQuestShutdownString()
{
    BSFixedString_dtor(&OnQuestShutdownEventC_f);
}
}   // namespace f4m_142bf7930
