#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>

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
