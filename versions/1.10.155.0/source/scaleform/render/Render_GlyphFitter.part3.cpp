#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x1424764c0
// Scaleform::Render::GlyphFitter::GlyphFitter   render_glyphfitter.cpp:34
namespace f4m_1424764d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    __int64 m18; // +0x18
    uint8_t pad20[0x18];
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    void* me8; // +0xe8
    void* mf0; // +0xf0
    uint8_t padf8[0x18];
    void* m110; // +0x110
    void* m118; // +0x118
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_14302b4c0[];

Object* Render_GlyphFitter_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m8 = apArg3;
    apArg1->m0 = DAT_14302b4c0;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m18)[0] = 0x2000;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->m10 = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    apArg1->m38 = sub;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = sub;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = sub;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->ma0)[0] = sub;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    (&apArg1->mc8)[0] = sub;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    (&apArg1->me0)[0] = sub;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->m110 = 0;
    apArg1->m118 = 0;
    return apArg1;
}
}   // namespace f4m_1424764d0

// @f4 0x1424765e0
// Scaleform::Render::GlyphFitter::`scalar deleting destructor'
namespace f4m_1424765f0 {
extern uint8_t DAT_142eeade0[];
void Render_LinearHeap_ClearAndRelease(uint64_t);
void op_delete(uint64_t);

uint64_t * Render_GlyphFitter_scalar_deleting_destructor(uint64_t *argument1,uint32_t argument2)

{
  Render_LinearHeap_ClearAndRelease((uint64_t)(argument1 + 2));
  *argument1 = (uint64_t)DAT_142eeade0;
  if ((argument2 & 1) != 0) {
    op_delete((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1424765f0

// @f4 0x142476680
// Scaleform::Render::GlyphFitter::Clear   render_glyphfitter.cpp:39
namespace f4m_142476690 {
struct Block_142476690
{
    char pad00[0x30];
    uint64_t f30, f38, f40, f48;
    uint64_t f50;
    uint64_t f58, f60, f68, f70;
    uint64_t f78;
    uint64_t f80, f88;
    uint64_t f90;
    uint64_t f98, fa0, fa8, fb0;
    uint64_t fb8;
    uint64_t fc0, fc8;
    uint64_t fd0;
    uint64_t fd8, fe0;
};

void Render_LinearHeap_ClearAndRelease(Block_142476690* block);

struct Owner_142476690 { char pad[0x10]; Block_142476690 block; };
void Render_GlyphFitter_Clear(Owner_142476690* self)
{
    
    self->block.f40 = 0;
    self->block.f38 = 0;
    self->block.f30 = 0;
    self->block.f48 = 0;
    self->block.f68 = 0;
    self->block.f60 = 0;
    self->block.f58 = 0;
    self->block.f70 = 0;
    self->block.f80 = 0;
    self->block.f88 = 0;
    self->block.fa8 = 0;
    self->block.fa0 = 0;
    self->block.f98 = 0;
    self->block.fb0 = 0;
    self->block.fc0 = 0;
    self->block.fc8 = 0;
    self->block.fd8 = 0;
    self->block.fe0 = 0;
    Render_LinearHeap_ClearAndRelease(&self->block);
}
}   // namespace f4m_142476690

// @f4 0x142476760
// Scaleform::Render::GlyphFitter::ClosePath   render_glyphfitter.cpp:84
namespace f4m_142476770 {
struct Sizer {
    char pad[0x110]; float x, y, lastX, lastY;
    void Render_GlyphFitter_LineTo(float, float);
    void Render_GlyphFitter_ClosePath();
};
void Sizer::Render_GlyphFitter_ClosePath() {
    if (lastX != x || lastY != y) Render_GlyphFitter_LineTo(x, y);
}
}   // namespace f4m_142476770

// @f4 0x1424769c0
// Scaleform::Render::GlyphFitter::LineTo   render_glyphfitter.cpp:68
namespace f4m_1424769d0 {
namespace Scaleform {
namespace Render {

struct GlyphVertex
{
    int16_t x;
    int16_t y;
};

struct ContourRecord
{
    char pad00[4];
    uint32_t numVertices;
};

struct ContourArray
{
    char pad00[8];
    uint64_t size;               // 0x08
    uint64_t numPages;           // 0x10
    char pad18[0x20 - 0x18];
    ContourRecord** pages;       // 0x20
};

struct VertexArray
{
    char pad00[8];
    uint64_t size;               // 0x08
    uint64_t numPages;           // 0x10
    char pad18[0x20 - 0x18];
    GlyphVertex** pages;         // 0x20
};

void Render_ArrayPaged_allocPage(void* vertices, uint64_t block);

class GlyphFitter
{
public:
    void LineTo(float x, float y);

private:
    char pad00[0x38];
    ContourArray contours;       // 0x38
    VertexArray vertices;        // 0x60
    char pad88[0x118 - 0x88];
    float lastXf;                // 0x118
    float lastYf;                // 0x11c
};

// src: PC_PDB_2019 0x1424769d0
void GlyphFitter::LineTo(float x, float y)
{
    VertexArray* pVertices = &vertices;
    uint64_t size = pVertices->size;
    GlyphVertex* last = &pVertices->pages[(size - 1) >> 4][(size - 1) & 0xf];

    GlyphVertex tv;
    tv.x = (int16_t)x;
    tv.y = (int16_t)y;
    if (tv.x != last->x || tv.y != last->y)
    {
        uint64_t block = size >> 4;
        if (block >= pVertices->numPages)
            Render_ArrayPaged_allocPage(pVertices, block);
        pVertices->pages[block][pVertices->size & 0xf] = tv;
        ++pVertices->size;

        ContourArray* pContours = &contours;
        uint64_t contourIndex = pContours->size - 1;
        ++pContours->pages[contourIndex >> 2][contourIndex & 3].numVertices;
    }

    lastXf = x;
    lastYf = y;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1424769d0

// @f4 0x142476aa0
// Scaleform::Render::GlyphFitter::MoveTo   render_glyphfitter.cpp:51
namespace f4m_142476ab0 {
struct PathCommand
{
	uint32_t index;  // 00
	uint32_t type;   // 04
};

struct PathVertex
{
	int16_t x;  // 00
	int16_t y;  // 02
};

struct HashTbl_142476dd0
{
	void PushBack(const PathCommand& a_value);

	uint64_t      unk00;     // 00
	size_t        size;      // 08
	size_t        numPages;  // 10
	uint64_t      unk18;     // 18
	PathCommand** pages;     // 20
};

struct HashTbl_142476e70
{
	void PushBack(const PathVertex& a_value);

	uint64_t     unk00;     // 00
	size_t       size;      // 08
	size_t       numPages;  // 10
	uint64_t     unk18;     // 18
	PathVertex** pages;     // 20
};

void* ReserveSlot_142476dd0(HashTbl_142476dd0* a_table, size_t a_page);
void* ReserveSlot_142476e70(HashTbl_142476e70* a_table, size_t a_page);

inline void HashTbl_142476dd0::PushBack(const PathCommand& a_value)
{
	size_t page = size >> 2;
	if (page >= numPages)
		ReserveSlot_142476dd0(this, page);
	pages[page][size & 3] = a_value;
	++size;
}

inline void HashTbl_142476e70::PushBack(const PathVertex& a_value)
{
	size_t page = size >> 4;
	if (page >= numPages)
		ReserveSlot_142476e70(this, page);
	pages[page][size & 0xF] = a_value;
	++size;
}

class PathBuilder
{
public:
	void Render_GlyphFitter_MoveTo(float a_x, float a_y);

	uint8_t           unk000[0x38];
	HashTbl_142476dd0 commands;  // 38
	HashTbl_142476e70 vertices;  // 60
	uint8_t           unk088[0x88];
	float             lastX;     // 110
	float             lastY;     // 114
	float             startX;    // 118
	float             startY;    // 11C
};

void PathBuilder::Render_GlyphFitter_MoveTo(float a_x, float a_y)
{
	PathCommand command;
	command.index = static_cast<uint32_t>(vertices.size);
	command.type = 1;
	PathVertex vertex;
	vertex.x = static_cast<int16_t>(a_x);
	vertex.y = static_cast<int16_t>(a_y);
	commands.PushBack(command);
	vertices.PushBack(vertex);
	lastX = a_x;
	lastY = a_y;
	startX = a_x;
	startY = a_y;
}
}   // namespace f4m_142476ab0

// @f4 0x142476d80
// Scaleform::Render::GlyphFitter::StretchTo   render_glyphfitter.h:74
namespace f4m_142476d90 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* Render_GlyphFitter_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142476d90

// @f4 0x142476f00
// Scaleform::Render::GlyphFitter::computeBounds   render_glyphfitter.cpp:111
namespace f4m_142476f10 {
// src: PC_PDB_2019 0x142476f10
// Scaleform/Render/Render_GlyphFitter.cpp

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned char UByte;

namespace Render
{
class MemoryHeap;

class LinearHeap
{
public:
    struct PageType;

    MemoryHeap* pHeap;
    PageType* pPagePool;
    PageType* pLastPage;
    UPInt MaxPages;
    UPInt Granularity;
};

template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageSh][i & PageMask]; }

private:
    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T>
class ArrayUnsafe
{
public:
    LinearHeap* pHeap;
    UPInt Size;
    T* Data;
};

class TessBase
{
public:
    virtual ~TessBase() {}
};

class GlyphFitter : public TessBase
{
public:
    enum DirType
    {
        DirCW = 1,
        DirCCW = 2
    };

    struct ContourType
    {
        unsigned StartVertex;
        unsigned NumVertices;
    };

    struct VertexType
    {
        SInt16 x, y;
    };

    void computeBounds();

    int NominalFontHeight;
    LinearHeap LHeap;
    ArrayPaged<ContourType, 2, 4> Contours;
    ArrayPaged<VertexType, 4, 16> Vertices;
    ArrayUnsafe<UByte> Events;
    ArrayPaged<VertexType, 4, 16> LerpPairs;
    ArrayUnsafe<SInt16> LerpRampX;
    ArrayUnsafe<SInt16> LerpRampY;
    SInt16 MinX;
    SInt16 MinY;
    SInt16 MaxX;
    SInt16 MaxY;
    DirType Direction;
    int UnitsPerPixelX;
    int UnitsPerPixelY;
    int SnappedHeight;
    float StartX;
    float StartY;
    float LastXf;
    float LastYf;
};

void GlyphFitter::computeBounds()
{
    MinX = 32767;
    MinY = 32767;
    MaxX = -32767;
    MaxY = -32767;

    SInt16 minX = MinX;
    SInt16 minY = MinY;
    SInt16 maxX = MaxX;
    SInt16 maxY = MaxY;

    for (UPInt i = 0; i < Contours.GetSize(); ++i)
    {
        const ContourType& c = Contours[i];
        if (c.NumVertices > 2)
        {
            int sum = 0;
            VertexType v1 = Vertices[c.StartVertex + c.NumVertices - 1];
            for (UPInt j = 0; j < c.NumVertices; ++j)
            {
                const VertexType& v2 = Vertices[c.StartVertex + j];
                if (v2.x < minX) minX = v2.x;
                if (v2.y < minY) minY = v2.y;
                if (v2.x > maxX) maxX = v2.x;
                if (v2.y > maxY) maxY = v2.y;
                sum += v1.x * v2.y - v1.y * v2.x;
                v1 = v2;
            }
            if (minX < MinX || minY < MinY || maxX > MaxX || maxY > MaxY)
            {
                MinX = minX;
                MinY = minY;
                MaxX = maxX;
                MaxY = maxY;
                Direction = (sum > 0) ? DirCCW : DirCW;
            }
        }
    }
}
}
}
}   // namespace f4m_142476f10

// @f4 0x142477820
// Scaleform::Render::GlyphFitter::removeDuplicateClosures   render_glyphfitter.cpp:92
namespace f4m_142477830 {
// src: PC_PDB_2019 0x142477830
// Drops the closing vertex of a contour whose first and last vertex coincide.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
namespace Render
{
    class TessBase
    {
    public:
        virtual ~TessBase();
    };

    class LinearHeap
    {
    private:
        char m_data[0x28];
    };

    struct ContourType
    {
        unsigned int StartVertex;
        unsigned int NumVertices;
    };

    struct VertexType
    {
        short X;
        short Y;
    };

    class ContourArray
    {
    public:
        ContourType& operator[](UPInt i) const
        {
            return *(ContourType*)((char*)m_ppPages[i >> 2] + (i & 3) * sizeof(ContourType));
        }
        UPInt GetSize() const { return m_uiSize; }
    private:
        char m_pad0[8];
        UPInt m_uiSize;
        char m_pad1[0x10];
        void** m_ppPages;
    };

    class VertexArray
    {
    public:
        VertexType& operator[](UPInt i) const
        {
            return *(VertexType*)((char*)m_ppPages[i >> 4] + (i & 15) * sizeof(VertexType));
        }
    private:
        char m_pad0[8];
        UPInt m_uiSize;
        char m_pad1[0x10];
        void** m_ppPages;
    };

    class GlyphFitter : public TessBase
    {
    public:
        void removeDuplicateClosures(void);
    private:
        int NominalFontHeight;
        LinearHeap LHeap;
        ContourArray Contours;
        VertexArray Vertices;
    };

    void GlyphFitter::removeDuplicateClosures(void)
    {
        for (unsigned int i = 0; i < Contours.GetSize(); ++i)
        {
            ContourType& kContour = Contours[i];
            if (kContour.NumVertices > 2)
            {
                VertexType& kFirst = Vertices[kContour.StartVertex];
                VertexType& kLast = Vertices[kContour.StartVertex + kContour.NumVertices - 1];
                if (kFirst.X == kLast.X && kFirst.Y == kLast.Y)
                    --kContour.NumVertices;
            }
        }
    }
}
}
}   // namespace f4m_142477830
