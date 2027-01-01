#include "f4_common.h"


// @f4 0x141b59370
// BSBTreeFile::PageFile::~PageFile   bstbtreefile.cpp:133
namespace f4m_141b59380 {
// BSBTreeFile::PageFile destructor  // src: PDB 1.10.155

struct BSSystemFile {
    unsigned int uiFlags;
    void* hFile;
};

struct PageFile {
    BSSystemFile File;
    unsigned int uiOwnerCount;
    unsigned int uiPhysicalSize;
    unsigned int uiLogicalSize;
    unsigned int uiPageSize;
    unsigned int uiPageShift;
    bool bValid;
};

struct Params {
    unsigned int uiMagic;
    unsigned int uiLogicalSize;
    unsigned int uiPageSize;
    unsigned int uiPageShift;
};

enum ErrorCode { EC_NONE = 0 };

extern ErrorCode BSSystemFile_DoSeek(PageFile* file, long long offset, int origin, long long* transferred);
extern ErrorCode BSSystemFile_DoWrite(PageFile* file, const Params* params, unsigned int size, long long* transferred);
extern void BSSystemFile_dtor(PageFile* file);

void BSBTreeFile_PageFile_dtor(PageFile* thisPtr)
{
    if (thisPtr->bValid) {
        Params params;
        params.uiMagic = 0x9A6EF17E;
        params.uiLogicalSize = thisPtr->uiLogicalSize;
        params.uiPageSize = thisPtr->uiPageSize;
        params.uiPageShift = thisPtr->uiPageShift;
        long long transferred;
        ErrorCode status = BSSystemFile_DoSeek(thisPtr, 0, 0, &transferred);
        thisPtr->File.uiFlags = (thisPtr->File.uiFlags & 0x80000000) | status;
        if (status == EC_NONE) {
            ErrorCode writeStatus = BSSystemFile_DoWrite(thisPtr, &params, 16, &transferred);
            thisPtr->File.uiFlags = (thisPtr->File.uiFlags & 0x80000000) | writeStatus;
        }
    }
    BSSystemFile_dtor(thisPtr);
}
}   // namespace f4m_141b59380

// @f4 0x141b59460
// BSBTreeFile::PageFile::Read   bstbtreefile.cpp:181
namespace f4m_141b59470 {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		kErrorNone = 0,
		kErrorInvalidOffset = 6
	};

	ErrorCode ReadAt(void* apDest, unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned __int64& arRead) const
	{
		ErrorCode eError = DoReadAt(apDest, auiSize, auiOffset, arRead);
		uiState = (uiState & 0x80000000) | eError;
		return eError;
	}

private:
	ErrorCode DoReadAt(void* apDest, unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned __int64& arRead) const;

	mutable unsigned int uiState; // the last error in the low 31 bits, a flag in bit 31
	void* hFile;
};

namespace BSBTreeFile
{
	class PageFile
	{
	public:
		BSSystemFile::ErrorCode Read(void* apDest, unsigned __int64 auiPageIndex);

		BSSystemFile File;
		unsigned int uiOwnerCount;
		unsigned int uiPhysicalSize;
		unsigned int uiLogicalSize;
		unsigned int uiPageSize;
		unsigned int uiPageShift;
		bool bValid;
	};

	// src: PC_PDB_2019 0x141b59470 (BSSystem/BSTBTreeFile.cpp)
	BSSystemFile::ErrorCode PageFile::Read(void* apDest, unsigned __int64 auiPageIndex)
	{
		unsigned __int64 ult = 0;
		const unsigned __int64 uiOffset = auiPageIndex << uiPageShift;
		if (uiOffset && uiOffset < uiPhysicalSize)
			return File.ReadAt(apDest, uiPageSize, uiOffset, ult);
		return BSSystemFile::kErrorInvalidOffset;
	}
}
}   // namespace f4m_141b59470

// @f4 0x141b594c0
// BSBTreeFile::PageFile::Write   bstbtreefile.cpp:198
namespace f4m_141b594d0 {
// src: PC_PDB_2019 0x141b594d0 (BSBTreeFile::PageFile::Write in BSSystem/BSTBTreeFile.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_NONE = 0,
        BSSF_NOT_EXIST = 1,
        BSSF_INVALID_PATH = 2,
        BSSF_FILE_ERROR = 3,
        BSSF_INVALID_TYPE = 4,
        BSSF_MEMORY_ERROR = 5,
        BSSF_INVALID_PARAM = 6
    };

    enum SeekMode
    {
        BSSF_SEEK_SET = 0,
        BSSF_SEEK_CUR = 1,
        BSSF_SEEK_END = 2
    };

    // Seeks and keeps the result as the file's last error.
    ErrorCode Seek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPos)
    {
        ErrorCode eError = DoSeek(aiOffset, aeMode, auiPos);
        uiFlags &= 0x80000000;
        uiFlags |= eError;
        return eError;
    }

    // Writes and keeps the result as the file's last error.
    ErrorCode Write(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten)
    {
        ErrorCode eError = DoWrite(apBuffer, auiBytes, auiWritten);
        uiFlags &= 0x80000000;
        uiFlags |= eError;
        return eError;
    }

    unsigned int uiFlags;   // 0x00: the last error, with the top bit kept
    void* hFile;            // 0x08

private:
    ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPos) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
};

namespace BSBTreeFile
{
// src: PC_PDB_2019 (BSBTreeFile::PageFile)
class PageFile
{
public:
    BSSystemFile::ErrorCode Write(const void* apSrc, unsigned __int64 auiPageIndex);

    BSSystemFile File;            // 0x00
    unsigned int uiOwnerCount;    // 0x10
    unsigned int uiPhysicalSize;  // 0x14
    unsigned int uiLogicalSize;   // 0x18
    unsigned int uiPageSize;      // 0x1c
    unsigned int uiPageShift;     // 0x20
    bool bValid;                  // 0x24
};

// Writes one page at its place in the file; page 0 and pages past the logical end are refused.
BSSystemFile::ErrorCode PageFile::Write(const void* apSrc, unsigned __int64 auiPageIndex)
{
    unsigned __int64 ult = 0;
    BSSystemFile::ErrorCode eError = BSSystemFile::BSSF_INVALID_PARAM;
    unsigned __int64 uiOffset = auiPageIndex << uiPageShift;
    if (uiOffset && uiOffset < uiLogicalSize)
    {
        eError = File.Seek(uiOffset, BSSystemFile::BSSF_SEEK_SET, ult);
        if (eError == BSSystemFile::BSSF_NONE && ult == uiOffset)
        {
            eError = File.Write(apSrc, uiPageSize, ult);
            if (uiOffset + uiPageSize > uiPhysicalSize)
                uiPhysicalSize = (unsigned int)(uiOffset + uiPageSize);
        }
    }
    return eError;
}
}
}   // namespace f4m_141b594d0

// @f4 0x141b59580
// BSBTreeFile::PageInfoTable::QRequiredTableSize   bstbtreefile.cpp:226
namespace f4m_141b59590 {
// Reasoned: the power-of-two capacity for 1.5 times the count (at most 2^31).
uint32_t BSBTreeFile_PageInfoTable_QRequiredTableSize(uint32_t count)
{
    uint32_t wanted = (count * 3) >> 1;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < wanted && steps-- != 0)
        size += size;
    return size;
}
}   // namespace f4m_141b59590

// @f4 0x141b595b0
// BSBTreeFile::PageInfoTable::PageInfoTable   bstbtreefile.cpp:267
namespace f4m_141b595c0 {
uint64_t * BSBTreeFile_PageInfoTable_ctor(uint64_t *argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4,uint32_t argument5)
{
  uint64_t *value1;
  uint64_t value2;
  int64_t value3;

  value3 = 0;
  argument1[2] = argument2;
  argument1[3] = argument4;
  *(uint32_t *)(argument1 + 4) = argument3;
  *argument1 = 0;
  argument1[1] = 0;
  *(uint64_t *)((int64_t)argument1 + 0x24) = 0;
  if (argument5 != 0) {
    value2 = (uint64_t)argument5;
    do {
      value1 = (uint64_t *)(argument1[3] + value3);
      value3 = value3 + 0x18;
      *value1 = *argument1;
      *argument1 = (uint64_t)value1;
      value2 = value2 - 1;
    } while (value2 != 0);
    memset((void *)(argument1[2]), (int)(0), (size_t)((uint64_t)argument3 << 3));
  }
  return argument1;
}
}   // namespace f4m_141b595c0

// @f4 0x141b59620
// BSBTreeFile::PageInfoTable::~PageInfoTable   bstbtreefile.cpp:286
namespace f4m_141b59630 {
// Does nothing (an empty override or callback).
void BSBTreeFile_PageInfoTable_dtor()
{
}
}   // namespace f4m_141b59630

// @f4 0x141b59630
// BSBTreeFile::PageInfoTable::AcquireInfo   bstbtreefile.cpp:402
namespace f4m_141b59640 {
namespace BSBTreeFile {
struct PageInfo {
  enum { kActive = 0x20000000u, kOnLRU = 0x40000000u, kDirty = 0x80000000u };
  PageInfo *pLeft;
  PageInfo *pRight;
  unsigned uiFlags;
  unsigned uiData;
};
}
extern char DAT_143846d84; // Deleted slot marker

namespace BSBTreeFile {
class PageInfoTable {
public:
  PageInfo *pAvail;
  PageInfo *pLRU;
  PageInfo **ppTable;
  PageInfo *pInfoA;
  unsigned uiTableSize;
  unsigned uiActiveCount;
  unsigned uiDirtyOnLRU;

  void RemoveFromLRU(PageInfo *apInfo) {
    PageInfo *pRight = apInfo->pRight;
    if (pRight == apInfo) {
      pLRU = 0;
    } else {
      if (pLRU == apInfo)
        pLRU = pRight;
      pRight->pLeft = apInfo->pLeft;
      apInfo->pLeft->pRight = pRight;
    }
    apInfo->uiFlags &= ~PageInfo::kOnLRU;
    apInfo->pRight = 0;
    apInfo->pLeft = 0;
    uiDirtyOnLRU -= apInfo->uiFlags >> 31;
  }

  bool AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex,
                   unsigned __int64 &aruiCached, unsigned __int64 auiToAcquireIfCached);

private:
  PageInfo *GetPage(unsigned __int64 &aruiDirtyIndex) {
    PageInfo *pNew = pAvail;
    if (pNew) {
      pAvail = pNew->pLeft;
      pNew->pLeft = 0;
      aruiDirtyIndex = 0;
    } else {
      pNew = PopLRU();
      if (pNew)
        aruiDirtyIndex = (pNew->uiFlags & PageInfo::kDirty) ? pNew->uiData : 0;
    }
    return pNew;
  }

  PageInfo *PopLRU();
};

// src: PC_PDB_2019 0x141b59640
bool PageInfoTable::AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex,
                                unsigned __int64 &aruiDirtyIndex, unsigned __int64 &aruiCached,
                                unsigned __int64 auiToAcquireIfCached) {
  PageInfo *pInfo = 0;
  const unsigned invalidIndex = ~0u;
  unsigned freeIndex = invalidIndex;
  unsigned count = uiTableSize;
  const unsigned mask = uiTableSize - 1;
  unsigned index = static_cast<unsigned>(auiPageIndex) & mask;
  bool bDone = false;
  bool bSuccess = false;

  do {
    PageInfo *const &pEntry = ppTable[index];
    if (!pEntry) {
      if (freeIndex == invalidIndex)
        freeIndex = index;
      bDone = true;
    } else if (pEntry == reinterpret_cast<PageInfo *>(&DAT_143846d84)) {
      if (freeIndex == invalidIndex)
        freeIndex = index;
    } else if (pEntry->uiData == auiPageIndex) {
      pInfo = pEntry;
      if (pInfo->uiFlags & PageInfo::kOnLRU) {
        RemoveFromLRU(pInfo);
        pInfo->uiFlags |= 1;
      } else {
        pInfo->uiFlags += static_cast<unsigned>(auiToAcquireIfCached);
      }
      bSuccess = true;
      aruiCached = 1;
      aruiDirtyIndex = 0;
      bDone = bSuccess;
    }
    index = (index * 5 + 1) & mask;
  } while (--count && !bDone);

  if (!pInfo) {
    pInfo = GetPage(aruiDirtyIndex);
    if (pInfo) {
      pInfo->uiFlags = PageInfo::kActive | 1;
      pInfo->uiData = static_cast<unsigned>(auiPageIndex);
      ppTable[freeIndex] = pInfo;
      ++uiActiveCount;
      aruiCached = 0;
      bSuccess = true;
    }
  }

  arpPage = pInfo;
  return bSuccess;
}
}
}   // namespace f4m_141b59640

// @f4 0x141b59800
// BSBTreeFile::PageInfoTable::AcquireInfo   bstbtreefile.cpp:494
namespace f4m_141b59810 {
namespace BSBTreeFile {
struct PageInfo;
}
extern BSBTreeFile::PageInfo DAT_143846d84;
namespace BSBTreeFile {
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    unsigned int uiFlags;
    unsigned int uiData;
};
class PageInfoTable
{
public:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize;
    unsigned int uiActiveCount;
    unsigned int uiDirtyOnLRU;
    bool BSBTreeFile_PageInfoTable_AcquireInfo(PageInfo*& arpPage, unsigned long long auiPageIndex, unsigned long long& aruiDirtyIndex);
private:
    PageInfo* PopLRU();
};
// src: PC_PDB_2019 0x141b59810
bool PageInfoTable::BSBTreeFile_PageInfoTable_AcquireInfo(PageInfo*& arpPage, unsigned long long auiPageIndex, unsigned long long& aruiDirtyIndex)
{
    PageInfo* pPage = pAvail;
    if (pPage)
    {
        pAvail = pPage->pLeft;
        pPage->pLeft = 0;
        aruiDirtyIndex = 0;
    }
    else
    {
        pPage = PopLRU();
        if (pPage)
        {
            unsigned int d = (pPage->uiFlags & 0x80000000) ? pPage->uiData : 0;
            aruiDirtyIndex = d;
        }
    }
    bool bResult = false;
    if (pPage)
    {
        unsigned int uiSize = uiTableSize;
        unsigned int uiMask = uiSize - 1;
        unsigned int uiIndex = (unsigned int)auiPageIndex & uiMask;
        do
        {
            PageInfo* pExisting = ppTable[uiIndex];
            if (!pExisting || pExisting == &DAT_143846d84)
            {
                pPage->uiFlags = 0x20000001;
                pPage->uiData = (unsigned int)auiPageIndex;
                ppTable[uiIndex] = pPage;
                ++uiActiveCount;
                bResult = true;
            }
            else
            {
                uiIndex = (uiIndex * 5 + 1) & uiMask;
            }
            --uiSize;
        } while (uiSize && !bResult);
    }
    arpPage = pPage;
    return bResult;
}
}
}   // namespace f4m_141b59810

// @f4 0x141b598f0
// BSBTreeFile::PageInfoTable::ReleaseInfo   bstbtreefile.cpp:534
namespace f4m_141b59900 {
namespace BSBTreeFile
{
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    unsigned int uiFlags;
    unsigned int uiData;
};

class PageInfoTable
{
public:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize;
    unsigned int uiActiveCount;
    unsigned int uiDirtyOnLRU;

    void ReleaseInfo(PageInfo*& arpPage);
};

// src: PC_PDB_2019 0x141b59900
void PageInfoTable::ReleaseInfo(PageInfo*& arpPage)
{
    unsigned int uiFlags = arpPage->uiFlags - 1;
    if ((uiFlags & 0x0FFFFFFFu) == 0)
    {
        if ((uiFlags & 0x10000000u) != 0)
        {
            arpPage->uiFlags = 0;
            arpPage->pLeft = pAvail;
            pAvail = arpPage;
        }
        else
        {
            if (pLRU)
            {
                arpPage->pRight = pLRU;
                arpPage->pLeft = pLRU->pLeft;
                pLRU->pLeft->pRight = arpPage;
                pLRU->pLeft = arpPage;
            }
            else
            {
                arpPage->pLeft = arpPage->pRight = arpPage;
                pLRU = arpPage;
            }
            uiDirtyOnLRU += (uiFlags >> 31);
            arpPage->uiFlags = uiFlags | 0x40000000u;
        }
        arpPage = 0;
    }
    else
    {
        arpPage->uiFlags = uiFlags;
    }
}
}
}   // namespace f4m_141b59900

// @f4 0x141b599a0
// BSBTreeFile::PageInfoTable::RemoveUnusedDirtyPages   bstbtreefile.cpp:582
namespace f4m_141b599b0 {
namespace BSBTreeFile
{
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    uint32_t uiFlags;
    uint32_t uiData;
};

class PageInfoTable
{
public:
    void RemoveUnusedDirtyPages(PageInfo const*& arpHead, bool abSort);

private:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    uint32_t uiTableSize;
    uint32_t uiActiveCount;
    uint32_t uiDirtyOnLRU;
};
}

extern unsigned int DAT_143846d84;

// src: PC_PDB_2019 0x141b599b0
void BSBTreeFile::PageInfoTable::RemoveUnusedDirtyPages(PageInfo const*& arpHead, bool abSort)
{
    uint32_t remaining = uiDirtyOnLRU;
    PageInfo* pl = 0;

    if (remaining != 0)
    {
        PageInfo* page = pLRU;
        PageInfo* sentinel = reinterpret_cast<PageInfo*>(&DAT_143846d84);
        do
        {
            PageInfo* next = page->pRight;
            if ((page->uiFlags & 0x40000000u) != 0)
            {
                const uint32_t mask = uiTableSize - 1;
                uint32_t slot = page->uiData & mask;
                bool found = false;
                do
                {
                    if (ppTable[slot] == page)
                    {
                        ppTable[slot] = sentinel;
                        --uiActiveCount;
                        found = true;
                    }
                    slot = (slot * 5 + 1) & mask;
                } while (!found);

                PageInfo* nextNode = page->pRight;
                if (nextNode == page)
                    pLRU = 0;
                else
                {
                    if (pLRU == page)
                        pLRU = nextNode;
                    nextNode->pLeft = page->pLeft;
                    page->pLeft->pRight = nextNode;
                }
                page->uiFlags &= ~0x40000000u;
                page->pLeft = 0;
                page->pRight = 0;
                uiDirtyOnLRU -= page->uiFlags >> 31;
                page->pLeft = pl;
                pl = page;
                page->uiFlags = 0;
                --remaining;
            }
            page = next;
        } while (remaining != 0);

        if (!abSort || pl == 0)
        {
            arpHead = pl;
            return;
        }

        PageInfo* output;

        uint32_t width = 1;
        for (;;)
        {
            PageInfo** tail = &output;
            output = 0;
            uint32_t runPairs = 0;
            while (pl != 0)
            {
                PageInfo* rightRun = pl;

                uint32_t leftCount = 0;
                uint32_t rightCount = width;
                uint32_t steps = width;
                ++runPairs;
                do
                {
                    rightRun = rightRun->pLeft;
                    ++leftCount;
                    --steps;
                } while (steps != 0 && rightRun != 0);

                while (leftCount || (rightCount && rightRun))
                {
                    PageInfo* node;
                    if (!leftCount)
                    {
                        node = rightRun;
                        rightRun = rightRun->pLeft;
                        --rightCount;
                    }
                    else if (!rightCount || !rightRun)
                    {
                        node = pl;
                        pl = pl->pLeft;
                        --leftCount;
                    }
                    else if (pl->uiData < rightRun->uiData)
                    {
                        node = pl;
                        pl = pl->pLeft;
                        --leftCount;
                    }
                    else
                    {
                        node = rightRun;
                        rightRun = rightRun->pLeft;
                        --rightCount;
                    }
                    *tail = node;
                    tail = &node->pLeft;
                }
                pl = rightRun;
            }
            width += width;
            *tail = 0;
            if (runPairs == 1)
                break;
            pl = output;
        }
        arpHead = output;
    }
    else
        arpHead = 0;
}
}   // namespace f4m_141b599b0

// @f4 0x141b59bb0
// BSBTreeFile::PageInfoTable::AllocatePage   bstbtreefile.cpp:366
namespace f4m_141b59bc0 {
struct CacheNode
{
    CacheNode* next;
    CacheNode* previous;
    uint32_t flags;
    uint32_t key;

    uint32_t GetKey() const
    {
        return (flags & 0x80000000u) ? key : 0;
    }
};

struct NodeCache
{
    CacheNode* freeNodes;
    CacheNode* leastRecent;

    CacheNode* BSBTreeFile_PageInfoTable_AllocatePage(size_t& previousKey);
};

CacheNode* BSBTreeFile_PageInfoTable_PopLRU(NodeCache* cache);

CacheNode* NodeCache::BSBTreeFile_PageInfoTable_AllocatePage(size_t& previousKey)
{
    CacheNode* node = freeNodes;
    if (node)
    {
        freeNodes = node->next;
        node->next = 0;
        previousKey = 0;
    }
    else
    {
        node = BSBTreeFile_PageInfoTable_PopLRU(this);
        if (node)
            previousKey = node->GetKey();
    }
    return node;
}
}   // namespace f4m_141b59bc0

// @f4 0x141b59c20
// BSBTreeFile::PageInfoTable::PopLRU   bstbtreefile.cpp:348
namespace f4m_141b59c30 {
// Cached entry: ring links, state flags (bit 30 queued, bit 31 pinned) and its hash.
struct CacheEntry
{
    CacheEntry* prev;
    CacheEntry* next;  // 0x08
    uint32_t flags;    // 0x10
    uint32_t hash;     // 0x14
};

// Placeholder stored in a hash slot whose entry was removed.
extern uint32_t DAT_143846d84;

// Cache: a ring of queued entries plus an open-addressed table of them.
struct EntryCache
{
    uint64_t unk00;
    CacheEntry* head;       // 0x08
    CacheEntry** slots;     // 0x10
    uint64_t unk18;
    uint32_t capacity;      // 0x20
    uint32_t used;          // 0x24
    uint32_t pinnedCount;   // 0x28

    CacheEntry* BSBTreeFile_PageInfoTable_PopLRU();
};

// Takes the entry at the head of the ring out of the table and the ring and returns it (null when empty).
CacheEntry* EntryCache::BSBTreeFile_PageInfoTable_PopLRU()
{
    CacheEntry* entry = head;
    if (entry)
    {
        uint32_t mask = capacity - 1;
        uint32_t index = entry->hash & mask;
        bool removed = false;
        do
        {
            if (slots[index] == entry)
            {
                slots[index] = reinterpret_cast<CacheEntry*>(&DAT_143846d84);
                --used;
                removed = true;
            }
            index = (index * 5 + 1) & mask;
        } while (!removed);

        CacheEntry* next = entry->next;
        if (next == entry)
        {
            head = 0;
        }
        else
        {
            if (head == entry)
                head = next;
            next->prev = entry->prev;
            entry->prev->next = next;
        }
        entry->flags &= ~0x40000000u;
        entry->next = 0;
        entry->prev = 0;
        pinnedCount -= entry->flags >> 31;
    }
    return entry;
}
}   // namespace f4m_141b59c30

// @f4 0x141b59d20
// BSBTreeFile::PageInfoTable::RemoveFromTable   bstbtreefile.cpp:292
namespace f4m_141b59d30 {
// The open-addressed slot table: the slot block at 0x10, the capacity at 0x20
// (a power of two) and the live count at 0x24.  src: reasoned name
struct HashSlotTable {
    unsigned char pad00[0x10];
    void** slots;                    // 0x10
    unsigned char pad18[0x20 - 0x18];
    uint32_t capacity;               // 0x20
    uint32_t count;                  // 0x24
};

// The key object as far as removal needs it: its stored hash at 0x14.
// src: reasoned name
struct HashKey {
    unsigned char pad00[0x14];
    uint32_t hash;                   // 0x14
};

// The vacated-slot marker object.  src: reasoned name (its first dword is
// 0xDEADBEEF and slot pointers are compared by identity)
extern "C" unsigned char DAT_143846d84[];

// Removes the key from the open-addressed table.  src: reasoned name
void BSBTreeFile_PageInfoTable_RemoveFromTable(HashSlotTable* self, HashKey* key)
{
    uint32_t mask = self->capacity - 1;
    uint32_t index = key->hash & mask;
    bool removed = false;

    do {
        if (self->slots[index] == key) {
            self->slots[index] = DAT_143846d84;
            --self->count;
            removed = true;
        }

        index = (index * 5 + 1) & mask;
    } while (!removed);
}
}   // namespace f4m_141b59d30

// @f4 0x141b59d80
// BSBTreeFile::MemoryPager::MemoryPager   bstbtreefile.cpp:686
namespace f4m_141b59d90 {
// A small record whose first field is a 32-bit value.
struct Record
{
    unsigned int value;
};

// src: reasoned name (assigns the value and returns the record).
Record* BSBTreeFile_MemoryPager_ctor(Record* self, unsigned int unused, unsigned int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_141b59d90

// @f4 0x141b59d90
// BSBTreeFile::MemoryPager::~MemoryPager   bstbtreefile.cpp:688
namespace f4m_141b59da0 {
// Does nothing (an empty override or callback).
void BSBTreeFile_MemoryPager_dtor()
{
}
}   // namespace f4m_141b59da0

// @f4 0x141b59da0
// BSBTreeFile::MemoryPager::AcquireRoot   bstbtreefile.cpp:690
namespace f4m_141b59db0 {
void* BSBTreeFile_MemoryPager_AllocatePage(void* a, void* b, void* c, int* done);

// src: reasoned; sets *done, then forwards everything to BSBTreeFile_MemoryPager_AllocatePage. Name unknown.
void* BSBTreeFile_MemoryPager_AcquireRoot(void* a, void* b, void* c, int* done)
{
    *done = 1;
    return BSBTreeFile_MemoryPager_AllocatePage(a, b, c, done);
}
}   // namespace f4m_141b59db0

// @f4 0x141b59dc0
// BSBTreeFile::MemoryPager::AllocatePage   bstbtreefile.cpp:695
namespace f4m_141b59dd0 {
struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);
void* MemoryManager_Allocate(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AllocationContextScope {
    int32_t iPrevious;

    void Enter(int32_t aiContext) {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }

    void Leave() {
        etMemContextS = iPrevious;
    }
};

struct MemoryPager {
    uint32_t uiPageSize;
};

bool BSBTreeFile_MemoryPager_AllocatePage(MemoryPager* apPager, void*& arpPage, uint64_t& aruiPageIndex) {
    AllocationContextScope kScope;
    kScope.Enter(9);
    MemoryManager* pManager = GetMemoryManager();
    void* pPage = MemoryManager_Allocate(pManager, apPager->uiPageSize, 0x80, true);
    arpPage = pPage;
    aruiPageIndex = reinterpret_cast<uint64_t>(pPage);
    kScope.Leave();
    return pPage != 0;
}
}   // namespace f4m_141b59dd0

// @f4 0x141b59e70
// BSBTreeFile::MemoryPager::DeallocatePage   bstbtreefile.cpp:706
namespace f4m_141b59e80 {
struct MemoryManager;
struct HeapAllocator;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t active)
    {
        previous = etMemContextS;
        etMemContextS = active;
    }

    void Leave() const { etMemContextS = previous; }
};

inline void FreeAligned(void* allocation)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, true);
}

void BSBTreeFile_MemoryPager_DeallocatePage(HeapAllocator*, void* allocation)
{
    AllocationContextScope scope;
    scope.Enter(9);
    FreeAligned(allocation);
    scope.Leave();
}
}   // namespace f4m_141b59e80
