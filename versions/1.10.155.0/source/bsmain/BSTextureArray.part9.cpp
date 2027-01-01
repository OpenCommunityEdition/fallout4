#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"

// @f4 0x141ce8b80
// BSTextureArray::MasterTextureDB::Entry::`scalar deleting destructor'
namespace f4m_141ce8b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MasterTextureDB_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141ce8b90

// @f4 0x141ce8bd0
// BSTextureArray::MasterTexture::IDToVirtualEntry::`scalar deleting destructor'
namespace f4m_141ce8be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MasterTexture_IDToVirtualEntry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141ce8be0

// @f4 0x141ce94d0
// BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,BSTextureArray::Info,2048>::BalancedInsert   bstbtreefile.h:1894
namespace f4m_141ce94e0 {
// src: PC_PDB_2019 0x141ce94e0
namespace BSTextureArray {
class MasterTexture;

struct Info {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;

    Info(const Info& arOther)
        : uiWidth(arOther.uiWidth),
          uiHeight(arOther.uiHeight),
          uiFormat(arOther.uiFormat),
          uiUserKey(arOther.uiUserKey) {}
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum {
            eMaxKeys = (PageSize - sizeof(unsigned int) - sizeof(unsigned __int64)) /
                       (sizeof(Key) + sizeof(unsigned __int64))
        };
        Key KeyA[eMaxKeys];
        unsigned __int64 uiPageIndexA[eMaxKeys + 1];
    };

    static unsigned int* QFlagsAddr(void* apPage) {
        return static_cast<unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }

    static const unsigned int* QFlagsAddr(const void* apPage) {
        return static_cast<const unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned int)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned int QActiveCount(const LeafNode* apNode) {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

    static void MoveToNode(LeafNode* __restrict apDest, unsigned int auiDestPos,
                           LeafNode* __restrict apSrc, unsigned int auiSourcePos,
                           unsigned int auiCount) {
        if (auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
        }
    }

    static void MoveRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiDest,
                          unsigned int auiCount) {
        const unsigned int uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned int auiDest, unsigned int auiStart,
                         unsigned int auiCount) {
        const unsigned int uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiEnd) {
        const unsigned int uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned int uiBytes = uiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight,
                               LeafNode* __restrict apNode, const Entry& arEntry,
                               unsigned int auiPos,
                               typename PageBasics<Key, PageSize>::InteriorNode* __restrict apParent,
                               unsigned int auiParentPos, unsigned int& aruiDirtyFlags);
};

// src: PC_PDB_2019 0x141ce94e0
template<>
bool PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::BalancedInsert(
    LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
    const BSTextureArray::MasterTextureDB::Entry& arEntry, unsigned int auiPos,
    PageBasics<BSTextureArray::Info, 2048>::InteriorNode* __restrict apParent,
    unsigned int auiParentPos, unsigned int& aruiDirtyFlags) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : eMaxEntries;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries) {
        const unsigned int uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount) {
            MoveToNode(apRight, 0, apNode, uiNewCount, uiMove);
            ShiftRight(apNode, auiPos, uiNewCount);
            new (&apNode->EntryA[auiPos]) BSTextureArray::MasterTextureDB::Entry(arEntry);
        } else {
            const unsigned int uiRightPos = auiPos - uiNewCount;
            MoveToNode(apRight, 0, apNode, uiNewCount + 1, uiRightPos - 1);
            new (&apRight->EntryA[uiRightPos - 1]) BSTextureArray::MasterTextureDB::Entry(arEntry);
            MoveToNode(apRight, uiRightPos, apNode, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apRight, uiRightCount + uiMove);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiNewCount].Key;
        aruiDirtyFlags = 2;
        bResult = true;
    } else if (uiLeftCount < uiRightCount) {
        const unsigned int uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos) {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            const unsigned int uiLeftKeep = auiPos - uiMove;
            MoveLeft(apNode, 0, uiMove, uiLeftKeep);
            new (apNode->EntryA + auiPos - uiMove) BSTextureArray::MasterTextureDB::Entry(arEntry);
            MoveLeft(apNode, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        } else {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned int uiInsertPos = uiLeftCount + auiPos;
            unsigned int uiRem = uiMove - auiPos;
            new (&apLeft->EntryA[uiInsertPos]) BSTextureArray::MasterTextureDB::Entry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeft, uiInsertPos, apNode, auiPos, uiRem);
            MoveLeft(apNode, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apLeft, uiLeftCount + uiMove);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount + uiMove - 1].Key;
        aruiDirtyFlags = 1;
        bResult = true;
    } else {
        aruiDirtyFlags = 0;
    }
    return bResult;
}
}
}   // namespace f4m_141ce94e0

// @f4 0x141ce9930
// BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,BSResource::ID,2048>::BalancedInsert   bstbtreefile.h:1894
namespace f4m_141ce9940 {
namespace BSResource {

struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID {
    unsigned int uiDir;

    ID& operator=(const ID& r) {
        uiDir = r.uiDir;
        unsigned long long v = (static_cast<unsigned long long>(r.uiExt) << 32) | r.uiFile;
        uiFile = static_cast<unsigned int>(v);
        uiExt = static_cast<unsigned int>(v >> 32);
        return *this;
    }
};

} // namespace BSResource

namespace BSTextureArray {
class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID key;
        unsigned int uiVirtualIndex;
        IDToVirtualEntry(const IDToVirtualEntry& r) {
            key.uiFile = r.key.uiFile;
            key.uiExt = r.key.uiExt;
            key.uiDir = r.key.uiDir;
            uiVirtualIndex = r.uiVirtualIndex;
        }
    };
};
} // namespace BSTextureArray

namespace BSBTreeFile {

template<class TKey, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode {
        TKey keys[200];
    };
};

template<class TEntry, class TKey, unsigned int PageSize>
struct PGFSEDL : public PageBasics<TKey, PageSize> {
    enum {
        MAX_ENTRIES = ((PageSize - 4) / sizeof(TEntry)) & ~1u
    };

    struct LeafNode {
        TEntry entries[MAX_ENTRIES];
        unsigned char pad[PageSize - 4 - sizeof(TEntry) * MAX_ENTRIES];
        unsigned int uiCount;
    };

    static bool BalancedInsert(
        LeafNode* __restrict apLeft,
        LeafNode* __restrict apRight,
        LeafNode* __restrict apNode,
        const TEntry& arEntry,
        unsigned int auiInsertIdx,
        typename PageBasics<TKey, PageSize>::InteriorNode* __restrict apParent,
        unsigned int auiParentChildIdx,
        unsigned int& aruiDirtyMask);
};

template<class TEntry, class TKey, unsigned int PageSize>
bool PGFSEDL<TEntry, TKey, PageSize>::BalancedInsert(
    LeafNode* __restrict apLeft,
    LeafNode* __restrict apRight,
    LeafNode* __restrict apNode,
    const TEntry& arEntry,
    unsigned int auiInsertIdx,
    typename PageBasics<TKey, PageSize>::InteriorNode* __restrict apParent,
    unsigned int auiParentChildIdx,
    unsigned int& aruiDirtyMask)
{
    const unsigned int uiEntrySize = static_cast<unsigned int>(sizeof(TEntry));
    unsigned int uiLeftCount = apLeft ? (apLeft->uiCount & 0x7fffffffu) : static_cast<unsigned int>(MAX_ENTRIES);
    unsigned int uiRightCount = apRight ? (apRight->uiCount & 0x7fffffffu) : static_cast<unsigned int>(MAX_ENTRIES);

    bool bSuccess = false;
    if (uiRightCount < MAX_ENTRIES) {
        unsigned int uiSplit = (uiRightCount + MAX_ENTRIES) >> 1;
        unsigned int uiShift = MAX_ENTRIES - uiSplit;
        if (uiShift != 0 && uiRightCount != 0) {
            unsigned int uiBytes = uiRightCount * uiEntrySize;
            memmove_s(&apRight->entries[uiShift], uiBytes, &apRight->entries[0], uiBytes);
        }

        if (auiInsertIdx <= uiSplit) {
            if (uiShift != 0) {
                unsigned int uiBytes = uiShift * uiEntrySize;
                memcpy_s(&apRight->entries[0], uiBytes, &apNode->entries[uiSplit], uiBytes);
            }
            unsigned int uiMove = uiSplit - auiInsertIdx;
            if (uiMove != 0) {
                unsigned int uiBytes = uiMove * uiEntrySize;
                memmove_s(&apNode->entries[auiInsertIdx] + 1, uiBytes, &apNode->entries[auiInsertIdx], uiBytes);
            }
            new (&apNode->entries[auiInsertIdx]) TEntry(arEntry);
        } else {
            unsigned int uiRightIdx = auiInsertIdx - uiSplit;
            unsigned int uiBefore = uiRightIdx - 1;
            if (uiBefore != 0) {
                unsigned int uiBytes = uiBefore * uiEntrySize;
                memcpy_s(&apRight->entries[0], uiBytes, &apNode->entries[uiSplit + 1], uiBytes);
            }
            new (&apRight->entries[uiRightIdx - 1]) TEntry(arEntry);
            unsigned int uiAfter = MAX_ENTRIES - auiInsertIdx;
            if (uiAfter != 0) {
                unsigned int uiBytes = uiAfter * uiEntrySize;
                memcpy_s(&apRight->entries[uiRightIdx], uiBytes, &apNode->entries[auiInsertIdx], uiBytes);
            }
        }

        apNode->uiCount = (uiSplit + 1) | 0x80000000u;
        apRight->uiCount = (uiShift + uiRightCount) | 0x80000000u;
        apParent->keys[auiParentChildIdx] = apNode->entries[uiSplit].key;
        aruiDirtyMask = 2;
        bSuccess = true;
    } else if (uiLeftCount < uiRightCount) {
        unsigned int uiNewNodeCount = (uiLeftCount + MAX_ENTRIES) >> 1;
        unsigned int uiMoveToLeft = MAX_ENTRIES - uiNewNodeCount;

        if (uiMoveToLeft <= auiInsertIdx) {
            if (uiMoveToLeft != 0) {
                unsigned int uiBytes = uiMoveToLeft * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftCount], uiBytes, &apNode->entries[0], uiBytes);
            }
            unsigned int uiLocalIdx = auiInsertIdx - uiMoveToLeft;
            if (uiMoveToLeft != 0 && uiLocalIdx != 0) {
                unsigned int uiBytes = uiLocalIdx * uiEntrySize;
                memmove_s(&apNode->entries[0], uiBytes, &apNode->entries[uiMoveToLeft], uiBytes);
            }
            new (apNode->entries + auiInsertIdx - uiMoveToLeft) TEntry(arEntry);
            unsigned int uiTail = MAX_ENTRIES - auiInsertIdx;
            unsigned int uiDst = uiLocalIdx + 1;
            if (auiInsertIdx != uiDst && uiTail != 0) {
                unsigned int uiBytes = uiTail * uiEntrySize;
                memmove_s(&apNode->entries[uiDst], uiBytes, &apNode->entries[auiInsertIdx], uiBytes);
            }
        } else {
            if (auiInsertIdx != 0) {
                unsigned int uiBytes = auiInsertIdx * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftCount], uiBytes, &apNode->entries[0], uiBytes);
            }
            unsigned int uiLeftInsert = uiLeftCount + auiInsertIdx;
            unsigned int uiRem = uiMoveToLeft - auiInsertIdx;
            new (&apLeft->entries[uiLeftInsert]) TEntry(arEntry);
            --uiRem;
            if (uiRem != 0) {
                unsigned int uiBytes = uiRem * uiEntrySize;
                memcpy_s(&apLeft->entries[uiLeftInsert + 1], uiBytes, &apNode->entries[auiInsertIdx], uiBytes);
            }
            unsigned int uiSrcOff = uiRem + auiInsertIdx;
            unsigned int uiKeep = uiNewNodeCount + 1;
            if (uiSrcOff != 0 && uiKeep != 0) {
                unsigned int uiBytes = uiKeep * uiEntrySize;
                memmove_s(&apNode->entries[0], uiBytes, &apNode->entries[uiSrcOff], uiBytes);
            }
        }

        unsigned int uiNewLeftCount = uiMoveToLeft + uiLeftCount;
        apNode->uiCount = (uiNewNodeCount + 1) | 0x80000000u;
        apLeft->uiCount = uiNewLeftCount | 0x80000000u;
        apParent->keys[auiParentChildIdx - 1] = apLeft->entries[uiNewLeftCount - 1].key;
        aruiDirtyMask = 1;
        bSuccess = true;
    } else {
        aruiDirtyMask = 0;
    }
    return bSuccess;
}

template bool PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::BalancedInsert(
    LeafNode* __restrict, LeafNode* __restrict, LeafNode* __restrict,
    const BSTextureArray::MasterTexture::IDToVirtualEntry&, unsigned int,
    PageBasics<BSResource::ID, 2048>::InteriorNode* __restrict, unsigned int, unsigned int&);

} // namespace BSBTreeFile
}   // namespace f4m_141ce9940

// @f4 0x141cea210
// BSBTreeFile::BPTree<BSTextureArray::PagerType,BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,BSResource::ID,2048>,7>::CursorGetAt   bstbtreefile.h:859
namespace f4m_141cea220 {
struct EntryKey {
    __forceinline EntryKey& operator=(const EntryKey& other) {
        type = other.type;
        uint64_t id = other.Id();
        low = static_cast<uint32_t>(id);
        high = static_cast<uint32_t>(id >> 32);
        return *this;
    }

    __forceinline uint64_t Id() const {
        return (static_cast<uint64_t>(high) << 32) | low;
    }

    uint32_t low;
    uint32_t high;
    uint32_t type;
};

struct TreeEntry {
    EntryKey key;
    uint32_t value;
};

struct TreeNode {
    TreeEntry entries[0x7f];
    uint8_t unk7f0[0xc];
    uint32_t count;
};

struct TreeCursor {
    struct Level {
        TreeNode* node;
        uint64_t unk08;
    };

    Level levels[7];
    uint32_t indices[7];
    uint32_t depth;
};

struct EntryTree {
    bool BSBTreeFile_BPTree_CursorGetAt_2(TreeCursor* cursor, TreeEntry* out);

    uint8_t unk00[0x1c];
    uint32_t height;
};

// Copies the entry under the cursor when the cursor is at a valid leaf position.
bool EntryTree::BSBTreeFile_BPTree_CursorGetAt_2(TreeCursor* cursor, TreeEntry* out) {
    uint32_t levels = height;
    if (cursor->depth == levels) {
        uint32_t level = levels - 1;
        TreeNode* node = cursor->levels[level].node;
        uint32_t index = cursor->indices[level];
        bool valid = index < (node->count & 0x7fffffff);
        if (valid) {
            *out = node->entries[index];
            return true;
        }
        return valid;
    }
    return false;
}
}   // namespace f4m_141cea220

// @f4 0x141cea5e0
// BSBTreeFile::BPTree<BSTextureArray::PagerType,BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,BSResource::ID,2048>,7>::CursorInsertAt   bstbtreefile.h:1012
namespace f4m_141cea5f0 {
// bscoretypes.h
template <int N>
struct BSIntToType
{
};

namespace BSResource
{
// src: reasoned layout (file and extension hashes, then the directory hash: the 12-byte ID before
// IDToVirtualEntry::uiVirtualIndex at 0xc). The game copies the file/extension pair as one 64-bit key
// (two dword loads combined with shl/or, then split stores), and the directory first.
struct FileID
{
    uint64_t QKey() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
    void SetKey(uint64_t auiKey) { uiFile = static_cast<unsigned int>(auiKey); uiExt = static_cast<unsigned int>(auiKey >> 32); }
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
};
struct ID : public FileID
{
    ID() { uiFile = 0; uiExt = 0; uiDir = 0; }
    ID& operator=(const ID& aRHS) { uiDir = aRHS.uiDir; SetKey(aRHS.QKey()); return *this; }
    unsigned int uiDir;   // 0x08
};
}  // namespace BSResource

namespace BSBTreeFile
{
class MemoryPager
{
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode;
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize>
{
    typedef Value ValueType;
    typedef Key KeyType;

    struct LeafNode
    {
        Value EntryA[PageSize / sizeof(Value) - 1];
    };

    static bool TryInsertAt(LeafNode* apNode, const Value& arEntry, unsigned int auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Value& arEntry, unsigned int auiPos,
                            Key& akeysplit);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy
{
public:
    class PagePtr
    {
    public:
        union
        {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];   // 0x00
        uint32_t uiPosA[Depth];   // 0x70
        uint32_t uiDepth;         // 0x8c
    };

    typedef typename Policy::ValueType Value;
    typedef typename Policy::KeyType Key;

    bool CursorInsertAt(Cursor& arCursor, const Value& arEntry, Value& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, typename Policy::LeafNode* apNode, const Value& arEntry, unsigned int auiPos,
                              unsigned int auiLevel, BSIntToType<1>);
    void NewRoot(const Key& akeysplit, uint64_t auiPageIndex);

    Pager* pFPol;               // 0x00
    PagePtr pRoot;              // 0x08
    uint64_t uiRootPageIndex;   // 0x10
    uint32_t uiActive;          // 0x18
    uint32_t uiDepth;           // 0x1c
};
}  // namespace BSBTreeFile

namespace BSTextureArray
{
class PagerType : public BSBTreeFile::MemoryPager
{
};

class MasterTexture
{
public:
    struct IDToVirtualEntry
    {
        BSResource::ID ID;           // 0x00
        unsigned int uiVirtualIndex;   // 0x0c
    };
};
}  // namespace BSTextureArray

typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> TexturePolicy;
typedef BSBTreeFile::BPTree<BSTextureArray::PagerType, TexturePolicy, 7> TextureTree;
typedef BSTextureArray::MasterTexture::IDToVirtualEntry TextureEntry;

// src: PC_PDB_2019 0x141cea5f0
template <>
bool TextureTree::CursorInsertAt(Cursor& arCursor, const TextureEntry& arEntry, TextureEntry& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth)
    {
        unsigned int uiLevel = arCursor.uiDepth - 1;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        unsigned int uiPos = arCursor.uiPosA[uiLevel];
        if (abKeyFound)
        {
            arPrevious = pPage.pLN->EntryA[uiPos];
            pPage.pLN->EntryA[uiPos] = arEntry;
            bResult = true;
        }
        else
        {
            bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
            if (!bResult)
            {
                if (uiLevel)
                {
                    bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                }
                else
                {
                    BSResource::ID keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage))
                    {
                        InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, arEntry, uiPos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}
}   // namespace f4m_141cea5f0

// @f4 0x141cea790
// BSBTreeFile::BPTree<BSTextureArray::PagerType,BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,BSTextureArray::Info,2048>,7>::CursorInsertSplitNonRoot   bstbtreefile.h:1339
namespace f4m_141cea7a0 {
// src: PC_PDB_2019 0x141cea7a0
namespace BSTextureArray
{
class PagerType;

struct Info
{
    // src: sibling texture tree
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;
};

struct MasterTexture;

namespace MasterTextureDB
{
struct Entry
{
    Info Key;
    MasterTexture* pValue;
};
}
}

namespace BSBTreeFile
{
// src: PC_PDB_2019 0x141b59dd0
class MemoryPager
{
public:
    bool AllocatePage(void*& page, uint64_t& pageIndex);
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    enum { InteriorCapacity = (PageSize - sizeof(uint64_t) - sizeof(unsigned int)) /
                              (sizeof(Key) + sizeof(uint64_t)) };

    struct InteriorNode
    {
        // src: reasoned names from separator keys, child page references and the page trailer
        Key KeyA[InteriorCapacity];
        uint64_t ChildA[InteriorCapacity + 1];
        uint64_t reservedLink;
        uint64_t reservedIndex;
        unsigned int pageFlags;
        unsigned int uiCount;
    };

    // src: PC_PDB_2019 0x141cee610
    static void ShiftRight(InteriorNode* page, unsigned int position, unsigned int count)
    {
        const unsigned int moveCount = count - position;
        if (moveCount)
        {
            const unsigned int keyBytes = moveCount * sizeof(Key);
            const unsigned int childBytes = moveCount * sizeof(uint64_t);
            memmove_s(&page->KeyA[position] + 1, keyBytes, &page->KeyA[position], keyBytes);
            memmove_s(&page->ChildA[position + size_t(2)], childBytes,
                      &page->ChildA[position + size_t(1)], childBytes);
        }
    }

    // src: PC_PDB_2019 0x141cee880
    static bool TryInsertAt(InteriorNode* page, const Key& key, uint64_t childPage,
                            unsigned int position)
    {
        const unsigned int count = page->uiCount;
        const bool hasRoom = count < InteriorCapacity;
        if (hasRoom)
        {
            ShiftRight(page, position, count);
            new (&page->KeyA[position]) Key(key);
            page->ChildA[position + 1] = childPage;
            page->uiCount = count + 1;
        }
        return hasRoom;
    }

    // src: PC_PDB_2019 0x141cecd10
    static void InsertSplit(InteriorNode* __restrict newPage, InteriorNode* __restrict page, Key& separator,
                            uint64_t childPage, unsigned int position);
    // src: PC_PDB_2019 0x141ceec00
    static bool TryOverflowLeft(InteriorNode* __restrict left, InteriorNode* __restrict page, const Key& separator,
                                uint64_t childPage, unsigned int position, InteriorNode* __restrict parent,
                                unsigned int parentPosition);
    // src: PC_PDB_2019 0x141cef130
    static bool TryOverflowRight(InteriorNode* __restrict right, InteriorNode* __restrict page, const Key& separator,
                                 uint64_t childPage, unsigned int position, InteriorNode* __restrict parent,
                                 unsigned int parentPosition);
};

template <class Entry, class Key, unsigned int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize>
{
    struct LeafNode
    {
        Entry EntryA[(PageSize - 32) / sizeof(Entry)];
    };

    // src: PC_PDB_2019 0x141cec810
    static void InsertSplit(LeafNode* __restrict newPage, LeafNode* __restrict page, const Entry& entry,
                            unsigned int position, Key& separator);
};

template <class Pager, class PageFormat, unsigned int MaxDepth>
class BPTree : public PageFormat
{
    typedef typename PageFormat::InteriorNode InteriorNode;
    typedef typename PageFormat::LeafNode LeafNode;

    // src: sibling texture tree
    class PagePtr
    {
    public:
        union
        {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    // src: sibling texture tree
    struct ChildIndex
    {
        uint64_t index;

        operator uint64_t() const { return index; }
    };

    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;

public:
    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };

        PageEntry PageA[MaxDepth];
        unsigned int uiPosA[MaxDepth];
        unsigned int uiDepth;
    };

private:
    // src: PC_PDB_2019 0x141ced4e0
    void NewRoot(const BSTextureArray::Info& key, uint64_t childPage)
    {
        uint64_t previousRootIndex = 0;
        PagePtr previousRoot;
        previousRoot.pV = 0;
        if (pFPol->AllocatePage(previousRoot.pV, previousRootIndex))
        {
            memcpy_s(previousRoot.pV, sizeof(InteriorNode), pRoot.pV, sizeof(InteriorNode));
            const PagePtr root = pRoot;
            // Q14: Keep the old root's page index in a local before constructing the separator.
            const ChildIndex previousRootPage = { previousRootIndex };
            new (root.pIN->KeyA) BSTextureArray::Info(key);
            root.pIN->ChildA[0] = previousRootPage;
            root.pIN->ChildA[1] = childPage;
            root.pIN->uiCount = 1;
            ++uiDepth;
        }
    }

    bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf,
                                 const BSTextureArray::MasterTextureDB::Entry& arEntry,
                                 unsigned int auiLeafPos, unsigned int auiParentIndex);
};
}

namespace BSTextureArray
{
class PagerType : public BSBTreeFile::MemoryPager {};
}

typedef BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>
    TexturePageFormat;
typedef BSBTreeFile::PageBasics<BSTextureArray::Info, 2048> TexturePageBasics;

// src: PC_PDB_2019 0x141cea7a0
template <>
bool BSBTreeFile::BPTree<BSTextureArray::PagerType, TexturePageFormat, 7>::CursorInsertSplitNonRoot(
    Cursor& arCursor, LeafNode* apLeaf, const BSTextureArray::MasterTextureDB::Entry& arEntry,
    unsigned int auiLeafPos, unsigned int auiParentIndex)
{
    uint64_t uinewPage = 0;
    PagePtr newLeaf;
    newLeaf.pV = 0;
    if (pFPol->AllocatePage(newLeaf.pV, uinewPage))
    {
        unsigned int depth = auiParentIndex + 1;
        int splitPending = 1;
        uint64_t splitPage = uinewPage;
        BSTextureArray::Info keysplit;
        TexturePageFormat::InsertSplit(newLeaf.pLN, apLeaf, arEntry, auiLeafPos,
                                       keysplit);

        do
        {
            InteriorNode* page = arCursor.PageA[auiParentIndex].pPage.pIN;
            const unsigned int position = arCursor.uiPosA[auiParentIndex];
            if (TexturePageBasics::TryInsertAt(page, keysplit, splitPage, position))
                splitPending = 0;
            else
            {
                if (auiParentIndex)
                {
                    InteriorNode* parent = arCursor.PageA[auiParentIndex - 1].pPage.pIN;
                    const unsigned int parentPosition = arCursor.uiPosA[auiParentIndex - 1];
                    if (parentPosition + 1 <= parent->uiCount &&
                        TexturePageBasics::TryOverflowRight(
                            reinterpret_cast<InteriorNode*>(parent->ChildA[parentPosition + 1]),
                            page, keysplit, splitPage, position, parent, parentPosition))
                        splitPending = 0;
                    if (splitPending && parentPosition &&
                        TexturePageBasics::TryOverflowLeft(
                            reinterpret_cast<InteriorNode*>(parent->ChildA[parentPosition - 1]),
                            page, keysplit, splitPage, position, parent, parentPosition))
                        splitPending = 0;
                }
                if (splitPending)
                {
                    PagePtr newInterior;
                    newInterior.pV = 0;
                    if (pFPol->AllocatePage(newInterior.pV, uinewPage))
                    {
                        TexturePageBasics::InsertSplit(newInterior.pIN, page,
                                                       keysplit, splitPage, position);
                        splitPage = uinewPage;
                        depth = auiParentIndex;
                        --auiParentIndex;
                    }
                }
            }
            if (!depth)
            {
                if (splitPending)
                    NewRoot(keysplit, splitPage);
                return true;
            }
        } while (splitPending);

        return true;
    }
    return false;
}
}   // namespace f4m_141cea7a0

// @f4 0x141ceaad0
// BSBTreeFile::BPTree<BSTextureArray::PagerType,BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,BSResource::ID,2048>,7>::CursorInsertSplitNonRoot   bstbtreefile.h:1339
namespace f4m_141ceaae0 {
namespace BSResource {
    // src: PC_PDB_2019, member names describe the three components of a resource key.
    struct ID {
        ID() : uiFile(0), uiExtension(0), uiDirectory(0) {}

        unsigned int uiFile;
        unsigned int uiExtension;
        unsigned int uiDirectory;
    };
}

namespace BSGraphics {
    struct TextureHeader;  // src: PC_PDB_2019
}

namespace BSTextureStreamer {
    template <class Header>
    struct NativeDesc;  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141b59dd0
    class MemoryPager {
    public:
        bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);
    };

    // src: PC_PDB_2019, node members describe the stored keys, child indices and entry count.
    template <class Key, unsigned int PageSize>
    struct PageBasics {
        enum { InteriorCapacity = 100 };

        struct InteriorNode {
            Key KeyA[InteriorCapacity];
            uint64_t ChildA[InteriorCapacity + 1];
            unsigned int uiPageMetadata[(PageSize - InteriorCapacity * sizeof(Key) - (InteriorCapacity + 1) * sizeof(uint64_t)) / sizeof(unsigned int) - 1];
            unsigned int uiCount;
        };

        // src: Reasoned name for shifting the entries at and after the insertion point.
        static void ShiftForInsert(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount)
        {
            const unsigned int shift = auiCount - auiPos;
            if (shift != 0) {
                const unsigned int keyBytes = static_cast<unsigned int>(shift * sizeof(Key));
                const unsigned int childBytes = static_cast<unsigned int>(shift * sizeof(uint64_t));
                Key* keys = apNode->KeyA + auiPos;
                memmove_s(keys + 1, keyBytes, keys, keyBytes);
                memmove_s(apNode->ChildA + auiPos + 2, childBytes,
                          apNode->ChildA + auiPos + 1, childBytes);
            }
        }

        // src: Reasoned name for inserting a separator without splitting the node.
        static bool TryInsert(InteriorNode* __restrict apNode, const Key& arKey,
                              uint64_t auiPageIndex, unsigned int auiPos)
        {
            const unsigned int count = apNode->uiCount;
            const bool hasRoom = count < InteriorCapacity;
            if (hasRoom) {
                ShiftForInsert(apNode, auiPos, count);
                struct KeySlot { Key* p; };
                KeySlot destination = { apNode->KeyA + auiPos };
                if (destination.p) {
                    new (destination.p) Key(arKey);
                }
                apNode->ChildA[auiPos + 1] = auiPageIndex;
                apNode->uiCount = count + 1;
            }
            return hasRoom;
        }

        static void InsertSplit(InteriorNode* __restrict apRight, InteriorNode* __restrict apLeft,
                                Key& arKey, uint64_t auiPageIndex, unsigned int auiPos);
        static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                     const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                     InteriorNode* __restrict apParent, unsigned int auiParentPos);
        static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode,
                                    const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                    InteriorNode* __restrict apParent, unsigned int auiParentPos);
    };

    // src: PC_PDB_2019 0x141cb79b0
    template <class Entry, class Key, unsigned int PageSize>
    struct PGFSEDL : PageBasics<Key, PageSize> {
        typedef Entry EntryType;
        typedef Key KeyType;
        typedef PageBasics<Key, PageSize> Basics;
        enum { PageBytes = PageSize };

        struct LeafNode;
        static void InsertSplit(LeafNode* __restrict apRight, LeafNode* __restrict apLeft,
                                const Entry& arEntry, unsigned int auiPos, Key& arKey);
    };
}

namespace BSTextureArray {
    class PagerType : public BSBTreeFile::MemoryPager {};  // src: PC_PDB_2019
    class MasterTexture {
    public:
        // src: PC_PDB_2019 (16 bytes)
        struct IDToVirtualEntry {
            BSResource::ID ID;
            unsigned int uiVirtualIndex;
        };
    };
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    class BPTree : public PagePolicy {
        typedef typename PagePolicy::Basics Basics;
        typedef typename Basics::InteriorNode InteriorNode;
        typedef typename PagePolicy::LeafNode LeafNode;
        typedef typename PagePolicy::EntryType Entry;
        typedef typename PagePolicy::KeyType Key;

        union PagePtr {
            void* pPage;
            LeafNode* pLeaf;
            InteriorNode* pInterior;
        };

        struct Cursor {
            struct PageEntry {
                PagePtr pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };

        bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
                                      unsigned int auiLeafPos, unsigned int auiParentIndex);

        // src: PC_PDB_2019 0x141cb80c0
        void NewRoot(const Key& arKey, uint64_t auiPageIndex)
        {
            uint64_t rootCopyIndex = 0;
            void* rootCopy = 0;
            if (pFPol->AllocatePage(rootCopy, rootCopyIndex)) {
                memcpy_s(rootCopy, PagePolicy::PageBytes, pRoot.pPage, PagePolicy::PageBytes);
                struct ChildHandle { uint64_t v; };
                PagePtr root = pRoot;
                ChildHandle oldRootPage = { rootCopyIndex };
                new (root.pInterior->KeyA) Key(arKey);
                root.pInterior->ChildA[0] = oldRootPage.v;
                root.pInterior->ChildA[1] = auiPageIndex;
                root.pInterior->uiCount = 1;
                ++uiDepth;
            }
        }

        Pager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };

    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    bool BPTree<Pager, PagePolicy, MaxDepth>::CursorInsertSplitNonRoot(
        Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex)
    {
        uint64_t uinewPage = 0;
        void* newLeaf = 0;
        if (pFPol->AllocatePage(newLeaf, uinewPage)) {
            Key keysplit;
            unsigned int level = auiParentIndex + 1;
            unsigned int nodeIndex = auiParentIndex;
            unsigned int pending = 1;
            uint64_t splitPage = uinewPage;
            PagePolicy::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);

            for (;;) {
                InteriorNode* node = arCursor.PageA[nodeIndex].pPage.pInterior;
                const unsigned int pos = arCursor.uiPosA[nodeIndex];
                if (Basics::TryInsert(node, keysplit, splitPage, pos)) {
                    pending = 0;
                } else {
                    if (nodeIndex != 0) {
                        const unsigned int parentIndex = nodeIndex - 1;
                        InteriorNode* parent = arCursor.PageA[parentIndex].pPage.pInterior;
                        const unsigned int parentPos = arCursor.uiPosA[parentIndex];
                        if (parentPos + 1 <= parent->uiCount &&
                            Basics::TryOverflowRight(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos + 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                        if (pending && parentPos != 0 &&
                            Basics::TryOverflowLeft(
                                reinterpret_cast<InteriorNode*>(parent->ChildA[parentPos - 1]),
                                node, keysplit, splitPage, pos, parent, parentPos)) {
                            pending = 0;
                        }
                    }

                    if (pending) {
                        void* newInterior = 0;
                        if (pFPol->AllocatePage(newInterior, uinewPage)) {
                            Basics::InsertSplit(static_cast<InteriorNode*>(newInterior), node, keysplit, splitPage, pos);
                            splitPage = uinewPage;
                            level = nodeIndex;
                            --nodeIndex;
                        }
                    }
                }
                if (level == 0) {
                    break;
                }
                if (pending == 0) {
                    return true;
                }
            }

            if (pending) {
                NewRoot(keysplit, splitPage);
            }
            return true;
        }
        return false;
    }

    typedef PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048> ArrayPagePolicy;

    template bool BPTree<BSTextureArray::PagerType, ArrayPagePolicy, 7>::CursorInsertSplitNonRoot(
        Cursor&, ArrayPagePolicy::LeafNode*, const ArrayPagePolicy::EntryType&,
        unsigned int, unsigned int);
}
}   // namespace f4m_141ceaae0

// @f4 0x141ceae00
// BSBTreeFile::BPTree<BSTextureArray::PagerType,BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,BSTextureArray::Info,2048>,7>::CursorNext   bstbtreefile.h:871
namespace f4m_141ceae10 {
// src: PC_PDB_2019 0x141ceae10
// src: PC_PDB_2019 0x140369ab0 (BPTree::CursorNext template shape)

namespace BSTextureArray {
class PagerType;
struct Info {
    unsigned unk00;
    unsigned unk04;
    unsigned unk08;
    unsigned unk0C;
};
namespace MasterTextureDB {
struct Entry {
    unsigned unk00;
    unsigned unk04;
    unsigned unk08;
    unsigned unk0C;
    unsigned __int64 unk10;

    Entry& operator=(const Entry& arOther) {
        unk00 = arOther.unk00;
        unk04 = arOther.unk04;
        unk08 = arOther.unk08;
        unk0C = arOther.unk0C;
        unk10 = arOther.unk10;
        return *this;
    }
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    static const unsigned* QFlagsAddr(const void* page) {
        return static_cast<const unsigned*>(page) + PageSize / sizeof(unsigned) - 1;
    }

    struct InteriorNode {
        enum { keyCapacity = (PageSize - sizeof(unsigned) - sizeof(unsigned __int64)) / (sizeof(Key) + sizeof(unsigned __int64)) };
        Key KeyA[keyCapacity];
        unsigned __int64 uiPageIndexA[keyCapacity + 1];
    };

    static const InteriorNode* QInteriorNode(const void* page) {
        return (*QFlagsAddr(page) & 0x80000000) ? 0 : static_cast<const InteriorNode*>(page);
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Entry EntryA[(PageSize - sizeof(unsigned)) / sizeof(Entry)];
    };

    static bool GetAt(LeafNode* node, unsigned pos, Entry& entry) {
        bool valid = pos < (*PageBasics<Key, PageSize>::QFlagsAddr(node) & 0x7fffffff);
        if (valid)
            entry = node->EntryA[pos];
        return valid;
    }
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        operator typename Policy::LeafNode*() const { return pLN; }
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    bool CursorGetAt(const Cursor& cursor, BSTextureArray::MasterTextureDB::Entry& entry) const {
        return cursor.uiDepth == uiDepth &&
               Policy::GetAt(cursor.PageA[uiDepth - 1].pPage, cursor.uiPosA[uiDepth - 1], entry);
    }

    bool CursorNext(Cursor& arCursor, BSTextureArray::MasterTextureDB::Entry& arEntry) const;

    Pager* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

typedef BSTextureArray::MasterTextureDB::Entry Entry;
typedef BSTextureArray::Info Key;
typedef PGFSEDL<Entry, Key, 2048> Policy;
typedef BPTree<BSTextureArray::PagerType, Policy, 7> Tree;

// src: PC_PDB_2019 0x140369ab0
template<> bool Tree::CursorNext(Cursor& arCursor, Entry& arEntry) const
{
    bool found = GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);

    if (found) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
    } else if (uiDepth > 1) {
        unsigned level = arCursor.uiDepth - 2;
        for (;;) {
            unsigned next = arCursor.uiPosA[level] + 1;
            PagePtr page = arCursor.PageA[level].pPage;
            if (next <= *QFlagsAddr(arCursor.PageA[level].pPage.pIN)) {
                const Policy::InteriorNode* node = QInteriorNode(page.pV);
                do {
                    arCursor.uiPosA[level++] = next;
                    page.pV = reinterpret_cast<void*>(node->uiPageIndexA[next]);
                    arCursor.PageA[level].pPage = page;
                    arCursor.PageA[level].uiPageIndex = node->uiPageIndexA[next];
                    node = QInteriorNode(page.pV);
                    next = 0;
                } while (node);

                arCursor.uiPosA[level] = 0;
                found = CursorGetAt(arCursor, arEntry);
                ++arCursor.uiPosA[level];
                if (found)
                    break;
            } else if (level) {
                --level;
                continue;
            } else {
                break;
            }
        }
    }
    return found;
}
}
}   // namespace f4m_141ceae10

// @f4 0x141ceb010
// BSBTreeFile::BPTree<BSTextureArray::PagerType,BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,BSTextureArray::Info,2048>,7>::CursorRemoveAt   bstbtreefile.h:1077
namespace f4m_141ceb020 {
// src: PC_PDB_2019 0x141ceb020

namespace BSTextureArray {

class PagerType;
class MasterTexture;

struct Info {
	unsigned int uiData[4];

	Info& operator=(const Info& arOther) {
		uiData[0] = arOther.uiData[0];
		uiData[1] = arOther.uiData[1];
		uiData[2] = arOther.uiData[2];
		uiData[3] = arOther.uiData[3];
		return *this;
	}
};

struct MasterTextureDB {
	struct Entry {
		Info Key;
		MasterTexture* pValue;
	};
};

} // namespace BSTextureArray

namespace BSBTreeFile {

template <class TEntry, class TKey, int PageSize>
struct PGFSEDL {
	enum { MAX_ENTRIES = (PageSize - 4) / sizeof(TEntry) };
	enum { MIN_ENTRIES = MAX_ENTRIES / 2 };

	struct LeafNode {
		TEntry Entries[MAX_ENTRIES];
		unsigned int uiPadding;
		unsigned int uiCountAndFlags;

		unsigned int GetCount() const {
			return uiCountAndFlags & 0x7fffffffU;
		}
		void SetLeafCount(unsigned int auiCount) {
			uiCountAndFlags = auiCount | 0x80000000U;
		}
	};

	static bool TryRemoveAt(LeafNode* apLeaf, TEntry& arPrev, unsigned int auiPos, unsigned int& arUnderflow) {
		bool bRemoved = false;
		unsigned int uiCount = apLeaf->GetCount();
		if (auiPos < uiCount) {
			unsigned int uiNewCount = uiCount - 1;
			TEntry* pEntry = &apLeaf->Entries[auiPos];
			arPrev = *pEntry;
			unsigned int uiShift = uiNewCount - auiPos;
			if (uiShift) {
				unsigned int uiBytes = uiShift * (unsigned int)sizeof(TEntry);
				memmove_s(pEntry, uiBytes, pEntry + 1, uiBytes);
			}
			apLeaf->SetLeafCount(uiNewCount);
			arUnderflow = (uiNewCount < MIN_ENTRIES) ? 1 : 0;
			bRemoved = true;
		}
		return bRemoved;
	}
};

template <class TPager, class TPage, int MaxDepth>
class BPTree : public TPage {
public:
	typedef typename TPage::LeafNode LeafNode;

	union PagePtr {
		LeafNode* pLeaf;
		unsigned __int64 uiRaw;
	};

	struct Cursor {
		struct PageEntry {
			PagePtr Ptr;
			unsigned __int64 uiIndex;
		};
		PageEntry PageA[MaxDepth];
		unsigned int uiPosA[MaxDepth];
		unsigned int uiDepth;
	};

private:
	TPager* pFPol;
	PagePtr pRoot;
	unsigned __int64 uiRootPageIndex;
	unsigned int uiActive;
	unsigned int uiDepth;

	bool CursorUnderflow(Cursor& arCursor, LeafNode* apLeaf, unsigned int auiLevel);

public:
	bool CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTextureDB::Entry& arPrev);
};

template <class TPager, class TPage, int MaxDepth>
bool BPTree<TPager, TPage, MaxDepth>::CursorRemoveAt(Cursor& arCursor, typename BSTextureArray::MasterTextureDB::Entry& arPrev) {
	bool bRemoved = false;
	if (arCursor.uiDepth == uiDepth) {
		unsigned int uiLevel = arCursor.uiDepth - 1;
		unsigned int uiUnderflow = 0;
		unsigned int uiPos = arCursor.uiPosA[uiLevel];
		PagePtr pPage = arCursor.PageA[uiLevel].Ptr;
		bRemoved = TPage::TryRemoveAt(pPage.pLeaf, arPrev, uiPos, uiUnderflow);
		if (bRemoved == true) {
			--uiActive;
			if (uiUnderflow) {
				if (uiLevel > 0) {
					bRemoved = CursorUnderflow(arCursor, pPage.pLeaf, uiLevel - 1);
				} else if (pPage.pLeaf->GetCount() == 0) {
					pRoot.pLeaf->SetLeafCount(0);
					uiDepth = 1;
				}
			}
		}
	}
	return bRemoved;
}

template bool BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::CursorRemoveAt(
	BPTree<BSTextureArray::PagerType, PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor&,
	BSTextureArray::MasterTextureDB::Entry&);

} // namespace BSBTreeFile
}   // namespace f4m_141ceb020

// @f4 0x141ceb3d0
// BSBTreeFile::BPTree<BSTextureArray::PagerType,BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,BSTextureArray::Info,2048>,7>::CursorUnderflow   bstbtreefile.h:1426
namespace f4m_141ceb3e0 {
namespace BSTextureArray {
struct Info {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiUserKey;
};
namespace MasterTextureDB {
struct Entry {
    Info Key;
    void* pValue;
};
}
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141ceb3e0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* apParent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(apParent)
                      ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pPage = TPolicy::Underflow(pleft, pright, apLeaf, apParent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int bDone = 0;

        do {
            if (!pPage)
                return true;

            uiChildPos = uiParentPos;
            if (pPage == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pPage == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pPage);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = apParent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(apParent) > 42) {
                    unsigned int uiCount = TPageBasics::QActiveCount(apParent) - 1;
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(apParent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                apParent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(apParent)
                                  ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pPage = TPageBasics::Underflow(pleft, pright, static_cast<InteriorNode*>(apNode), uiChildPos,
                                                   apParent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(apParent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(apParent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(apParent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 2048, pnewRoot, 2048);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    bDone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pPage = pright;
            }
        } while (!bDone);
        return true;
    }
    return false;
}
}

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureArray::PagerType,
                                   BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,
                                                        BSTextureArray::Info, 2048>,
                                   7>;
}   // namespace f4m_141ceb3e0

// @f4 0x141ceb6d0
// BSBTreeFile::BPTree<BSTextureArray::PagerType,BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,BSResource::ID,2048>,7>::CursorUnderflow   bstbtreefile.h:1426
namespace f4m_141ceb6e0 {
namespace BSResource {
struct ID {
    unsigned int uiRaw;
    unsigned int unk04;
    unsigned int unk08;
};
}

namespace BSTextureArray {
namespace MasterTexture {
struct IDToVirtualEntry {
    BSResource::ID ID;
    void* pVirtualEntry;
};
}
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141ceb6e0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* apParent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(apParent)
                      ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pPage = TPolicy::Underflow(pleft, pright, apLeaf, apParent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int bDone = 0;

        do {
            if (!pPage)
                return true;

            uiChildPos = uiParentPos;
            if (pPage == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pPage == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pPage);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = apParent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(apParent) > 50) {
                    unsigned int uiCount = TPageBasics::QActiveCount(apParent) - 1;
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(apParent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                apParent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(apParent)
                                  ? (pright = reinterpret_cast<void*>(apParent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pPage = TPageBasics::Underflow(pleft, pright, static_cast<InteriorNode*>(apNode), uiChildPos,
                                                   apParent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(apParent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(apParent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(apParent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(apParent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 2048, pnewRoot, 2048);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    bDone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pPage = pright;
            }
        } while (!bDone);
        return true;
    }
    return false;
}
}

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureArray::PagerType,
                                   BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,
                                                        BSResource::ID, 2048>,
                                   7>;
}   // namespace f4m_141ceb6e0

// @f4 0x141cec9b0
// BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,BSResource::ID,2048>::InsertSplit   bstbtreefile.h:1857
namespace f4m_141cec9c0 {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    FileID(const FileID& other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSTextureArray { namespace MasterTexture {
struct IDToVirtualEntry {
    BSResource::ID id;
    unsigned uiVirtualIndex;
};
} }

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSTextureArray::MasterTexture::IDToVirtualEntry VirtualEntry;
// src: PC_PDB_2019 0x141cec9c0
template<>
void PGFSEDL<VirtualEntry, BSResource::ID, 2048>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const VirtualEntry& entry, unsigned pos, BSResource::ID& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(VirtualEntry));
            VirtualEntry* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) VirtualEntry(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split.Set(src->EntryA[Half].id);
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) VirtualEntry(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(VirtualEntry));
            const VirtualEntry* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split.Set(src->EntryA[Half - 1].id);
    }
}
}
}   // namespace f4m_141cec9c0

// @f4 0x141cedd40
// BSTextureArray::MasterTextureDB::RemoveAt   bstexturearray.cpp:1030
namespace f4m_141cedd50 {
// src: PC_PDB_2019 0x141cedd50


template <class T>
class NiPointer {
public:
    T* pObject;
};
struct BSTSingletonSDMOpStaticBuffer {
};
template <class T, class Op>
class BSTSingletonSDM {
public:
    unsigned char pad_0000[8];
};
class NiTexture : public NiRefObject {
public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    void* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX;
};

namespace BSResource {
struct ID;
}

namespace BSTextureArray {

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;
};

class MasterTexture;
class PagerType {
public:
    uint32_t uiPageSize;
};

} // namespace BSTextureArray

namespace BSBTreeFile {

template <class EntryT, class KeyT, int PageSize>
struct PGFSEDL {
    typedef EntryT Entry;
    typedef KeyT Key;
    struct LeafNode { Entry EntryA[84]; };
};

template <class PagerT, class PageT, int MaxDepth>
class BPTree {
public:
    typedef typename PageT::Entry Entry;
    typedef typename PageT::Key Key;

    struct PagePtr { typename PageT::LeafNode* pLN; };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        uint32_t uiPosA[MaxDepth];
        uint32_t uiDepth;
    };

    bool CursorGoto(Cursor& cursor, const Key& key) const throw();
    bool CursorGetAt(const Cursor& cursor, Entry& entry) const throw();
    bool CursorRemoveAt(Cursor& cursor, Entry& entry) throw();

    PagerT* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;
};

} // namespace BSBTreeFile

namespace BSTextureArray {

class Texture : public NiTexture {
public:
    float* pfLODLevel;
    void* pLODLevelsBuffer;
    bool bDirty;
};

class MasterTexture : public Texture {
public:
    struct IDToVirtualEntry;
    struct VirtualToPhysicalEntry;
    struct PhysicalEntry;
    typedef BSBTreeFile::BPTree<PagerType,
        BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048>, 7> VirtualTree;

    VirtualTree::Cursor Cursor;
    Info CreationInfo;
    PagerType Pg;
    VirtualTree IDToVirtualTree;
    BSTArray<VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualPriorizedA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualAvailableA;
    PhysicalEntry* PhysicalEntryA;
    PhysicalEntry* pFree;
    PhysicalEntry* pLRU;
    MasterTexture* pNext;
    BSReadWriteLock Lock;
    uint32_t uiTotalEntry;
    uint32_t uiUsedSlices;
    bool bMappingPending;
};

class MasterTextureDB : public BSTSingletonSDM<MasterTextureDB, BSTSingletonSDMOpStaticBuffer> {
public:
    struct Entry {
        Info Key;
        MasterTexture* pValue;
    };

    typedef BSBTreeFile::BPTree<
        PagerType,
        BSBTreeFile::PGFSEDL<Entry, Info, 2048>,
        7> TreeType;

    void RemoveAt(const Info& arInfo, MasterTexture* apTexture);

    TreeType::Cursor Cursor;
    Entry LocalEntry;
    PagerType Pg;
    TreeType Tr;
    BSTArray<NiPointer<MasterTexture>, BSTArrayHeapAllocator> PermanentMasterA;
    BSTArray<MasterTexture*, BSTArrayHeapAllocator> PendingMappingsA;
    BSSpinLock Lock;
    uint32_t uiTotalTextures;
};

void MasterTextureDB::RemoveAt(const Info& arInfo, MasterTexture* apTexture) {
    BSAutoLock<BSSpinLock> autoLock(Lock);
    TreeType& tree = Tr;
    TreeType::Cursor& cursor = Cursor;
    if (!tree.CursorGoto(cursor, arInfo) || !tree.CursorGetAt(cursor, LocalEntry)) {
        return;
    }
    MasterTexture** link = &LocalEntry.pValue;
    MasterTexture* texture = *link;
    bool removed = false;
    while (texture && !removed) {
        if (texture == apTexture) {
            *link = texture->pNext;
            removed = true;
        } else {
            link = &texture->pNext;
        }
        texture = *link;
    }
    if (removed) {
        --uiTotalTextures;
        if (LocalEntry.pValue) {
            if (cursor.uiDepth == tree.uiDepth) {
                const uint32_t leafLevel = cursor.uiDepth - 1;
                const uint32_t position = cursor.uiPosA[leafLevel];
                const TreeType::PagePtr page = cursor.PageA[leafLevel].pPage;
                const Entry& source = LocalEntry;
                page.pLN->EntryA[position].Key = source.Key;
                page.pLN->EntryA[position].pValue = source.pValue;
            }
        } else {
            tree.CursorRemoveAt(cursor, LocalEntry);
        }
    }
}

} // namespace BSTextureArray
}   // namespace f4m_141cedd50

// @f4 0x141cedfd0
// BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,BSTextureArray::Info,2048>::Search   bstbtreefile.h:1770
namespace f4m_141cedfe0 {
// A 128-bit key stored as four 32-bit words, compared as two 64-bit halves.
struct Key_141cedfe0
{
    uint32_t data[4];

    uint64_t High() const { return ((uint64_t)data[1] << 32) | data[0]; }
    uint64_t Low() const { return ((uint64_t)data[3] << 32) | data[2]; }

    bool operator>(const Key_141cedfe0& other) const
    {
        if (High() < other.High())
            return false;
        if (High() != other.High())
            return true;
        return Low() > other.Low();
    }
    bool operator==(const Key_141cedfe0& other) const { return High() == other.High() && Low() == other.Low(); }
};

struct Entry_141cedfe0
{
    Key_141cedfe0 key;                       // 0x00
    void* value;                             // 0x10
};

// A small sorted map stored inline; the top bit of the count word is a flag.
struct SortedMap_141cedfe0
{
    Entry_141cedfe0 entries[85];             // 0x000
    char pad7f8[4];
    uint32_t count : 31;                     // 0x7fc
    uint32_t flag : 1;

    bool BSBTreeFile_PGFSEDL_Search(const Key_141cedfe0& key, uint32_t* index);
};

// Binary search: stores the lower-bound index and returns whether the key is present.
bool SortedMap_141cedfe0::BSBTreeFile_PGFSEDL_Search(const Key_141cedfe0& key, uint32_t* index)
{
    uint32_t size = count;
    uint32_t low = 0;
    uint32_t high = size;
    while (low < high)
    {
        uint32_t middle = (low + high) >> 1;
        if (key > entries[middle].key)
            low = middle + 1;
        else
            high = middle;
    }
    *index = high;
    return high < size && entries[high].key == key;
}
}   // namespace f4m_141cedfe0

// @f4 0x141cee730
// BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry,BSResource::ID,2048>::TryInsertAt   bstbtreefile.h:1837
namespace f4m_141cee740 {
extern "C" int (__cdecl* imp_memmove_s)(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_141cee740 {
    uint8_t unk00[0x7fc];
    uint32_t unk7fc;
};

struct Elem_141cee740 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

extern "C" bool BSBTreeFile_PGFSEDL_TryInsertAt(Cls_141cee740* self, const Elem_141cee740* src, uint32_t index)
{
    uint32_t ebx = self->unk7fc;
    ebx &= 0x7FFFFFFFU;
    if (ebx < 0x7e) {
        uint32_t eax = ebx - index;
        if (eax != 0) {
            uint32_t edx = eax << 4;
            uint64_t r8 = static_cast<uint64_t>(index) << 4;
            uint8_t* base = reinterpret_cast<uint8_t*>(self) + r8;
            imp_memmove_s(base + 0x10, edx, base, edx);
        }
        Elem_141cee740* dst = reinterpret_cast<Elem_141cee740*>(reinterpret_cast<uint8_t*>(self) + (static_cast<uint64_t>(index) << 4));
        if (dst != nullptr) {
            dst->a = src->a;
            dst->b = src->b;
            dst->c = src->c;
            dst->d = src->d;
        }
        self->unk7fc = (ebx + 1) | 0x80000000U;
        return true;
    }
    return false;
}
}   // namespace f4m_141cee740

// @f4 0x141cee910
// BSBTreeFile::PageBasics<BSResource::ID,2048>::TryOverflowLeft   bstbtreefile.h:470
namespace f4m_141cee920 {
struct ArchiveKey12 {
  unsigned file;
  unsigned extension;
  unsigned directory;
  ArchiveKey12(const ArchiveKey12 &k)
      : file(k.file), extension(k.extension), directory(k.directory) {}
  void copyFrom(const ArchiveKey12 &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveIndexPage100 {
  ArchiveKey12 keys[100];
  ArchiveIndexPage100 *children[101];
  unsigned char reserved[36];
  unsigned count;
  void construct(unsigned index, const ArchiveKey12 &key,
                 ArchiveIndexPage100 *child) {
    new (keys + index) ArchiveKey12(key);
    children[index + 1] = child;
  }
};
typedef ArchiveIndexPage100 TreePage;

extern void BSBTreeFile_PageBasics_MoveLeft(TreePage *, unsigned destination, unsigned source,
                          unsigned count);
extern void BSBTreeFile_PageBasics_MoveToNode_2(TreePage *, unsigned destination, const TreePage *,
                          unsigned source, unsigned count);

// Redistribute a full right page across its left sibling and the parent
// separator.
bool BSBTreeFile_PageBasics_TryOverflowLeft(TreePage *left, TreePage *right, const ArchiveKey12 &key,
                   TreePage *child, unsigned index, TreePage *parent,
                   unsigned parentChild) {
  const unsigned leftCount = left->count;
  bool fits = leftCount < 100;
  if (fits) {
    unsigned retained = (100 + leftCount) / 2;
    unsigned moved = 100 - retained;
    unsigned pivot = moved - 1;
    ArchiveKey12 &separator = (parent->keys + parentChild)[-1];
    left->keys[leftCount].copyFrom(separator);
    left->children[leftCount + 1] = right->children[0];
    if (pivot < index) {
      BSBTreeFile_PageBasics_MoveToNode_2(left, leftCount + 1, right, 0, pivot);
      separator.copyFrom(right->keys[pivot]);
      right->children[0] = right->children[pivot + 1];
      BSBTreeFile_PageBasics_MoveLeft(right, 0, moved, index - moved);
      right->construct(index - moved, key, child);
      BSBTreeFile_PageBasics_MoveLeft(right, (index - moved) + 1, index, 100 - index);
      right->count = retained + 1;
      left->count = leftCount + moved;
    } else if (pivot == index) {
      new ((parent->keys + parentChild) - 1) ArchiveKey12(key);
      right->children[0] = child;
      BSBTreeFile_PageBasics_MoveToNode_2(left, leftCount + 1, right, 0, pivot);
      BSBTreeFile_PageBasics_MoveLeft(right, 0, pivot, 100 - pivot);
      right->count = retained + 1;
      left->count = leftCount + moved;
    } else {
      separator.copyFrom(right->keys[pivot]);
      right->children[0] = right->children[pivot + 1];
      unsigned position = leftCount + 1;
      BSBTreeFile_PageBasics_MoveToNode_2(left, position, right, 0, index);
      position += index;
      left->construct(position, key, child);
      BSBTreeFile_PageBasics_MoveToNode_2(left, position + 1, right, index, pivot - index);
      BSBTreeFile_PageBasics_MoveLeft(right, 0, moved, retained);
      right->count = retained;
      left->count = leftCount + moved + 1;
    }
  }
  return fits;
}
}   // namespace f4m_141cee920

// @f4 0x141ceeec0
// BSBTreeFile::PageBasics<BSResource::ID,2048>::TryOverflowRight   bstbtreefile.h:551
namespace f4m_141ceeed0 {
extern int (*imp_memcpy_s)(void* dst, size_t dstSize, const void* src, size_t count);

namespace BSResource
{
struct FileID
{
    FileID(const FileID& arID) : uiFile(arID.uiFile), uiExt(arID.uiExt) {}

    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID
{
    unsigned int uiDir;

    ID(const ID& arKey) : FileID(arKey), uiDir(arKey.uiDir) {}
    ID& operator=(const ID& arKey)
    {
        imp_memcpy_s(this, sizeof(*this), &arKey, sizeof(arKey));
        return *this;
    }
};
}

namespace BSBTreeFile
{
template <class K, int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        K KeyA[100];
        unsigned __int64 uiPageIndexA[101];
    };

    // Page trailer: the entry count is the last dword of the page.
    static unsigned int& Count(InteriorNode* apNode)
    {
        return *(unsigned int*)((char*)apNode + PageSize - sizeof(unsigned int));
    }

    static void MoveRight(InteriorNode* apNode, unsigned int auiFrom, unsigned int auiTo, unsigned int auiCount);
    static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDestPos, InteriorNode* __restrict apSrc, unsigned int auiSourcePos, unsigned int auiCount);
    static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiEnd);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const K& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos);
};

// src: PC_PDB_2019 0x141ceeed0
template <>
bool PageBasics<BSResource::ID, 2048>::TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const BSResource::ID& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos)
{
    typedef BSResource::ID Key;
    const unsigned int uiMaxKeys = 100;
    unsigned int uiRightCount = Count(apRight);
    bool bRoom = uiRightCount < uiMaxKeys;
    if (bRoom)
    {
        unsigned int uiMiddle = (uiRightCount + uiMaxKeys) / 2;
        unsigned int uiShift = uiMaxKeys - uiMiddle;
        unsigned int uiKeep = uiMiddle + 1;
        MoveRight(apRight, 0, uiShift, uiRightCount);
        apRight->uiPageIndexA[uiShift] = apRight->uiPageIndexA[0];

        (apRight->KeyA + uiShift)[-1] = apParent->KeyA[auiParentPos];
        if (auiPos < uiKeep)
        {
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep];
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiMiddle];
            ShiftRight(apNode, auiPos, uiMiddle);
            new (apNode->KeyA + auiPos) Key(arKey);
            apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
        }
        else if (uiKeep == auiPos)
        {
            new (apParent->KeyA + auiParentPos) Key(arKey);
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = auiPageIndex;
        }
        else
        {
            unsigned int uiSlot = auiPos - uiKeep - 1;
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiKeep];
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep + 1];
            MoveToNode(apRight, 0, apNode, uiKeep + 1, uiSlot);
            new (apRight->KeyA + uiSlot) Key(arKey);
            apRight->uiPageIndexA[uiSlot + 1] = auiPageIndex;
            MoveToNode(apRight, uiSlot + 1, apNode, auiPos, uiMaxKeys - auiPos);
        }
        Count(apNode) = uiMiddle + 1;
        Count(apRight) = uiShift + uiRightCount;
    }
    return bRoom;
}
}
}   // namespace f4m_141ceeed0

// @f4 0x141cef120
// BSBTreeFile::PageBasics<BSTextureArray::Info,2048>::TryOverflowRight   bstbtreefile.h:551
namespace f4m_141cef130 {
struct TreeKey {
  unsigned file;
  unsigned extension;
  unsigned directory;
  unsigned entry;
  TreeKey(const TreeKey &key)
      : file(key.file), extension(key.extension), directory(key.directory), entry(key.entry) {}
  void copyFrom(const TreeKey &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveTreePage {
  TreeKey keys[84];
  ArchiveTreePage *children[85];
  unsigned char reserved[20];
  unsigned count;
};
typedef ArchiveTreePage TreePage;

extern void BSBTreeFile_PageBasics_MoveToNode(TreePage *, unsigned dest, const TreePage *,
                          unsigned first, unsigned count);
extern void BSBTreeFile_PageBasics_MoveRight(TreePage *, unsigned first, unsigned dest,
                          unsigned count);
extern void BSBTreeFile_PageBasics_ShiftRight(TreePage *, unsigned first, unsigned last);

extern "C" void *imp_memcpy_s;

bool BSBTreeFile_PageBasics_TryOverflowRight(TreePage * __restrict right, TreePage *page, const TreeKey &key,
                   TreePage *child, unsigned index, TreePage *parent,
                   unsigned parentChild) {
  const unsigned capacity = 84;
  unsigned oldCount = right->count;
  bool room = oldCount < capacity;
  if (room) {
    unsigned middle = (oldCount + capacity) / 2;
    unsigned transfer = capacity - middle;
    unsigned retained = middle + 1;
    BSBTreeFile_PageBasics_MoveRight(right, 0, transfer, oldCount);
    right->children[transfer] = right->children[0];
    (right->keys + transfer)[-1].copyFrom(parent->keys[parentChild]);
    if (index < retained) {
      BSBTreeFile_PageBasics_MoveToNode(right, 0, page, retained, transfer - 1);
      right->children[0] = page->children[retained];
      (parent->keys + parentChild)->copyFrom(page->keys[middle]);
      BSBTreeFile_PageBasics_ShiftRight(page, index, middle);
      new (page->keys + index) TreeKey(key);
      page->children[index + 1] = child;
    } else if (retained == index) {
      new (parent->keys + parentChild) TreeKey(key);
      BSBTreeFile_PageBasics_MoveToNode(right, 0, page, retained, transfer - 1);
      right->children[0] = child;
    } else {
      unsigned slot = index - retained - 1;
      (parent->keys + parentChild)->copyFrom(page->keys[retained]);
      right->children[0] = page->children[retained + 1];
      BSBTreeFile_PageBasics_MoveToNode(right, 0, page, retained + 1, slot);
      new (right->keys + slot) TreeKey(key);
      right->children[slot + 1] = child;
      BSBTreeFile_PageBasics_MoveToNode(right, slot + 1, page, index, capacity - index);
    }
    page->count = retained;
    right->count = oldCount + transfer;
  }
  return room;
}
}   // namespace f4m_141cef130

// @f4 0x141cef380
// BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,BSTextureArray::Info,2048>::TryRemoveAt   bstbtreefile.h:1990
namespace f4m_141cef390 {
bool BSBTreeFile_PGFSEDL_TryRemoveAt(uint8_t *a1,uint8_t *a2,uint32_t a3,uint32_t *a4)
{
    uint32_t v1;
    uint8_t *_Dst;
    uint32_t v2;
    struct { uint64_t v; } w_v3;

    if (a3 < (*(uint32_t *)(a1 + 0x7fc) & 0x7fffffff)) {
        v1 = (*(uint32_t *)(a1 + 0x7fc) & 0x7fffffff) - 1;
        w_v3.v = (uint64_t)a3;
        *(uint32_t *)a2 = *(uint32_t *)(a1 + w_v3.v * 0x18);
        _Dst = a1 + w_v3.v * 0x18;
        *(uint32_t *)(a2 + 4) = *(uint32_t *)(a1 + w_v3.v * 0x18 + 4);
        *(uint32_t *)(a2 + 8) = *(uint32_t *)(_Dst + 8);
        *(uint32_t *)(a2 + 0xc) = *(uint32_t *)(_Dst + 0xc);
        *(uint64_t *)(a2 + 0x10) = *(uint64_t *)(_Dst + 0x10);
        if (v1 - a3 != 0) {
            v2 = (v1 - a3) * 0x18;
            memmove_s(_Dst,(uint64_t)v2,_Dst + 0x18,(uint64_t)v2);
        }
        *(uint32_t *)(a1 + 0x7fc) = v1 | 0x80000000;
        *a4 = (uint32_t)(v1 < 0x2a);
        return true;
    }
    return false;
}
}   // namespace f4m_141cef390

// @f4 0x141cef5a0
// BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry,BSTextureArray::Info,2048>::Underflow   bstbtreefile.h:2015
namespace f4m_141cef5b0 {
struct LeafKey {
    unsigned words[4];
};

struct LeafRecord {
    LeafKey key;
    unsigned __int64 value;
};

struct LeafPage {
    enum { capacity = 84 };
    LeafRecord records[capacity];
    unsigned char reserved[28];
    unsigned countAndType;

    unsigned count() const { return countAndType & 0x7fffffff; }
    void setCount(unsigned n) { countAndType = 0x80000000u | n; }

    void copy(unsigned dest, const LeafPage* source, unsigned first, unsigned n) {
        if (n) {
            unsigned bytes = n * static_cast<unsigned>(sizeof(LeafRecord));
            memcpy_s(records + dest, bytes, source->records + first, bytes);
        }
    }

    void shift(unsigned dest, unsigned first, unsigned n) {
        if (n) {
            unsigned bytes = n * static_cast<unsigned>(sizeof(LeafRecord));
            memmove_s(records + dest, bytes, records + first, bytes);
        }
    }
};

enum ChangedSibling { Unchanged, Left, Right };

LeafPage* BSBTreeFile_PGFSEDL_Underflow(LeafPage* left, LeafPage* right, LeafPage* leaf,
                        LeafKey* separators, unsigned child, ChangedSibling& changed)
{
    const unsigned leftCount = left ? left->count() : 0;
    const unsigned rightCount = right ? right->count() : 0;
    const unsigned leafCount = leaf->count();
    LeafPage* released = 0;
    if (rightCount > LeafPage::capacity / 2) {
        separators[child] = right->records[0].key;
        leaf->copy(leafCount, right, 0, 1);
        const unsigned remaining = rightCount - 1;
        right->shift(0, 1, remaining);
        right->setCount(remaining);
        leaf->setCount(leafCount + 1);
        changed = Right;
    } else if (leftCount > LeafPage::capacity / 2) {
        const unsigned remaining = leftCount - 1;
        leaf->shift(1, 0, leafCount);
        leaf->copy(0, left, remaining, 1);
        left->setCount(remaining);
        leaf->setCount(leafCount + 1);
        separators[child - 1] = left->records[remaining - 1].key;
        changed = Left;
    } else if (rightCount) {
        leaf->copy(leafCount, right, 0, rightCount);
        leaf->setCount(leafCount + rightCount);
        released = right;
    } else if (leftCount) {
        left->copy(leftCount, leaf, 0, leafCount);
        left->setCount(leftCount + leafCount);
        changed = Left;
        released = leaf;
    }
    return released;
}
}   // namespace f4m_141cef5b0

// @f4 0x141cef9f0
// BSBTreeFile::PageBasics<BSResource::ID,2048>::Underflow   bstbtreefile.h:643
namespace f4m_141cefa00 {
struct TreeKey {
    unsigned file;
    unsigned extension;
    unsigned directory;
    void copyFrom(const TreeKey& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct SlotTable141cee430 {
    TreeKey keys[100];
    SlotTable141cee430* children[101];
    unsigned char reserved[36];
    unsigned count;
    void Remove(unsigned first, unsigned last);
};
typedef SlotTable141cee430 TreePage;

extern void BSBTreeFile_PageBasics_ShiftRight_2(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_MoveToNode_2(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* BSBTreeFile_PageBasics_Underflow(TreePage* left, TreePage* right, TreePage* page, unsigned child,
                        TreePage* parent, unsigned parentChild, ChangedSibling& changed)
{
    unsigned leftCount = left ? left->count : 0;
    unsigned rightCount = right ? right->count : 0;
    unsigned count = page->count;
    unsigned index = child - 1;
    TreePage* retired = 0;
    if (rightCount > 50) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(TreeKey));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(page->keys + index, keyBytes, page->keys + index + 1, keyBytes);
            memmove_s(page->children + index + 1, childBytes, page->children + index + 2, childBytes);
        }
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        parent->keys[parentChild].copyFrom(right->keys[0]);
        right->children[0] = right->children[1];
        right->Remove(0, last);
        right->count = last;
        changed = RightSibling;
    } else if (leftCount > 50) {
        unsigned last = leftCount - 1;
        unsigned separator = parentChild - 1;
        BSBTreeFile_PageBasics_ShiftRight_2(page, 0, index);
        page->children[1] = page->children[0];
        page->keys[0].copyFrom(parent->keys[separator]);
        page->children[0] = left->children[leftCount];
        parent->keys[separator].copyFrom(left->keys[last]);
        left->count = last;
        changed = LeftSibling;
    } else if (rightCount) {
        page->Remove(index, count - 1);
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        BSBTreeFile_PageBasics_MoveToNode_2(page, count, right, 0, rightCount);
        page->count = count + rightCount;
        retired = right;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        left->keys[leftCount].copyFrom((parent->keys + parentChild)[-1]);
        left->children[dest] = page->children[0];
        BSBTreeFile_PageBasics_MoveToNode_2(left, dest, page, 0, index);
        BSBTreeFile_PageBasics_MoveToNode_2(left, dest + index, page, child, count - child);
        left->count = leftCount + count;
        changed = LeftSibling;
        retired = page;
    }
    return retired;
}
}   // namespace f4m_141cefa00

// @f4 0x141cefd10
// BSBTreeFile::PageBasics<BSTextureArray::Info,2048>::Underflow   bstbtreefile.h:643
namespace f4m_141cefd20 {
struct ArchiveKey16 {
    unsigned file;
    unsigned extension;
    unsigned directory;
    unsigned entry;
    void copyFrom(const ArchiveKey16& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct ArchiveIndexPage84 {
    ArchiveKey16 keys[84];
    ArchiveIndexPage84* children[85];
    unsigned char reserved[20];
    unsigned count;
};
typedef ArchiveIndexPage84 TreePage;

extern void BSBTreeFile_PageBasics_ShiftLeft(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_ShiftRight(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_MoveToNode(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* BSBTreeFile_PageBasics_Underflow_2(TreePage* left, TreePage* right, TreePage* page, unsigned child,
                        TreePage* parent, unsigned parentChild, ChangedSibling& changed)
{
    unsigned leftCount = left ? left->count : 0;
    unsigned rightCount = right ? right->count : 0;
    unsigned count = page->count;
    unsigned index = child - 1;
    TreePage* retired = 0;
    if (rightCount > 42) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(ArchiveKey16));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(page->keys + index, keyBytes, page->keys + index + 1, keyBytes);
            memmove_s(page->children + index + 1, childBytes, page->children + index + 2, childBytes);
        }
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        parent->keys[parentChild].copyFrom(right->keys[0]);
        right->children[0] = right->children[1];
        BSBTreeFile_PageBasics_ShiftLeft(right, 0, last);
        right->count = last;
        changed = RightSibling;
    } else if (leftCount > 42) {
        unsigned last = leftCount - 1;
        unsigned separator = parentChild - 1;
        BSBTreeFile_PageBasics_ShiftRight(page, 0, index);
        page->children[1] = page->children[0];
        page->keys[0].copyFrom(parent->keys[separator]);
        page->children[0] = left->children[leftCount];
        parent->keys[separator].copyFrom(left->keys[last]);
        left->count = last;
        changed = LeftSibling;
    } else if (rightCount) {
        BSBTreeFile_PageBasics_ShiftLeft(page, index, count - 1);
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        BSBTreeFile_PageBasics_MoveToNode(page, count, right, 0, rightCount);
        page->count = count + rightCount;
        retired = right;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        left->keys[leftCount].copyFrom((parent->keys + parentChild)[-1]);
        left->children[dest] = page->children[0];
        BSBTreeFile_PageBasics_MoveToNode(left, dest, page, 0, index);
        BSBTreeFile_PageBasics_MoveToNode(left, dest + index, page, child, count - child);
        left->count = leftCount + count;
        changed = LeftSibling;
        retired = page;
    }
    return retired;
}
}   // namespace f4m_141cefd20
