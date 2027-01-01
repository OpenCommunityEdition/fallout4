#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1401b33f0
// BGSLocalizedStringDL::GetText   bgslocalizedstring.cpp:2833
namespace f4m_1401b3400 {
extern const char pTagPrefixC_f[];
extern "C" __declspec(thread) int etMemContextS;

class TESFile;

// src: PDB 1.10.155
namespace MemoryManager {
struct AutoScrapBuffer {
    char* pPtr;

    AutoScrapBuffer();
    ~AutoScrapBuffer();

    void Swap(AutoScrapBuffer& other)
    {
        char* incoming = other.pPtr;
        other.pPtr = pPtr;
        pPtr = incoming;
    }
};
}

// src: PDB 1.10.155
namespace BGSLocalizedStrings {
struct ScrapStringBuffer {
    MemoryManager::AutoScrapBuffer Buffer;
    size_t Offset;

    ScrapStringBuffer() : Offset(0) {}

    ScrapStringBuffer& operator=(ScrapStringBuffer&& other)
    {
        Buffer.Swap(other.Buffer);
        Offset = other.Offset;
        return *this;
    }

    const char* GetString() const { return Buffer.pPtr + Offset; }
};
}

using BGSLocalizedStrings::ScrapStringBuffer;

bool TESFile_QDelocalized(TESFile& file);

namespace {
ScrapStringBuffer LoadTextFromTESFile(TESFile& file);
}

class BGSLocalizedStringDL {
public:
    unsigned uiID;

    ScrapStringBuffer GetText(TESFile& arFile) const;

private:
    ScrapStringBuffer ResolveID(const TESFile& arFile) const;
};

struct AllocationTagScope {
    int saved;
    explicit AllocationTagScope(int value) : saved(etMemContextS) { etMemContextS = value; }
    ~AllocationTagScope() { etMemContextS = saved; }
};

inline bool HasTagPrefix(const char* text)
{
    bool tagged = false;
    if (text)
        tagged = strncmp(text, pTagPrefixC_f, 4) == 0;
    return tagged;
}

// src: PC_PDB_2019 0x1401b3400
ScrapStringBuffer BGSLocalizedStringDL::GetText(TESFile& arFile) const
{
    AllocationTagScope allocationTag(97);
    ScrapStringBuffer result;
    if (TESFile_QDelocalized(arFile)) {
        result = ResolveID(arFile);
    } else {
        result = LoadTextFromTESFile(arFile);
        const char* text = result.GetString();
        if (HasTagPrefix(text))
            result.Offset = 13;
    }
    return result;
}
}   // namespace f4m_1401b3400

// @f4 0x1401b3790
// BGSLocalizedStringIL::LoadChunk   bgslocalizedstring.cpp:2938
namespace f4m_1401b37a0 {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFile;
class TESObjectCELL;
class TESBitArrayFile;

class BSFixedStringCS
{
public:
    BSFixedStringCS& operator<<(const char* apString);

    void* pData;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t aSize, size_t aAlignment);
        ~AutoScrapBuffer();

        void* pBuffer;
    };
};

// Layout reduced to what this function reaches.
class TESFile
{
public:
    bool GetChunkData(void* apBuffer, uint32_t auiSize);
    bool GetChunkData(char* apBuffer);

    unsigned long long uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    unsigned long long uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown40;   // spPageCache, meaning unknown
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned int m_currRefOffset;
    unsigned int uiCurrentFormType;   // m_currentform
    unsigned int uiUnknown2A0;   // m_currentform, meaning unknown
    unsigned int uiCurrentFormFlags;   // m_currentform
    unsigned int uiUnknown2A8;   // m_currentform, meaning unknown
    unsigned int uiUnknown2AC;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B0;   // m_currentform, meaning unknown
    unsigned int m_currentchunkID;
    unsigned int m_actualChunkSize;
};

class BGSLocalizedStringIL
{
public:
    void LoadChunk(TESFile& arFile);

private:
    void ResolveID(const TESFile& arFile, uint32_t auiID);

    BSFixedStringCS StringData;
};

bool TESFile_QDelocalized(TESFile* apFile);   // TESFile::QDelocalized

// src: PC_PDB_2019 0x1401b37a0
void BGSLocalizedStringIL::LoadChunk(TESFile& arFile)
{
    MemoryContextScope kContext(0x61);

    if (TESFile_QDelocalized(&arFile))
    {
        uint32_t uiid;
        arFile.GetChunkData(&uiid, 4);
        ResolveID(arFile, uiid);
    }
    else if (arFile.m_actualChunkSize)
    {
        MemoryManager::AutoScrapBuffer buf(arFile.m_actualChunkSize, 8);
        char* pString = static_cast<char*>(buf.pBuffer);
        arFile.GetChunkData(pString);
        StringData << pString;
    }
}
}   // namespace f4m_1401b37a0

// @f4 0x1401b3920
// BGSLocalizedStringIL::ResolveID   bgslocalizedstring.cpp:2965
namespace f4m_1401b3930 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();

    BSStringPool::Entry* pData;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString) throw();
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs) throw();

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

class TESFile
{
public:
    unsigned char pad00[0x70];
    char cFilename[0x104];   // 70
};

class BGSLocalizedStringFileMgr;
// looks auiID up in the manager's string file and stores the text in arString
void StringFileInfo_ResolveID(BGSLocalizedStringFileMgr* apMgr, unsigned int auiID, BSFixedStringCS& arString) throw();
// constructs the string-file manager for a file in apMemory and returns it
BGSLocalizedStringFileMgr* StringFileInfo_ctor(void* apMemory, const char* apFilename, void* apLanguage, bool abFlag) throw();

extern __declspec(thread) int etMemContextS;   // the thread's current memory context

// restores the thread's memory context when it leaves scope
class MemoryContextScope
{
public:
    MemoryContextScope(int aiContext) : iprevious(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iprevious; }

    int iprevious;
};

struct FileMgrEntry
{
    BSStringPool::Entry* pKey;          // 00
    BGSLocalizedStringFileMgr* pValue;  // 08
    FileMgrEntry* pNext;                // 10
};

// the BSTHashMap<BSFixedString, BGSLocalizedStringFileMgr*> of string files, keyed by file name
class FileMgrMap
{
public:
    // inserts at the hash; aruiSlot is the hash from the lookup; false when the table must grow first
    bool BSTScatterTableKernel_SetAt(FileMgrEntry* apEntries, unsigned int auiCRC, const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& aruiSlot) throw();
    void BSTScatterTableBase_Rehash() throw();   // grows the table

    static unsigned int Hash(const BSFixedString& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        return uiCRC;
    }

    // finds arKey and copies its value; uiCRC receives the key's hash
    bool GetAt(const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& uiCRC) const
    {
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey.pData, 0);
        const FileMgrEntry* pfound = 0;
        if (pEntries)
        {
            const FileMgrEntry* pentry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pentry && pentry->pNext)
            {
                do
                {
                    if (pentry->pKey == arKey.pData)
                    {
                        pfound = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pSentinel);
            }
        }
        bool bfound = pfound != 0;
        if (bfound)
            arValue = pfound->pValue;
        return bfound;
    }

    void SetAt(const BSFixedString& arKey, BGSLocalizedStringFileMgr*& arValue, unsigned int& uiSlot)
    {
        unsigned int uiCRC = Hash(arKey);
        while (!BSTScatterTableKernel_SetAt(pEntries, uiCRC, arKey, arValue, uiSlot))
            BSTScatterTableBase_Rehash();
    }

    unsigned int uiPad00;          // 00
    unsigned int uiCapacity;       // 04
    unsigned int uiFree;           // 08
    unsigned int uiLastFree;       // 0C
    FileMgrEntry* pSentinel;       // 10
    unsigned __int64 uiPad18;      // 18
    FileMgrEntry* pEntries;        // 20
};

extern FileMgrMap DAT_1436d9598;
extern unsigned int DAT_1458d0688;      // guard bits of the shared empty string below
extern BSFixedStringCS DAT_1458d0680;   // the shared empty string
extern const char DAT_142c4bb83[];      // ""
void __cdecl QEmptyString_2_destroy_empty();           // destroys DAT_1458d0680 at exit
extern void* DAT_1436d9518;
extern bool DAT_1436d95e0;

class BGSLocalizedStringIL : public BSFixedStringCS
{
private:
    void ResolveID(const TESFile& arFile, unsigned int auiID);
};

// src: PC_PDB_2019 0x1401b3930
void BGSLocalizedStringIL::ResolveID(const TESFile& arFile, unsigned int auiID)
{
    MemoryContextScope kcontext(0x61);
    if (!auiID)
    {
        if (!(DAT_1458d0688 & 1))
        {
            DAT_1458d0688 |= 1;
            new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        BSFixedStringCS::operator=(DAT_1458d0680);
    }
    else
    {
        BSFixedString kfilename(arFile.cFilename);
        BGSLocalizedStringFileMgr* pmgr;
        unsigned int uiCRC;
        if (!DAT_1436d9598.GetAt(kfilename, pmgr, uiCRC) || !pmgr)
        {
            void* pmemory = MemoryManager::Instance().Allocate(0x38, 0, false);
            BGSLocalizedStringFileMgr* pnew;
            if (pmemory)
            {
                bool bflag = DAT_1436d95e0;
                pnew = StringFileInfo_ctor(pmemory, kfilename.QString(), DAT_1436d9518, bflag);
            }
            else
                pnew = 0;
            pmgr = pnew;
            DAT_1436d9598.SetAt(kfilename, pnew, uiCRC);
        }
        StringFileInfo_ResolveID(pmgr, auiID, *this);
    }
}
}   // namespace f4m_1401b3930

// @f4 0x1401b4320
// `anonymous namespace'::UpdateTaggedString   bgslocalizedstring.cpp:1319
namespace f4m_1401b4330 {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSStringPool
{
public:
    class Entry;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS& operator<<(const char* apString);
    const char* QString() const;
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS&);

private:
    BSStringPool::Entry* pData;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t aSize, size_t aAlignment);
        ~AutoScrapBuffer();

        void* pBuffer;
    };
};

namespace
{
    const char* const pTagPrefixC = "<ID=";

    // src: PC_PDB_2019 0x1401b4330
    void UpdateTaggedString(BSFixedStringCS& arDest, const char* apNewText)
    {
        MemoryContextScope kContext(0x61);
        if (!apNewText)
            apNewText = "";

        const char* pOld = arDest.QString();
        const bool bTagged = pOld ? strncmp(pOld, pTagPrefixC, 4) == 0 : false;
        if (bTagged)
        {
            const unsigned int uiTagLength = 13;
            unsigned int uiSize = static_cast<unsigned int>(strlen(apNewText)) + uiTagLength + 1;
            MemoryManager::AutoScrapBuffer buf(uiSize, 8);
            char* pBuffer = static_cast<char*>(buf.pBuffer);
            const char* pTaggedText = arDest.QString();
            strncpy_s(pBuffer, uiTagLength + 1, pTaggedText, uiTagLength);
            strcpy_s(pBuffer + uiTagLength, uiSize - uiTagLength, apNewText);
            arDest << pBuffer;
        }
        else if (!*apNewText)
            arDest = BSFixedStringCS::QEmptyString();
        else
            arDest << apNewText;
    }
}
}   // namespace f4m_1401b4330

// @f4 0x1401b4480
// `anonymous namespace'::TagifyString   bgslocalizedstring.cpp:1365
namespace f4m_1401b4490 {
class BSFixedStringCS {
public:
    unsigned int QLength() const;
    const char* QString() const;

    void* pString;
};

namespace MemoryManager {
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* pData;
    };
}

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void** AssignStringHandle(void** handle, const char* string);

int ExtractID(const char* text);

// Replaces the "<ID=XXXXXXXX>" prefix of the string with the given form ID (or adds one).
bool TagifyString_f(BSFixedStringCS* string, uint32_t formID)
{
    bool result = true;
    unsigned int size = string->QLength() + 14;
    MemoryManager::AutoScrapBuffer buffer(size, 8);
    char* text = (char*)buffer.pData;

    const char* current = string->QString();
    bool hasID = false;
    if (current) {
        hasID = strncmp(current, "<ID=", 4) == 0;
    }
    if (hasID) {
        if (ExtractID(string->QString()) == -1) {
            char badString[260] = { 0 };
            strncpy_s(badString, string->QString(), sizeof(badString) - 1);
            result = false;
        } else {
            FormatTextBuffer(text, size, "%s%08X%c%s", "<ID=", formID, '>', string->QString() + 13);
            AssignStringHandle(&string->pString, text);
        }
    } else {
        FormatTextBuffer(text, size, "%s%08X%c%s", "<ID=", formID, '>', string->QString());
        AssignStringHandle(&string->pString, text);
    }
    return result;
}
}   // namespace f4m_1401b4490

// @f4 0x1401b5da0
// `anonymous namespace'::StringFileInfo::StringFileInfo   bgslocalizedstring.cpp:1468
namespace f4m_1401b5db0 {
// Names from the 2019 symbol set for what this constructor calls and reads.
void BSsprintf_f(char* apBuffer, uint64_t auiBufferSize, const char* apFormat, ...); // BSsprintf
void BSFixedString_ctor(BSFixedString* apThis, const char* apString);                     // BSFixedString(const char*)
void BSFixedString_ctor_2(BSFixedString* apThis, const BSFixedString* apOther);             // BSFixedString(const BSFixedString&)
void BSFixedString_op_shift_left(BSFixedString* apThis, const char* apString);                     // BSFixedString::operator=(const char*)
void atexit_f(void (*apFunction)(void));                                        // atexit
void QEmptyString_2_destroy_empty_2();                                                                // atexit destructor of the empty string

extern const char* DAT_1436d4b40;      // the language the game runs in
extern const unsigned char DAT_142c4bb83[];  // the empty string
extern const char* DAT_1436d9520;      // directory the strings files live in
extern BSFixedString DAT_1458d4170;    // the shared empty string
extern uint32_t DAT_1458d4178;         // guard of the shared empty string

enum MEM_CONTEXT
{
    MC_UNKNOWN = 0
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// The engine's resource stream, as much of it as the constructor touches.  src: PC_PDB_2019
namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kError = 1
    };

    enum SeekMode
    {
        SM_SET = 0,
        SM_CUR = 1,
        SM_END = 2
    };

    class Location;

    class Stream
    {
    public:
        virtual ~Stream();                                                          // 0x00
        virtual ErrorCode DoOpen() = 0;                                             // 0x08
        virtual void DoClose() = 0;                                                 // 0x10
        virtual uint64_t DoGetKey() const;                                          // 0x18
        virtual ErrorCode DoGetInfo(void* apInfo);                                  // 0x20
        virtual void DoClone(void* apClone) const;                                  // 0x28
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) = 0;                        // 0x30
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead);         // 0x38
        virtual ErrorCode DoWrite(const void* apBuffer, uint64_t auiBytes, uint64_t& auiWritten);                 // 0x40
        virtual ErrorCode DoSeek(int64_t aiOffset, SeekMode aeMode, uint64_t& auiPos) = 0;                        // 0x48

        uint32_t uiTotalSize;   // 0x08
        uint32_t uiFlags;       // 0x0C
    };
}

uint32_t BSResource_GetOrCreateStream(const char* apPath, BSResource::Stream** appStream, bool abWritable, BSResource::Location* apLocation);

// The game's global array new, kept out of line at 0x140042ee0 (bound to ??_U@YAPEAX_K@Z).  src: PC_PDB_2019 0x140042ee0
inline void* operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

namespace
{
    struct StringFileInfo
    {
        struct Entry
        {
            uint32_t uiID;      // 0x00
            uint32_t uiOffset;  // 0x04

            Entry() : uiID(0), uiOffset(0) {}
        };

        Entry* pEntryArray;              // 0x00
        uint32_t uiNumEntries;           // 0x08
        uint32_t uiUnused;               // 0x0C
        uint8_t* pStringBlock;           // 0x10
        uint32_t uiStringBlockSize;      // 0x18
        uint32_t uiStringBlockOffset;    // 0x1C
        BSResource::Stream* spStream;    // 0x20
        BSSpinLock StreamLock;           // 0x28
        BSFixedString FilePath;          // 0x30

        StringFileInfo(const char* apFilename, const char* apStringsFileExt, bool abStoreStringBlock);
    };

    // src: PC_PDB_2019 0x1401b5db0
    StringFileInfo::StringFileInfo(const char* apFilename, const char* apStringsFileExt, bool abStoreStringBlock)
    {
        this->pEntryArray = 0;
        this->uiNumEntries = 0;
        this->pStringBlock = 0;
        this->uiStringBlockSize = 0;
        this->uiStringBlockOffset = 0;
        this->spStream = 0;
        this->StreamLock.owningThread = 0;
        this->StreamLock.lockCount = 0;
        this->StreamLock;

        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(&DAT_1458d4170, (const char*)DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }
        BSFixedString_ctor_2(&this->FilePath, &DAT_1458d4170);

        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(97), false, 0, 0);

        const char* pLanguage = DAT_1436d4b40;
        const char* pFileName = apFilename;
        const char* pDot = strrchr(apFilename, '.');
        char acFileName[272];
        if (pDot != 0)
        {
            const ptrdiff_t iNameLength = pDot - apFilename;
            strncpy_s(acFileName, iNameLength + 1, apFilename, iNameLength);
            acFileName[iNameLength] = 0;
            pFileName = acFileName;
        }

        char acStringsFilePath[272];
        BSsprintf_f(acStringsFilePath, 0x104, "%s/%s_%s%s", DAT_1436d9520, pFileName, pLanguage, apStringsFileExt);
        BSFixedString_op_shift_left(&this->FilePath, acStringsFilePath);

        uint32_t uinumEntries = 0;
        uint32_t uistringBlockSize = 0;
        uint64_t ui64read = 0;

        const uint32_t uiStreamResult = BSResource_GetOrCreateStream(acStringsFilePath, &this->spStream, false, 0);
        bool bReadOK;
        if (uiStreamResult != 0)
        {
            bReadOK = false;
        }
        else
        {
            BSResource::Stream* pStream = this->spStream;
            const uint32_t uiOpenFlags = abStoreStringBlock ? 14 : 10;
            uint32_t uiFlags;
            do
            {
                uiFlags = pStream->uiFlags;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&pStream->uiFlags, (long)(uiFlags | uiOpenFlags), (long)uiFlags) != uiFlags);

            bReadOK = pStream->DoOpen() == BSResource::kNone
                   && (this->spStream->uiFlags & 1) == 0
                   && this->spStream->DoRead(&uinumEntries, 4, ui64read) == BSResource::kNone
                   && ui64read == 4
                   && (this->spStream->uiFlags & 1) == 0
                   && this->spStream->DoRead(&uistringBlockSize, 4, ui64read) == BSResource::kNone
                   && ui64read == 4;
        }

        this->uiNumEntries = uinumEntries;
        this->pEntryArray = new Entry[uinumEntries];
        this->uiStringBlockSize = uistringBlockSize;

        const uint64_t uiEntryBytes = uinumEntries * sizeof(Entry);
        const bool bEntriesReadOK = bReadOK
                                 && (this->spStream->uiFlags & 1) == 0
                                 && this->spStream->DoRead(this->pEntryArray, uiEntryBytes, ui64read) == BSResource::kNone
                                 && ui64read == uiEntryBytes;

        uint64_t ui64StringBlockPos = 0;
        this->spStream->DoSeek(0, BSResource::SM_CUR, ui64StringBlockPos);
        this->uiStringBlockOffset = (uint32_t)ui64StringBlockPos;

        if (abStoreStringBlock)
        {
            uint8_t* pBlock = new uint8_t[uistringBlockSize];
            const uint64_t uiBlockBytes = uistringBlockSize;
            if (bEntriesReadOK
                && (this->spStream->uiFlags & 1) == 0
                && this->spStream->DoRead(pBlock, uiBlockBytes, ui64read) == BSResource::kNone
                && ui64read == uiBlockBytes)
            {
                this->pStringBlock = pBlock;
            }

            BSResource::Stream* pCloseStream = this->spStream;
            uint32_t uiCloseFlags;
            do
            {
                uiCloseFlags = pCloseStream->uiFlags;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&pCloseStream->uiFlags, (long)(uiCloseFlags & 0xFFFFFFF1), (long)uiCloseFlags) != uiCloseFlags);
            pCloseStream->DoClose();

            if (this->spStream != 0)
            {
                BSResource::Stream* pOldStream = this->spStream;
                this->spStream = 0;
                if (pOldStream != 0)
                {
                    uint32_t uiFlags = pOldStream->uiFlags;
                    uint32_t uiOldFlags;
                    uint32_t uiNewFlags;
                    do
                    {
                        uiOldFlags = uiFlags;
                        uiNewFlags = uiOldFlags - 0x1000;
                        uiFlags = (uint32_t)_InterlockedCompareExchange((long*)&pOldStream->uiFlags, (long)uiNewFlags, (long)uiOldFlags);
                    } while (uiFlags != uiOldFlags);
                    if ((uiNewFlags & 0xFFFFF000) == 0)
                        delete pOldStream;
                }
            }
        }

    }
}
}   // namespace f4m_1401b5db0

// @f4 0x1401b79c0
// `anonymous namespace'::StringFileInfo::ResolveID   bgslocalizedstring.cpp:1555
namespace f4m_1401b79d0 {
extern const char DAT_142c4bb83[];
extern const char pTagPrefixC_f[];
extern const char DAT_142c5cfe8[];
extern const char* DAT_1436d9528;
extern bool DAT_1436d95f8;
extern "C" __declspec(thread) int etMemContextS;

struct BSFixedStringCS {
    const char* QString() const;
    unsigned QLength() const;
};
extern BSFixedStringCS DAT_1458d4ad8;
int BSsprintf(char*, size_t, const char*, ...);

// src: PDB 1.10.155
namespace MemoryManager {
struct AutoScrapBuffer {
    char* pPtr;

    AutoScrapBuffer();
    AutoScrapBuffer(size_t size, size_t alignment);
    ~AutoScrapBuffer();

    void Swap(AutoScrapBuffer& other)
    {
        char* incoming = other.pPtr;
        other.pPtr = pPtr;
        pPtr = incoming;
    }
};
}

// src: PDB 1.10.155
namespace BGSLocalizedStrings {
struct ScrapStringBuffer {
    MemoryManager::AutoScrapBuffer Buffer;
    size_t Offset;

    ScrapStringBuffer() : Offset(0) {}
    explicit ScrapStringBuffer(size_t size) : Buffer(size, 8), Offset(0) {}
    ScrapStringBuffer(size_t size, const char* text) : Buffer(size, 8), Offset(0)
    {
        strcpy_s(Buffer.pPtr, size, text);
    }

    ScrapStringBuffer& operator=(ScrapStringBuffer&& other)
    {
        Buffer.Swap(other.Buffer);
        Offset = other.Offset;
        return *this;
    }
};
}

using BGSLocalizedStrings::ScrapStringBuffer;
ScrapStringBuffer ErrorScrapString();

// src: PDB 1.10.155
namespace BSResource {
enum ErrorCode { Success };
enum SeekMode { SM_SET };
struct Info;
struct Stream;
struct StreamPtr { Stream* pPtr; };

struct Stream {
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey();
    virtual ErrorCode DoGetInfo(Info*);
    virtual void DoClone(StreamPtr*);
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t*);
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t*);
    virtual ErrorCode DoWrite(const void*, uint64_t, uint64_t*);
    virtual ErrorCode DoSeek(int64_t, SeekMode, uint64_t*);

    unsigned uiTotalSize;
    unsigned uiFlags;
};
}

namespace {
// src: PDB 1.10.155
struct StringFileInfo {
    struct Entry {
        unsigned uiID;
        unsigned uiOffset;
    };
    struct StringRecord {
        unsigned size;
        char text[1];
    };

    Entry* pEntryArray;
    unsigned uiNumEntries;
    unsigned char* pStringBlock;
    unsigned uiStringBlockSize;
    unsigned uiStringBlockOffset;
    BSResource::StreamPtr spStream;
    BSSpinLock StreamLock;

    ScrapStringBuffer ResolveID(unsigned auiID);
};

struct StreamGuard {
    BSSpinLock* lock;
    explicit StreamGuard(BSSpinLock& target) : lock(&target) { lock->Lock(); }
    ~StreamGuard() { if (lock) lock->Unlock(); }
};

struct AllocationTagScope {
    int saved;
    explicit AllocationTagScope(int value) : saved(etMemContextS) { etMemContextS = value; }
    ~AllocationTagScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x1401b79d0
ScrapStringBuffer StringFileInfo::ResolveID(unsigned auiID)
{
    AllocationTagScope allocationTag(97);
    ScrapStringBuffer result;
    if (!auiID) {
        result = ScrapStringBuffer(1, DAT_142c4bb83);
    } else {
        unsigned end = uiNumEntries;
        int index = -1;
        if (end != 0) {
            const Entry* entries = pEntryArray;
            unsigned begin = 0;
            do {
                unsigned middle = (begin + end) / 2;
                unsigned id = entries[middle].uiID;
                if (auiID < id)
                    end = middle;
                else if (auiID > id)
                    begin = middle + 1;
                else
                    index = middle;
            } while (begin < end && index == -1);
        }

        if (index >= 0) {
            if (pStringBlock) {
                const StringRecord* record = reinterpret_cast<const StringRecord*>(pStringBlock + pEntryArray[index].uiOffset);
                const unsigned length = record->size;
                const char* text = length > 1 ? record->text : DAT_1436d9528;
                const bool reconstructTags = DAT_1436d95f8;
                unsigned size = length > 1 ? length : 1;
                if (reconstructTags)
                    size += 13;
                if (size > 1) {
                    if (reconstructTags) {
                        result = ScrapStringBuffer(size);
                        BSsprintf(result.Buffer.pPtr, size, DAT_142c5cfe8, pTagPrefixC_f, auiID, '>', text);
                    } else {
                        result = ScrapStringBuffer(size, text);
                    }
                } else {
                    result = ScrapStringBuffer(1, DAT_142c4bb83);
                }
            } else {
                unsigned uistrSize = 0;
                uint64_t ui64read = 0;
                StreamGuard guard(StreamLock);
                bool success;
                BSResource::Stream* const seekStream = spStream.pPtr;
                const unsigned offset = uiStringBlockOffset + pEntryArray[index].uiOffset;
                if (seekStream->DoSeek(offset, BSResource::SM_SET, &ui64read) == BSResource::Success) {
                    BSResource::Stream* stream = spStream.pPtr;
                    success = !(stream->uiFlags & 1) &&
                              stream->DoRead(&uistrSize, sizeof(uistrSize), &ui64read) == BSResource::Success &&
                              ui64read == sizeof(uistrSize);
                } else {
                    success = false;
                }
                uistrSize = uistrSize > 1 ? uistrSize : 1;
                if (DAT_1436d95f8)
                    uistrSize += 13;
                if (uistrSize > 1) {
                    result = ScrapStringBuffer(uistrSize);
                    char* text = result.Buffer.pPtr;
                    if (DAT_1436d95f8) {
                        BSsprintf(text, uistrSize, DAT_142c5cfe8, pTagPrefixC_f, auiID, '>', DAT_142c4bb83);
                        text += 13;
                        uistrSize -= 13;
                    }
                    uint64_t size = uistrSize;
                    if (success) {
                        BSResource::Stream* stream = spStream.pPtr;
                        success = !(stream->uiFlags & 1) &&
                                  stream->DoRead(text, size, &ui64read) == BSResource::Success &&
                                  ui64read == size;
                    }
                } else {
                    result = ScrapStringBuffer(1, DAT_142c4bb83);
                }
                if (!success)
                    result = ErrorScrapString();
            }
        } else {
            unsigned size = DAT_1458d4ad8.QLength() + 1;
            result = ScrapStringBuffer(size, DAT_1458d4ad8.QString());
        }
    }
    return result;
}
}
}   // namespace f4m_1401b79d0

// @f4 0x1401b7e60
// `anonymous namespace'::StringFileInfo::ResolveID   bgslocalizedstring.cpp:1652
namespace f4m_1401b7e70 {
class BSStringPool
{
public:
    struct Entry;
};

// src: PC_PDB_2019 (class BSFixedStringCS, 8 bytes: pData); the members this function calls, at their map addresses
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);                       // 0x141b42740
    BSFixedStringCS& operator=(const BSFixedStringCS& arString); // 0x141b42850
    BSFixedStringCS& operator<<(const char* apString);           // 0x141b427f0
    static const BSFixedStringCS& QEmptyString();                // 0x1400b3a20

    BSStringPool::Entry* pData;
};

namespace BSResource
{
// src: PC_PDB_2019 (BSResource ErrorCode / SeekMode); only the values this function tests
enum ErrorCode
{
    kNone = 0
};

enum SeekMode
{
    kSeekBegin = 0
};

// src: PC_PDB_2019 (BSResource::Stream: DoRead and DoSeek with the parameter types of the map's overrides, e.g.
// LooseFileStream::DoRead 0x141b86360, DoSeek 0x141b865e0); the slots before them are placeholders
class Stream
{
public:
    virtual ~Stream();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& arRead) const;   // slot 6
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arResult) const;         // slot 9

    // src: reasoned names (the public inline forms of the two virtuals: a seek, and a whole read refused on a stream
    // whose flag bit 0 is set)
    ErrorCode Seek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arResult) const { return DoSeek(aiOffset, aeMode, arResult); }

    bool Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& arRead) const
    {
        return !(uiFlags & 1) && DoRead(apBuffer, auiBytes, arRead) == kNone && arRead == auiBytes;
    }

    unsigned int uiTotalSize;   // 0x8
    unsigned int uiFlags;       // 0xc
};
}

namespace
{
// src: reasoned layout (the string file's sorted ID table, its loaded string block or its stream, and the stream's lock)
struct StringEntry
{
    unsigned int uiID;
    unsigned int uiOffset;
};

struct StringRecord
{
    unsigned int uiLength;
    char acText[1];
};

class StringFileInfo
{
public:
    void ResolveID(unsigned int auiID, BSFixedStringCS& arString);

    StringEntry* pEntries;            // 0x0
    unsigned int uiCount;             // 0x8
    unsigned int uiPad0C;             // 0xc
    const unsigned char* pStrings;    // 0x10
    unsigned int uiPad18;             // 0x18
    unsigned int uiBaseOffset;        // 0x1c
    BSResource::Stream* pStream;      // 0x20
    BSSpinLock kLock;                 // 0x28
};
}

namespace
{
// src: PC_PDB_2019 (TagifyString, a file-static of this unit)
bool TagifyString(BSFixedStringCS& arString, unsigned int auiID);
}

// src: reasoned name (the engine's memory context of the current thread, as in the verified matches)
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

// The function-local static empty string of ID 0 (its guard and its atexit destructor) at the game's addresses (no map
// names), the missing-string text and the tagify switch (no map names).
extern BSFixedStringCS DAT_1458d0680;
extern unsigned int DAT_1458d0688;
extern const char DAT_142c4bb83[];
void QEmptyString_2_destroy_empty();
extern BSFixedStringCS DAT_1458d4ad8;
extern const char* DAT_1436d9528;
extern bool DAT_1436d95f8;

// src: PC_PDB_2019 0x1401b7e70
void StringFileInfo::ResolveID(unsigned int auiID, BSFixedStringCS& arString)
{
    MemoryContextScope kContext(0x61);

    if (auiID == 0)
    {
        if (!(DAT_1458d0688 & 1))
        {
            DAT_1458d0688 |= 1;
            new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        arString = DAT_1458d0680;
    }
    else
    {
        const unsigned int uiEntries = uiCount;
        int iFound = -1;
        if (uiEntries != 0)
        {
            const StringEntry* pEntry = pEntries;
            unsigned int uiHigh = uiEntries;   // Q14: declared before uiLow (operand order of the midpoint sum)
            unsigned int uiLow = 0;
            do
            {
                const unsigned int uiMid = (uiLow + uiHigh) >> 1;
                const unsigned int uiMidID = pEntry[uiMid].uiID;
                if (auiID < uiMidID)
                    uiHigh = uiMid;
                else if (auiID > uiMidID)
                    uiLow = uiMid + 1;
                else
                    iFound = static_cast<int>(uiMid);
            } while (uiLow < uiHigh && iFound == -1);
        }

        if (iFound < 0)
        {
            arString = DAT_1458d4ad8;
        }
        else if (pStrings)
        {
            const StringRecord* pRecord = reinterpret_cast<const StringRecord*>(pStrings + pEntries[iFound].uiOffset);
            const unsigned int uiLength = pRecord->uiLength;
            const char* pText = (uiLength > 1) ? pRecord->acText : DAT_1436d9528;
            if (uiLength > 1)
                arString << pText;
            else
                arString = BSFixedStringCS::QEmptyString();
        }
        else
        {
            unsigned int uistrsize = 0;
            unsigned __int64 ui64read = 0;
            BSAutoLock<BSSpinLock> kAutoLock(kLock);
            BSResource::Stream* pFileStream = pStream;   // Q14: the stream read into a local before the seek's arguments
            bool bOK = pFileStream->Seek(uiBaseOffset + pEntries[iFound].uiOffset, BSResource::kSeekBegin, ui64read) == BSResource::kNone
                && pStream->Read(&uistrsize, 4, ui64read);
            if (uistrsize > 1)
            {
                MemoryManager::AutoScrapBuffer buf(uistrsize, 8);
                char* pBuffer = static_cast<char*>(buf.pPtr);
                const unsigned __int64 uiLength = uistrsize;   // Q14: the length widened into a local before the read
                bOK = bOK && pStream->Read(pBuffer, uiLength, ui64read);
                arString << pBuffer;
            }
            else
            {
                arString = BSFixedStringCS::QEmptyString();
            }
            if (!bOK)
                arString = DAT_1458d4ad8;
        }
    }

    if (DAT_1436d95f8)
        TagifyString(arString, auiID);
}
}   // namespace f4m_1401b7e70
