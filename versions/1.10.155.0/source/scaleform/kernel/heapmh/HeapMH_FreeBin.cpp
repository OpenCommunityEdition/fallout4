#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <errno.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <cstring>

// @f4 0x14241cc70
// Scaleform::HeapMH::ListBinMH::ListBinMH   heapmh_freebin.cpp:26
namespace f4m_14241cc80 {
void memset_f(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* HeapMH_ListBinMH_ctor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = 0;
    memset_f((arg0 + 0x8), 0, 0x200);
    return arg0;
}
}   // namespace f4m_14241cc80

// @f4 0x14241cce0
// Scaleform::HeapMH::ListBinMH::GetAlignedPtr   heapmh_freebin.cpp:80
namespace f4m_14241ccf0 {
// src: reasoned - rounds up using the supplied alignment mask.
unsigned __int64 RoundUpByMask(unsigned __int64 value, unsigned __int64 mask)
{
    return (value + mask) & ~mask;
}
}   // namespace f4m_14241ccf0

// @f4 0x14241ccf0
// Scaleform::HeapMH::BinNodeMH::GetNext   heapmh_freebin.h:93
namespace f4m_14241cd00 {
struct Record_14241cd00
{
    unsigned __int64 field00;
    unsigned __int64 taggedValue;
};

// src: reasoned - removes the low four tag bits from the stored value.
unsigned __int64 GetValueWithoutLowTags(const Record_14241cd00* record)
{
    return record->taggedValue & ~15ULL;
}
}   // namespace f4m_14241cd00

// @f4 0x14241cd00
// Scaleform::HeapMH::BinNodeMH::GetPrev   heapmh_freebin.h:92
namespace f4m_14241cd10 {
// Returns the stored pointer with its low tag bits cleared, i.e. rounded down
// to a 16-byte boundary.
void* HeapMH_BinNodeMH_GetPrev(void* const* p)
{
    return (void*)((uintptr_t)*p & ~(uintptr_t)0xF);
}
}   // namespace f4m_14241cd10

// @f4 0x14241cd10
// Scaleform::HeapMH::BinNodeMH::GetPrevBlocks   heapmh_freebin.h:55
namespace f4m_14241cd20 {
struct Source
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint32_t unknown008;
    uint8_t unknown00c[4];
};

uint64_t HeapMH_BinNodeMH_GetPrevBlocks(Source* source)
{
    uint64_t high = source[-1].unknown008 & 0xf;
    uint64_t low = source[-1].unknown000 & 0xf;
    return (high << 4) | low;
}
}   // namespace f4m_14241cd20

// @f4 0x14241cd30
// Scaleform::HeapMH::BinNodeMH::GetPrevBytes   heapmh_freebin.h:61
namespace f4m_14241cd40 {
uint64_t HeapMH_BinNodeMH_GetPrevBytes(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 - 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 - 0x10);
    return (((static_cast<uint64_t>((value1 & 15)) << 4) | static_cast<uint64_t>((value2 & 15))) << 4);
}
}   // namespace f4m_14241cd40

// @f4 0x14241cd50
// Scaleform::HeapMH::ListBinMH::Merge   heapmh_freebin.cpp:205
namespace f4m_14241cd60 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp, ListBinMH::Merge (SF_64BIT_POINTERS)
// src: PC_PDB_2019 0x14241cd60
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

namespace Scaleform {

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
{
    return (a < b) ? a : b;
}
}

namespace HeapMH {

struct PageMH
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
    };
    void* pPrev;
    void* pNext;
    void* pHeap;
    UByte* Start;
};

struct BinNodeMH
{
    enum { MinBlocks = 2 };
    UPInt   Prev;
    UPInt   Next;
    PageMH* Page;

    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }

    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }

    UPInt GetPrevBlocks() const
    {
        const UPInt* tail  = ((const UPInt*)this) - 2;
        return (tail[0] & 0xF) | ((tail[1] & 0xF) << 4);
    }

    UPInt GetPrevBytes() const
    {
        return GetPrevBlocks() << PageMH::UnitShift;
    }

    void SetBlocks(UPInt blocks)
    {
        UPInt bytes = blocks << PageMH::UnitShift;
        UPInt* tail  = ((UPInt*)this) + bytes / sizeof(UPInt) - 2;
        tail[0] = Prev = (Prev & ~UPInt(0xF)) | (blocks & 0xF);
        tail[1] = Next = (Next & ~UPInt(0xF)) | (blocks >> 4);
    }

    void SetPage(PageMH* page)
    {
        if (GetBlocks() > MinBlocks)
            Page = page;
    }

    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }

    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};

struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };

    void        Pull(UByte* node);
    void        Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page);

private:
    void        pushNode(UPInt idx, BinNodeMH* node);
    BinNodeMH*  getPrevAdjacent(UByte* node) const;
    BinNodeMH*  getNextAdjacent(UByte* node) const;

    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};

inline void ListBinMH::pushNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (root)
    {
        node->SetPrev(root);
        node->SetNext(root->GetNext());
        root->GetNext()->SetPrev(node);
        root->SetNext(node);
    }
    else
    {
        node->SetPrev(node);
        node->SetNext(node);
    }
    Roots[idx] = node;
    Mask |= UPInt(1) << idx;
}

inline BinNodeMH* ListBinMH::getPrevAdjacent(UByte* node) const
{
    return (BinNodeMH*)(node - ((BinNodeMH*)node)->GetPrevBytes());
}

inline BinNodeMH* ListBinMH::getNextAdjacent(UByte* node) const
{
    return (BinNodeMH*)(node + ((BinNodeMH*)node)->GetBytes());
}

void ListBinMH::Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page)
{
    BinNodeMH* mergeNode = (BinNodeMH*)node;
    UPInt      mergeSize = bytes >> PageMH::UnitShift;

    mergeNode->SetBlocks(mergeSize);
    if (left)
    {
        mergeNode  = getPrevAdjacent(node);
        mergeSize += mergeNode->GetBlocks();
        Pull((UByte*)mergeNode);
    }
    if (right)
    {
        BinNodeMH* nextAdjacent = getNextAdjacent(node);
        mergeSize += nextAdjacent->GetBlocks();
        Pull((UByte*)nextAdjacent);
    }
    mergeNode->SetBlocks(mergeSize);
    mergeNode->SetPage(page);
    pushNode(Alg::Min<UPInt>(mergeSize-1, BinSize-1), mergeNode);
}

}}
}   // namespace f4m_14241cd60

// @f4 0x14241cf30
// Scaleform::HeapMH::ListBinMH::Pull   heapmh_freebin.cpp:171
namespace f4m_14241cf40 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on pullNode (kernel/heapmh/heapmh_freebin.cpp:58).
// src: PC_PDB_2019 0x14241cf40
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        Pull(UByte* node);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace HeapMH {
__forceinline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
void ListBinMH::Pull(UByte* node)
{
    BinNodeMH* tn = (BinNodeMH*)node;
    UPInt blocks = tn->GetBlocks();
    pullNode(Alg::Min<UPInt>(blocks-1, BinSize-1), tn);
}
}}
}   // namespace f4m_14241cf40

// @f4 0x14241d000
// Scaleform::HeapMH::ListBinMH::PullBest   heapmh_freebin.cpp:131
namespace f4m_14241d010 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241d010
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
        BitSetBytes = PageSize/UnitSize/4,
        MaxBytes    = 512
    };
};
}}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    BinNodeMH*  PullBest(UPInt blocks, UPInt alignMask);
    static UByte* GetAlignedPtr(UByte* start, UPInt alignMask);
    static bool   AlignmentIsOK(const BinNodeMH* node, UPInt blocks, UPInt alignMask);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    BinNodeMH*  findAligned(BinNodeMH* root, UPInt blocks, UPInt alignMask);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
inline UByte LowerBit(UPInt val);
}}
namespace Scaleform { namespace HeapMH {
inline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
// @f4-second-body 0x14241ccf0
UByte* ListBinMH::GetAlignedPtr(UByte* start, UPInt alignMask)
{
    UPInt aligned = (UPInt(start) + alignMask) & ~alignMask;
    return (UByte*)aligned;
}
bool ListBinMH::AlignmentIsOK(const BinNodeMH* node, UPInt blocks, UPInt alignMask)
{
    UPInt  bytes   = blocks << PageMH::UnitShift;
    UPInt  aligned = UPInt(GetAlignedPtr((UByte*)node, alignMask));
    return aligned + bytes <= UPInt(node) + node->GetBytes();
}
// @f4-second-body 0x14241d390
BinNodeMH* ListBinMH::findAligned(BinNodeMH* root, UPInt blocks, UPInt alignMask)
{
    BinNodeMH* node = root;
    if (node) do
    {
        if (AlignmentIsOK(node, blocks, alignMask))
        {
            return node;
        }
        node = node->GetNext();
    }
    while(node != root);
    return 0;
}
BinNodeMH* ListBinMH::PullBest(UPInt blocks, UPInt alignMask)
{
    UPInt idx = Alg::Min<UPInt>(blocks-1, BinSize-1);
    BinNodeMH* best = 0;
    UPInt bits = Mask >> idx;
    if (bits)
    {
        UPInt i = idx + Alg::LowerBit(bits);
        do
        {
            best = findAligned(Roots[i], blocks, alignMask);
            if (best)
            {
                pullNode(i, best);
                break;
            }
        }
        while(++i < BinSize);
    }
    return best;
}
}}
}   // namespace f4m_14241d010

// @f4 0x14241d170
// Scaleform::HeapMH::ListBinMH::PullBest   heapmh_freebin.cpp:112
namespace f4m_14241d180 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on pullNode (kernel/heapmh/heapmh_freebin.cpp:58).
// src: PC_PDB_2019 0x14241d180
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    BinNodeMH*  PullBest(UPInt blocks);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
inline UByte LowerBit(UPInt val);
}}
namespace Scaleform { namespace HeapMH {
__forceinline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
BinNodeMH* ListBinMH::PullBest(UPInt blocks)
{
    UPInt idx = Alg::Min<UPInt>(blocks-1, BinSize-1);
    BinNodeMH* best = 0;
    UPInt bits = Mask >> idx;
    if (bits)
    {
        UPInt i = idx + Alg::LowerBit(bits);
        best = Roots[i];
        pullNode(i, best);
    }
    return best;
}
}}
}   // namespace f4m_14241d180

// @f4 0x14241d270
// Scaleform::HeapMH::ListBinMH::Push   heapmh_freebin.cpp:162
namespace f4m_14241d280 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241d280
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        Push(UByte* node);
private:
    void        pushNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace HeapMH {
inline void ListBinMH::pushNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (root)
    {
        node->SetPrev(root);
        node->SetNext(root->GetNext());
        root->GetNext()->SetPrev(node);
        root->SetNext(node);
    }
    else
    {
        node->SetPrev(node);
        node->SetNext(node);
    }
    Roots[idx] = node;
    Mask |= UPInt(1) << idx;
}
void ListBinMH::Push(UByte* node)
{
    BinNodeMH* tn = (BinNodeMH*)node;
    UPInt blocks = tn->GetBlocks();
    pushNode(Alg::Min<UPInt>(blocks-1, BinSize-1), tn);
}
}}
}   // namespace f4m_14241d280

// @f4 0x14241d300
// Scaleform::HeapMH::ListBinMH::Reset   heapmh_freebin.cpp:31
namespace f4m_14241d310 {
struct Table_14241d310
{
    void HeapMH_ListBinMH_Reset();

    uint64_t header;            // 0x00
    char data[0x200];           // 0x08
};

void Table_14241d310::HeapMH_ListBinMH_Reset()
{
    header = 0;
    memset(data, 0, sizeof(data));
}
}   // namespace f4m_14241d310

// @f4 0x14241d320
// Scaleform::HeapMH::BinNodeMH::SetBlocks   heapmh_freebin.h:66
namespace f4m_14241d330 {
// src: PC_PDB_2019 0x14241d330 void Scaleform::HeapMH::BinNodeMH::SetBlocks(unsigned __int64 blocks)
// (Scaleform/Kernel/HeapMH/HeapMH_FreeBin.cpp). Layout from the PDB.

namespace Scaleform {
namespace HeapMH {

class PageMH;

// src: PC_PDB_2019 Scaleform::HeapMH::BinNodeMH (24 bytes). The low 4 bits of Prev and Next hold the block count;
// the game loads Prev and then updates it in memory, which a volatile Prev reproduces.
struct BinNodeMH
{
    void SetBlocks(unsigned __int64 blocks);

    volatile unsigned __int64 Prev;
    unsigned __int64 Next;
    PageMH* Page;
};

void BinNodeMH::SetBlocks(unsigned __int64 blocks)
{
    uint8_t* self = (uint8_t*)this;
    Prev ^= (Prev ^ blocks) & 0xf;
    *(unsigned __int64*)((self + ((0xfffffffffffffffull & blocks) + (0xfffffffffffffffull & blocks)) * 8) - 0x10) = Prev;
    unsigned __int64 next = Next;
    Next = (next & 0xfffffffffffffff0ull) | (blocks >> 4);
    *(unsigned __int64*)((self + ((0xfffffffffffffffull & blocks) + (0xfffffffffffffffull & blocks)) * 8) - 0x8) = (next & 0xfffffffffffffff0ull) | (blocks >> 4);
}

} // namespace HeapMH
} // namespace Scaleform
}   // namespace f4m_14241d330

// @f4 0x14241d360
// Scaleform::HeapMH::BinNodeMH::SetNext   heapmh_freebin.h:96
namespace f4m_14241d370 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};



void HeapMH_BinNodeMH_SetNext(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = apThis->u8 & 0xf;
	apThis->u8 = apThis->u8 | auiArg1;
}
}   // namespace f4m_14241d370

// @f4 0x14241d370
// Scaleform::HeapMH::BinNodeMH::SetPrev   heapmh_freebin.h:95
namespace f4m_14241d380 {
// Keep the low four bits of the word and merge in the supplied bits.
void HeapMH_BinNodeMH_SetPrev(uint64_t* word, uint64_t bits)
{
    *word = (*word & 0xF) | bits;
}
}   // namespace f4m_14241d380

// @f4 0x14241d380
// Scaleform::HeapMH::ListBinMH::findAligned   heapmh_freebin.cpp:95
namespace f4m_14241d390 {
// src: PC_PDB_2019 0x14241d390
namespace Scaleform { namespace HeapMH {

struct BinNodeMH
{
    unsigned __int64 GetBlocks() const { return (Prev & 0xF) | ((Next & 0xF) << 4); }
    unsigned __int64 GetBytes() const { return GetBlocks() << 4; }
    BinNodeMH* GetNext() const { return (BinNodeMH*)(Next & ~(unsigned __int64)0xF); }
    unsigned __int64 Prev;
    unsigned __int64 Next;
    unsigned __int64 Unused;
};

struct ListBinMH
{
private:
    BinNodeMH* findAligned(BinNodeMH* root, unsigned __int64 blocks, unsigned __int64 alignMask);
    char data[0x208];
};

BinNodeMH* ListBinMH::findAligned(BinNodeMH* root, unsigned __int64 blocks, unsigned __int64 alignMask)
{
    BinNodeMH* node = root;
    if (node)
    {
        do
        {
            unsigned char* end = (unsigned char*)node + node->GetBytes();
            unsigned char* aligned = (unsigned char*)(((unsigned __int64)node + alignMask) & ~alignMask);
            if (aligned + (blocks << 4) <= end)
                return node;
            node = node->GetNext();
        } while (node != root);
    }
    return 0;
}

} }
}   // namespace f4m_14241d390
