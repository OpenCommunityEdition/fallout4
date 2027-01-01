#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSSpinLock.h"
#include <io.h>
#include <type_traits>
#include <string.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"

// @f4 0x140cec4f0
// BGSSaveLoadThread::ExecuteTask   bgssaveloadmanager.cpp:830
namespace f4m_140cec500 {
// BGSSaveLoadThread::ExecuteTask  src: PDB 1.10.155 0x140cec500

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;

private:
    const char* data;
};

class BGSSaveLoadFile;

class BGSSaveLoadManager {
public:
    void CloseSaveFile(BGSSaveLoadFile* file, bool unk);
    void BuildSaveGameList(uint64_t unk);
    void DeleteSaveFile(const char* name, int unk, bool unk2);

    uint8_t unk00[0xd8];
    uint64_t unkD8;
    uint8_t unkE0[0x50];
    BGSSaveLoadFile* currentFile;
};

extern BGSSaveLoadManager* pSaveLoadManager;

class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility& QInstance();

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Execute();
};

struct Task {
    Task() : op(0), file(0), callback(0) {}

    uint32_t op;
    BGSSaveLoadFile* file;
    void (*callback)(bool);
    BSFixedString name;
};

struct TaskQueue {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetTask(Task* task);
};

struct BGSSaveLoadThread {
    uint8_t unk00[0x51];
    bool busy;
    uint8_t unk52[0x2e];
    TaskQueue queue;
};

void BGSSaveLoadThread_ExecuteTask(BGSSaveLoadThread* self)
{
    self->busy = true;

    Task task;

    while (self->queue.GetTask(&task)) {
        uint32_t op = task.op;
        bool closed = false;
        bool deleteFile = false;

        if (op & 1) {
            if (task.file != pSaveLoadManager->currentFile) {
                pSaveLoadManager->CloseSaveFile(task.file, true);
            }
            closed = true;
            deleteFile = closed;
        } else if (op & 2) {
            if (task.file != pSaveLoadManager->currentFile) {
                pSaveLoadManager->CloseSaveFile(task.file, true);
            }
            closed = true;
            deleteFile = closed;
        } else if (op & 4) {
            pSaveLoadManager->BuildSaveGameList(pSaveLoadManager->unkD8);
            closed = true;
        } else if (op & 8) {
            BSSaveDataSystemUtility::QInstance().Execute();
        }

        if (closed) {
            if (task.name.QLength() != 0) {
                pSaveLoadManager->DeleteSaveFile(task.name.QString(), -1, deleteFile);
            }
        }

        if (task.callback) {
            task.callback(closed);
        }
    }

    self->busy = false;
}
}   // namespace f4m_140cec500

// @f4 0x140cec630
// BGSSaveLoadManager::BGSSaveLoadManager   bgssaveloadmanager.cpp:912
namespace f4m_140cec640 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SaveArray {
    SaveArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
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
// The end marks of the manager's maps.  src: reasoned
extern uint32_t DAT_143789d24;
extern uint32_t DAT_143789d28;
extern uint32_t DAT_1436dba00;

// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
// A thread of the engine.  src: PC_PDB_2019 (class name)
class BSThread {
public:
    // The stack size of a new thread.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum StackSize {
        kStackSize_32K = 0x8000
    };
    virtual ~BSThread();
    // src: PC_PDB_2019 (bound names)
    bool Initialize(StackSize stackSize, const char* name);
    void SetThreadPriority(int priority);
};
// The thread that writes and reads save games.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadThread : public BSThread {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadThread();
    virtual ~BGSSaveLoadThread();
    uint8_t pad08[0x58];
};

// Receives events of one type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace SPECIALMenuEvent {
    // The player renamed the character.  src: PC_PDB_2019 (struct name)
    struct NameChangedEvent;
}
namespace PlayerDifficultySettingChanged {
    // The player changed the difficulty.  src: PC_PDB_2019 (struct name)
    struct Event;
}
// SPECIALMenuEvent::UnregisterSink, which the Buffout 4 PDB calls RegisterSink(BSTEventSink<NameChangedEvent>*)
// src: PC_PDB_2019 0x140bb8650
void SPECIALMenuEvent_RegisterSink(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* sink);
// PlayerDifficultySettingChanged::UnregisterSink, which the Buffout 4 PDB calls RegisterSink(BSTEventSink<Event>*)
// src: PC_PDB_2019 0x140e96820
void PlayerDifficultySettingChanged_RegisterSink(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
// The anonymous-namespace player ID updater, the sink that watches the difficulty.  src: PC_PDB_2019 (data name)
extern BSTEventSink<PlayerDifficultySettingChanged::Event> DAT_143789d18;

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// A save game image for the system's save utility.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSSaveDataSystemUtilityImage {
    BSSaveDataSystemUtilityImage() : pBuffer(0), uiSize(0), pFileName(0) {}
    void* pBuffer;
    uint32_t uiSize;
    const char* pFileName;
};
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
class BGSSaveLoadFileEntry;
class BGSSaveLoadFile;
class NiTexture;

// Writes and loads save games.  src: PC_PDB_2019 (class name, base and layout)
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadManager();
    virtual ~BGSSaveLoadManager();

    SaveArray SaveGameListA;                                // +08  (of BGSSaveLoadFileEntry pointers)
    bool bIsSaveListBuilt;                                  // +20
    uint32_t iSaveGameCount;                                // +24
    uint32_t iCurrentSaveGameNumber;                        // +28
    uint64_t SaveGameListBuildID;                           // +30
    uint32_t uiCurrentAutoSaveNumber;                       // +38
    bool bSimulatedMode;                                    // +3C
    bool bAutosaveDisabledForDiskspace;                     // +3D
    uint32_t uiQueuedTasks;                                 // +40
    uint32_t SaveOperationDelayCounter;                     // +44
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;               // +48
    uint64_t uiLastSaveTime;                                // +50
    bool bSavingAllowed;                                    // +58
    char* pMostRecentSaveGame;                              // +60
    int32_t iMostRecentSaveGameDeviceID;                    // +68
    BSTHashMap<&DAT_143789d24> PlayerIDNameMap;             // +70  (uint64_t to BSFixedString)
    BSTHashMap<&DAT_143789d28> EditorIdLocationMap;         // +A0  (BSFixedString to BSFixedString)
    uint64_t CurrentPlayerID;                               // +D0
    uint64_t DisplayPlayerID;                               // +D8
    BSFixedString SavefileNameToDelete;                     // +E0
    BSTHashMap<&DAT_1436dba00> AutosaveFileNames;           // +E8  (uint32_t to BSFixedString)
    BSFixedString QuicksaveFileName;                        // +118
    BSFixedString ExitsaveFileName;                         // +120
    bool bHasSaveData;                                      // +128
    BGSSaveLoadFile* pSaveLoadFile;                         // +130
    bool bReturnedFromSysUtil;                              // +138
    bool bSysUtilLoadDataComplete;                          // +139
    void (*pSysUtilSaveCompleteCallback)();                 // +140
    void (*pSysUtilLoadCompleteCallback)();                 // +148
    BSSaveDataSystemUtilityImage SaveDataCreateImage;       // +150
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;   // +168
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;  // +180
    NiPointer<NiTexture> spScreenshot;                      // +198
    uint8_t pad1A0[0x60];                                   // +1A0
    BGSSaveLoadThread SaveLoadTasksThread;                  // +200
};

// Builds the manager, registers it for name and difficulty changes and starts its thread.
// src: PC_PDB_2019 0x140cec640
BGSSaveLoadManager::BGSSaveLoadManager()
    : bIsSaveListBuilt(false), iSaveGameCount(0), iCurrentSaveGameNumber(0), SaveGameListBuildID(0),
      uiCurrentAutoSaveNumber(0), bSimulatedMode(false), bAutosaveDisabledForDiskspace(false), uiQueuedTasks(0),
      SaveOperationDelayCounter(0), pQueuedEntryToLoad(0), bSavingAllowed(true), pMostRecentSaveGame(0),
      iMostRecentSaveGameDeviceID(-1), CurrentPlayerID(0), DisplayPlayerID(0), SavefileNameToDelete(0),
      bHasSaveData(false), pSaveLoadFile(0), bReturnedFromSysUtil(true), bSysUtilLoadDataComplete(false),
      pSysUtilSaveCompleteCallback(0), pSysUtilLoadCompleteCallback(0)
{
    SPECIALMenuEvent_RegisterSink(this);
    PlayerDifficultySettingChanged_RegisterSink(&DAT_143789d18);
    uiLastSaveTime = GetTickCount64();
    SaveLoadTasksThread.Initialize(BSThread::kStackSize_32K, "SaveLoad thread");
    SaveLoadTasksThread.SetThreadPriority(-1);
}
}   // namespace f4m_140cec640

// @f4 0x140cec7f0
// BGSSaveLoadManager::~BGSSaveLoadManager   bgssaveloadmanager.cpp:929
namespace f4m_140cec800 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(c);
    }

    void CheckDelete(const long& c)
    {
        if (c == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class NiTexture : public NiRefObject
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& key, const typename Traits::key_type& value);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

private:
    template <class Func>
    void KillTable(Func& func, bool bFree);

    uint64_t pad00[5];
};

typedef BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8>
    FixedStringTraits;

template <>
inline BSTScatterTableBase<FixedStringTraits>::~BSTScatterTableBase()
{
    KillTable(NoOpFunctor, true);
}

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

template <class Key, class Value>
class BSTHashMap
{
public:
    uint64_t pad00;
    BSTScatterTable<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
        kTable;
};

class BSThread
{
public:
    virtual ~BSThread();

    unsigned char pad08[0x50 - 0x08];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}

    struct Count
    {
        ~Count() { uiCount = 0; }

        uint64_t uiCount;
    };

    unsigned char pad08[0x680 - 0x08];
    Count kCount;
    unsigned char pad688[0x700 - 0x688];
};

class BSWin32Handle
{
public:
    ~BSWin32Handle() { CloseHandle(hHandle); }

    HANDLE hHandle;
};

class __declspec(novtable) BGSSaveLoadThread : public BSThread
{
public:
    struct AsyncRequest
    {
    };

    ~BGSSaveLoadThread() { bRunning = false; }

    bool bRunning;
    BSWin32Handle kRequestEvent;
    unsigned char pad60[0x80 - 0x60];
    BSTMessageQueue<AsyncRequest> RequestQueue;
};

namespace SPECIALMenuEvent
{
struct NameChangedEvent;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

void SPECIALMenuEvent_UnregisterSink(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* pSink);
void PlayerDifficultySettingChanged_UnregisterSink(void* pSink);

extern char DAT_143789d18[];

class BGSSaveLoadFileEntry;
class BGSSaveLoadFile;

inline void BSFree(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& rArray, bool bDelete);

struct BSSaveDataSystemUtilityImage
{
    unsigned char pad00[0x18];
};

// src: PC_PDB_2019 0x140cec800
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
{
public:
    virtual ~BGSSaveLoadManager();

    BSTArray<BGSSaveLoadFileEntry*> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    unsigned __int64 SaveGameListBuildID;
    unsigned int uiCurrentAutoSaveNumber;
    bool bSimulatedMode;
    bool bAutosaveDisabledForDiskspace;
    unsigned int uiQueuedTasks;
    unsigned int SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    unsigned __int64 uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    BSTHashMap<unsigned __int64, BSFixedString> PlayerIDNameMap;
    BSTHashMap<BSFixedString, BSFixedString> EditorIdLocationMap;
    unsigned __int64 CurrentPlayerID;
    unsigned __int64 DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    BSTHashMap<unsigned int, BSFixedString> AutosaveFileNames;
    BSFixedString QuicksaveFileName;
    BSFixedString ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile* pSaveLoadFile;
    bool bReturnedFromSysUtil;
    bool bSysUtilLoadDataComplete;
    void* pSysUtilSaveCompleteCallback;
    void* pSysUtilLoadCompleteCallback;
    BSSaveDataSystemUtilityImage SaveDataCreateImage;
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;
    NiPointer<NiTexture> spScreenshot;
    unsigned char pad1a0[0x200 - 0x1a0];
    BGSSaveLoadThread SaveLoadTasksThread;
};

BGSSaveLoadManager::~BGSSaveLoadManager()
{
    SPECIALMenuEvent_UnregisterSink(this);
    PlayerDifficultySettingChanged_UnregisterSink(DAT_143789d18);
    ClearArray<BGSSaveLoadFileEntry, BSTArrayHeapAllocator>(SaveGameListA, true);
    bIsSaveListBuilt = false;
    iSaveGameCount = 0;
    BSFree(pMostRecentSaveGame);
}
}   // namespace f4m_140cec800

// @f4 0x140cec950
// BGSSaveLoadManager::Create   bgssaveloadmanager.cpp:870
namespace f4m_140cec960 {
// src: PC_PDB_2019 0x140cec960


enum MEM_CONTEXT {
    MEM_CONTEXT_SAVELOAD = 0x58
};

// Thread-local active memory allocation context (.tls + 0x9c0).
extern __declspec(thread) MEM_CONTEXT etMemContextS;

struct AutoMemContext {
    AutoMemContext(MEM_CONTEXT eNewContext) {
        m_eOldContext = etMemContextS;
        etMemContextS = eNewContext;
    }

    ~AutoMemContext() {
        etMemContextS = m_eOldContext;
    }

    MEM_CONTEXT m_eOldContext;
};

class BSSaveDataSystemUtility {
public:
    enum RESULT {};

    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual uint32_t vslot05(const char* apName, uint64_t a2, uint64_t a3);

    static BSSaveDataSystemUtility& QInstance();

    // Unmodeled base/utility members up to callback pointers at +0x268..+0x278.
    uint64_t m_sysUtilState[0x260 / 8];
    void (*pSysUtilDeleteCompleteCallback)(RESULT);
    uint64_t (*pSysUtilSaveIdCallback)(const char*);
    void (*pSysUtilLoadNameCallback)(uint64_t, BSFixedString&);
};

class BGSSaveLoadFile;
class BGSSaveLoadFileEntry;
class NiTexture;

template <class T>
struct BGSSaveArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Layout matches PC_PDB_2019 (offsets 8..296, total size 0x980 / 2432 bytes).
class BGSSaveLoadManager {
public:
    BGSSaveLoadManager();
    static void Create();

protected:
    static void SysUtilDeleteCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult);

public:
    void* vtbl; // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
    BGSSaveArray<BGSSaveLoadFileEntry*> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    uint64_t SaveGameListBuildID;
    unsigned int uiCurrentAutoSaveNumber;
    bool bSimulatedMode;
    bool bAutosaveDisabledForDiskspace;
    unsigned int uiQueuedTasks;
    unsigned int SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    uint64_t uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    uint64_t PlayerIDNameMap[6];
    uint64_t EditorIdLocationMap[6];
    uint64_t CurrentPlayerID;
    uint64_t DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    uint64_t AutosaveFileNames[6];
    BSFixedString QuicksaveFileName;
    BSFixedString ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile* pSaveLoadFile;
    bool bReturnedFromSysUtil;
    bool bSysUtilLoadDataComplete;
    void* pSysUtilSaveCompleteCallback;
    void* pSysUtilLoadCompleteCallback;
    uint64_t SaveDataCreateImage[3];
    uint64_t SaveDataBackgroundImage[3];
    uint64_t SaveDataIconEncodedImage[3];
    NiTexture* spScreenshot;
    uint64_t SaveLoadTasksThread[(2432 - 416) / 8];
};

extern BGSSaveLoadManager* pSaveLoadManager;
// 0-arg vslot +0x98 thunk (/OPT:ICF-folded with ValidateUserAsync at 0x14292c1c0).
extern bool BSSaveDataSystemUtility_GetCanSave(BSSaveDataSystemUtility*);
extern uint64_t TranslateFileIDToPlayerID(const char*);
extern void TranslatePlayerIDToPlayerNameSuffix_f(uint64_t, BSFixedString&);

void BGSSaveLoadManager::Create() {
    AutoMemContext memCtx(MEM_CONTEXT_SAVELOAD);

    void* pMem = MemoryManager::Instance().Allocate(sizeof(BGSSaveLoadManager), 0, false);
    if (pMem) {
        pSaveLoadManager = new (pMem) BGSSaveLoadManager();
    } else {
        pSaveLoadManager = 0;
    }

    pSaveLoadManager->bHasSaveData =
        (BSSaveDataSystemUtility_GetCanSave(&BSSaveDataSystemUtility::QInstance()) &&
         BSSaveDataSystemUtility::QInstance().vslot05("-SAVE-", 0, 0) != 0) ? true : false;

    BSSaveDataSystemUtility::QInstance().pSysUtilDeleteCompleteCallback =
        &BGSSaveLoadManager::SysUtilDeleteCompleteCallback;
    BSSaveDataSystemUtility::QInstance().pSysUtilSaveIdCallback = &TranslateFileIDToPlayerID;
    BSSaveDataSystemUtility::QInstance().pSysUtilLoadNameCallback = &TranslatePlayerIDToPlayerNameSuffix_f;
}
}   // namespace f4m_140cec960

// @f4 0x140ced1c0
// BGSSaveLoadManager::SaveGame   bgssaveloadmanager.cpp:1190
namespace f4m_140ced1d0 {
// 2026-12-07 wave 1207c: MATCH under /O2 /GS- /MD /GR (no /EHsc; game frame has no EH). Fix: compare as (player != display).
// _access/_strnicmp/DeleteFileA from system headers; kit BSTEventSink/BSTArray. Remaining Q5 flags: local copies of types the kit lacks or lacks members of (BSTEventSource::Notify).


extern unsigned BSFixedString_QLength(const BSFixedString*);
extern const char* BSFixedString_QString(const BSFixedString*);
extern BSFixedString* BSFixedString_ctor(BSFixedString*);
extern BSFixedString& BSFixedString_op_assign(BSFixedString*, BSFixedString*);
extern void BSFixedString_dtor(BSFixedString*);

class BGSSaveLoadFile {
public:
    static BGSSaveLoadFile* CreateFileA(const char*, bool, unsigned);
    void SetSaveFileName(const char*);
    bool Open();
};

class BSSaveDataSystemUtility {
public:
    virtual ~BSSaveDataSystemUtility();
    void (*pSaveDataEventCallback)();
    bool bIsActive;
    uint64_t FilterID;
    static BSSaveDataSystemUtility& QInstance();
};

enum SaveLoadMessageType { SaveAttempted = 3, SavingDisallowed = 6 };

class SaveLoadMessageTypeEvent {
public:
    SaveLoadMessageType value;
    bool hasValue;
};


template<class T> class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
    void Notify(const T&);
};

template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T> struct BSTSDMTraits {};
template<class T> struct BSTSingletonSDMBase : BSTSDMTraits<T>, BSTSingletonSDMOpStaticBuffer<T> {};
template<class T> struct BSTSingletonSDM : BSTSingletonSDMBase<T> {};
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent> {
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    BSTEventSource<KillSDMEvent> EventSourceSDMKiller;

    template<class T> class EventSource : public BSTSingletonSDM<EventSource<T> >,
                                          public BSTEventSink<KillSDMEvent>,
                                          public BSTEventSource<T> {
    public:
        EventSource(void*);
    };
};

typedef BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent> MessageSource;
extern MessageSource* DAT_145a642f0;
extern BSTGlobalEvent* DAT_1458cec18;
extern std::aligned_storage<104,8>::type DAT_145a64390;

template<class Key, class Value> struct BSTHashMapTraits {};
template<class Key> struct BSTScatterTableDefaultHashPolicy {};
template<class Key, class Value> struct BSTScatterTableTraits {};
template<class Entry> struct BSTScatterTableHeapAllocator {};
template<class Key, class Value> struct BSTScatterTableEntry;
template<class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    unsigned uiSize, uiFree, uiLastFree;
    BSTScatterTableEntry<Key, Value>* pTerminator;
};
template<class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> > {
    BSTScatterTableEntry<Key, Value>* pTable;
};
template<class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value> {};

class BGSSaveLoadFileEntry;
class SPECIALMenuEvent { public: struct NameChangedEvent; };
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    enum SAVEFILE_CATEGORY { DefaultCategory };
    BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned iSaveGameCount, iCurrentSaveGameNumber;
    uint64_t SaveGameListBuildID;
    unsigned uiCurrentAutoSaveNumber;
    bool bSimulatedMode, bAutosaveDisabledForDiskspace;
    unsigned uiQueuedTasks, SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    uint64_t uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    BSTHashMap<uint64_t, BSFixedString> PlayerIDNameMap;
    BSTHashMap<BSFixedString, BSFixedString> EditorIdLocationMap;
    uint64_t CurrentPlayerID, DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    BSTHashMap<unsigned, BSFixedString> AutosaveFileNames;
    BSFixedString QuicksaveFileName, ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile* pSaveLoadFile;

    bool IsSavingAllowed() const;
    void GenerateSaveFileName(char*, bool, SAVEFILE_CATEGORY);
    void GetFullPath(const char*, char*, bool);
    bool SaveGameOnMemory(BGSSaveLoadFile*, int, unsigned, bool);
    void CloseSaveFile(BGSSaveLoadFile*, bool);
    void DeleteSaveFile(const char*, int, bool);
    uint64_t QDisplayPlayerID() const { return DisplayPlayerID; }
    uint64_t QCurrentPlayerID() const { return CurrentPlayerID; }

    void ChangeDisplayPlayerID(uint64_t player);

    void SendSaveLoadMessageEvent(SaveLoadMessageType message);

    enum SAVEFILE_TYPE { DefaultBuffer, LargeBuffer };
    BGSSaveLoadFile* OpenSaveFile(const char* name, bool write, SAVEFILE_TYPE type, int device);

    bool SaveGame(const char*, int, unsigned, bool);
};

inline BGSSaveLoadFile* BGSSaveLoadManager::OpenSaveFile(const char* name, bool write, SAVEFILE_TYPE type, int device) {
    char path[260];
    GetFullPath(name, path, write);
    unsigned bufferSize = type == LargeBuffer ? 0x200000 : 0x10000;
    if (write && _access(path, 0) != -1)
        DeleteFileA(path);
    BGSSaveLoadFile* file = BGSSaveLoadFile::CreateFileA(path, write, bufferSize);
    if (file) {
        file->SetSaveFileName(name);
        file->Open();
    }
    return file;
}

// src: PC_PDB_2019 0x140ced1d0
bool BGSSaveLoadManager::SaveGame(const char* apFileName, int aiDeviceID, unsigned auiOutputStats, bool abCompress)
{
    bool saved = false;

    if (IsSavingAllowed()) {
        char pgeneratedFileName[260];
        if (!apFileName) {
            GenerateSaveFileName(pgeneratedFileName, false, DefaultCategory);
            apFileName = pgeneratedFileName;
        }
        BGSSaveLoadFile* file = pSaveLoadFile ? pSaveLoadFile : OpenSaveFile(apFileName, true, DefaultBuffer, aiDeviceID);
        if (SaveGameOnMemory(file, aiDeviceID, auiOutputStats, abCompress)) {
            if (file != pSaveLoadFile)
                CloseSaveFile(file, true);
            saved = true;
            if (BSFixedString_QLength(&SavefileNameToDelete)) {
                DeleteSaveFile(BSFixedString_QString(&SavefileNameToDelete), -1, false);
                BSFixedString empty;
                BSFixedString_op_assign(&SavefileNameToDelete, BSFixedString_ctor(&empty));
                BSFixedString_dtor(&empty);
            }
            if (!QDisplayPlayerID())
                ChangeDisplayPlayerID(QCurrentPlayerID());
            bHasSaveData = true;
        }
        SendSaveLoadMessageEvent(SaveAttempted);
    } else if ((!apFileName || _strnicmp(apFileName, "Autosave", 8)) && !(uiQueuedTasks & 2)) {
        SendSaveLoadMessageEvent(SavingDisallowed);
    }
    return saved;
}

inline void BGSSaveLoadManager::ChangeDisplayPlayerID(uint64_t player) {
    uint64_t& display = DisplayPlayerID;
    if (player != display) {
        display = player;
        BSSaveDataSystemUtility::QInstance().FilterID = player;
    }
}

inline void BGSSaveLoadManager::SendSaveLoadMessageEvent(SaveLoadMessageType message) {
    SaveLoadMessageTypeEvent event = {message, true};
    if (!DAT_145a642f0)
        DAT_145a642f0 = new (&DAT_145a64390) MessageSource(&DAT_1458cec18->EventSourceSDMKiller);
    DAT_145a642f0->Notify(event);
}
}   // namespace f4m_140ced1d0

// @f4 0x140cee020
// BGSSaveLoadManager::Quickload   bgssaveloadmanager.cpp:1813
namespace f4m_140cee030 {
class MemoryManager
{
public:
	void Deallocate(void* apMemory, bool abAligned);
	static MemoryManager& GetSingleton();

protected:
	static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* begin() { return !size ? 0 : static_cast<T*>(this->data); }
	T* end() { return !size ? 0 : static_cast<T*>(this->data) + size; }
	T* rbegin() { return !size ? 0 : static_cast<T*>(this->data) + (size - 1); }
	T* rend() { return !size ? 0 : static_cast<T*>(this->data) - 1; }

	void clear()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

class BGSSaveLoadFileEntry
{
public:
	~BGSSaveLoadFileEntry();
	bool IsQuicksave();

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	char* pFileName;
};

namespace BSJobs
{
	class JobList
	{
	public:
		void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
		void Submit(JobList* apParent, bool abWait);
		bool TryWait();
		void BSJobs_JobList_Reset();
		void Reset() { BSJobs_JobList_Reset(); }
	};
}

extern BSJobs::JobList LoadGameJob_JList;

class BGSSaveLoadManager;

namespace LoadGameJob
{
	void JobFn(void* apData);

	struct Data
	{
		Data(BGSSaveLoadManager* apManager, const char* apFileName) : pManager(apManager), pFileName(apFileName), iDeviceID(-1), uiFlags(0), bUnk38(false), bUnk39(true), bLoaded(false) {}

		BGSSaveLoadManager* pManager;
		const char* pFileName;
		int iDeviceID;
		unsigned int uiFlags;
		bool bUnk38;
		bool bUnk39;
		bool bLoaded;
	};
}

class Main
{
public:
	static void ProcessWindowsMessages();
};

class SaveLoadMessageTypeEvent
{
public:
	SaveLoadMessageTypeEvent(int aiType, bool abValue) : iType(aiType), bValue(abValue) {}

	int iType;
	bool bValue;
};

template <class Event>
class BSTEventSource
{
public:
	void Notify(const Event& arEvent);
};

class BSTGlobalEvent
{
public:
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* apList);

		uint64_t unk00;
		uint64_t unk08;
		BSTEventSource<Event> Source;
	};

	uint64_t unk00;
	uint64_t unk08;
	char EventSourceList[0x10];
};

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* DAT_145a642f0;
extern char DAT_145a64390[];

class BGSSaveLoadManager
{
public:
	virtual ~BGSSaveLoadManager();

	void BuildSaveGameList(unsigned __int64 auiPlayerID);
	bool Quickload();

	__forceinline bool LoadQuicksave()
	{
		for (BGSSaveLoadFileEntry** it = SaveGameListA.rbegin(); it != SaveGameListA.rend(); --it)
		{
			if ((*it)->IsQuicksave())
			{
				const char* fileName = (*it)->pFileName;
				if (fileName && *fileName)
				{
					LoadGameJob::Data job(this, fileName);
					LoadGameJob_JList.AddJob(LoadGameJob::JobFn, &job, 0);
					LoadGameJob_JList.Submit(0, false);
					while (!LoadGameJob_JList.TryWait())
						Main::ProcessWindowsMessages();
					LoadGameJob_JList.Reset();
					if (job.bLoaded)
						return true;
				}
				break;
			}
		}
		return false;
	}


	BSTArray<BGSSaveLoadFileEntry*> SaveGameListA;
	bool bIsSaveListBuilt;
	unsigned int iSaveGameCount;
	char pad28[0xa8];
	unsigned __int64 CurrentPlayerID;
};

// src: PC_PDB_2019 0x140cee030
bool BGSSaveLoadManager::Quickload()
{
	BuildSaveGameList(CurrentPlayerID);
	bool loaded = LoadQuicksave();
	if (!loaded)
	{
		SaveLoadMessageTypeEvent event(5, true);
		if (!DAT_145a642f0)
			DAT_145a642f0 = new (DAT_145a64390) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(DAT_1458cec18->EventSourceList);
		DAT_145a642f0->Source.Notify(event);
	}
	for (BGSSaveLoadFileEntry* entry : SaveGameListA)
		delete entry;
	SaveGameListA.clear();
	bIsSaveListBuilt = false;
	iSaveGameCount = 0;
	return loaded;
}
}   // namespace f4m_140cee030

// @f4 0x140cefc20
// BGSSaveLoadManager::IsSaveFileNameModded   bgssaveloadmanager.cpp:3671
namespace f4m_140cefc30 {
struct SavefileMetadata
{
    char szFileName[260];                 // fixed path buffer (strcpy_s 0x104)
    uint32_t uiUnknown104;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint32_t uiUnknown118;
    uint32_t uiUnknown11C;
    uint64_t uiUnknown120;
    void* pUnknown128;
    uint32_t uiUnknown130;
    uint32_t uiUnknown134;
    void* pUnknown138;
    uint32_t uiUnknown140;
    uint32_t uiUnknown144;
    void* pUnknown148;
    uint32_t uiUnknown150;
    uint32_t uiUnknown154;
    bool bUnknown158;
    bool bUnknown159;
    bool bUnknown15A;
    bool bModded;                         // guess: set from the file name
    bool bUnknown15C;

    SavefileMetadata()
        : uiUnknown110(0), uiUnknown118(0), uiUnknown11C(0), uiUnknown120(0), pUnknown128(0), uiUnknown130(0),
          pUnknown138(0), uiUnknown140(0), pUnknown148(0), uiUnknown150(0), bUnknown158(false),
          bUnknown159(false), bUnknown15A(false), bModded(false), bUnknown15C(false)
    {
        memset(szFileName, 0, sizeof(szFileName));
    }
    ~SavefileMetadata();
    void FillDataFromFileName(const char* apFileName);
};

class BGSSaveLoadManager
{
public:
    static bool IsSaveFileNameModded(char const* apSaveFileName);
};

// src: PC_PDB_2019 0x140cefc30
bool BGSSaveLoadManager::IsSaveFileNameModded(char const* apSaveFileName)
{
    if (apSaveFileName)
    {
        SavefileMetadata nameParser;
        nameParser.FillDataFromFileName(apSaveFileName);
        return nameParser.bModded;
    }
    return false;
}
}   // namespace f4m_140cefc30

// @f4 0x140cf07f0
// BGSSaveLoadManager::ExecuteSystemUtilityLoad   bgssaveloadmanager.cpp:4214
namespace f4m_140cf0800 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSaveDataSystemUtilityFile;
class BSSystemUtility;

extern void MemoryManager_CleanCompactingStore(MemoryManager* apManager, bool abFull);
extern void BSSystemUtility_Update(BSSystemUtility* apUtility);

class BSSaveDataSystemUtility
{
public:
    enum RESULT
    {
        RESULT_OK = 0
    };

    class SaveDataEntry
    {
    public:
        struct FileTime
        {
            uint32_t dwLowDateTime;
            uint32_t dwHighDateTime;
        };

        SaveDataEntry()
            : bValid(false)
            , uiMetadata(0)
            , usDeviceID(0)
            , usFlags(0)
        {
            cFileName[0] = '\0';
            memset(&stFileTime, 0, sizeof(stFileTime));
        }

        char cFileName[0x104];       // +0x000
        FileTime stFileTime;         // +0x104
        bool bValid;                 // +0x10C
        char cDetail[0x10B];         // +0x10D
        uint64_t uiMetadata;         // +0x218
        uint16_t usDeviceID;         // +0x220
        uint16_t usFlags;            // +0x222
    };

    static BSSaveDataSystemUtility& QInstance();
    bool GetMostRecentlyAccessedSaveDataEntry(SaveDataEntry& arEntry);

    virtual ~BSSaveDataSystemUtility();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void FindSaveData(const char* apPattern, SaveDataEntry& arEntry, uint32_t auiFlags);
    virtual void Slot7();
    virtual void Slot8();
    virtual void LoadSaveFile(BSSaveDataSystemUtilityFile* apFile);
    virtual void Slot10();
    virtual void Slot11();
    virtual void LoadAutoSaveFile(BSSaveDataSystemUtilityFile* apFile);

    uint8_t aBaseData[0x250];        // +0x008
    RESULT eLastResult;              // +0x258
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void SetLostFocus(bool abLostFocus);

    BSSaveDataSystemUtility& GetSaveDataSystemUtility()
    {
        return BSSaveDataSystemUtility::QInstance();
    }
};

class BSSaveDataSystemUtilityFile
{
public:
    typedef void (*CompleteCallbackFn)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile*&);

    uint8_t aHeaderData[0x1B0];           // +0x000
    char cFileName[0x100];                // +0x1B0
    bool bAutoLoad;                       // +0x2B0
    uint8_t aBodyData[0x7DF];             // +0x2B1
    CompleteCallbackFn pCompleteCallback; // +0xA90
};

class BGSSaveLoadFile
{
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BGSSaveLoadFile(const char* apFileName, bool abWrite, uint32_t auiFlags);
    void SetSaveFileName(const char* apFileName);

    uint8_t aFileState[0x108];                 // +0x000
    BSSaveDataSystemUtilityFile* pSysUtilFile; // +0x108
    uint64_t uiTailState;                      // +0x110
};

class BGSSaveLoadManager
{
public:
    bool ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock);

protected:
    static void SysUtilLoadCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile*& arpFile);

public:
    uint8_t aManagerData[0x130];     // +0x000
    BGSSaveLoadFile* pSaveLoadFile;  // +0x130
    bool bReturnedFromSysUtil;       // +0x138
    bool bSysUtilLoadDataComplete;   // +0x139
};

// src: PC_PDB_2019 0x140cf0800
bool BGSSaveLoadManager::ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock)
{
    if (bSysUtilLoadDataComplete == true)
        return false;

    if (!abAutoLoad)
        BSSystemUtility::QInstance().SetLostFocus(true);

    BGSSaveLoadFile* pFile = new BGSSaveLoadFile("SaveData", false, 0);
    pFile->SetSaveFileName("SaveData");
    pSaveLoadFile = pFile;

    BSSaveDataSystemUtilityFile* pSysFile = pFile->pSysUtilFile;
    bool bResult = true;
    pSysFile->pCompleteCallback = &BGSSaveLoadManager::SysUtilLoadCompleteCallback;
    bReturnedFromSysUtil = false;

    if (abAutoLoad == true)
    {
        BSSaveDataSystemUtility::SaveDataEntry entry;
        if (abMostRecentlyAccessed)
        {
            if (!BSSystemUtility::QInstance().GetSaveDataSystemUtility().GetMostRecentlyAccessedSaveDataEntry(entry))
                BSSystemUtility::QInstance().GetSaveDataSystemUtility().FindSaveData("-SAVE-", entry, 0);
        }
        else
        {
            BSSystemUtility::QInstance().GetSaveDataSystemUtility().FindSaveData("-SAVE-", entry, 0);
        }

        if (strlen(entry.cFileName) != 0)
        {
            strcpy_s(pSysFile->cFileName, sizeof(pSysFile->cFileName), entry.cFileName);
            pSysFile->bAutoLoad = true;
            BSSystemUtility::QInstance().GetSaveDataSystemUtility().LoadAutoSaveFile(pFile->pSysUtilFile);
        }
        else
        {
            bResult = false;
        }
    }
    else
    {
        strcpy_s(pSysFile->cFileName, sizeof(pSysFile->cFileName), "-SAVE-");
        BSSystemUtility::QInstance().GetSaveDataSystemUtility().LoadSaveFile(pFile->pSysUtilFile);
    }

    if (bResult)
    {
        if (abBlock)
        {
            while (!bReturnedFromSysUtil)
            {
                BSSystemUtility_Update(&BSSystemUtility::QInstance());
                Sleep(30);
            }
            bResult = (BSSystemUtility::QInstance().GetSaveDataSystemUtility().eLastResult == BSSaveDataSystemUtility::RESULT_OK);
        }
        else if (bReturnedFromSysUtil)
        {
            bResult = (BSSystemUtility::QInstance().GetSaveDataSystemUtility().eLastResult == BSSaveDataSystemUtility::RESULT_OK);
        }
    }

    MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
    return bResult;
}
}   // namespace f4m_140cf0800

// @f4 0x140cf0b90
// BGSSaveLoadManager::CopySaveGames   bgssaveloadmanager.cpp:4403
namespace f4m_140cf0ba0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
int BSprintf(const char* apFormat, ...);

namespace SettingHandlerMap
{
void SettingUpdated(const Setting& arSetting);
}

extern SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick;

class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0
    };
    enum AccessMode
    {
        AM_READ = 0
    };
    enum OpenMode
    {
        OM_EXISTING = 0
    };

    BSSystemFile(const char* apPath, AccessMode aeAccess, OpenMode aeOpen, bool abSynchronous, unsigned __int64 auiBufferSize,
                 bool abNoBuffering);
    ~BSSystemFile();

    bool IsValid() const { return (uiState & 0x3fffffff) == 0; }
    ErrorCode GetSize(unsigned __int64& aruiSize)
    {
        ErrorCode eError = DoGetSize(aruiSize);
        uiState = (uiState & 0x80000000) | eError;
        return eError;
    }
    ErrorCode Read(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiRead)
    {
        ErrorCode eError = DoRead(apBuffer, auiSize, aruiRead);
        uiState = (uiState & 0x80000000) | eError;
        return eError;
    }

private:
    ErrorCode DoGetSize(unsigned __int64& aruiSize) const;
    ErrorCode DoRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiRead) const;

public:
    unsigned int uiState;
    unsigned int unk04;
    void* hFile;
};

struct FindData
{
    unsigned int dwFileAttributes;
    unsigned int unk04[10];
    char cFileName[260];
    char cAlternateFileName[14];
};

class BSSystemDir
{
public:
    BSSystemDir(const char* apPath);
    ~BSSystemDir();
    BSSystemFile::ErrorCode NextEntry(bool& abComplete);

    uint8_t unk000[0x110];
    FindData kFindData;
    uint8_t unk250[0x10];
};

struct BSSaveDataSystemUtilityImage
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiSize;
    void* pData;

    BSSaveDataSystemUtilityImage& operator=(const BSSaveDataSystemUtilityImage& arOther)
    {
        uiWidth = arOther.uiWidth;
        uiHeight = arOther.uiHeight;
        uiSize = arOther.uiSize;
        pData = arOther.pData;
        return *this;
    }
};

class BSSaveDataSystemUtility
{
public:
    enum RESULT
    {
    };

    static BSSaveDataSystemUtility& QInstance();
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void SaveData(class BSSaveDataSystemUtilityFile* apFile);

    uint64_t unk08;
    char eState;
};

class BSSaveDataSystemUtilityFile
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void* GetBuffer();

    uint8_t unk008[0x1a8];
    char cTitle[0x101];
    char cSubTitle[0x80];
    char cDetail[0x400];
    uint8_t unk731[0x11f];
    BSSaveDataSystemUtilityImage kIconImage;
    uint8_t unk868[0x200];
    BSSaveDataSystemUtilityImage kBackgroundImage;
    uint8_t unk880[0x8];
    void (*pCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile*&);
};

class BSMsgDialogSystemUtility
{
public:
    static BSMsgDialogSystemUtility& QInstance();
    virtual void Unk00();
    virtual void Unk01();
    virtual void ShowMessage(const char* apMessage, unsigned int auiMilliseconds);
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    BSMsgDialogSystemUtility& GetMsgDialog() { return BSMsgDialogSystemUtility::QInstance(); }
    BSSaveDataSystemUtility& GetSaveData() { return BSSaveDataSystemUtility::QInstance(); }
};

class BGSSaveLoadFile
{
public:
    BGSSaveLoadFile(const char* apName, bool abWrite, unsigned int auiSize);

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    uint8_t unk000[0x108];
    BSSaveDataSystemUtilityFile* pFile;
    uint64_t unk110;
};

class BGSSaveLoadFileEntry
{
public:
    BGSSaveLoadFileEntry(const char* apFileName, int aiDeviceID);
    ~BGSSaveLoadFileEntry();

    const char* GetPlayerName();
    unsigned int GetPlayerLevel();
    const char* GetPlayTime();
    const char* GetLocation()
    {
        if (!pLocation)
            LoadData();
        return pLocation;
    }
    const char* GetPlayerRaceName()
    {
        LoadData();
        return pRaceName;
    }

protected:
    void LoadData();

public:
    char* pFileName;
    char* pPlayerName;
    char* pRaceName;
    char* pLocation;
    uint8_t unk20[0x44];
    bool bLoaded;
    uint8_t unk65[0xb];
};

class BGSSaveLoadHeader
{
public:
    static void LoadHeaderData(BGSSaveLoadFile* apFile, BGSSaveLoadFileEntry& arEntry);
};

extern const char* DAT_143731330;
extern const char* DAT_143731870;
extern const char* DAT_1437318b8;
extern const char DAT_142d383a0[];
extern const char DAT_142c6d088[];

class BGSSaveLoadManager
{
public:
    virtual ~BGSSaveLoadManager();

    void CopySaveGames(bool bFromMemoryStick);

protected:
    static void SysUtilSaveCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile*& arpFile);

public:
    uint8_t unk008[0x128];
    BGSSaveLoadFile* pSaveLoadFile;
    uint8_t unk138[0x18];
    BSSaveDataSystemUtilityImage SaveDataCreateImage;
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;
};

// src: PC_PDB_2019 0x140cf0ba0
void BGSSaveLoadManager::CopySaveGames(bool bFromMemoryStick)
{
    bool bOldCopySetting = bCopySaveGameToHostOrMemStick.uValue.b;
    bCopySaveGameToHostOrMemStick.uValue.b = false;
    SettingHandlerMap::SettingUpdated(bCopySaveGameToHostOrMemStick);

    char cpath[0x104];
    strcat_s(cpath, 0x104, "Saves");
    strcat_s(cpath, 0x104, "/");
    BSSystemDir systemDir(cpath);
    bool bisComplete = false;
    BSSystemFile::ErrorCode eError = systemDir.NextEntry(bisComplete);
    while (!bisComplete && eError == BSSystemFile::EC_NONE)
    {
        if (systemDir.kFindData.dwFileAttributes & 0x2a0)
        {
            const char* pName = systemDir.kFindData.cFileName;
            if (!_strnicmp(pName + strlen(pName) - 4, ".fos", 4))
            {
                char cfileName[0x104];
                FormatTextBuffer(cfileName, 0x104, "%s%s", cpath, systemDir.kFindData.cFileName);
                BSSystemFile systemFile(cfileName, BSSystemFile::AM_READ, BSSystemFile::OM_EXISTING, false, 0, false);
                if (systemFile.IsValid())
                {
                    unsigned __int64 uifileSize = 0;
                    systemFile.GetSize(uifileSize);
                    BGSSaveLoadFile* pSaveLoadFile = new BGSSaveLoadFile("SaveData", false, (unsigned int)uifileSize);
                    BSSaveDataSystemUtilityFile* pFile = pSaveLoadFile->pFile;
                    unsigned __int64 uibytesRead = 0;
                    systemFile.Read(pFile->GetBuffer(), uifileSize, uibytesRead);
                    if (systemFile.IsValid())
                    {
                        char cmessage[0x104];
                        FormatTextBuffer(cmessage, 0x104, "Copying the save game file to the target...\n\n");
                        strcat_s(cmessage, 0x104, cfileName);
                        BSSystemUtility::QInstance().GetMsgDialog().ShowMessage(cmessage, 1000);

                        BGSSaveLoadFileEntry entry(cfileName, 0);
                        BGSSaveLoadHeader::LoadHeaderData(pSaveLoadFile, entry);
                        entry.bLoaded = true;
                        strcpy_s(pFile->cTitle, 0x100, "-SAVE-PLAYER-");
                        strcpy_s(pFile->cSubTitle, 0x80,
                                 (entry.GetLocation() && strlen(entry.GetLocation())) ? entry.GetLocation() : "Location");
                        const char* pPlayTime = entry.GetPlayTime() ? entry.GetPlayTime() : DAT_1437318b8;
                        const char* pRaceName = entry.GetPlayerRaceName() ? entry.GetPlayerRaceName() : DAT_142c6d088;
                        const char* pPlayerName = entry.GetPlayerName() ? entry.GetPlayerName() : DAT_143731870;
                        char cstring[0x100];
                        const char* pLevelText = DAT_143731330;
                        FormatTextBuffer(cstring, 0x100, DAT_142d383a0, pPlayerName, pLevelText, entry.GetPlayerLevel(),
                                         pRaceName, DAT_1437318b8, pPlayTime);
                        strcpy_s(pFile->cDetail, 0x400, cstring);
                        pFile->kIconImage = SaveDataIconEncodedImage;
                        pFile->kBackgroundImage = SaveDataBackgroundImage;
                        pFile->pCompleteCallback = SysUtilSaveCompleteCallback;
                        this->pSaveLoadFile = pSaveLoadFile;
                        BSSystemUtility::QInstance().GetSaveData().SaveData(pFile);
                        while (BSSystemUtility::QInstance().GetSaveData().eState == 1)
                            Sleep(10);
                    }
                    else
                    {
                        BSprintf("BGSSaveLoadManager::CopySaveGamesFromHost failed to read the save game file buffer %s.\n",
                                 cfileName);
                    }
                }
                else
                {
                    BSprintf("BGSSaveLoadManager::CopySaveGamesFromHost failed to open the save game file %s.\n", cfileName);
                }
            }
        }
        eError = systemDir.NextEntry(bisComplete);
    }

    bCopySaveGameToHostOrMemStick.uValue.b = bOldCopySetting;
    SettingHandlerMap::SettingUpdated(bCopySaveGameToHostOrMemStick);
}
}   // namespace f4m_140cf0ba0

// @f4 0x140cf1120
// BGSSaveLoadManager::BufferSceneScreenShot   bgssaveloadmanager.cpp:4551
namespace f4m_140cf1130 {
extern __declspec(thread) int etMemContextS;     // memory context (TLS)
extern __declspec(thread) void* BSGraphics_pCurContext;   // TLS pointer tested before the screenshot

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
	~AutoMemContext() { etMemContextS = iOld; }
	int iOld;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& rhs)
	{
		if (m_pObject != rhs.m_pObject)
		{
			T* pOld = m_pObject;
			T* pNew = rhs.m_pObject;
			if (pNew) pNew->IncRefCount();
			m_pObject = pNew;
			if (pOld) pOld->DecRefCount();
		}
		return *this;
	}
	T* m_pObject;
};

class NiTexture : public NiRefObject {};

namespace BSGraphics { enum Usage { USAGE_DEFAULT = 0 }; }
namespace ScreenShot { void BufferScreenShot(NiPointer<NiTexture>& rspTexture, unsigned int uiWidthDiv, unsigned int uiHeightDiv, BSGraphics::Usage eUsage); }

class Sky { public: void Update(float afTime); };
struct SkyOwner_145aa4288 { char pad[0x98]; Sky* pSky; };
extern SkyOwner_145aa4288* tes_f;
extern float Main_fFrameAnimTime;

class BGSSaveLoadManager
{
public:
	void BufferSceneScreenShot();
	char pad[0x198];
	NiPointer<NiTexture> spScreenshot;   // 198
};

// src: PC_PDB_2019 0x140cf1130
void BGSSaveLoadManager::BufferSceneScreenShot()
{
	AutoMemContext kMemContext(0x59);
	tes_f->pSky->Update(Main_fFrameAnimTime);
	NiPointer<NiTexture> ptextureScreenshot;
	if (BSGraphics_pCurContext)
		ScreenShot::BufferScreenShot(ptextureScreenshot, 1, 3, (BSGraphics::Usage)3);
	spScreenshot = ptextureScreenshot;
}
}   // namespace f4m_140cf1130

// @f4 0x140cf1c70
// BGSSaveLoadManager::ProcessEvent   bgssaveloadmanager.cpp:2979
namespace f4m_140cf1c80 {
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);

class BSFixedString {
public:
  const char *pData;
  BSFixedString();
  BSFixedString(const char *);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  unsigned QLength() const;
  bool operator==(const BSFixedString &o) const { return pData == o.pData; }
  bool operator!=(const BSFixedString &o) const { return pData != o.pData; }
};

enum BSEventNotifyControl { kContinue = 0, kStopSending = 1 };
template <class T> class BSTEventSource;
namespace SPECIALMenuEvent {
struct NameChangedEvent {
  const char *name;
  bool bChanged;
};
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &arEvent, BSTEventSource<T> *);
};

struct PlayerEntry {
  unsigned __int64 key;
  BSFixedString value;
  PlayerEntry *next;
};
struct PlayerMap {
  void *mapBase;
  unsigned traits, capacity, freeCount, lastFree;
  PlayerEntry *sentinel;
  void *allocator;
  PlayerEntry *entries;
  __forceinline bool find(const unsigned __int64 &key, PlayerEntry *&found) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    found = 0;
    if (entries) {
      PlayerEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(const unsigned __int64 &key, BSFixedString &out) const {
    PlayerEntry *entry;
    bool found = find(key, entry);
    if (found)
      out = entry->value;
    return found;
  }
};

extern const char *DAT_143731870;

class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
  char pad08[0x70 - 8];
  PlayerMap PlayerIDNameMap;
  char pad_after[0xd0 - 0x70 - sizeof(PlayerMap)];
  unsigned __int64 CurrentPlayerID;
  void CreateNewPlayerID();
  virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &arEvent,
                                            BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *);
};

// src: PC_PDB_2019 0x140cf1c80
BSEventNotifyControl BGSSaveLoadManager::ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &arEvent,
                                                      BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *) {
  if (arEvent.bChanged) {
    BSFixedString currentname;
    if (!CurrentPlayerID ||
        (PlayerIDNameMap.get(CurrentPlayerID, currentname) && currentname.QLength() &&
         currentname != BSFixedString(arEvent.name) && currentname != BSFixedString(DAT_143731870)))
      CreateNewPlayerID();
  }
  return kContinue;
}
}   // namespace f4m_140cf1c80

// @f4 0x140cf2e00
// BGSSaveLoadManager::AddSaveGame   bgssaveloadmanager.cpp:3324
namespace f4m_140cf2e10 {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    ~MemoryContextScope() { etMemContextS = previous; }
};

struct SavefileMetadata {
    char FileNameA[260];
};

class BGSSaveLoadFileEntry {
public:
    char *pFileName, *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
    int iVersion;
    unsigned uiSaveGameNumber, iPlayerLevel;
    float fLevelProgress, fLevelThreshold;
    unsigned iScreenshotWidth, iScreenshotHeight, iScreenshotOffset;
    uint64_t FileTime, SaveTime;
    int iDeviceID;
    bool bLoaded, bCorrupt, NeedsSync;

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    BGSSaveLoadFileEntry(const char*, int);
    void CalculateFileTime();
};

extern int SaveFileSort(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

class SaveGameArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSSaveLoadFileEntry** Entries() const {
        return static_cast<BGSSaveLoadFileEntry**>(data);
    }
    __forceinline void InsertSorted(BGSSaveLoadFileEntry* entry) {
        int first = 0, last = size;
        unsigned index = static_cast<unsigned>(-1);
        if (last == 0) {
            index = 0;
        } else {
            --last;
            while (first <= last && index == -1) {
                int mid = first + ((last - first) >> 1);
                int order = SaveFileSort(entry, Entries()[static_cast<unsigned>(mid)]);
                if (order > 0)
                    first = mid + 1;
                else if (order < 0)
                    last = mid - 1;
                else
                    index = mid;
            }
            if (index == -1)
                index = first;
        }
        if (index != -1) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            if (InsertUninitialized(functor, data, capacity, index, sizeof(entry))) {
                new (Entries() + static_cast<unsigned>(index)) BGSSaveLoadFileEntry*(entry);
            }
        }
    }
};

class BGSSaveLoadManager {
    void* eventSink;
    SaveGameArray SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned iSaveGameCount;
protected:
    BGSSaveLoadFileEntry* AddSaveGame(const SavefileMetadata& arSaveMetaData, int aiDeviceID);
};

// src: PC_PDB_2019 0x140cf2e10
BGSSaveLoadFileEntry* BGSSaveLoadManager::AddSaveGame(const SavefileMetadata& arSaveMetaData, int aiDeviceID) {
    BGSSaveLoadFileEntry* entry = 0;
    MemoryContextScope scope(0x58);
    char pfileName[260];
    strcpy_s(pfileName, sizeof(pfileName), arSaveMetaData.FileNameA);
    const size_t length = strlen(pfileName);
    if (length > 4) {
        const char* extension = pfileName + length - 4;
        if (_stricmp(extension, ".fos") == 0) {
            pfileName[length - 4] = '\0';
            entry = new BGSSaveLoadFileEntry(pfileName, aiDeviceID);
            entry->CalculateFileTime();
            SaveGameListA.InsertSorted(entry);
            ++iSaveGameCount;
        }
    }
    return entry;
}
}   // namespace f4m_140cf2e10

// @f4 0x140cf33e0
// `anonymous namespace'::TranslatePlayerIDToPlayerNameSuffix   bgssaveloadmanager.cpp:284
namespace f4m_140cf33f0 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// src: PC_PDB_2019 0x140cf33f0

class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    void* pData;
};

extern "C" BSFixedString DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" void QEmptyString_2_destroy_empty();
extern "C" char DAT_142c4bb83[];
extern "C" char DAT_142d38000[];
extern "C" char DAT_142c50118[];
extern "C" char DAT_142d38004[];
extern "C" const char* DAT_143731888;
extern "C" const char* DAT_1437318a0;
extern "C" unsigned int DAT_143789b18;
extern "C" unsigned int DAT_143789b1c;

namespace {
void TranslatePlayerIDToPlayerNameSuffix(unsigned __int64 aPlayerID, BSFixedString& arNameSuffix)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(&QEmptyString_2_destroy_empty);
    }

    arNameSuffix = DAT_1458d4170;

    uint64_t highFlags = aPlayerID >> 32;
    if (!highFlags)
        return;

    char buffer[0x104];
    memset(buffer, 0, 0x104);
    strcat_s(buffer, 0x104, DAT_142d38000);

    bool hasFirst = false;
    if (highFlags & DAT_143789b18)
    {
        strcat_s(buffer, 0x104, DAT_143731888);
        hasFirst = true;
    }

    if (highFlags & DAT_143789b1c)
    {
        if (hasFirst)
            strcat_s(buffer, 0x104, DAT_142c50118);
        strcat_s(buffer, 0x104, DAT_1437318a0);
    }

    strcat_s(buffer, 0x104, DAT_142d38004);
    arNameSuffix = buffer;
}
} // namespace
}   // namespace f4m_140cf33f0

// @f4 0x140cf4560
// <lambda_5e6a89b4fd22cafb97abff21b4cdf78a>::operator()   bgssaveloadmanager.cpp:3035
namespace f4m_140cf4570 {
typedef unsigned long long u64;
extern "C" __declspec(dllimport) char *strpbrk(const char *, const char *);
extern "C" __declspec(dllimport) int strcpy_s(char *, unsigned __int64, const char *);
extern "C" __declspec(dllimport) int strcat_s(char *, unsigned __int64, const char *);
extern "C" void *memset(void *, int, unsigned __int64);
extern "C" unsigned __int64 strlen(const char *);

class BSFixedString {
public:
  const char *data;
  BSFixedString();
  BSFixedString(const char *);
  ~BSFixedString();
  unsigned QLength() const;
  const char *QString() const;
  BSFixedString &operator=(const char *);
  bool operator==(const BSFixedString &o) const { return data == o.data; }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, u64 auiData, unsigned aInitialValue);
}
extern u64 TranslateFileIDToPlayerID(const char *apFileID);
extern void TranslatePlayerIDToPlayerNameSuffix_f(u64 aPlayerID, BSFixedString &arNameSuffix);
extern bool BSTScatterTableKernel_SetAt(void *self, void *apTable, unsigned hash, const u64 &key,
                          const BSFixedString &value, void *prev);
extern void BSTScatterTableBase_Rehash(void *self);
extern const char *DAT_143731870;
extern char DAT_142d38020[];

struct SavefileMetadata {
  char fileID[0x120];
  u64 playerID;
};
struct Entry {
  u64 key;
  BSFixedString value;
  Entry *next;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(u64 key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
};
// Q14: the length goes through this inline wrapper (it orders the two strlen counters as the game does).
static __forceinline unsigned __int64 Length(const char *s) { return strlen(s); }
static __forceinline u64 FileIDFromName(const char *name) {
  u64 id = 0;
  if (name[0]) {
    const char *p = strpbrk(name, DAT_142d38020);
    if (p)
      id = TranslateFileIDToPlayerID(p + 1);
  }
  return id;
}
class BGSSaveLoadFileEntry {
public:
  const char *GetPlayerName();
};
struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a;
class BGSSaveLoadManager {
public:
  char pad[0x78];
  Kernel names;
protected:
  BGSSaveLoadFileEntry *AddSaveGame(const SavefileMetadata &, int);
  friend struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a;
};
struct NoOp {};

struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a {
  const u64 *target;
  BGSSaveLoadManager *mgr;
  const char *saveFileName;
  void operator()(const SavefileMetadata &meta) const;
};

// src: PC_PDB_2019 0x140cf4570
void lambda_5e6a89b4fd22cafb97abff21b4cdf78a::operator()(
    const SavefileMetadata &meta) const {
  u64 fileID = meta.playerID;
  if (!fileID)
    fileID = FileIDFromName(meta.fileID);
  const u64 key = fileID;
  if (*target && fileID != *target)
    return;
  BGSSaveLoadFileEntry *entry = mgr->AddSaveGame(meta, -1);
  if (*saveFileName && entry && fileID) {
    if (mgr->names.Find(fileID))
      return;
    BSFixedString playername(entry->GetPlayerName());
    bool differs = playername.QLength() && !(playername == BSFixedString(DAT_143731870));
    if (differs) {
      BSFixedString suffix;
      TranslatePlayerIDToPlayerNameSuffix_f(fileID, suffix);
      if (suffix.QLength()) {
        char ptemp[260] = "\0";
        strcpy_s(ptemp, 260, playername.QString());
        // Q14: the terminator is written with a one-byte memset, which keeps its own zero register.
        if (Length(suffix.QString()) + playername.QLength() > 25)
          memset(&ptemp[25 - Length(suffix.QString())], 0, 1);
        strcat_s(ptemp, 260, suffix.QString());
        playername = ptemp;
      }
      Kernel &table = mgr->names;
      unsigned hash;
      BSCRC32::GenerateCRC(hash, fileID, 0);
      const unsigned hashValue = hash;
      NoOp noop;
      while (!BSTScatterTableKernel_SetAt(&table, table.entries, hashValue, key, playername, &noop))
        BSTScatterTableBase_Rehash(&table);
    }
  }
}
}   // namespace f4m_140cf4570

// @f4 0x140cf5870
// TESObjectCELL::ForEachReference<<lambda_50a8b7ee28d5089266454c6919cbed2f> >   tesobjectcell.h:780
namespace f4m_140cf5880 {
class TESForm
{
public:
    virtual ~TESForm();
    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(data)[aIndex]; }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class BGSInventoryList;
class NiAVObject;
class ExtraDataList;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Slots 1 to 131 are not needed here; they only keep the vtable offsets right.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* apObject3D);  // +420
    virtual void InitHavok();                  // +428

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
};

class TESBoundObject : public TESForm
{
};

class LOADED_REF_DATA
{
public:
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint8_t cFlags;  // +20, guess name; only bit 0 is tested here
};

class BGSPrimitive;

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
};



class TESFullName
{
public:
    virtual ~TESFullName();
    const char* pFullName;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct lambda_50a8b7ee28d5089266454c6919cbed2f
{
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachReference(const F& aFunc);

    BSSpinLock GrassCreateLock;                 // +30
    BSSpinLock GrassTaskLock;                   // +38
    unsigned short sCellFlags;                  // +40
    unsigned short sCellGameFlags;              // +42
    unsigned char cCellState;                   // +44
    bool bAutoWaterLoaded;                      // +45
    bool bCellDetached;                         // +46
    void* spExtraList;                          // +48
    void* pCellData;                            // +50
    void* pCellLand;                            // +58
    float fWaterHeight;                         // +60
    void* pNavMeshes;                           // +68
    BSTArray<TESObjectREFR*> ReferencesA;       // +70
    void* spAutoWater;                          // +88
    uint64_t uiUnknown90;                         // +90, WaterSet (meaning unknown)
    uint64_t uiUnknown98;                         // +98, WaterSet (meaning unknown)
    uint64_t uiUnknownA0;                         // +A0, WaterSet (meaning unknown)
    uint64_t uiUnknownA8;                         // +A8, WaterSet (meaning unknown)
    uint64_t uiUnknownB0;                         // +B0, WaterSet (meaning unknown)
    uint64_t uiUnknownB8;                         // +B8, WaterSet (meaning unknown)
    BSSpinLock kSpinLock;                       // +C0
};

// src: PC_PDB_2019 0x140cf5880
template <>
BSContainer::ForEachResult TESObjectCELL::ForEachReference<lambda_50a8b7ee28d5089266454c6919cbed2f>(const lambda_50a8b7ee28d5089266454c6919cbed2f& aFunc)
{
    BSAutoLock<BSSpinLock> kLocker(kSpinLock);
    for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0; --i)
    {
        TESObjectREFR* pRef = ReferencesA[i];
        LOADED_REF_DATA* pLoadedData = pRef ? pRef->pLoadedData : nullptr;
        bool bLoaded = pLoadedData ? (pLoadedData->cFlags & 1) != 0 : false;
        if (bLoaded &&
            pRef->spExtraList.pPtr->GetPrimitive() &&
            pRef->data.pObjectReference && pRef->data.pObjectReference->cFormType == 0x1B)
        {
            pRef->DetachHavok(nullptr);
            pRef->InitHavok();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140cf5880

// @f4 0x140cfa9b0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_140cfa9c0 {
class ScrapArray_140cfa9c0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct BSStringT_140cfa9c0
{
    char* pString;              // 0x00
    uint16_t sLen;              // 0x08
    uint16_t sMaxLen;           // 0x0a
    BSStringT_140cfa9c0(const BSStringT_140cfa9c0& src);
};

extern const char DAT_142c4bb83[];
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
bool BSStringT_Set(BSStringT_140cfa9c0* self, const char* str, uint64_t maxLen);

inline BSStringT_140cfa9c0::BSStringT_140cfa9c0(const BSStringT_140cfa9c0& src)
    : pString(0), sLen(0), sMaxLen(0)
{
    BSStringT_Set(this, src.pString ? src.pString : DAT_142c4bb83, 0);
}

bool BSTArray_Insert(ScrapArray_140cfa9c0* array, uint32_t index, const BSStringT_140cfa9c0* value)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, index, 0x10);
    if (ok) {
        BSStringT_140cfa9c0* slot = &((BSStringT_140cfa9c0*)array->data)[index];
        if (slot)
            new (slot) BSStringT_140cfa9c0(*value);
    }
    return ok;
}
}   // namespace f4m_140cfa9c0

// @f4 0x140cfc860
// hknpWorld::getActiveBodies   hknpworld.inl:218
namespace f4m_140cfc870 {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};

struct hknpBodyId
{
    unsigned int m_value;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Alloc>
class hkArray
{
public:
    unsigned char m_pad_0000[16];
};

class hknpBodyManager
{
public:
    hkArray<hknpBodyId, hkContainerHeapAllocator> const& getActiveBodies();

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    hkArray<hknpBodyId, hkContainerHeapAllocator> const& getActiveBodies() const;

    unsigned char m_pad_0000[0x010];                        // +0x000
    mutable hknpBodyManager m_bodyManager;                  // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x140cfc870
hkArray<hknpBodyId, hkContainerHeapAllocator> const& hknpWorld::getActiveBodies() const
{
    WriteAccess kAccess(m_threadSafetyCheck);

    return m_bodyManager.getActiveBodies();
}
}   // namespace f4m_140cfc870

// @f4 0x142a9d030
// `dynamic initializer for 'bAllowProfileTransfer''   bgssaveloadmanager.cpp:160
namespace f4m_142a9d040 {
// src: PC_PDB_2019 0x142a9d040: bAllowProfileTransfer. One definition, two functions: its dynamic initializer 0x142a9d040 and its atexit
// destructor 0x142bd84d0.
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
}   // namespace f4m_142a9d040

// @f4 0x142a9d090
// `dynamic initializer for 'bAllowScriptedAutosave''   bgssaveloadmanager.cpp:156
namespace f4m_142a9d0a0 {
// src: PC_PDB_2019 0x142a9d0a0: bAllowScriptedAutosave. One definition, two functions: its dynamic initializer 0x142a9d0a0 and its atexit
// destructor 0x142bd8510.
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);
}   // namespace f4m_142a9d0a0

// @f4 0x142a9d0f0
// `dynamic initializer for 'bAllowScriptedForceSave''   bgssaveloadmanager.cpp:157
namespace f4m_142a9d100 {
// src: PC_PDB_2019 0x142a9d100: bAllowScriptedForceSave. One definition, two functions: its dynamic initializer 0x142a9d100 and its atexit
// destructor 0x142bd8550.
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
}   // namespace f4m_142a9d100

// @f4 0x142a9d150
// `dynamic initializer for 'bAsyncDownload''   bgssaveloadmanager.cpp:170
namespace f4m_142a9d160 {
// src: PC_PDB_2019 0x142a9d160: bAsyncDownload. One definition, two functions: its dynamic initializer 0x142a9d160 and its atexit
// destructor 0x142bd8590.
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
}   // namespace f4m_142a9d160

// @f4 0x142a9d1b0
// `dynamic initializer for 'bConvertNonUtilitySaves''   bgssaveloadmanager.cpp:164
namespace f4m_142a9d1c0 {
// src: PC_PDB_2019 0x142a9d1c0: bConvertNonUtilitySaves. One definition, two functions: its dynamic initializer 0x142a9d1c0 and its atexit
// destructor 0x142bd85d0.
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
}   // namespace f4m_142a9d1c0

// @f4 0x142a9d210
// `dynamic initializer for 'bCopyLoadGameToHostOrMemStick''   bgssaveloadmanager.cpp:163
namespace f4m_142a9d220 {
// src: PC_PDB_2019 0x142a9d220: bCopyLoadGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d220 and its atexit
// destructor 0x142bd8610.
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
}   // namespace f4m_142a9d220

// @f4 0x142a9d270
// `dynamic initializer for 'bCopySaveGameToHostOrMemStick''   bgssaveloadmanager.cpp:162
namespace f4m_142a9d280 {
// src: PC_PDB_2019 0x142a9d280: bCopySaveGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d280 and its atexit
// destructor 0x142bd8650.
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
}   // namespace f4m_142a9d280

// @f4 0x142a9d2d0
// `dynamic initializer for 'bDisableAutoSave''   bgssaveloadmanager.cpp:166
namespace f4m_142a9d2e0 {
// src: PC_PDB_2019 0x142a9d2e0: bDisableAutoSave. One definition, two functions: its dynamic initializer 0x142a9d2e0 and its atexit
// destructor 0x142bd8690.
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);
}   // namespace f4m_142a9d2e0

// @f4 0x142a9d330
// `dynamic initializer for 'bDisplayMissingContentDialogue''   bgssaveloadmanager.cpp:165
namespace f4m_142a9d340 {
// src: PC_PDB_2019 0x142a9d340: bDisplayMissingContentDialogue. One definition, two functions: its dynamic initializer 0x142a9d340 and its atexit
// destructor 0x142bd86d0.
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
}   // namespace f4m_142a9d340

// @f4 0x142a9d390
// `dynamic initializer for 'bDownloadOldSaves''   bgssaveloadmanager.cpp:169
namespace f4m_142a9d3a0 {
// src: PC_PDB_2019 0x142a9d3a0: bDownloadOldSaves. One definition, two functions: its dynamic initializer 0x142a9d3a0 and its atexit
// destructor 0x142bd8710.
SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);
}   // namespace f4m_142a9d3a0

// @f4 0x142a9d5b0
// `dynamic initializer for 'iAutoSaveCount''   bgssaveloadmanager.cpp:167
namespace f4m_142a9d5c0 {
// src: PC_PDB_2019 0x142a9d5c0: iAutoSaveCount. One definition, two functions: its dynamic initializer 0x142a9d5c0 and its atexit
// destructor 0x142bd8810.
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);
}   // namespace f4m_142a9d5c0

// @f4 0x142a9d610
// `dynamic initializer for 'iSaveGameBackupCount''   bgssaveloadmanager.cpp:159
namespace f4m_142a9d620 {
// src: PC_PDB_2019 0x142a9d620: iSaveGameBackupCount. One definition, two functions: its dynamic initializer 0x142a9d620 and its atexit
// destructor 0x142bd8850.
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
}   // namespace f4m_142a9d620

// @f4 0x142a9d6d0
// `dynamic initializer for 'sSaveGameGameVersionOutdated''   bgssaveloadmanager.cpp:168
namespace f4m_142a9d6e0 {
// src: PC_PDB_2019 0x142a9d6e0: sSaveGameGameVersionOutdated. One definition, two functions: its dynamic initializer 0x142a9d6e0 and its atexit
// destructor 0x142bd88b0.
SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame", "This save game was created on a later version of Fallout 4. Please download any updates.");
}   // namespace f4m_142a9d6e0

// @f4 0x142a9d730
// `dynamic initializer for 'sSaveGameSafeMarkerID''   bgssaveloadmanager.cpp:158
namespace f4m_142a9d740 {
// src: PC_PDB_2019 0x142a9d740: sSaveGameSafeMarkerID. One definition, two functions: its dynamic initializer 0x142a9d740 and its atexit
// destructor 0x142bd88f0.
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
}   // namespace f4m_142a9d740

// @f4 0x142bd84c0
// `dynamic atexit destructor for 'bAllowProfileTransfer''
namespace f4m_142bd84d0 {
// src: PC_PDB_2019 0x142a9d040: bAllowProfileTransfer. One definition, two functions: its dynamic initializer 0x142a9d040 and its atexit
// destructor 0x142bd84d0.
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
}   // namespace f4m_142bd84d0

// @f4 0x142bd8500
// `dynamic atexit destructor for 'bAllowScriptedAutosave''
namespace f4m_142bd8510 {
// src: PC_PDB_2019 0x142a9d0a0: bAllowScriptedAutosave. One definition, two functions: its dynamic initializer 0x142a9d0a0 and its atexit
// destructor 0x142bd8510.
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);
}   // namespace f4m_142bd8510

// @f4 0x142bd8540
// `dynamic atexit destructor for 'bAllowScriptedForceSave''
namespace f4m_142bd8550 {
// src: PC_PDB_2019 0x142a9d100: bAllowScriptedForceSave. One definition, two functions: its dynamic initializer 0x142a9d100 and its atexit
// destructor 0x142bd8550.
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
}   // namespace f4m_142bd8550

// @f4 0x142bd8580
// `dynamic atexit destructor for 'bAsyncDownload''
namespace f4m_142bd8590 {
// src: PC_PDB_2019 0x142a9d160: bAsyncDownload. One definition, two functions: its dynamic initializer 0x142a9d160 and its atexit
// destructor 0x142bd8590.
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
}   // namespace f4m_142bd8590

// @f4 0x142bd85c0
// `dynamic atexit destructor for 'bConvertNonUtilitySaves''
namespace f4m_142bd85d0 {
// src: PC_PDB_2019 0x142a9d1c0: bConvertNonUtilitySaves. One definition, two functions: its dynamic initializer 0x142a9d1c0 and its atexit
// destructor 0x142bd85d0.
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
}   // namespace f4m_142bd85d0

// @f4 0x142bd8600
// `dynamic atexit destructor for 'bCopyLoadGameToHostOrMemStick''
namespace f4m_142bd8610 {
// src: PC_PDB_2019 0x142a9d220: bCopyLoadGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d220 and its atexit
// destructor 0x142bd8610.
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
}   // namespace f4m_142bd8610

// @f4 0x142bd8640
// `dynamic atexit destructor for 'bCopySaveGameToHostOrMemStick''
namespace f4m_142bd8650 {
// src: PC_PDB_2019 0x142a9d280: bCopySaveGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d280 and its atexit
// destructor 0x142bd8650.
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
}   // namespace f4m_142bd8650

// @f4 0x142bd8680
// `dynamic atexit destructor for 'bDisableAutoSave''
namespace f4m_142bd8690 {
// src: PC_PDB_2019 0x142a9d2e0: bDisableAutoSave. One definition, two functions: its dynamic initializer 0x142a9d2e0 and its atexit
// destructor 0x142bd8690.
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);
}   // namespace f4m_142bd8690

// @f4 0x142bd86c0
// `dynamic atexit destructor for 'bDisplayMissingContentDialogue''
namespace f4m_142bd86d0 {
// src: PC_PDB_2019 0x142a9d340: bDisplayMissingContentDialogue. One definition, two functions: its dynamic initializer 0x142a9d340 and its atexit
// destructor 0x142bd86d0.
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
}   // namespace f4m_142bd86d0

// @f4 0x142bd8700
// `dynamic atexit destructor for 'bDownloadOldSaves''
namespace f4m_142bd8710 {
// src: PC_PDB_2019 0x142a9d3a0: bDownloadOldSaves. One definition, two functions: its dynamic initializer 0x142a9d3a0 and its atexit
// destructor 0x142bd8710.
SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);
}   // namespace f4m_142bd8710

// @f4 0x142bd8780
// `dynamic atexit destructor for 'fAutosaveEveryXMins''
namespace f4m_142bd8790 {
// src: PC_PDB_2019 0x142a9d460: fAutosaveEveryXMins. One definition, two functions: its dynamic initializer 0x142a9d460 and its atexit
// destructor 0x142bd8790.
SettingT<INIPrefSettingCollection> fAutosaveEveryXMins("fAutosaveEveryXMins:SaveGame", 10.0f);
}   // namespace f4m_142bd8790

// @f4 0x142bd87c0
// `dynamic atexit destructor for 'fSaveGameFadeInDuration''
namespace f4m_142bd87d0 {
// src: PC_PDB_2019 0x142a9d510: fSaveGameFadeInDuration. One definition, two functions: its dynamic initializer 0x142a9d510 and its atexit
// destructor 0x142bd87d0.
SettingT<INISettingCollection> fSaveGameFadeInDuration("fSaveGameFadeInDuration:SaveGame", -1.0f);
}   // namespace f4m_142bd87d0

// @f4 0x142bd8800
// `dynamic atexit destructor for 'iAutoSaveCount''
namespace f4m_142bd8810 {
// src: PC_PDB_2019 0x142a9d5c0: iAutoSaveCount. One definition, two functions: its dynamic initializer 0x142a9d5c0 and its atexit
// destructor 0x142bd8810.
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);
}   // namespace f4m_142bd8810

// @f4 0x142bd8840
// `dynamic atexit destructor for 'iSaveGameBackupCount''
namespace f4m_142bd8850 {
// src: PC_PDB_2019 0x142a9d620: iSaveGameBackupCount. One definition, two functions: its dynamic initializer 0x142a9d620 and its atexit
// destructor 0x142bd8850.
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
}   // namespace f4m_142bd8850

// @f4 0x142bd88a0
// `dynamic atexit destructor for 'sSaveGameGameVersionOutdated''
namespace f4m_142bd88b0 {
// src: PC_PDB_2019 0x142a9d6e0: sSaveGameGameVersionOutdated. One definition, two functions: its dynamic initializer 0x142a9d6e0 and its atexit
// destructor 0x142bd88b0.
SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame", "This save game was created on a later version of Fallout 4. Please download any updates.");
}   // namespace f4m_142bd88b0

// @f4 0x142bd88e0
// `dynamic atexit destructor for 'sSaveGameSafeMarkerID''
namespace f4m_142bd88f0 {
// src: PC_PDB_2019 0x142a9d740: sSaveGameSafeMarkerID. One definition, two functions: its dynamic initializer 0x142a9d740 and its atexit
// destructor 0x142bd88f0.
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
}   // namespace f4m_142bd88f0
