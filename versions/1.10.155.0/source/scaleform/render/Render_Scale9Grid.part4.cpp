#include "f4_common.h"
#include <math.h>
#include <string.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14236b170
// Scaleform::Render::Scale9GridInfo::`scalar deleting destructor'
namespace f4m_14236b180 {
class MemoryHeap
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Render_Scale9GridInfo_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14236b180

// @f4 0x14236c200
// Scaleform::Render::Scale9GridInfo::GetScale   render_scale9grid.cpp:292
namespace f4m_14236c210 {
struct SampleAxes {
    float x[4];
    float y[4];
};

float Render_Scale9GridInfo_GetScale(const SampleAxes* samples)
{
    const float diagonal = 0.70710678f;
    float total = 0.0f;
    for (int i = 5; i < 14; ++i) {
        const SampleAxes& sample = samples[i];
        float x = sample.x[1] * diagonal + sample.x[0] * diagonal;
        float y = sample.y[1] * diagonal + sample.y[0] * diagonal;
        total += sqrtf(y * y + x * x);
    }
    return total / 9.0f;
}
}   // namespace f4m_14236c210

// @f4 0x14236c510
// Scaleform::Render::Scale9GridInfo::GetXScale   render_scale9grid.cpp:302
namespace f4m_14236c520 {
float sqrtf_f(float value);   // sqrtf (the CRT function; Scaleform calls it out of line)
extern const float DAT_142c4b1b0;   // 3.0f

namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4
{
public:
    T GetXScale() const { return sqrtf_f(M[0][0] * M[0][0] + M[1][0] * M[1][0]); }

    T M[2][4];
};

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

struct Scale9GridInfo
{
    float GetXScale() const;

    char pad00[0x10];                       // RefCountBase
    Rect<float> Scale9;                     // 0x10
    Matrix2x4<float> S9gMatrix;             // 0x20
    Matrix2x4<float> ShapeMatrix;           // 0x40
    Rect<float> Bounds;                     // 0x60
    Rect<float> ResultingGrid;              // 0x70
    Matrix2x4<float> InverseMatrix;         // 0x80
    Matrix2x4<float> ResultingMatrices[9];  // 0xa0
};

// src: PC_PDB_2019 0x14236c520
float Scale9GridInfo::GetXScale() const
{
    float s = 0;
    s += ResultingMatrices[0].GetXScale();
    s += ResultingMatrices[1].GetXScale();
    s += ResultingMatrices[2].GetXScale();
    return s / DAT_142c4b1b0;
}

} }
}   // namespace f4m_14236c520

// @f4 0x14236c690
// Scaleform::ArrayStaticBuffPOD<unsigned short,72,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_14236c6a0 {
namespace Scaleform { class MemoryHeap; }
// Memory::pGlobalHeap (src: PDB 1.10.155)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14236c6a0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, template arguments)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots and their names): the allocator interface the array talks to
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual unsigned __int64 GetFootprint() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual const void* GetExactDebugInfo() = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
    };


    // src: PDB 1.10.155 (members, PushBack and its parameter): an array that keeps its first StaticCount elements
    // in place and moves to the heap beyond them
    template <class Element, int StaticCount, int HeapTag>
    class ArrayStaticBuffPOD
    {
    public:
        void PushBack(const Element& val);

    private:
        MemoryHeap* pHeap;
        unsigned __int64 Size;
        unsigned __int64 Reserved;
        Element Static[StaticCount];
        Element* Data;
    };

    // Appends val: the first StaticCount elements go to the array's own storage; the first one beyond moves them to
    // a heap block of twice the reserved space, which doubles whenever it fills.
    template <>
    void ArrayStaticBuffPOD<unsigned short, 72, 2>::PushBack(const unsigned short& val)
    {
        if (Size < 72)
        {
            Static[Size++] = val;
        }
        else
        {
            if (Size == 72)
            {
                Reserved *= 2;
                unsigned short* p;
                if (pHeap)
                    p = (unsigned short*)pHeap->Alloc(Reserved * 2, 0);
                else
                    p = (unsigned short*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * 2, 0);
                Data = p;
                memcpy(p, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                unsigned __int64 bytes = Reserved * 2;
                Data = (unsigned short*)Scaleform_Memory_pGlobalHeap->Realloc(Data, bytes);
            }
            Data[Size++] = val;
        }
    }
}
}   // namespace f4m_14236c6a0

// @f4 0x14236c7e0
// Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType,72,2>::PushBack   sf_arraystaticbuff.h:51
namespace f4m_14236c7f0 {
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: Scaleform heap interfaces and virtual dispatch
class MemoryHeap
{
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment, const AllocInfo* info);
};

namespace Render
{
class Scale9GridTess
{
public:
    // src: PC_PDB_2019 0x14236c7f0
    struct TmpVertexType
    {
        unsigned int AreaCode;
        unsigned int VerIdx;
        float Slope;
    };
};
}

// src: PC_PDB_2019 0x14236c7f0
template <class T, size_t StaticSize, size_t Grow>
class ArrayStaticBuffPOD
{
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    T Static[StaticSize];
    T* Data;

public:
    void PushBack(const T& val);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// src: Scaleform heap allocation interface
class Memory {
public:
    static void* Alloc(MemoryHeap* heap, size_t bytes)
    {
        return heap->Alloc(bytes, 0);
    }

    static void* AllocAutoHeap(const void* owner, size_t bytes)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, bytes, 0);
    }
};

}

// src: PC_PDB_2019 0x14236c7f0
template <>
void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>::PushBack(
    const Render::Scale9GridTess::TmpVertexType& val)
{
    typedef Render::Scale9GridTess::TmpVertexType T;

    if (Size < 72) {
        Static[Size++] = val;
    } else {
        if (Size == 72) {
            Reserved *= 2;
            void* allocation = pHeap ? Memory::Alloc(pHeap, Reserved * sizeof(T))
                                     : Memory::AllocAutoHeap(this, Reserved * sizeof(T));
            Data = static_cast<T*>(allocation);
            struct StaticBuffer {
                T Elements[72];
            };
            *static_cast<StaticBuffer*>(allocation) = *reinterpret_cast<const StaticBuffer*>(Static);
        } else if (Size >= Reserved) {
            T* allocation = Data;
            Reserved *= 2;
            const size_t bytes = Reserved * sizeof(T);
            Data = static_cast<T*>(Scaleform_Memory_pGlobalHeap->Realloc(allocation, bytes));
        }
        Data[Size++] = val;
    }
}
}   // namespace f4m_14236c7f0

// @f4 0x14236c990
// Scaleform::Render::SegmentLineIntersection   render_scale9grid.cpp:364
namespace f4m_14236c9a0 {
namespace Scaleform {
namespace Render {

// Intersects segment A-B with line C-D; writes the point on A-B.  src: PC_PDB_2019 0x14236c9a0
bool SegmentLineIntersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy,
                             float* x, float* y, float epsilon)
{
    float denom = (dy - cy) * (bx - ax) - (dx - cx) * (by - ay);
    if (fabs(denom) < epsilon)
        return false;
    float t = ((dx - cx) * (ay - cy) - (dy - cy) * (ax - cx)) / denom;
    if (t < -1e-5f || t > 1.00001f)
        return false;
    *x = ax + t * (bx - ax);
    *y = ay + t * (by - ay);
    return true;
}

}
}
}   // namespace f4m_14236c9a0

// @f4 0x14236cb10
// Scaleform::Render::Scale9GridInfo::Transform   render_scale9grid.cpp:261
namespace f4m_14236cb20 {
namespace Scaleform { namespace Render {

struct Rect_float_14236cb20
{
	float left, top, right, bottom;
};

struct Matrix2x4_float_14236cb20
{
	float m[8];
};

struct Scale9GridInfo
{
	float unk00, unk04, unk08, unk0c;
	Rect_float_14236cb20 Scale9;
	Matrix2x4_float_14236cb20 S9gMatrix;
	Matrix2x4_float_14236cb20 ShapeMatrix;
	Rect_float_14236cb20 Bounds;
	Rect_float_14236cb20 ResultingGrid;
	Matrix2x4_float_14236cb20 InverseMatrix;
	Matrix2x4_float_14236cb20 ResultingMatrices[9];

	unsigned int Transform(float* x, float* y) const;
};

}}

extern unsigned char codeToMtx[];

// src: PC_PDB_2019 0x14236cb20
unsigned int Scaleform::Render::Scale9GridInfo::Transform(float* x, float* y) const
{
	float px = x[0];
	float py = y[0];
	x[0] = py * ShapeMatrix.m[1] + px * ShapeMatrix.m[0] + ShapeMatrix.m[3];
	y[0] = py * ShapeMatrix.m[5] + px * ShapeMatrix.m[4] + ShapeMatrix.m[7];

	unsigned int code = 0;
	float tx = x[0];
	float ty = y[0];
	code = (code << 1) | (unsigned int)(ResultingGrid.top > ty);
	code = (code << 1) | (unsigned int)(ResultingGrid.left > tx);
	code = (code << 1) | (unsigned int)(ty > ResultingGrid.bottom);
	code = (code << 1) | (unsigned int)(tx > ResultingGrid.right);

	const Matrix2x4_float_14236cb20& m = ResultingMatrices[codeToMtx[code]];
	x[0] = ty * m.m[1] + tx * m.m[0] + m.m[3];
	y[0] = ty * m.m[5] + tx * m.m[4] + m.m[7];

	tx = x[0];
	ty = y[0];
	x[0] = ty * InverseMatrix.m[1] + tx * InverseMatrix.m[0] + InverseMatrix.m[3];
	y[0] = ty * InverseMatrix.m[5] + tx * InverseMatrix.m[4] + InverseMatrix.m[7];
	return code;
}
}   // namespace f4m_14236cb20

// @f4 0x14236cef0
// Scaleform::Render::Scale9GridTess::addVertex   render_scale9grid.cpp:387
namespace f4m_14236cf00 {
// One four-component entry in the destination list.
struct Entry
{
    float x;                  // 0x00
    float y;                  // 0x04
    float z;                  // 0x08
    float w;                  // 0x0c
};

// The destination list.
struct Self
{
    Entry entries[24];        // 0x000
    uint32_t count;           // 0x180
};

// The other list's owner.
struct Other;

// The three-component key appended to the other list.
struct Point
{
    int32_t first;            // 0x00
    int32_t second;           // 0x04
    float third;              // 0x08
};

extern "C" void Scaleform_ArrayStaticBuffPOD_PushBack(Other* other, Point* point);

// Appends the point to both lists.
extern "C" void Render_Scale9GridTess_addVertex(Self* self, Other* other, float x, float y, float z, float w, int32_t id)
{
    Point point;
    point.first = id;
    point.second = self->count;
    point.third = 0.0f;
    Scaleform_ArrayStaticBuffPOD_PushBack(other, &point);

    Entry* entry = &self->entries[self->count];
    entry->x = x;
    entry->y = y;
    entry->z = z;
    entry->w = w;
    ++self->count;
}
}   // namespace f4m_14236cf00

// @f4 0x14236cf80
// Scaleform::Render::Scale9GridTess::addVertices   render_scale9grid.cpp:396
namespace f4m_14236cf90 {
// src: PC_PDB_2019 0x14236cf90 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (template arguments, PushBack)
    template <class T, int Count, int Id>
    class ArrayStaticBuffPOD
    {
    public:
        void PushBack(const T& item);
    };

    namespace Render
    {
        // src: PDB 1.10.155 (member, Transform)
        template <class T>
        class Matrix2x4
        {
        public:
            // the 2D affine part: two rows, the translation in the last column
            void Transform(T* px, T* py) const
            {
                const T inX = *px;
                const T inY = *py;
                *px = M[0][0] * inX + M[0][1] * inY + M[0][3];
                *py = M[1][0] * inX + M[1][1] * inY + M[1][3];
            }

            T M[2][4];
        };

        // src: PDB 1.10.155 (members, Set)
        struct Image9GridVertex
        {
            void Set(float px, float py, float pu, float pv)
            {
                x = px;
                y = py;
                u = pu;
                v = pv;
            }

            float x;
            float y;
            float u;
            float v;
        };

        // src: PDB 1.10.155 (members, TmpVertexType, addVertices)
        struct Scale9GridTess
        {
            struct TmpVertexType
            {
                unsigned int AreaCode;
                unsigned int VerIdx;
                float Slope;
            };


            void addVertices(ArrayStaticBuffPOD<TmpVertexType, 72, 2>& ver, const Matrix2x4<float>& toUV, float x, float y, unsigned int code1, unsigned int code2);

            Image9GridVertex Vertices[24];
            unsigned int VerCount;
            ArrayStaticBuffPOD<unsigned short, 72, 2> Indices;
        };

        void Scale9GridTess::addVertices(ArrayStaticBuffPOD<TmpVertexType, 72, 2>& ver, const Matrix2x4<float>& toUV, float x, float y, unsigned int code1, unsigned int code2)
        {
            // texture coordinates come from the position through the UV matrix
            float texU = x;
            float texV = y;
            toUV.Transform(&texU, &texV);

            // both area codes point at the vertex about to be added
            TmpVertexType tmpVer1 = { code1, VerCount, 0 };
            TmpVertexType tmpVer2 = { code2, VerCount, 0 };
            ver.PushBack(tmpVer1);
            ver.PushBack(tmpVer2);

            Vertices[VerCount].Set(x, y, texU, texV);
            VerCount++;
        }
    }
}
}   // namespace f4m_14236cf90

// @f4 0x14236d100
// Scaleform::Render::Scale9GridTess::tessellateArea   render_scale9grid.cpp:493
namespace f4m_14236d110 {
extern "C" {
void Scaleform_Alg_QuickSortSliced(void* vertices, unsigned __int64 first, unsigned __int64 last, void (*compare)());
void Render_Scale9GridTess_cmpSlopes();
}

namespace Scaleform {

template<class T, int StaticSize, int SID>
struct ArrayStaticBuffPOD
{
    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 Reserved;
    T Static[StaticSize];
    T* Data;

    const T& operator[](unsigned __int64 i) const { return Data[i]; }
    T& operator[](unsigned __int64 i) { return Data[i]; }
    const T& At(unsigned __int64 i) const { return Data[i]; }
    T& At(unsigned __int64 i) { return Data[i]; }
    T ValueAt(unsigned __int64 i) const { return Data[i]; }
    unsigned __int64 GetSize() const { return Size; }
    void CutAt(unsigned __int64 size) { if (size < Size) Size = size; }
    void PushBack(const T& val);
private:
    ArrayStaticBuffPOD(const ArrayStaticBuffPOD<T, StaticSize, SID>&);
    const ArrayStaticBuffPOD<T, StaticSize, SID>& operator=(const ArrayStaticBuffPOD<T, StaticSize, SID>&);
};

namespace Render {

struct Image9GridVertex
{
    float x;
    float y;
    float u;
    float v;
};

namespace Math2D {

inline float SlopeRatio(float x1, float y1, float x2, float y2)
{
    float bx = x2 - x1;
    float by = y2 - y1;
    float den = ((float)(bx*bx + by*by) * 2);
    if (den == 0)
    {
        return 0;
    }
    float a = (bx*bx) / den;
    if (bx < 0) a = -a;
    if (by > 0) a = 1-a;
    return a - 0.5f;
}

}

struct Scale9GridTess
{
    struct TmpVertexType
    {
        unsigned AreaCode;
        unsigned VerIdx;
        float Slope;
    };

    typedef ArrayStaticBuffPOD<TmpVertexType, 72, 2> TmpVertices;

    Image9GridVertex Vertices[24];
    unsigned VerCount;
    ArrayStaticBuffPOD<unsigned short, 72, 2> Indices;
};

// Scale9GridTess::tessellateArea  // src: PC_PDB_2019 0x14236d110
void Render_Scale9GridTess_tessellateArea(Scale9GridTess *self, Scale9GridTess::TmpVertices& ver, unsigned i1, unsigned i2)
{
    if (i1+3 <= i2)
    {
        unsigned i;
        float cx = 0;
        float cy = 0;

        // Compute the center.
        for (i = i1; i < i2; ++i)
        {
            Scale9GridTess::TmpVertexType& v = ver[i];
            cx += self->Vertices[v.VerIdx].x;
            cy += self->Vertices[v.VerIdx].y;
        }
        cx /= (i2-i1);
        cy /= (i2-i1);

        // Compute the slope ratios.
        for (i = i1; i < i2; ++i)
        {
            Scale9GridTess::TmpVertexType& v = ver[i];
            v.Slope = Math2D::SlopeRatio(cx, cy, self->Vertices[v.VerIdx].x, self->Vertices[v.VerIdx].y);
        }

        // Sort the vertices in the counter-clockwise direction.
        Scaleform_Alg_QuickSortSliced(&ver, i1, i2, &Render_Scale9GridTess_cmpSlopes);

        // Add indices so they form a triangle fan.
        for(i = i1+2; i < i2; ++i)
        {
            unsigned short index = (unsigned short)ver[i1].VerIdx;
            self->Indices.PushBack(index);
            index = (unsigned short)ver[i-1].VerIdx;
            self->Indices.PushBack(index);
            index = (unsigned short)ver[i].VerIdx;
            self->Indices.PushBack(index);
        }
    }
}

}}
}   // namespace f4m_14236d110

// @f4 0x14236d600
// Scaleform::Render::Scale9GridTess::transformVertex   render_scale9grid.cpp:463
namespace f4m_14236d610 {
// Which of the nine resizing matrices belongs to each clip code.
extern const unsigned char codeToMtx_2[16];

namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4 {
public:
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

template <typename T>
struct Rect {
    T x1;
    T y1;
    T x2;
    T y2;
};

// The data of a nine-slice scaled shape.
struct Scale9GridInfo {
    char unk00[0x70];
    Rect<float> ResizingRect;
    Matrix2F ShapeMatrix;
    Matrix2F ResizingMatrices[9];
};

struct Image9GridVertex {
    float x;
    float y;
};

class Scale9GridTess {
private:
    void transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const;
};

// src: PC_PDB_2019 0x14236d610
void Scale9GridTess::transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const
{
    unsigned code = ((v.y < s9g.ResizingRect.y1) << 3) | ((v.x < s9g.ResizingRect.x1) << 2) | ((v.y > s9g.ResizingRect.y2) << 1) |
                    (v.x > s9g.ResizingRect.x2);
    s9g.ResizingMatrices[codeToMtx_2[code]].Transform(&v.x, &v.y);
    s9g.ShapeMatrix.Transform(&v.x, &v.y);
}

}
}
}   // namespace f4m_14236d610

// @f4 0x142b317f0
// `dynamic initializer for 'Scaleform::Render::Image9GridVertex::Format''   render_scale9grid.cpp:34
namespace f4m_142b31800 {
void destroy_Format();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Format()
{
    atexit_f(destroy_Format);
}
}   // namespace f4m_142b31800

// @f4 0x142b31800
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b31810 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b31810()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b31810

// @f4 0x142c01a20
// `dynamic atexit destructor for 'Scaleform::Render::Image9GridVertex::Format''
namespace f4m_142c01a30 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_1438a0528;

void Scaleform_RefCountImpl_Release(void* instance);

void destroy_Format()
{
    if (DAT_1438a0528) {
        Scaleform_RefCountImpl_Release(DAT_1438a0528);
    }
}
}   // namespace f4m_142c01a30
