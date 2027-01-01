#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <cstddef>
#include <new>

// @f4 0x142451fc0
// Scaleform::Render::Rasterizer::Rasterizer   render_rasterizer.cpp:48
namespace f4m_142451fd0 {
// src: PC_PDB_2019 0x142451fd0
// Scaleform rasterizer construction: initializes the linear heap, the cell
// arrays and the rasterizer bounds, then builds both gamma tables.

namespace Scaleform
{
class MemoryHeap;

namespace Render
{

struct LinearHeap
{
    LinearHeap(MemoryHeap* apHeap, unsigned long long auiPageSize)
        : pHeap(apHeap), uiPageSize(auiPageSize), pUnk10(0), pUnk18(0), pUnk20(0)
    {
    }

    MemoryHeap* pHeap;              // 0x00
    unsigned long long uiPageSize;  // 0x08
    void* pUnk10;                   // 0x10
    void* pUnk18;                   // 0x18
    void* pUnk20;                   // 0x20
};

struct ArrayPagedCell
{
    ArrayPagedCell(LinearHeap* apHeap)
        : pHeap(apHeap), pUnk08(0), pUnk10(0), pUnk18(0), pUnk20(0)
    {
    }

    void* pHeap;   // 0x00
    void* pUnk08;  // 0x08
    void* pUnk10;  // 0x10
    void* pUnk18;  // 0x18
    void* pUnk20;  // 0x20
};

struct ArrayUnsafe
{
    ArrayUnsafe(LinearHeap* apHeap) : pHeap(apHeap), pData(0), uiSize(0) {}

    void* pHeap;                // 0x00
    void* pData;                // 0x08
    unsigned long long uiSize;  // 0x10
};

struct Cell
{
    Cell() { memset(this, 0, sizeof(Cell)); }

    int iX;      // 0x00
    int iY;      // 0x04
    int iUnk8;   // 0x08
    int iUnkC;   // 0x0c
};

class Rasterizer
{
public:
    Rasterizer(MemoryHeap* heap);

private:
    void setGamma(int iIndex, float fValue);

    void* pVptr;                  // 0x000
    LinearHeap LHeap;             // 0x008
    int FillRule;                 // 0x030
    float Gamma1;                 // 0x034
    float Gamma2;                 // 0x038
    unsigned char GammaLut[512];  // 0x03c
    unsigned int ui23C;           // 0x23c
    ArrayPagedCell Cells;         // 0x240
    ArrayUnsafe SortedCells;      // 0x268
    ArrayUnsafe SortedYs;         // 0x280
    Cell CurrCell;                // 0x298
    int MinX;                     // 0x2a8
    int MinY;                     // 0x2ac
    int MaxX;                     // 0x2b0
    int MaxY;                     // 0x2b4
    int StartX;                   // 0x2b8
    int StartY;                   // 0x2bc
    int LastX;                    // 0x2c0
    int LastY;                    // 0x2c4
    float LastXf;                 // 0x2c8
    float LastYf;                 // 0x2cc
};

}  // namespace Render
}  // namespace Scaleform

extern char DAT_143029e00;

Scaleform::Render::Rasterizer::Rasterizer(Scaleform::MemoryHeap* heap)
    : pVptr((void*)&DAT_143029e00),
      LHeap(heap, 0x2000),
      FillRule(0),
      Cells(&LHeap),
      SortedCells(&LHeap),
      SortedYs(&LHeap),
      CurrCell()
{
    StartX = 0;
    StartY = 0;
    LastX = 0;
    LastY = 0;
    LastXf = 0.0f;
    LastYf = 0.0f;

    CurrCell.iUnkC = 0;

    MinX = 0x7fffffff;
    MinY = 0x7fffffff;
    MaxX = (int)0x80000001;
    MaxY = (int)0x80000001;

    CurrCell.iX = 0x7fffffff;
    CurrCell.iY = 0x7fffffff;
    CurrCell.iUnk8 = 0;

    setGamma(0, 1.0f);
    Gamma1 = 1.0f;
    setGamma(1, 1.0f);
    Gamma2 = 1.0f;
}
}   // namespace f4m_142451fd0

// @f4 0x142452160
// Scaleform::Render::Rasterizer::`scalar deleting destructor'
namespace f4m_142452170 {
extern "C" void Render_LinearHeap_ClearAndRelease(void* self);
extern "C" void op_delete(void* ptr);
extern "C" void* DAT_142eeade0;

struct Cls_142452170 {
    void* vtable;
    uint64_t unk08;
};

extern "C" Cls_142452170* Render_Rasterizer_scalar_deleting_destructor(Cls_142452170* self, uint32_t flags)
{
    Render_LinearHeap_ClearAndRelease(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &DAT_142eeade0;
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_142452170

// @f4 0x1424521a0
// Scaleform::Render::Rasterizer::AddVertex   render_rasterizer.h:91
namespace f4m_1424521b0 {
void Render_Rasterizer_LineTo();

void Render_Rasterizer_AddVertex(void)
{
    Render_Rasterizer_LineTo();
    return;
}
}   // namespace f4m_1424521b0

// @f4 0x1424521b0
// Scaleform::Render::Rasterizer::Clear   render_rasterizer.cpp:59
namespace f4m_1424521c0 {
struct Object;

struct Member8_Object
{
	char data[0x240];
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u248;
	unsigned __int64 u250;
	unsigned __int64 u258;
	unsigned __int64 u260;
	char pad268[0x8];
	unsigned __int64 u270;
	unsigned __int64 u278;
	char pad280[0x8];
	unsigned __int64 u288;
	unsigned __int64 u290;
	unsigned int u298;
	unsigned __int64 u29c;
	unsigned int u2a4;
	unsigned int u2a8;
	unsigned int u2ac;
	unsigned int u2b0;
	unsigned int u2b4;
	unsigned __int64 u2b8;
	unsigned __int64 u2c0;
	unsigned __int64 u2c8;
};
#pragma pack(pop)

unsigned __int64 Render_LinearHeap_ClearAndRelease(void*);

void Render_Rasterizer_Clear(Object* apThis)
{
	apThis->u258 = 0;
	apThis->u250 = 0;
	apThis->u248 = 0;
	apThis->u260 = 0;
	apThis->u270 = 0;
	apThis->u278 = 0;
	apThis->u288 = 0;
	apThis->u290 = 0;
	unsigned __int64 r0 = Render_LinearHeap_ClearAndRelease(&apThis->k8);
	unsigned __int64 v0 = r0;
	apThis->u298 = 0x7fffffff;
	apThis->u29c = 0x7fffffff;
	apThis->u2a4 = 0;
	apThis->u2a8 = 0x7fffffff;
	apThis->u2ac = 0x7fffffff;
	apThis->u2b0 = 0x80000001;
	apThis->u2b4 = 0x80000001;
	apThis->u2b8 = 0;
	apThis->u2c0 = 0;
	apThis->u2c8 = 0;
}
}   // namespace f4m_1424521c0

// @f4 0x1424522b0
// Scaleform::Render::Rasterizer::ClosePath   render_rasterizer.cpp:127
namespace f4m_1424522c0 {
extern "C" void Render_Rasterizer_line(void* self, uint32_t a, uint32_t b, uint32_t c, uint32_t d);

struct Cls_1424522c0 {
    uint8_t unk00[0x2b8];
    uint32_t f2b8;
    uint32_t f2bc;
    uint32_t f2c0;
    uint32_t f2c4;
};

extern "C" void Render_Rasterizer_ClosePath(Cls_1424522c0* self)
{
    uint32_t edx = self->f2c0;
    uint32_t r9d = self->f2b8;
    if (edx != r9d || self->f2c4 != self->f2bc) {
        uint32_t eax = self->f2bc;
        uint32_t r8d = self->f2c4;
        Render_Rasterizer_line(self, edx, r8d, r9d, eax);
        self->f2c0 = self->f2b8;
        self->f2c4 = self->f2bc;
    }
}
}   // namespace f4m_1424522c0

// @f4 0x1424523d0
// Scaleform::Render::Rasterizer::LineTo   render_rasterizer.cpp:115
namespace f4m_1424523e0 {
// The position block of the owning object: fixed-point (1/256 units) and floating-point copies.
struct FixedPosition
{
    int32_t fixedX;
    int32_t fixedY;
    float x;
    float y;
};

class PositionedObject;
void Render_Rasterizer_line(PositionedObject* object, int32_t oldX, int32_t oldY, int32_t newX, int32_t newY);

class PositionedObject
{
public:
    void Render_Rasterizer_LineTo(float x, float y);
};

// Sets the position, converts it to 1/256 fixed point and moves the object from the old fixed position to the new one.
void PositionedObject::Render_Rasterizer_LineTo(float x, float y)
{
    FixedPosition* position = (FixedPosition*)((char*)this + 0x2c0);
    position->x = x;
    position->y = y;
    int32_t newX = (int32_t)(x * 256.0f);
    int32_t newY = (int32_t)(y * 256.0f);
    Render_Rasterizer_line(this, position->fixedX, position->fixedY, newX, newY);
    position->fixedY = newY;
    position->fixedX = newX;
}
}   // namespace f4m_1424523e0

// @f4 0x142452440
// Scaleform::Render::Rasterizer::MoveTo   render_rasterizer.cpp:106
namespace f4m_142452450 {
extern "C" float DAT_142c4b1d0;

struct FUN_142452450_Struct
{
    uint8_t unk000[0x2b8];
    int32_t unk2b8;
    int32_t unk2bc;
    int32_t unk2c0;
    int32_t unk2c4;
    float unk2c8;
    float unk2cc;
};

extern "C" void Render_Rasterizer_MoveTo(FUN_142452450_Struct* self, float x, float y)
{
    self->unk2c8 = x;
    x *= DAT_142c4b1d0;
    self->unk2cc = y;
    y *= DAT_142c4b1d0;
    int32_t ix = static_cast<int32_t>(x);
    self->unk2c0 = ix;
    self->unk2b8 = ix;
    int32_t iy = static_cast<int32_t>(y);
    self->unk2c4 = iy;
    self->unk2bc = iy;
}
}   // namespace f4m_142452450

// @f4 0x142452640
// Scaleform::Render::Rasterizer::SetGamma1   render_rasterizer.cpp:92
namespace f4m_142452650 {
struct Object;

struct Object
{
	char pad00[0x34];
	float f34;
};

unsigned __int64 Render_Rasterizer_setGamma(Object*, unsigned int, float);

void Render_Rasterizer_SetGamma1(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = Render_Rasterizer_setGamma(apThis, 0, afArg1);
	unsigned __int64 v0 = r0;
	apThis->f34 = afArg1;
}
}   // namespace f4m_142452650

// @f4 0x142452670
// Scaleform::Render::Rasterizer::SetGamma2   render_rasterizer.cpp:99
namespace f4m_142452680 {
struct Object;

struct Object
{
	char pad00[0x38];
	float f38;
};

unsigned __int64 Render_Rasterizer_setGamma(Object*, unsigned int, float);

void Render_Rasterizer_SetGamma2(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = Render_Rasterizer_setGamma(apThis, 1, afArg1);
	unsigned __int64 v0 = r0;
	apThis->f38 = afArg1;
}
}   // namespace f4m_142452680

// @f4 0x1424526a0
// Scaleform::Render::Rasterizer::SortCells   render_rasterizer.cpp:369
namespace f4m_1424526b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Rasterizer.cpp, Rasterizer::SortCells
// src: Scaleform GFx 4.3.28, Src/Render/Render_Containers.h (ArrayPaged, ArrayUnsafe), Src/Kernel/SF_Alg.h (ArrayAdaptor)
// src: PC_PDB_2019 0x1424526b0

extern "C" void* memset(void*, int, size_t);

namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val);

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T> class ArrayUnsafe
{
public:
    typedef T ValueType;

    void Resize(UPInt size);

    void Zero()
    {
        memset(Array, 0, sizeof(T) * Size);
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

class Rasterizer;

} // Render

namespace Alg {

template<class T> class ArrayAdaptor
{
public:
    typedef T ValueType;
    ArrayAdaptor() : Data(0), Size(0) {}
    ArrayAdaptor(T* ptr, UPInt size) : Data(ptr), Size(size) {}
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    T*    Data;
    UPInt Size;
};

template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}

} // Alg

namespace Render {

class Rasterizer
{
public:
    struct Cell
    {
        int x, y, Cover, Area;
    };

    struct SortedY
    {
        unsigned Start, Count;
    };

    bool SortCells();

    static bool Render_Rasterizer_cellXLess(const Cell* a, const Cell* b);

    char    pad0[576];
    ArrayPaged<Cell, 4, 16>  Cells;
    ArrayUnsafe<Cell*>       SortedCells;
    ArrayUnsafe<SortedY>     SortedYs;
    Cell    CurrCell;
    int     MinX;
    int     MinY;
    int     MaxX;
    int     MaxY;
};

bool Rasterizer::SortCells()
{
    if(CurrCell.Area | CurrCell.Cover)
    {
        Cells.PushBack(CurrCell);
    }
    CurrCell.x     = 0x7FFFFFFF;
    CurrCell.y     = 0x7FFFFFFF;
    CurrCell.Cover = 0;
    CurrCell.Area  = 0;

    if(Cells.GetSize() == 0)
        return false;
    if(SortedYs.GetSize())
        return true;

    SortedCells.Resize(Cells.GetSize());

    SortedYs.Resize(MaxY - MinY + 1);
    SortedYs.Zero();

    unsigned i;

    for(i = 0; i < Cells.GetSize(); i++)
    {
        SortedYs[Cells[i].y - MinY].Start++;
    }

    unsigned start = 0;
    for(i = 0; i < SortedYs.GetSize(); i++)
    {
        unsigned v = SortedYs[i].Start;
        SortedYs[i].Start = start;
        start += v;
    }

    for(i = 0; i < Cells.GetSize(); i++)
    {
        Cell*       pcell = &Cells[i];
        SortedY&    currY = SortedYs[pcell->y - MinY];
        SortedCells[currY.Start + currY.Count] = pcell;
        ++currY.Count;
    }

    for(i = 0; i < SortedYs.GetSize(); i++)
    {
        const SortedY& currY = SortedYs[i];
        if(currY.Count)
        {
            Alg::ArrayAdaptor<Cell*> sortedCells(&SortedCells[currY.Start], currY.Count);
            Alg::QuickSort(sortedCells, Render_Rasterizer_cellXLess);
        }
    }
    return true;
}

}}
}   // namespace f4m_1424526b0

// @f4 0x1424528b0
// Scaleform::Render::Rasterizer::StretchTo   render_rasterizer.h:100
namespace f4m_1424528c0 {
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



Arg1* Render_Rasterizer_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_1424528c0

// @f4 0x1424528d0
// Scaleform::Render::Rasterizer::SweepScanline   render_rasterizer.cpp:435
namespace f4m_1424528e0 {
// src: PC_PDB_2019 0x1424528e0

namespace Scaleform {

class MemoryHeap;

namespace Render {

struct LinearHeap {
	MemoryHeap* pHeap;
	unsigned __int64 Granularity;
	void* pPagePool;
	void* pLastPage;
	unsigned __int64 MaxPages;
};

struct TessBase {
	void* unk00;
};

template<class T>
struct ArrayUnsafe {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	T* Array;
};

template<class T>
struct ArrayPaged {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	unsigned __int64 NumPages;
	unsigned __int64 MaxPages;
	T** Pages;
};

class Rasterizer : public TessBase {
public:
	struct Cell {
		int x;
		int y;
		int Cover;
		int Area;
	};

	struct SortedY {
		unsigned int Start;
		unsigned int Count;
	};

	enum FillRuleType {
		FillNonZero,
		FillEvenOdd
	};

	void SweepScanline(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, int gammaIdx) const;

	unsigned int CalcAlpha(int area, int gammaIdx) const
	{
		int cover = area >> 9;
		if (cover < 0)
			cover = -cover;
		if (FillRule == FillEvenOdd) {
			cover &= 0x1ff;
			if (cover > 0x100)
				cover = 0x200 - cover;
		}
		if (cover > 255)
			cover = 255;
		return GammaLut[gammaIdx][cover];
	}

	LinearHeap LHeap;
	FillRuleType FillRule;
	float Gamma1;
	float Gamma2;
	unsigned char GammaLut[2][256];
	ArrayPaged<Cell> Cells;
	ArrayUnsafe<Cell*> SortedCells;
	ArrayUnsafe<SortedY> SortedYs;
	Cell CurrCell;
	int MinX;
	int MinY;
	int MaxX;
	int MaxY;
	int StartX;
	int StartY;
	int LastX;
	int LastY;
	float LastXf;
	float LastYf;
};

void Rasterizer::SweepScanline(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, int gammaIdx) const
{
	if (scanline >= SortedYs.Size)
		return;

	unsigned int numCells = SortedYs.Array[scanline].Count;
	Cell* const* cells = &SortedCells.Array[SortedYs.Array[scanline].Start];
	int cover = 0;

	while (numCells) {
		const Cell* cell = *cells;
		int x = cell->x;
		int area = cell->Area;
		cover += cell->Cover;

		while (--numCells) {
			cell = *++cells;
			if (cell->x != x)
				break;
			area += cell->Area;
			cover += cell->Cover;
		}

		if (area) {
			unsigned int a = CalcAlpha((cover << 9) - area, gammaIdx);
			unsigned char* p = pRaster + (x - MinX) * numChannels;
			for (unsigned int i = 0; i < numChannels; ++i)
				p[i] = a;
			++x;
		}

		if (numCells) {
			if (cell->x > x) {
				unsigned int a = CalcAlpha(cover << 9, gammaIdx);
				if (a)
					memset(pRaster + (x - MinX) * numChannels, a, (cell->x - x) * numChannels);
			}
		}
	}
}

}
}
}   // namespace f4m_1424528e0

// @f4 0x142452a80
// Scaleform::Render::Rasterizer::SweepScanlineThreshold   render_rasterizer.cpp:487
namespace f4m_142452a90 {
// src: PC_PDB_2019 0x142452a90

namespace Scaleform {

class MemoryHeap;

namespace Render {

struct LinearHeap {
	MemoryHeap* pHeap;
	unsigned __int64 Granularity;
	void* pPagePool;
	void* pLastPage;
	unsigned __int64 MaxPages;
};

struct TessBase {
	void* unk00;
};

template<class T>
struct ArrayUnsafe {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	T* Array;
};

template<class T>
struct ArrayPaged {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	unsigned __int64 NumPages;
	unsigned __int64 MaxPages;
	T** Pages;
};

class Rasterizer : public TessBase {
public:
	struct Cell {
		int x;
		int y;
		int Cover;
		int Area;
	};

	struct SortedY {
		unsigned int Start;
		unsigned int Count;
	};

	enum FillRuleType {
		FillNonZero,
		FillEvenOdd
	};

	void SweepScanlineThreshold(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, unsigned int threshold) const;

	int CalcAlpha(int area) const
	{
		int cover = area >> 9;
		if (cover < 0)
			cover = -cover;
		if (FillRule == FillEvenOdd) {
			cover &= 0x1ff;
			if (cover > 0x100)
				cover = 0x200 - cover;
		}
		return cover;
	}

	LinearHeap LHeap;
	FillRuleType FillRule;
	float Gamma1;
	float Gamma2;
	unsigned char GammaLut[512];
	ArrayPaged<Cell> Cells;
	ArrayUnsafe<Cell*> SortedCells;
	ArrayUnsafe<SortedY> SortedYs;
	Cell CurrCell;
	int MinX;
	int MinY;
	int MaxX;
	int MaxY;
	int StartX;
	int StartY;
	int LastX;
	int LastY;
	float LastXf;
	float LastYf;
};

void Rasterizer::SweepScanlineThreshold(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, unsigned int threshold) const
{
	if (scanline >= SortedYs.Size)
		return;

	unsigned int numCells = SortedYs.Array[scanline].Count;
	Cell* const* cells = &SortedCells.Array[SortedYs.Array[scanline].Start];
	int cover = 0;

	while (numCells) {
		const Cell* cell = *cells;
		int x = cell->x;
		int area = cell->Area;
		cover += cell->Cover;

		while (--numCells) {
			cell = *++cells;
			if (cell->x != x)
				break;
			area += cell->Area;
			cover += cell->Cover;
		}

		if (area) {
			int alpha = CalcAlpha((cover << 9) - area);
			int a = alpha <= (int)threshold ? 0 : 255;
			if (a) {
				unsigned char* p = pRaster + (x - MinX) * numChannels;
				for (unsigned int i = 0; i < numChannels; ++i)
					p[i] = (unsigned char)a;
			}
			++x;
		}

		if (numCells) {
			if (cell->x > x) {
				int alpha = CalcAlpha(cover << 9);
				int a = alpha <= (int)threshold ? 0 : 255;
				if (a)
					memset(pRaster + (x - MinX) * numChannels, a, (cell->x - x) * numChannels);
			}
		}
	}
}

}
}
}   // namespace f4m_142452a90

// @f4 0x142452d80
// Scaleform::Render::Rasterizer::cellXLess   render_rasterizer.h:175
namespace f4m_142452d90 {
bool Render_Rasterizer_cellXLess(const int* left, const int* right)
{
    return *left < *right;
}
}   // namespace f4m_142452d90

// @f4 0x142452dd0
// Scaleform::Render::Rasterizer::horLine   render_rasterizer.cpp:138
namespace f4m_142452de0 {
struct RasterizerCell
{
    int x;
    int y;
    int Cover;
    int Area;
};

void Render_ArrayPaged_PushBack(void* cells, RasterizerCell* cell);

struct Rasterizer
{
    char pad0[0x240];
    char Cells[0x58];
    RasterizerCell CurrCell;

    __forceinline void setCurrCell(int cellX, int cellY)
    {
        if ((CurrCell.x - cellX) | (CurrCell.y - cellY))
        {
            if (CurrCell.Area | CurrCell.Cover)
            {
                Render_ArrayPaged_PushBack(Cells, &CurrCell);
            }
            CurrCell.x = cellX;
            CurrCell.y = cellY;
            CurrCell.Cover = 0;
            CurrCell.Area = 0;
        }
    }
};

// Scaleform::Render::Rasterizer::horLine  // src: PDB 1.10.155
void Render_Rasterizer_horLine(Rasterizer* self, int ey, int x1, int y1, int x2, int y2)
{
    int ex1 = x1 >> 8;
    int ex2 = x2 >> 8;
    int fx1 = x1 & 0xff;
    int fx2 = x2 & 0xff;

    int delta, p, first, dx;
    int incr, lift, mod, rem;

    // Trivial case. Happens often.
    if (y1 == y2)
    {
        self->setCurrCell(ex2, ey);
        return;
    }

    // Everything is located in a single cell.
    if (ex1 == ex2)
    {
        delta = y2 - y1;
        self->CurrCell.Cover += delta;
        self->CurrCell.Area += (fx1 + fx2) * delta;
        return;
    }

    // A run of adjacent cells on the same horizontal line.
    p = (256 - fx1) * (y2 - y1);
    first = 256;
    incr = 1;
    dx = x2 - x1;
    if (dx < 0)
    {
        p = fx1 * (y2 - y1);
        first = 0;
        incr = -1;
        dx = -dx;
    }

    delta = p / dx;
    mod = p % dx;
    if (mod < 0)
    {
        delta--;
        mod += dx;
    }

    self->CurrCell.Cover += delta;
    self->CurrCell.Area += (fx1 + first) * delta;

    ex1 += incr;
    self->setCurrCell(ex1, ey);
    y1 += delta;

    if (ex1 != ex2)
    {
        p = 256 * (y2 - y1 + delta);
        lift = p / dx;
        rem = p % dx;
        if (rem < 0)
        {
            lift--;
            rem += dx;
        }
        mod -= dx;

        while (ex1 != ex2)
        {
            delta = lift;
            mod += rem;
            if (mod >= 0)
            {
                mod -= dx;
                delta++;
            }
            self->CurrCell.Cover += delta;
            self->CurrCell.Area += 256 * delta;
            y1 += delta;
            ex1 += incr;
            self->setCurrCell(ex1, ey);
        }
    }

    delta = y2 - y1;
    self->CurrCell.Cover += delta;
    self->CurrCell.Area += (fx2 - first + 256) * delta;
}
}   // namespace f4m_142452de0

// @f4 0x1424530a0
// Scaleform::Render::Rasterizer::line   render_rasterizer.cpp:234
namespace f4m_1424530b0 {
// Adds one line of a shape outline to the anti-aliased cell rasterizer: walks
// the scanlines the line crosses and accumulates cover and area per cell.
// The algorithm is the cell rasterizer line() of Anti-Grain Geometry 2.x
// (Copyright (C) 2002-2005 Maxim Shemanarev, permissive licence: "Permission
// to copy, use, modify, sell and distribute this software is granted provided
// this copyright notice appears in all copies"); 24.8 fixed point coordinates.

struct RasterCell
{
    int32_t x;                   // +0x00
    int32_t y;                   // +0x04
    int32_t cover;               // +0x08
    int32_t area;                // +0x0c
};

struct CellStorage
{
    uint8_t unk00[0x58];
};

void Render_ArrayPaged_PushBack(CellStorage* storage, RasterCell* cell);

class CellRasterizer
{
public:
    void Render_Rasterizer_line(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
    void Render_Rasterizer_horLine(int32_t ey, int32_t x1, int32_t y1, int32_t x2, int32_t y2);

    uint8_t     unk000[0x240];
    CellStorage storage;         // +0x240
    RasterCell  current;         // +0x298
    int32_t     minX;            // +0x2a8
    int32_t     minY;            // +0x2ac
    int32_t     maxX;            // +0x2b0
    int32_t     maxY;            // +0x2b4
};

void CellRasterizer::Render_Rasterizer_line(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    int32_t dx = x2 - x1;
    int32_t dy = y2 - y1;
    int32_t ex1 = x1 >> 8;
    int32_t ey1 = y1 >> 8;
    int32_t ex2 = x2 >> 8;
    int32_t ey2 = y2 >> 8;
    int32_t fy1 = y1 & 0xff;
    int32_t fy2 = y2 & 0xff;
    int32_t x_to;
    int32_t p, rem, mod, lift, delta, first, incr;

    if (ex1 < minX) minX = ex1;
    if (ex1 > maxX) maxX = ex1;
    if (ey1 < minY) minY = ey1;
    if (ey1 > maxY) maxY = ey1;
    if (ex2 < minX) minX = ex2;
    if (ex2 > maxX) maxX = ex2;
    if (ey2 < minY) minY = ey2;
    if (ey2 > maxY) maxY = ey2;

    if ((current.x - (ex1)) | (current.y - ey1)) {

        if (current.cover | current.area)

            Render_ArrayPaged_PushBack(&storage, &current);

        current.x = ex1;

        current.y = ey1;

        current.cover = 0;

        current.area = 0;

    }

    if (ey1 == ey2) {
        Render_Rasterizer_horLine(ey1, x1, fy1, x2, fy2);
        return;
    }

    incr = 1;
    if (dx == 0) {
        int32_t ex = x1 >> 8;
        int32_t two_fx = (x1 - (ex << 8)) << 1;
        int32_t area;

        first = 0x100;
        if (dy < 0) {
            first = 0;
            incr = -1;
        }

        delta = first - fy1;
        current.cover += delta;
        current.area += two_fx * delta;

        ey1 += incr;
        if ((current.x - (ex)) | (current.y - ey1)) {
            if (current.cover | current.area)
                Render_ArrayPaged_PushBack(&storage, &current);
            current.x = ex;
            current.y = ey1;
            current.cover = 0;
            current.area = 0;
        }

        delta = first + first - 0x100;
        area = two_fx * delta;
        while (ey1 != ey2) {
            current.cover = delta;
            current.area = area;
            ey1 += incr;
            if ((current.x - (ex)) | (current.y - ey1)) {
                if (current.cover | current.area)
                    Render_ArrayPaged_PushBack(&storage, &current);
                current.x = ex;
                current.y = ey1;
                current.cover = 0;
                current.area = 0;
            }
        }
        delta = fy2 - 0x100 + first;
        current.cover += delta;
        current.area += two_fx * delta;
        return;
    }

    p = (0x100 - fy1) * dx;
    first = 0x100;

    if (dy < 0) {
        p = fy1 * dx;
        first = 0;
        incr = -1;
        dy = -dy;
    }

    delta = p / dy;
    mod = p % dy;

    if (mod < 0) {
        delta--;
        mod += dy;
    }

    int32_t x_from = x1 + delta;
    Render_Rasterizer_horLine(ey1, x1, fy1, x_from, first);

    ey1 += incr;
    if ((current.x - (x_from >> 8)) | (current.y - ey1)) {
        if (current.cover | current.area)
            Render_ArrayPaged_PushBack(&storage, &current);
        current.x = x_from >> 8;
        current.y = ey1;
        current.cover = 0;
        current.area = 0;
    }

    if (ey1 != ey2) {
        p = 0x100 * dx;
        lift = p / dy;
        rem = p % dy;

        if (rem < 0) {
            lift--;
            rem += dy;
        }
        mod -= dy;

        while (ey1 != ey2) {
            delta = lift;
            mod += rem;
            if (mod >= 0) {
                mod -= dy;
                delta++;
            }

            x_to = x_from + delta;
            Render_Rasterizer_horLine(ey1, x_from, 0x100 - first, x_to, first);
            x_from = x_to;

            ey1 += incr;
            if ((current.x - (x_from >> 8)) | (current.y - ey1)) {
                if (current.cover | current.area)
                    Render_ArrayPaged_PushBack(&storage, &current);
                current.x = x_from >> 8;
                current.y = ey1;
                current.cover = 0;
                current.area = 0;
            }
        }
    }
    Render_Rasterizer_horLine(ey1, x_from, 0x100 - first, x2, fy2);
}
}   // namespace f4m_1424530b0

// @f4 0x142453570
// Scaleform::Render::Rasterizer::setCurrCell   render_rasterizer.h:160
namespace f4m_142453580 {
struct Sub_142453580 { char pad[1]; };

struct Obj_142453580
{
    char pad0[0x240];
    Sub_142453580 sub;      // 0x240
    char pad1[0x298 - 0x241];
    uint32_t a;             // 0x298
    uint32_t b;             // 0x29c
    uint32_t c0;            // 0x2a0
    uint32_t c1;            // 0x2a4

    void Render_Rasterizer_setCurrCell(uint32_t newA, uint32_t newB);
};

void Render_ArrayPaged_PushBack(Sub_142453580* sub, uint32_t* key);

void Obj_142453580::Render_Rasterizer_setCurrCell(uint32_t newA, uint32_t newB)
{
    if ((a - newA) | (b - newB))
    {
        if (c0 | c1)
            Render_ArrayPaged_PushBack(&sub, &a);
        a = newA;
        b = newB;
        c0 = 0;
        c1 = 0;
    }
}
}   // namespace f4m_142453580

// @f4 0x1424535f0
// Scaleform::Render::Rasterizer::setGamma   render_rasterizer.cpp:82
namespace f4m_142453600 {
// src: PC_PDB_2019 0x142453600

namespace Scaleform
{
namespace Render
{

class Rasterizer
{
public:
    unsigned char m_unk00[0x3c];      // 0x00

private:
    void setGamma(int idx, float g);

public:
    unsigned char GammaLut[2][256];   // 0x3c
};

void Rasterizer::setGamma(int idx, float g)
{
    for (int i = 0; i < 256; ++i)
        GammaLut[idx][i] = (unsigned char)(powf(i / 255.0f, g) * 255.0f + 0.5f);
}

}
}
}   // namespace f4m_142453600
