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
