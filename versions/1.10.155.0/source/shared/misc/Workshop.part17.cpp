#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x1402541f0
// hknpConvexPolytopeShape::getFaceInfo   hknpconvexpolytopeshape.inl:69
namespace f4m_140254200 {
// src: PC_PDB_2019 0x140254200

// 16-byte SIMD vector used by the physics shapes (hkVector4f in the original headers).
struct hkVector4f
{
    __m128 m_quad;
};

// A relative array: the two 16-bit header words sit inline, the elements live at
// a byte offset measured from the array's own address (hkRelArray in the original headers).
template <typename T>
class hkRelArray
{
public:
    unsigned short getSize() const { return m_size; }

    const T& operator[](int i) const { return getData()[i]; }

    const T* getData() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    unsigned short m_size;    // 0x00
    unsigned short m_offset;  // 0x02
};

// Polymorphic base of the convex shapes; only its size (0x40) matters here.
class hknpConvexShape
{
public:
    virtual ~hknpConvexShape();

private:
    unsigned char m_unused[56];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // One face of the polytope: an index range into m_indices plus the face's
    // smallest edge angle.
    struct Face
    {
        unsigned char m_firstIndex;  // 0x00
        unsigned char m_numIndices;  // 0x01
        unsigned char m_planeIndex;  // 0x02
        unsigned char m_minAngle;    // 0x03
    };

    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;

private:
    hkRelArray<hkVector4f> m_planes;    // 0x40
    hkRelArray<Face> m_faces;           // 0x44
    hkRelArray<unsigned char> m_indices; // 0x48
};

void hknpConvexPolytopeShape::getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const
{
    planeOut.m_quad = m_planes[faceId].m_quad;
    minAngleOut = m_faces[faceId].m_minAngle;
}
}   // namespace f4m_140254200

// @f4 0x140254220
// hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknp   hknpcollisionquerydispatcher.inl:1258
namespace f4m_140254230 {
void* hknpCollisionQueryDispatcherBase_DispatchTable_getFunction(void** table, int row, int col)
{
    return table[(int64_t)row * 11 + (int64_t)col];
}
}   // namespace f4m_140254230

// @f4 0x140254240
// hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShap   hknpcollisionquerydispatcher.inl:1258
namespace f4m_140254250 {
void* hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_2(void** table, int row, int col)
{
    return table[(int64_t)row * 11 + (int64_t)col];
}
}   // namespace f4m_140254250

// @f4 0x140254280
// hknpFlippedShapeCastQueryCollector::getHits   hknpflippedshapecastquerycollector.inl:34
namespace f4m_140254290 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpFlippedShapeCastQueryCollector_getHits(Object* apArg1)
{
    apArg1->m30->vf6();
}
}   // namespace f4m_140254290

// @f4 0x1402542c0
// hknpMaskedShape::getMask   hknpmaskedshape.h:37
namespace f4m_1402542d0 {
// Object whose +0x40 slot holds the 64-bit value this accessor returns.
struct SettingsStorage {
    uint64_t reserved[8];   // +0x00 .. +0x3f
    uint64_t value;         // +0x40
};

uint64_t hknpMaskedShape_getMask(const SettingsStorage* self) {
    return self->value;
}
}   // namespace f4m_1402542d0

// @f4 0x1402542d0
// hknpFlippedShapeCastQueryCollector::getNumHits   hknpflippedshapecastquerycollector.inl:29
namespace f4m_1402542e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpFlippedShapeCastQueryCollector_getNumHits(Object* apArg1)
{
    apArg1->m30->vf5();
}
}   // namespace f4m_1402542e0

// @f4 0x1402542f0
// hknpScaledConvexShapeBase::getScale   hknpscaledconvexshape.inl:51
namespace f4m_140254300 {
// src: PC_PDB_2019 0x140254300
class hkVector4f;
class hknpScaledConvexShapeBase {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpScaledConvexShapeBase::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace f4m_140254300

// @f4 0x140254410
// hknpFlippedShapeCastQueryCollector::hasHit   hknpflippedshapecastquerycollector.inl:24
namespace f4m_140254420 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hknpFlippedShapeCastQueryCollector_hasHit(Object* apArg1)
{
    apArg1->m30->vf4();
}
}   // namespace f4m_140254420

// @f4 0x140254420
// hknpShapeQueryInterface_setEOT   hknpshapequeryinterface.inl:12
namespace f4m_140254430 {
// src: PC_PDB_2019 0x140254430
// The helper has no name in the development build's symbols; it takes the
// component-wise minimum of two four-float vectors in place.

extern "C" void hknpShapeQueryInterface_setEOT_f(const __m128* a, __m128* b)
{
    *b = _mm_min_ps(*b, *a);
}
}   // namespace f4m_140254430

// @f4 0x140254430
// hknpConvexPolytopeShape::init   hknpconvexpolytopeshape.inl:44
namespace f4m_140254440 {
struct hkVector4f { float v[4]; };
struct hknpFace { unsigned char d[4]; };

template <typename T>
struct hkRelArray
{
    unsigned short m_size;
    unsigned short m_offset;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    char pad0[8];
    unsigned short m_flags;
    char pad1[46];
};

class hknpConvexShape : public hknpShape
{
public:
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpFace> m_faces;
    hkRelArray<unsigned char> m_indices;
};

static inline unsigned short alignUp16(unsigned short x) { return (unsigned short)((x + 15) & 0xfff0); }

// src: PC_PDB_2019 0x140254440
void hknpConvexPolytopeShape::init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
{
    m_flags |= 2;
    if (numFaces < 256)
    {
        m_flags |= 0x100;
    }
    int numPlanes = (numFaces + 3) & ~3;

    unsigned short planesOffset = alignUp16((unsigned short)(alignUp16((unsigned short)sizeOfBaseClass) + numVertices * 16));
    unsigned short facesOffset = alignUp16((unsigned short)(planesOffset + numPlanes * 16));
    unsigned short indicesOffset = alignUp16((unsigned short)(facesOffset + numFaces * 4));

    m_planes.m_offset = planesOffset - 0x40;
    m_planes.m_size = (unsigned short)numPlanes;
    m_faces.m_size = (unsigned short)numFaces;
    m_faces.m_offset = facesOffset - 0x44;
    m_indices.m_size = (unsigned short)numIndices;
    m_indices.m_offset = indicesOffset - 0x48;
}
}   // namespace f4m_140254440

// @f4 0x1402546c0
// Workshop::hknpCheckShelterHitsCollector::reset   workshop.cpp:6840
namespace f4m_1402546d0 {
// src: PC_PDB_2019 0x1402546d0

struct __declspec(align(16)) hkVector4f { float m_x; float m_y; float m_z; float m_w; };

struct hknpBodyId
{
    unsigned int m_value;
    operator unsigned int() const { return m_value; }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        hknpBodyId m_unk08;
        unsigned int m_unk0C;
        unsigned int m_unk10;
        unsigned int m_unk14;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_unk24;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned int m_queryType;
    unsigned int m_hitResult;
};

struct BSTObjectArenaScrapAlloc { unsigned int m_unk00; unsigned int m_unk04; };

template <class T> class BSTScrapSet;

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
public:
    struct NoOpFunctor {};
    struct Node { Key m_keys[8]; Node* m_children[9]; unsigned int m_count; };
private:
    template <class> friend class BSTScrapSet;
    template <class Functor>
    void ClearNode(Node** appNode, Functor& arFunctor, bool abFree);
public:
    unsigned int m_size;
    unsigned int m_maxEntries;
    Node* m_pRoot;
    Node* m_pFree;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry { T m_key; };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;

    __forceinline void Clear()
    {
        typename Policy::Node* pNode = m_tree.m_pRoot;
        if (pNode)
        {
            unsigned int uiCount = pNode->m_count;
            if (uiCount != 0)
            {
                typename Policy::NoOpFunctor functor;
                typename Policy::Node** ppChild = pNode->m_children;
                do
                {
                    m_tree.ClearNode(ppChild++, functor, false);
                } while (--uiCount);
                m_tree.ClearNode(ppChild, functor, false);
            }
            pNode->m_children[0] = m_tree.m_pFree;
            pNode->m_count = 0;
            m_tree.m_pFree = pNode;
        }
        m_tree.m_pRoot = 0;
        m_tree.m_size = 0;
    }

    Policy m_tree;
};

class hknpAllHitsCollector
{
public:
    virtual void addHit(hknpCollisionResult const& arHit);
    unsigned int m_unk08;
    unsigned int m_unk0C;
    __m128 m_earlyOutThreshold;
    hknpCollisionResult* m_pHits;
    int m_numHits;
    int m_maxHits;
    hknpCollisionResult m_hits[10];
};

namespace Workshop
{
    class hknpCheckShelterHitsCollector : public hknpAllHitsCollector
    {
    public:
        virtual void addHit(hknpCollisionResult const& arHit);
        virtual void reset();
        BSTScrapSet<unsigned int> VisitedKeys;
    };
}

extern const __m128 DAT_143828670;

void Workshop::hknpCheckShelterHitsCollector::reset()
{
    VisitedKeys.Clear();
    _mm_store_ps((float*)&m_earlyOutThreshold, DAT_143828670);
    m_numHits = 0;
}
}   // namespace f4m_1402546d0

// @f4 0x140254770
// hknpFlippedShapeCastQueryCollector::reset   hknpflippedshapecastquerycollector.inl:19
namespace f4m_140254780 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpFlippedShapeCastQueryCollector_reset(Object* apArg1)
{
    apArg1->m30->vf2();
}
}   // namespace f4m_140254780

// @f4 0x140254780
// Workshop::hknpWorkshopCastCollector::reset   workshop.cpp:9083
namespace f4m_140254790 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    char pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* m78; // +0x78
    uint8_t m80; // +0x80
    uint8_t pad81[0x1f];
    void* ma0; // +0xa0
};


extern __m128 DAT_143828670;

int Workshop_hknpWorkshopCastCollector_reset(Object* apArg1)
{
    apArg1->ma0 = 0;
    (&apArg1->m10)[0] = DAT_143828670;
    apArg1->m78 = 0;
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    (&apArg1->m30)[0] = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    apArg1->m4c = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    apArg1->m64 = 0xffff;
    (&apArg1->m6c)[0] = 0;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    return 0xffff;
}
}   // namespace f4m_140254790
