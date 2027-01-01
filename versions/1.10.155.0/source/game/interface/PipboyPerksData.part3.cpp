#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "BSTEventSource.h"
#include <windows.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c33380
// PipboyPerksData::GetPerkRankInfo   pipboyperksdata.cpp:171
namespace f4m_140c33390 {
class BGSPerk;

class Actor
{
public:
    unsigned char Actor_GetPerkRank(const BGSPerk* apPerk);
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* pPlayer;

struct PerkData
{
    bool bTrait;
    signed char cLevel;
    unsigned char cNumRanks;
    bool bPlayable;
    bool bHidden;
};

class BGSPerk
{
public:
    uint8_t pad0[0x58];
    PerkData Data;
    uint8_t pad5d[0x80 - 0x5d];
    BGSPerk* pNextPerk;
};

struct PerkIter
{
    const BGSPerk* p;
    PerkIter(const BGSPerk* a) : p(a ? a->pNextPerk : 0) {}
};

class PipboyPerksData
{
public:
    static void GetPerkRankInfo(const BGSPerk* apPerk, const BGSPerk*& arLowestPerkInChain, unsigned int& aruiHighestEquippedRank, unsigned int& aruiRankCount);
};

// src: PC_PDB_2019 0x140c33390
void PipboyPerksData::GetPerkRankInfo(const BGSPerk* apPerk, const BGSPerk*& arLowestPerkInChain, unsigned int& aruiHighestEquippedRank, unsigned int& aruiRankCount)
{
    PerkIter it(apPerk);
    const BGSPerk* pPerk = it.p;
    while (pPerk)
    {
        if (pPerk->Data.cLevel <= apPerk->Data.cLevel)
        {
            arLowestPerkInChain = pPerk;
            aruiHighestEquippedRank = aruiRankCount;
            const BGSPerk* pStart = pPerk;
            do
            {
                ++aruiRankCount;
                if (pPlayer->Actor_GetPerkRank(pPerk))
                    aruiHighestEquippedRank = aruiRankCount;
                pPerk = pPerk->pNextPerk;
            } while (pPerk != pStart);
            return;
        }
        pPerk = pPerk->pNextPerk;
    }
    arLowestPerkInChain = apPerk;
    aruiHighestEquippedRank = pPlayer->Actor_GetPerkRank(apPerk);
    aruiRankCount = apPerk->Data.cNumRanks;
}
}   // namespace f4m_140c33390

// @f4 0x140c336c0
// PipboyPerksData::ProcessEvent   pipboyperksdata.cpp:220
namespace f4m_140c336d0 {
extern unsigned char pPlayer[];
extern unsigned char hPlayer[];
int PipboyArray_GetSize(__int64);
void PipboyDataGroup_LockDataGroup(__int64);
void PipboyDataGroup_UnlockDataGroup(__int64);
void PipboyPerksData_UpdatePerkChainRank(__int64, __int64, int);
unsigned char Actor_GetPerkRank(__int64, __int64);

int PipboyPerksData_ProcessEvent(__int64 a0, __int64 a1)
{
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned char v1037;
    unsigned int v1046;
    __int64 v1047;
    unsigned int v1052;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned int v1070;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    unsigned char v1086;
    
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    unsigned int v1100;
    __int64 v1101;
    __int64 v1115;
    unsigned int v1132;
    v1009 = (unsigned int)((int)(*(int*)hPlayer));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)((__int64)(a0));
    __int64 v1096;
    if ((int)*(int*)((char*)((__int64)(a1)) + 4) == (int)(v1009)) {
        v1012 = (__int64)((__int64)(a0) + (__int64)(-152));
        PipboyDataGroup_LockDataGroup((__int64)(v1012));
        v1026 = (__int64)(*(__int64*)((char*)(v1010) + 8));
        v1027 = (unsigned int)((unsigned int)0);
        v1028 = (unsigned int)((unsigned int)(v1027));
        auto t1 = v1026 != (__int64)0 ? *(__int64*)((char*)(v1026) + 128) : v1027;
        v1029 = (__int64)(t1);
        if (v1029 != (__int64)0) {
            v1030 = (unsigned int)(*(unsigned char*)((char*)(v1026) + 89));
            do {
                if ((signed char)*(unsigned char*)((char*)(v1029) + 89) <= (signed char)((unsigned char)(v1030))) goto L140c3378d;
                v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            } while (v1029 != (__int64)0);
        }
        v1031 = (__int64)((__int64)(*(__int64*)pPlayer));
        v1032 = (__int64)(v1026);
        v1037 = (unsigned char)Actor_GetPerkRank((__int64)(v1031), (__int64)(v1032));
        v1046 = (unsigned int)(v1037);
        L140c33758:;
        v1047 = (__int64)(*(__int64*)((char*)(v1011) + 8));
        v1052 = (int)PipboyArray_GetSize((__int64)(v1047));
        if (v1052 == (unsigned int)0) goto L140c337e9;
        do {
            v1063 = (__int64)(*(__int64*)((char*)(v1011) + 16));
            v1064 = (unsigned int)((unsigned int)(v1027));
            if ((__int64)*(__int64*)((char*)(v1063) + (v1064)*8) == v1026) goto L140c337cb;
            v1065 = (__int64)(*(__int64*)((char*)(v1011) + 8));
            v1027 = (unsigned int)((unsigned int)(v1027) + (unsigned int)1);
            v1070 = (int)PipboyArray_GetSize((__int64)(v1065));
        } while ((unsigned int)(v1027) < v1070);
        goto L140c337e9;
        L140c3378d:;
        v1026 = (__int64)(v1029);
        v1046 = (unsigned int)((unsigned int)(v1027));
        v1079 = (__int64)(v1029);
        do {
            v1080 = (__int64)((__int64)(*(__int64*)pPlayer));
            v1081 = (__int64)(v1029);
            v1028 = (unsigned int)(v1028 + (unsigned int)1);
            v1086 = (unsigned char)Actor_GetPerkRank((__int64)(v1080), (__int64)(v1081));
            v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            v1046 = (unsigned int)((v1086 != (unsigned char)0) ? v1028 : v1046);
        } while (v1029 != v1079);
        goto L140c33758;
        L140c337cb:;
        v1096 = (__int64)(*(__int64*)((char*)(v1011) + 8));
        v1097 = (unsigned int)((unsigned int)(v1027));
        v1098 = (__int64)(v1011 + (__int64)(-152));
        v1099 = (__int64)(*(__int64*)((char*)(v1096) + 24));
        v1100 = (unsigned int)(v1046);
        v1101 = (__int64)(*(__int64*)((char*)(v1099) + (v1097)*8));
        PipboyPerksData_UpdatePerkChainRank((__int64)(v1098), (__int64)(v1101), (int)((int)(v1100)));
        L140c337e9:;
        v1115 = (__int64)(v1011 + (__int64)(-152));
        PipboyDataGroup_UnlockDataGroup((__int64)(v1115));
    }
    v1132 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1132));
}
}   // namespace f4m_140c336d0

// @f4 0x140c33810
// PipboyPerksData::UpdatePerkChainRank   pipboyperksdata.cpp:160
namespace f4m_140c33820 {
class BSFixedString
{
public:
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern BSFixedString PipboyPerksData_PerkChainRankKeySC;

namespace BSCRC32
{
void GenerateCRC(unsigned int& arCRC, unsigned __int64 aData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void NotifyChanged();

    uint64_t unk08;
    uint64_t unk10;
    uint32_t uiValue;
    uint32_t unk1c;
};

struct PipboyMemberEntry
{
    BSFixedString key;
    PipboyValue* value;
    PipboyMemberEntry* next;
};

struct PipboyMemberMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[8];
    PipboyMemberEntry* sentinel;
    uint8_t unk18[8];
    PipboyMemberEntry* entries;

    __forceinline PipboyMemberEntry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arKey.data), 0);
        if (entries)
        {
            PipboyMemberEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                PipboyMemberEntry* result = 0;
                do
                {
                    if (entry->key == arKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
                return result;
            }
        }
        return 0;
    }
};

class PipboyObject : public PipboyValue
{
public:
    PipboyMemberMap MemberMap;
};

class PipboyPerksData
{
private:
    void UpdatePerkChainRank(PipboyObject& arPerkChain, unsigned int auiNewRank);
};

// src: PC_PDB_2019 0x140c33820
void PipboyPerksData::UpdatePerkChainRank(PipboyObject& arPerkChain, unsigned int auiNewRank)
{
    PipboyValue* found = 0;
    PipboyMemberEntry* entry = arPerkChain.MemberMap.FindEntry(PipboyPerksData_PerkChainRankKeySC);
    if (entry)
    {
        found = entry->value;
    }

    if (found->uiValue != auiNewRank)
    {
        found->uiValue = auiNewRank;
        found->NotifyChanged();
    }
}
}   // namespace f4m_140c33820

// @f4 0x140c340f0
// TESDataHandler::ForEachFormOfType<<lambda_81c2fc9af28dc6a57c63b5cd0f1ac136> >   tesdatahandler.h:413
namespace f4m_140c34100 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_81c2fc9a_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_81c2fc9a_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c34100

// @f4 0x140c34160
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const   bstbtree.h:531
namespace f4m_140c34170 {
class BGSPerk;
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

typedef BSTBTreePolicy<BGSPerk const *, BGSPerk const *,
                       BSTScrapSet<BGSPerk const *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BGSPerkScrapTree;

template <>
class BSTBTreePolicy<BGSPerk const *, BGSPerk const *,
                     BSTScrapSet<BGSPerk const *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BGSPerk const *Key;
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

// src: PDB, BSTBTreePolicy::InsertEntry for the BGSPerk const * scrap set.
template <>
bool BGSPerkScrapTree::InsertEntry(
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
}   // namespace f4m_140c34170

// @f4 0x142a91d70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a91d80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a91d80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a91d80

// @f4 0x142a91df0
// `dynamic initializer for 'PipboyPerksData::PerkChainClipKeySC''   pipboyperksdata.cpp:40
namespace f4m_142a91e00 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainClipKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkChainClipKeySC();

// src: The initializer's string literal supplies the name.
void InitializeClipFixedString()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainClipKeySC, "Clip");
    atexit_f(destroy_PerkChainClipKeySC);
}
}   // namespace f4m_142a91e00

// @f4 0x142a91e20
// `dynamic initializer for 'PipboyPerksData::PerkChainListVisibilityKeySC''   pipboyperksdata.cpp:43
namespace f4m_142a91e30 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainListVisibilityKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkChainListVisibilityKeySC();

// src: The initializer's string literal supplies the name.
void InitializeListVisibleFixedString()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainListVisibilityKeySC, "ListVisible");
    atexit_f(destroy_PerkChainListVisibilityKeySC);
}
}   // namespace f4m_142a91e30

// @f4 0x142a91e50
// `dynamic initializer for 'PipboyPerksData::PerkChainMaxRankKeySC''   pipboyperksdata.cpp:39
namespace f4m_142a91e60 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainMaxRankKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkChainMaxRankKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxRankFixedString()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainMaxRankKeySC, "MaxRank");
    atexit_f(destroy_PerkChainMaxRankKeySC);
}
}   // namespace f4m_142a91e60

// @f4 0x142a91e80
// `dynamic initializer for 'PipboyPerksData::PerkChainNameKeySC''   pipboyperksdata.cpp:37
namespace f4m_142a91e90 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainNameKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PerkChainNameKeySC();
extern int atexit_f(void (*cleanup)());

void init_PerkChainNameKeySC()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainNameKeySC, "Name");
    atexit_f(destroy_PerkChainNameKeySC);
}
}   // namespace f4m_142a91e90

// @f4 0x142a91eb0
// `dynamic initializer for 'PipboyPerksData::PerkChainPerksKeySC''   pipboyperksdata.cpp:42
namespace f4m_142a91ec0 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainPerksKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PerkChainPerksKeySC();
extern int atexit_f(void (*cleanup)());

void init_PerkChainPerksKeySC()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainPerksKeySC, "Perks");
    atexit_f(destroy_PerkChainPerksKeySC);
}
}   // namespace f4m_142a91ec0

// @f4 0x142a91ee0
// `dynamic initializer for 'PipboyPerksData::PerkChainRankKeySC''   pipboyperksdata.cpp:38
namespace f4m_142a91ef0 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainRankKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkChainRankKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRankFixedString()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainRankKeySC, "Rank");
    atexit_f(destroy_PerkChainRankKeySC);
}
}   // namespace f4m_142a91ef0

// @f4 0x142a91f10
// `dynamic initializer for 'PipboyPerksData::PerkChainSWFFileKeySC''   pipboyperksdata.cpp:41
namespace f4m_142a91f20 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainSWFFileKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PerkChainSWFFileKeySC();
extern int atexit_f(void (*cleanup)());

void init_PerkChainSWFFileKeySC()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainSWFFileKeySC, "SWFFile");
    atexit_f(destroy_PerkChainSWFFileKeySC);
}
}   // namespace f4m_142a91f20

// @f4 0x142a91f40
// `dynamic initializer for 'PipboyPerksData::PerkDescriptionKeySC''   pipboyperksdata.cpp:44
namespace f4m_142a91f50 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkDescriptionKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PerkDescriptionKeySC();
extern int atexit_f(void (*cleanup)());

void init_PerkDescriptionKeySC()
{
    BSFixedString_ctor(&PipboyPerksData_PerkDescriptionKeySC, "Description");
    atexit_f(destroy_PerkDescriptionKeySC);
}
}   // namespace f4m_142a91f50

// @f4 0x142bd3ba0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainClipKeySC''
namespace f4m_142bd3bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainClipKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainClipKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainClipKeySC); }
}   // namespace f4m_142bd3bb0

// @f4 0x142bd3bb0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainListVisibilityKeySC''
namespace f4m_142bd3bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainListVisibilityKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainListVisibilityKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainListVisibilityKeySC); }
}   // namespace f4m_142bd3bc0

// @f4 0x142bd3bc0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainMaxRankKeySC''
namespace f4m_142bd3bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainMaxRankKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainMaxRankKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainMaxRankKeySC); }
}   // namespace f4m_142bd3bd0

// @f4 0x142bd3bd0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainNameKeySC''
namespace f4m_142bd3be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainNameKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainNameKeySC); }
}   // namespace f4m_142bd3be0

// @f4 0x142bd3be0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainPerksKeySC''
namespace f4m_142bd3bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainPerksKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainPerksKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainPerksKeySC); }
}   // namespace f4m_142bd3bf0

// @f4 0x142bd3bf0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainRankKeySC''
namespace f4m_142bd3c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainRankKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainRankKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainRankKeySC); }
}   // namespace f4m_142bd3c00

// @f4 0x142bd3c00
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainSWFFileKeySC''
namespace f4m_142bd3c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainSWFFileKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainSWFFileKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainSWFFileKeySC); }
}   // namespace f4m_142bd3c10

// @f4 0x142bd3c10
// `dynamic atexit destructor for 'PipboyPerksData::PerkDescriptionKeySC''
namespace f4m_142bd3c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkDescriptionKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkDescriptionKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkDescriptionKeySC); }
}   // namespace f4m_142bd3c20
