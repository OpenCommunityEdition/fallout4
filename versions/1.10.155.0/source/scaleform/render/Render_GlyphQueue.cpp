#include "f4_common.h"
#include <math.h>
#include <new>
#include <stdint.h>
#include <type_traits>

// @f4 0x1424728a0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:383
namespace f4m_1424728b0 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;

struct Object
{
	Type3_0* p0;
};

struct Arg1
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned __int64 u0;
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
	unsigned short ue;
	unsigned short u10;
	unsigned short u12;
};

struct Type3_0
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x10];
};

unsigned __int64 Scaleform_HashSetBase_findIndexCore(Object*, Arg1*, unsigned __int64, Type2_0*);

unsigned int Scaleform_HashSetBase_GetAlt(Object* apThis, Arg1* apArg1)
{
	Type3_0* v0 = apThis->p0;
	if (v0)
	{
	unsigned __int64 r0 = Scaleform_HashSetBase_findIndexCore(apThis, apArg1, (((((((((unsigned __int64)apArg1->p0->u10 + (unsigned __int64)apArg1->p0->u10) ^ (unsigned __int64)apArg1->p0->u12) ^ (unsigned __int64)apArg1->p0->ue) ^ (unsigned __int64)apArg1->p0->uc) ^ (unsigned __int64)apArg1->p0->ua) ^ (unsigned __int64)apArg1->p0->u8) ^ (apArg1->p0->u0 >> 6)) ^ apArg1->p0->u0) & v0->u8, apArg1->p0);
	if ((__int64)r0 >= 0)
	{
	return (unsigned int)&v0[r0 + 1];
	}
	}
	return 0;
}
}   // namespace f4m_1424728b0

// @f4 0x142472920
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:291
namespace f4m_142472930 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

namespace Render
{
struct FontCacheHandle;   // src: PDB 1.10.155
struct GlyphNode;         // src: PDB 1.10.155

struct GlyphParam   // src: PDB 1.10.155
{
    FontCacheHandle* pFont;         // 0x00
    unsigned short GlyphIndex;      // 0x08
    unsigned short FontSize;        // 0x0a
    unsigned short Flags;           // 0x0c
    unsigned short BlurX;           // 0x0e
    unsigned short BlurY;           // 0x10
    unsigned short BlurStrength;    // 0x12
};

struct GlyphParamHash   // src: PC_PDB_2019 0x142472930
{
    const GlyphParam* Param;
};

// src: PC_PDB_2019 0x142472930
struct GlyphParamHashF
{
    static Scaleform::UPInt GetHashCode(const GlyphParam* param)
    {
        Scaleform::UPInt hash = (Scaleform::UPInt)param->BlurY * 2;
        hash ^= (Scaleform::UPInt)param->pFont >> 6;
        hash ^= param->GlyphIndex;
        hash ^= param->FontSize;
        hash ^= param->Flags;
        hash ^= param->BlurX;
        hash ^= param->BlurStrength;
        hash ^= (Scaleform::UPInt)param->pFont;
        return hash;
    }
};
} // namespace Render

struct GlyphHashEntry   // src: PC_PDB_2019 0x142472930
{
    __int64 NextInChain;                    // 0x00
    Scaleform::UPInt HashCode;              // 0x08
    const Render::GlyphParam* Param;        // 0x10
    Render::GlyphNode* Value;               // 0x18
};

struct GlyphHashTable   // src: PC_PDB_2019 0x142472930
{
    Scaleform::UPInt EntryCount;            // 0x00
    Scaleform::UPInt SizeMask;              // 0x08
    GlyphHashEntry Entries[1];              // 0x10
};

struct GlyphHashSet   // src: PC_PDB_2019 0x142472930
{
    GlyphHashTable* pTable;
};
} // namespace Scaleform

// src: PC_PDB_2019 0x142472930
void Scaleform_HashSetBase_RemoveAlt(Scaleform::GlyphHashSet* self, const Scaleform::Render::GlyphParamHash& key)
{
    if (self->pTable == nullptr)
        return;

    const Scaleform::Render::GlyphParam* param = key.Param;
    Scaleform::UPInt index = Scaleform::Render::GlyphParamHashF::GetHashCode(param) & self->pTable->SizeMask;
    Scaleform::GlyphHashEntry* entry = &self->pTable->Entries[index];
    if (entry->NextInChain == -2 || entry->HashCode != index)
        return;

    const Scaleform::UPInt home = index;
    __int64 prev = -1;
    for (;;)
    {
        if (entry->HashCode == home
            && entry->Param->pFont == param->pFont
            && entry->Param->GlyphIndex == param->GlyphIndex
            && entry->Param->FontSize == param->FontSize
            && entry->Param->Flags == param->Flags
            && entry->Param->BlurX == param->BlurX
            && entry->Param->BlurY == param->BlurY
            && entry->Param->BlurStrength == param->BlurStrength)
        {
            break;
        }
        prev = index;
        index = entry->NextInChain;
        if (index == -1)
            return;
        entry = &self->pTable->Entries[index];
    }

    __int64 next = entry->NextInChain;
    if (home == index)
    {
        if (next != -1)
        {
            Scaleform::GlyphHashEntry* pnext = &self->pTable->Entries[next];
            entry->NextInChain = -2;
            *entry = *pnext;
            entry = pnext;
        }
    }
    else
        self->pTable->Entries[prev].NextInChain = next;

    entry->NextInChain = -2;
    --self->pTable->EntryCount;
}
}   // namespace f4m_142472930

// @f4 0x142472a90
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:741
namespace f4m_142472aa0 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand(void* self, void* pmemAddr);
}

namespace Scaleform {

struct HashNode_142472aa0 {
    uint64_t First;
    uint64_t Second;
};

struct Entry_142472aa0 {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode_142472aa0 Value;
    Entry_142472aa0(const Entry_142472aa0& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_142472aa0 {
    uint64_t EntryCount;
    uint64_t SizeMask;
    Entry_142472aa0 Entries[1];
};

struct HashSetBase_142472aa0 {
    TableType_142472aa0* pTable;
    Entry_142472aa0& E(int64_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_142472aa0& key, uint64_t hashValue);
};

// Inserts a cached-hash key-value node into the coalesced hash set.
// src: PC_PDB_2019 0x142472aa0
void HashSetBase_142472aa0::add(void* pmemAddr, const HashNode_142472aa0& key, uint64_t hashValue) {
    Scaleform_HashSetBase_CheckExpand(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    int64_t index = (int64_t)hashValue;
    Entry_142472aa0* naturalEntry = &E(index);
    if (naturalEntry->IsEmpty()) {
        naturalEntry->NextInChain = -1;
        naturalEntry->Value = key;
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());
        Entry_142472aa0* blankEntry = &E(blankIndex);
        uint64_t naturalHashValue = naturalEntry->HashValue;
        if (naturalHashValue == (uint64_t)index) {
            new (blankEntry) Entry_142472aa0(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            Entry_142472aa0* e = &E((int64_t)naturalHashValue);
            while (e->NextInChain != index) {
                e = &E(e->NextInChain);
            }
            new (blankEntry) Entry_142472aa0(*naturalEntry);
            e->NextInChain = blankIndex;
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142472aa0

// @f4 0x142472bd0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:741
namespace f4m_142472be0 {
extern void Scaleform_HashSetBase_setRawCapacity(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct NodeRef_142472be0 {
    void* const* pFirst;
    void* const* pSecond;
};

struct HashNode_142472be0 {
    void* First;
    void* Second;
    HashNode_142472be0(const HashNode_142472be0& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_142472be0& o) { First = *o.pFirst; Second = *o.pSecond; }
};

struct Entry_142472be0 {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode_142472be0 Value;
    Entry_142472be0(const Entry_142472be0& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const NodeRef_142472be0& key) { Value = key; }
};

struct TableType_142472be0 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_142472be0 {
    TableType_142472be0* pTable;
    Entry_142472be0& E(size_t index) { return ((Entry_142472be0*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const NodeRef_142472be0& key, size_t hashValue);
};

// Inserts a cached-hash key-value entry into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142472be0
void HashSetBase_142472be0::add(void* pmemAddr, const NodeRef_142472be0& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142472be0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142472be0* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142472be0(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142472be0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142472be0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142472be0

// @f4 0x142472dc0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:700
namespace f4m_142472dd0 {
struct Key {
    uint64_t first;
    uint16_t w0;
    uint16_t w1;
    uint16_t w2;
    uint16_t w3;
    uint16_t w4;
    uint16_t w5;

    bool operator==(const Key& other) const
    {
        return first == other.first && w0 == other.w0 && w1 == other.w1 && w2 == other.w2 &&
               w3 == other.w3 && w4 == other.w4 && w5 == other.w5;
    }
};

struct Entry {
    int64_t next;
    uint64_t hash;
    Key* key;
    uint64_t value;
};

struct Storage {
    char pad[0x10];
    Entry entries[1];
};

struct KeyTable {
    Storage* storage;
};

int64_t Scaleform_HashSetBase_findIndexCore(KeyTable* table, Key** keyPtr, uint64_t index)
{
    Storage* storage = table->storage;
    Entry* entry = &storage->entries[index];
    int64_t current = index;
    if (entry->next == -2 || entry->hash != index) {
        return -1;
    }
    for (;;) {
        if (entry->hash == index) {
            if (*entry->key == **keyPtr) {
                return current;
            }
        }
        current = entry->next;
        if (current == -1) {
            return -1;
        }
        entry = &storage->entries[current];
    }
}
}   // namespace f4m_142472dd0

// @f4 0x1424730d0
// Scaleform::Render::GlyphQueue::GlyphQueue   render_glyphqueue.cpp:44
namespace f4m_1424730e0 {
struct Object;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    __int64 m0;
    void* m8;
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
    uint8_t pad49[0xf];
    int m58;
    uint8_t pad5c[0x4];
    unsigned char m60;
    uint8_t pad61[0x67];
    unsigned char mc8;
    uint8_t padc9[0x27];
    void* mf0;
    void* mf8;
    void* m100;
    void* m108;
    int m110;
    uint8_t pad114[0x4];
    unsigned char m118;
    uint8_t pad119[0x27];
    void* m140;
};

struct Object3
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object4
{
    uint8_t pad0[0x28];
    void* m28;
    void* m30;
    uint8_t pad38[0x18];
    unsigned char m50;
    uint8_t pad51[0xf];
    void* m60;
};

struct Object5
{
    void* m0;
    void* m8;
};

struct Object6
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
};

struct Object7
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
};

Object* Render_GlyphQueue_ctor(Object* apArg1)
{
    apArg1->m0 = 0xa;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0x7f;
    apArg1->m38 = 0;
    Object3* sub = (Object3*)&apArg1->m20;
    sub->m20 = sub;
    Object3* sub2 = (Object3*)&apArg1->m48;
    sub2->m0 = &apArg1->m48;
    sub2->m8 = sub2;
    apArg1->m58 = 0;
    Object4* sub3 = (Object4*)&apArg1->m60;
    Object5* sub4 = (Object5*)&sub3->m50;
    sub4->m0 = &sub3->m50;
    sub4->m8 = sub4;
    sub3->m60 = 0;
    sub3->m28 = sub3;
    sub3->m30 = sub3;
    Object6* sub5 = (Object6*)&apArg1->mc8;
    sub5->m0 = 0;
    sub5->m8 = 0;
    sub5->m10 = 0x7f;
    sub5->m18 = 0;
    sub5->m20 = sub5;
    (&apArg1->mf0)[0] = 0;
    (&apArg1->mf8)[0] = 0;
    (&apArg1->m100)[0] = 0;
    (&apArg1->m108)[0] = 0;
    apArg1->m110 = 0;
    Object7* sub6 = (Object7*)&apArg1->m118;
    sub6->m0 = 0;
    sub6->m8 = 0;
    sub6->m10 = 0x7f;
    sub6->m18 = 0;
    sub6->m20 = sub6;
    apArg1->m140 = 0;
    return apArg1;
}
}   // namespace f4m_1424730e0

// @f4 0x1424731a0
// Scaleform::Render::GlyphRect::GlyphRect   render_glyphqueue.h:59
namespace f4m_1424731b0 {
struct Object;

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
	unsigned short u6;
};



Object* Render_GlyphRect_ctor(Object* apThis, unsigned short auiArg1, unsigned short auiArg2, unsigned short auiArg3, unsigned short auiArg4)
{
	apThis->u0 = (unsigned short)auiArg1;
	apThis->u2 = (unsigned short)auiArg2;
	apThis->u6 = (unsigned short)((unsigned short)auiArg4);
	apThis->u4 = (unsigned short)auiArg3;
	return apThis;
}
}   // namespace f4m_1424731b0

// @f4 0x1424731c0
// Scaleform::Render::GlyphSlot::GlyphSlot
namespace f4m_1424731d0 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

class Object
{
public:
    Object* Render_GlyphSlot_ctor();

    uint8_t unknown000[0x50];
    ListNode nodes;
    void* unknown060;
};

Object* Object::Render_GlyphSlot_ctor()
{
    ListNode* node = &nodes;
    node->next = node;
    node->prev = node;
    unknown060 = nullptr;
    return this;
}
}   // namespace f4m_1424731d0

// @f4 0x1424731e0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:631
namespace f4m_1424731f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* HashSetBase_Iterator_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1424731f0

// @f4 0x1424731f0
// Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>::NodeRef::NodeRef   sf_hash.h:1137
namespace f4m_142473200 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* HashNode_NodeRef_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_142473200

// @f4 0x142473200
// Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>::operator=   sf_hash.h:1149
namespace f4m_142473210 {
struct Arg1;
struct Type1_0;
struct Object;
struct Type3_8;

struct Arg1
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Type3_8
{
	unsigned __int64 u0;
};



void Scaleform_HashNode_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->p0->u0;
	Type3_8* v0 = apArg1->p8;
	apThis->u8 = apArg1->p8->u0;
}
}   // namespace f4m_142473210

// @f4 0x142473220
// Scaleform::Render::Point<short>::operator=   render_types2d.h:281
namespace f4m_142473230 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
};



Object* Render_Point_op_assign(Object* apThis, Arg1* apArg1)
{
	unsigned short v0 = apArg1->u2;
	apThis->u0 = (unsigned short)apArg1->u0;
	apThis->u2 = (unsigned short)v0;
	return apThis;
}
}   // namespace f4m_142473230

// @f4 0x142473240
// Scaleform::Render::GlyphNode::operator=
namespace f4m_142473250 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
};



Object* Render_GlyphNode_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	unsigned short v0 = apArg1->u3a;
	apThis->u38 = (unsigned short)apArg1->u38;
	apThis->u3a = (unsigned short)v0;
	apThis->u3c = apArg1->u3c;
	return apThis;
}
}   // namespace f4m_142473250

// @f4 0x1424732a0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:487
namespace f4m_1424732b0 {
// src: PC_PDB_2019 0x1424732b0

struct ChainNode
{
    long long reserved[1];
    long long key;
};

struct Iter
{
    ChainNode** holder;
    long long index;
};

bool HashSetBase_ConstIterator_op_equals(const Iter* self, const Iter* other)
{
    ChainNode** const a = self->holder;
    if (a != nullptr && *a != nullptr && self->index <= (*a)->key)
    {
        // This iterator still points at a live entry.
    }
    else
    {
        ChainNode** const b = other->holder;
        if (b == nullptr || *b == nullptr || other->index > (*b)->key)
            return true;
    }
    return a == other->holder && self->index == other->index;
}
}   // namespace f4m_1424732b0

// @f4 0x1424732f0
// Scaleform::Render::GlyphParamHash::operator==   render_glyphqueue.h:191
namespace f4m_142473300 {
struct KeyData_142473300 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint16_t unk0c;
    uint16_t unk0e;
    uint16_t unk10;
    uint16_t unk12;
};

bool Render_GlyphParamHash_op_equals(KeyData_142473300** lhs, KeyData_142473300** rhs)
{
    KeyData_142473300* b = *rhs;
    KeyData_142473300* a = *lhs;

    return a->unk00 == b->unk00
        && a->unk08 == b->unk08
        && a->unk0a == b->unk0a
        && a->unk0c == b->unk0c
        && a->unk0e == b->unk0e
        && a->unk10 == b->unk10
        && a->unk12 == b->unk12;
}
}   // namespace f4m_142473300

// @f4 0x142473350
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:499
namespace f4m_142473360 {
struct Block_142473360
{
    char pad00[8];
    int64_t limit;              // 0x08
};

struct Iterator_142473360
{
    Block_142473360** owner;    // 0x00
    int64_t index;              // 0x08

    bool IsValid() const
    {
        return owner && *owner && index <= (*owner)->limit;
    }

    bool operator==(const Iterator_142473360& other) const
    {
        if (!IsValid() && !other.IsValid())
            return true;
        return owner == other.owner && index == other.index;
    }
};

bool HashSetBase_ConstIterator_op_differs(const Iterator_142473360* a, const Iterator_142473360* b)
{
    return !(*a == *b);
}
}   // namespace f4m_142473360

// @f4 0x1424733b0
// Scaleform::ArrayUnsafeBase<Scaleform::Render::GlyphBand,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphBand,75> >::operator[]   sf_arrayunsafe.h:194
namespace f4m_1424733c0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



unsigned __int64 Scaleform_ArrayUnsafeBase_op_at(Object* apThis, unsigned __int64 auiArg1)
{

	return (auiArg1 * 0x70) + apThis->u0;
}
}   // namespace f4m_1424733c0

// @f4 0x1424733c0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:467
namespace f4m_1424733d0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

struct Type1_0
{
	unsigned __int64 u0;
};



unsigned __int64 HashSetBase_ConstIterator_op_arrow(Object* apThis)
{

	return ((apThis->u8 + 1) << 5) + apThis->p0->u0;
}
}   // namespace f4m_1424733d0

// @f4 0x1424733e0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:473
namespace f4m_1424733f0 {
// src: PC_PDB_2019 0x1424733f0

struct GlyphNodeEntry {
    int64_t hashKey;       // +0x00
    uint64_t reserved08;   // +0x08
    uint64_t reserved10;   // +0x10
    uint64_t reserved18;   // +0x18
};

struct GlyphHashSetTable {
    uint64_t reserved00;          // +0x00
    size_t count;                 // +0x08
    GlyphNodeEntry entries[1];    // +0x10
};

struct GlyphHashSet {
    GlyphHashSetTable* table;     // +0x00
};

struct GlyphHashSetConstIterator {
    GlyphHashSet* set;            // +0x00
    size_t index;                 // +0x08
};

void HashSetBase_ConstIterator_op_increment(GlyphHashSetConstIterator* it)
{
    GlyphHashSet* p1 = it->set;
    GlyphHashSet* p2 = it->set;
    if ((int64_t)it->index > (int64_t)p1->table->count)
        return;
    ++it->index;
    if (it->index > p2->table->count)
        return;
    do {
        if (p1->table->entries[it->index].hashKey != -2)
            return;
        ++it->index;
    } while (it->index <= p2->table->count);
}
}   // namespace f4m_1424733f0

// @f4 0x142473440
// Scaleform::Render::GlyphParamHash::operator()   render_glyphqueue.h:180
namespace f4m_142473450 {
struct HashNode_142473450
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint16_t unk0c;
    uint16_t unk0e;
    uint16_t unk10;
    uint16_t unk12;
};

uint64_t Render_GlyphParamHash_op_call(void* unused, HashNode_142473450** nodePtr)
{
    HashNode_142473450* node = *nodePtr;

    uint64_t hash = node->unk12;
    hash ^= (uint64_t)node->unk10 * 2;
    hash ^= node->unk0e;
    hash ^= node->unk0c;
    hash ^= node->unk0a;
    hash ^= node->unk08;
    hash ^= node->unk00 >> 6;
    hash ^= node->unk00;

    return hash;
}
}   // namespace f4m_142473450

// @f4 0x142473490
// Scaleform::Hash<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash,Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash,75>,Scaleform::HashNode<Scal   sf_hash.h:1300
namespace f4m_1424734a0 {
uint64_t Scaleform_HashSetBase_add(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Hash_Add(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg3;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    localState1.value1 = arg2;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(value2 + 0x12);
    const uint16_t value5 = *reinterpret_cast<const uint16_t*>(value2 + 0x10);
    const uint16_t value6 = *reinterpret_cast<const uint16_t*>(value2 + 0xe);
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(value2 + 0xc);
    const uint16_t value8 = *reinterpret_cast<const uint16_t*>(value2 + 0xa);
    const uint16_t value9 = *reinterpret_cast<const uint16_t*>(value2 + 0x8);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value2);
    Scaleform_HashSetBase_add(arg1, arg1, reinterpret_cast<uintptr_t>(&localState1), ((((((((static_cast<uint64_t>(static_cast<uint32_t>(value5)) + static_cast<uint64_t>(static_cast<uint32_t>(value5))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value4))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value6))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value7))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value8))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value9))) ^ (value10 >> 6)) ^ value11));
    return;
}
}   // namespace f4m_1424734a0

// @f4 0x1424734f0
// Scaleform::AllocatorBaseLH<75>::Alloc   sf_allocator.h:154
namespace f4m_142473500 {
struct DispatchKind
{
    int kind;      // 00
    int pad04;
    void* data;    // 08
};

class DispatchTarget
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void* Dispatch(void* first, void* second, DispatchKind* kind);  // 70
};

extern DispatchTarget* Scaleform_Memory_pGlobalHeap;

// Forwards both arguments to the global object's dispatch entry with kind 0x4b.
void* Scaleform_AllocatorBaseLH_Alloc(void* first, void* second)
{
    DispatchKind kind;
    kind.kind = 0x4b;
    return Scaleform_Memory_pGlobalHeap->Dispatch(first, second, &kind);
}
}   // namespace f4m_142473500

// @f4 0x142473520
// Scaleform::ListAllocBase<Scaleform::Render::GlyphNode,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphNode,75> >::Alloc   sf_listalloc.h:129
namespace f4m_142473530 {
extern uint64_t Scaleform_ListAllocBase_allocate(void);

struct glyph_head {
  uint64_t words[7];
};

uint64_t * Scaleform_ListAllocBase_Alloc(uint64_t argument1,uint64_t *argument2)
{
  uint16_t value1;
  uint16_t value3;
  uint64_t *value2;

  value2 = (uint64_t *)Scaleform_ListAllocBase_allocate();
  *(glyph_head *)value2 = *(glyph_head *)argument2;
  value1 = *(uint16_t *)((int64_t)argument2 + 0x38);
  value3 = *(uint16_t *)((int64_t)argument2 + 0x3a);
  *(uint16_t *)(value2 + 7) = value1;
  *(uint16_t *)((int64_t)value2 + 0x3a) = value3;
  *(uint32_t *)((int64_t)value2 + 0x3c) = *(uint32_t *)((int64_t)argument2 + 0x3c);
  return value2;
}
}   // namespace f4m_142473530

// @f4 0x1424735c0
// Scaleform::Render::GlyphQueue::AllocateGlyph   render_glyphqueue.cpp:772
namespace f4m_1424735d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphQueue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424735d0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
    static void Remove(ValueType* p)
    {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }
    void SendToBack(ValueType* p)
    {
        Remove(p);
        PushBack(p);
    }
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafeLH_POD :
    public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    void CheckExpand(void* pmemAddr);
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index);
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    HashsetCachedNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
    void    SetCachedHash(UPInt hashValue)        ;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
    UInt16              BlurStrength;
};
}}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
};
class Fence
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphNode;
struct GlyphBand;
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
    Point<SInt16>  Origin;
};
struct GlyphParamHash
{
    const GlyphParam* Param;
    GlyphParamHash() : Param(0) {}
    GlyphParamHash(const GlyphParam* p) : Param(p) {}
    UPInt operator()(const GlyphParamHash& key) const
    {
        return (((UPInt)key.Param->pFont) >> 6) ^ (UPInt)key.Param->pFont ^
                 (UPInt)key.Param->GlyphIndex ^
                 (UPInt)key.Param->FontSize ^
                 (UPInt)key.Param->Flags ^
                 (UPInt)key.Param->BlurX ^
                ((UPInt)key.Param->BlurY << 1) ^
                 (UPInt)key.Param->BlurStrength;
    }
    bool operator == (const GlyphParamHash& key) const
    {
        return  Param->pFont        == key.Param->pFont &&
                Param->GlyphIndex   == key.Param->GlyphIndex &&
                Param->FontSize     == key.Param->FontSize &&
                Param->Flags        == key.Param->Flags &&
                Param->BlurX        == key.Param->BlurX &&
                Param->BlurY        == key.Param->BlurY &&
                Param->BlurStrength == key.Param->BlurStrength;
    }
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
    GlyphNode* AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h);
private:
    typedef HashLH<GlyphParamHash, GlyphNode*, GlyphParamHash, SID> CachedGlyphsType;
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    GlyphNode*          findSpaceInSlots(unsigned w, unsigned h);
    GlyphNode*          allocateNewSlot(unsigned w, unsigned h);
    GlyphNode*          evictOldSlot(unsigned w, unsigned h);
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
};
}}
namespace Scaleform { namespace Render {
GlyphNode* GlyphQueue::AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h)
{
    if (h < MinSlotSpace) MinSlotSpace = h;
    if (w < MinSlotSpace) MinSlotSpace = w;
    GlyphNode* glyph = findSpaceInSlots(w, h);
    if (glyph == 0)
    {
        glyph = allocateNewSlot(w, h);
        if (glyph == 0)
            glyph = evictOldSlot(w, h);
    }
    if (glyph)
    {
        glyph->Param      = gp;
        glyph->Origin.x   = 0;
        glyph->Origin.y   = 0;
        SlotQueue.SendToBack(glyph->pSlot);
        GlyphParamHash h(&glyph->Param);
        if(!GlyphHTable.Get(h))
        {
            GlyphHTable.Add(h, glyph);
        }
        return glyph;
    }
    return 0;
}
}}
}   // namespace f4m_1424735d0

// @f4 0x142473890
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:414
namespace f4m_1424738a0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1424738a0

// @f4 0x1424738e0
// Scaleform::Render::GlyphQueue::CleanUpFont   render_glyphqueue.cpp:941
namespace f4m_1424738f0 {
struct TreeNode_1424738f0
{
    uint64_t key;                   // 0x00
    char pad08[0x20 - 0x08];
    TreeNode_1424738f0* left;       // 0x20
    TreeNode_1424738f0* right;      // 0x28

    TreeNode_1424738f0* Find(uint64_t k);
};

TreeNode_1424738f0* Render_GlyphQueue_findFontInSlot(TreeNode_1424738f0* node, uint64_t key);

inline TreeNode_1424738f0* TreeNode_1424738f0::Find(uint64_t k)
{
    TreeNode_1424738f0* result = Render_GlyphQueue_findFontInSlot(left, k);
    if (!result)
        result = Render_GlyphQueue_findFontInSlot(right, k);
    return result;
}

struct Resource_1424738f0
{
    void* object;                   // 0x00
    char pad08[0x0a - 0x08];
    uint8_t owned;                  // 0x0a
};

struct Entry_1424738f0
{
    Entry_1424738f0* prev;          // 0x00
    Entry_1424738f0* next;          // 0x08
    TreeNode_1424738f0* root;       // 0x10
    char pad18[0x48 - 0x18];
    uint32_t useCount;              // 0x48
    char pad4c[0x60 - 0x4c];
    Resource_1424738f0* resource;   // 0x60
};

struct EntryList_1424738f0
{
    Entry_1424738f0* prev;          // 0x00
    Entry_1424738f0* next;          // 0x08
};

TreeNode_1424738f0* Render_GlyphQueue_findFontInSlot(TreeNode_1424738f0* node, uint64_t key);
void Render_FenceImpl_WaitFence(void* object, int flags);
void Render_Fence_Release(Resource_1424738f0* resource);

struct Cache_1424738f0
{
    char pad00[0x48];
    EntryList_1424738f0 entries;    // 0x48

    void Render_GlyphQueue_CleanUpFont(uint64_t key);
};

void Render_GlyphQueue_releaseSlot(Cache_1424738f0* cache, Entry_1424738f0* entry);

// Releases resources of entries whose tree contains key and moves them to the front.
void Cache_1424738f0::Render_GlyphQueue_CleanUpFont(uint64_t key)
{
    Entry_1424738f0* sentinel = (Entry_1424738f0*)&entries;
    Entry_1424738f0* entry = entries.next;
    while (entry != sentinel)
    {
        Entry_1424738f0* next = entry->next;
        TreeNode_1424738f0* node = entry->root;
        if (node)
        {
            TreeNode_1424738f0* found = node->key == key ? node : node->Find(key);
            if (found)
            {
                if (!(entry->useCount > 0))
                {
                    Resource_1424738f0* resource = entry->resource;
                    if (resource && resource->owned && resource->object)
                        Render_FenceImpl_WaitFence(resource->object, 1);
                    if (entry->resource)
                        Render_Fence_Release(entry->resource);
                    entry->resource = 0;
                }
                Render_GlyphQueue_releaseSlot(this, entry);
                entry->prev->next = entry->next;
                entry->next->prev = entry->prev;
                Entry_1424738f0* first = sentinel->next;
                entry->prev = sentinel;
                entry->next = first;
                sentinel->next->prev = entry;
                sentinel->next = entry;
            }
        }
        entry = next;
    }
}
}   // namespace f4m_1424738f0

// @f4 0x142473a00
// Scaleform::Render::GlyphQueue::CleanUpTexture   render_glyphqueue.cpp:907
namespace f4m_142473a10 {
// src: PC_PDB_2019 0x142473a10 Scaleform::Render::GlyphQueue::CleanUpTexture
namespace Scaleform {
namespace Render {

struct GlyphSlot {
    GlyphSlot* pPrev;
    GlyphSlot* pNext;
    char pad[0x30];
    unsigned short TextureIdAndFlag;
};

struct SlotRoot {
    GlyphSlot* pPrev;
    GlyphSlot* pNext;
};

class GlyphQueue {
public:
    void CleanUpTexture(unsigned int textureId);
    void MergeEmptySlots();
private:
    void releaseSlot(GlyphSlot* slot);

    char pad[0x48];
    SlotRoot SlotQueue;
};

void GlyphQueue::CleanUpTexture(unsigned int textureId)
{
    GlyphSlot* root = (GlyphSlot*)&SlotQueue;
    GlyphSlot* slot = SlotQueue.pNext;
    while (slot != root) {
        GlyphSlot* next = slot->pNext;
        if (((unsigned int)slot->TextureIdAndFlag & ~0x8000u) == textureId) {
            releaseSlot(slot);
            slot->pPrev->pNext = slot->pNext;
            slot->pNext->pPrev = slot->pPrev;
            GlyphSlot* first = root->pNext;
            slot->pPrev = root;
            slot->pNext = first;
            root->pNext->pPrev = slot;
            root->pNext = slot;
        }
        slot = next;
    }
    MergeEmptySlots();
}

}
}
}   // namespace f4m_142473a10

// @f4 0x142473ab0
// Scaleform::Hash<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash,Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash,75>,Scaleform::HashNode<Scal   sf_hash.h:1289
namespace f4m_142473ac0 {
struct Allocator142432330_142473ac0
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330_142473ac0* Scaleform_Memory_pGlobalHeap;

struct Slot142432330_142473ac0
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330_142473ac0
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330_142473ac0 slots[1];
};

struct Owner142432330_142473ac0
{
    Table142432330_142473ac0* table;
};

void Scaleform_Hash_Clear(Owner142432330_142473ac0* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142473ac0

// @f4 0x142473b10
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:236
namespace f4m_142473b20 {
struct Allocator142432330_142473b20
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330_142473b20* Scaleform_Memory_pGlobalHeap;

struct Slot142432330_142473b20
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330_142473b20
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330_142473b20 slots[1];
};

struct Owner142432330_142473b20
{
    Table142432330_142473b20* table;
};

void Scaleform_HashSetBase_Clear(Owner142432330_142473b20* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142473b20

// @f4 0x142473bb0
// Scaleform::Ptr<Scaleform::Render::Fence>::Clear   sf_refcount.h:521
namespace f4m_142473bc0 {
void Render_Fence_Release(void* object);

struct ObjectSlot
{
    void* object;
};

void Scaleform_Ptr_Clear(ObjectSlot* slot)
{
    void* object = slot->object;
    if (object)
        Render_Fence_Release(object);
    slot->object = 0;
}
}   // namespace f4m_142473bc0

// @f4 0x142473be0
// Scaleform::Render::GlyphQueue::Clear   render_glyphqueue.cpp:49
namespace f4m_142473bf0 {
namespace Scaleform
{
typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class SysAllocPaged;
class MemoryHeap;
struct AllocInfo;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Render
{
class Font;
struct GlyphSlot;
struct GlyphBand;
class TextMeshProvider;

template <class T>
struct List
{
    bool IsEmpty() const { return pNext == reinterpret_cast<const T*>(this); }
    void Clear()
    {
        pPrev = reinterpret_cast<T*>(this);
        pNext = reinterpret_cast<T*>(this);
    }
    void Remove(T* node)
    {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
    }
    void BringToFront(T* node)
    {
        Remove(node);
        PushFront(node);
    }
    void PushFront(T* node)
    {
        node->pNext = pNext;
        node->pPrev = reinterpret_cast<T*>(this);
        pNext->pPrev = node;
        pNext = node;
    }

    T* pPrev;
    T* pNext;
};

struct TextNotifier
{
    TextNotifier* pPrev;
    TextNotifier* pNext;
    TextMeshProvider* pText;
};

class GlyphEvictNotifier
{
public:
    virtual ~GlyphEvictNotifier();
    virtual void Evict(TextMeshProvider* text) = 0;
};

struct GlyphParam
{
    Font* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
    UInt16 Outline;
};

struct GlyphRect
{
    UInt16 x, y, w, h;
};

template <class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<short> Origin;
    float Scale;
};

struct GlyphBand;

struct GlyphSlot
{
    enum { FullFlag = 0x8000 };

    GlyphSlot* pPrev;
    GlyphSlot* pNext;
    GlyphNode* pRoot;
    GlyphSlot* pPrevBand;
    GlyphSlot* pNextBand;
    GlyphSlot* pPrev2;
    GlyphSlot* pNext2;
    GlyphBand* pBand;
    UInt16 TextureId;
    UInt16 x;
    UInt16 w;
    UInt16 Failures;
    unsigned PinCount;
    List<TextNotifier> TextFields;
    void* pCacheData;
};

template <class T, int PageSize, int SID>
struct ListAllocLH_POD
{
    struct Page
    {
        T Elements[PageSize];
        Page* pNext;
    };

    void ClearAndRelease()
    {
        Page* page = pFirstPage;
        while (page)
        {
            Page* next = page->pNext;
            Scaleform_Memory_pGlobalHeap->Free(page);
            page = next;
        }
        pFirstPage = 0;
        pLastPage = 0;
        NumElementsInPage = PageSize;
        pFirstEmptySlot = 0;
    }

    void Free(T* element)
    {
        *reinterpret_cast<T**>(element) = pFirstEmptySlot;
        pFirstEmptySlot = element;
    }

    Page* pFirstPage;
    Page* pLastPage;
    unsigned NumElementsInPage;
    T* pFirstEmptySlot;
    void* pHeap;
};

struct GlyphSlotBandList
{
    void Clear()
    {
        Root.pPrevBand = &Root;
        Root.pNextBand = &Root;
    }
    GlyphSlot Root;
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y;
    UInt16 h;
    UInt16 RightSpace;
    GlyphSlotBandList Slots;
};

template <class T, int SID>
struct ArrayUnsafeLH_POD
{
    T& operator[](UPInt i) { return Data[i]; }
    T* Data;
    UPInt Size;
    UPInt Policy;
};


template <class T>
struct List2
{
    void Clear()
    {
        Root.pPrev2 = &Root;
        Root.pNext2 = &Root;
    }
    T Root;
};

struct GlyphParamHash
{
    GlyphParam* pParam;
};

struct GlyphHashLH
{
    struct Entry
    {
        SPInt NextInChain;
        UPInt HashValue;
        GlyphParamHash First;
        GlyphNode* Second;

        bool IsEmpty() const { return NextInChain == -2; }
        void Clear() { NextInChain = -2; }
    };
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
        Entry Entries[1];
    };

    void Clear()
    {
        if (pTable)
        {
            UPInt n = pTable->SizeMask;
            for (UPInt i = 0; i <= n; i++)
            {
                Entry* e = &pTable->Entries[i];
                if (!e->IsEmpty())
                    e->Clear();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }

    TableType* pTable;
};

class GlyphQueue
{
public:
    enum { MaxSlotFailures = 16 };

    GlyphNode* findSpaceInSlots(unsigned w, unsigned h);
    void MergeEmptySlots();
    void Clear();

private:
    void releaseSlot(GlyphSlot* slot);
    void splitSlot(GlyphSlot* slot, unsigned w);
    void splitGlyph(GlyphSlot* slot, bool left, unsigned w);
    GlyphNode* packGlyph(unsigned w, unsigned h, GlyphNode* root);

    unsigned MinSlotSpace;
    unsigned FirstTexture;
    unsigned NumTextures;
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned MaxSlotHeight;
    unsigned NumBandsInTexture;
    bool FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
    List<GlyphSlot> SlotQueue;
    unsigned SlotQueueSize;
    List2<GlyphSlot> ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, 75> Bands;
    GlyphHashLH GlyphHTable;
    unsigned NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, 75> Notifiers;
    GlyphEvictNotifier* pEvictNotifier;
};

// src: PC_PDB_2019 0x142473bf0
void GlyphQueue::Clear()
{
    GlyphSlot* slot = SlotQueue.pNext;
    while (slot != reinterpret_cast<GlyphSlot*>(&SlotQueue))
    {
        while (!slot->TextFields.IsEmpty())
            pEvictNotifier->Evict(slot->TextFields.pNext->pText);
        slot = slot->pNext;
    }
    GlyphHTable.Clear();
    SlotQueue.Clear();
    ActiveSlots.Clear();
    for (unsigned i = 0; i < NumUsedBands; ++i)
        Bands[i].Slots.Clear();
    Slots.ClearAndRelease();
    Glyphs.ClearAndRelease();
    SlotQueueSize = 0;
    NumUsedBands = 0;
}
}
}
}   // namespace f4m_142473bf0

// @f4 0x142473d80
// Scaleform::ListAllocBase<Scaleform::Render::GlyphNode,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphNode,75> >::ClearAndRelease   sf_listalloc.h:101
namespace f4m_142473d90 {
// src: reasoned name
struct Node
{
    uint8_t m_auGap000[0x1fc0];
    Node* m_pNext;  // 0x1fc0
};

// src: reasoned name
struct Allocator
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Release(void* block);  // slot 12
};

extern "C" Allocator* Scaleform_Memory_pGlobalHeap;

// src: reasoned name
struct NodeList
{
    Node* m_pHead;       // 0x00
    void* m_pTail;       // 0x08
    uint32_t m_uCapacity;  // 0x10
    uint32_t m_uPad14;
    void* m_pExtra;      // 0x18
};

// Releases every node of the list and resets it to its empty state.  src: reasoned name
void Scaleform_ListAllocBase_ClearAndRelease(NodeList* list)
{
    Node* node = list->m_pHead;
    while (node)
    {
        Node* next = node->m_pNext;
        Scaleform_Memory_pGlobalHeap->Release(node);
        node = next;
    }
    list->m_pHead = nullptr;
    list->m_pTail = nullptr;
    list->m_uCapacity = 0x7f;
    list->m_pExtra = nullptr;
}
}   // namespace f4m_142473d90

// @f4 0x142473de0
// Scaleform::ListAllocBase<Scaleform::Render::GlyphSlot,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphSlot,75> >::ClearAndRelease   sf_listalloc.h:101
namespace f4m_142473df0 {
struct Object;
struct Type1_0;
class Type_146577eb0;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

struct Type1_0
{
	char pad00[0x3398];
	unsigned __int64 u3398;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Type1_0*);
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_ClearAndRelease_2(Object* apThis)
{
	Type1_0* v0 = (Type1_0*)apThis->p0;
	if (v0)
	{
	Type1_0* v1;
	v1 = (Type1_0*)v0;
	do
	{
	unsigned __int64 v2 = v1->u3398;
	Scaleform_Memory_pGlobalHeap->V12(v1);
	v1 = (Type1_0*)v2;
	} while (v1);
	}
	apThis->u10 = 0x7f;
	apThis->p0 = 0;
	apThis->u8 = 0;
	apThis->u18 = 0;
}
}   // namespace f4m_142473df0

// @f4 0x142473e40
// Scaleform::Render::GlyphQueue::ComputeUsedArea   render_glyphqueue.cpp:833
namespace f4m_142473e50 {
struct ListEntry_142473e50
{
    void* unk00;                            
    ListEntry_142473e50* next;              
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
    uint64_t unk40;                         
};

struct Texture_142473e50
{
    void* unk00;                            
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    void* unk20;                            
    void* unk28;                            
    uint32_t unk30;                         
    uint16_t unk34;                         
    uint16_t unk36;                         
};

struct Owner_142473e50
{
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
    uint64_t unk40;                         
    ListEntry_142473e50* head;              
    ListEntry_142473e50* first;             
};

void Render_GlyphQueue_computeGlyphArea(Owner_142473e50* owner, void* resource, uint32_t* size);

uint32_t Render_GlyphQueue_ComputeUsedArea(Owner_142473e50* owner)
{
    ListEntry_142473e50* sentinel = (ListEntry_142473e50*)&owner->head;
    ListEntry_142473e50* entry = owner->first;
    uint32_t total = 0;

    while (entry != sentinel)
    {
        uint32_t size = 0;
        Texture_142473e50* texture = (Texture_142473e50*)entry->unk10;
        if (texture != 0)
        {
            if (texture->unk00 != 0)
                size = (uint32_t)texture->unk36 * texture->unk34;

            Render_GlyphQueue_computeGlyphArea(owner, texture->unk20, &size);
            Render_GlyphQueue_computeGlyphArea(owner, texture->unk28, &size);
            size = size;
        }
        entry = entry->next;
        total += size;
    }
    return total;
}
}   // namespace f4m_142473e50

// @f4 0x142473f80
// Scaleform::Render::GlyphQueue::CreateNotifier   render_glyphqueue.cpp:726
namespace f4m_142473f90 {
uint64_t Scaleform_ListAllocBase_allocate_2(uint64_t);

uint64_t Render_GlyphQueue_CreateNotifier(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    if (!(value2 == value1 + 0x50)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x10);
        if (!(arg3 != value3)) {
            return static_cast<uint64_t>(0);
        }
        const uint64_t callResult1 = Scaleform_ListAllocBase_allocate_2((arg1 + 0x118));
        *reinterpret_cast<uint64_t*>(callResult1 + 0x18) = value1;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = arg3;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = value1 + 0x50;
        *reinterpret_cast<uint64_t*>(callResult1) = value7;
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
        *reinterpret_cast<uint64_t*>(value10 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(value1 + 0x50) = callResult1;
        return callResult1;
    }
    const uint64_t callResult1 = Scaleform_ListAllocBase_allocate_2((arg1 + 0x118));
    *reinterpret_cast<uint64_t*>(callResult1 + 0x18) = value1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = arg3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = value1 + 0x50;
    *reinterpret_cast<uint64_t*>(callResult1) = value6;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = callResult1;
    *reinterpret_cast<uint64_t*>(value1 + 0x50) = callResult1;
    return callResult1;
}
}   // namespace f4m_142473f90

// @f4 0x142474070
// Scaleform::Render::GlyphQueue::FindGlyph   render_glyphqueue.cpp:758
namespace f4m_142474080 {
namespace Scaleform {
namespace Render {

struct FontCacheHandle;
struct GlyphSlot;

struct GlyphParam
{
    FontCacheHandle* pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;
};

struct GlyphParamHash
{
    const GlyphParam* pParam;
    size_t GetHash() const
    {
        const GlyphParam& p = *pParam;
        size_t h = (size_t)p.BlurY * 2;
        h ^= p.BlurStrength;
        h ^= p.BlurX;
        h ^= p.Flags;
        h ^= p.FontSize;
        h ^= p.GlyphIndex;
        h ^= ((size_t)p.pFont >> 6) ^ (size_t)p.pFont;
        return h;
    }
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
};

struct GlyphSlot
{
    GlyphSlot* pNext;
    GlyphSlot* pPrev;
    void Remove()
    {
        pNext->pPrev = pPrev;
        pPrev->pNext = pNext;
    }
    void PushFront(GlyphSlot* n)
    {
        n->pPrev = this;
        n->pNext = pNext;
        pNext->pPrev = n;
        pNext = n;
    }
};

struct HashEntry
{
    size_t NextInChain;
    GlyphNode* Value;
    GlyphParamHash Key;
    size_t HashValue;
};

struct HashTable
{
    size_t EntryCount;
    size_t SizeMask;
    size_t pad[2];
    HashEntry& EntryAt(size_t i) { return ((HashEntry*)(this + 1))[i]; }
};

intptr_t Scaleform_HashSetBase_findIndexCore(void* hash, const GlyphParamHash& key, size_t hashValue);

struct GlyphQueue
{
    char pad00[0x48];
    GlyphSlot SlotQueue;
    char pad58[0x108 - 0x58];
    HashTable* pGlyphHTable;
    GlyphNode* FindGlyph(const GlyphParam& gp);
};

// src: PC_PDB_2019 0x142474080
GlyphNode* GlyphQueue::FindGlyph(const GlyphParam& gp)
{
    GlyphParamHash h;
    h.pParam = &gp;
    HashTable* t = pGlyphHTable;
    if (t)
    {
        size_t hash = h.GetHash();
        hash &= t->SizeMask;
        intptr_t index = Scaleform_HashSetBase_findIndexCore(&pGlyphHTable, h, hash);
        if (index >= 0)
        {
            HashEntry* e = &t->EntryAt(index);
            if (e)
            {
                GlyphNode** pv = &e->Value;
                if (pv)
                {
                    GlyphNode* node = *pv;
                    GlyphSlot* slot = node->pSlot;
                    GlyphSlot* root = &SlotQueue;
                    slot->pNext->pPrev = slot->pPrev;
                    slot->pPrev->pNext = slot->pNext;
                    GlyphSlot* first = root->pNext;
                    slot->pPrev = root;
                    slot->pNext = first;
                    root->pNext->pPrev = slot;
                    root->pNext = slot;
                    return node;
                }
            }
        }
    }
    return 0;
}

}
}
}   // namespace f4m_142474080

// @f4 0x142474170
// Scaleform::Hash<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash,Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash,75>,Scaleform::HashNode<Scal   sf_hash.h:1349
namespace f4m_142474180 {
void* Scaleform_HashSetBase_GetAlt(void* first, void* second, void* third, void* fourth);

void* Scaleform_Hash_Get(void* first, void* second, void* third, void* fourth)
{
    void* result = Scaleform_HashSetBase_GetAlt(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 8;
    return 0;
}
}   // namespace f4m_142474180

// @f4 0x1424744a0
// Scaleform::Render::GlyphQueue::Init   render_glyphqueue.cpp:83
namespace f4m_1424744b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphQueue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424744b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
public:
    static void ConstructArray(void*, UPInt) {}
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
public:
    void Reserve(UPInt cap, UPInt extraTail=0);
    void Resize(UPInt size, UPInt extraTail=0)
    {
        Reserve(size, extraTail);
        Size = size;
        Allocator::ConstructArray(Data, size);
    }
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafeLH_POD :
    public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
};
class Fence
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphNode;
struct GlyphBand;
class GlyphEvictNotifier
{
};
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphParamHash
{
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
    void Clear();
    void Init(GlyphEvictNotifier* notifier,
              unsigned firstTexture, unsigned numTextures,
              unsigned textureWidth, unsigned textureHeight,
              unsigned maxSlotHeight, bool fenceWaitOnFull);
private:
    typedef HashLH<GlyphParamHash, GlyphNode*, GlyphParamHash, SID> CachedGlyphsType;
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    bool                                        FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
    unsigned                                    NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, SID>     Notifiers;
    GlyphEvictNotifier*                         pEvictNotifier;
};
}}
namespace Scaleform { namespace Render {
void GlyphQueue::Init(GlyphEvictNotifier* notifier,
                      unsigned firstTexture, unsigned numTextures,
                      unsigned textureWidth, unsigned textureHeight,
                      unsigned maxSlotHeight, bool fenceWaitOnFull)
{
    Clear();
    FirstTexture            = firstTexture;
    NumTextures             = numTextures;
    TextureWidth            = textureWidth;
    TextureHeight           = textureHeight;
    MaxSlotHeight           = maxSlotHeight;
    NumBandsInTexture       = textureHeight / maxSlotHeight;
    FenceWaitOnFullCache    = fenceWaitOnFull;
    Bands.Resize(NumBandsInTexture * NumTextures);
    pEvictNotifier = notifier;
}
}}
}   // namespace f4m_1424744b0

// @f4 0x142474600
// Scaleform::Render::GlyphQueue::IsPinned   render_glyphqueue.h:232
namespace f4m_142474610 {
struct Sub_142474610 {
    void* target;            
    uint8_t unk08;           
    uint8_t unk09;           
    uint8_t unk0a;           
};

struct Owner_142474610 {
    uint8_t unk00[0x48];     
    uint32_t unk48;          
    uint8_t unk4c[0x14];     
    Sub_142474610* unk60;    
};

void Render_FenceImpl_WaitFence(void* target, int flags);
bool Render_FenceImpl_IsPending(void* target, int flags);
void Render_Fence_Release(void* target);

bool Render_GlyphQueue_IsPinned(Owner_142474610* owner, bool flag)
{
    if (owner->unk48 > 0u)
        return true;

    if (flag && owner->unk60)
    {
        Sub_142474610* sub = owner->unk60;
        if (sub->unk0a && sub->target)
            Render_FenceImpl_WaitFence(sub->target, 1);
    }
    else if (owner->unk60 && owner->unk60->unk0a && owner->unk60->target)
    {
        if (Render_FenceImpl_IsPending(owner->unk60->target, 1))
            return true;
    }

    if (owner->unk60)
        Render_Fence_Release(owner->unk60);
    owner->unk60 = 0;
    return false;
}
}   // namespace f4m_142474610

// @f4 0x142474690
// Scaleform::Render::GlyphQueue::MergeEmptySlots   render_glyphqueue.cpp:863
namespace f4m_1424746a0 {
namespace Scaleform
{
typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;

namespace Render
{
class Font;
struct GlyphSlot;
struct GlyphBand;

struct GlyphParam
{
    Font* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
    UInt16 Outline;
};

struct GlyphRect
{
    UInt16 x, y, w, h;
};

template <class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<short> Origin;
    float Scale;
};

struct GlyphBand;

struct GlyphSlot
{
    enum { FullFlag = 0x8000 };

    GlyphSlot* pPrev;
    GlyphSlot* pNext;
    GlyphNode* pRoot;
    GlyphSlot* pPrevBand;
    GlyphSlot* pNextBand;
    GlyphSlot* pPrev2;
    GlyphSlot* pNext2;
    GlyphBand* pBand;
    UInt16 TextureId;
    UInt16 x;
    UInt16 w;
    UInt16 Failures;
    unsigned PinCount;
    GlyphSlot* pTextPrev;
    GlyphSlot* pTextNext;
    void* pTextFields;
};

template <class T, int PageSize, int SID>
struct ListAllocLH_POD
{
    void Free(T* element)
    {
        *reinterpret_cast<T**>(element) = pFirstEmptySlot;
        pFirstEmptySlot = element;
    }

    struct Page;
    Page* pFirstPage;
    Page* pLastPage;
    unsigned NumElementsInPage;
    T* pFirstEmptySlot;
    void* pHeap;
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y;
    UInt16 h;
    UInt16 RightSpace;
    GlyphSlot Slots;
};

template <class T, int SID>
struct ArrayUnsafeLH_POD
{
    T& operator[](UPInt i) { return Data[i]; }
    T* Data;
    UPInt Size;
    UPInt Policy;
};

template <class T>
struct List
{
    void Remove(T* node)
    {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
    }
    void BringToFront(T* node)
    {
        Remove(node);
        PushFront(node);
    }
    void PushFront(T* node)
    {
        node->pNext = pNext;
        node->pPrev = reinterpret_cast<T*>(this);
        pNext->pPrev = node;
        pNext = node;
    }

    T* pPrev;
    T* pNext;
};

template <class T>
struct List2
{
    T Root;
};

class GlyphQueue
{
public:
    enum { MaxSlotFailures = 16 };

    GlyphNode* findSpaceInSlots(unsigned w, unsigned h);
    void MergeEmptySlots();

private:
    void releaseSlot(GlyphSlot* slot);
    void splitSlot(GlyphSlot* slot, unsigned w);
    void splitGlyph(GlyphSlot* slot, bool left, unsigned w);
    GlyphNode* packGlyph(unsigned w, unsigned h, GlyphNode* root);

    unsigned MinSlotSpace;
    unsigned FirstTexture;
    unsigned NumTextures;
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned MaxSlotHeight;
    unsigned NumBandsInTexture;
    bool FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
    List<GlyphSlot> SlotQueue;
    unsigned SlotQueueSize;
    List2<GlyphSlot> ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, 75> Bands;
    void* GlyphHTable;
    unsigned NumUsedBands;
};

// src: PC_PDB_2019 0x1424746a0
void GlyphQueue::MergeEmptySlots()
{
    for (UPInt i = 0; i < NumUsedBands; ++i)
    {
        GlyphBand& band = Bands[i];
        GlyphSlot* slot = band.Slots.pNextBand;
        while (slot != &band.Slots)
        {
            GlyphSlot* next = slot->pNextBand;
            if (next == &band.Slots)
                break;
            if ((UPInt(slot->pRoot->pNext) | UPInt(slot->pRoot->pNex2) |
                 UPInt(next->pRoot->pNext) | UPInt(next->pRoot->pNex2)) == 0)
            {
                releaseSlot(slot);
                releaseSlot(next);
                unsigned w = slot->w + next->w;
                Glyphs.Free(next->pRoot);
                next->pPrev->pNext = next->pNext;
                next->pNext->pPrev = next->pPrev;
                SlotQueueSize--;
                if ((next->TextureId & GlyphSlot::FullFlag) == 0)
                {
                    next->pPrev2->pNext2 = next->pNext2;
                    next->pNext2->pPrev2 = next->pPrev2;
                }
                next->pPrevBand->pNextBand = next->pNextBand;
                next->pNextBand->pPrevBand = next->pPrevBand;
                Slots.Free(next);
                slot->w = UInt16(w);
                slot->pRoot->mRect.x = slot->x;
                slot->pRoot->mRect.y = slot->pBand->y;
                slot->pRoot->mRect.w = UInt16(w);
                slot->pRoot->mRect.h = slot->pBand->h;
                SlotQueue.BringToFront(slot);
            }
            else
            {
                slot = next;
            }
        }
    }
}
}
}
}   // namespace f4m_1424746a0

// @f4 0x142474860
// Scaleform::Render::GlyphQueue::PinSlot   render_glyphqueue.cpp:98
namespace f4m_142474870 {
struct Record_142474870
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
};
void Render_GlyphQueue_PinSlot(Record_142474870* record)
{
    ++record->unk48;
}
}   // namespace f4m_142474870

// @f4 0x142474870
// Scaleform::Render::GlyphQueue::PrintMemStats   render_glyphqueue.cpp:989
namespace f4m_142474880 {
// Does nothing (an empty override or callback).
void Render_GlyphQueue_PrintMemStats()
{
}
}   // namespace f4m_142474880

// @f4 0x142474880
// Scaleform::List2<Scaleform::Render::GlyphSlot,Scaleform::Render::GlyphSlot_Band>::PushBack   sf_list.h:393
namespace f4m_142474890 {
uint64_t Scaleform_List2_PushBack(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2 + 0x20) = arg1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value4 + 0x20) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return value4;
}
}   // namespace f4m_142474890

// @f4 0x1424748a0
// Scaleform::List<Scaleform::Render::GlyphSlot,Scaleform::Render::GlyphSlot>::PushBack   sf_list.h:170
namespace f4m_1424748b0 {
struct ListNode_1424748b0 {
    ListNode_1424748b0* next;
    ListNode_1424748b0* prev;
};

void Scaleform_List_PushBack(ListNode_1424748b0* node, ListNode_1424748b0* other)
{
    ListNode_1424748b0* next = node->next;

    other->prev = node;
    other->next = next;

    next = node->next;
    next->prev = other;
    node->next = other;
}
}   // namespace f4m_1424748b0

// @f4 0x1424748c0
// Scaleform::List<Scaleform::Render::TextNotifier,Scaleform::Render::TextNotifier>::PushBack   sf_list.h:170
namespace f4m_1424748d0 {
struct ListNode_1424748d0 {
    ListNode_1424748d0* next;
    ListNode_1424748d0* prev;
};

void Scaleform_List_PushBack_2(ListNode_1424748d0* node, ListNode_1424748d0* other)
{
    ListNode_1424748d0* next = node->next;

    other->prev = node;
    other->next = next;

    next = node->next;
    next->prev = other;
    node->next = other;
}
}   // namespace f4m_1424748d0

// @f4 0x1424748e0
// Scaleform::List2<Scaleform::Render::GlyphSlot,Scaleform::Render::GlyphSlot_Active>::PushFront   sf_list.h:385
namespace f4m_1424748f0 {
uint64_t Scaleform_List2_PushFront(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(arg2 + 0x28) = arg1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x30) = value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value4 + 0x28) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = arg2;
    return value4;
}
}   // namespace f4m_1424748f0

// @f4 0x142474900
// Scaleform::List<Scaleform::Render::GlyphSlot,Scaleform::Render::GlyphSlot>::PushFront   sf_list.h:162
namespace f4m_142474910 {
uint64_t Scaleform_List_PushFront(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(value4) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    return value4;
}
}   // namespace f4m_142474910

// @f4 0x142474920
// Scaleform::Hash<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash,Scaleform::AllocatorLH<Scaleform::Render::GlyphParamHash,75>,Scaleform::HashNode<Scal   sf_hash.h:1307
namespace f4m_142474930 {
void Scaleform_HashSetBase_RemoveAlt();

void Scaleform_Hash_Remove(void)
{
    Scaleform_HashSetBase_RemoveAlt();
    return;
}
}   // namespace f4m_142474930

// @f4 0x142474930
// Scaleform::List2<Scaleform::Render::GlyphSlot,Scaleform::Render::GlyphSlot_Active>::Remove   sf_list.h:419
namespace f4m_142474940 {
void Scaleform_List2_Remove(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1 + 0x30) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    *reinterpret_cast<uint64_t*>(value4 + 0x28) = value5;
}
}   // namespace f4m_142474940

// @f4 0x142474950
// Scaleform::List2<Scaleform::Render::GlyphSlot,Scaleform::Render::GlyphSlot_Band>::Remove   sf_list.h:419
namespace f4m_142474960 {
struct Node_142474960 {
    char pad[0x18];
    Node_142474960* prev;   // 0x18
    Node_142474960* next;   // 0x20
};

void Scaleform_List2_Remove_2(Node_142474960* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
}
}   // namespace f4m_142474960

// @f4 0x142474970
// Scaleform::List<Scaleform::Render::GlyphSlot,Scaleform::Render::GlyphSlot>::Remove   sf_list.h:178
namespace f4m_142474980 {
void Scaleform_List_Remove(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value4) = value5;
}
}   // namespace f4m_142474980

// @f4 0x142474990
// Scaleform::ListNode<Scaleform::Render::TextNotifier>::RemoveNode   sf_list.h:49
namespace f4m_1424749a0 {
struct ListLink
{
    ListLink* previous;
    ListLink* next;
};

void Scaleform_ListNode_RemoveNode(ListLink* link)
{
    link->previous->next = link->next;
    link->next->previous = link->previous;

    ListLink* const detached = reinterpret_cast<ListLink*>(~uintptr_t(0));
    link->previous = detached;
    link->next = detached;
}
}   // namespace f4m_1424749a0

// @f4 0x1424749c0
// Scaleform::Render::GlyphQueue::RemoveNotifier   render_glyphqueue.cpp:750
namespace f4m_1424749d0 {
struct ListNode_1424749d0
{
    ListNode_1424749d0* prev;   
    ListNode_1424749d0* next;   
};

struct ListOwner_1424749d0
{
    uint8_t unk00[0x130];                       
    ListNode_1424749d0* head;                   
};

void Render_GlyphQueue_RemoveNotifier(ListOwner_1424749d0* owner, ListNode_1424749d0* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = (ListNode_1424749d0*)-1;
    node->next = (ListNode_1424749d0*)-1;
    node->prev = owner->head;
    owner->head = node;
}
}   // namespace f4m_1424749d0

// @f4 0x142474a00
// Scaleform::ArrayUnsafeBase<Scaleform::Render::GlyphBand,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphBand,75> >::Reserve   sf_arrayunsafe.h:98
namespace f4m_142474a10 {
// src: PC_PDB_2019 0x142474a10
namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11();
    virtual void Free(void* p);                                                                    // slot 12 (+0x60)
    virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

namespace Scaleform {

namespace Render { struct GlyphBand { char data[0x70]; }; }

template <class T, int SID> struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, unsigned __int64 size, const char*, unsigned)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, class Allocator> class ArrayUnsafeBase
{
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void Reserve(unsigned __int64 cap, unsigned __int64 extraTail);
};

template <>
void ArrayUnsafeBase<Render::GlyphBand, AllocatorLH_POD<Render::GlyphBand, 75> >::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
{
    if (cap > Policy)
    {
        AllocatorLH_POD<Render::GlyphBand, 75>::Free(Data);
        Policy = cap + extraTail;
        Data = Policy ? (Render::GlyphBand*)AllocatorLH_POD<Render::GlyphBand, 75>::Alloc(this, Policy * sizeof(Render::GlyphBand), 0, 0) : 0;
    }
    Size = 0;
}

}
}   // namespace f4m_142474a10

// @f4 0x142474ab0
// Scaleform::ArrayUnsafeBase<Scaleform::Render::GlyphBand,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphBand,75> >::Resize   sf_arrayunsafe.h:122
namespace f4m_142474ac0 {
struct ArrayEntry;
struct EntryBuffer
{
    ArrayEntry* entries;
    size_t count;
    size_t capacity;
};

void Scaleform_ArrayUnsafeBase_Reserve(EntryBuffer* buffer, size_t required, size_t spareCapacity);

void Scaleform_ArrayUnsafeBase_Resize(EntryBuffer* buffer, size_t count, size_t spareCapacity)
{
    Scaleform_ArrayUnsafeBase_Reserve(buffer, count, spareCapacity);
    buffer->count = count;
}
}   // namespace f4m_142474ac0

// @f4 0x142474bd0
// Scaleform::Render::GlyphQueue::UnpinAllSlots   render_glyphqueue.cpp:806
namespace f4m_142474be0 {
uint64_t Render_Fence_Release(uint64_t);
uint64_t Render_FenceImpl_WaitFence(uint64_t, uint32_t);

void Render_GlyphQueue_UnpinAllSlots(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value101 == arg1 + 0x48) {
        return;
    } else {
        uint64_t loopValue1 = value101;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x60);
            *reinterpret_cast<uint32_t*>(loopValue1 + 0x48) = 0;
            if (!(value321 == 0)) {
                const uint8_t value441 = *reinterpret_cast<const uint8_t*>(value321 + 0xa);
                if (!(value441 == static_cast<uint8_t>(0))) {
                    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value321);
                    if (!(value501 == 0)) {
                        Render_FenceImpl_WaitFence(value501, 1);
                    }
                }
            }
            const uint64_t value681 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x60);
            if (!(value681 == 0)) {
                Render_Fence_Release(value681);
            }
            *reinterpret_cast<uint64_t*>(loopValue1 + 0x60) = static_cast<uint64_t>(0);
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x8);
            loopValue1 = value861;
            if (loopValue1 != arg1 + 0x48) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_142474be0

// @f4 0x142474c40
// Scaleform::Render::GlyphQueue::UnpinSlot   render_glyphqueue.cpp:103
namespace f4m_142474c50 {
struct Resource {
    uint8_t unk00[8];
};

struct ResourceRef {
    Resource* resource;     // +0
    uint16_t useCount;      // +8
    uint8_t active;         // +0xa
};

struct ResourceHolder {
    ResourceRef* current;   // +0
};

struct ResourceManager {
    uint8_t pad00[0x48];
    int32_t pending;        // +0x48
    uint8_t pad4c[0x60 - 0x4c];
    ResourceRef* current;   // +0x60
};

bool Render_FenceImpl_IsPending(Resource* resource, uint32_t mode);
bool Render_FenceImpl_op_greater(Resource* resource, Resource* other);
void Render_Fence_Release(ResourceRef* ref);

void Render_GlyphQueue_UnpinSlot(ResourceManager* self, ResourceRef* ref)
{
    if (ref && ref->active && ref->resource && Render_FenceImpl_IsPending(ref->resource, 1)) {
        bool replace = true;
        if (self->current) {
            if (!ref->resource)
                replace = false;
            else if (self->current->resource && !Render_FenceImpl_op_greater(ref->resource, self->current->resource))
                replace = false;
        }
        if (replace) {
            ++ref->useCount;
            if (self->current)
                Render_Fence_Release(self->current);
            self->current = ref;
        }
    }
    --self->pending;
}
}   // namespace f4m_142474c50

// @f4 0x142474ef0
// Scaleform::ListAllocBase<Scaleform::Render::GlyphNode,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphNode,75> >::allocate   sf_listalloc.h:156
namespace f4m_142474f00 {
// The engine's allocation service.  src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// One node of the 0x40-byte object pool.  src: reasoned name
struct PoolNode {
    unsigned char data[0x40];
};

// One 0x1fc8-byte block holding 0x7f nodes and the link to the next block.
// src: reasoned name
struct PoolBlock {
    unsigned char nodes[0x1fc0];
    PoolBlock* next;  // 0x1fc0
};

// The pool: the block chain, the next free index, the recycled node list and
// the allocator slot.  src: reasoned name
struct Pool {
    PoolBlock* first;    // 0x00
    PoolBlock* last;     // 0x08
    uint32_t index;      // 0x10
    unsigned char pad14[4];
    PoolNode* freeList;  // 0x18
    void* allocatorSlot; // 0x20
};

// Allocates through the service's allocation slot.  src: reasoned name
typedef void* (*AllocateFn)(void* service, void* slot, uint32_t size, uint32_t* flags);

// Hands out one 0x40-byte node, growing the block chain when the pool is full.
// src: reasoned name
PoolNode* Scaleform_ListAllocBase_allocate(Pool* self)
{
    if (self->freeList != NULL) {
        PoolNode* node = self->freeList;
        self->freeList = *(PoolNode**)node;
        return node;
    }

    if (self->index < 0x7f) {
        PoolNode* node = (PoolNode*)((char*)self->last + self->index * sizeof(PoolNode));
        ++self->index;
        return node;
    }

    uint32_t flags = 0x4b;
    void* service = Scaleform_Memory_pGlobalHeap;
    PoolBlock* block = (PoolBlock*)((AllocateFn)(*(void***)service)[14])(
        service, self->allocatorSlot, 0x1fc8, &flags);
    block->next = NULL;

    if (self->last != NULL)
        self->last->next = block;
    else
        self->first = block;
    self->last = block;
    self->index = 1;
    return (PoolNode*)block;
}
}   // namespace f4m_142474f00

// @f4 0x142474f90
// Scaleform::ListAllocBase<Scaleform::Render::GlyphSlot,127,Scaleform::AllocatorLH_POD<Scaleform::Render::GlyphSlot,75> >::allocate   sf_listalloc.h:156
namespace f4m_142474fa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    Object5* m8; // +0x8
    unsigned int m10; // +0x10
    uint8_t pad14[0x4];
    Object2* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object4* vf14(void*, int, void*);
};

struct Object4
{
    uint8_t pad0[0x3398];
    void* m3398; // +0x3398
};

struct Object5
{
    uint8_t pad0[0x3398];
    void* m3398; // +0x3398
};

extern Object3* Scaleform_Memory_pGlobalHeap;

void* Scaleform_ListAllocBase_allocate_3(Object* apArg1)
{
    int tmp;
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        apArg1->m18 = (Object2*)apArg1->m18->m0;
        return value;
    }
    if (apArg1->m10 < 0x7f)
    {
        void* value2 = (uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg1->m10) * 0x68);
        apArg1->m10 = apArg1->m10 + 1;
        return value2;
    }
    void* value4 = apArg1->m20;
    tmp = 0x4b;
    Object4* result = (Object4*)(Scaleform_Memory_pGlobalHeap->vf14(value4, 0x33a0, &tmp));
    result->m3398 = 0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->m3398 = result;
        apArg1->m8 = (Object5*)result;
        (&apArg1->m10)[0] = 1;
        return result;
    }
    apArg1->m0 = result;
    apArg1->m8 = (Object5*)result;
    apArg1->m10 = 1;
    return result;
}
}   // namespace f4m_142474fa0

// @f4 0x142475030
// Scaleform::ListAllocBase<Scaleform::Render::TextNotifier,127,Scaleform::AllocatorLH_POD<Scaleform::Render::TextNotifier,75> >::allocate   sf_listalloc.h:156
namespace f4m_142475040 {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const void* info); // +0x70
};

namespace Render
{

struct TextNotifier
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

} // namespace Render

template <class T, int SID>
struct AllocatorLH_POD
{
};

template <class T, int Size, class Allocator>
class ListAllocBase
{
public:
    struct NodeType
    {
        NodeType* pNext;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
    };

    struct PageType
    {
        T Data[Size];
        PageType* pNext;
    };

    PageType* FirstPage;
    PageType* LastPage;
    unsigned int NumElementsInPage;
    NodeType* FirstEmptySlot;
    void* pHeapOrPtr;

private:
    T* allocate();
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x142475040
template <>
Scaleform::Render::TextNotifier*
Scaleform::ListAllocBase<
    Scaleform::Render::TextNotifier,
    127,
    Scaleform::AllocatorLH_POD<Scaleform::Render::TextNotifier, 75> >::allocate()
{
    if (FirstEmptySlot)
    {
        Scaleform::Render::TextNotifier* ptr = reinterpret_cast<Scaleform::Render::TextNotifier*>(FirstEmptySlot);
        FirstEmptySlot = FirstEmptySlot->pNext;
        return ptr;
    }

    if (NumElementsInPage < 127)
    {
        return &LastPage->Data[NumElementsInPage++];
    }

    uint32_t statId = 75;
    PageType* page = static_cast<PageType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pHeapOrPtr, sizeof(PageType), &statId));
    page->pNext = 0;
    if (LastPage)
    {
        LastPage->pNext = page;
    }
    else
    {
        FirstPage = page;
    }
    LastPage = page;
    NumElementsInPage = 1;
    return &page->Data[0];
}
}   // namespace f4m_142475040

// @f4 0x1424750d0
// Scaleform::Render::GlyphQueue::allocateNewSlot   render_glyphqueue.cpp:360
namespace f4m_1424750e0 {
// src: PC_PDB_2019 0x1424750e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    // src: PDB 1.10.155 (Destruct)
    template <class Item, int Id>
    struct AllocatorLH_POD
    {
        static void Destruct(Item*) {}
    };

    // src: PDB 1.10.155 (members, Free)
    template <class Item, int PerPage, class Heap>
    class ListAllocBase
    {
    public:
        struct PageType;
        struct NodeType
        {
            NodeType* pNext;
        };

        void Free(Item* element)
        {
            Heap::Destruct(element);
            // a freed element becomes the head of the free list
            NodeType* node = (NodeType*)element;
            node->pNext = FirstEmptySlot;
            FirstEmptySlot = node;
        }

        PageType* FirstPage;
        PageType* LastPage;
        unsigned int NumElementsInPage;
        NodeType* FirstEmptySlot;
        void* pHeapOrPtr;
    };

    template <class Item, int PerPage, int Id>
    class ListAllocLH_POD : public ListAllocBase<Item, PerPage, AllocatorLH_POD<Item, Id> >
    {
    };

    // src: PDB 1.10.155 (member, PushBack)
    template <class Item, class Link>
    class List
    {
    public:
        void PushBack(Item* element)
        {
            element->pPrev = Root.pPrev;
            element->pNext = reinterpret_cast<Item*>(&Root);
            Root.pPrev->pNext = element;
            Root.pPrev = element;
        }

        ListNode<Link> Root;
    };

    // src: PDB 1.10.155 (member, link helpers, Clear, PushFront, PushBack)
    template <class Item, class Links>
    class List2
    {
    public:
        static Item* GetPrev(Item* element) { return Links::GetPrev(element); }
        static Item* GetNext(Item* element) { return Links::GetNext(element); }

        void Clear()
        {
            Links::SetPrev(&Root, &Root);
            Links::SetNext(&Root, &Root);
        }

        void PushBack(Item* element)
        {
            Links::SetPrev(element, GetPrev(&Root));
            Links::SetNext(element, &Root);
            Links::SetNext(GetPrev(&Root), element);
            Links::SetPrev(&Root, element);
        }

        void PushFront(Item* element)
        {
            Links::SetNext(element, GetNext(&Root));
            Links::SetPrev(element, &Root);
            Links::SetPrev(GetNext(&Root), element);
            Links::SetNext(&Root, element);
        }

        Item Root;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Item, int Id>
    class ArrayUnsafeLH_POD
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        Item& operator[](unsigned __int64 index) { return Data[index]; }

        Item* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x8];
    };

    namespace Render
    {
        class Font;
        struct GlyphSlot;
        struct GlyphBand;

        // src: PDB 1.10.155 (members, constructor)
        struct GlyphRect
        {
            GlyphRect(unsigned int left, unsigned int top, unsigned int width, unsigned int height)
                : x((unsigned short)left), y((unsigned short)top), w((unsigned short)width), h((unsigned short)height)
            {
            }

            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        };

        // src: PDB 1.10.155 (member, size)
        struct GlyphParam
        {
            Font* pFont;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (members)
        struct GlyphNode
        {
            GlyphParam Param;
            GlyphSlot* pSlot;
            GlyphNode* pNext;
            GlyphNode* pNex2;
            GlyphRect mRect;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (base, members, flag)
        struct GlyphSlot : public ListNode<GlyphSlot>
        {
            enum
            {
                FullFlag = 0x8000
            };

            GlyphNode* pRoot;
            GlyphSlot* pPrevInBand;
            GlyphSlot* pNextInBand;
            GlyphSlot* pPrevActive;
            GlyphSlot* pNextActive;
            GlyphBand* pBand;
            unsigned short TextureId;
            unsigned short x;
            unsigned short w;
            unsigned short Failures;
            unsigned int PinCount;
            uint64_t unknown050[0x3];
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Band
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevInBand = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextInBand = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevInBand; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextInBand; }
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Active
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevActive = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextActive = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevActive; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextActive; }
        };

        // src: PDB 1.10.155 (members)
        struct GlyphBand
        {
            unsigned short TextureId;
            unsigned short y;
            unsigned short h;
            unsigned short RightSpace;
            List2<GlyphSlot, GlyphSlot_Band> Slots;
        };

        // src: PDB 1.10.155 (members, initNewSlot, packGlyph, allocateNewSlot)
        class GlyphQueue
        {
        private:
            GlyphSlot* initNewSlot(GlyphBand* band, unsigned int x, unsigned int w);
            GlyphNode* packGlyph(unsigned int w, unsigned int h, GlyphSlot* slot);
            GlyphNode* allocateNewSlot(unsigned int w, unsigned int h);

            unsigned int MinSlotSpace;
            unsigned int FirstTexture;
            unsigned int NumTextures;
            unsigned int TextureWidth;
            unsigned int TextureHeight;
            unsigned int MaxSlotHeight;
            unsigned int NumBandsInTexture;
            bool FenceWaitOnFullCache;
            ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
            List<GlyphSlot, GlyphSlot> SlotQueue;
            unsigned int SlotQueueSize;
            List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
            ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
            ArrayUnsafeLH_POD<GlyphBand, 75> Bands;
            uint8_t unknown108[0x8];
            unsigned int NumUsedBands;
        };

        GlyphNode* GlyphQueue::allocateNewSlot(unsigned int w, unsigned int h)
        {
            // open the next band when the last one has no room left on its right
            if (NumUsedBands == 0 || Bands[NumUsedBands - 1].RightSpace < w)
            {
                if (NumUsedBands < Bands.GetSize())
                {
                    unsigned int row = NumUsedBands % NumBandsInTexture;
                    GlyphBand& opened = Bands[NumUsedBands];
                    opened.TextureId = (unsigned short)(FirstTexture + NumUsedBands / NumBandsInTexture);
                    opened.y = (unsigned short)(row * MaxSlotHeight);
                    opened.h = (unsigned short)(row + 1 == NumBandsInTexture ? TextureHeight - opened.y
                                                                                       : MaxSlotHeight);
                    opened.RightSpace = (unsigned short)TextureWidth;
                    opened.Slots.Clear();
                    ++NumUsedBands;
                }
            }

            // a new slot in the free space of the last band; a remainder under twice the width joins it
            GlyphBand& last = Bands[NumUsedBands - 1];
            if (w <= last.RightSpace)
            {
                unsigned int rest = last.RightSpace - w;
                unsigned int width = rest < w ? last.RightSpace : w;
                GlyphSlot* slot = initNewSlot(&last, TextureWidth - last.RightSpace, width);
                last.RightSpace = (unsigned short)(last.RightSpace - slot->w);
                SlotQueue.PushBack(slot);
                SlotQueueSize++;
                last.Slots.PushBack(slot);
                ActiveSlots.PushFront(slot);
                return packGlyph(w, h, slot);
            }
            return 0;
        }
    }
}
}   // namespace f4m_1424750e0

// @f4 0x142475270
// Scaleform::Render::GlyphQueue::computeGlyphArea   render_glyphqueue.cpp:820
namespace f4m_142475280 {
struct BlkNode {
    uint64_t field0;
    uint8_t pad08[0x18];
    BlkNode* child;
    BlkNode* next;
    uint8_t pad30[4];
    uint16_t field34;
    uint16_t field36;
};

void Render_GlyphQueue_computeGlyphArea(void* ctx, BlkNode* node, int* acc)
{
    if (!node)
        return;

    BlkNode* cur = node;
    do {
        if (cur->field0)
            *acc += (int)cur->field36 * (int)cur->field34;
        Render_GlyphQueue_computeGlyphArea(ctx, cur->child, acc);
        cur = cur->next;
    } while (cur);
}
}   // namespace f4m_142475280

// @f4 0x1424752d0
// Scaleform::Render::GlyphQueue::evictOldSlot   render_glyphqueue.cpp:711
namespace f4m_1424752e0 {
struct Provider_1424752e0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

struct Owner_1424752e0
{
    char pad00[0x140];
    Provider_1424752e0* provider;     // 0x140

    void* Render_GlyphQueue_evictOldSlot(uint32_t a, uint32_t b);
};

void* Render_GlyphQueue_evictOldSlot_2(Owner_1424752e0* self, uint32_t a, uint32_t b, uint32_t flag);

void* Owner_1424752e0::Render_GlyphQueue_evictOldSlot(uint32_t a, uint32_t b)
{
    provider->Slot2();
    void* result = Render_GlyphQueue_evictOldSlot_2(this, a, b, 0);
    if (!result)
    {
        provider->Slot3();
        result = Render_GlyphQueue_evictOldSlot_2(this, a, b, 1);
    }
    return result;
}
}   // namespace f4m_1424752e0

// @f4 0x142475340
// Scaleform::Render::GlyphQueue::evictOldSlot   render_glyphqueue.cpp:610
namespace f4m_142475350 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphQueue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142475350
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
    inline static       ValueType* GetPrev(      ValueType* p) { return (ValueType*)p->pPrev; }
    inline static       ValueType* GetNext(      ValueType* p) { return (ValueType*)p->pNext; }
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
    inline static const ValueType* GetPrev(const ValueType* self) { return Accessor::GetPrev(self); }
    inline static       ValueType* GetNext(ValueType* self)       { return Accessor::GetNext(self); }
    bool IsLast (const ValueType* p) const { return p == GetPrev(&Root); }
    bool IsNull (const ValueType* p) const { return p == &Root; }
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
}}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
    friend class RenderSync;
public:
    bool IsPending(FenceType waitType) const;
    void WaitFence(FenceType waitType) const;
};
class Fence
{
public:
    bool IsPending(FenceType waitType) const { return ( HasData && Data ) ? Data->IsPending(waitType) : false; }
    void WaitFence(FenceType waitType) const { if ( HasData && Data ) Data->WaitFence(waitType); }
    void Release();
private:
    union
    {
        FenceImpl* Data;
        RenderSync*  RSContext;
    };
    UInt16 RefCount;
    UInt8  HasData;
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphNode;
struct GlyphBand;
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Band
{
static const GlyphSlot* GetPrev(const GlyphSlot* self) { return self->pPrevInBand; }
static       GlyphSlot* GetNext(GlyphSlot* self)       { return self->pNextInBand; }
};
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
};
struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y,h;
    UInt16 RightSpace;
    List2<GlyphSlot, GlyphSlot_Band> Slots;
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
    static bool IsPinned(GlyphSlot* slot, bool waitOn = false)
    {
        if ( slot->PinCount > 0 )
            return true;
        if ( waitOn && slot->SlotFence )
            slot->SlotFence->WaitFence(FenceType_Fragment);
        else if (slot->SlotFence && slot->SlotFence->IsPending(FenceType_Fragment))
            return true;
        slot->SlotFence.Clear();
        return false;
    }
private:
    GlyphNode*          packGlyph(unsigned w, unsigned h, GlyphSlot* slot);
    bool                checkDistance(GlyphSlot* slot) const;
    GlyphSlot*          mergeSlotWithNeighbor(GlyphSlot* slot);
    void                mergeSlots(GlyphSlot* from, GlyphSlot* to, unsigned w);
    GlyphNode*          evictOldSlot(unsigned w, unsigned h, unsigned pass);
    void                releaseSlot(GlyphSlot* slot);
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    bool                                        FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
};
}}
namespace Scaleform { namespace Render {
bool GlyphQueue::checkDistance(GlyphSlot* slot) const
{
    GlyphSlot* slot1 = slot;
    GlyphSlot* slot2 = slot;
    for(;;)
    {
        if (SlotQueue.IsNull(slot1))
            return true;
        if (SlotQueue.IsNull(slot2))
            break;
        slot1 = SlotQueue.GetPrev(slot1);
        slot2 = SlotQueue.GetNext(slot2);
    }
    return false;
}
GlyphNode* GlyphQueue::evictOldSlot(unsigned w, unsigned h, unsigned pass)
{
    GlyphSlot* slot = SlotQueue.GetFirst();
    unsigned i;
    unsigned queueLimit = pass ? SlotQueueSize : (SlotQueueSize / 2);
    for (i = 0; i <= queueLimit && !SlotQueue.IsNull(slot); ++i)
    {
        if (!IsPinned(slot, FenceWaitOnFullCache))
        {
            if (unsigned(slot->w) >= w)
            {
                releaseSlot(slot);
                return packGlyph(w, h, slot);
            }
            else
            {
                GlyphSlot* mergedWith = mergeSlotWithNeighbor(slot);
                if (mergedWith)
                {
                    if (mergedWith->pRoot->mRect.w >= w)
                    {
                        return packGlyph(w, h, mergedWith);
                    }
                    break;
                }
            }
        }
        slot = SlotQueue.GetNext(slot);
    }
    slot = SlotQueue.GetFirst();
    while (!SlotQueue.IsNull(slot))
    {
        if (!IsPinned(slot, FenceWaitOnFullCache))
        {
            unsigned w2 = 0;
            GlyphSlot* to = slot;
            GlyphBand* band = slot->pBand;
            while (!band->Slots.IsNull(to) && !IsPinned(to, FenceWaitOnFullCache))
            {
                bool canContinue = (pass == 0) ? checkDistance(to) : true;
                if (to != slot && !canContinue)
                    break;
                if (to->w >= w)
                {
                    releaseSlot(to);
                    return packGlyph(w, h, to);
                }
                w2 += to->w;
                if (band->RightSpace &&
                    band->Slots.IsLast(to) &&
                    w2 + band->RightSpace >= w)
                {
                    w2 += band->RightSpace;
                    band->RightSpace = 0;
                }
                if (w2 >= w)
                {
                    mergeSlots(slot, to, w2);
                    return packGlyph(w, h, slot);
                }
                to = band->Slots.GetNext(to);
            }
        }
        slot = SlotQueue.GetNext(slot);
    }
    return 0;
}
}}
}   // namespace f4m_142475350

// @f4 0x142475650
// Scaleform::Render::GlyphQueue::findFontInSlot   render_glyphqueue.cpp:924
namespace f4m_142475660 {
struct NodeKey;

struct TreeNode
{
    const NodeKey* key;
    std::aligned_storage<0x18, 8>::type nodeState;
    TreeNode* firstChild;
    TreeNode* nextSibling;
};

TreeNode* Render_GlyphQueue_findFontInSlot(TreeNode* node, const NodeKey* key)
{
    while (node)
    {
        if (node->key == key)
        {
            return node;
        }
        TreeNode* match = Render_GlyphQueue_findFontInSlot(node->firstChild, key);
        if (match)
        {
            return match;
        }
        node = node->nextSibling;
    }
    return 0;
}
}   // namespace f4m_142475660

// @f4 0x1424756a0
// Scaleform::Render::GlyphQueue::findSpaceInSlots   render_glyphqueue.cpp:285
namespace f4m_1424756b0 {
namespace Scaleform
{
typedef unsigned short UInt16;

namespace Render
{
class Font;
struct GlyphSlot;
struct GlyphBand;

struct GlyphParam
{
    Font* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
    UInt16 Outline;
};

struct GlyphRect
{
    UInt16 x, y, w, h;
};

template <class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<short> Origin;
    float Scale;
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y;
    UInt16 h;
    UInt16 RightSpace;
};

struct GlyphSlot
{
    enum { FullFlag = 0x8000 };

    GlyphSlot* pPrev;
    GlyphSlot* pNext;
    GlyphNode* pRoot;
    GlyphSlot* pPrevQueue;
    GlyphSlot* pNextQueue;
    GlyphSlot* pPrev2;
    GlyphSlot* pNext2;
    GlyphBand* pBand;
    UInt16 TextureId;
    UInt16 x;
    UInt16 w;
    UInt16 Failures;
};

template <class T, int PageSize, int SID>
struct ListAllocLH_POD
{
    struct Page;
    Page* pFirstPage;
    Page* pLastPage;
    unsigned NumElementsInPage;
    T* pFirstEmptySlot;
    void* pHeap;
};

template <class T>
struct List
{
    T* pPrev;
    T* pNext;
};

template <class T>
struct List2
{
    T Root;
};

class GlyphQueue
{
public:
    enum { MaxSlotFailures = 16 };

    GlyphNode* findSpaceInSlots(unsigned w, unsigned h);

private:
    void splitSlot(GlyphSlot* slot, unsigned w);
    void splitGlyph(GlyphSlot* slot, bool left, unsigned w);
    GlyphNode* packGlyph(unsigned w, unsigned h, GlyphNode* root);

    unsigned MinSlotSpace;
    unsigned FirstTexture;
    unsigned NumTextures;
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned MaxSlotHeight;
    unsigned NumBandsInTexture;
    bool FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
    List<GlyphSlot> SlotQueue;
    unsigned SlotQueueSize;
    List2<GlyphSlot> ActiveSlots;
};

// src: PC_PDB_2019 0x1424756b0
GlyphNode* GlyphQueue::findSpaceInSlots(unsigned w, unsigned h)
{
    GlyphSlot* slot = ActiveSlots.Root.pNext2;
    while (slot != &ActiveSlots.Root)
    {
        GlyphSlot* next = slot->pNext2;
        GlyphNode* root = slot->pRoot;
        if (root->Param.pFont == 0 && slot->w > 2 * w)
        {
            if (root->pNext == 0)
            {
                if (root->pNex2 == 0)
                    splitSlot(slot, w);
            }
            else if (root->pNex2 == 0 && root->mRect.h == slot->pBand->h && root->mRect.w > w)
            {
                bool left = root->mRect.x == slot->x;
                bool right = root->mRect.x + root->mRect.w == slot->x + slot->w;
                if (left != right)
                    splitGlyph(slot, left, w);
            }
        }
        GlyphNode* node = packGlyph(w, h, slot->pRoot);
        if (node == 0)
            slot->Failures++;
        if (slot->Failures > MaxSlotFailures)
        {
            slot->pPrev2->pNext2 = slot->pNext2;
            slot->pNext2->pPrev2 = slot->pPrev2;
            slot->TextureId |= GlyphSlot::FullFlag;
        }
        else if (slot->Failures && node)
        {
            slot->Failures--;
        }
        if (node)
            return node;
        slot = next;
    }
    return 0;
}
}
}
}   // namespace f4m_1424756b0

// @f4 0x142475800
// Scaleform::Render::GlyphQueue::initNewSlot   render_glyphqueue.cpp:331
namespace f4m_142475810 {
struct GlyphSlot;

// A horizontal band of a glyph texture.
struct GlyphBand {
    uint16_t textureId;
    uint16_t y;
    uint16_t h;
};

// A rectangle in a glyph texture.
struct GlyphRect {
    uint16_t x;
    uint16_t y;
    uint16_t w;
    uint16_t h;

    GlyphRect(uint16_t left, uint16_t top, uint16_t width, uint16_t height) : x(left), y(top), w(width), h(height) {}
};

// The glyph a node holds.
struct GlyphParam {
    const void* font;
    const void* glyph;
    uint16_t index;
    uint16_t flags;

    void Clear() {
        font = 0;
        glyph = 0;
        index = 0;
        flags = 0x10;
    }
};

// A node of a slot's packing tree.
struct GlyphNode {
    GlyphParam param;
    GlyphSlot* slot;
    GlyphNode* left;
    GlyphNode* right;
    GlyphRect rect;
    uint32_t origin;
};

// An intrusive list root that points at itself when empty.
struct ListRoot {
    ListRoot* next;
    ListRoot* prev;

    void Init() {
        next = this;
        prev = this;
    }
};

// A run of a band that holds one packing tree.
struct GlyphSlot {
    GlyphSlot* prev;
    GlyphSlot* next;
    GlyphNode* root;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    GlyphBand* band;
    uint16_t textureId;
    uint16_t x;
    uint16_t w;
    uint16_t failures;
    uint32_t pinCount;
    ListRoot glyphs;
    void* unk60;
};

// Paged pools of fixed-size items with a free list.
struct GlyphSlotPool {
    void* unk00;
    uint8_t* page;
    uint32_t pageUsed;
    void* freeList;
    void* heap;

    GlyphSlot* Scaleform_ListAllocBase_allocate_3();
};

struct GlyphNodePool {
    GlyphNode* Scaleform_ListAllocBase_allocate();
};

struct GlyphQueue {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    GlyphSlotPool slots;

    GlyphNodePool* GetNodePool() { return reinterpret_cast<GlyphNodePool*>(reinterpret_cast<uint8_t*>(this) + 0xc8); }

    GlyphSlot* Render_GlyphQueue_initNewSlot(GlyphBand* band, unsigned x, unsigned w);
};

// Takes a new slot of the band with an empty packing tree covering it.
GlyphSlot* GlyphQueue::Render_GlyphQueue_initNewSlot(GlyphBand* band, unsigned x, unsigned w) {
    GlyphSlot* slot = slots.Scaleform_ListAllocBase_allocate_3();
    GlyphNode* root = GetNodePool()->Scaleform_ListAllocBase_allocate();
    slot->band = band;
    slot->root = root;
    slot->textureId = band->textureId;
    slot->x = static_cast<uint16_t>(x);
    slot->w = static_cast<uint16_t>(w);
    slot->failures = 0;
    slot->pinCount = 0;
    slot->glyphs.Init();
    slot->unk60 = 0;
    root->param.Clear();
    root->slot = slot;
    root->left = 0;
    root->right = 0;
    root->rect = GlyphRect(slot->x, band->y, slot->w, band->h);
    root->origin = 0;
    return slot;
}
}   // namespace f4m_142475810

// @f4 0x1424758e0
// Scaleform::Render::GlyphQueue::mergeSlotWithNeighbor   render_glyphqueue.cpp:512
namespace f4m_1424758f0 {
// src: PC_PDB_2019 0x1424758f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    // src: PDB 1.10.155 (Destruct)
    template <class Item, int Id>
    struct AllocatorLH_POD
    {
        static void Destruct(Item*) {}
    };

    // src: PDB 1.10.155 (members, Free)
    template <class Item, int PerPage, class Heap>
    class ListAllocBase
    {
    public:
        struct PageType;
        struct NodeType
        {
            NodeType* pNext;
        };

        void Free(Item* element)
        {
            Heap::Destruct(element);
            // a freed element becomes the head of the free list
            NodeType* node = (NodeType*)element;
            node->pNext = FirstEmptySlot;
            FirstEmptySlot = node;
        }

        PageType* FirstPage;
        PageType* LastPage;
        unsigned int NumElementsInPage;
        NodeType* FirstEmptySlot;
        void* pHeapOrPtr;
    };

    template <class Item, int PerPage, int Id>
    class ListAllocLH_POD : public ListAllocBase<Item, PerPage, AllocatorLH_POD<Item, Id> >
    {
    };

    // src: PDB 1.10.155 (member, Remove)
    template <class Item, class Link>
    class List
    {
    public:
        static void Remove(Item* element)
        {
            element->pPrev->pNext = element->pNext;
            element->pNext->pPrev = element->pPrev;
        }

        ListNode<Link> Root;
    };

    // src: PDB 1.10.155 (member, link helpers, IsNull, Remove, PushFront)
    template <class Item, class Links>
    class List2
    {
    public:
        static Item* GetPrev(Item* element) { return Links::GetPrev(element); }
        static Item* GetNext(Item* element) { return Links::GetNext(element); }

        bool IsNull(const Item* element) const { return element == &Root; }

        static void Remove(Item* element)
        {
            Links::SetNext(GetPrev(element), GetNext(element));
            Links::SetPrev(GetNext(element), GetPrev(element));
        }

        void PushFront(Item* element)
        {
            Links::SetNext(element, GetNext(&Root));
            Links::SetPrev(element, &Root);
            Links::SetPrev(GetNext(&Root), element);
            Links::SetNext(&Root, element);
        }

        Item Root;
    };

    namespace Render
    {
        class Font;
        struct GlyphSlot;
        struct GlyphBand;

        // src: PDB 1.10.155 (members, constructor)
        struct GlyphRect
        {
            GlyphRect(unsigned int left, unsigned int top, unsigned int width, unsigned int height)
                : x((unsigned short)left), y((unsigned short)top), w((unsigned short)width), h((unsigned short)height)
            {
            }

            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        };

        // src: PDB 1.10.155 (member, size)
        struct GlyphParam
        {
            Font* pFont;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (members)
        struct GlyphNode
        {
            GlyphParam Param;
            GlyphSlot* pSlot;
            GlyphNode* pNext;
            GlyphNode* pNex2;
            GlyphRect mRect;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (base, members, flag)
        struct GlyphSlot : public ListNode<GlyphSlot>
        {
            enum
            {
                FullFlag = 0x8000
            };

            GlyphNode* pRoot;
            GlyphSlot* pPrevInBand;
            GlyphSlot* pNextInBand;
            GlyphSlot* pPrevActive;
            GlyphSlot* pNextActive;
            GlyphBand* pBand;
            unsigned short TextureId;
            unsigned short x;
            unsigned short w;
            unsigned short Failures;
            unsigned int PinCount;
            uint64_t unknown050[0x3];
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Band
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevInBand = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextInBand = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevInBand; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextInBand; }
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Active
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevActive = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextActive = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevActive; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextActive; }
        };

        // src: PDB 1.10.155 (members)
        struct GlyphBand
        {
            unsigned short TextureId;
            unsigned short y;
            unsigned short h;
            unsigned short RightSpace;
            List2<GlyphSlot, GlyphSlot_Band> Slots;
        };

        // src: PDB 1.10.155 (members, releaseSlot, mergeSlotWithNeighbor)
        class GlyphQueue
        {
        private:
            void releaseSlot(GlyphSlot* slot);
            GlyphSlot* mergeSlotWithNeighbor(GlyphSlot* slot);

            uint8_t unknown000[0x20];
            ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
            List<GlyphSlot, GlyphSlot> SlotQueue;
            unsigned int SlotQueueSize;
            List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
            ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
        };

        GlyphSlot* GlyphQueue::mergeSlotWithNeighbor(GlyphSlot* slot)
        {
            // prefer the right neighbour in the band, else the left one
            GlyphBand* band = slot->pBand;
            GlyphSlot* neighbour = band->Slots.GetNext(slot);
            bool rightSide = true;
            if (band->Slots.IsNull(neighbour))
            {
                neighbour = band->Slots.GetPrev(slot);
                rightSide = false;
            }

            // merge only into a neighbour no wider than this slot
            if (band->Slots.IsNull(neighbour) || neighbour->w > slot->w)
            {
                return 0;
            }

            GlyphNode* ownGlyph = slot->pRoot;
            GlyphNode* neighbourGlyph = neighbour->pRoot;
            releaseSlot(slot);
            unsigned int left = slot->x;
            unsigned int width = slot->w;
            SlotQueue.Remove(slot);
            SlotQueueSize--;
            if ((slot->TextureId & GlyphSlot::FullFlag) == 0)
            {
                ActiveSlots.Remove(slot);
            }
            band->Slots.Remove(slot);
            Slots.Free(slot);

            // an empty full-height rectangle that touches the freed space can simply grow
            bool joinRect = false;
            if (neighbourGlyph->Param.pFont == 0 && neighbourGlyph->pNex2 == 0 && neighbourGlyph->mRect.h == band->h)
            {
                if (rightSide)
                {
                    joinRect = left + width == unsigned(neighbourGlyph->mRect.x);
                }
                else
                {
                    joinRect = unsigned(neighbourGlyph->mRect.x + neighbourGlyph->mRect.w) == left;
                }
            }
            if (joinRect)
            {
                Glyphs.Free(ownGlyph);
                if (rightSide)
                {
                    neighbourGlyph->mRect.x = (unsigned short)left;
                }
                neighbourGlyph->mRect.w = (unsigned short)(neighbourGlyph->mRect.w + width);
            }
            else
            {
                ownGlyph->pNext = neighbourGlyph;
                ownGlyph->pNex2 = 0;
                ownGlyph->pSlot = neighbour;
                ownGlyph->mRect = GlyphRect(left, band->y, width, band->h);
                neighbour->pRoot = ownGlyph;
            }

            if (rightSide)
            {
                neighbour->x = (unsigned short)left;
            }
            neighbour->w = (unsigned short)(neighbour->w + width);

            if (neighbour->TextureId & GlyphSlot::FullFlag)
            {
                neighbour->Failures = 0;
                neighbour->TextureId &= ~GlyphSlot::FullFlag;
                ActiveSlots.PushFront(neighbour);
            }
            return neighbour;
        }
    }
}
}   // namespace f4m_1424758f0

// @f4 0x142475ab0
// Scaleform::Render::GlyphQueue::mergeSlots   render_glyphqueue.cpp:478
namespace f4m_142475ac0 {
// src: PC_PDB_2019 0x142475ac0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    // src: PDB 1.10.155 (Destruct)
    template <class Item, int Id>
    struct AllocatorLH_POD
    {
        static void Destruct(Item*) {}
    };

    // src: PDB 1.10.155 (members, Free)
    template <class Item, int PerPage, class Heap>
    class ListAllocBase
    {
    public:
        struct PageType;
        struct NodeType
        {
            NodeType* pNext;
        };

        void Free(Item* element)
        {
            Heap::Destruct(element);
            // a freed element becomes the head of the free list
            NodeType* node = (NodeType*)element;
            node->pNext = FirstEmptySlot;
            FirstEmptySlot = node;
        }

        PageType* FirstPage;
        PageType* LastPage;
        unsigned int NumElementsInPage;
        NodeType* FirstEmptySlot;
        void* pHeapOrPtr;
    };

    template <class Item, int PerPage, int Id>
    class ListAllocLH_POD : public ListAllocBase<Item, PerPage, AllocatorLH_POD<Item, Id> >
    {
    };

    // src: PDB 1.10.155 (member, Remove, PushFront, BringToFront)
    template <class Item, class Link>
    class List
    {
    public:
        void PushFront(Item* element)
        {
            element->pNext = Root.pNext;
            element->pPrev = (Item*)&Root;
            Root.pNext->pPrev = element;
            Root.pNext = element;
        }

        void BringToFront(Item* element)
        {
            Remove(element);
            PushFront(element);
        }

        static void Remove(Item* element)
        {
            element->pPrev->pNext = element->pNext;
            element->pNext->pPrev = element->pPrev;
        }

        ListNode<Link> Root;
    };

    // src: PDB 1.10.155 (member, link helpers, IsNull, Remove, PushFront)
    template <class Item, class Links>
    class List2
    {
    public:
        static Item* GetPrev(Item* element) { return Links::GetPrev(element); }
        static Item* GetNext(Item* element) { return Links::GetNext(element); }

        bool IsNull(const Item* element) const { return element == &Root; }

        static void Remove(Item* element)
        {
            Links::SetNext(GetPrev(element), GetNext(element));
            Links::SetPrev(GetNext(element), GetPrev(element));
        }

        void PushFront(Item* element)
        {
            Links::SetNext(element, GetNext(&Root));
            Links::SetPrev(element, &Root);
            Links::SetPrev(GetNext(&Root), element);
            Links::SetNext(&Root, element);
        }

        Item Root;
    };

    namespace Render
    {
        class Font;
        struct GlyphSlot;
        struct GlyphBand;

        // src: PDB 1.10.155 (members, constructor)
        struct GlyphRect
        {
            GlyphRect(unsigned int left, unsigned int top, unsigned int width, unsigned int height)
                : x((unsigned short)left), y((unsigned short)top), w((unsigned short)width), h((unsigned short)height)
            {
            }

            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        };

        // src: PDB 1.10.155 (member, size)
        struct GlyphParam
        {
            Font* pFont;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (members)
        struct GlyphNode
        {
            GlyphParam Param;
            GlyphSlot* pSlot;
            GlyphNode* pNext;
            GlyphNode* pNex2;
            GlyphRect mRect;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (base, members, flag)
        struct GlyphSlot : public ListNode<GlyphSlot>
        {
            enum
            {
                FullFlag = 0x8000
            };

            GlyphNode* pRoot;
            GlyphSlot* pPrevInBand;
            GlyphSlot* pNextInBand;
            GlyphSlot* pPrevActive;
            GlyphSlot* pNextActive;
            GlyphBand* pBand;
            unsigned short TextureId;
            unsigned short x;
            unsigned short w;
            unsigned short Failures;
            unsigned int PinCount;
            uint64_t unknown050[0x3];
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Band
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevInBand = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextInBand = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevInBand; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextInBand; }
        };

        // src: PDB 1.10.155 (link helpers)
        struct GlyphSlot_Active
        {
            static void SetPrev(GlyphSlot* slot, GlyphSlot* other) { slot->pPrevActive = other; }
            static void SetNext(GlyphSlot* slot, GlyphSlot* other) { slot->pNextActive = other; }
            static GlyphSlot* GetPrev(GlyphSlot* slot) { return slot->pPrevActive; }
            static GlyphSlot* GetNext(GlyphSlot* slot) { return slot->pNextActive; }
        };

        // src: PDB 1.10.155 (members)
        struct GlyphBand
        {
            unsigned short TextureId;
            unsigned short y;
            unsigned short h;
            unsigned short RightSpace;
            List2<GlyphSlot, GlyphSlot_Band> Slots;
        };

        // src: PDB 1.10.155 (members, releaseSlot, mergeSlots)
        class GlyphQueue
        {
        private:
            void releaseSlot(GlyphSlot* slot);
            void mergeSlots(GlyphSlot* from, GlyphSlot* to, unsigned int w);

            uint8_t unknown000[0x20];
            ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
            List<GlyphSlot, GlyphSlot> SlotQueue;
            unsigned int SlotQueueSize;
            List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
            ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
        };

        void GlyphQueue::mergeSlots(GlyphSlot* from, GlyphSlot* to, unsigned int w)
        {
            // release every slot from "from" to "to"; all but the first leave the band
            GlyphSlot* current = from;
            GlyphBand* ownBand = current->pBand;
            for (;;)
            {
                GlyphSlot* following = ownBand->Slots.GetNext(current);
                releaseSlot(current);
                if (current != from)
                {
                    Glyphs.Free(current->pRoot);
                    SlotQueue.Remove(current);
                    SlotQueueSize--;
                    if ((current->TextureId & GlyphSlot::FullFlag) == 0)
                        ActiveSlots.Remove(current);
                    ownBand->Slots.Remove(current);
                    Slots.Free(current);
                }
                if (current == to)
                    break;
                current = following;
            }
            // the first slot takes the whole merged width
            from->w = (unsigned short)w;
            from->pRoot->mRect.w = (unsigned short)w;
            SlotQueue.BringToFront(from);
        }
    }
}
}   // namespace f4m_142475ac0

// @f4 0x142475be0
// Scaleform::Render::GlyphQueue::packGlyph   render_glyphqueue.cpp:118
namespace f4m_142475bf0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphQueue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142475bf0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
public:
    T* Alloc(const T& v);
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
}}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
};
class Fence
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphNode;
struct GlyphBand;
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
private:
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    GlyphNode*          packGlyph(unsigned w, unsigned h, GlyphNode* glyph);
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
};
}}
namespace Scaleform { namespace Render {
GlyphNode* GlyphQueue::packGlyph(unsigned w, unsigned h, GlyphNode* glyph)
{
    if (glyph->Param.pFont)
    {
        GlyphNode* newGlyph = 0;
        if (glyph->pNext)
            newGlyph = packGlyph(w, h, glyph->pNext);
        if (newGlyph)
            return newGlyph;
        if (glyph->pNex2)
            newGlyph = packGlyph(w, h, glyph->pNex2);
        return newGlyph;
    }
    if (w <= glyph->mRect.w && h <= glyph->mRect.h)
    {
        unsigned dw = glyph->mRect.w - w;
        unsigned dh = glyph->mRect.h - h;
        if (dw >= MinSlotSpace || dh >= MinSlotSpace)
        {
            if (dw > dh)
            {
                glyph->pNext = Glyphs.Alloc(*glyph);
                glyph->pNext->mRect.x = UInt16(glyph->mRect.x + w);
                glyph->pNext->mRect.w = UInt16(dw);
                if (dh >= MinSlotSpace)
                {
                    glyph->pNex2 = Glyphs.Alloc(*glyph);
                    glyph->pNex2->pNext  = 0;
                    glyph->pNex2->mRect.y = UInt16(glyph->mRect.y + h);
                    glyph->pNex2->mRect.h = UInt16(dh);
                    glyph->pNex2->mRect.w = UInt16(w);
                }
            }
            else
            {
                glyph->pNext = Glyphs.Alloc(*glyph);
                glyph->pNext->mRect.y = UInt16(glyph->mRect.y + h);
                glyph->pNext->mRect.h = UInt16(dh);
                if (dw >= MinSlotSpace)
                {
                    glyph->pNex2 = Glyphs.Alloc(*glyph);
                    glyph->pNex2->pNext  = 0;
                    glyph->pNex2->mRect.x = UInt16(glyph->mRect.x + w);
                    glyph->pNex2->mRect.w = UInt16(dw);
                    glyph->pNex2->mRect.h = UInt16(h);
                }
            }
        }
        glyph->mRect.w = UInt16(w);
        glyph->mRect.h = UInt16(h);
        return glyph;
    }
    return 0;
}
}}
}   // namespace f4m_142475bf0

// @f4 0x142475d90
// Scaleform::Render::GlyphQueue::packGlyph   render_glyphqueue.cpp:233
namespace f4m_142475da0 {
// src: PC_PDB_2019 0x142475da0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, helpers)
namespace Scaleform
{
    template <class T> struct ListNode;
    template <class T, class Accessor> class List2;

    namespace Render
    {
        class FontCacheHandle;
        struct GlyphSlot;
        struct GlyphBand;

        // src: PDB 1.10.155 (member)
        struct GlyphParam
        {
            FontCacheHandle* pFont;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (members)
        struct GlyphRect
        {
            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        };

        // src: PDB 1.10.155 (members)
        struct GlyphNode
        {
            GlyphParam Param;
            GlyphSlot* pSlot;
            GlyphNode* pNext;
            GlyphNode* pNex2;
            GlyphRect mRect;
            uint8_t unknown038[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct GlyphBand
        {
            uint8_t unknown000[0x4];
            unsigned short h;
        };
    }

    // src: PDB 1.10.155 (members)
    template <>
    struct ListNode<Render::GlyphSlot>
    {
        Render::GlyphSlot* pPrev;
        Render::GlyphSlot* pNext;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base, members)
        struct GlyphSlot : public ListNode<GlyphSlot>
        {
            GlyphNode* pRoot;
            uint8_t unknown018[0x10];
            GlyphSlot* pPrevActive;
            GlyphSlot* pNextActive;
            GlyphBand* pBand;
            unsigned short TextureId;
            unsigned short x;
            unsigned short w;
            unsigned short Failures;
            uint8_t unknown048[0x20];
        };

        // src: PDB 1.10.155 (accessors)
        struct GlyphSlot_Active
        {
            static void SetPrev(GlyphSlot* self, GlyphSlot* what) { self->pPrevActive = what; }
            static void SetNext(GlyphSlot* self, GlyphSlot* what) { self->pNextActive = what; }
            static GlyphSlot* GetPrev(GlyphSlot* self) { return self->pPrevActive; }
            static GlyphSlot* GetNext(GlyphSlot* self) { return self->pNextActive; }
        };
    }

    // src: PDB 1.10.155 (member, Remove)
    template <>
    class List2<Render::GlyphSlot, Render::GlyphSlot_Active>
    {
    public:
        static void Remove(Render::GlyphSlot* p)
        {
            Render::GlyphSlot_Active::SetNext(Render::GlyphSlot_Active::GetPrev(p), Render::GlyphSlot_Active::GetNext(p));
            Render::GlyphSlot_Active::SetPrev(Render::GlyphSlot_Active::GetNext(p), Render::GlyphSlot_Active::GetPrev(p));
        }

        Render::GlyphSlot Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, packGlyph, splitSlot, splitGlyph)
        class GlyphQueue
        {
        private:
            GlyphNode* packGlyph(unsigned int w, unsigned int h, GlyphSlot* slot);
            GlyphNode* packGlyph(unsigned int w, unsigned int h, GlyphNode* glyph);
            void splitSlot(GlyphSlot* slot, unsigned int w);
            void splitGlyph(GlyphSlot* slot, bool left, unsigned int w);

        public:
            uint8_t unknown000[0x60];
            List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
        };

        GlyphNode* GlyphQueue::packGlyph(unsigned int w, unsigned int h, GlyphSlot* slot)
        {
            // An empty slot much wider than the glyph is split first.
            GlyphNode* glyph = slot->pRoot;
            if (glyph->Param.pFont == 0 && slot->w > 2 * w)
            {
                if (glyph->pNext == 0 && glyph->pNex2 == 0)
                {
                    splitSlot(slot, w);
                }
                else if (glyph->pNex2 == 0 && glyph->mRect.h == slot->pBand->h && glyph->mRect.w > w)
                {
                    bool touchesLeft = glyph->mRect.x == slot->x;
                    bool touchesRight = glyph->mRect.x + glyph->mRect.w == slot->x + slot->w;
                    if (touchesLeft != touchesRight)
                    {
                        splitGlyph(slot, touchesLeft, w);
                    }
                }
            }

            // A slot that keeps failing leaves the active list; a success earns it back a try.
            glyph = packGlyph(w, h, slot->pRoot);
            if (glyph == 0)
            {
                slot->Failures++;
            }

            if (slot->Failures > 16)
            {
                ActiveSlots.Remove(slot);
                slot->TextureId |= 0x8000;
            }
            else if (slot->Failures && glyph)
            {
                slot->Failures--;
            }

            return glyph;
        }
    }
}
}   // namespace f4m_142475da0

// @f4 0x142475ea0
// Scaleform::Render::GlyphQueue::releaseGlyphTree   render_glyphqueue.cpp:410
namespace f4m_142475eb0 {
struct Item_142475eb0
{
    void* next;               
    uint8_t unk08[0x18];      
    Item_142475eb0* child20;  
    Item_142475eb0* child28;  
};

struct Owner_142475eb0
{
    uint8_t unk00[0xe0];      
    void* head;               
    uint8_t unkE8[0x20];      
    uint8_t container108;     
};

void Scaleform_HashSetBase_RemoveAlt(void* container, Item_142475eb0** slot);

void Render_GlyphQueue_releaseGlyphTree(Owner_142475eb0* owner, Item_142475eb0* item)
{
    if (item == 0)
        return;

    Render_GlyphQueue_releaseGlyphTree(owner, item->child20);
    Render_GlyphQueue_releaseGlyphTree(owner, item->child28);

    if (item->next != 0)
    {
        Item_142475eb0* slot = item;
        Scaleform_HashSetBase_RemoveAlt(&owner->container108, &slot);
    }

    item->next = 0;
    item->next = owner->head;
    owner->head = item;
}
}   // namespace f4m_142475eb0

// @f4 0x142475f10
// Scaleform::Render::GlyphQueue::releaseSlot   render_glyphqueue.cpp:430
namespace f4m_142475f20 {
namespace Scaleform {

typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

template<class T, int SID>
struct AllocatorLH
{
};

template<class C, class HashF>
class HashsetCachedNodeEntry
{
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    template<class K>
    void RemoveAlt(const K& key);

    void* pTable;
};

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template<class T, class B = T>
class List
{
public:
    bool IsEmpty() const { return Root.pNext == (const T*)&Root; }
    T* GetFirst() const { return Root.pNext; }

    ListNode<B> Root;
};

template<class T, int PageSize, int SID>
class ListAllocLH_POD
{
public:
    void Free(T* element)
    {
        *(T**)element = FirstEmptySlot;
        FirstEmptySlot = element;
    }

    void* FirstPage;
    void* LastPage;
    UPInt NumElementsInPage;
    T* FirstEmptySlot;
    char Pad[0x28 - 0x20];
};

namespace Render {

enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};

class FenceImpl
{
public:
    void WaitFence(FenceType waitType) const;
};

class Fence
{
public:
    void Release();

    void WaitFence(FenceType waitType) const
    {
        if (HasData && Data)
            Data->WaitFence(waitType);
    }

    FenceImpl* Data;
    UInt16 RefCount;
    bool HasData;
};

template<class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class FontCacheHandle;
struct GlyphSlot;
struct GlyphNode;
struct GlyphBand;
class TextMeshProvider;

struct GlyphParam
{
    FontCacheHandle* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
};

struct GlyphParamHash
{
    GlyphParamHash(const GlyphParam* param) : pParam(param) {}

    const GlyphParam* pParam;
};

struct GlyphRect
{
    GlyphRect(UInt16 x_, UInt16 y_, UInt16 w_, UInt16 h_) : x(x_), y(y_), w(w_), h(h_) {}

    UInt16 x, y, w, h;
};

template<class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<SInt16> Origin;
    float Scale;
};

struct TextNotifier : public ListNode<TextNotifier>
{
    TextMeshProvider* pText;
    GlyphSlot* pSlot;
};

struct GlyphSlot : public ListNode<GlyphSlot>
{
    GlyphNode* pRoot;
    GlyphSlot* pPrevInBand;
    GlyphSlot* pNextInBand;
    GlyphSlot* pPrevActive;
    GlyphSlot* pNextActive;
    GlyphBand* pBand;
    UInt16 TextureId;
    UInt16 x;
    UInt16 w;
    UInt16 Failures;
    UInt32 PinCount;
    List<TextNotifier> TextFields;
    Ptr<Fence> SlotFence;
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y;
    UInt16 h;
    UInt16 RightSpace;
    char Pad[0x20 - 0x08];
    GlyphSlot* pLastSlot;
};

struct GlyphSlot_Active
{
};

template<class T, class Accessor>
class List2
{
public:
    void PushFront(T* e)
    {
        T* next = Root.pNextActive;
        e->pPrevActive = &Root;
        e->pNextActive = next;
        Root.pNextActive->pPrevActive = e;
        Root.pNextActive = e;
    }

    T Root;
};

class GlyphEvictNotifier
{
public:
    virtual ~GlyphEvictNotifier();
    virtual void Evict(TextMeshProvider* tm);
};

class GlyphQueue
{
    typedef HashNode<GlyphParamHash, GlyphNode*, GlyphParamHash> NodeType;
    typedef HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, AllocatorLH<GlyphParamHash, 75>,
                        HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > GlyphHashType;

public:
    UInt32 MinSlotSpace;
    UInt32 FirstTexture;
    UInt32 NumTextures;
    UInt32 TextureWidth;
    UInt32 TextureHeight;
    UInt32 MaxSlotHeight;
    UInt32 NumBandsInTexture;
    bool FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
    List<GlyphSlot> SlotQueue;
    UInt32 SlotQueueSize;
    List2<GlyphSlot, GlyphSlot_Active> ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
    char Bands[0x18];
    GlyphHashType GlyphHTable;
    UInt32 NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, 75> Notifiers;
    GlyphEvictNotifier* pEvictNotifier;

private:
    void releaseGlyphTree(GlyphNode* glyph);
    void releaseSlot(GlyphSlot* slot);

    void freeGlyphTree(GlyphNode* glyph)
    {
        if (glyph)
        {
            releaseGlyphTree(glyph->pNext);
            releaseGlyphTree(glyph->pNex2);
            if (glyph->Param.pFont)
                GlyphHTable.RemoveAlt(GlyphParamHash(&glyph->Param));
            glyph->Param.pFont = 0;
            Glyphs.Free(glyph);
        }
    }
};

// src: PC_PDB_2019 0x142475f20
void GlyphQueue::releaseSlot(GlyphSlot* slot)
{
    if (slot->PinCount <= 0)
    {
        if (slot->SlotFence)
            slot->SlotFence->WaitFence(FenceType_Fragment);
        slot->SlotFence = 0;
    }

    freeGlyphTree(slot->pRoot->pNext);
    freeGlyphTree(slot->pRoot->pNex2);

    while (!slot->TextFields.IsEmpty())
        pEvictNotifier->Evict(slot->TextFields.GetFirst()->pText);

    if (slot->pRoot->Param.pFont)
    {
        GlyphParamHash h(&slot->pRoot->Param);
        GlyphHTable.RemoveAlt(h);
    }

    GlyphBand* band = slot->pBand;
    if (band->RightSpace && slot == band->pLastSlot)
    {
        slot->w += band->RightSpace;
        band->RightSpace = 0;
    }

    slot->pRoot->Param.pFont = 0;
    slot->pRoot->mRect = GlyphRect(slot->x, slot->pBand->y, slot->w, slot->pBand->h);
    slot->pRoot->pNext = 0;
    slot->pRoot->pNex2 = 0;
    slot->Failures = 0;
    slot->SlotFence = 0;

    if (slot->TextureId & 0x8000)
    {
        slot->TextureId &= 0x7FFF;
        ActiveSlots.PushFront(slot);
    }
}

}
}
}   // namespace f4m_142475f20

// @f4 0x142476130
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Scaleform::Render::GlyphNode *,Scaleform::Render::GlyphParamHash>,Scaleform::HashNode<Scaleform::Render::GlyphParamHash,Sca   sf_hash.h:829
namespace f4m_142476140 {
// src: modding community (Scaleform heap interface)
struct AllocInfo {
    uint32_t statId;
};

// The unmodeled methods preserve the positions of the two heap operations.
class MemoryHeap {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void* allocation) = 0;
    virtual void Slot13() = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned names from the composite key and the rehash loop
struct HashKey {
    uint64_t identity;
    uint16_t part0;
    uint16_t part1;
    uint16_t part2;
    uint16_t part3;
    uint16_t part4;
    uint16_t part5;
};

struct HashEntry {
    int64_t next;
    size_t hash;
    const HashKey* key;
    void* value;
};

struct HashTable {
    size_t count;
    size_t mask;
    HashEntry entries[1]; // The allocation reserves space for all entries.
};

struct HashSet {
    HashTable* table;
};

extern unsigned Scaleform_Alg_UpperBit(size_t value);
extern void Scaleform_HashSetBase_add_2(HashSet* set, const void* owner, const HashKey* const* key, size_t hash);
extern void Scaleform_HashSetBase_Clear(HashSet* set, const void* owner);

// src: reasoned name from the allocation and reinsertion of occupied entries
void RehashSet(HashSet* set, const void* owner, size_t requestedCapacity)
{
    if (requestedCapacity == 0) {
        Scaleform_HashSetBase_Clear(set, owner);
        return;
    }

    size_t capacity;
    if (requestedCapacity < 8) {
        capacity = 8;
    } else {
        capacity = size_t(1) << (Scaleform_Alg_UpperBit(requestedCapacity - 1) + 1);
    }

    AllocInfo info = {75};
    HashSet replacement = {0};
    replacement.table = static_cast<HashTable*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, sizeof(size_t) * 2 + capacity * sizeof(HashEntry), &info));
    replacement.table->count = 0;
    replacement.table->mask = capacity - 1;
    for (size_t i = 0; i < capacity; ++i) {
        replacement.table->entries[i].next = -2;
    }

    if (set->table) {
        const size_t mask = set->table->mask;
        for (size_t i = 0; i <= mask; ++i) {
            HashTable* oldTable = set->table;
            HashEntry& entry = oldTable->entries[i];
            if (entry.next != -2) {
                const HashKey& key = *entry.key;
                size_t hash = (size_t(key.part4) * 2) ^ key.part5 ^ key.part3 ^ key.part2 ^
                              key.part1 ^ key.part0 ^ (key.identity >> 6) ^ key.identity;
                Scaleform_HashSetBase_add_2(&replacement, owner, &entry.key, hash);
                entry.next = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(set->table);
    }
    set->table = replacement.table;
}
}   // namespace f4m_142476140

// @f4 0x1424762b0
// Scaleform::Render::GlyphQueue::splitGlyph   render_glyphqueue.cpp:208
namespace f4m_1424762c0 {
namespace Scaleform { namespace Render {

struct GlyphNode
{
    uint8_t pad00[0x30];
    uint16_t x;     // 0x30
    uint16_t y;     // 0x32
    uint16_t w;     // 0x34
};

struct GlyphBand;

struct GlyphSlot;
struct ListNode
{
    GlyphSlot* pNext;
    GlyphSlot* pPrev;
};

struct GlyphSlot
{
    GlyphSlot* pNext;               // 0x00 (ListNode)
    GlyphSlot* pPrev;               // 0x08
    GlyphNode* pRoot;               // 0x10
    GlyphSlot* pPrevInBand;         // 0x18
    GlyphSlot* pNextInBand;         // 0x20
    GlyphSlot* pPrevActive;         // 0x28
    GlyphSlot* pNextActive;         // 0x30
    GlyphBand* pBand;               // 0x38
    uint16_t TextureId;             // 0x40
    uint16_t x;                     // 0x42
    uint16_t w;                     // 0x44
};

struct SlotList
{
    ListNode Root;
    void PushBack(GlyphSlot* n)
    {
        n->pPrev = Root.pPrev;
        n->pNext = (GlyphSlot*)&Root;
        Root.pPrev->pNext = n;
        Root.pPrev = n;
    }
};

struct ActiveList
{
    GlyphSlot Root;
    void PushBack(GlyphSlot* n)
    {
        n->pNextActive = Root.pNextActive;
        n->pPrevActive = &Root;
        Root.pNextActive->pPrevActive = n;
        Root.pNextActive = n;
    }
};

class GlyphQueue
{
private:
    void splitGlyph(GlyphSlot* slot, bool left, unsigned int w);
    GlyphSlot* initNewSlot(GlyphBand* pband, unsigned int x, unsigned int w);

public:
    uint8_t pad00[0x48];
    SlotList SlotQueue;             // 0x48
    unsigned int SlotQueueSize;     // 0x58
    uint8_t pad5c[0x04];
    ActiveList ActiveSlots;         // 0x60
};

// src: PC_PDB_2019 0x1424762c0
void GlyphQueue::splitGlyph(GlyphSlot* slot, bool left, unsigned int w)
{
    GlyphNode* node = slot->pRoot;
    GlyphBand* band = slot->pBand;
    unsigned int rest = node->w - w;
    GlyphSlot* newSlot;
    if (left) {
        newSlot = initNewSlot(band, node->x, rest);
        GlyphSlot* prev = slot->pPrevInBand;
        newSlot->pNextInBand = slot;
        newSlot->pPrevInBand = prev;
        prev->pNextInBand = newSlot;
        slot->x += rest;
        slot->pPrevInBand = newSlot;
        node->x = slot->x;
    } else {
        newSlot = initNewSlot(band, node->x + w, rest);
        GlyphSlot* next = slot->pNextInBand;
        newSlot->pNextInBand = next;
        newSlot->pPrevInBand = slot;
        next->pPrevInBand = newSlot;
        slot->pNextInBand = newSlot;
    }
    node->w = w;
    slot->w -= rest;

    SlotQueue.PushBack(newSlot);
    SlotQueueSize++;
    ActiveSlots.PushBack(newSlot);
}

}}
}   // namespace f4m_1424762c0

// @f4 0x1424763a0
// Scaleform::Render::GlyphQueue::splitSlot   render_glyphqueue.cpp:192
namespace f4m_1424763b0 {
struct Glyph_1424763b0
{
    char pad00[0x34];
    uint16_t width;                 // 0x34
};

struct Slot_1424763b0
{
    Slot_1424763b0* prev;           // 0x00: free/used list links
    Slot_1424763b0* next;           // 0x08
    Glyph_1424763b0* glyph;         // 0x10
    Slot_1424763b0* prevInBand;     // 0x18
    Slot_1424763b0* nextInBand;     // 0x20
    Slot_1424763b0* prevActive;     // 0x28
    Slot_1424763b0* nextActive;     // 0x30
    void* band;                     // 0x38
    uint16_t pad40;
    uint16_t x;                     // 0x42
    uint16_t width;                 // 0x44
};

// Intrusive list root (links at +0/+8 of the slot).
struct SlotList_1424763b0
{
    void PushFront(Slot_1424763b0* slot)
    {
        slot->next = next;
        slot->prev = (Slot_1424763b0*)this;
        next->prev = slot;
        next = slot;
    }

    Slot_1424763b0* prev;           // 0x00
    Slot_1424763b0* next;           // 0x08
};

// Intrusive list whose root is a slot (links at +0x28/+0x30).
struct ActiveSlotList_1424763b0
{
    void PushFront(Slot_1424763b0* slot)
    {
        slot->nextActive = root.nextActive;
        slot->prevActive = &root;
        root.nextActive->prevActive = slot;
        root.nextActive = slot;
    }

    Slot_1424763b0 root;
};

class GlyphSlotManager_1424763b0
{
public:
    Slot_1424763b0* Render_GlyphQueue_initNewSlot(void* band, uint32_t x, uint32_t width);
    void Render_GlyphQueue_splitSlot(Slot_1424763b0* slot, uint32_t width);

    char pad00[0x48];
    SlotList_1424763b0 slots;       // 0x48
    uint32_t slotCount;             // 0x58
    uint32_t pad5C;
    ActiveSlotList_1424763b0 active;    // 0x60
};

// Shrinks the slot to width, putting the remainder in a new slot after it in the band and at the front of both lists.
void GlyphSlotManager_1424763b0::Render_GlyphQueue_splitSlot(Slot_1424763b0* slot, uint32_t width)
{
    Slot_1424763b0* rest = Render_GlyphQueue_initNewSlot(slot->band, slot->x + width, slot->width - width);
    slot->width = (uint16_t)width;
    slot->glyph->width = (uint16_t)width;

    slots.PushFront(rest);
    ++slotCount;

    Slot_1424763b0* following = slot->nextInBand;
    rest->prevInBand = slot;
    rest->nextInBand = following;
    following->prevInBand = rest;
    slot->nextInBand = rest;

    active.PushFront(rest);
}
}   // namespace f4m_1424763b0
