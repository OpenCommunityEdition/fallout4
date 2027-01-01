#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <time.h>
#include "BSTArray.h"

// @f4 0x141cf37e0
// BSLog::BSLog   bslog.cpp:298
namespace f4m_141cf37f0 {
// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

// a list entry (named as in the shared symbol map)
class Entry_141b473a0
{
public:
    Entry_141b473a0();
    void* pUnk00;
    void* pUnk08;
};

class BSLog;

class BSLogManager
{
public:
    // registers a log that buffers its output
    void LogWriteThread_AddLog(BSLog* apLog);
};

// the log manager singleton
BSLogManager* BSTSingletonImplicit_QInstance();

class BSLog
{
public:
    BSLog(const char* apName, const char* apPath, bool abUnk, unsigned int auiUnk, unsigned int auiBufferSize);
    static void MakeLogPath(const char* apPath, BSFixedString& arLogPath);
    void CycleLog();

    BSFixedString kName;
    BSFixedString kLogPath;
    bool bUnk10;
    unsigned int uiUnk14;
    InitializedSpinLock kLock;      // +0x18
    char* pBuffer;                  // +0x20
    unsigned int uiBufferSize;      // +0x28
    char* pBufferPos;               // +0x30
    void* pUnk38;
    unsigned short usUnk40;
    Entry_141b473a0 kEntry;         // +0x48
};

// src: PC_PDB_2019 0x141cf37f0
BSLog::BSLog(const char* apName, const char* apPath, bool abUnk, unsigned int auiUnk, unsigned int auiBufferSize) :
    kName(apName),
    bUnk10(abUnk),
    uiUnk14(auiUnk ? auiUnk : 1),
    pBuffer(0),
    uiBufferSize(auiBufferSize),
    pBufferPos(0),
    pUnk38(0),
    usUnk40(0)
{
    if (auiBufferSize)
    {
        pBuffer = static_cast<char*>(GetMemoryManager().Allocate(auiBufferSize, 0, false));
        pBufferPos = pBuffer;
    }
    MakeLogPath(apPath, kLogPath);
    CycleLog();
    if (pBuffer)
        BSTSingletonImplicit_QInstance()->LogWriteThread_AddLog(this);
}
}   // namespace f4m_141cf37f0

// @f4 0x141cf3980
// BSLog::CycleLog   bslog.cpp:331
namespace f4m_141cf3990 {
class BSFixedString {
public:
    void *entry;
    BSFixedString();
    ~BSFixedString();
    const char *QString() const;
    BSFixedString &operator=(const char *);
    BSFixedString &operator=(const BSFixedString &);
};
class BSSystemFile {
public:
    enum AccessMode { Write = 2 };
    enum OpenMode { Create = 2 };
    unsigned uiFlags;
    void *hFile;
    BSSystemFile();
    BSSystemFile(const char *, AccessMode, OpenMode, bool, unsigned __int64, bool);
    ~BSSystemFile();
    BSSystemFile &operator=(BSSystemFile &&);
};
extern bool CreateFolderAndParents(const char *);
extern int BSSystemFile_DeleteFileA(const char *);
extern int BSSystemFile_RenameFile(const char *, const char *, bool);
extern int BSsprintf(char *, size_t, const char *, ...);
class BSLog {
    BSFixedString sLogName, sLogPath;
    bool bAddTimestamps;
    unsigned uiLogsToKeep;
    BSSpinLock kBufferLock;
    char *pBuffer;
    unsigned uiBufferSizeC;
    char *pWritePos, *pReadPos;
    bool bFolderExists, bFileOpen;
    BSSystemFile kLog;
public:
    static void MakeLogFilename(const char *, const char *, unsigned, BSFixedString &);
    bool WriteEntry(const char *, bool);
    void CycleLog();
};
// src: PC_PDB_2019 0x141cf3990
void BSLog::CycleLog() {
    BSAutoLock<BSSpinLock> guard(kBufferLock);
    bool cycled = false;
    if (bFileOpen) {
        WriteEntry("Log cycled closed", true);
        kLog = BSSystemFile();
        bFileOpen = false;
        cycled = true;
    }
    if (!bFolderExists) {
        CreateFolderAndParents(sLogPath.QString());
        bFolderExists = true;
    }
    BSFixedString sdestFileAndPath;
    if (uiLogsToKeep > 1) {
        BSFixedString ssourceFileAndPath;
        const char *name = sLogName.QString();
        const char *path = sLogPath.QString();
        MakeLogFilename(path, name, uiLogsToKeep - 1, sdestFileAndPath);
        BSSystemFile_DeleteFileA(sdestFileAndPath.QString());
        for (int i = uiLogsToKeep - 2; i >= 0; --i) {
            const char *name = sLogName.QString();
            const char *path = sLogPath.QString();
            bool separated = true;
            if (path && *path) {
                char last = path[strlen(path) - 1];
                separated = last == '/' || last == '\\';
            }
            char sep[2] = { separated ? '\0' : '\\', '\0' };
            char buf[260];
            BSsprintf(buf, sizeof buf, "%s%s%s.%u.log", path, sep, name, i);
            for (char *c = buf; c != buf + sizeof buf && *c; ++c) {
                if (*c == '/') *c = '\\';
            }
            ssourceFileAndPath = buf;
            BSSystemFile_RenameFile(ssourceFileAndPath.QString(), sdestFileAndPath.QString(), true);
            sdestFileAndPath = ssourceFileAndPath;
        }
    } else {
        MakeLogFilename(sLogPath.QString(), sLogName.QString(), 0, sdestFileAndPath);
    }
    kLog = BSSystemFile(sdestFileAndPath.QString(), BSSystemFile::Write, BSSystemFile::Create, false, 0, false);
    if (!(kLog.uiFlags & 0x3fffffff)) {
        bFileOpen = true;
        char smsg[260];
        if (cycled) BSsprintf(smsg, sizeof smsg, "%s log cycled open (%s)", sLogName.QString(), "PC-64");
        else BSsprintf(smsg, sizeof smsg, "%s log opened (%s)", sLogName.QString(), "PC-64");
        WriteEntry(smsg, false);
    } else {
        kLog = BSSystemFile();
    }
}
}   // namespace f4m_141cf3990

// @f4 0x141cf3d10
// BSLog::WriteEntry   bslog.cpp:407
namespace f4m_141cf3d20 {
class BSLog;
class MemoryManager;
class ScrapHeap;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *self);
extern void *ScrapHeap_Allocate(ScrapHeap *self, size_t aSize, size_t aAlignment);
extern int BSsprintf(char *apDest, size_t auiSize, const char *apFormat, ...);
extern bool BSLog_WriteData(BSLog *self, char *apBuffer, unsigned auiBytes, bool abFlush);
extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem);

static inline ScrapHeap *GetThreadScrapHeap() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_GetThreadScrapHeap(reinterpret_cast<MemoryManager *>(DAT_1438cc980));
}

class BSLogLock {
    BSSpinLock *lock;
public:
    explicit BSLogLock(BSSpinLock& value) : lock(&value) { lock->Lock(); }
    ~BSLogLock() { if (lock) lock->Unlock(); }
};
class BSLog {
    const char *sLogName, *sLogPath;
    bool bAddTimestamps;
    unsigned uiLogsToKeep;
    BSSpinLock kBufferLock;
    char *pBuffer;
    const unsigned uiBufferSizeC;
    char *pWritePos, *pReadPos;
    bool bFolderExists, bFileOpen;
public:
    bool WriteEntry(const char *asEntry, bool abFlush);
};

// src: PC_PDB_2019 0x141cf3d20
bool BSLog::WriteEntry(const char *asEntry, bool abFlush) {
    BSLogLock guard(kBufferLock);
    if (bFileOpen && asEntry) {
        unsigned length = static_cast<unsigned>(strlen(asEntry));
        bool addNewline = !length || asEntry[length - 1] != '\n';
        unsigned bytes = length + (addNewline ? 1u : 0u);
        char *buffer;
        if (bAddTimestamps) {
            time_t now;
            time(&now);
            struct tm local;
            localtime_s(&local, &now);
            char stimestamp[260];
            strftime(stimestamp, sizeof(stimestamp), "[%m/%d/%Y - %I:%M:%S%p]", &local);
            bytes += static_cast<unsigned>(strlen(stimestamp)) + 1;
            unsigned capacity = bytes + 1;
            buffer = static_cast<char *>(ScrapHeap_Allocate(GetThreadScrapHeap(), capacity, 8));
            BSsprintf(buffer, capacity, "%s %s%s", stimestamp, asEntry, addNewline ? "\n" : "");
        } else {
            unsigned capacity = bytes + 1;
            buffer = static_cast<char *>(ScrapHeap_Allocate(GetThreadScrapHeap(), capacity, 8));
            BSsprintf(buffer, capacity, "%s%s", asEntry, addNewline ? "\n" : "");
        }
        BSLog_WriteData(this, buffer, bytes, abFlush);
        ScrapHeap_Deallocate(GetThreadScrapHeap(), buffer);
    }
    return false;
}
}   // namespace f4m_141cf3d20

// @f4 0x141cf45d0
// `anonymous namespace'::LogWriteThread::AddLog   bslog.cpp:72
namespace f4m_141cf45e0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Arr141cf45e0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct Self141cf45e0 {
    uint8_t unk0[0x5c];
    BSSpinLock lock;
    uint32_t unk64;
    Arr141cf45e0 arr;
};

void LogWriteThread_AddLog(Self141cf45e0* self, void* item) {
    LockGuard guard(&self->lock);
    Arr141cf45e0* arr = &self->arr;
    uint32_t n = arr->base.size;
    int found = -1;
    for (uint32_t i = 0; i < n && found == -1; ++i) {
        if (reinterpret_cast<void**>(arr->alloc.data)[i] == item) {
            found = static_cast<int>(i);
        }
    }
    if (found == -1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr->alloc);
        uint32_t idx = arr->base.AddUninitialized(functor, arr->alloc.capacity, sizeof(void*));
        if (idx != static_cast<uint32_t>(-1)) {
            void** slot = &reinterpret_cast<void**>(arr->alloc.data)[idx];
            if (slot) {
                *slot = item;
            }
        }
    }
}
}   // namespace f4m_141cf45e0
