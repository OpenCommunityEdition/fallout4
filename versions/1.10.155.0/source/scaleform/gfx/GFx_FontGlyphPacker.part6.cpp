#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x14239e340
// Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey,unsigned int,Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>::operator==<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>   sf_hash.h:1156
namespace f4m_14239e350 {
extern "C" {
    bool Scaleform_GFx_IsEqualGeometry(void* param_rcx, void* param_rdx);
}

bool Scaleform_HashNode_op_equals(void* param_rcx, void** param_rdx)
{
    void* ptr_rcx = *(void**)param_rcx;
    void* ptr_rdx = *param_rdx;

    if (ptr_rcx == ptr_rdx)
    {
        void* arg_rcx = *(void**)((uint8_t*)param_rcx + 8);
        void* arg_rdx = *(void**)((uint8_t*)param_rdx + 8);

        if (Scaleform_GFx_IsEqualGeometry(arg_rcx, arg_rdx))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14239e350

// @f4 0x14239e460
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey,unsigned int,Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>,Scaleform::HashNode<Scaleform::GFx::FontGly   sf_hash.h:383
namespace f4m_14239e470 {
// src: reasoned (a key: a pointer and a 32-bit id)
struct Key_14239e470
{
    uint64_t pointer; // 0x00
    uint64_t unk08;
    uint32_t id;      // 0x10
};

// src: reasoned (the table block: mask at 0x08, 0x30-byte entries from 0x20)
struct Table_14239e470
{
    uint64_t unk00;
    uint64_t mask;    // 0x08
    uint8_t  unk10[0x10];
    uint8_t  entries[1]; // 0x20
};

// src: reasoned
struct Map_14239e470
{
    void*   Scaleform_HashSetBase_GetAlt(const Key_14239e470* key);
    int64_t Scaleform_HashSetBase_findIndexCore(const Key_14239e470* key, uint64_t hash);

    Table_14239e470* table; // 0x00
};

// The entry for the key, or NULL.
void* Map_14239e470::Scaleform_HashSetBase_GetAlt(const Key_14239e470* key)
{
    if (table)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore(key, (key->id ^ (key->pointer >> 6) ^ key->pointer) & table->mask);
        if (index >= 0)
            return table->entries + index * 0x30;
    }
    return NULL;
}
}   // namespace f4m_14239e470

// @f4 0x14239e870
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey,unsigned int,Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>,Scaleform::HashNode<Scaleform::GFx::FontGly   sf_hash.h:700
namespace f4m_14239e880 {
namespace Scaleform
{
namespace Render
{
class ShapeDataInterface;
}

namespace GFx
{
class FontResource;

bool IsEqualGeometry(const Render::ShapeDataInterface& shape1,
                     const Render::ShapeDataInterface& shape2);

namespace FontGlyphPacker
{
class GlyphGeometryKey
{
public:
    bool operator==(const GlyphGeometryKey& other) const
    {
        return pFont == other.pFont && IsEqualGeometry(*pShape, *other.pShape);
    }

private:
    const FontResource* pFont;
    const Render::ShapeDataInterface* pShape;
    unsigned long Hash;
};
}
}

template <class Key, int SID>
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
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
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

typedef GFx::FontGlyphPacker::GlyphGeometryKey GeometryKey;
typedef HashNode<GeometryKey, unsigned int, GeometryKey> GeometryNode;
typedef HashsetCachedNodeEntry<GeometryNode, GeometryNode::NodeHashF> GeometryEntry;
typedef HashSetBase<GeometryNode, GeometryNode::NodeHashF, GeometryNode::NodeAltHashF,
                    AllocatorLH<GeometryKey, 2>, GeometryEntry> GeometryHashSet;

// src: PC_PDB_2019 0x14239e880
template <>
template <>
intptr_t GeometryHashSet::findIndexCore<GeometryKey>(const GeometryKey& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const GeometryEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != GeometryEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == GeometryEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return GeometryEntry::EndOfChain;
}
}
}   // namespace f4m_14239e880

// @f4 0x14239eb10
// Scaleform::GFx::FontGlyphPacker::FontGlyphPacker   gfx_fontglyphpacker.cpp:168
namespace f4m_14239eb20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object2* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    uint8_t pad50[0xd8];
    unsigned char m128; // +0x128
    uint8_t pad129[0x2cf];
    void* m3f8; // +0x3f8
    unsigned char m400; // +0x400
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

extern unsigned char DAT_142f00cf0[];
extern void* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountImpl_AddRef(void*);
void* Render_RectPacker_ctor(void*);
void* Render_Rasterizer_ctor(void*, void*);

Object* GFx_FontGlyphPacker_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, unsigned char apArg7)
{
    apArg1->m8 = 1;
    apArg1->m10 = (Object2*)apArg2;
    apArg1->m0 = DAT_142f00cf0;
    (&apArg1->m18)[0] = 0x30;
    (&apArg1->m1c)[0] = 3;
    apArg1->m20 = 0x400;
    apArg1->m24 = 0x400;
    (&apArg1->m28)[0] = apArg5;
    if (apArg3 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg3);
    }
    apArg1->m30 = apArg3;
    if (apArg4 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg4);
    }
    (&apArg1->m38)[0] = apArg4;
    apArg1->m40 = apArg6;
    Render_RectPacker_ctor(&apArg1->m48);
    Render_Rasterizer_ctor(&apArg1->m128, Scaleform_Memory_pGlobalHeap);
    apArg1->m3f8 = 0;
    Object2* value5 = (&apArg1->m10)[0];
    apArg1->m400 = apArg7;
    if (0 != value5)
    {
        apArg1->m18 = value5->m18;
        apArg1->m1c = value5->m1c;
        apArg1->m20 = value5->m20;
        apArg1->m24 = value5->m24;
    }
    apArg1->m48 = apArg1->m20;
    apArg1->m4c = apArg1->m24;
    return apArg1;
}
}   // namespace f4m_14239eb20

// @f4 0x14239ef30
// Scaleform::GFx::FontGlyphPacker::~FontGlyphPacker   gfx_fontglyphpacker.cpp:177
namespace f4m_14239ef40 {
class HandleManager_14239ef40;

class Manager_14239ef40
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern HandleManager_14239ef40* Scaleform_Memory_pGlobalHeap;

struct TableEntry_14239ef40
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Table_14239ef40
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry_14239ef40 entries[1];
};

struct TableRef_14239ef40
{
    Table_14239ef40* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (table->entries[index].key != -2)
                    table->entries[index].key = -2;
            }
            ((Manager_14239ef40*)Scaleform_Memory_pGlobalHeap)->unk60(table);
            table = 0;
        }
    }
};

struct Object_14239ef40
{
    const void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
    void* unk38;
    uint8_t unk40[0x20];
    uint64_t unk60;
    uint8_t unk68[0x20];
    uint8_t unk88[0x28];
    uint64_t unkB0;
    uint8_t unkB8[0x20];
    uint64_t unkD8;
    uint8_t unkE0[0x20];
    void* unk100;
    void* unk108;
    void* unk110;
    uint8_t unk118[0x10];
    const void* vtable128;
    uint8_t unk130[0x2c8];
    TableRef_14239ef40 tableRef;
    uint8_t unk400[0x38];
};

extern const char DAT_142f00cf0;
extern void* DAT_142eeade0;

void Render_LinearHeap_ClearAndRelease(void* member);
void Scaleform_ArrayPagedBase_ClearAndRelease(void* member);
void Scaleform_ArrayPagedBase_ClearAndRelease_2(void* member);
void Scaleform_ArrayPagedBase_ClearAndRelease_3(void* member);
void Scaleform_ArrayPagedBase_ClearAndRelease_4(void* member);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_RefCountNTSImplCore_dtor(void* object);

void GFx_FontGlyphPacker_dtor(Object_14239ef40* object)
{
    object->vtable = &DAT_142f00cf0;
    object->tableRef.Clear();

    Render_LinearHeap_ClearAndRelease(&object->unk130);

    object->vtable128 = &DAT_142eeade0;
    Scaleform_ArrayPagedBase_ClearAndRelease(&object->unk100);
    Scaleform_ArrayPagedBase_ClearAndRelease_2(&object->unkD8);
    Scaleform_ArrayPagedBase_ClearAndRelease_3(&object->unkB0);
    Scaleform_ArrayPagedBase_ClearAndRelease_4(&object->unk88);
    Scaleform_ArrayPagedBase_ClearAndRelease_4(&object->unk60);

    if (object->unk38)
        Scaleform_RefCountImpl_Release(object->unk38);
    if (object->unk30)
        Scaleform_RefCountImpl_Release(object->unk30);

    Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace f4m_14239ef40

// @f4 0x14239f0d0
// Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey::operator==   gfx_fontglyphpacker.h:86
namespace f4m_14239f0e0 {
extern "C" {
    bool Scaleform_GFx_IsEqualGeometry(void* param_rcx, void* param_rdx);
}

bool FontGlyphPacker_GlyphGeometryKey_op_equals(void* param_rcx, void** param_rdx)
{
    void* ptr_rcx = *(void**)param_rcx;
    void* ptr_rdx = *param_rdx;

    if (ptr_rcx == ptr_rdx)
    {
        void* arg_rcx = *(void**)((uint8_t*)param_rcx + 8);
        void* arg_rdx = *(void**)((uint8_t*)param_rdx + 8);

        if (Scaleform_GFx_IsEqualGeometry(arg_rcx, arg_rdx))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14239f0e0

// @f4 0x14239f1d0
// Scaleform::GFx::FontGlyphPacker::`scalar deleting destructor'
namespace f4m_14239f1e0 {
struct DeletingDestructorAllocator
{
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
    virtual void Free(void* object) = 0;
};

extern DeletingDestructorAllocator* Scaleform_Memory_pGlobalHeap;
void GFx_FontGlyphPacker_dtor(void* object);

// src: REASONED (destruction followed by optional storage release)
void* DestroyAndMaybeFreeObject(void* object, unsigned int flags)
{
    GFx_FontGlyphPacker_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}
}   // namespace f4m_14239f1e0

// @f4 0x14239f210
// Scaleform::Hash<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey,unsigned int,Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey,Scaleform::AllocatorLH<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKe   sf_hash.h:1300
namespace f4m_14239f220 {
struct Input {
  uint64_t value;
  uint64_t extraData;
  uint32_t extra;
};

struct LocalData {
  Input *input;
  void *data;
};

void Scaleform_HashSetBase_add(void *object, void *sameObject, LocalData *local,
                   uint64_t hash);

void Scaleform_Hash_Add(void *object, Input *input, void *data) {
  LocalData local;
  local.input = input;
  local.data = data;
  uint64_t hash = input->extra;
  hash ^= input->value >> 6;
  hash ^= input->value;
  Scaleform_HashSetBase_add(object, object, &local, hash);
}
}   // namespace f4m_14239f220

// @f4 0x14239f250
// Scaleform::Render::RectPacker::AddRect   render_rectpacker.h:75
namespace f4m_14239f260 {
// src: PC_PDB_2019 0x14239f260

namespace Scaleform {
typedef unsigned __int64 UPInt;
class MemoryHeap;

template <class T, int SID> struct AllocatorPagedLH_POD { MemoryHeap* pHeap; };

template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
    enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };
    void PushBack(const T& val)
    {
        UPInt page = Size >> PageSh;
        if (page >= NumPages)
            allocatePage(page);
        Pages[page][Size & PageMask] = val;
        ++Size;
    }
private:
    void allocatePage(UPInt nb);
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T, int PageSh, int PtrPoolInc, int SID>
class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> > {};

namespace Render {
class RectPacker {
public:
    struct RectType { unsigned x; unsigned y; unsigned Id; };
    struct PackType { unsigned Width; unsigned Height; unsigned StartRect; unsigned NumRects; };
    struct NodeType { unsigned x, y, w, h, id, Child; };
    void AddRect(unsigned w, unsigned h, unsigned id);

    unsigned Width;
    unsigned Height;
    unsigned NumPacked;
    unsigned MinWidth;
    unsigned MinHeight;
    ArrayPagedLH_POD<RectType, 8, 64, 2> SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, 2> PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, 2> Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, 2> PackTree;
    ArrayPagedLH_POD<unsigned, 6, 64, 2> Failed;
};

void RectPacker::AddRect(unsigned w, unsigned h, unsigned id)
{
    if (w && h && w <= Width && h <= Height)
    {
        RectType r;
        r.x = w;
        r.y = h;
        r.Id = id;
        SrcRects.PushBack(r);
    }
    else
    {
        Failed.PushBack(id);
    }
}
}
}
}   // namespace f4m_14239f260

// @f4 0x14239fa50
// Scaleform::GFx::GFx_GenerateFontBitmaps   gfx_fontglyphpacker.cpp:614
namespace f4m_14239fa60 {
// The engine's generic allocator singleton.  src: reasoned name
struct AllocatorVtbl {
    void* entries[10];                                                  // 0x00..0x48
    void* (__fastcall* allocate)(void* self, uint32_t size, uint32_t align);  // 0x50
};

struct Allocator {
    AllocatorVtbl* vtbl;  // 0x00
};

extern "C" Allocator* Scaleform_Memory_pGlobalHeap;

// Builds the request object and returns it (or null).  src: reasoned name
extern "C" void* GFx_FontGlyphPacker_ctor(void* self, void* target, void* a3, void* a4,
                               void* a5, void* a6, uint8_t a7);
// Dispatches the finished request.  src: reasoned name
extern "C" void GFx_FontGlyphPacker_GenerateFontBitmaps(void* request, void* a2);
// Drops one reference on the request.  src: reasoned name
extern "C" void Scaleform_RefCountNTSImpl_Release(void* request);

// Creates a request object for the caller and hands it to the dispatcher.
// src: reasoned name
void Scaleform_GFx_GFx_GenerateFontBitmaps(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, uint8_t a7)
{
    if (self == NULL)
        return;
    if (a3 == NULL)
        return;

    Allocator* allocator = Scaleform_Memory_pGlobalHeap;
    void* request = allocator->vtbl->allocate(allocator, 0x408, 0);
    if (request != NULL)
        request = GFx_FontGlyphPacker_ctor(request, self, a3, a4, a5, a6, a7);
    else
        request = NULL;

    GFx_FontGlyphPacker_GenerateFontBitmaps(request, a2);
    if (request != NULL)
        Scaleform_RefCountNTSImpl_Release(request);
}
}   // namespace f4m_14239fa60

// @f4 0x14239fd10
// Scaleform::Hash<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey,unsigned int,Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey,Scaleform::AllocatorLH<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKe   sf_hash.h:1349
namespace f4m_14239fd20 {
struct Key_14239fd20
{
    uint64_t id;            // 0x00
    uint64_t pad08;         // 0x08
    uint32_t extra;         // 0x10
};

struct Entry_14239fd20
{
    char pad00[0x18];
    uint64_t value;         // 0x18
    char pad20[0x10];
};

struct Header_14239fd20
{
    uint64_t pad00;
    uint64_t mask;          // 0x08
    char pad10[0x10];
    Entry_14239fd20 entries[1]; // 0x20
};

struct Table_14239fd20;
int64_t Scaleform_HashSetBase_findIndexCore(Table_14239fd20* self, const Key_14239fd20* key, uint64_t hash);

struct Table_14239fd20
{
    void* Scaleform_Hash_Get(const Key_14239fd20* key);

    Header_14239fd20* header;   // 0x00
};

void* Table_14239fd20::Scaleform_Hash_Get(const Key_14239fd20* key)
{
    if (header)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore(this, key, (key->extra ^ (key->id >> 6) ^ key->id) & header->mask);
        if (index >= 0)
        {
            Entry_14239fd20* e = header->entries + index;
            if (e)
                return &e->value;
        }
    }
    return 0;
}
}   // namespace f4m_14239fd20

// @f4 0x1423a0f00
// Scaleform::GFx::FontGlyphPacker::packGlyphRects   gfx_fontglyphpacker.cpp:292
namespace f4m_1423a0f10 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontGlyphPacker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423a0f10
extern "C" float floorf(float x);
extern "C" float ceilf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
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
class Stat
{
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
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
template<int Stat>
class NewOverrideBase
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T>
class ConstructorCPP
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
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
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
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class String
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
};
}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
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
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class   ImageCreator;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
protected:
    StateType       SType;
};
class FontPackParams : public State
{
public:
    struct TextureConfig
    {
        int     NominalSize;
        int     PadPixels;
        int     TextureWidth, TextureHeight;
    };
public:
    bool            GetUseSeparateTextures() const    { return SeparateTextures; }
private:
    TextureConfig   PackTextureConfig;
    bool            SeparateTextures;
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
public:
    static void DestructArrayPaged (T**, UPInt, UPInt, UPInt, UPInt) {}
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void Clear()
    {
        Allocator::DestructArrayPaged(Pages, 0, Size, PageShift, PageMask);
        Size = 0;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
namespace GFx {
class FontResource : public Resource
{
};
}}
namespace Scaleform { namespace Render {
class RectPacker
{
    enum { SID = Stat_Default_Mem };
public:
    struct RectType
    {
        unsigned x, y, Id;
    };
    struct PackType
    {
        unsigned StartRect;
        unsigned NumRects;
    };
    void Clear()
    {
        SrcRects.Clear();
        PackedRects.Clear();
        Packs.Clear();
        PackTree.Clear();
        Failed.Clear();
    }
    void AddRect(unsigned w, unsigned h, unsigned id);
    void Pack();
    UPInt           GetNumPacks()          const { return Packs.GetSize(); }
    const PackType& GetPack(UPInt packIdx) const { return Packs[packIdx]; }
    const RectType& GetRect(const PackType& pack, unsigned rectIdx) const
    {
        return PackedRects[pack.StartRect + rectIdx];
    }
private:
    struct NodeType
    {
    };
    unsigned                                Width;
    unsigned                                Height;
    unsigned                                NumPacked;
    unsigned                                MinWidth;
    unsigned                                MinHeight;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, SID>  Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, SID>  PackTree;
    ArrayPagedLH_POD<unsigned, 6, 64, SID>  Failed;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class FontGlyphPacker : public RefCountBaseNTS<FontGlyphPacker, Stat_Default_Mem>
{
    struct GlyphInfo
    {
        FontResource*   pFont;
        unsigned        GlyphIndex;
        unsigned        GlyphReuse;
        unsigned        TextureIdx;
        RectF           Bounds;
        Render::PointF  Origin;
    };
private:
    unsigned packGlyphRects(Array<GlyphInfo>* glyphs,
                        unsigned start, unsigned end, unsigned texIdx);
    unsigned packGlyphRects(Array<GlyphInfo>* glyphs);
    FontPackParams*                 pFontPackParams;
    FontPackParams::TextureConfig   PackTextureConfig;
    ResourceId*                     pTextureIdGen;
    Ptr<ImageCreator>               pImageCreator;
    Ptr<Log>                        pLog;
    MemoryHeap*                     pFontHeap;
    Render::RectPacker              Packer;
};
}}
namespace Scaleform { namespace GFx {
// @f4-second-body 0x1423a1280
unsigned FontGlyphPacker::packGlyphRects(Array<GlyphInfo>* glyphs,
                                         unsigned start, unsigned end, unsigned texIdx)
{
    Packer.Clear();
    unsigned i, j, w, h;
    for (i = start; i < end; i++)
    {
        const GlyphInfo& gi = (*glyphs)[i];
        if(gi.GlyphReuse == ~0U)
        {
            w = int(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = int(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            Packer.AddRect(w, h, i);
        }
    }
    Packer.Pack();
    for (i = 0; i < Packer.GetNumPacks(); i++)
    {
        const Render::RectPacker::PackType& pack = Packer.GetPack(i);
        for(j = 0; j < pack.NumRects; j++)
        {
            const Render::RectPacker::RectType& rect = Packer.GetRect(pack, j);
            GlyphInfo& gi = (*glyphs)[rect.Id];
            w = unsigned(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = unsigned(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            gi.Origin.x   = float(rect.x) - gi.Bounds.x1;
            gi.Origin.y   = float(rect.y) - gi.Bounds.y1;
            gi.Bounds.x1  = float(rect.x);
            gi.Bounds.y1  = float(rect.y);
            gi.Bounds.x2  = float(rect.x + w);
            gi.Bounds.y2  = float(rect.y + h);
            gi.TextureIdx = texIdx + i;
        }
    }
    return (unsigned)(texIdx + Packer.GetNumPacks());
}
unsigned FontGlyphPacker::packGlyphRects(Array<GlyphInfo>* glyphs)
{
    unsigned numTextures = 0;
    if(pFontPackParams->GetUseSeparateTextures())
    {
        unsigned i;
        unsigned start = 0;
        for (i = 1; i < glyphs->GetSize(); i++)
        {
            if ((*glyphs)[i-1].pFont != (*glyphs)[i].pFont)
            {
                numTextures = packGlyphRects(glyphs, start, i, numTextures);
                start = i;
            }
        }
        numTextures = packGlyphRects(glyphs, start, (unsigned)glyphs->GetSize(), numTextures);
    }
    else
    {
        numTextures = packGlyphRects(glyphs, 0, (unsigned)glyphs->GetSize(), 0);
    }
    return numTextures;
}
}}
}   // namespace f4m_1423a0f10

// @f4 0x1423a1270
// Scaleform::GFx::FontGlyphPacker::packGlyphRects   gfx_fontglyphpacker.cpp:255
namespace f4m_1423a1280 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontGlyphPacker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423a1280
extern "C" float floorf(float x);
extern "C" float ceilf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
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
class Stat
{
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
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
template<int Stat>
class NewOverrideBase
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T>
class ConstructorCPP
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
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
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
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class String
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
};
}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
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
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class   ImageCreator;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FontPackParams : public State
{
public:
    struct TextureConfig
    {
        int     NominalSize;
        int     TextureWidth, TextureHeight;
    };
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
public:
    static void DestructArrayPaged (T**, UPInt, UPInt, UPInt, UPInt) {}
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void Clear()
    {
        Allocator::DestructArrayPaged(Pages, 0, Size, PageShift, PageMask);
        Size = 0;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
namespace GFx {
class FontResource : public Resource
{
};
}}
namespace Scaleform { namespace Render {
class RectPacker
{
    enum { SID = Stat_Default_Mem };
public:
    struct RectType
    {
        unsigned x, y, Id;
    };
    struct PackType
    {
        unsigned StartRect;
        unsigned NumRects;
    };
    void Clear()
    {
        SrcRects.Clear();
        PackedRects.Clear();
        Packs.Clear();
        PackTree.Clear();
        Failed.Clear();
    }
    void AddRect(unsigned w, unsigned h, unsigned id);
    void Pack();
    UPInt           GetNumPacks()          const { return Packs.GetSize(); }
    const PackType& GetPack(UPInt packIdx) const { return Packs[packIdx]; }
    const RectType& GetRect(const PackType& pack, unsigned rectIdx) const
    {
        return PackedRects[pack.StartRect + rectIdx];
    }
private:
    struct NodeType
    {
    };
    unsigned                                Width;
    unsigned                                Height;
    unsigned                                NumPacked;
    unsigned                                MinWidth;
    unsigned                                MinHeight;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, SID>  Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, SID>  PackTree;
    ArrayPagedLH_POD<unsigned, 6, 64, SID>  Failed;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class FontGlyphPacker : public RefCountBaseNTS<FontGlyphPacker, Stat_Default_Mem>
{
    struct GlyphInfo
    {
        FontResource*   pFont;
        unsigned        GlyphIndex;
        unsigned        GlyphReuse;
        unsigned        TextureIdx;
        RectF           Bounds;
        Render::PointF  Origin;
    };
private:
    unsigned packGlyphRects(Array<GlyphInfo>* glyphs,
                        unsigned start, unsigned end, unsigned texIdx);
    FontPackParams*                 pFontPackParams;
    FontPackParams::TextureConfig   PackTextureConfig;
    ResourceId*                     pTextureIdGen;
    Ptr<ImageCreator>               pImageCreator;
    Ptr<Log>                        pLog;
    MemoryHeap*                     pFontHeap;
    Render::RectPacker              Packer;
};
}}
namespace Scaleform { namespace GFx {
unsigned FontGlyphPacker::packGlyphRects(Array<GlyphInfo>* glyphs,
                                         unsigned start, unsigned end, unsigned texIdx)
{
    Packer.Clear();
    unsigned i, j, w, h;
    for (i = start; i < end; i++)
    {
        const GlyphInfo& gi = (*glyphs)[i];
        if(gi.GlyphReuse == ~0U)
        {
            w = int(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = int(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            Packer.AddRect(w, h, i);
        }
    }
    Packer.Pack();
    for (i = 0; i < Packer.GetNumPacks(); i++)
    {
        const Render::RectPacker::PackType& pack = Packer.GetPack(i);
        for(j = 0; j < pack.NumRects; j++)
        {
            const Render::RectPacker::RectType& rect = Packer.GetRect(pack, j);
            GlyphInfo& gi = (*glyphs)[rect.Id];
            w = unsigned(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = unsigned(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            gi.Origin.x   = float(rect.x) - gi.Bounds.x1;
            gi.Origin.y   = float(rect.y) - gi.Bounds.y1;
            gi.Bounds.x1  = float(rect.x);
            gi.Bounds.y1  = float(rect.y);
            gi.Bounds.x2  = float(rect.x + w);
            gi.Bounds.y2  = float(rect.y + h);
            gi.TextureIdx = texIdx + i;
        }
    }
    return (unsigned)(texIdx + Packer.GetNumPacks());
}
}}
}   // namespace f4m_1423a1280

// @f4 0x1423a18b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey,unsigned int,Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey>,Scaleform::HashNode<Scaleform::GFx::FontGly   sf_hash.h:829
namespace f4m_1423a18c0 {
// src: PC_PDB_2019 0x1423a18c0

extern "C" void Scaleform_RefCountImpl_Release(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class T, int SID>
struct AllocatorGH {
    __forceinline static void* Alloc(void*, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        if (ptr) {
            Scaleform_Memory_pGlobalHeap->Free(ptr);
        }
    }
};

template <class T, int SID>
struct AllocatorDH {
    __forceinline static void* Alloc(void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return static_cast<MemoryHeap*>(pheapAddr)->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class C>
class Ptr {
public:
    C* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline size_t operator()(const T& data) const {
        size_t size = sizeof(T);
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        size_t hash = 5381;
        while (size > 0) {
            --size;
            hash = hash * 65599 + p[size];
        }
        return hash;
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline size_t operator()(const T& data) const {
        return (size_t)data;
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform { namespace GFx {
struct FontGlyphPacker {
    struct GlyphGeometryKey {
        uint64_t pFont;
        uint64_t glyphIndex;
        uint32_t hintHash;
        __forceinline size_t operator()(const GlyphGeometryKey& k) const {
            return (size_t(k.hintHash) ^ (k.pFont >> 6)) ^ k.pFont;
        }
    };
};
}}

typedef Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey GGKey;
typedef Scaleform::HashNode<GGKey, uint32_t, GGKey> NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorLH<GGKey, 2> AllocT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1423a18c0

// @f4 0x142b31a70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1244
namespace f4m_142b31a80 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b31a80()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b31a80
