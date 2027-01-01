#include "f4_common.h"
#include <math.h>
#include <new>
#include <float.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>

// @f4 0x1422fd360
// Scaleform::Render::Math2D::Distance<Scaleform::Render::Point<float>,Scaleform::Render::Point<float> >   render_math2d.h:102
namespace f4m_1422fd370 {
// Reasoned: 2D distance between two points.
struct FUN_1422fd370_Point
{
    float Render_Math2D_Distance(const FUN_1422fd370_Point& other) const;
    float x;
    float y;
};

float FUN_1422fd370_Point::Render_Math2D_Distance(const FUN_1422fd370_Point& other) const
{
    float dx = other.x - x;
    float dy = other.y - y;
    return sqrtf(dx * dx + dy * dy);
}
}   // namespace f4m_1422fd370

// @f4 0x1422fd390
// Scaleform::Render::Math2D::PointToSegmentPos<Scaleform::Render::Point<float>,Scaleform::Render::Point<float> >   render_math2d.h:358
namespace f4m_1422fd3a0 {
struct Point2_1422fd3a0 {
    float x;
    float y;
};

float Render_Math2D_PointToSegmentPos(const Point2_1422fd3a0* a, const Point2_1422fd3a0* b, const Point2_1422fd3a0* p)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float result = 0.0f;
    if (dx != 0.0f || dy != 0.0f)
    {
        float px = p->x - a->x;
        float py = p->y - a->y;
        result = (px * dx + py * dy) / (dx * dx + dy * dy);
    }
    return result;
}
}   // namespace f4m_1422fd3a0

// @f4 0x1422fd660
// Scaleform::GFx::StaticTextCharacter::HighlightDesc::HighlightDesc
namespace f4m_1422fd670 {
struct ValueHolder;

void Text_Highlighter_ctor(ValueHolder* holder);

// Runs the holder's setup and returns the holder.
ValueHolder* StaticTextCharacter_HighlightDesc_ctor(ValueHolder* holder)
{
    Text_Highlighter_ctor(holder);
    return holder;
}
}   // namespace f4m_1422fd670

// @f4 0x1422fe130
// Scaleform::GFx::StaticTextSnapshotData::StaticTextSnapshotData   gfx_statictext.cpp:486
namespace f4m_1422fe140 {
void Scaleform_StringLH_ctor(void* member); // constructor

// A four-byte colour.
struct Color_1422fe140
{
    uint8_t r, g, b, a;
};

struct Object_1422fe140
{
    Object_1422fe140* GFx_StaticTextSnapshotData_ctor(); // constructor

    void*           unk00; // 0x00
    void*           unk08; // 0x08
    void*           unk10; // 0x10
    uint8_t         member[8]; // 0x18
    Color_1422fe140 color; // 0x20
};

Object_1422fe140* Object_1422fe140::GFx_StaticTextSnapshotData_ctor()
{
    unk00 = NULL;
    unk08 = NULL;
    unk10 = NULL;
    Scaleform_StringLH_ctor(member);
    Color_1422fe140 c;
    c.g = 0xff;
    c.b = 0xff;
    c.r = 0;
    c.a = 0xff;
    color = c;
    return this;
}
}   // namespace f4m_1422fe140

// @f4 0x1422fe5d0
// Scaleform::GFx::StaticTextCharacter::~StaticTextCharacter   gfx_statictext.cpp:402
namespace f4m_1422fe5e0 {
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* self);
extern "C" void Text_LineBuffer_dtor(void* self);
extern "C" void GFx_Resource_Release(void* self);
extern "C" void GFx_DisplayObject_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" uint8_t DAT_142ee9210[];
extern "C" uint8_t DAT_142ee94c0[];

struct Cls_1422fe5e0 {
    void* unk00;
    uint8_t unk08[0x10];
    void* unk18;
    uint8_t unk20[0x70];
    void* unk90;
    uint8_t unk98[0x28];
    uint8_t unk_c0[0x60];
    uint8_t unk120[0x50];
    void* unk170;
};

extern "C" void GFx_StaticTextCharacter_dtor(Cls_1422fe5e0* self)
{
    void* rdi = self->unk170;
    void* rax = DAT_142ee9210;
    self->unk00 = rax;
    rax = DAT_142ee94c0;
    self->unk18 = rax;
    if (rdi != nullptr) {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void* rdx = *reinterpret_cast<void**>(rdi);
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx);
        rcx = Scaleform_Memory_pGlobalHeap;
        vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdi);
    }
    Scaleform_RefCountNTSImplCore_dtor(&self->unk120);
    Text_LineBuffer_dtor(&self->unk_c0);
    void* p = self->unk90;
    if (p != nullptr) {
        GFx_Resource_Release(p);
    }
    GFx_DisplayObject_dtor(self);
}
}   // namespace f4m_1422fe5e0

// @f4 0x1422fe6a0
// Scaleform::GFx::StaticTextRecord::~StaticTextRecord
namespace f4m_1422fe6b0 {
class ResourceReleaser
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Release(void* resource);  // slot 12
};

struct PooledResourceHandle {
    void* resource;
    uint8_t unknown08[0x10];
    uint32_t external;
    uint32_t unknown1c;
    void* ownedData;
};

extern ResourceReleaser* Scaleform_Memory_pGlobalHeap;
void GFx_Resource_Release(void* data);

// src: reasoned name (frees owned data unless it is external, then hands the resource back to the releaser)
void ReleasePooledResource(PooledResourceHandle* handle)
{
    if (!handle->external && handle->ownedData)
        GFx_Resource_Release(handle->ownedData);
    Scaleform_Memory_pGlobalHeap->Release(handle->resource);
}
}   // namespace f4m_1422fe6b0

// @f4 0x1422fe8c0
// Scaleform::GFx::StaticTextCharacter::HighlightDesc::`scalar deleting destructor'
namespace f4m_1422fe8d0 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC_142075370)(void*, void*);

struct FUN_142075370_Struct
{
    void* unk00;
};

extern "C" FUN_142075370_Struct* StaticTextCharacter_HighlightDesc_scalar_deleting_destructor(FUN_142075370_Struct* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    FUN_VTABLE_FUNC_142075370 func = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        FUN_VTABLE_FUNC_142075370 func2 = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace f4m_1422fe8d0

// @f4 0x1422fe9c0
// Scaleform::GFx::StaticTextRecord::`scalar deleting destructor'
namespace f4m_1422fe9d0 {
extern "C" void GFx_Resource_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_1422fe9d0 {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern "C" Cls_1422fe9d0* GFx_StaticTextRecord_scalar_deleting_destructor(Cls_1422fe9d0* self, uint32_t flags)
{
    if (self->unk18 == 0) {
        void* p = self->unk20;
        if (p != nullptr) {
            GFx_Resource_Release(p);
        }
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* arg = self->unk00;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(mgr, arg);
    if (flags & 1) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xC])(mgr2, self);
    }
    return self;
}
}   // namespace f4m_1422fe9d0

// @f4 0x1422fecb0
// Scaleform::GFx::StaticTextRecordList::AddRecord   gfx_statictext.cpp:85
namespace f4m_1422fecc0 {
// Creates a new entry on the array's own heap (through the global heap's auto-heap allocation), default-initialises
// it and appends it to the array; returns the entry, or null when the allocation fails.

struct AllocInfo
{
	uint32_t statID;  // 00
};

class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void* AllocAutoHeap(const void* a_heapAddr, uint64_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Entry
{
	Entry() :
		unk00(0),
		unk08(0),
		unk10(0),
		unk18(0),
		unk20(0),
		unk38(0)
	{
	}

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint32_t unk18;  // 18
	uint32_t unk1C;  // 1C
	uint64_t unk20;  // 20
	uint32_t unk28;  // 28
	struct Scale
	{
		Scale() :
			unk00(0),
			unk04(0),
			value(1.0f)
		{
		}

		uint32_t unk00;  // 00
		uint32_t unk04;  // 04
		float value;     // 08
	};

	Scale scale;     // 2C
	uint16_t unk38;  // 38
	uint16_t unk3A;  // 3A
	uint32_t unk3C;  // 3C
};

struct EntryArray
{
	void Scaleform_ArrayDataBase_Reserve(const void* a_heapAddr, uint64_t a_newCapacity);  // reserve
	Entry* GFx_StaticTextRecordList_AddRecord();

	void PushBack(Entry* const& a_value)
	{
		uint64_t oldSize = size;
		uint64_t newSize = oldSize + 1;
		if (newSize < oldSize) {
			if (newSize < (capacity >> 1))
				Scaleform_ArrayDataBase_Reserve(this, newSize);
		} else if (newSize > capacity) {
			Scaleform_ArrayDataBase_Reserve(this, newSize + (newSize >> 2));
		}
		size = newSize;
		new (&data[size - 1]) Entry*(a_value);
	}

	Entry** data;       // 00
	uint64_t size;      // 08
	uint64_t capacity;  // 10
};

Entry* EntryArray::GFx_StaticTextRecordList_AddRecord()
{
	AllocInfo info = { 0x102 };
	Entry* entry = new (Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Entry), &info)) Entry();
	if (entry)
		PushBack(entry);
	return entry;
}
}   // namespace f4m_1422fecc0

// @f4 0x1422fefc0
// Scaleform::GFx::StaticTextRecordList::Clear   gfx_statictext.cpp:78
namespace f4m_1422fefd0 {
extern "C" void GFx_Resource_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_1422fefd0 {
    void** data;
    uint64_t size;
    uint64_t capacity;
};

struct Elem_1422fefd0 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[4];
    void* unk20;
};

extern "C" void GFx_StaticTextRecordList_Clear(Cls_1422fefd0* self)
{
    uint64_t count = self->size;
    uint64_t i = 0;
    if (count != 0) {
        do {
            Elem_1422fefd0* elem = reinterpret_cast<Elem_1422fefd0*>(self->data[i]);
            if (elem != nullptr) {
                if (elem->unk18 == 0) {
                    void* p = elem->unk20;
                    if (p != nullptr) {
                        GFx_Resource_Release(p);
                    }
                }
                void* mgr = Scaleform_Memory_pGlobalHeap;
                void** vtbl = *reinterpret_cast<void***>(mgr);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, *reinterpret_cast<void**>(elem));
                void* mgr2 = Scaleform_Memory_pGlobalHeap;
                void** vtbl2 = *reinterpret_cast<void***>(mgr2);
                reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(mgr2, elem);
            }
            ++i;
        } while (i < count);
    }
    if (self->size > 0 && (self->capacity & ~1ULL) > 0) {
        void* p = self->data;
        if (p != nullptr) {
            void* mgr = Scaleform_Memory_pGlobalHeap;
            void** vtbl = *reinterpret_cast<void***>(mgr);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, p);
            self->data = nullptr;
        }
        self->capacity = 0;
    }
    self->size = 0;
}
}   // namespace f4m_1422fefd0

// @f4 0x1422ff090
// Scaleform::GFx::ClosestPointOnRectangle   gfx_statictext.cpp:820
namespace f4m_1422ff0a0 {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
    T x, y;

    Point(T x, T y) : x(x), y(y) {}
};

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

namespace Math2D {
template <class SegmentPoint, class QueryPoint>
float PointToSegmentPos(const SegmentPoint& start, const SegmentPoint& end,
                        const QueryPoint& point);
}

}
namespace GFx {

using Render::Point;
using Render::Rect;


// src: PC_PDB_2019 0x1422ff0a0
Point<float> ClosestPointOnRectangle(const Rect<float>& r, const Point<float>& p)
{
    const Point<float> topLeft(r.x1, r.y1);
    const Point<float> topRight(r.x2, r.y1);
    const Point<float> bottomLeft(r.x1, r.y2);
    const Point<float> bottomRight(r.x2, r.y2);
    const float left = r.x1;
    const float top = r.y1;
    const float right = r.x2;
    const float bottom = r.y2;

    enum Region
    {
        Left = 0, Middle = 1, Right = 2,
        Top = 0, Center = 0x10, Bottom = 0x20
    };

    unsigned region;
    if (left >= p.x)
        region = Left;
    else if (p.x >= right)
        region = Right;
    else
        region = Middle;
    if (top >= p.y)
        region |= Top;
    else if (p.y >= bottom)
        region |= Bottom;
    else
        region |= Center;

    switch (region)
    {
    case Left | Top:
        return Point<float>(left, top);
    case Left | Center:
    {
        const float t = Render::Math2D::PointToSegmentPos(topLeft, bottomLeft, p);
        return Point<float>((left - left) * t + left,
                            (bottom - top) * t + top);
    }
    case Left | Bottom:
        return Point<float>(left, bottom);
    case Middle | Top:
    {
        const float t = Render::Math2D::PointToSegmentPos(topLeft, topRight, p);
        return Point<float>((right - left) * t + left,
                            (top - top) * t + top);
    }
    case Middle | Center:
    case Middle | Bottom:
    {
        const float t = Render::Math2D::PointToSegmentPos(bottomLeft, bottomRight, p);
        return Point<float>((right - left) * t + left,
                            (bottom - bottom) * t + bottom);
    }
    case Right | Top:
        return Point<float>(right, top);
    case Right | Center:
    {
        const float t = Render::Math2D::PointToSegmentPos(topRight, bottomRight, p);
        return Point<float>((right - right) * t + right,
                            (bottom - top) * t + top);
    }
    case Right | Bottom:
        return Point<float>(right, bottom);
    default:
        return Point<float>(FLT_MAX, FLT_MAX);
    }
}

}
}
}   // namespace f4m_1422ff0a0

// @f4 0x1422ff370
// Scaleform::GFx::StaticTextCharacter::CreateRenderNode   gfx_statictext.cpp:452
namespace f4m_1422ff380 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void TreeText_NodeData_ctor(uint64_t);
uint64_t ContextImpl_Context_createEntryHelper(uint64_t, uint64_t);
void ContextImpl_Entry_destroyHelper(uint64_t);

int64_t * GFx_StaticTextCharacter_CreateRenderNode(uint64_t argument1,int64_t *argument2,uint64_t *argument3)



{

  int64_t *destination1;

  int64_t value2;

  

  value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*argument3 + 0x50)))((uint64_t)((int64_t *)*argument3), (uint64_t)(0xb0), (uint64_t)(0));

  if (value2 != 0) {

    TreeText_NodeData_ctor((uint64_t)(value2));

  }

  value2 = ContextImpl_Context_createEntryHelper((uint64_t)(argument3),(uint64_t)(value2));

  if (value2 != 0) {

    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;

  }

  *argument2 = value2;

  if (value2 != 0) {

    destination1 = (int64_t *)(value2 + 8);

    *destination1 = *destination1 + -1;

    if (*destination1 == 0) {

      ContextImpl_Entry_destroyHelper((uint64_t)(value2));

    }

  }

  return argument2;

}
}   // namespace f4m_1422ff380

// @f4 0x1422ff3f0
// Scaleform::GFx::StaticTextCharacter::CreateTextHighlighter   gfx_statictext.cpp:418
namespace f4m_1422ff400 {
// src: PC_PDB_2019 0x1422ff400 (declaration types; members are read and written at byte offsets)

struct MemoryHeap1422ff400
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(size_t size, const void* info);
};

struct MovieImpl1422ff400
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual MemoryHeap1422ff400* GetMovieHeap();
};

uint8_t* GFx_DisplayObjectBase_FindMovieImpl(uint8_t*);
uint8_t* Text_Highlighter_ctor(uint8_t*);

struct StaticTextCharacter1422ff400
{
    uint8_t pad0[0x170];
    uint8_t* pHighlight;
};

uint8_t* GFx_StaticTextCharacter_CreateTextHighlighter(StaticTextCharacter1422ff400* self)
{
    if (!self->pHighlight) {
        MemoryHeap1422ff400* heap = ((MovieImpl1422ff400*)GFx_DisplayObjectBase_FindMovieImpl((uint8_t*)self))->GetMovieHeap();
        uint8_t* mem = (uint8_t*)heap->Alloc(0x38, 0);
        uint8_t* p;
        if (mem) {
            Text_Highlighter_ctor(mem);
            p = mem;
        } else {
            p = 0;
        }
        self->pHighlight = p;
    }
    return self->pHighlight;
}
}   // namespace f4m_1422ff400

// @f4 0x1422ff8d0
// Scaleform::GFx::StaticTextSnapshotData::GetCharCount   gfx_statictext.cpp:582
namespace f4m_1422ff8e0 {
struct Elem {
    uint64_t key;
    uint64_t value;
};

struct Vec {
    Elem* data;
    uint64_t size;
};

uint64_t GFx_StaticTextSnapshotData_GetCharCount(Vec* v)
{
    uint64_t total = 0;
    for (uint64_t i = 0; i < v->size; i++)
    {
        total += v->data[i].value;
    }
    return total;
}
}   // namespace f4m_1422ff8e0

// @f4 0x1422ff970
// Scaleform::GFx::StaticTextRecord::GetCumulativeAdvance   gfx_statictext.cpp:68
namespace f4m_1422ff980 {
struct FUN_1422ff980_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" float GFx_StaticTextRecord_GetCumulativeAdvance(FUN_1422ff980_Struct* self)
{
    uint64_t count = self->unk08;
    float sum = 0.0f;
    if (count != 0) {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unk00);
        do {
            sum += *reinterpret_cast<float*>(ptr + 4);
            ptr += 8;
        } while (--count != 0);
    }
    return sum;
}
}   // namespace f4m_1422ff980

// @f4 0x1422ffa40
// Scaleform::GFx::StaticTextSnapshotData::GetSelectedText   gfx_statictext.cpp:614
namespace f4m_1422ffa50 {
// src: PC_PDB_2019 0x1422ffa50 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetData, ToCStr)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String();
        void AppendChar(unsigned long ch);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)3); }
        const char* ToCStr() const { return GetData()->Data; }

        unsigned __int64 HeapTypeBits;
    };

    class StringLH : public String
    {
    };

    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);

        // src: PDB 1.10.155 (function name, parameter name)
        inline unsigned long DecodeNextChar(const char** putf8Buffer)
        {
            unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
            {
                --*putf8Buffer;
            }
            return ch;
        }
    }

    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members)
            struct HighlightDesc
            {
                unsigned __int64 StartPos;
                unsigned __int64 Length;
                uint8_t unknown010[0x30];
            };

            // src: PDB 1.10.155 (size, operator*, operator++, IsFinished)
            class HighlighterRangeIterator
            {
            public:
                HighlightDesc operator*();
                void operator++(int);
                bool IsFinished() const;

                uint8_t unknown000[0x60];
            };

            class Highlighter
            {
            public:
                HighlighterRangeIterator GetRangeIterator(unsigned __int64 startPos = 0,
                                                          unsigned int flags = ~0u) const;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, GetTextHighlighter, GetManager)
        class StaticTextCharacter
        {
        public:
            struct HighlightDesc
            {
                Render::Text::Highlighter& GetManager() { return HighlightManager; }

                Render::Text::Highlighter HighlightManager;
            };

            HighlightDesc* GetTextHighlighter() { return pHighlight; }

            uint8_t unknown000[0x170];
            HighlightDesc* pHighlight;
        };

        // src: PDB 1.10.155 (members)
        class StaticTextSnapshotData
        {
        public:
            struct CharRef
            {
                Ptr<StaticTextCharacter> pChar;
                unsigned __int64 CharCount;
            };

            String GetSelectedText(bool binclNewLines) const;

            ArrayLH<CharRef, 2, ArrayDefaultPolicy> StaticTextCharRefs;
            StringLH SnapshotString;
        };

        String StaticTextSnapshotData::GetSelectedText(bool binclNewLines) const
        {
            String result;
            unsigned __int64 base = 0;
            unsigned __int64 done = 0;
            const char* pchar = SnapshotString.ToCStr();
            for (unsigned __int64 i = 0; i < StaticTextCharRefs.GetSize(); ++i)
            {
                StaticTextCharacter::HighlightDesc* highlight = StaticTextCharRefs[i].pChar->GetTextHighlighter();
                if (!highlight)
                {
                    continue;
                }

                Render::Text::HighlighterRangeIterator ranges = highlight->GetManager().GetRangeIterator();
                for (; !ranges.IsFinished(); ranges++)
                {
                    Render::Text::HighlightDesc desc = *ranges;
                    desc.StartPos += base;
                    unsigned __int64& first = desc.StartPos;
                    unsigned __int64 last = first + desc.Length;
                    if (last <= done)
                    {
                        continue;
                    }

                    while (done < first)
                    {
                        unsigned long ch = UTF8Util::DecodeNextChar(&pchar);
                        if (ch == '\n')
                        {
                            --done;
                        }
                        ++done;
                    }

                    for (unsigned __int64 index = done; index < last; ++index)
                    {
                        unsigned long ch;
                        do
                        {
                            ch = UTF8Util::DecodeNextChar(&pchar);
                            if (binclNewLines && ch == '\n')
                            {
                                result.AppendChar(ch);
                            }
                        } while (ch == '\n');
                        result.AppendChar(ch);
                    }
                    done = last;
                }
                base += StaticTextCharRefs[i].CharCount;
            }
            return result;
        }
    }
}
}   // namespace f4m_1422ffa50

// @f4 0x1422ffc50
// Scaleform::GFx::StaticTextSnapshotData::GetSubString   gfx_statictext.cpp:592
namespace f4m_1422ffc60 {
// Forward declarations for Scaleform types

struct GString // src: PDB 1.10.155
{
};

struct GFxStaticTextSnapshotData // src: PDB 1.10.155
{
  char pad_0x0[0x18];
  unsigned __int64 field_18; // offset 0x18
};

extern "C" {
  void Scaleform_String_ctor(GString* result); // String::String // src: PDB 1.10.155
  void Scaleform_String_AppendChar(GString* str, unsigned int ch); // String::AppendChar // src: PDB 1.10.155
  unsigned int Scaleform_UTF8Util_DecodeNextChar_Advance0(const char** pchar); // UTF8Util::DecodeNextChar_Advance0 // src: PDB 1.10.155
}

GString* GFx_StaticTextSnapshotData_GetSubString(GFxStaticTextSnapshotData* pThis, GString* result, unsigned __int64 start, unsigned __int64 end, bool inclNewLines)
{
  Scaleform_String_ctor(result);
  const char* pchar = (const char*)((pThis->field_18 & 0xFFFFFFFFFFFFFFFCULL) + 12);
  if (start < end)
  {
    do
    {
      unsigned int ch = Scaleform_UTF8Util_DecodeNextChar_Advance0(&pchar);
      if (ch == 0)
        break;
      if (ch != 0xa)
      {
        Scaleform_String_AppendChar(result, ch);
        ++start;
      }
      else if (inclNewLines)
      {
        Scaleform_String_AppendChar(result, 0xa);
      }
    }
    while (start < end);
  }
  return result;
}
}   // namespace f4m_1422ffc60

// @f4 0x142300390
// Scaleform::Render::Math2D::PointToSegmentPos   render_math2d.h:347
namespace f4m_1423003a0 {
// Projects the point (x, y) onto the segment from (x1, y1) to (x2, y2),
// returning the normalized position along the segment. // src: PDB 1.10.155 (Scaleform::Render::Math2D::PointToSegmentPos)
float PointToSegmentPos(float x1, float y1, float x2, float y2, float x, float y)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    if (dx != 0.0f || dy != 0.0f)
        return ((x - x1) * dx + (y - y1) * dy) / (dy * dy + dx * dx);
    return 0.0f;
}
}   // namespace f4m_1423003a0

// @f4 0x142300a80
// Scaleform::GFx::StaticTextRecord::Read   gfx_statictext.cpp:57
namespace f4m_142300a90 {
struct Entry_142300a90 {
    int value;
    float weight;
};

struct Container_142300a90 {
    Entry_142300a90* entries;
};

void Scaleform_ArrayData_Resize(Container_142300a90* container, int64_t count);
int GFx_Stream_ReadUInt(void* source, int index);
int GFx_Stream_ReadSInt(void* source, int index);

void GFx_StaticTextRecord_Read(Container_142300a90* container, void* source, int count, int index, int extra)
{
    Scaleform_ArrayData_Resize(container, count);

    for (int64_t i = 0; i < count; ++i)
    {
        Entry_142300a90* entries = container->entries;
        entries[i].value = GFx_Stream_ReadUInt(source, index);

        entries = container->entries;
        entries[i].weight = (float)GFx_Stream_ReadSInt(source, extra);
    }
}
}   // namespace f4m_142300a90

// @f4 0x142b24490
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b244a0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b244a0
