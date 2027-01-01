#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>

// @f4 0x1414fea80
// hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape   hknpcompressedheightfieldshape.cpp:109
namespace f4m_1414fea90 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpShape();
    uint16_t m_memSizeAndFlags;     // 0x08
    int16_t m_referenceCount;       // 0x0a
    char pad0c[4];
    uint16_t m_flags;               // 0x10
    char pad12[0x40 - 0x12];
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) throw()
        : hknpShape(flag)
    {
        if (flag.m_finishing)
            m_flags |= 4;
    }
    virtual ~hknpCompositeShape();
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag) throw()
        : hknpCompositeShape(flag)
    {
    }
    virtual ~hknpHeightFieldShape();
    char padh[0xf0 - 0x40];
};

class hknpCompressedHeightFieldShape : public hknpHeightFieldShape
{
public:
    hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag f) throw();
    virtual ~hknpCompressedHeightFieldShape();
    char padc[0x120 - 0xf0];
};

// src: PC_PDB_2019 0x1414fea90
hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag f) throw()
    : hknpHeightFieldShape(f)
{
}
}   // namespace f4m_1414fea90

// @f4 0x1414feac0
// hknpCompressedHeightFieldShape::calcSize   hknpcompressedheightfieldshape.cpp:116
namespace f4m_1414fead0 {
struct Obj_1414fead0
{
    int hknpCompressedHeightFieldShape_calcSize();
};

int Obj_1414fead0::hknpCompressedHeightFieldShape_calcSize()
{
    return 0x120;
}
}   // namespace f4m_1414fead0

// @f4 0x1414fead0
// hknpCompressedHeightFieldShape_getHeightAt   hknpcompressedheightfieldshape.inl:21
namespace f4m_1414feae0 {
// Minimal view of the compressed height-field shape: only the fields read here.
typedef struct {
    char pad0[0xa0];
    int m_numColumns;                 // 0xa0
    int m_numRows;                    // 0xa4
    char pad1[0xf0 - 0xa8];
    const uint16_t* m_heights;        // 0xf0
    char pad2[0x114 - 0xf8];
    float m_offset;                   // 0x114
    float m_scale;                    // 0x118
} HeightFieldShapeView;

// src: PC_PDB_2019 0x1414feae0
float hknpCompressedHeightFieldShape_getHeightAt(
    const HeightFieldShapeView* self, int x, int z)
{
    int numColumns = self->m_numColumns;

    if (x < 0) x = 0;
    else if (x > numColumns) x = numColumns;

    int numRows = self->m_numRows;
    if (z < 0) z = 0;
    else if (z > numRows) z = numRows;

    int64_t index = ((int64_t)numColumns + 1) * (int64_t)z + (int64_t)x;
    uint16_t h = self->m_heights[index];
    return (float)h * self->m_scale + self->m_offset;
}
}   // namespace f4m_1414feae0

// @f4 0x1414feb40
// hknpCompressedHeightFieldShape_getShapeTagAt   hknpcompressedheightfieldshape.inl:35
namespace f4m_1414feb50 {
// src: PC_PDB_2019 0x1414feb50

namespace hkMath
{
    // Keeps value inside [min, max].
    template <typename T>
    inline T clamp(T value, T min, T max)
    {
        return (value < min) ? min : ((value > max) ? max : value);
    }
}

// The compressed height field, as much of it as the tag lookup reads.
struct hknpCompressedHeightFieldShape
{
    char            m_pad00[0xa0];  // +0x00
    int             m_numColumns;   // +0xa0
    int             m_numRows;      // +0xa4
    char            m_padA8[0x58];  // +0xa8
    unsigned short* m_shapeTags;    // +0x100
    unsigned int    m_numShapeTags; // +0x108
};

// Shape tag of the cell at the given column and row, clamped to the grid.
unsigned short hknpCompressedHeightFieldShape_getShapeTagAt(
    const hknpCompressedHeightFieldShape* shape, int x, int y)
{
    if (shape->m_numShapeTags == 0)
        return 0xffff;

    const int ix = hkMath::clamp(x, 0, shape->m_numColumns);
    const int iy = hkMath::clamp(y, 0, shape->m_numRows);

    return shape->m_shapeTags[ix + (shape->m_numColumns + 1) * iy];
}
}   // namespace f4m_1414feb50

// @f4 0x1414fec50
// hknpCompositeShape::hknpCompositeShape   hknpcompositeshape.inl:15
namespace f4m_1414fec60 {
// src: PC_PDB_2019 0x1414fec60

// Passed by value to the constructors of Havok objects that are being read
// from a file, so a constructor can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();

    unsigned int m_referenceCount;    // 0x08
    unsigned int m_memSizeAndFlags;   // 0x0c
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);

    unsigned short m_flags;           // 0x10
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding[0x30];    // up to m_edgeWeldingMap at 0x30
};

hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    // A loaded composite shape keeps its composite marker.
    if (flag.m_finishing)
        m_flags |= 4;
}
}   // namespace f4m_1414fec60

// @f4 0x1414fec80
// hknpHeightFieldShape::hknpHeightFieldShape   hknpheightfieldshape.h:83
namespace f4m_1414fec90 {
// src: PC_PDB_2019 0x1414fec90

class hkFinishLoadedObjectFlag { public: uint32_t value; };
class hknpShape {
public:
    virtual void shapeVtableAnchor();
    void* vtable;
    uint16_t flags;
    hknpShape(hkFinishLoadedObjectFlag flag);
};

class hknpCompositeShape : public hknpShape {
public:
    virtual void compositeVtableAnchor();
    inline hknpCompositeShape(hkFinishLoadedObjectFlag flag);
};

class hknpHeightFieldShape : public hknpCompositeShape {
public:
    virtual void heightFieldVtableAnchor();
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag);
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag) {
    if (flag.value) flags |= 4;
}

hknpHeightFieldShape::hknpHeightFieldShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag) {
}
}   // namespace f4m_1414fec90

// @f4 0x1414fecd0
// hknpCompressedHeightFieldShape::~hknpCompressedHeightFieldShape
namespace f4m_1414fece0 {
struct Allocator {
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void Free(void* ptr, int size) {}
};

extern void* hkContainerHeapAllocator_s_alloc;
void hknpSparseCompactMap_dtor(void*);
void hknpMinMaxQuadTree_dtor(void*);
void hknpShape_dtor(void*);

struct Array {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    ~Array() throw() {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    uint8_t pad0[0x30];
    unsigned char m30;
    uint8_t pad31[0x7f];
    unsigned char mb0;
    uint8_t padb1[0x3f];
    Array mf0;
    Array m100;
};

void hknpCompressedHeightFieldShape_dtor(Object* apArg1)
{
    apArg1->m100.~Array();
    apArg1->mf0.~Array();
    hknpMinMaxQuadTree_dtor(&apArg1->mb0);
    hknpSparseCompactMap_dtor(&apArg1->m30);
    hknpShape_dtor(apArg1);
}
}   // namespace f4m_1414fece0

// @f4 0x1414feeb0
// hknpCompressedHeightFieldShape::`scalar deleting destructor'
namespace f4m_1414feec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompressedHeightFieldShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1414feec0(hkObj* self, uint32_t flags) {
    hknpCompressedHeightFieldShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414feec0

// @f4 0x1414ff090
// hknpCompressedHeightFieldShape::getQuadInfoAt   hknpcompressedheightfieldshape.inl:48
namespace f4m_1414ff0a0 {
class hknpCompressedHeightFieldShape {
public:
    void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const;

    __forceinline int index(int x, int z) const
    {
        int cx = hkMath::clamp(x, 0, m_numX);
        int cz = hkMath::clamp(z, 0, m_numZ);
        return cz * (m_numX + 1) + cx;
    }

    __forceinline float toFloat(hkUint16 h) const
    {
        return float(h) * m_scale + m_offset;
    }

    char m_pad0[0xa0];
    int m_numX;
    int m_numZ;
    char m_pad1[0x48];
    hkArray<hkUint16> m_heights;
    hkArray<hkUint16> m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;
};

// src: PC_PDB_2019 0x1414ff0a0
void hknpCompressedHeightFieldShape::getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const
{
    *flipOut = m_triangleFlip;
    if (m_shapeTags.isEmpty()) {
        *infoOut = 0xffff;
    } else {
        *infoOut = m_shapeTags[index(x, z)];
    }
    const int x1 = x + 1;
    const int z1 = z + 1;
    hkUint16 h11 = m_heights[index(x1, z1)];
    hkUint16 h01 = m_heights[index(x, z + 1)];
    hkUint16 h10 = m_heights[index(x + 1, z)];
    hkUint16 h00 = m_heights[index(x, z)];
    heightsOut->set(toFloat(h00), toFloat(h10), toFloat(h01), toFloat(h11));
}
}   // namespace f4m_1414ff0a0
