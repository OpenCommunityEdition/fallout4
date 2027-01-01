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

// @f4 0x1413496b0
// <lambda_41aabd0fd11be7bc0881b2659e284cb5>::operator()   bgsbasealias.h:166
namespace f4m_1413496c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_41aabd0f_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1413496c0

// @f4 0x1413496e0
// <lambda_41aabd0fd11be7bc0881b2659e284cb5>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1413496f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_41aabd0f(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413496f0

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

// @f4 0x14134cff0
// <lambda_bf6898640acfb3cc76795292f1f020e5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14134d000 {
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
bool lambda_bf689864_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14134d000

// @f4 0x14134d070
// <lambda_405f8d89f302295612634b468f1e6bc3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14134d080 {
struct Object_14134d080;

// Receives the forwarded events.
struct EventSource_14134d080
{
    void BSResource_Streamer_RescheduleEntry_2(Object_14134d080* object, uint32_t value);
};

struct Manager_14134d080
{
    uint8_t               unk000[0x200];
    EventSource_14134d080 source; // 0x200
};

extern Manager_14134d080* DAT_1438ccfd8;

struct Event_14134d080
{
    uint32_t value; // 0x00
};

// Forwards the event to the manager when the object is set; always returns false.
bool lambda_405f8d89_op_call(const Event_14134d080* event, Object_14134d080* const* object)
{
    if (*object)
    {
        DAT_1438ccfd8->source.BSResource_Streamer_RescheduleEntry_2(*object, event->value);
    }
    return false;
}
}   // namespace f4m_14134d080

// @f4 0x14134d100
// <lambda_a426612e2509f6c0c9f35730a3cb57dd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14134d110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a426612e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14134d110

// @f4 0x14134d150
// <lambda_a426612e2509f6c0c9f35730a3cb57dd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14134d160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a426612e(ManagedObject* const& object)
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
}   // namespace f4m_14134d160

// @f4 0x14134d1d0
// <lambda_e8a07b939371dc1c9ec55bfcc9190b81>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14134d1e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e8a07b93_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14134d1e0

// @f4 0x14134d1f0
// <lambda_e8a07b939371dc1c9ec55bfcc9190b81>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14134d200 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_e8a07b93(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14134d200

// @f4 0x14134d220
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:606
namespace f4m_14134d230 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_destructor(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_14134d230(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14134d230

// @f4 0x14134d310
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:606
namespace f4m_14134d320 {
struct Bucket
{
    uint32_t key;
    void* value;
    Bucket* next;
};

void BSTScatterTableEntry_dtor(Bucket*);

struct HandleTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt(Bucket* buckets, uint32_t hash, const uint32_t& key);
};

bool HandleTable::BSTScatterTableKernel_ConditionalRemoveAt(Bucket* buckets, uint32_t hash, const uint32_t& key)
{
    bool removed = false;
    if (buckets)
    {
        Bucket* current = buckets + (size_t(capacity - 1) & hash);
        if (current->next)
        {
            uint32_t lookupKey = key;
            Bucket* previous = 0;
            do
            {
                if (current->key == lookupKey)
                {
                    Bucket* next = current->next;
                    removed = true;
                    Bucket* end = chainEnd;
                    if (next == end)
                    {
                        if (previous)
                            previous->next = end;
                        BSTScatterTableEntry_dtor(current);
                    }
                    else
                    {
                        BSTScatterTableEntry_dtor(current);
                        memcpy_s(current, sizeof(Bucket), next, sizeof(Bucket));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = current;
                    current = current->next;
                }
            } while (!removed && current != chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_14134d320

// @f4 0x14134d400
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:606
namespace f4m_14134d410 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_2(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry_14134d410(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_2(entry);
                    } else {
                        BSTScatterTableEntry_dtor_2(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14134d410

// @f4 0x14134d4f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:606
namespace f4m_14134d500 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_destructor_2(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_14134d500(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_destructor_2(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_destructor_2(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14134d500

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

// @f4 0x14134de20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1520
namespace f4m_14134de30 {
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

// A hash table: ids to done flags.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class DoneTable {
public:
    struct Entry {
        uint32_t key;
        bool value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveItemsDoneFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each done flag.  src: modding community (Buffout 4 PDB, name)
struct SaveItemsDoneFunctor {
    // SaveItemsDoneFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult GameScript_SaveItemsDoneFunctor_op_call(uint32_t key, bool value);

    BSContainer::ForEachResult operator()(uint32_t& key, bool& value) { return GameScript_SaveItemsDoneFunctor_op_call(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void DoneTable::BSTScatterTableBase_ForEachImpl_2<GameScript::SaveItemsDoneFunctor>(GameScript::SaveItemsDoneFunctor& functor)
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
}   // namespace f4m_14134de30

// @f4 0x14134ded0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:342
namespace f4m_14134dee0 {
extern "C" void BSTSmartPointer_op_assign(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_14134dee0

// @f4 0x14134df40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:342
namespace f4m_14134df50 {
extern "C" void BSTSmartPointer_op_assign_2(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_2(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_2(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_14134df50

// @f4 0x14134dfb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:342
namespace f4m_14134dfc0 {
extern "C" void BSTSmartPointer_op_assign_3(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_3(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_3(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_14134dfc0

// @f4 0x14134e020
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:342
namespace f4m_14134e030 {
extern "C" void BSTSmartPointer_op_assign_4(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_4(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_4(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_14134e030

// @f4 0x14134e090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:962
namespace f4m_14134e0a0 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14134e0a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_14134e0a0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref_14134e0a0 {
    volatile long refCount;
};

extern "C" uint32_t BSTScatterTableBase_KillTable(Cls_14134e0a0* self, void (*fn)(void*, void**), uint8_t flag)
{
    void* rdi = self->unk20;
    uint32_t r14 = 0;
    uint8_t r12 = flag;
    if (rdi != nullptr) {
        uint32_t ebp = self->unk04;
        if (ebp != 0) {
            do {
                --ebp;
                Entry_14134e0a0* entry = reinterpret_cast<Entry_14134e0a0*>(rdi);
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref_14134e0a0*>(rbx)->refCount) == 0) {
                            BSTArray_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (DAT_1438cce00 != 2) {
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
                        }
                    }
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
            } while (ebp != 0);
        }
        if (r12 != 0) {
            void* rbx = self->unk20;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
            self->unk04 = r14;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace f4m_14134e0a0

// @f4 0x14134e2c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:962
namespace f4m_14134e2d0 {
extern char BSTScatterTableKernel_NoOpFunctor_4;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_4(void* object, void* table, bool flag);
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
void BSTScatterTableBase_KillTable_2(EntryTable* table, EntryCallback callback, bool freeStorage) {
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
                            BSTScatterTableBase_KillTable_4(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_4, true);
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
}   // namespace f4m_14134e2d0

// @f4 0x14134e3e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:962
namespace f4m_14134e3f0 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14134e0a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_14134e0a0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref_14134e0a0 {
    volatile long refCount;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_3(Cls_14134e0a0* self, void (*fn)(void*, void**), uint8_t flag)
{
    void* rdi = self->unk20;
    uint32_t r14 = 0;
    uint8_t r12 = flag;
    if (rdi != nullptr) {
        uint32_t ebp = self->unk04;
        if (ebp != 0) {
            do {
                --ebp;
                Entry_14134e0a0* entry = reinterpret_cast<Entry_14134e0a0*>(rdi);
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref_14134e0a0*>(rbx)->refCount) == 0) {
                            BSTArray_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (DAT_1438cce00 != 2) {
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
                        }
                    }
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
            } while (ebp != 0);
        }
        if (r12 != 0) {
            void* rbx = self->unk20;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
            self->unk04 = r14;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace f4m_14134e3f0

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

// @f4 0x14134e6d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:438
namespace f4m_14134e6e0 {
struct RefCounted_14134e6e0 {
    volatile long refCount;
};

struct SmartPtr_14134e6e0 {
    RefCounted_14134e6e0* ptr;

    SmartPtr_14134e6e0(const SmartPtr_14134e6e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_14134e6e0 value;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_14134e6e0& newValue, UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(SmartPtr_14134e6e0* dst, const SmartPtr_14134e6e0* src);

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e6e0* value);
};

bool UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e6e0* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134e6e0

// @f4 0x14134e860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:438
namespace f4m_14134e870 {
struct RefCounted_14134e870 {
    volatile long refCount;
};

struct SmartPtr_14134e870 {
    RefCounted_14134e870* ptr;

    SmartPtr_14134e870(const SmartPtr_14134e870& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_14134e870 value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_14134e870& newValue, UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_3(SmartPtr_14134e870* dst, const SmartPtr_14134e870* src);

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e870* value);
};

bool UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14134e870* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_3(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14134e870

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

// @f4 0x14134ebd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1058
namespace f4m_14134ebe0 {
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
}   // namespace f4m_14134ebe0

// @f4 0x14134ec60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:1058
namespace f4m_14134ec70 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed); // CRC-32 of a 4-byte key

struct Entry_14134ec70;

// A hash table keyed by 4-byte values.
struct Table_14134ec70
{
    bool BSTScatterTableKernel_SetAt_3(Entry_14134ec70* entries, uint32_t hash, const uint32_t* key, uint64_t value, uint64_t extra); // tries to insert
    void BSTScatterTableBase_Rehash_3();                                                                                          // grows the table
    void BSTScatterTableBase_SetAtImpl_2(const uint32_t* key, uint64_t value, uint64_t extra);

    uint8_t          unk00[0x20];
    Entry_14134ec70* entries; // 0x20
};

// Inserts the key, growing the table until it fits.
void Table_14134ec70::BSTScatterTableBase_SetAtImpl_2(const uint32_t* key, uint64_t value, uint64_t extra)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(&crc, *key, 0);
    uint32_t hash = crc;
    while (!BSTScatterTableKernel_SetAt_3(entries, hash, key, value, extra))
    {
        BSTScatterTableBase_Rehash_3();
    }
}
}   // namespace f4m_14134ec70

// @f4 0x14134ecf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1058
namespace f4m_14134ed00 {
struct TableValue;
struct InsertPolicy;

struct ScatterEntry
{
    uint32_t key;
    TableValue* value;
    ScatterEntry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_SetAt_4(ScatterEntry* storage, uint32_t hash, const uint32_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void BSTScatterTableBase_Rehash_4();
    bool BSTScatterTableBase_SetAtImpl_3(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_3(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value)
{
    uint32_t hashResult;
    BSCRC32_GenerateCRC(&hashResult, key, 0);
    const uint32_t hash = hashResult;

    bool inserted = BSTScatterTableKernel_SetAt_4(buckets, hash, key, policy, value);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_4();
        inserted = BSTScatterTableKernel_SetAt_4(buckets, hash, key, policy, value);
    }
    return inserted;
}
}   // namespace f4m_14134ed00

// @f4 0x14134ed80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1058
namespace f4m_14134ed90 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_5(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_5(object);
}
}   // namespace f4m_14134ed90

// @f4 0x14134ee30
// BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>::BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14134ee40 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_14134ee40

// @f4 0x14134ee50
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14134ee60 {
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
}   // namespace f4m_14134ee60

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

// @f4 0x14134f6c0
// BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>::~BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14134f6d0 {
class Shared {
public:
    virtual void Destroy(uint32_t flags);
    int32_t refCount;
};

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    Shared* object;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class SlotArray_FUN_14134f6d0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_dtor();
};

void SlotArray_FUN_14134f6d0::BSTArray_dtor()
{
    if (data) {
        uint32_t count = size;
        if (count) {
            size_t n = count;
            Slot* slot = (Slot*)data;
            do {
                Shared* object = slot->object;
                if (object) {
                    if (_InterlockedDecrement((long*)&object->refCount) == 0)
                        object->Destroy(1);
                }
                ++slot;
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14134f6d0

// @f4 0x14134f740
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::~BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14134f750 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedEntry {
    void* key;
    RefCountedObject* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_dtor_2(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                RefCountedObject* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_14134f750

// @f4 0x14134f9a0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned i
namespace f4m_14134f9b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTArray_dtor((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134f9b0

// @f4 0x14134fa00
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<uns
namespace f4m_14134fa10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor(char*);
void BSTArray_dtor_2(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTScatterTableBase_dtor((value1 + 0x28));
            BSTArray_dtor_2((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fa10

// @f4 0x14134fa60
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int
namespace f4m_14134fa70 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_4(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_4();
struct SharedBlock_14134fa70 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_14134fa70 { void* owner; SharedBlock_14134fa70* block; void Release(); };
void SharedHolder_14134fa70::Release() { SharedBlock_14134fa70* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_4(b->data, &BSTScatterTableKernel_NoOpFunctor_4, true); if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_14134fa70

// @f4 0x14134fac0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int
namespace f4m_14134fad0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_3(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTArray_dtor((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fad0

// @f4 0x14134fb20
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<u   bstscattertable.h:73
namespace f4m_14134fb30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_3(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTArray_dtor((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fb30

// @f4 0x14134fb80
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTable   bstscattertable.h:73
namespace f4m_14134fb90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor(char*);
void BSTArray_dtor_2(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTScatterTableBase_dtor((value1 + 0x28));
            BSTArray_dtor_2((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fb90

// @f4 0x14134fbf0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<uns   bstscattertable.h:73
namespace f4m_14134fc00 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ValueList { void* entries; };
struct SharedValues
{
    long references;
    uint32_t flags;
    void* type;
    ValueList values;
};
struct ValueHandle
{
    void* type;
    SharedValues* shared;
    void* value;
};

void BSTScatterTableKernel_NoOpFunctor_4(void* value);
void BSTScatterTableBase_KillTable_4(ValueList* values, void (*releaseValue)(void*), bool releaseStorage);

void BSTScatterTableEntry_dtor_2(ValueHandle* handle)
{
    SharedValues* shared = handle->shared;
    handle->value = 0;
    if (shared && !_InterlockedDecrement(&shared->references))
    {
        BSTScatterTableBase_KillTable_4(&shared->values, BSTScatterTableKernel_NoOpFunctor_4, true);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14134fc00

// @f4 0x14134fc60
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<uns   bstscattertable.h:73
namespace f4m_14134fc70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_4(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTArray_dtor((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fc70

// @f4 0x14134fd70
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointe   bstsmartpointer.h:165
namespace f4m_14134fd80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTArray_dtor((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fd80

// @f4 0x14134fdd0
// BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,   bstsmartpointer.h:165
namespace f4m_14134fde0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor(char*);
void BSTArray_dtor_2(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTScatterTableBase_dtor((value1 + 0x28));
            BSTArray_dtor_2((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fde0

// @f4 0x14134fe30
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerInt   bstsmartpointer.h:165
namespace f4m_14134fe40 {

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
extern unsigned char BSTScatterTableKernel_NoOpFunctor_5[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_4(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_3(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_4(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_5, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_14134fe40

// @f4 0x14134fe90
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerInt   bstsmartpointer.h:165
namespace f4m_14134fea0 {
// A reference-counted record: the count is followed by the array payload.
struct RefCountedArray {
    volatile long refCount;
    uint32_t reserved;
    char array[8]; // payload managed by the array destructor
};

// Smart-pointer-like wrapper that owns one of these records.
struct ArrayHandle {
    RefCountedArray* record;
};

// Global memory manager and its one-time initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSTArray_dtor(void* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, uint32_t aligned);

// Releases the record held by the handle, destroying and freeing it when the
// last reference goes away.
void BSTSmartPointer_dtor_4(ArrayHandle* handle)
{
    RefCountedArray* record = handle->record;
    if (record == nullptr)
        return;

    if (_InterlockedDecrement(&record->refCount) != 0)
        return;

    BSTArray_dtor(&record->array);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, record, 0);
}
}   // namespace f4m_14134fea0

// @f4 0x14134ff90
// GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts::~WaitingOnQuestStageItemScripts
namespace f4m_14134ffa0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x1f];
    Second second;

    void GameScript_WaitingOnQuestStageItemScripts_dtor();
};

void BSTScatterTableBase_dtor(Second* second);
void BSTArray_dtor_2(First* first);

// Tears the members down, last first.
void Owner::GameScript_WaitingOnQuestStageItemScripts_dtor()
{
    BSTScatterTableBase_dtor(&second);
    BSTArray_dtor_2(&first);
}
}   // namespace f4m_14134ffa0

// @f4 0x141350000
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141350010 {
// BSTSmartPointer_op_assign: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with BSTArray_dtor; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void BSTArray_dtor(ObjectMember* member);   // the member's destructor

struct CountedObject
{
    ~CountedObject() { BSTArray_dtor(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_op_assign(const CountedPointer& other);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_op_assign(const CountedPointer& other)
{
    CountedObject* ptr = other._ptr;
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_141350010

// @f4 0x141350080
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141350090 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The value held by a shared block, torn down by BSTArray_dtor.
struct SharedValue350090
{
	void* unk00;  // 00
};

void BSTArray_dtor(SharedValue350090* a_value);

// A shared block from the memory manager: its reference count first, the value at +8.
struct SharedBlock350090
{
	volatile long       m_refCount;  // 00
	uint32_t            unk04;       // 04
	SharedValue350090   m_value;     // 08
};

// A counted pointer to a shared block.
struct SharedPtr350090
{
	SharedBlock350090* m_block;  // 00

	SharedPtr350090* BSTSmartPointer_op_assign_5(SharedBlock350090* a_block);
};

// Assignment: takes a reference to the new block, then drops the old one; the last reference tears the value down
// and gives the block back to the memory manager (set up first if needed). Returns this.
SharedPtr350090* SharedPtr350090::BSTSmartPointer_op_assign_5(SharedBlock350090* a_block)
{
	SharedBlock350090* old = m_block;
	if (a_block != old) {
		if (a_block) {
			_InterlockedIncrement(&a_block->m_refCount);
		}
		m_block = a_block;
		if (old && _InterlockedDecrement(&old->m_refCount) == 0) {
			BSTArray_dtor(&old->m_value);
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(old, false);
		}
	}
	return this;
}
}   // namespace f4m_141350090

// @f4 0x141350110
// BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141350120 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

struct SharedList {
    uint64_t unk00;
};

struct SharedName {
    uint64_t unk00;
};

void BSTArray_dtor_2(SharedList* list);
void BSTScatterTableBase_dtor(SharedName* name);

// A counted block with its count at the start.
struct SharedBlock {
    volatile long refCount;
    uint32_t unk04;
    SharedList list;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    SharedName name;
};

// A counted pointer to a SharedBlock that frees the block on the last release.
struct SharedBlockPointer {
    SharedBlockPointer& BSTSmartPointer_op_assign_2(const SharedBlockPointer& other);

    SharedBlock* block;
};

SharedBlockPointer& SharedBlockPointer::BSTSmartPointer_op_assign_2(const SharedBlockPointer& other) {
    SharedBlock* incoming = other.block;
    SharedBlock* old = block;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        block = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            BSTScatterTableBase_dtor(&old->name);
            BSTArray_dtor_2(&old->list);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace f4m_141350120

// @f4 0x141350190
// BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1413501a0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for the shared object's members; their destructors are BSTArray_dtor_2 and BSTScatterTableBase_dtor.
class Members_FUN_14134f750
{
public:
    ~Members_FUN_14134f750() throw();

    void* data[4];
};

class Name_FUN_1401249a0
{
public:
    ~Name_FUN_1401249a0() throw();

    void* data;
};

class Shared_1413501a0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;           // 0x00
    uint32_t pad04;
    Members_FUN_14134f750 members;    // 0x08
    Name_FUN_1401249a0 name;          // 0x28
};

struct SharedPtr_1413501a0
{
    SharedPtr_1413501a0& BSTSmartPointer_op_assign_6(Shared_1413501a0* object);

    Shared_1413501a0* pointer;
};

// Smart-pointer assignment: takes a reference to the new object and releases the old one.
SharedPtr_1413501a0& SharedPtr_1413501a0::BSTSmartPointer_op_assign_6(Shared_1413501a0* object)
{
    Shared_1413501a0* old = pointer;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1413501a0

// @f4 0x141350230
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141350240 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_4;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_4(void* payload, void* info, bool flag);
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
            BSTScatterTableBase_KillTable_4(previous->payload, &BSTScatterTableKernel_NoOpFunctor_4, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_141350240

// @f4 0x1413502b0
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1413502c0 {
// BSTSmartPointer_op_assign_7: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_4 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_4(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_4(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_4(BSTScatterTableKernel_NoOpFunctor_4, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_op_assign_7(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_op_assign_7(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_1413502c0

// @f4 0x141350350
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141350360 {
// BSTSmartPointer_op_assign_4: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with BSTArray_dtor; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void BSTArray_dtor(ObjectMember* member);   // the member's destructor

struct CountedObject
{
    ~CountedObject() { BSTArray_dtor(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_op_assign_4(const CountedPointer& other);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_op_assign_4(const CountedPointer& other)
{
    CountedObject* ptr = other._ptr;
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_141350360

// @f4 0x1413503d0
// BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1413503e0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The value held by a shared block, torn down by BSTArray_dtor.
struct SharedValue3503e0
{
	void* unk00;  // 00
};

void BSTArray_dtor(SharedValue3503e0* a_value);

// A shared block from the memory manager: its reference count first, the value at +8.
struct SharedBlock3503e0
{
	volatile long       m_refCount;  // 00
	uint32_t            unk04;       // 04
	SharedValue3503e0   m_value;     // 08
};

// A counted pointer to a shared block.
struct SharedPtr3503e0
{
	SharedBlock3503e0* m_block;  // 00

	SharedPtr3503e0* BSTSmartPointer_op_assign_8(SharedBlock3503e0* a_block);
};

// Assignment: takes a reference to the new block, then drops the old one; the last reference tears the value down
// and gives the block back to the memory manager (set up first if needed). Returns this.
SharedPtr3503e0* SharedPtr3503e0::BSTSmartPointer_op_assign_8(SharedBlock3503e0* a_block)
{
	SharedBlock3503e0* old = m_block;
	if (a_block != old) {
		if (a_block) {
			_InterlockedIncrement(&a_block->m_refCount);
		}
		m_block = a_block;
		if (old && _InterlockedDecrement(&old->m_refCount) == 0) {
			BSTArray_dtor(&old->m_value);
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(old, false);
		}
	}
	return this;
}
}   // namespace f4m_1413503e0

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

// @f4 0x141350ba0
// BSTEventSink<TESQuestStartStopEvent>::`scalar deleting destructor'
namespace f4m_141350bb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestStartStopEvent;

// src: RTTI (BSTEventSink<TESQuestStartStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestStartStopEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141350bb0

// @f4 0x141350bf0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destru
namespace f4m_141350c00 {
class MemoryManager;

struct SharedValueArray141350c00 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct SharedValueArrayControl141350c00 {
    volatile long referenceCount;
    SharedValueArray141350c00 array;
};

struct SharedValueArrayOwner141350c00 {
    void* unknown00;
    SharedValueArrayControl141350c00* control;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSTArray_dtor(SharedValueArray141350c00* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
SharedValueArrayOwner141350c00* DestroySharedValueArrayOwner_141350c00(SharedValueArrayOwner141350c00* owner, uint32_t flags)
{
    SharedValueArrayControl141350c00* control = owner->control;
    owner->value = nullptr;
    if (control && _InterlockedDecrement(&control->referenceCount) == 0) {
        BSTArray_dtor(&control->array);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, control, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_141350c00

// @f4 0x141350ca0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting
namespace f4m_141350cb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor(apArg1, apArg2);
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
}   // namespace f4m_141350cb0

// @f4 0x141350d00
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destruct
namespace f4m_141350d10 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ValueHandle
{
    void BSTScatterTableEntry_dtor_2();
    ValueHandle* BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags);
};

ValueHandle* ValueHandle::BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags)
{
    BSTScatterTableEntry_dtor_2();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141350d10

// @f4 0x141350d60
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destruct
namespace f4m_141350d70 {
class MemoryManager;

struct SharedValueArray141350d70 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct SharedValueArrayControl141350d70 {
    volatile long referenceCount;
    SharedValueArray141350d70 array;
};

struct SharedValueArrayOwner141350d70 {
    void* unknown00;
    SharedValueArrayControl141350d70* control;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSTArray_dtor(SharedValueArray141350d70* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
SharedValueArrayOwner141350d70* DestroySharedValueArrayOwner_141350d70(SharedValueArrayOwner141350d70* owner, uint32_t flags)
{
    SharedValueArrayControl141350d70* control = owner->control;
    owner->value = nullptr;
    if (control && _InterlockedDecrement(&control->referenceCount) == 0) {
        BSTArray_dtor(&control->array);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, control, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_141350d70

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

// @f4 0x141350e70
// GameScript::`anonymous namespace'::ScriptWithStage::`scalar deleting destructor'
namespace f4m_141350e80 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* GameScript_ScriptWithStage_scalar_deleting_destructor(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141350e80

// @f4 0x141350ee0
// GameScript::SuspendedScript::`scalar deleting destructor'
namespace f4m_141350ef0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* object, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

// Reference-counted script VM a suspended script keeps alive.  src: PDB 1.10.155
struct ScriptVMHandle
{
    virtual void Release(int releaseKind) = 0;  // vtable slot 0
    volatile long refCount;                     // offset 8
};

// GameScript::SuspendedScript: stack id and the smart pointer to its VM.  src: PDB 1.10.155
struct SuspendedScript
{
    uint32_t uiStackID;      // offset 0
    ScriptVMHandle* pVM;     // offset 8
};

// GameScript::SuspendedScript::`scalar deleting destructor'  // src: PDB 1.10.155
SuspendedScript* GameScript_SuspendedScript_scalar_deleting_destructor(SuspendedScript* self, int flags)
{
    ScriptVMHandle* vm = self->pVM;
    if (vm && _InterlockedDecrement(&vm->refCount) == 0)
        vm->Release(1);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141350ef0

// @f4 0x141350f50
// GameScript::QuestMgrInternal::WaitingOnProcessEventScripts::`scalar deleting destructor'
namespace f4m_141350f60 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct Member08
{
    void BSTArray_dtor();
};

struct Owner
{
    uint64_t unk00;
    Member08 member;

    Owner* QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: destroys the member at +0x08, then frees the object when bit 0 is set.
Owner* Owner::QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_destructor(uint32_t flags)
{
    member.BSTArray_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141350f60

// @f4 0x141350fb0
// GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts::`scalar deleting destructor'
namespace f4m_141350fc0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x20];
};

struct Member28
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member28 k28;
};
void BSTScatterTableBase_dtor(void* apThis);
void BSTArray_dtor_2(void* apThis);

Object* GameScript_WaitingOnQuestStageItemScripts_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSTScatterTableBase_dtor(&apThis->k28);
	BSTArray_dtor_2(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141350fc0

// @f4 0x141351020
// GameScript::QuestMgrInternal::WaitingOnQuestStageScripts::`scalar deleting destructor'
namespace f4m_141351030 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_4(void* member);
void BSTScatterTableBase_KillTable_4(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* QuestMgrInternal_WaitingOnQuestStageScripts_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_4(object->members, BSTScatterTableKernel_NoOpFunctor_4, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141351030

// @f4 0x141351090
// GameScript::QuestMgrInternal::WaitingOnQuestStartScripts::`scalar deleting destructor'
namespace f4m_1413510a0 {
struct MemoryManager;
struct ScriptEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

struct ScriptEntryArray
{
    ScriptEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

void BSTArray_dtor(ScriptEntryArray* entries);

struct ScriptEntryOwner
{
    const void* dispatch;
    ScriptEntryArray entries;

    ScriptEntryOwner* QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_destructor(uint32_t deleteFlags);
};

ScriptEntryOwner* ScriptEntryOwner::QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_destructor(uint32_t deleteFlags)
{
    BSTArray_dtor(&entries);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1413510a0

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

// @f4 0x141351240
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141351250 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_3(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->p8 = apArg1->p8;
	Type3_8* v2 = (Type3_8*)apArg1->p8;
	if (v2)
	{
	_InterlockedIncrement(&v2->u8);
	}
	}
	return r0;
}
}   // namespace f4m_141351250

// @f4 0x1413512b0
// BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1413512c0 {
struct GameScript_Anonymous_namespace_ScriptWithStage;  // GameScript::`anonymous_namespace'::ScriptWithStage

// BSTArray<GameScript::`anonymous_namespace'::ScriptWithStage, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_ScriptWithStageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_ScriptWithStageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(GameScript::`anonymous_namespace'::ScriptWithStage) */);
}
}   // namespace f4m_1413512c0

// @f4 0x1413512f0
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141351300 {
struct GameScript_SuspendedScript;  // GameScript::SuspendedScript

// BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>
struct GameScript_SuspendedScriptArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_SuspendedScriptArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::SuspendedScript) */);
}
}   // namespace f4m_141351300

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

// @f4 0x141351520
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStor   bstscattertable.h:1665
namespace f4m_141351530 {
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
}   // namespace f4m_141351530

// @f4 0x141351570
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaul   bstscattertable.h:1665
namespace f4m_141351580 {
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
}   // namespace f4m_141351580

// @f4 0x1413515c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorag   bstscattertable.h:1665
namespace f4m_1413515d0 {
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
}   // namespace f4m_1413515d0

// @f4 0x141351610
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorag   bstscattertable.h:1665
namespace f4m_141351620 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141351620

// @f4 0x1413517a0
// BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1413517b0 {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape): releases the smart pointer (+0x10) of every 24-byte
// entry, optionally frees the block, and empties the array.

class SharedObject1413517b0
{
public:
    virtual ~SharedObject1413517b0();

    volatile long refCount;   // 08
};

template <class T>
struct SmartPtr1413517b0
{
    ~SmartPtr1413517b0()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct Entry1413517b0
{
    void* unk00;                                     // 00
    void* unk08;                                     // 08
    SmartPtr1413517b0<SharedObject1413517b0> object; // 10
};

class EntryArray1413517b0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void EntryArray1413517b0::Clear(bool freeMemory)
{
    Entry1413517b0* items = (Entry1413517b0*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~Entry1413517b0();
            ++items;
        }
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1413517b0

// @f4 0x141351820
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141351830 {
// A reference-counted object whose first virtual slot releases it when the count
// reaches zero.  src: reasoned name from the lock-decrement / virtual-release pattern
struct RefCountedObject {
    virtual void release(int freeStorage) = 0;
    volatile long refCount;             // +0x08
};

// One managed element: the reference sits at offset 0x08 of a 16-byte element.
// src: reasoned name from the array stride and pointer offset
struct RefCountedElement {
    void* reserved;                     // +0x00
    RefCountedObject* object;           // +0x08
};

// A BSTArray-like container: allocator block at 0x00 and element count at 0x10.
// src: RTTI (BSTArrayHeapAllocator) and the layout used by its allocator
struct RefCountedArray : BSTArrayHeapAllocator {
    uint32_t count;                     // +0x10
};

void BSTArray_Clear(RefCountedArray* self, bool freeMemory)
{
    char* data = (char*)self->data;
    if (!data)
        return;

    uint32_t available = self->count;
    if (available) {
        size_t n = available;
        RefCountedElement* elem = (RefCountedElement*)data;
        do {
            RefCountedObject* object = elem->object;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->release(1);
            ++elem;
        } while (--n);
    }

    if (freeMemory)
        self->Deallocate();
    self->count = 0;
}
}   // namespace f4m_141351830

// @f4 0x1413519f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStor   bstscattertable.h:1666
namespace f4m_141351a00 {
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
}   // namespace f4m_141351a00

// @f4 0x141351a30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaul   bstscattertable.h:1666
namespace f4m_141351a40 {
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
}   // namespace f4m_141351a40

// @f4 0x141351a70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorag   bstscattertable.h:1666
namespace f4m_141351a80 {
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
}   // namespace f4m_141351a80

// @f4 0x141351ab0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorag   bstscattertable.h:1666
namespace f4m_141351ac0 {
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
}   // namespace f4m_141351ac0

// @f4 0x141351b30
// BSTArray<GameScript::`anonymous namespace'::ScriptWithStage,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141351b40 {
namespace GameScript {
namespace {
struct QuestScript {
    virtual ~QuestScript();
    long refCount;

};

struct ScriptWithStage {
    unsigned __int64 scriptHandle;
    unsigned stage;
    QuestScript* script;

    ~ScriptWithStage() {
        QuestScript* owned = script;
        if (owned && _InterlockedDecrement(&owned->refCount) == 0)
            delete owned;
    }
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x141351b40
template <>
void BSTArray<GameScript::ScriptWithStage, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    GameScript::ScriptWithStage* item = static_cast<GameScript::ScriptWithStage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~ScriptWithStage();
}
}   // namespace f4m_141351b40

// @f4 0x141351b90
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141351ba0 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void BSTArray_DestructItems(EntryArray* array, uint32_t start, uint32_t count)
{
    Entry* entries = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace f4m_141351ba0

// @f4 0x141351d10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:301
namespace f4m_141351d20 {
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

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141351d20

// @f4 0x141351d70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:301
namespace f4m_141351d80 {
// One entry of the hash map: key, value, chain link.
struct Entry141351d80 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry141351d80* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable141351d80 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry141351d80* sentinel;   // 10 (end of chain)

    Entry141351d80* BSTScatterTableKernel_GetAt_6(Entry141351d80* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry141351d80* ScatterTable141351d80::BSTScatterTableKernel_GetAt_6(Entry141351d80* entries, uint32_t hash, const uint32_t& key)
{
    Entry141351d80* result = NULL;
    if (entries != NULL)
    {
        Entry141351d80* entry = &entries[hash & (capacity - 1)];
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
}   // namespace f4m_141351d80

// @f4 0x141351dd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:301
namespace f4m_141351de0 {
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

    TableEntry* BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141351de0

// @f4 0x141351e30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:301
namespace f4m_141351e40 {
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

    TableEntry* BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141351e40

// @f4 0x141351e90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1133
namespace f4m_141351ea0 {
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
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, void* destination)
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
}   // namespace f4m_141351ea0

// @f4 0x141351f30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:1133
namespace f4m_141351f40 {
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
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, const uint32_t* key, void* destination)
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
}   // namespace f4m_141351f40

// @f4 0x141351fd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1133
namespace f4m_141351fe0 {
struct RegistryObject;
struct RegistryPointer
{
    RegistryObject* object;
};

struct RegistryEntry
{
    uint32_t id;
    RegistryPointer value;
    RegistryEntry* next;
};

struct Registry
{
    uint32_t resizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t firstFree;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t id, uint32_t seed);
RegistryPointer* BSTSmartPointer_op_assign_3(RegistryPointer* destination, const RegistryPointer* source);

inline RegistryEntry* FindEntry(const Registry* registry, const uint32_t& id, uint32_t hash)
{
    RegistryEntry* found = 0;
    if (registry->entries)
    {
        RegistryEntry* entry = registry->entries + (size_t(registry->capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->id == id)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != registry->chainEnd);
        }
    }
    return found;
}

bool BSTScatterTableBase_GetAtImpl_3(const Registry* registry, const uint32_t& id, RegistryPointer* result)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, id, 0);
    const RegistryEntry* entry = FindEntry(registry, id, hash);
    const bool found = entry != 0;
    if (found)
    {
        BSTSmartPointer_op_assign_3(result, &entry->value);
    }
    return found;
}
}   // namespace f4m_141351fe0

// @f4 0x141352070
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1133
namespace f4m_141352080 {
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
bool BSTScatterTableBase_GetAtImpl_4(HashTable* table, const uint32_t* key, void* destination)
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
}   // namespace f4m_141352080

// @f4 0x141352110
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:236
namespace f4m_141352120 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141352120

// @f4 0x141352170
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:236
namespace f4m_141352180 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::`anonymous_namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::`anonymous_namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141352180

// @f4 0x1413521d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:236
namespace f4m_1413521e0 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1413521e0

// @f4 0x141352230
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:236
namespace f4m_141352240 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141352240

// @f4 0x141352500
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141352510 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10_141352510(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_141352510

// @f4 0x141352530
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:148
namespace f4m_141352540 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_141352540

// @f4 0x141352540
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:148
namespace f4m_141352550 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_141352550

// @f4 0x141352550
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:148
namespace f4m_141352560 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_141352560

// @f4 0x141352560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:148
namespace f4m_141352570 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_8()
{
}
}   // namespace f4m_141352570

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

// @f4 0x141352590
// BSTSingletonSDM<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1413525a0 {
// A global singleton pointer.
extern void* DAT_145adcff0;

// Returns the singleton stored at DAT_145adcff0.
void* BSTSingletonSDM_QInstance()
{
    return DAT_145adcff0;
}
}   // namespace f4m_1413525a0

// @f4 0x1413525a0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr> > >::QInstance   bstsingleton.h:138
namespace f4m_1413525b0 {
// A global singleton pointer.
extern void* DAT_145adcff0;

// Returns the singleton stored at DAT_145adcff0.
void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145adcff0;
}
}   // namespace f4m_1413525b0

// @f4 0x1413525b0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1413525c0 {
extern char DAT_145adcff0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145adcff0;
}
}   // namespace f4m_1413525c0

// @f4 0x1413525c0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1413525d0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1413525d0

// @f4 0x1413525d0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1413525e0 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1413525e0

// @f4 0x1413525e0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1413525f0 {
void* BSTScatterTableDefaultKVStorage_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_1413525f0

// @f4 0x1413525f0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_141352600 {
void* BSTScatterTableDefaultKVStorage_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_141352600

// @f4 0x141352600
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141352610 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141352610

// @f4 0x141352610
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141352620 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_141352620

// @f4 0x141352620
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141352630 {
void* BSTScatterTableEntry_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_141352630

// @f4 0x141352630
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141352640 {
void* BSTScatterTableEntry_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_141352640

// @f4 0x141352640
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPo   bsthashmap.h:309
namespace f4m_141352650 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352650

// @f4 0x141352650
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BST   bsthashmap.h:309
namespace f4m_141352660 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_2(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352660

// @f4 0x141352660
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPoin   bsthashmap.h:309
namespace f4m_141352670 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_3(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352670

// @f4 0x141352670
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPoin   bsthashmap.h:309
namespace f4m_141352680 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_4(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352680

// @f4 0x141352680
// BSTHashMapBase<BSTHashMapTraits<unsigned int,bool,BSTDefaultScatterTable<unsigned int,bool> > >::QSize   bsthashmap.h:309
namespace f4m_141352690 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_5(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352690

// @f4 0x141352690
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1243
namespace f4m_1413526a0 {
struct Record_1413526a0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1413526a0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526a0

// @f4 0x1413526a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:1243
namespace f4m_1413526b0 {
struct Record_1413526b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_2(const Record_1413526b0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526b0

// @f4 0x1413526b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1243
namespace f4m_1413526c0 {
struct Record_1413526c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_3(const Record_1413526c0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526c0

// @f4 0x1413526c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1243
namespace f4m_1413526d0 {
struct Record_1413526d0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_4(const Record_1413526d0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526d0

// @f4 0x1413526d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1243
namespace f4m_1413526e0 {
struct Record_1413526e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_5(const Record_1413526e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526e0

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

// @f4 0x141352740
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:163
namespace f4m_141352750 {
extern char DAT_14381068c;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14381068c;
}
}   // namespace f4m_141352750

// @f4 0x141352750
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:163
namespace f4m_141352760 {
extern char DAT_143810690;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_143810690;
}
}   // namespace f4m_141352760

// @f4 0x141352760
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:163
namespace f4m_141352770 {
extern char DAT_143810688;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_3() const
{
    return &DAT_143810688;
}
}   // namespace f4m_141352770

// @f4 0x141352770
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:163
namespace f4m_141352780 {
extern char DAT_143810684;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_4() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_4() const
{
    return &DAT_143810684;
}
}   // namespace f4m_141352780

// @f4 0x141352780
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_141352790 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141352790

// @f4 0x141352790
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1413527a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527a0

// @f4 0x1413527a0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1413527b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527b0

// @f4 0x1413527b0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1413527c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527c0

// @f4 0x1413527c0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1413527d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527d0

// @f4 0x1413527d0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1413527e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527e0

// @f4 0x1413527e0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1413527f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527f0

// @f4 0x1413527f0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141352800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141352800

// @f4 0x141352800
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:916
namespace f4m_141352810 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141352810
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141352810* next;
};

struct Table_FUN_141352810
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141352810* entries;
};

void BSTScatterTableKernel_SetAt_6(Table_FUN_141352810* table, Entry_FUN_141352810* entries, unsigned int hash, Entry_FUN_141352810* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_141352810* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141352810* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141352810* entries = (Entry_FUN_141352810*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141352810), 0, false);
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
        Entry_FUN_141352810* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141352810

// @f4 0x141352910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:916
namespace f4m_141352920 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141352920
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141352920* next;
};

struct Table_FUN_141352920
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141352920* entries;
};

void BSTScatterTableKernel_SetAt_7(Table_FUN_141352920* table, Entry_FUN_141352920* entries, unsigned int hash, Entry_FUN_141352920* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_141352920* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141352920* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141352920* entries = (Entry_FUN_141352920*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141352920), 0, false);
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
        Entry_FUN_141352920* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_7(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141352920

// @f4 0x141352a20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:916
namespace f4m_141352a30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct ScatterEntry
{
    uint32_t key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable;
bool BSTScatterTableKernel_SetAt_8(ScatterTable* table, ScatterEntry* buckets, uint32_t hash, const ScatterEntry* entry);

struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t nextFree;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* buckets;

    __forceinline void Allocate(uint32_t newCapacity)
    {
        ScatterEntry* newBuckets = static_cast<ScatterEntry*>(
            MemoryManager_Allocate(GetMemoryManager(), static_cast<size_t>(newCapacity) * sizeof(ScatterEntry), 0, false));
        capacity = newCapacity;
        freeEntries = newCapacity;
        buckets = newBuckets;
        nextFree = newCapacity;
        if (newBuckets)
        {
            for (; newCapacity; --newCapacity, ++newBuckets)
                newBuckets->next = 0;
        }
    }

    void BSTScatterTableBase_Rehash_4();
};

void ScatterTable::BSTScatterTableBase_Rehash_4()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldBuckets = buckets;
    Allocate(oldCapacity ? oldCapacity * 2 : 8);

    if (oldBuckets)
    {
        ScatterEntry* entry = oldBuckets;
        while (oldCapacity)
        {
            --oldCapacity;
            if (entry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_8(this, buckets, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(GetMemoryManager(), oldBuckets, false);
    }
}
}   // namespace f4m_141352a30

// @f4 0x141352b30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:916
namespace f4m_141352b40 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141352b40
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141352b40* next;
};

struct Table_FUN_141352b40
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141352b40* entries;
};

void BSTScatterTableKernel_SetAt_9(Table_FUN_141352b40* table, Entry_FUN_141352b40* entries, unsigned int hash, Entry_FUN_141352b40* source);

void BSTScatterTableBase_Rehash_5(Table_FUN_141352b40* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141352b40* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141352b40* entries = (Entry_FUN_141352b40*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141352b40), 0, false);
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
        Entry_FUN_141352b40* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_9(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141352b40

// @f4 0x141352c40
// BSTSmartPointerIntrusiveRefCount<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts>::Release   bstsmartpointer.h:428
namespace f4m_141352c50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            BSTArray_dtor((arg0 + 0x8));
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_141352c50

// @f4 0x141352c90
// BSTSmartPointerIntrusiveRefCount<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts>::Release   bstsmartpointer.h:428
namespace f4m_141352ca0 {
struct FUN_141352ca0_Object {
    volatile long refCount;
    uint8_t reserved0[4];
    uint8_t first[0x20];
    uint8_t second[1];
};

void BSTScatterTableBase_dtor(void* member);
void BSTArray_dtor_2(void* member);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Drops a reference; at zero destroys the two members and frees the object through the pool.
void BSTSmartPointerIntrusiveRefCount_Release_2(FUN_141352ca0_Object* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        BSTScatterTableBase_dtor(object->second);
        BSTArray_dtor_2(object->first);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141352ca0

// @f4 0x141352cf0
// BSTSmartPointerIntrusiveRefCount<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts>::Release   bstsmartpointer.h:428
namespace f4m_141352d00 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_4(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_5(void* item);

// A BSIntrusiveRefCounted container.
struct Shared141352d00 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_3(Shared141352d00* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_4(shared->contents, BSTScatterTableKernel_NoOpFunctor_5, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141352d00

// @f4 0x141352d50
// BSTSmartPointerIntrusiveRefCount<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts>::Release   bstsmartpointer.h:428
namespace f4m_141352d60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_4(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            BSTArray_dtor((arg0 + 0x8));
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_141352d60

// @f4 0x141352da0
// BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141352db0 {
struct Ref_141352db0 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct Item_141352db0 {
    uint64_t unk00;
    Ref_141352db0* ptr;
};

struct Arr_141352db0 {
    Item_141352db0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x141352db0
void BSTArray_Remove(Arr_141352db0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Item_141352db0* it = arr->data;
        if (it) {
            if (size) {
                Ref_141352db0** pIt = &it->ptr;
                size_t i = size;
                do {
                    Ref_141352db0* p = *pIt;
                    if (p && _InterlockedDecrement(&p->refCount) == 0) {
                        p->Destroy(1);
                    }
                    pIt += 2;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_141352db0* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            Ref_141352db0* p = it->ptr;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_141352db0));
    arr->base.size -= count;
}
}   // namespace f4m_141352db0

// @f4 0x141352e90
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPo   bsthashmap.h:238
namespace f4m_141352ea0 {
struct UnkMap_141352ea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141352ea0
{
    uint64_t unk00;
    UnkMap_141352ea0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_141352ea0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_141352ea0* a_this, const uint32_t* a_key)
{
    UnkMap_141352ea0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141352ea0

// @f4 0x141352ee0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BST   bsthashmap.h:238
namespace f4m_141352ef0 {
struct UnkMap_141352ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141352ef0
{
    uint64_t unk00;
    UnkMap_141352ef0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_141352ef0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_141352ef0* a_this, const uint32_t* a_key)
{
    UnkMap_141352ef0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141352ef0

// @f4 0x141352f30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPoin   bsthashmap.h:238
namespace f4m_141352f40 {
struct UnkMap_141352f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141352f40
{
    uint64_t unk00;
    UnkMap_141352f40 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_141352f40* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_3(UnkOwner_141352f40* a_this, const uint32_t* a_key)
{
    UnkMap_141352f40* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141352f40

// @f4 0x141352f80
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPoin   bsthashmap.h:238
namespace f4m_141352f90 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl BSCRC32_GenerateCRC(uint32_t* crcOut, uint32_t key, uint32_t init);

// AlwaysMatchFunctor  // src: PDB 1.10.155
struct AlwaysMatchFunctor {
    char unused;
};

// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt_4(void* table, void* pTable, uint32_t crc,
                           const uint32_t* key, AlwaysMatchFunctor* functor);

// BSTDefaultScatterTable<...>  // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTHashMapBase<...>  // src: PDB 1.10.155
struct HashMapBase {
    void* base;
    ScatterTable table;
};

// BSTHashMapBase<...>::Remove  // src: PDB 1.10.155
bool BSTHashMapBase_Remove_4(HashMapBase* self, uint32_t* aKey)
{
    ScatterTable* scatterTable = &self->table;
    uint32_t aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, *aKey, 0);
    AlwaysMatchFunctor functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(scatterTable, scatterTable->pTable, aiCRC, aKey, &functor);
}
}   // namespace f4m_141352f90

// @f4 0x141352fd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:691
namespace f4m_141352fe0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_141352fe0

// @f4 0x141352ff0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:691
namespace f4m_141353000 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_141353000

// @f4 0x141353010
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:691
namespace f4m_141353020 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_141353020

// @f4 0x141353030
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:691
namespace f4m_141353040 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_4(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_4(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_4(self, a, b, c, scratch);
}
}   // namespace f4m_141353040

// @f4 0x141353050
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1159
namespace f4m_141353060 {
struct UnkMap_141353060
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_141353060* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_141353060* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141353060

// @f4 0x1413530a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:1159
namespace f4m_1413530b0 {
struct UnkMap_1413530b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1413530b0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_2(UnkMap_1413530b0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1413530b0

// @f4 0x1413530f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1159
namespace f4m_141353100 {
struct UnkMap_141353100
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_141353100* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_3(UnkMap_141353100* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141353100

// @f4 0x141353140
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1159
namespace f4m_141353150 {
struct UnkMap_141353150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_141353150* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_4(UnkMap_141353150* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141353150

// @f4 0x1413531d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:370
namespace f4m_1413531e0 {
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
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_1413531e0

// @f4 0x141353320
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVSto   bstscattertable.h:370
namespace f4m_141353330 {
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
bool BSTScatterTableKernel_SetAt_7(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_141353330

// @f4 0x141353470
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:370
namespace f4m_141353480 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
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
}   // namespace f4m_141353480

// @f4 0x1413535c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:370
namespace f4m_1413535d0 {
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
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_1413535d0

// @f4 0x141353710
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTS   bstscattertable.h:1077
namespace f4m_141353720 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141353720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141353720* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_141353720* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_141353720* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_141353720

// @f4 0x1413537a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::`anonymous namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStora   bstscattertable.h:1077
namespace f4m_1413537b0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1413537b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1413537b0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_1413537b0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_1413537b0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_1413537b0

// @f4 0x141353830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1077
namespace f4m_141353840 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141353840
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_141353840* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_141353840* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_7(HashMap_141353840* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_141353840

// @f4 0x1413538c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:1077
namespace f4m_1413538d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1413538d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_1413538d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_1413538d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_8(HashMap_1413538d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_1413538d0

// @f4 0x142ad41b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad41c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad41c0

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

// @f4 0x142ad4220
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad4230 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad4230

// @f4 0x142ad4240
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad4250 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad4250

// @f4 0x142ad4270
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad4280 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad4280

// @f4 0x142ad42a0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad42b0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad42b0

// @f4 0x142ad42d0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad42e0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad42e0

// @f4 0x142ad4300
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad4310 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad4310

// @f4 0x142ad4330
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad4340 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad4340

// @f4 0x142ad4360
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad4370 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adcfe4;
extern float DAT_145adcfe8;

// Static initializer: sets all three components of the vector to the same scale.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145adcfe4 = fBS2HkScaleSC_f;
    DAT_145adcfe8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad4370

// @f4 0x142ad4390
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad43a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adcfd4;
extern float DAT_145adcfd8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adcfd4 = fHk2BSScaleSC;
	DAT_145adcfd8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad43a0

// @f4 0x142bf78f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf7900 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf7900

// @f4 0x142bf7900
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf7910 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf7910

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

// @f4 0x142bf7930
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7940 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by BSScript_Constants_destroy_sBaseObjectNameC.
void BSScript_Constants_destroy_sBaseObjectNameC()
{
    BSFixedString_dtor(&sBaseObjectNameC_f);
}
}   // namespace f4m_142bf7940

// @f4 0x142bf7940
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7950 {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_f;

void BSScript_Constants_destroy_sEmptyStateNameC()
{
    BSFixedString_dtor(&sEmptyStateNameC_f);
}
}   // namespace f4m_142bf7950

// @f4 0x142bf7950
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7960 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by BSScript_Constants_destroy_sSelfVarNameC.
void BSScript_Constants_destroy_sSelfVarNameC()
{
    BSFixedString_dtor(&sSelfVarNameC_f);
}
}   // namespace f4m_142bf7960

// @f4 0x142bf7960
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7970 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by BSScript_Constants_destroy_sStateVarNameC.
void BSScript_Constants_destroy_sStateVarNameC()
{
    BSFixedString_dtor(&sStateVarNameC_f);
}
}   // namespace f4m_142bf7970

// @f4 0x142bf7970
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7980 {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_f;

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f);
}
}   // namespace f4m_142bf7980

// @f4 0x142bf7980
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf7990 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by ScriptShared_destroy_sUserFlagConditional.
void ScriptShared_destroy_sUserFlagConditional()
{
    BSFixedString_dtor(&sUserFlagConditional_f);
}
}   // namespace f4m_142bf7990
