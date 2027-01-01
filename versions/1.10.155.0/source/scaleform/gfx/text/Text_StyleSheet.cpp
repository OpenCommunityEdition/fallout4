#include "f4_common.h"
#include <math.h>
#include <cstddef>
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x142453740
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:383
namespace f4m_142453750 {
extern "C" int64_t Scaleform_HashSetBase_findIndexCore(void* self, void* key, uint64_t mask);

struct FUN_142453750_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void* Scaleform_HashSetBase_GetAlt(FUN_142453750_Struct* self, void* key)
{
    uint64_t* table = reinterpret_cast<uint64_t*>(self->unk00);
    if (table != nullptr) {
        uint64_t mask = table[1] & *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(key) + 0x10);
        int64_t index = Scaleform_HashSetBase_findIndexCore(self, key, mask);
        if (index >= 0) {
            uint64_t offset = static_cast<uint64_t>(index) * 5 + 3;
            return reinterpret_cast<uint8_t*>(table) + offset * 8;
        }
    }
    return nullptr;
}
}   // namespace f4m_142453750

// @f4 0x142453780
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:374
namespace f4m_142453790 {
extern "C" int64_t Scaleform_HashSetBase_findIndexCore(void* self, void* key, uint64_t mask);

struct FUN_142453750_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void* Scaleform_HashSetBase_GetAlt_2(FUN_142453750_Struct* self, void* key)
{
    uint64_t* table = reinterpret_cast<uint64_t*>(self->unk00);
    if (table != nullptr) {
        uint64_t mask = table[1] & *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(key) + 0x10);
        int64_t index = Scaleform_HashSetBase_findIndexCore(self, key, mask);
        if (index >= 0) {
            uint64_t offset = static_cast<uint64_t>(index) * 5 + 3;
            return reinterpret_cast<uint8_t*>(table) + offset * 8;
        }
    }
    return nullptr;
}
}   // namespace f4m_142453790

// @f4 0x1424537c0
// Scaleform::GFx::Text::StyleManager::ParseCSSImpl<wchar_t>   text_stylesheet.cpp:1429
namespace f4m_1424537d0 {
// A vtable block; the callback, its base and the allocator all use one.
struct VTable {
    void* entries[16];
};
extern const VTable DAT_143029ea0;
extern const VTable DAT_143029e80;

// The allocator singleton.  Its vtable slot at +0x60 releases a heap block.
struct Allocator {
    VTable* vtable;
};
extern Allocator* Scaleform_Memory_pGlobalHeap;

// One lexer token of the parsing context.
struct ParseToken {
    int32_t id;
    int32_t pad;
    const void* text;
    int64_t value;
};

// The collected list of 24-byte entries.
struct ParseList {
    void* data;
    int64_t count;
    int64_t capacity;
    bool started;
    bool closed;
    int32_t pad;
    void* firstKey;
    void* secondKey;
};

// The context the tokenizer fills in.
struct ParseContext {
    ParseToken current;
    ParseToken pending;
    ParseList items;
};

// The callback the tokenizer reports through.
struct ParseCallback {
    const VTable* vtable;
    void* owner;
    void* sink;
    void* extra0;
    void* extra1;
    void* extra2;
};

bool Text_CSSParser_Parse(ParseContext* context, const uint16_t* text, uint32_t length, ParseCallback* callback, void** sink);

bool Text_StyleManager_ParseCSSImpl(void* owner, const uint16_t* text, uint32_t length)
{
    ParseContext context;
    ParseCallback callback;

    context.current.id = 11;
    callback.owner = owner;
    callback.sink = 0;
    context.current.text = 0;
    context.current.value = 0;
    context.pending.id = 11;
    callback.extra0 = 0;
    callback.extra1 = 0;
    memset(&context.pending.text, 0,
        offsetof(ParseContext, items.started) - offsetof(ParseContext, pending.text));
    context.items.started = false;
    context.items.closed = false;
    callback.vtable = &DAT_143029ea0;

    bool ok = Text_CSSParser_Parse(&context, text, length, &callback, &callback.sink);

    callback.vtable = &DAT_143029e80;
    if (callback.sink) {
        VTable* vtable = Scaleform_Memory_pGlobalHeap->vtable;
        ((void (*)(Allocator*, void*))vtable->entries[12])(Scaleform_Memory_pGlobalHeap, callback.sink);
    }
    if (context.items.data) {
        VTable* vtable = Scaleform_Memory_pGlobalHeap->vtable;
        ((void (*)(Allocator*, void*))vtable->entries[12])(Scaleform_Memory_pGlobalHeap, context.items.data);
    }
    return ok;
}
}   // namespace f4m_1424537d0

// @f4 0x1424539d0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:741
namespace f4m_1424539e0 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand(void* self, void* pmemAddr);
void* __fastcall Scaleform_StringLH_CopyConstructHelper(void* dst, const void* src);
void* __fastcall Scaleform_String_op_assign(void* dst, const void* src);
void* __fastcall Scaleform_HashsetNodeEntry_ctor(void* dst, const void* src);
}

namespace Scaleform {

struct Str_1424539e0 {
    void* pNode;
};

struct Key_1424539e0 {
    uint32_t Kind;
    Str_1424539e0 Str;
    size_t Hash;
    void Construct(const Key_1424539e0& o) {
        Kind = o.Kind;
        Scaleform_StringLH_CopyConstructHelper(&Str, &o.Str);
        Hash = o.Hash;
    }
    void operator=(const Key_1424539e0& o) {
        Kind = o.Kind;
        Scaleform_String_op_assign(&Str, &o.Str);
        Hash = o.Hash;
    }
};

struct HashNode_1424539e0 {
    Key_1424539e0 First;
    void* Second;
    void Construct(const HashNode_1424539e0& k) {
        First.Construct(k.First);
        Second = k.Second;
    }
    void operator=(const HashNode_1424539e0& k) {
        First = k.First;
        Second = k.Second;
    }
};

struct Entry_1424539e0 {
    intptr_t NextInChain;
    HashNode_1424539e0 Value;
    Entry_1424539e0(const Entry_1424539e0& o) {
        Scaleform_HashsetNodeEntry_ctor(this, &o);
    }
    void SetValue(const HashNode_1424539e0& k) { Value = k; }
};

struct TableType_1424539e0 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1424539e0 Entries[1];
};

struct HashSetBase_1424539e0 {
    TableType_1424539e0* pTable;
    Entry_1424539e0& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_1424539e0& key, size_t hashValue);
};

// Inserts a string-keyed entry into the coalesced hash set.
// src: PC_PDB_2019 0x1424539e0
void HashSetBase_1424539e0::add(void* pmemAddr, const HashNode_1424539e0& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1424539e0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
        return;
    }
    size_t blankIndex = hashValue;
    do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
    } while (E(blankIndex).NextInChain != -2);
    Entry_1424539e0* pblank = &E(blankIndex);
    size_t naturalIndex = pe->Value.First.Hash & pTable->SizeMask;
    if (naturalIndex == hashValue) {
        new (pblank) Entry_1424539e0(*pe);
        pe->SetValue(key);
        pe->NextInChain = (intptr_t)blankIndex;
    } else {
        Entry_1424539e0* pprev = &E(naturalIndex);
        while (pprev->NextInChain != (intptr_t)hashValue) {
            pprev = &E(pprev->NextInChain);
        }
        new (pblank) Entry_1424539e0(*pe);
        pprev->NextInChain = (intptr_t)blankIndex;
        pe->SetValue(key);
        pe->NextInChain = -1;
    }
}

} // namespace Scaleform
}   // namespace f4m_1424539e0

// @f4 0x142453b50
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:741
namespace f4m_142453b60 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity(void* self, void* pmemAddr, size_t newSize);
void* __fastcall Scaleform_StringLH_CopyConstructHelper(void* dst, const void* src);
void* __fastcall Scaleform_String_op_assign(void* dst, const void* src);
void* __fastcall Scaleform_HashsetNodeEntry_ctor(void* dst, const void* src);
}

namespace Scaleform {

struct Str_142453b60 {
    void* pNode;
};

struct Key_142453b60 {
    uint32_t Kind;
    Str_142453b60 Str;
    size_t Hash;
    void Construct(const Key_142453b60& o) {
        Kind = o.Kind;
        Scaleform_StringLH_CopyConstructHelper(&Str, &o.Str);
        Hash = o.Hash;
    }
    void operator=(const Key_142453b60& o) {
        Kind = o.Kind;
        Scaleform_String_op_assign(&Str, &o.Str);
        Hash = o.Hash;
    }
};

struct NodeRef_142453b60 {
    const Key_142453b60* pFirst;
    void* const* pSecond;
};
struct HashNode_142453b60 {
    Key_142453b60 First;
    void* Second;
    void Construct(const NodeRef_142453b60& k) {
        First.Construct(*k.pFirst);
        Second = *k.pSecond;
    }
    void operator=(const NodeRef_142453b60& k) {
        First = *k.pFirst;
        Second = *k.pSecond;
    }
};

struct Entry_142453b60 {
    intptr_t NextInChain;
    HashNode_142453b60 Value;
    Entry_142453b60(const Entry_142453b60& o) {
        Scaleform_HashsetNodeEntry_ctor(this, &o);
    }
    void SetValue(const NodeRef_142453b60& k) { Value = k; }
};

struct TableType_142453b60 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142453b60 Entries[1];
};

struct HashSetBase_142453b60 {
    TableType_142453b60* pTable;
    Entry_142453b60& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_142453b60& key, size_t hashValue);
};

// Inserts a string-keyed entry into the coalesced hash set.
// src: PC_PDB_2019 0x142453b60
void HashSetBase_142453b60::add(void* pmemAddr, const NodeRef_142453b60& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142453b60* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
        return;
    }
    size_t blankIndex = hashValue;
    do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
    } while (E(blankIndex).NextInChain != -2);
    Entry_142453b60* pblank = &E(blankIndex);
    size_t naturalIndex = pe->Value.First.Hash & pTable->SizeMask;
    if (naturalIndex == hashValue) {
        new (pblank) Entry_142453b60(*pe);
        pe->SetValue(key);
        pe->NextInChain = (intptr_t)blankIndex;
    } else {
        Entry_142453b60* pprev = &E(naturalIndex);
        while (pprev->NextInChain != (intptr_t)hashValue) {
            pprev = &E(pprev->NextInChain);
        }
        new (pblank) Entry_142453b60(*pe);
        pprev->NextInChain = (intptr_t)blankIndex;
        pe->SetValue(key);
        pe->NextInChain = -1;
    }
}

} // namespace Scaleform
}   // namespace f4m_142453b60

// @f4 0x142453d30
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:700
namespace f4m_142453d40 {
namespace Scaleform
{

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

    const char* ToCStr() const { return GetData()->Data; }

    bool operator==(const String& other) const
    {
        return strcmp(ToCStr(), other.ToCStr()) == 0;
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
};

namespace Render
{
namespace Text
{
class Style;
}
}

namespace GFx
{
namespace Text
{
class StyleKey
{
public:
    bool operator==(const StyleKey& other) const
    {
        return Type == other.Type && Value == other.Value;
    }

    unsigned int Type;
    StringLH Value;
    unsigned __int64 HashValue;
};

template <class Key>
struct StyleHashFunc
{
    size_t operator()(const Key& key) const { return key.HashValue; }
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    size_t GetCachedHash(size_t mask) const { return Hash()(Value) & mask; }

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::Text::StyleKey, Render::Text::Style*, GFx::Text::StyleHashFunc<GFx::Text::StyleKey> > StyleNode;
typedef HashsetNodeEntry<StyleNode, StyleNode::NodeHashF> StyleEntry;
typedef HashSetBase<StyleNode, StyleNode::NodeHashF, StyleNode::NodeAltHashF,
                    AllocatorLH<GFx::Text::StyleKey, 325>, StyleEntry> StyleHashSet;

// src: PC_PDB_2019 0x142453d40
template <>
template <>
intptr_t StyleHashSet::findIndexCore<GFx::Text::StyleKey>(const GFx::Text::StyleKey& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StyleEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StyleEntry::Empty && entry->GetCachedHash(table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if (entry->GetCachedHash(table->SizeMask) == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == StyleEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StyleEntry::EndOfChain;
}
}
}   // namespace f4m_142453d40

// @f4 0x142453fd0
// Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >::HashNode<Scaleform::GFx::Text::StyleKey,Scale   sf_hash.h:1147
namespace f4m_142453fe0 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

Object* Scaleform_HashNode_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	Scaleform_StringLH_CopyConstructHelper(&apThis->k8, &apArg1->k8);
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	return apThis;
}
}   // namespace f4m_142453fe0

// @f4 0x142454010
// Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >::HashNode<Scaleform::GFx::Text::StyleKey,Scale   sf_hash.h:1148
namespace f4m_142454020 {
// src: reasoned
struct Source_142454020
{
    uint32_t id;      // 0x00
    uint32_t unk04;
    uint8_t  name[8]; // 0x08
    uint64_t data;    // 0x10
};

// src: reasoned (the two parts the entry is built from)
struct Parts_142454020
{
    Source_142454020* source; // 0x00
    uint64_t*         extra;  // 0x08
};

void Scaleform_StringLH_CopyConstructHelper(void* dest, const void* source); // copies the name

// src: reasoned
struct Entry_142454020
{
    Entry_142454020(const Parts_142454020& parts);

    uint32_t id;      // 0x00
    uint32_t unk04;
    uint8_t  name[8]; // 0x08
    uint64_t data;    // 0x10
    uint64_t extra;   // 0x18
};

// Builds the entry from its source record and the extra value.
Entry_142454020::Entry_142454020(const Parts_142454020& parts)
{
    Source_142454020* source = parts.source;
    id = source->id;
    Scaleform_StringLH_CopyConstructHelper(name, source->name);
    data = source->data;
    extra = *parts.extra;
}
}   // namespace f4m_142454020

// @f4 0x142454060
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNod   sf_hash.h:1199
namespace f4m_142454070 {
extern "C" void Scaleform_StringLH_CopyConstructHelper(void* self, void* src);

struct Src_142454070 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dst_142454070 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" Dst_142454070* Scaleform_HashsetNodeEntry_ctor_2(Dst_142454070* self, Src_142454070* src, uint64_t value)
{
    self->unk00 = value;
    self->unk08 = src->unk00;
    Scaleform_StringLH_CopyConstructHelper(reinterpret_cast<uint8_t*>(self) + 0x10, reinterpret_cast<uint8_t*>(src) + 8);
    self->unk18 = src->unk10;
    self->unk20 = src->unk18;
    return self;
}
}   // namespace f4m_142454070

// @f4 0x1424540b0
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNod   sf_hash.h:1201
namespace f4m_1424540c0 {
extern "C" void Scaleform_StringLH_CopyConstructHelper(void* self, void* src);

struct Cls_1424540c0 {
    void* f00;
    uint32_t f08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* f18;
    void* f20;
};

extern "C" Cls_1424540c0* Scaleform_HashsetNodeEntry_ctor_3(Cls_1424540c0* self, void** a2, void* a3)
{
    self->f00 = a3;
    void* rbx = *a2;
    uint32_t eax = *reinterpret_cast<uint32_t*>(rbx);
    self->f08 = eax;
    Scaleform_StringLH_CopyConstructHelper(&self->unk10[0], reinterpret_cast<uint8_t*>(rbx) + 8);
    self->f18 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    void* rax = a2[1];
    self->f20 = *reinterpret_cast<void**>(rax);
    return self;
}
}   // namespace f4m_1424540c0

// @f4 0x142454110
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNod   sf_hash.h:1197
namespace f4m_142454120 {
extern "C" void Scaleform_StringLH_CopyConstructHelper(void* self, void* src);

struct Src_142454120 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Dst_142454120 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" Dst_142454120* Scaleform_HashsetNodeEntry_ctor(Dst_142454120* self, Src_142454120* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    Scaleform_StringLH_CopyConstructHelper(&self->unk10, &src->unk10);
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    return self;
}
}   // namespace f4m_142454120

// @f4 0x142454190
// Scaleform::Render::Text::Style::Style   text_styledtext.h:49
namespace f4m_1424541a0 {
struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
	unsigned int u58;
	char pad5c[0x4];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned int u70;
};
void Text_TextFormat_ctor(Object* apThis);

Object* Text_Style_ctor(Object* apThis)
{
	Text_TextFormat_ctor(apThis);
	apThis->u50 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u58 = 1;
	return apThis;
}
}   // namespace f4m_1424541a0

// @f4 0x1424541c0
// Scaleform::GFx::Text::StyleKey::StyleKey
namespace f4m_1424541d0 {
void Scaleform_StringLH_CopyConstructHelper(uint32_t*, uint32_t*);

void* Text_StyleKey_ctor(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    Scaleform_StringLH_CopyConstructHelper((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace f4m_1424541d0

// @f4 0x142454350
// Scaleform::Render::Text::Style::~Style
namespace f4m_142454360 {
extern "C" {
    void Text_ParagraphFormat_dtor(void* param);
    void Text_TextFormat_dtor(void* param);
}

void Text_Style_dtor(void* self) {
    Text_ParagraphFormat_dtor((uint8_t*)self + 0x50);
    Text_TextFormat_dtor(self);
}
}   // namespace f4m_142454360

// @f4 0x142454370
// Scaleform::GFx::Text::StyleManager::~StyleManager   text_stylesheet.cpp:1419
namespace f4m_142454380 {
extern "C" void* DAT_142f044a0;
extern "C" void* DAT_142f04480;
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Text_StyleManager_ClearStyles(void* self);
extern "C" void Scaleform_HashSetBase_dtor(void* self);

struct RefCount_142454380 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

struct Cls_142454380 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void Text_StyleManager_dtor(Cls_142454380* self)
{
    self->vtable = &DAT_142f044a0;
    Text_StyleManager_ClearStyles(self);
    RefCount_142454380* ref = reinterpret_cast<RefCount_142454380*>(
        reinterpret_cast<uintptr_t>(self->unk18) & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&ref->refCount) == 0) {
        void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        reinterpret_cast<void(*)(void*)>(vtbl[0xC])(Scaleform_Memory_pGlobalHeap);
    }
    Scaleform_HashSetBase_dtor(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &DAT_142f04480;
}
}   // namespace f4m_142454380

// @f4 0x1424543c0
// Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >::operator=
namespace f4m_1424543d0 {
struct Part_1424543d0
{
    uint64_t data;
};

void Scaleform_String_op_assign(Part_1424543d0* dst, const Part_1424543d0* src);

struct Record_1424543d0
{
    uint32_t id;            // 0x00
    Part_1424543d0 part;    // 0x08
    uint64_t a;             // 0x10
    uint64_t b;             // 0x18
};

Record_1424543d0* Scaleform_HashNode_op_assign(Record_1424543d0* self, const Record_1424543d0* other)
{
    self->id = other->id;
    Scaleform_String_op_assign(&self->part, &other->part);
    self->a = other->a;
    self->b = other->b;
    return self;
}
}   // namespace f4m_1424543d0

// @f4 0x142454400
// Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >::operator=   sf_hash.h:1149
namespace f4m_142454410 {
extern "C" void Scaleform_String_op_assign(void* destination, void* source);

// The copied subobject.  src: reasoned name
struct CopyObject
{
    uint8_t m_auData[8];
};

// The source structure.  src: reasoned name
struct SourceObject
{
    uint32_t m_uField00;   // 0x00
    uint32_t m_uPad04;     // 0x04
    CopyObject m_kField08; // 0x08
    void* m_pField10;      // 0x10
};

// The pair of sources.  src: reasoned name
struct SourcePair
{
    SourceObject* m_pSource;  // 0x00
    void** m_pSecond;         // 0x08
};

// The destination structure.  src: reasoned name
struct DestObject
{
    uint32_t m_uField00;   // 0x00
    uint32_t m_uPad04;     // 0x04
    CopyObject m_kField08; // 0x08
    void* m_pField10;      // 0x10
    void* m_pField18;      // 0x18
};

// src: reasoned name — copies the fields out of the source pair.
void Scaleform_HashNode_op_assign_2(DestObject* self, SourcePair* pair)
{
    SourceObject* source = pair->m_pSource;
    self->m_uField00 = source->m_uField00;
    Scaleform_String_op_assign(&self->m_kField08, &source->m_kField08);
    self->m_pField10 = source->m_pField10;
    self->m_pField18 = *pair->m_pSecond;
}
}   // namespace f4m_142454410

// @f4 0x142454450
// Scaleform::GFx::Text::StyleKey::operator=
namespace f4m_142454460 {
void Scaleform_String_op_assign(uint32_t*, uint32_t*);

void* Text_StyleKey_op_assign(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    Scaleform_String_op_assign((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace f4m_142454460

// @f4 0x142454560
// Scaleform::GFx::Text::CSSHandler<wchar_t>::`scalar deleting destructor'
namespace f4m_142454570 {
void op_delete(void *object);

extern void *DAT_143029e80;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Text_CSSHandler_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143029e80;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_142454570

// @f4 0x142454590
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::`scalar deleting destructor'
namespace f4m_1424545a0 {
extern void* DAT_143029e80[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Text_TextStyleParserHandler_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_143029e80;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424545a0

// @f4 0x1424545c0
// Scaleform::Render::Text::Style::`scalar deleting destructor'
namespace f4m_1424545d0 {
extern "C" void Text_ParagraphFormat_dtor(void* self);
extern "C" void Text_TextFormat_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_1424545d0 {
    uint8_t unk00[0x50];
    uint8_t unk50[0x10];
};

extern "C" Cls_1424545d0* Text_Style_scalar_deleting_destructor(Cls_1424545d0* self, uint32_t flags)
{
    Text_ParagraphFormat_dtor(reinterpret_cast<uint8_t*>(self) + 0x50);
    Text_TextFormat_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x60 / 8]);
        func(mgr, self);
    }
    return self;
}
}   // namespace f4m_1424545d0

// @f4 0x142454610
// Scaleform::Hash<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey>,Scaleform::AllocatorLH<Scaleform::GFx::Text::StyleKe   sf_hash.h:1300
namespace f4m_142454620 {
uint64_t Scaleform_HashSetBase_add(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Hash_Add(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    localState1.value2 = arg3;
    localState1.value1 = arg2;
    const uint64_t callResult1 = Scaleform_HashSetBase_add(arg1, arg1, reinterpret_cast<uintptr_t>(&localState1), value1);
    return callResult1;
}
}   // namespace f4m_142454620

// @f4 0x142454640
// Scaleform::GFx::Text::StyleManager::AddStyle   text_stylesheet.cpp:1495
namespace f4m_142454650 {
struct CallbackTable;
struct CallbackRegistry
{
    void* allocator;
    CallbackTable* table;
};

struct CallbackKey
{
    uint32_t flags;
    const char* name;
    size_t hash;
};

struct CallbackEntry;

struct CallbackInsertion
{
    const CallbackKey* key;
    CallbackEntry** entry;
};

void Scaleform_HashSetBase_add(CallbackTable** table, const void* allocationContext,
    const CallbackInsertion* insertion, size_t hash);

void Text_StyleManager_AddStyle(CallbackRegistry* registry, const CallbackKey* key, CallbackEntry* entry)
{
    CallbackInsertion insertion = { key, &entry };
    Scaleform_HashSetBase_add(&registry->table, &registry->table, &insertion, key->hash);
}
}   // namespace f4m_142454650

// @f4 0x142454680
// Scaleform::GFx::Text::TextStyleParserHandlerBase::AddStyle   text_stylesheet.cpp:632
namespace f4m_142454690 {
struct Request_142454690
{
    uint8_t unk00[0x10];
    void*   key; // 0x10
};

// What the inner call receives: the request and the extra value's address.
struct Arguments_142454690
{
    Request_142454690* request;
    void**             extra;
};

struct Table_142454690
{
    void*   unk00;
    uint8_t entries[8]; // 0x08
};

void Scaleform_HashSetBase_add(void* entries, void* where, Arguments_142454690* arguments, void* key);

struct Object_142454690
{
    void Text_TextStyleParserHandlerBase_AddStyle(Request_142454690* request, void* extra);

    Table_142454690* table; // 0x00
};

void Object_142454690::Text_TextStyleParserHandlerBase_AddStyle(Request_142454690* request, void* extra)
{
    Arguments_142454690 arguments = { request, &extra };
    void* entries = table->entries;
    Scaleform_HashSetBase_add(entries, entries, &arguments, request->key);
}
}   // namespace f4m_142454690

// @f4 0x1424546c0
// Scaleform::AllocatorBaseLH<325>::Alloc   sf_allocator.h:154
namespace f4m_1424546d0 {
struct Allocator_1424546d0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void* Allocate(void* a, void* b, const int& tag); // slot 14
};

extern Allocator_1424546d0* Scaleform_Memory_pGlobalHeap;

// Allocates through the global allocator with tag 0x145.
void* Scaleform_AllocatorBaseLH_Alloc(void* a, void* b, void* c, void* d)
{
    int tag = 0x145;
    return Scaleform_Memory_pGlobalHeap->Allocate(a, b, tag);
}
}   // namespace f4m_1424546d0

// @f4 0x142454730
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:414
namespace f4m_142454740 {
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
}   // namespace f4m_142454740

// @f4 0x142454780
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::Style *,Scaleform::AllocatorGH<Scaleform::Render::Text::Style *,2>,Scaleform::ArrayDefaultPolicy> >::Clear   sf_array.h:457
namespace f4m_142454790 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142454790

// @f4 0x142454800
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:236
namespace f4m_142454810 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace Render
    {
        namespace Text
        {
            struct Style;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            struct StyleKey
            {
                int Type;
                StringLH Value;
                UPInt HashValue;
            };

            template <class C>
            class StyleHashFunc
            {
            };
        }
    }

    template <class C, class U, class HashF>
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

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        C Value;
    };

    typedef HashNode<GFx::Text::StyleKey, Render::Text::Style*, GFx::Text::StyleHashFunc<GFx::Text::StyleKey> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::Text::StyleKey, 325>, HashsetNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x142454810
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<GFx::Text::StyleKey, 325>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace f4m_142454810

// @f4 0x1424548a0
// Scaleform::GFx::Text::StyleManager::ClearStyle   text_stylesheet.cpp:1503
namespace f4m_1424548b0 {
struct ReleaseManager_1424552f0;

struct String_1424548b0
{
    const char* data;                  
};

struct StyleKey_1424548b0
{
    int type;                          
    int unk04;                         
    String_1424548b0 name;             
    int64_t hash;                      
};

struct Style_1424548b0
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
    uint64_t unk48;                    
    uint64_t paragraphFormat;          
};

struct Object_1424548b0
{
    StyleKey_1424548b0 key;            
    Style_1424548b0* value;            
    void* next;                        
};

struct HashTable_1424548b0
{
    void* unk00;                       
    uint64_t mask;                     
    uint64_t unk10;                    
    Object_1424548b0 nodes[1];       
};

struct Object2_1424548b0
{
    HashTable_1424548b0* table;        
};

struct StyleManager_1424548b0
{
    void* unk00;                       
    Object2_1424548b0 styles;          
    StyleKey_1424548b0 tempKey;        
    uint64_t unk28;                    
};

struct Allocator_1424548b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* object) = 0;
};

extern ReleaseManager_1424552f0* Scaleform_Memory_pGlobalHeap;

void Scaleform_String_op_assign(void* dest, const void* src);
uint64_t Scaleform_String_BernsteinHashFunction(const void* data, uint64_t length, uint64_t seed);
int64_t Scaleform_HashSetBase_findIndexCore(Object2_1424548b0* set, const StyleKey_1424548b0* key, uint64_t hash);
void Text_ParagraphFormat_dtor(void* paragraphFormat);
void Text_TextFormat_dtor(void* textFormat);
void Scaleform_HashSetBase_RemoveAlt(Object2_1424548b0* set, const StyleKey_1424548b0* key);

// src: PC_PDB_2019 0x1424548b0
void Text_StyleManager_ClearStyle(StyleManager_1424548b0* manager, int type, const String_1424548b0* name)
{
    manager->tempKey.type = type;

    Scaleform_String_op_assign(&manager->tempKey.name, name);

    uintptr_t stringBlock = (uintptr_t)name->data & ~(uintptr_t)3;
    uint64_t rawLength = *(const uint64_t*)stringBlock;
    const char* stringChars = (const char*)(stringBlock + 0xc);
    uint64_t length = rawLength & 0x7fffffffffffffffULL;
    uint64_t nameHash = Scaleform_String_BernsteinHashFunction(stringChars, length, 0x1505);

    int64_t combinedHash = (int64_t)manager->tempKey.type + (int64_t)nameHash;
    (&manager->tempKey.hash)[0] = combinedHash;

    HashTable_1424548b0* table = manager->styles.table;
    if (table == nullptr)
        return;

    uint64_t mask = table->mask;
    int64_t index = Scaleform_HashSetBase_findIndexCore(&manager->styles, &manager->tempKey, mask & (uint64_t)combinedHash);
    if (index < 0)
        return;

    Object_1424548b0* node = &table->nodes[index];
    if (node == nullptr)
        return;

    Style_1424548b0** slot = &node->value;
    if (slot == nullptr)
        return;

    Style_1424548b0* style = *slot;
    if (style != nullptr) {
        Text_ParagraphFormat_dtor(&style->paragraphFormat);
        Text_TextFormat_dtor(style);
        (*reinterpret_cast<Allocator_1424548b0**>(&Scaleform_Memory_pGlobalHeap))->unk60(style);
    }

    Scaleform_HashSetBase_RemoveAlt(&manager->styles, &manager->tempKey);
}
}   // namespace f4m_1424548b0

// @f4 0x142454af0
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::CloseCSSSelectorBlock   text_stylesheet.cpp:741
namespace f4m_142454b00 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_142454b00 {
    void* ptr;
    uint64_t count;
    uint64_t capacity;
};

extern "C" void Text_TextStyleParserHandler_CloseCSSSelectorBlock(Cls_142454b00* self, Cls_142454b00* arg)
{
    if (arg->count > 0 && (arg->capacity & ~1ULL) > 0) {
        void* p = arg->ptr;
        if (p != nullptr) {
            void* obj = Scaleform_Memory_pGlobalHeap;
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(obj, p);
            arg->ptr = nullptr;
        }
        arg->capacity = 0;
        arg->count = 0;
    } else {
        arg->count = 0;
    }
}
}   // namespace f4m_142454b00

// @f4 0x142454c40
// Scaleform::Hash<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey>,Scaleform::AllocatorLH<Scaleform::GFx::Text::StyleKe   sf_hash.h:1349
namespace f4m_142454c50 {
struct EntryKey {
    uint32_t type;
    const void* object;
    uint64_t hash;
};

struct EntryValue {
    void* object;
};

struct MapEntry {
    uint32_t type;
    const void* key;
    uint64_t hash;
    EntryValue value;
    intptr_t nextIndex;
};

struct MapStorage {
    uint64_t capacity;
    uint64_t bucketMask;
    intptr_t firstFree;
    MapEntry entries[1];
};

struct EntryMap {
    MapStorage* storage;

    intptr_t Scaleform_HashSetBase_findIndexCore(const EntryKey& key, uint64_t bucket) const;
    EntryValue* Scaleform_Hash_Get(const EntryKey& key) const;
};

EntryValue* EntryMap::Scaleform_Hash_Get(const EntryKey& key) const {
    MapStorage* table = storage;
    if (table) {
        const intptr_t index = Scaleform_HashSetBase_findIndexCore(key, table->bucketMask & key.hash);
        if (index >= 0) {
            MapEntry* entry = table->entries + index;
            if (entry)
                return &entry->value;
        }
    }
    return 0;
}
}   // namespace f4m_142454c50

// @f4 0x142454c90
// Scaleform::Hash<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey>,Scaleform::AllocatorLH<Scaleform::GFx::Text::StyleKe   sf_hash.h:1354
namespace f4m_142454ca0 {
// A 40-byte entry with its value at 0x18.
struct Entry_142454ca0
{
    uint8_t unk00[0x18];
    uint8_t value[0x10]; // 0x18
};

// The table: a hash mask, then the entries at 0x18.
struct Table_142454ca0
{
    uint64_t        unk00;
    uint64_t        mask;       // 0x08
    uint64_t        unk10;
    Entry_142454ca0 entries[1]; // 0x18
};

struct Key_142454ca0
{
    uint8_t  unk00[0x10];
    uint64_t hash; // 0x10
};

struct Map_142454ca0;
int64_t Scaleform_HashSetBase_findIndexCore(Map_142454ca0* map, const Key_142454ca0* key, uint64_t bucket);

struct Map_142454ca0
{
    void* Scaleform_Hash_Get_2(const Key_142454ca0* key); // find value

    Table_142454ca0* table; // 0x00
};

void* Map_142454ca0::Scaleform_Hash_Get_2(const Key_142454ca0* key)
{
    Table_142454ca0* t = table;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore(this, key, t->mask & key->hash);
        if (index >= 0)
        {
            Entry_142454ca0* entry = &t->entries[index];
            if (entry)
            {
                return entry->value;
            }
        }
    }
    return NULL;
}
}   // namespace f4m_142454ca0

// @f4 0x142454d50
// Scaleform::GFx::Text::CSSTokenizer<wchar_t>::GetNextToken   text_stylesheet.cpp:136
#pragma push_macro("Scaleform_UnicodeAlnumBits")
#pragma push_macro("Scaleform_UnicodeSpaceBits")
namespace f4m_142454d60 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp, CSSTokenizer<T>::GetNextToken
// src: PC_PDB_2019 0x142454d60

typedef size_t UPInt;
extern const char DAT_140000000[];
#define Scaleform_UnicodeSpaceBits ((const unsigned short*)(DAT_140000000 + 0x2eb5e00))
#define Scaleform_UnicodeAlnumBits ((const unsigned short*)(DAT_140000000 + 0x2eb4d00))
extern const unsigned short Scaleform_UnicodeAlphaBits[];
extern const unsigned short Scaleform_UnicodeDigitBits[];
extern const unsigned short Scaleform_UnicodeXDigitBits[];

inline int UnicodeCharIs(const unsigned short* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) return 0;
    if (offset == 1) return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

namespace Scaleform { namespace GFx { namespace Text {

template <typename T>
struct CSSToken
{
    enum TokenType
    {
        TT_Name, TT_QString, TT_WhiteSpace, TT_Number, TT_HexNumber, TT_Comma,
        TT_OpenBrace, TT_CloseBrace, TT_SemiColon, TT_Colon, TT_EOF, TT_Unknown,
    };
    TokenType       Type;
    const T*        pBase;
    UPInt           Length;

    CSSToken() : Type(TT_Unknown), pBase(0), Length(0) {}
    CSSToken(TokenType type) : Type(type), pBase(0), Length(0) {}
    bool operator== (TokenType type) { return Type == type; }
};

template <typename T>
class CSSTokenizer
{
public:
    CSSToken<T>     Text_CSSTokenizer_GetNextToken();
private:
    const T*        pCurr;
    const T*        pEnd;
    CSSToken<T>     CurrentToken;
    UPInt           LineNo;
    UPInt           ColNo;
    UPInt           LineDev;
    UPInt           ColDev;

    int Text_CSSTokenizer_IsAlpha(T c) { return UnicodeCharIs(Scaleform_UnicodeAlphaBits, c); }
    int Text_CSSTokenizer_IsDigit(T c) { return UnicodeCharIs(Scaleform_UnicodeDigitBits, c); }
    int Text_CSSTokenizer_IsXDigit(T c) { return UnicodeCharIs(Scaleform_UnicodeXDigitBits, c); }
    int IsSpace(T c) { return UnicodeCharIs(Scaleform_UnicodeSpaceBits, c); }
    int IsAlNum(T c) { return UnicodeCharIs(Scaleform_UnicodeAlnumBits, c); }
    int IsAlpha(T c) { return Text_CSSTokenizer_IsAlpha(c); }
    int IsDigit(T c) { return Text_CSSTokenizer_IsDigit(c); }
    int IsXDigit(T c) { return Text_CSSTokenizer_IsXDigit(c); }
};

template <typename T>
CSSToken<T>    CSSTokenizer<T>::Text_CSSTokenizer_GetNextToken()
{
    const T*     pstr        = NULL;

    if (CurrentToken == CSSToken<T>::TT_EOF)
        return CSSToken<T>::TT_EOF;
    pCurr += CurrentToken.Length;
    CurrentToken.pBase = pCurr;
    CurrentToken.Length = 1;
    LineNo += LineDev;
    ColNo += ColDev;
    LineDev = 0;
    ColDev = 0;
    pstr = pCurr;

    if (pstr == pEnd)
        CurrentToken = CSSToken<T>::TT_EOF;
    else
    {
    T ch = *pstr;
    if ( IsSpace(ch) )
    {
        while (1)
        {
            if (*pstr == '\n') { LineDev++; ColDev=0; }
            pstr++; ColDev++;
            if ( pstr == pEnd || !IsSpace(*pstr) )
            {
                CurrentToken.Type = CSSToken<T>::TT_WhiteSpace;
                break;
            }
            CurrentToken.Length++;
        }
    }
    else if (ch == '/')
    {
        CurrentToken.Type = CSSToken<T>::TT_WhiteSpace;
        pstr++; ColDev++;
        if (*pstr != '*')
        {
            pCurr = pEnd;
            CurrentToken.Type = CSSToken<T>::TT_EOF;
        }
        else
        {
            CurrentToken.Length++;
            CurrentToken.Type = CSSToken<T>::TT_WhiteSpace;
            bool closingComment = false;
            while (1)
            {
                if (*pstr == '\n') { LineDev++; ColDev=0; }
                pstr++; ColDev++;
                if ( pstr == pEnd )
                    break;
                else if (*pstr == '*')
                    closingComment = true;
                else if (closingComment && *pstr == '/')
                {
                    pstr++; ColDev++;
                    CurrentToken.Length++;
                    break;
                }
                else
                    closingComment = false;
                CurrentToken.Length++;
            }
        }
    }
    else if (IsAlpha(ch) || (ch == '_') || (ch == '.') || (ch == '$'))
    {
        while (1)
        {
            pstr++; ColDev++;
            if ( pstr == pEnd || !(IsAlNum(*pstr) || *pstr == '-' || *pstr == '_') )
            {
                CurrentToken.Type = CSSToken<T>::TT_Name;
                break;
            }
            CurrentToken.Length++;
        }
    }
    else if (ch == '"')
    {
        while (1)
        {
            pstr++; ColDev++;
            if ( pstr == pEnd || *pstr == '"' )
            {
                CurrentToken.Type = CSSToken<T>::TT_QString;
                ColDev++;
                CurrentToken.Length++;
                break;
            }
            CurrentToken.Length++;
        }
    }
    else if (IsDigit(ch) || (ch == '-'))
    {
        while (1)
        {
            pstr++; ColDev++;
            if ( pstr == pEnd || !(IsDigit(*pstr) || *pstr == '.') )
            {
                CurrentToken.Type = CSSToken<T>::TT_Number;
                break;
            }
            CurrentToken.Length++;
        }
        if (*pstr == '.')
        {
            CurrentToken.Length++;
            pstr++; ColDev++;
            while (1)
            {
                pstr++; ColDev++;
                if ( pstr == pEnd || !IsDigit(*pstr) )
                    break;
                CurrentToken.Length++;
            }
        }
    }
    else if (ch == '#')
    {
        while (1)
        {
            pstr++; ColDev++;
            if ( pstr == pEnd || !IsXDigit(*pstr) )
            {
                CurrentToken.Type = CSSToken<T>::TT_HexNumber;
                break;
            }
            CurrentToken.Length++;
        }
    }
    else
    {
        switch (ch)
        {
        case ',': CurrentToken.Type = CSSToken<T>::TT_Comma; break;
        case ';': CurrentToken.Type = CSSToken<T>::TT_SemiColon; break;
        case ':': CurrentToken.Type = CSSToken<T>::TT_Colon; break;
        case '{': CurrentToken.Type = CSSToken<T>::TT_OpenBrace; break;
        case '}': CurrentToken.Type = CSSToken<T>::TT_CloseBrace; break;
        default:  CurrentToken.Type = CSSToken<T>::TT_Unknown;
        }
        ColDev++;
    }
    }
    return CurrentToken;
}

template CSSToken<wchar_t> CSSTokenizer<wchar_t>::Text_CSSTokenizer_GetNextToken();

}}}

// target
}   // namespace f4m_142454d60
#pragma pop_macro("Scaleform_UnicodeAlnumBits")
#pragma pop_macro("Scaleform_UnicodeSpaceBits")

// @f4 0x142455220
// Scaleform::GFx::Text::StyleManager::GetStyle   text_stylesheet.cpp:1460
namespace f4m_142455230 {
// The string payload behind a tagged name pointer.  src: reasoned name
struct NameData {
    uint64_t length;
    uint32_t refCount;
    char chars[1];
};

// A tagged pointer to NameData.  src: reasoned name
struct Name {
    uint64_t raw;
};

void Scaleform_String_op_assign(Name* name, const Name* other);
uint64_t Scaleform_String_BernsteinHashFunction(const char* chars, uint64_t length, uint32_t seed);

// src: reasoned name
struct Entry {
    char unknown000[0x18];
    void* value;
    char unknown020[8];
};

// src: reasoned name
struct Table {
    char unknown000[8];
    uint64_t mask;
    char unknown010[8];
    Entry entries[1];
};

struct Map;
int64_t Scaleform_HashSetBase_findIndexCore(Map* map, int32_t* key, uint64_t bucket);

// src: reasoned name
struct Map {
    Table* table;

    void* Find(int32_t* key, uint64_t hash)
    {
        Table* t = table;
        if (t) {
            int64_t index = Scaleform_HashSetBase_findIndexCore(this, key, t->mask & hash);
            if (index >= 0) {
                Entry* entry = &t->entries[index];
                if (entry) {
                    void** value = &entry->value;
                    if (value)
                        return *value;
                }
            }
        }
        return 0;
    }
};

// A cached (type, name) lookup.  src: reasoned name
struct Lookup {
    char unknown000[8];
    Map map;
    int32_t type;
    char unknown014[4];
    Name name;
    uint64_t hash;
};

// Sets the key and finds its value in the table.  src: reasoned name
void* Text_StyleManager_GetStyle(Lookup* lookup, int32_t type, const Name& name)
{
    lookup->type = type;
    Scaleform_String_op_assign(&lookup->name, &name);
    NameData* data = (NameData*)(name.raw & ~3ull);
    lookup->hash = lookup->type
        + Scaleform_String_BernsteinHashFunction(data->chars, data->length & 0x7fffffffffffffffull, 0x1505);
    return lookup->map.Find(&lookup->type, lookup->hash);
}
}   // namespace f4m_142455230

// @f4 0x1424552e0
// Scaleform::GFx::Text::StyleManager::GetStyle   text_stylesheet.cpp:1466
namespace f4m_1424552f0 {
struct CountedObject_1424552f0 {
    void* unk00;                 
    long refCount;               
};

struct Subject_1424552f0 {
    virtual void unk00() = 0;    
    virtual void unk08() = 0;    
    virtual void unk10() = 0;    
    virtual void* unk18(int value, CountedObject_1424552f0** handle) = 0;  
};

struct ReleaseManager_1424552f0 {
    virtual void unk00() = 0;    
    virtual void unk08() = 0;    
    virtual void unk10() = 0;    
    virtual void unk18() = 0;    
    virtual void unk20() = 0;    
    virtual void unk28() = 0;    
    virtual void unk30() = 0;    
    virtual void unk38() = 0;    
    virtual void unk40() = 0;    
    virtual void unk48() = 0;    
    virtual void unk50() = 0;    
    virtual void unk58() = 0;    
    virtual void unk60(CountedObject_1424552f0* object) = 0;  
};

extern ReleaseManager_1424552f0* Scaleform_Memory_pGlobalHeap;

void Scaleform_String_ctor(CountedObject_1424552f0** result, const char* string, size_t length);

void* Text_StyleManager_GetStyle_2(Subject_1424552f0* subject, int value, const char* string, size_t length)
{
    CountedObject_1424552f0* handle;

    if (length == (size_t)-1) {
        length = (size_t)-1;
        do {
            ++length;
        } while (string[length] != 0);
    }

    Scaleform_String_ctor(&handle, string, length);

    void* result = subject->unk18(value, &handle);

    CountedObject_1424552f0* counted =
        (CountedObject_1424552f0*)((uintptr_t)handle & ~(uintptr_t)3);
    long before = _InterlockedExchangeAdd(&counted->refCount, -1);
    long after = before - 1;
    if (after == 0)
        Scaleform_Memory_pGlobalHeap->unk60(counted);

    return result;
}
}   // namespace f4m_1424552f0

// @f4 0x142455370
// Scaleform::GFx::Text::StyleManager::GetStyle   text_stylesheet.cpp:1473
namespace f4m_142455380 {
struct StrData_142455380 {
    char pad0[8];
    volatile long refCount;
};

struct StrRef_142455380 {
    uint64_t bits;
};

struct Heap_142455380 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern Heap_142455380* Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_SFwcslen(const char* s);
void Scaleform_String_ctor_2(StrRef_142455380* s);
void Scaleform_String_AppendString(StrRef_142455380* s, const char* str, uint64_t len);

struct Obj_142455380 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* Get(uint32_t id, StrRef_142455380* name);
};

void* Text_StyleManager_GetStyle_3(Obj_142455380* self, uint32_t id, const char* str, int64_t len)
{
    if (len == -1)
        len = Scaleform_SFwcslen(str);
    StrRef_142455380 name;
    Scaleform_String_ctor_2(&name);
    Scaleform_String_AppendString(&name, str, len);
    void* result = self->Get(id, &name);
    StrData_142455380* d = (StrData_142455380*)(name.bits & ~3ull);
    if (_InterlockedDecrement(&d->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    return result;
}
}   // namespace f4m_142455380

// @f4 0x142455410
// Scaleform::GFx::Text::TextStyleParserHandlerBase::GetStyle   text_stylesheet.cpp:626
namespace f4m_142455420 {
struct HashKey
{
    uint8_t unk00[0x10];
    uint64_t hash;
};

struct HashNode
{
    uint8_t first[0x18];
    void* second;
};

struct HashEntry
{
    intptr_t nextInChain;
    HashNode value;
};

struct HashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    HashEntry entries[1];
};

// Open hash set of nodes keyed by an object with a cached hash value.
struct NodeHashSet
{
    HashTable* table;

    intptr_t Scaleform_HashSetBase_findIndexCore(const HashKey& key, uint64_t hashValue) const;

    const HashNode* Get(const HashKey& key) const
    {
        HashTable* current = table;
        if (current)
        {
            intptr_t index = Scaleform_HashSetBase_findIndexCore(key, current->sizeMask & key.hash);
            if (index >= 0)
                return &current->entries[index].value;
        }
        return 0;
    }
};

struct NodeHash
{
    NodeHashSet set;

    void* const* Get(const HashKey& key) const
    {
        const HashNode* node = set.Get(key);
        if (node)
            return &node->second;
        return 0;
    }
};

struct NodeRegistry
{
    uint64_t unk00;
    NodeHash nodes;
};

struct NodeRegistryOwner
{
    NodeRegistry* registry;

    void* Text_TextStyleParserHandlerBase_GetStyle(const HashKey& key);
};

void* NodeRegistryOwner::Text_TextStyleParserHandlerBase_GetStyle(const HashKey& key)
{
    void* const* value = registry->nodes.Get(key);
    return value ? *value : 0;
}
}   // namespace f4m_142455420

// @f4 0x142455460
// Scaleform::GFx::Text::StyleManager::GetStyles   text_stylesheet.cpp:1486
namespace f4m_142455470 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* Text_StyleManager_GetStyles(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142455470

// @f4 0x142455470
// Scaleform::GFx::Text::StyleManager::GetTempStyleKey   text_stylesheet.h:153
namespace f4m_142455480 {
extern "C" void Scaleform_String_op_assign(void* self, void* src);
extern "C" uint64_t Scaleform_String_BernsteinHashFunction(void* data, uint64_t len, uint32_t seed);

struct Cls_142455480 {
    uint8_t unk00[0x10];
    uint32_t f10;
    uint32_t pad14;
    uint64_t f18;
    uint64_t f20;
};

extern "C" Cls_142455480* Text_StyleManager_GetTempStyleKey(Cls_142455480* self, uint32_t a, void* src)
{
    uint8_t* rdi = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<uint32_t*>(rdi) = a;
    Scaleform_String_op_assign(rdi + 8, src);
    uint64_t rcx = *reinterpret_cast<uint64_t*>(src);
    rcx &= 0xFFFFFFFFFFFFFFFCULL;
    uint64_t rdx = *reinterpret_cast<uint64_t*>(rcx);
    rcx += 0xC;
    rdx &= 0x7FFFFFFFFFFFFFFFULL;
    uint64_t rax = Scaleform_String_BernsteinHashFunction(reinterpret_cast<void*>(rcx), rdx, 0x1505);
    int64_t idx = *reinterpret_cast<int32_t*>(rdi);
    uint64_t result = static_cast<uint64_t>(idx) + rax;
    *reinterpret_cast<uint64_t*>(rdi + 0x10) = result;
    return reinterpret_cast<Cls_142455480*>(rdi);
}
}   // namespace f4m_142455480

// @f4 0x1424554d0
// Scaleform::GFx::Text::TextStyleParserHandlerBase::GetTempStyleKey   text_stylesheet.cpp:638
namespace f4m_1424554e0 {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 lengthAndFlags;
        unsigned int references;
        char data[1];
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    void operator=(const String& other);
    static unsigned __int64 BernsteinHashFunction(const void* text, unsigned __int64 length, unsigned __int64 seed);
};

namespace Render {
namespace Text {

class StyleManagerBase {
public:
    enum KeyType : int {};
};

}
}

namespace GFx {
namespace Text {

struct StyleKey {
    Render::Text::StyleManagerBase::KeyType Type;
    String Value;
    unsigned __int64 HashValue;
};

class StyleManager;

class TextStyleParserHandlerBase {
public:
    StyleManager* pManager;

protected:
    const StyleKey& GetTempStyleKey(Render::Text::StyleManagerBase::KeyType t, const String& val);
};

// src: PC_PDB_2019 0x1424554e0
const StyleKey& TextStyleParserHandlerBase::GetTempStyleKey(Render::Text::StyleManagerBase::KeyType t, const String& val)
{
    StyleKey* key = (StyleKey*)((char*)pManager + 0x10);
    key->Type = t;
    key->Value = val;
    String::DataDesc* header = (String::DataDesc*)(val.HeapTypeBits & ~static_cast<unsigned __int64>(3));
    unsigned __int64 hash = String::BernsteinHashFunction(header->data, header->lengthAndFlags & 0x7fffffffffffffffui64, 5381);
    key->HashValue = hash + key->Type;
    return *key;
}

}
}

}
}   // namespace f4m_1424554e0

// @f4 0x142455540
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleColor   text_stylesheet.cpp:808
namespace f4m_142455550 {
namespace Scaleform {
namespace Render {
namespace Text {

template <class C>
class SGMLParser {
public:
    static bool ParseHexInt(unsigned long* pval, const C* pstr, unsigned long long len);
};


struct Style_142455550 {
    char pad[0x40];
    uint32_t color;
    char pad1[0x4a - 0x44];
    uint16_t presentMask;

};

}
}

namespace GFx {
namespace Text {

struct CSSToken_142455550 {
    uint32_t type;
    const wchar_t* text;
    unsigned long long length;
};

struct TokenArray_142455550 {
    CSSToken_142455550* data;
    unsigned long long size;
};

struct StyleArray_142455550 {
    Render::Text::Style_142455550** data;
    unsigned long long size;
};

class TextStyleParserHandler_142455550 {
public:
    void Text_TextStyleParserHandler_HandleColor(const StyleArray_142455550& styles, const TokenArray_142455550& value);
};

// src: PC_PDB_2019 0x142455550 (TextStyleParserHandler<wchar_t>::HandleColor)
void TextStyleParserHandler_142455550::Text_TextStyleParserHandler_HandleColor(const StyleArray_142455550& styles, const TokenArray_142455550& value)
{
    unsigned long long index = 0;
    if (value.data[0].type == 2) {
        index = 1;
        if (value.size < 2)
            return;
    }
    const CSSToken_142455550& tok = value.data[index];
    if (tok.type != 4 || tok.length != 7)
        return;
    const wchar_t* digits = tok.text + 1;
    unsigned long colval = 0;
    Render::Text::SGMLParser<wchar_t>::ParseHexInt(&colval, digits, 6);
    unsigned long long i = 0;
    if (i < styles.size) {
        uint32_t rgb = colval & 0xffffff;
        do {
            Render::Text::Style_142455550* style = styles.data[i];
            style->color &= 0xff000000;
            style->color |= rgb;
            style->presentMask |= 1;
            ++i;
        } while (i < styles.size);
    }
}

}
}
}
}   // namespace f4m_142455550

// @f4 0x1424555d0
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleDisplay   text_stylesheet.cpp:844
namespace f4m_1424555e0 {
extern const char DAT_143029ec0[];
extern const char DAT_143029ec8[];
extern const char DAT_142c9c200[];

namespace Scaleform {

typedef uint64_t UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T>
inline T Min(T a, T b)
{
    return (a < b) ? a : b;
}

namespace Render {
namespace Text {

struct Style {
    uint64_t unk00[14];
    uint16_t unk70;
    uint16_t Flags;

    void SetDisplay(unsigned display) { Flags = (uint16_t)((Flags & 0xe7ff) | ((display & 3) << 11) | 0x100); }
};

template <class Char>
class SGMLCharIter {
public:
    static int StrCompare(const Char* p1, const char* p2, UPInt len);
};

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

template <class Char>
struct CSSToken {
    int Type;
    const Char* pStr;
    UPInt Length;
};

template <class Char>
class TextStyleParserHandler {
private:
    void HandleDisplay(const Array<Render::Text::Style*>& styles, const Array<CSSToken<Char> >& value);

    void* vtable;
    void* pData;
};

// src: PC_PDB_2019 0x1424555e0
template <>
void TextStyleParserHandler<wchar_t>::HandleDisplay(const Array<Render::Text::Style*>& styles,
                                                     const Array<CSSToken<wchar_t> >& value)
{
    UPInt idx = 0;
    if (value[0].Type == 2) {
        idx = 1;
        if (value.GetSize() < 2) {
            return;
        }
    }
    const CSSToken<wchar_t>& token = value[idx];
    if (token.Type != 0 && (token.Type != 1 || token.Length <= 2)) {
        return;
    }
    const wchar_t* pStr = token.pStr;
    UPInt len = token.Length;
    if (token.Type == 1) {
        ++pStr;
        len -= 2;
    }
    unsigned display = 1;
    if (Render::Text::SGMLCharIter<wchar_t>::StrCompare(pStr, DAT_143029ec0, Min<UPInt>(len, 6)) == 0) {
        display = 0;
    } else if (Render::Text::SGMLCharIter<wchar_t>::StrCompare(pStr, DAT_143029ec8, Min<UPInt>(len, 5)) != 0) {
        display = (Render::Text::SGMLCharIter<wchar_t>::StrCompare(pStr, DAT_142c9c200, Min<UPInt>(len, 4)) == 0) ? 2 : 0;
    }
    for (UPInt i = 0; i < styles.GetSize(); ++i) {
        styles[i]->SetDisplay(display);
    }
}

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424555e0

// @f4 0x142455860
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleFontSize   text_stylesheet.cpp:946
namespace f4m_142455870 {
struct Style {
    uint8_t pad0[0x46];
    uint16_t field_46;
    uint8_t pad48[0x2];
    uint16_t field_4a;
};

struct StyleArray {
    Style** data;
    uint64_t count;
};

struct Token {
    uint32_t type;
    uint8_t pad4[0x4];
    uint64_t text;
    uint64_t length;
};

struct TokenArray {
    Token* data;
    uint64_t count;
};

bool Text_SGMLParser_ParseFloat(float* value, const void* text, uint64_t length);

static inline void Help_1(uint64_t& num, StyleArray*& styles, float& fontSize)
{
    for (; num < (&styles->count)[0]; num += 1) {
        Style* style = styles->data[num];
        uint16_t converted;
        auto t1 = fontSize < 3276.8f ? (unsigned int)(int64_t)(fontSize * 2e+01f) : 0xffff;
        converted = t1;
        style->field_4a |= 8;
        style->field_46 = converted;
    }
}

static __forceinline void Help_2(uint64_t num, StyleArray* styles, float fontSize)
{
    Help_1(num, styles, fontSize);
}

void Text_TextStyleParserHandler_HandleFontSize(uint32_t self, StyleArray* styles, TokenArray* value)
{
    uint64_t num = 0;
    Token* tokens = value->data;
    uint64_t idx = 0;
    if (tokens[0].type == 2) {
        idx = 1;
        if (value->count < 2)
            return;
    }
    if (tokens[idx].type != 3)
        return;

    {
        float fontSize = 0.0f;
        Text_SGMLParser_ParseFloat(&fontSize, (const void*)tokens[idx].text, tokens[idx].length);

        if (fontSize == 0.0f)
            return;
        if (num > (&styles->count)[0])
            return;

        Help_2(num, styles, fontSize);
    }
}
}   // namespace f4m_142455870

// @f4 0x142455920
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleFontStyle   text_stylesheet.cpp:981
namespace f4m_142455930 {
// src: PC_PDB_2019 0x142455930 (Scaleform/GFx/Text/Text_StyleSheet.cpp)
// TextStyleParserHandler<wchar_t>::HandleFontStyle: CSS "font-style: normal | italic" sets every style's italic flag.

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Alg::Min)
namespace Alg {
template <class T>
inline T Min(const T a, const T b) { return (a < b) ? a : b; }
}

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
};

// src: Scaleform SDK (Array<T, SID, SizePolicy>: data, size, policy)
template <class T, int SID, class SizePolicy>
class Array
{
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    UPInt Policy;
};

namespace Render {
namespace Text {

// src: PC_PDB_2019 (Render::Text::TextFormat)
class TextFormat
{
public:
    void SetItalic(bool italic = true);
};

// src: PC_PDB_2019 (Render::Text::Style: the text format first)
class Style
{
public:
    TextFormat mTextFormat;
};

// src: PC_PDB_2019 (Render::Text::SGMLCharIter<Char>)
template <class Char>
class SGMLCharIter
{
public:
    static int StrCompare(const Char* dst, const char* src, UPInt len);
};

}
}

namespace GFx {
namespace Text {

// src: Scaleform SDK (CSSTokenType, the values this function tests)
enum CSSTokenType
{
    CSS_Token_Ident = 0,
    CSS_Token_String = 1,
    CSS_Token_Whitespace = 2
};

// src: PC_PDB_2019 (CSSToken<Char>)
template <class Char>
struct CSSToken
{
    CSSTokenType Type;
    const Char* pBuffer;
    UPInt Length;
};

// src: PC_PDB_2019 (TextStyleParserHandler<Char>)
template <class Char>
class TextStyleParserHandler
{
public:
    typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
    typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    void HandleFontStyle(const StyleArray& styles, const TokenArray& value);
};

template <class Char>
void TextStyleParserHandler<Char>::HandleFontStyle(const StyleArray& styles, const TokenArray& value)
{
    UPInt idx = 0;
    if (value[0].Type == CSS_Token_Whitespace)
    {
        idx = 1;
        if (value.GetSize() < 2)
            return;
    }
    const CSSToken<Char>& token = value[idx];
    if (token.Type == CSS_Token_Ident || (token.Type == CSS_Token_String && token.Length > 2))
    {
        const Char* pstr = token.pBuffer;
        UPInt len = token.Length;
        if (token.Type == CSS_Token_String)
        {
            pstr++;
            len -= 2;
        }
        if (!Render::Text::SGMLCharIter<Char>::StrCompare(pstr, "normal", Alg::Min<UPInt>(len, 6)))
        {
            for (UPInt i = 0; i < styles.GetSize(); i++)
                styles[i]->mTextFormat.SetItalic(false);
        }
        else if (!Render::Text::SGMLCharIter<Char>::StrCompare(pstr, "italic", Alg::Min<UPInt>(len, 6)))
        {
            for (UPInt i = 0; i < styles.GetSize(); i++)
                styles[i]->mTextFormat.SetItalic(true);
        }
    }
}

template class TextStyleParserHandler<wchar_t>;

}
}
}
}   // namespace f4m_142455930

// @f4 0x142455a20
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleFontWeight   text_stylesheet.cpp:1026
namespace f4m_142455a30 {
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat;
}
}
}
void Text_TextStyleParserHandler_HandleFontWeight(uint8_t *self, uint8_t *a1,uint8_t *a2);
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat {
public:
    void SetBold(bool);
};
}
}
}

int Text_SGMLCharIter_StrCompare(wchar_t *, char *, uint64_t);

void Text_TextStyleParserHandler_HandleFontWeight(uint8_t *self, uint8_t *a1,uint8_t *a2)
{
    int *v1;
    int v2;
    uint64_t v3;
    wchar_t *v4;
    uint64_t v5;
    uint64_t _Var6;

    v1 = *(int **)a2;
    v3 = 0;
    v5 = v3;
    if (((*v1 != 2) || (v5 = 1, 2 <= *(uint64_t *)(a2 + 8))) && ((v2 = v1[v5 * 6], v2 == 0 || ((v2 == 1 && (2 < *(uint64_t *)(v1 + v5 * 6 + 4))))))) {
        v4 = *(wchar_t **)(v1 + v5 * 6 + 2);
        v5 = *(uint64_t *)(v1 + v5 * 6 + 4);
        if (v2 == 1) {
            v4 = v4 + 1;
            v5 = v5 - 2;
        }
        _Var6 = 6;
        if (v5 < 6) {
            _Var6 = v5;
        }
        v2 = Text_SGMLCharIter_StrCompare(v4,"normal",_Var6);
        if (v2 == 0) {
            for (; v3 < *(uint64_t *)(a1 + 8); v3 = v3 + 1) {
                ((Scaleform::Render::Text::TextFormat *)(*(uint8_t **)(*(int64_t *)a1 + v3 * 8)))->SetBold(false);
            }
        }
        else {
            _Var6 = 4;
            if (v5 < 4) {
                _Var6 = v5;
            }
            v2 = Text_SGMLCharIter_StrCompare(v4,"bold",_Var6);
            if (v2 == 0) {
                for (; v3 < *(uint64_t *)(a1 + 8); v3 = v3 + 1) {
                    ((Scaleform::Render::Text::TextFormat *)(*(uint8_t **)(*(int64_t *)a1 + v3 * 8)))->SetBold(true);
                }
            }
        }
    }
    return;
}
}   // namespace f4m_142455a30

// @f4 0x142455b20
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleKerning   text_stylesheet.cpp:1071
namespace f4m_142455b30 {
namespace Scaleform {
struct ArrayDefaultPolicy;

template <class T, int Heap, class Policy> class Array {
public:
    size_t GetSize() const { return size; }
    const T& operator[](size_t index) const { return data[index]; }

private:
    T* data;
    size_t size;
    size_t capacity;
};

namespace Render {
namespace Text {
class TextFormat {};

struct Style {
    TextFormat textFormat;
};

extern "C" void Text_TextFormat_SetKerning(TextFormat* format, bool enabled); // TextFormat::SetKerning

template <class Char> class SGMLCharIter {
public:
    static int StrCompare(const Char* text, const char* keyword, size_t count);
};
}
}

namespace GFx {
namespace Text {
enum CSSTokenType { kIdentifier, kQuotedString, kLeadingSeparator };

template <class Char> struct CSSToken {
    CSSTokenType type;
    const Char* text;
    size_t length;
};

template <class Char> class TextStyleParserHandler {
    typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> Styles;
    typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> Tokens;
    void HandleKerning(const Styles& styles, const Tokens& tokens);
};

extern "C" const char DAT_142c937f4[5]; // "true"
extern "C" const char DAT_142c937ec[6]; // "false"

// src: PC_PDB_2019 0x142455b30
template <> void TextStyleParserHandler<wchar_t>::HandleKerning(const Styles& styles, const Tokens& tokens)
{
    size_t valueIndex = 0;
    if (tokens[0].type == kLeadingSeparator) {
        ++valueIndex;
        if (tokens.GetSize() < 2)
            return;
    }

    const CSSToken<wchar_t>& value = tokens[valueIndex];
    if (value.type != kIdentifier && (value.type != kQuotedString || value.length <= 2))
        return;

    const wchar_t* text = value.text;
    size_t length = value.length;
    if (value.type == kQuotedString) {
        ++text;
        length -= 2;
    }

    typedef Render::Text::SGMLCharIter<wchar_t> CharIter;
    if (CharIter::StrCompare(text, DAT_142c937f4, length < 4 ? length : 4) == 0) {
        for (size_t index = 0; index < styles.GetSize(); ++index)
            Render::Text::Text_TextFormat_SetKerning(&styles[index]->textFormat, true);
    } else if (CharIter::StrCompare(text, DAT_142c937ec, length < 5 ? length : 5) == 0) {
        for (size_t index = 0; index < styles.GetSize(); ++index)
            Render::Text::Text_TextFormat_SetKerning(&styles[index]->textFormat, false);
    }
}
}
}
}
}   // namespace f4m_142455b30

// @f4 0x142455c20
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleLeading   text_stylesheet.cpp:1120
namespace f4m_142455c30 {
// src: PC_PDB_2019 (namespaces, class names, member names and layouts)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned short UInt16;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
namespace Text {

    class ParagraphFormat {
    public:
        enum {
            PresentMask_Leading = 0x8
        };

        void SetLeading(SInt16 leading)
        {
            Leading = leading;
            PresentMask |= PresentMask_Leading;
        }

        char Unknown00[0x0c];
        SInt16 Leading;       // +0x0c
        char Unknown0e[0x04];
        UInt16 PresentMask;   // +0x12
    };

    struct Style {
        char mTextFormat[0x60];
        ParagraphFormat mParagraphFormat;   // +0x60
    };

    template <class Char>
    class SGMLParser {
    public:
        static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
    };

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

    enum CSSTokenType {
        Tok_Unknown = 0,
        Tok_Ident = 1,
        Tok_Whitespace = 2,
        Tok_Number = 3
    };

    template <class Char>
    struct CSSToken {
        int Type;
        const Char* pData;
        UPInt Length;
    };

    template <class Char>
    class TextStyleParserHandler {
        typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
        typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    private:
        void HandleLeading(const StyleArray& styles, const TokenArray& value);
    };

    // src: PC_PDB_2019 0x142455c30
    template <>
    void TextStyleParserHandler<wchar_t>::HandleLeading(const StyleArray& styles, const TokenArray& value)
    {
        UPInt i = 0;
        if (value[0].Type == Tok_Whitespace) {
            ++i;
            if (value.GetSize() < 2) {
                return;
            }
        }
        if (value[i].Type == Tok_Number) {
            UPInt len = value[i].Length;
            const wchar_t* pstr = value[i].pData;
            float num = 0;
            Render::Text::SGMLParser<wchar_t>::ParseFloat(&num, pstr, len);
            if (num != 0) {
                UPInt j = 0;
                if (j < styles.GetSize()) {
                    SInt16 leading = (SInt16)num;
                    for (; j < styles.GetSize(); ++j) {
                        styles[j]->mParagraphFormat.SetLeading(leading);
                    }
                }
            }
        }
    }

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142455c30

// @f4 0x142455cc0
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleLetterSpacing   text_stylesheet.cpp:1159
namespace f4m_142455cd0 {
// src: PC_PDB_2019 (namespaces, class names, member names and layouts)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned short UInt16;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
namespace Text {

    struct TextFormat {
        char beforeLetterSpacing[68];
        SInt16 LetterSpacing;
        char beforeMask[4];
        UInt16 PresentMask;
        void SetLetterSpacing(SInt16 v) { LetterSpacing = v; PresentMask |= 2; }
    };
    struct Style {
        TextFormat mTextFormat;
    };
    template <class Char>
    class SGMLParser {
    public:
        static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
    };

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

    enum CSSTokenType {
        Tok_Unknown = 0,
        Tok_Ident = 1,
        Tok_Whitespace = 2,
        Tok_Number = 3
    };

    template <class Char>
    struct CSSToken {
        int Type;
        const Char* pData;
        UPInt Length;
    };

    template <class Char>
    class TextStyleParserHandler {
        typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
        typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    private:
        void HandleLetterSpacing(const StyleArray& styles, const TokenArray& value);
    };

    // src: PC_PDB_2019 0x142455cd0
    template <>
    void TextStyleParserHandler<wchar_t>::HandleLetterSpacing(const StyleArray& styles, const TokenArray& value)
    {
        UPInt i = 0;
        if (value[0].Type == Tok_Whitespace) {
            ++i;
            if (value.GetSize() < 2) {
                return;
            }
        }
        if (value[i].Type == Tok_Number) {
            UPInt len = value[i].Length;
            const wchar_t* pstr = value[i].pData;
            float num = 0;
            Render::Text::SGMLParser<wchar_t>::ParseFloat(&num, pstr, len);
            if (num != 0) {
                UPInt j = 0;
                if (j < styles.GetSize()) {
                    SInt16 valueToSet = static_cast<SInt16>(num * 20.0f);
                    for (; j < styles.GetSize(); ++j) {
                        styles[j]->mTextFormat.SetLetterSpacing(valueToSet);
                    }
                }
            }
        }
    }

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142455cd0

// @f4 0x142455d70
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleMarginLeft   text_stylesheet.cpp:1198
namespace f4m_142455d80 {
// src: PC_PDB_2019 (namespaces, class names, member names and layouts)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned short UInt16;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
namespace Text {

    struct ParagraphFormat {
        char beforeLeftMargin[14];
        UInt16 LeftMargin;
        char beforeMask[2];
        UInt16 PresentMask;
        void SetLeftMargin(UInt16 v) { LeftMargin = v; PresentMask |= 16; }
    };
    struct Style {
        char textFormat[0x60];
        ParagraphFormat mParagraphFormat;
    };
    template <class Char>
    class SGMLParser {
    public:
        static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
    };

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

    enum CSSTokenType {
        Tok_Unknown = 0,
        Tok_Ident = 1,
        Tok_Whitespace = 2,
        Tok_Number = 3
    };

    template <class Char>
    struct CSSToken {
        int Type;
        const Char* pData;
        UPInt Length;
    };

    template <class Char>
    class TextStyleParserHandler {
        typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
        typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    private:
        void HandleMarginLeft(const StyleArray& styles, const TokenArray& value);
    };

    // src: PC_PDB_2019 0x142455d80
    template <>
    void TextStyleParserHandler<wchar_t>::HandleMarginLeft(const StyleArray& styles, const TokenArray& value)
    {
        UPInt i = 0;
        if (value[0].Type == Tok_Whitespace) {
            ++i;
            if (value.GetSize() < 2) {
                return;
            }
        }
        if (value[i].Type == Tok_Number) {
            UPInt len = value[i].Length;
            const wchar_t* pstr = value[i].pData;
            float num = 0;
            Render::Text::SGMLParser<wchar_t>::ParseFloat(&num, pstr, len);
            if (num != 0) {
                UPInt j = 0;
                if (j < styles.GetSize()) {
                    UInt16 valueToSet = static_cast<UInt16>(num);
                    for (; j < styles.GetSize(); ++j) {
                        styles[j]->mParagraphFormat.SetLeftMargin(valueToSet);
                    }
                }
            }
        }
    }

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142455d80

// @f4 0x142455e10
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleMarginRight   text_stylesheet.cpp:1233
namespace f4m_142455e20 {
struct CallbackContext;

struct TextFieldFormat
{
    int16_t size;
    uint16_t presentFields;
};

struct TextField
{
    void* dispatch;
    uint8_t objectState[0x68];
    TextFieldFormat format;
};

struct TextFieldList
{
    TextField** fields;
    size_t count;
};

struct CallbackArgument
{
    uint32_t type;
    const wchar_t* text;
    size_t length;
};

struct CallbackArguments
{
    const CallbackArgument* values;
    size_t count;
};

bool Text_SGMLParser_ParseFloat(float* result, const wchar_t* text, size_t length);

void Text_TextStyleParserHandler_HandleMarginRight(CallbackContext*, const TextFieldList& fields, const CallbackArguments& args)
{
    size_t index = 0;
    const CallbackArgument* values = args.values;
    if (values[0].type == 2)
    {
        index = 1;
        if (args.count < 2)
            return;
    }
    const CallbackArgument& argument = values[index];
    if (argument.type == 3)
    {
        float size = 0.0f;
        Text_SGMLParser_ParseFloat(&size, argument.text, argument.length);
        size_t fieldIndex = 0;
        if (size != 0.0f && fieldIndex < fields.count)
        {
            const int16_t fontSize = static_cast<int16_t>(static_cast<int64_t>(size));

            do
            {
                TextFieldFormat& format = fields.fields[fieldIndex]->format;
                format.presentFields |= 0x20;
                format.size = fontSize;
            } while (++fieldIndex < fields.count);
        }
    }
}
}   // namespace f4m_142455e20

// @f4 0x142455eb0
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleTextAlign   text_stylesheet.cpp:1268
namespace f4m_142455ec0 {
int Text_SGMLCharIter_StrCompare(wchar_t *, char *, uint64_t);

void Text_TextStyleParserHandler_HandleTextAlign(uint8_t *self, uint8_t *a1,uint8_t *a2)
{
    uint16_t *v1;
    int *v2;
    int64_t v3;
    int v4;
    uint64_t v5;
    wchar_t *v6;
    uint64_t v7;
    uint64_t _Var8;

    v2 = *(int **)a2;
    v5 = 0;
    v7 = v5;
    if (((*v2 != 2) || (v7 = 1, 2 <= *(uint64_t *)(a2 + 8))) && ((v4 = v2[v7 * 6], v4 == 0 || ((v4 == 1 && (2 < *(uint64_t *)(v2 + v7 * 6 + 4))))))) {
        v6 = *(wchar_t **)(v2 + v7 * 6 + 2);
        v7 = *(uint64_t *)(v2 + v7 * 6 + 4);
        if (v4 == 1) {
            v6 = v6 + 1;
            v7 = v7 - 2;
        }
        _Var8 = 4;
        if (v7 < 4) {
            _Var8 = v7;
        }
        v4 = Text_SGMLCharIter_StrCompare(v6,"left",_Var8);
        if (v4 == 0) {
            if (v5 < *(uint64_t *)(a1 + 8)) {
                do {
                    v5 = v5 + 1;
                    v3 = *(int64_t *)(*(int64_t *)a1 + -8 + v5 * 8);
                    v1 = (uint16_t *)(v3 + 0x72);
                    *v1 = *v1 & 63999;
                    v1 = (uint16_t *)(v3 + 0x72);
                    *v1 = *v1 | 1;
                } while (v5 < *(uint64_t *)(a1 + 8));
            }
        }
        else {
            _Var8 = 6;
            if (v7 < 6) {
                _Var8 = v7;
            }
            v4 = Text_SGMLCharIter_StrCompare(v6,"center",_Var8);
            if (v4 == 0) {
                if (v5 < *(uint64_t *)(a1 + 8)) {
                    do {
                        v5 = v5 + 1;
                        v1 = (uint16_t *)(*(int64_t *)(*(int64_t *)a1 + -8 + v5 * 8) + 0x72);
                        *v1 = *v1 | 0x601;
                    } while (v5 < *(uint64_t *)(a1 + 8));
                }
            }
            else {
                _Var8 = 5;
                if (v7 < 5) {
                    _Var8 = v7;
                }
                v4 = Text_SGMLCharIter_StrCompare(v6,"right",_Var8);
                if (v4 == 0) {
                    if (v5 < *(uint64_t *)(a1 + 8)) {
                        do {
                            v5 = v5 + 1;
                            v3 = *(int64_t *)(*(int64_t *)a1 + -8 + v5 * 8);
                            v1 = (uint16_t *)(v3 + 0x72);
                            *v1 = *v1 & 0xfbff;
                            v1 = (uint16_t *)(v3 + 0x72);
                            *v1 = *v1 | 0x201;
                        } while (v5 < *(uint64_t *)(a1 + 8));
                    }
                }
                else {
                    _Var8 = 7;
                    if (v7 < 7) {
                        _Var8 = v7;
                    }
                    v4 = Text_SGMLCharIter_StrCompare(v6,"justify",_Var8);
                    if ((v4 == 0) && (v5 < *(uint64_t *)(a1 + 8))) {
                        do {
                            v5 = v5 + 1;
                            v3 = *(int64_t *)(*(int64_t *)a1 + -8 + v5 * 8);
                            v1 = (uint16_t *)(v3 + 0x72);
                            *v1 = *v1 & 0xfdff;
                            v1 = (uint16_t *)(v3 + 0x72);
                            *v1 = *v1 | 0x401;
                        } while (v5 < *(uint64_t *)(a1 + 8));
                    }
                }
            }
        }
    }
    return;
}
}   // namespace f4m_142455ec0

// @f4 0x142456070
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleTextDecoration   text_stylesheet.cpp:1323
namespace f4m_142456080 {
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleTextDecoration
// src: PC_PDB_2019 0x142456080

namespace Scaleform {

class ArrayDefaultPolicy {};

template <class T, int N, class Policy>
class Array {
 public:
  T* Data;
  unsigned long long Size;
  unsigned long long Capacity;
};

namespace Render {
namespace Text {

class TextFormat {
 public:
  void SetUnderline(bool enable);
};

class Style : public TextFormat {};

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

enum TokenType {
  TT_Name = 0,
  TT_QString = 1,
  TT_WhiteSpace = 2
};

template <class T>
class CSSToken {
 public:
  TokenType Type;
  T* pBase;
  unsigned long long Length;
};

template <class T>
class TextStyleParserHandler {
 private:
  void HandleTextDecoration(
      Scaleform::Array<Scaleform::Render::Text::Style*, 2, ArrayDefaultPolicy> const& styles,
      Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, 2, ArrayDefaultPolicy> const& value);
};

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform

int Text_SGMLCharIter_StrCompare(const wchar_t* pBase, const char* value, unsigned long long count);
void Text_TextFormat_SetUnderline(Scaleform::Render::Text::Style* style, bool enable);

void Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleTextDecoration(
    Scaleform::Array<Scaleform::Render::Text::Style*, 2, ArrayDefaultPolicy> const& styles,
    Scaleform::Array<Scaleform::GFx::Text::CSSToken<wchar_t>, 2, ArrayDefaultPolicy> const& value) {
  Scaleform::GFx::Text::CSSToken<wchar_t>* tokens = value.Data;
  unsigned long long i = 0;
  unsigned long long start = 0;

  if (tokens[0].Type == TT_WhiteSpace) {
    start = i + 1;
    if (value.Size < 2)
      return;
  }

  const Scaleform::GFx::Text::CSSToken<wchar_t>* token = &tokens[start];
  if (token->Type != TT_Name && (token->Type != TT_QString || token->Length <= 2))
    return;

  const wchar_t* pBase = token->pBase;
  unsigned long long length = token->Length;
  if (token->Type == TT_QString) {
    ++pBase;
    length -= 2;
  }

  if (Text_SGMLCharIter_StrCompare(pBase, "none", length < 4 ? length : 4) == 0) {
    for (; i < styles.Size; ++i)
      Text_TextFormat_SetUnderline(styles.Data[i], false);
  } else if (Text_SGMLCharIter_StrCompare(pBase, "underline", length < 9 ? length : 9) == 0) {
    for (; i < styles.Size; ++i)
      Text_TextFormat_SetUnderline(styles.Data[i], true);
  }
}
}   // namespace f4m_142456080

// @f4 0x142456170
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleTextIndent   text_stylesheet.cpp:1368
namespace f4m_142456180 {
// src: PC_PDB_2019 (namespaces, class names, member names and layouts)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned short UInt16;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
namespace Text {

    struct ParagraphFormat {
        char beforeIndent[10];
        SInt16 Indent;
        char beforeMask[6];
        UInt16 PresentMask;
        void SetIndent(SInt16 v) { Indent = v; PresentMask |= 4; }
    };
    struct Style {
        char textFormat[0x60];
        ParagraphFormat mParagraphFormat;
    };
    template <class Char>
    class SGMLParser {
    public:
        static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
    };

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

    enum CSSTokenType {
        Tok_Unknown = 0,
        Tok_Ident = 1,
        Tok_Whitespace = 2,
        Tok_Number = 3
    };

    template <class Char>
    struct CSSToken {
        int Type;
        const Char* pData;
        UPInt Length;
    };

    template <class Char>
    class TextStyleParserHandler {
        typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
        typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    private:
        void HandleTextIndent(const StyleArray& styles, const TokenArray& value);
    };

    // src: PC_PDB_2019 0x142456180
    template <>
    void TextStyleParserHandler<wchar_t>::HandleTextIndent(const StyleArray& styles, const TokenArray& value)
    {
        UPInt i = 0;
        if (value[0].Type == Tok_Whitespace) {
            ++i;
            if (value.GetSize() < 2) {
                return;
            }
        }
        if (value[i].Type == Tok_Number) {
            UPInt len = value[i].Length;
            const wchar_t* pstr = value[i].pData;
            float num = 0;
            Render::Text::SGMLParser<wchar_t>::ParseFloat(&num, pstr, len);
            if (num != 0) {
                UPInt j = 0;
                if (j < styles.GetSize()) {
                    SInt16 valueToSet = static_cast<SInt16>(num);
                    for (; j < styles.GetSize(); ++j) {
                        styles[j]->mParagraphFormat.SetIndent(valueToSet);
                    }
                }
            }
        }
    }

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142456180

// @f4 0x142456260
// Scaleform::GFx::Text::CSSTokenizer<wchar_t>::IsAlpha   text_stylesheet.cpp:125
namespace f4m_142456270 {
extern uint16_t Scaleform_UnicodeAlphaBits[];

uint32_t Text_CSSTokenizer_IsAlpha(void* object, uint16_t value)
{
    uint32_t kind = Scaleform_UnicodeAlphaBits[value >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (value >> 4) & 0xf;
    uint32_t index = value & 0xf;
    uint32_t bits = Scaleform_UnicodeAlphaBits[kind + field];
    return (bits & (1u << index)) != 0;
}
}   // namespace f4m_142456270

// @f4 0x1424562b0
// Scaleform::GFx::Text::CSSTokenizer<wchar_t>::IsDigit   text_stylesheet.cpp:119
namespace f4m_1424562c0 {
extern uint16_t Scaleform_UnicodeDigitBits[];

uint32_t Text_CSSTokenizer_IsDigit(void* object, uint16_t value)
{
    uint32_t kind = Scaleform_UnicodeDigitBits[value >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (value >> 4) & 0xf;
    uint32_t index = value & 0xf;
    uint32_t bits = Scaleform_UnicodeDigitBits[kind + field];
    return (bits & (1u << index)) != 0;
}
}   // namespace f4m_1424562c0

// @f4 0x142456300
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNod   sf_hash.h:1204
namespace f4m_142456310 {
bool Scaleform_HashsetNodeEntry_IsEndOfChain(const uint64_t* self)
{
    return *self == 0xffffffffffffffffULL;
}
}   // namespace f4m_142456310

// @f4 0x142456310
// Scaleform::ConstructorMov<Scaleform::Render::Text::Style *>::IsMovable   sf_allocator.h:381
namespace f4m_142456320 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable()
{
    return true;
}
}   // namespace f4m_142456320

// @f4 0x142456320
// Scaleform::ConstructorMov<Scaleform::GFx::Text::CSSToken<wchar_t> >::IsMovable   sf_allocator.h:381
namespace f4m_142456330 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_2()
{
    return true;
}
}   // namespace f4m_142456330

// @f4 0x142456330
// Scaleform::GFx::Text::CSSTokenizer<wchar_t>::IsSpace   text_stylesheet.cpp:116
namespace f4m_142456340 {
// The two-level bit table.  src: reasoned name
extern "C" uint16_t Scaleform_UnicodeSpaceBits[];

// Decodes the bit selected by the value's page, row and bit fields.
int Text_CSSTokenizer_IsSpace(void* unused, uint16_t value)
{
    uint32_t page = Scaleform_UnicodeSpaceBits[value >> 8];
    if (page == 0)
        return 0;
    if (page == 1)
        return (int)page;

    uint32_t bits = Scaleform_UnicodeSpaceBits[page + ((value >> 4) & 0xf)];
    if (bits & (1u << (value & 0xf)))
        return 1;

    return 0;
}
}   // namespace f4m_142456340

// @f4 0x142456380
// Scaleform::GFx::Text::CSSTokenizer<wchar_t>::IsXDigit   text_stylesheet.cpp:122
namespace f4m_142456390 {
extern uint16_t Scaleform_UnicodeXDigitBits[];

uint32_t Text_CSSTokenizer_IsXDigit(void* object, uint16_t value)
{
    uint32_t kind = Scaleform_UnicodeXDigitBits[value >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (value >> 4) & 0xf;
    uint32_t index = value & 0xf;
    uint32_t bits = Scaleform_UnicodeXDigitBits[kind + field];
    return (bits & (1u << index)) != 0;
}
}   // namespace f4m_142456390

// @f4 0x1424565f0
// Scaleform::GFx::Text::CSSParser<wchar_t>::Parse   text_stylesheet.cpp:380
namespace f4m_142456600 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp, CSSParser<T>::Parse
// src: PC_PDB_2019 0x142456600

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }

    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

template<class T, int Stat> struct AllocatorGH
{
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize);

    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void Clear() { Data.Resize(0); }
    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template<class T, int Stat = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Stat>, SizePolicy> >
{
};

namespace GFx { namespace Text {

template <typename T>
struct CSSToken
{
    enum TokenType
    {
        TT_Name,
        TT_QString,
        TT_WhiteSpace,
        TT_Number,
        TT_HexNumber,
        TT_Comma,
        TT_OpenBrace,
        TT_CloseBrace,
        TT_SemiColon,
        TT_Colon,
        TT_EOF,
        TT_Unknown,
    };

    TokenType       Type;
    const T*        pBase;
    UPInt           Length;

    CSSToken() : Type(TT_Unknown), pBase(0), Length(0) {}
    CSSToken(TokenType type) : Type(type), pBase(0), Length(0) {}
    CSSToken(TokenType type, const T* pbase, UPInt sz)
        : Type(type), pBase(pbase), Length(sz) {}

    bool operator== (TokenType type)
    {
        return Type == type;
    }

    void operator+= (const CSSToken& tok)
    {
        Length += tok.Length;
    }
};

template <typename T>
class CSSTokenizer
{
public:
    CSSTokenizer(const T* buffer, UPInt len)
        : pCurr(buffer), pEnd(buffer+len), CurrentToken(CSSToken<T>::TT_Unknown),
          LineNo(1), ColNo(1), LineDev(0), ColDev(0) {}

    CSSToken<T>     GetNextToken();

    UPInt           GetLineNo()     { return LineNo; }
    UPInt           GetColNo()      { return ColNo; }

private:
    const T*        pCurr;
    const T*        pEnd;
    CSSToken<T>     CurrentToken;
    UPInt           LineNo;
    UPInt           ColNo;
    UPInt           LineDev;
    UPInt           ColDev;
};

template <typename T>
class CSSHandler
{
public:
    virtual ~CSSHandler() {}

    virtual void    OpenCSSSelectorBlock(const CSSToken<T>& name, void* pdata) = 0;
    virtual void    CloseCSSSelectorBlock(void* pdata) = 0;
    virtual void    PushCSSSelectorProperty(const CSSToken<T>& name,
        const Array< CSSToken<T> >& value,
        void* pdata) = 0;
};

template <typename T>
class CSSParser
{
private:
    enum ParseState
    {
        PS_ReadStyleName,
        PS_ReadPropertyName,
        PS_ReadPropertyValue,
        PS_Success,
        PS_Error,
    };

    CSSToken<T>             SelectorName;
    CSSToken<T>             PropertyName;
    Array< CSSToken<T> >   PropertyValue;

    bool                    bPseudoClass;
    bool                    bPropValSpool;
    UPInt                   PropValLinePos, PropValColPos;

public:
    CSSParser() : bPseudoClass(false), bPropValSpool(false) {}

    bool Parse(const T* buffer, UPInt len, CSSHandler<T>* handler, void* pdata);
};

template <typename T>
bool CSSParser<T>::Parse(const T* buffer, UPInt len, CSSHandler<T>* handler, void* pdata)
{
    bool                        done = false;
    CSSTokenizer<T>             tokens(buffer, len);
    CSSToken<T>                 token;
    ParseState                  state = PS_ReadStyleName;
    bool                        preserveToken = false;

    while ( !done )
    {
        if (state == PS_Error)
            break;
        if (!preserveToken)
            token = tokens.GetNextToken();
        else
            preserveToken = false;
        if (token == CSSToken<T>::TT_EOF)
            state = PS_Success;
        switch (state)
        {
        case PS_ReadStyleName:
            {
                switch (token.Type)
                {
                case CSSToken<T>::TT_WhiteSpace:
                    if (bPseudoClass)
                    {
                        state = PS_Error;
                    }
                    break;

                case CSSToken<T>::TT_Name:
                    if (!bPseudoClass)
                    {
                        SelectorName = token;
                        token = tokens.GetNextToken();
                        if (token == CSSToken<T>::TT_Colon)
                        {
                            SelectorName += token;
                            bPseudoClass = true;
                            break;
                        }
                        preserveToken = true;
                    }
                    else
                        SelectorName += token;
                    handler->OpenCSSSelectorBlock(SelectorName, pdata);
                    if (!preserveToken)
                        token = tokens.GetNextToken();
                    else
                        preserveToken = false;
                    if (token == CSSToken<T>::TT_WhiteSpace) token = tokens.GetNextToken();
                    switch (token.Type)
                    {
                    case CSSToken<T>::TT_Comma:
                        state = PS_ReadStyleName;
                        bPseudoClass = false;
                        break;
                    case CSSToken<T>::TT_OpenBrace:
                        state = PS_ReadPropertyName;
                        bPseudoClass = false;
                        break;
                    default:
                        state = PS_Error;
                    }
                    break;

                default:
                    state = PS_Error;
                }
                break;
            }

        case PS_ReadPropertyName:
            {
                switch (token.Type)
                {
                case CSSToken<T>::TT_WhiteSpace:   break;

                case CSSToken<T>::TT_CloseBrace:
                    handler->CloseCSSSelectorBlock(pdata);
                    state = PS_ReadStyleName;
                    break;

                case CSSToken<T>::TT_Name:
                    PropertyName = token;
                    token = tokens.GetNextToken();
                    if (token == CSSToken<T>::TT_WhiteSpace) token = tokens.GetNextToken();
                    if (token == CSSToken<T>::TT_Colon)
                        state = PS_ReadPropertyValue;
                    else
                    {
                        state = PS_Error;
                    }
                    break;

                default:
                    {
                        state = PS_Error;
                    }
                }
                break;
            }

        case PS_ReadPropertyValue:
            {
                switch (token.Type)
                {
                case CSSToken<T>::TT_SemiColon:
                    handler->PushCSSSelectorProperty(
                        PropertyName,
                        PropertyValue,
                        pdata);

                    bPropValSpool = false;
                    state = PS_ReadPropertyName;
                    break;

                case CSSToken<T>::TT_CloseBrace:
                    handler->PushCSSSelectorProperty(
                        PropertyName,
                        PropertyValue,
                        pdata);
                    handler->CloseCSSSelectorBlock(pdata);
                    bPropValSpool = false;
                    state = PS_ReadStyleName;
                    break;

                default:
                    if (!bPropValSpool)
                    {
                        PropertyValue.Clear();
                        bPropValSpool = true;
                        if (token == CSSToken<T>::TT_WhiteSpace)
                            token = tokens.GetNextToken();
                        PropValLinePos = tokens.GetLineNo();
                        PropValColPos = tokens.GetColNo();
                    }
                    PropertyValue.PushBack(token);
                }
                break;
            }
        default:
                done = true;
        }
    }
    if (state == PS_Success)
        return true;
    else
    {
        return false;
    }
}

template bool CSSParser<wchar_t>::Parse(const wchar_t*, UPInt, CSSHandler<wchar_t>*, void*);

}}}
}   // namespace f4m_142456600

// @f4 0x1424569a0
// Scaleform::GFx::Text::StyleManager::ParseCSS   text_stylesheet.cpp:1439
namespace f4m_1424569b0 {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_UTF8Util_DecodeString(void* dst, const void* src, uint64_t count);
extern "C" bool Text_StyleManager_ParseCSSImpl(void* self, void* a, void* b);

extern "C" bool Text_StyleManager_ParseCSS(void* self, const void* src, uint64_t count)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    void* buf = reinterpret_cast<void*(*)(void*, uint64_t, uint64_t)>(vtbl[0x50 / 8])(mgr, count * 2 + 2, 0);
    void* converted = Scaleform_UTF8Util_DecodeString(buf, src, count);
    bool result = Text_StyleManager_ParseCSSImpl(self, buf, converted);
    void* mgr2 = Scaleform_Memory_pGlobalHeap;
    void** vtbl2 = *reinterpret_cast<void***>(mgr2);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[0x60 / 8])(mgr2, buf);
    return result;
}
}   // namespace f4m_1424569b0

// @f4 0x142456a50
// Scaleform::ArrayData<Scaleform::Render::Text::Style *,Scaleform::AllocatorGH<Scaleform::Render::Text::Style *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142456a60 {
void Scaleform_ArrayDataBase_Reserve(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        Scaleform_ArrayDataBase_Reserve(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void Scaleform_ArrayData_PushBack(GrowableArray* array, void** value)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *value;
    }
}
}   // namespace f4m_142456a60

// @f4 0x142456ad0
// Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>,Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142456ae0 {
namespace Scaleform {

typedef uint64_t UPInt;

namespace GFx {
namespace Text {
template <class Char>
struct CSSToken {
    enum TokenType {
        Tok_Empty,
    };

    TokenType Type;
    const Char* pBase;
    UPInt Length;
};
}  // namespace Text
}  // namespace GFx

// Allocates array storage from the global heap under the stat id SID.
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count) {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p) {
            p->~T();
        }
    }
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);
};

// src: PC_PDB_2019 0x142456ae0
template <class T, class Allocator, class SizePolicy>
void ArrayData<T, Allocator, SizePolicy>::PushBack(const T& val) {
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
}

template void ArrayData<GFx::Text::CSSToken<wchar_t>, AllocatorGH<GFx::Text::CSSToken<wchar_t>, 2>, ArrayDefaultPolicy>::PushBack(
    const GFx::Text::CSSToken<wchar_t>& val);

}  // namespace Scaleform
}   // namespace f4m_142456ae0

// @f4 0x142456e50
// Scaleform::ArrayDataBase<Scaleform::Render::Text::Style *,Scaleform::AllocatorGH<Scaleform::Render::Text::Style *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142456e60 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
namespace Text {
struct Style;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142456e60
template <>
void ArrayDataBase<Scaleform::Render::Text::Style*, AllocatorGH<Scaleform::Render::Text::Style*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Render::Text::Style*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Text::Style**)Allocator::Realloc(Data, sizeof(Scaleform::Render::Text::Style*) * newCapacity);
        } else {
            Data = (Scaleform::Render::Text::Style**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Text::Style*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142456e60

// @f4 0x142456ef0
// Scaleform::ArrayDataBase<Scaleform::GFx::Text::CSSToken<wchar_t>,Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142456f00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve_142456f00(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH_POD
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
class Formatter;

class MsgFormat
{
public:
    enum ERecType : int;

    struct str_ptr
    {
        const char* Str;
        unsigned char Len;
        unsigned char ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool Allocated;
    };

    union fmt_value
    {
        Scaleform::MsgFormat::str_ptr String;
        Scaleform::MsgFormat::fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        Scaleform::MsgFormat::ERecType RecType;
        Scaleform::MsgFormat::fmt_value RecValue;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142456f00
template <>
void ArrayDataBase<Scaleform::MsgFormat::fmt_record, AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2>, ArrayDefaultPolicy>::Reserve_142456f00(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::MsgFormat::fmt_record*)Allocator::Realloc(Data, sizeof(Scaleform::MsgFormat::fmt_record) * newCapacity);
        } else {
            Data = (Scaleform::MsgFormat::fmt_record*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::MsgFormat::fmt_record) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142456f00

// @f4 0x142456f90
// Scaleform::ArrayData<Scaleform::Render::Text::Style *,Scaleform::AllocatorGH<Scaleform::Render::Text::Style *,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_142456fa0 {
extern "C" void Scaleform_ArrayDataBase_Reserve(void* self, void* param_rdx, uint64_t param_r8);

struct FUN_142334dd0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_ArrayData_Resize(FUN_142334dd0_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            Scaleform_ArrayDataBase_Reserve(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        Scaleform_ArrayDataBase_Reserve(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace f4m_142456fa0

// @f4 0x142457010
// Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>,Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_142457020 {
// Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>,
//     Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>,
//     Scaleform::ArrayDefaultPolicy>::Resize
// src: PDB 1.10.155

namespace Scaleform
{
    struct ArrayDefaultPolicy
    {
    };

    template <class T, int Alignment>
    struct AllocatorGH
    {
    };

    namespace GFx
    {
        namespace Text
        {
            template <class T>
            struct CSSToken
            {
                int Type;
                const T* pData;
                size_t Size;

                CSSToken() : Type(11), pData(0), Size(0) { }
            };
        }
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pdata, size_t size);

        T* pData;
        size_t Size;
        size_t Capacity;
    };

    template <class T, class Allocator, class SizePolicy = ArrayDefaultPolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(size_t newSize);
    };
}

typedef Scaleform::GFx::Text::CSSToken<wchar_t> CSSTokenWide;
typedef Scaleform::AllocatorGH<CSSTokenWide, 2> CSSTokenAllocator;
typedef Scaleform::ArrayData<CSSTokenWide, CSSTokenAllocator, Scaleform::ArrayDefaultPolicy> CSSTokenArray;

void Scaleform_ArrayData_Resize_2(CSSTokenArray* self, size_t newSize)
{
    size_t oldSize = self->Size;

    if (newSize < oldSize)
    {
        if (newSize < (self->Capacity >> 1))
            self->Reserve(self, newSize);
    }
    else if (newSize > self->Capacity)
    {
        self->Reserve(self, newSize + (newSize >> 2));
    }

    self->Size = newSize;

    if (newSize > oldSize)
    {
        CSSTokenWide* p = self->pData + oldSize;
        for (size_t count = newSize - oldSize; count != 0; --count)
        {
            if (p)
                new (p) CSSTokenWide();
            ++p;
        }
    }
}
}   // namespace f4m_142457020

// @f4 0x1424570a0
// Scaleform::ArrayDataBase<Scaleform::Render::Text::Style *,Scaleform::AllocatorGH<Scaleform::Render::Text::Style *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1424570b0 {
extern "C" void Scaleform_ArrayDataBase_Reserve(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1424570b0

// @f4 0x142457100
// Scaleform::ArrayDataBase<Scaleform::GFx::Text::CSSToken<wchar_t>,Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142457110 {
extern "C" void Scaleform_ArrayDataBase_Reserve_2(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_2(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_2(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_142457110

// @f4 0x142457160
// Scaleform::GFx::Text::StyleKey::Set   text_stylesheet.h:64
namespace f4m_142457170 {
#pragma pack(push, 4)
struct StringData_142457170
{
    uint64_t lengthAndFlags;    // 0x00
    char chars[1];              // 0x0c in original; see below
};
#pragma pack(pop)

struct StringData2_142457170
{
    uint64_t lengthAndFlags;    // 0x00
    uint32_t extra;             // 0x08
    char chars[1];              // 0x0c
};

struct StringRef_142457170
{
    uintptr_t bits;
};

struct Part_142457170 { uint64_t v; };

void Scaleform_String_op_assign(Part_142457170* dst, const StringRef_142457170* src);
uint64_t Scaleform_String_BernsteinHashFunction(const char* chars, uint64_t length, uint32_t seed);

struct Key_142457170
{
    int32_t type;               // 0x00
    Part_142457170 name;        // 0x08
    int64_t hash;               // 0x10

    void Text_StyleKey_Set(int32_t t, const StringRef_142457170& s);
};

void Key_142457170::Text_StyleKey_Set(int32_t t, const StringRef_142457170& s)
{
    type = t;
    Scaleform_String_op_assign(&name, &s);
    const StringData2_142457170* data = (const StringData2_142457170*)(s.bits & ~(uintptr_t)3);
    int64_t h = Scaleform_String_BernsteinHashFunction(data->chars, data->lengthAndFlags & 0x7fffffffffffffffULL, 0x1505);
    hash = (int64_t)type + h;
}
}   // namespace f4m_142457170

// @f4 0x1424571e0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:829
namespace f4m_1424571f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424571f0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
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
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class MemoryHeap;
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall Alloc(UPInt size)                                       ;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
    static MemoryHeap*  __stdcall GetHeapByAddress(const void* p)  ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) ;            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void* pheapAddr, UPInt size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    PushBack(const ValueType& val);
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
namespace UTF8Util
{
    UPInt    __stdcall DecodeStringSafe(wchar_t *pbuff, UPInt buffLen, const char* putf8str, SPInt bytesLen = -1);
}
}
namespace Scaleform { namespace Alg {
inline UByte UpperBit(UPInt val);
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    ~String()
    {
        GetData()->Release();
    }
    void        AppendString(const wchar_t* pstr, SPInt len = -1);
};
class StringLH : public String
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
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
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
    enum { HashMinSize = 8 };
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    HashSetBase() : pTable(0)                       {   }
    void Clear();
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    void CheckExpand(void* pmemAddr)
    {
        if (pTable == 0)
        {
            setRawCapacity(pmemAddr, HashMinSize);
        }
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }
private:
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
    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    void    setRawCapacity(void* pheapAddr, UPInt newSize)
    {
        if (newSize == 0)
        {
            Clear();
            return;
        }
        if (newSize < HashMinSize)
            newSize = HashMinSize;
        else
        {
            int bits = Alg::UpperBit(newSize-1) + 1;
            newSize = UPInt(1) << bits;
        }
        SelfType  newHash;
        newHash.pTable = (TableType*)
            Allocator::Alloc(
                pheapAddr,
                sizeof(TableType) + sizeof(Entry) * newSize,
                "c:\\users\\chaosen3\\f4decomp\\ready\\sflayout\\shadow_kept\\src\\kernel\\SF_Hash.h", 850);
        newHash.pTable->EntryCount = 0;
        newHash.pTable->SizeMask = newSize - 1;
        UPInt i, n;
        for (i = 0; i < newSize; i++)
            newHash.E(i).NextInChain = -2;
        if (pTable)
        {
            for (i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry*  e = &E(i);
                if (e->IsEmpty() == false)
                {
                    newHash.Add(pheapAddr, e->Value);
                    e->Clear();
                }
            }
            Allocator::Free(pTable);
        }
        pTable = newHash.pTable;
        newHash.pTable = 0;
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        NodeRef(const C& f, const U& s) ;
        inline UPInt GetHash() const            ;
    };
     HashNode(const NodeRef& src) ;
    inline UPInt GetHash() const           { return HashF()(First); }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    HashsetNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const             { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt hashValue)        ;
    void    Clear()
    {
        Value.~C();
        NextInChain = -2;
    }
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct Style : public NewOverrideBase<StatRender_Text_Mem>
{
    Style(MemoryHeap *pheap) ;
    void                Reset();
};
class StyleManagerBase
{
public:
    enum KeyType
    {
        CSS_Tag   = 0,
        CSS_Class = 1,
        CSS_None  = 2
    };
};
}}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
namespace GFx {
namespace Text {
using Render::Text::StyleManagerBase;
using Render::Text::Style;
struct StyleKey
{
    typedef StyleManagerBase::KeyType KeyType;
    KeyType     Type;
    StringLH    Value;
    UPInt       HashValue;
};
template<class C>
class StyleHashFunc
{
public:
    UPInt   operator() (const C &str) const
    {
        return str.HashValue;
    }
};
typedef HashUncachedLH<StyleKey, Style*,
    StyleHashFunc<StyleKey>, StatMV_Text_Mem> StyleHash;
class StyleManager : public Render::Text::StyleManagerBase
{
    friend class TextStyleParserHandlerBase;
public:
    bool ParseCSS(const char* buffer, UPInt len);
private:
    template <typename Char>
    bool ParseCSSImpl(const Char* buffer, UPInt len);
private:
    StyleHash         Styles;
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
template <typename T>
struct CSSToken
{
    const T*        pBase;
    UPInt           Length;
};
template <typename T>
class CSSHandler
{
public:
    virtual void    OpenCSSSelectorBlock(const CSSToken<T>& name, void* pdata) = 0;
};
template <typename T>
class CSSParser
{
public:
    bool Parse(const T* buffer, UPInt len, CSSHandler<T>* handler, void* pdata);
};
class TextStyleParserHandlerBase
{
protected:
    TextStyleParserHandlerBase(StyleManager* manager) ;
    Style* GetStyle(const StyleKey& key);
    void AddStyle(const StyleKey& key, Style* pstyle)
    {
        pManager->Styles.Add(key, pstyle);
    }
    const StyleKey&  GetTempStyleKey(StyleKey::KeyType t, const String& val);
    StyleManager*        GetTextStyleManager() const ;
private:
    StyleManager*        pManager;
};
template <typename T>
class TextStyleParserHandler : public CSSHandler<T>, public TextStyleParserHandlerBase
{
public:
    TextStyleParserHandler(StyleManager* manager) : TextStyleParserHandlerBase(manager) {}
    void OpenCSSSelectorBlock(const CSSToken<T>& name, void* pdata);
};
template <typename T>
void TextStyleParserHandler<T>::OpenCSSSelectorBlock(const CSSToken<T>& name, void* pdata)
{
    String keystr;
    StyleKey::KeyType type = StyleManager::CSS_Tag;
    if (name.Length > 0 && name.pBase[0] == '.')
    {
        type = StyleManager::CSS_Class;
        keystr.AppendString(name.pBase+1, name.Length-1);
    }
    else
        keystr.AppendString(name.pBase, name.Length);
    const StyleKey& key = GetTempStyleKey(type, keystr);
    Style* pstyle = GetStyle(key);
    if (!pstyle)
    {
        MemoryHeap* pheap = Memory::GetHeapByAddress(GetTextStyleManager());
        pstyle = new(pheap) Style(pheap);
        AddStyle(key, pstyle);
    }
    else
    {
        pstyle->Reset();
    }
    Array<Style*>* parr = (Array<Style*>*)pdata;
    parr->PushBack(pstyle);
}
template <typename Char>
bool StyleManager::ParseCSSImpl(const Char* buffer, UPInt len)
{
    CSSParser<Char> parser;
    Array<Style*> selectors;
    TextStyleParserHandler<Char> handler(this);
    return parser.Parse(buffer, len, &handler, &selectors);
}
typedef HashNode<StyleKey, Style*, StyleHashFunc<StyleKey> > StyleNode;
}}}
template void Scaleform::HashSetBase<
    Scaleform::GFx::Text::StyleNode,
    Scaleform::GFx::Text::StyleNode::NodeHashF,
    Scaleform::GFx::Text::StyleNode::NodeAltHashF,
    Scaleform::AllocatorLH<Scaleform::GFx::Text::StyleKey, Scaleform::GFx::StatMV_Text_Mem>,
    Scaleform::HashsetNodeEntry<Scaleform::GFx::Text::StyleNode, Scaleform::GFx::Text::StyleNode::NodeHashF>
>::setRawCapacity(void*, Scaleform::UPInt);

}   // namespace f4m_1424571f0
