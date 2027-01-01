#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <float.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141811d40
// hkgpConvexHull::buildPlanar   hkgpconvexhull.cpp:171
namespace f4m_141811d50 {
struct hkStridedVertices {
    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull {
public:
    struct BuildConfig;
    int buildPlanar(const hkVector4f*, int, const hkVector4f&, const BuildConfig&);
    int buildPlanar(const hkStridedVertices&, const hkVector4f&, const BuildConfig&);
};

// src: PC_PDB_2019 0x141811d50
int hkgpConvexHull::buildPlanar(const hkStridedVertices& vertices, const hkVector4f& plane, const BuildConfig& config) {
    if (vertices.m_striding == sizeof(hkVector4f)) {
        return buildPlanar(reinterpret_cast<const hkVector4f*>(vertices.m_vertices), vertices.m_numVertices, plane, config);
    }

    const char* vertex = reinterpret_cast<const char*>(vertices.m_vertices);
    hkArray<hkVector4f> aligned;
    aligned.setSize(vertices.m_numVertices);
    for (int i = 0; i < vertices.m_numVertices; ++i) {
        aligned[i].load<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float*>(vertex));
        aligned[i].zeroComponent<3>();
        vertex += vertices.m_striding;
    }
    return buildPlanar(aligned.getSize() ? aligned.begin() : 0, aligned.getSize(), plane, config);
}
}   // namespace f4m_141811d50

// @f4 0x141811eb0
// hkgpConvexHull::buildFromPlanes   hkgpconvexhull.cpp:375
#pragma push_macro("g_vectorfConstants")
namespace f4m_141811ec0 {
#define g_vectorfConstants g_vectorfConstants_f


class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig;

    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config);
    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);

private:
    hkgpConvexHullImpl* m_impl;
};

// src: Havok symbol map
int hkgpConvexHull::buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config)
{
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(1.0e-5f);
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkArray<hkVector4f> vertices;
    vertices.reserve(3 * numPlanes);

    for (int i = 0; i < numPlanes; ++i)
    {
        const hkSimdFloat32 firstOffset = -planes[i].getComponent<3>();
        for (int j = i + 1; j < numPlanes; ++j)
        {
            const hkSimdFloat32 secondOffset = -planes[j].getComponent<3>();
            for (int k = j + 1; k < numPlanes; ++k)
            {
                const hkSimdFloat32 thirdOffset = -planes[k].getComponent<3>();
                hkVector4f offsets;
                offsets.set(firstOffset, secondOffset, thirdOffset, one);

                hkMatrix3f normals;
                normals.setCols(planes[i], planes[j], planes[k]);
                normals.transpose();
                if (normals.invert(FLT_EPSILON) != HK_SUCCESS)
                    continue;

                hkVector4f intersection;
                intersection.setMul3(normals, offsets);
                bool inside = true;
                // The defining planes need not be tested against their own intersection.
                int p = 0;
                for (; p < i && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < j && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < k && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < numPlanes && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                if (inside)
                    vertices.pushBack(intersection);
            }
        }
    }

    return vertices.getSize() > 3 ? build(vertices.begin(), vertices.getSize(), config) : -1;
}
}   // namespace f4m_141811ec0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141812ae0
// hkgpConvexHull::buildFromPlanes   hkgpconvexhull.cpp:426
namespace f4m_141812af0 {
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull
{
public:
    struct BuildConfig;

    int buildPlanar(const hkStridedVertices& vertices, const hkVector4f& plane, const BuildConfig& config);
    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const hkVector4f& plane, const BuildConfig& config);
};

extern const hkQuadFloat32 DAT_143828680; // Replicated float epsilon for plane tests.

// src: PC_PDB_2019 0x141812af0
int hkgpConvexHull::buildFromPlanes(const hkVector4f* planes, int numPlanes, const hkVector4f& plane,
                                   const BuildConfig& config)
{
    hkSimdFloat32 zero;
    zero.setZero();
    hkVector4f offsets;
    offsets.setZero();
    hkArray<hkVector4f> vertices;
    vertices.reserve(3 * numPlanes);

    for (int first = 0; first < numPlanes; ++first) {
        offsets.setComponent<0>(zero - planes[first].getComponent<3>());
        for (int second = first + 1; second < numPlanes; ++second) {
            offsets.setComponent<1>(zero - planes[second].getComponent<3>());
            hkMatrix3f normals;
            normals.setRows(planes[first], planes[second], plane);
            offsets.setComponent<2>(zero - plane.getComponent<3>());
            if (normals.invert(FLT_EPSILON) != HK_SUCCESS)
                continue;

            const hkSimdFloat32 tolerance = hkSimdFloat32::convert(DAT_143828680);
            hkVector4f intersection;
            intersection.setMul3(normals, offsets);
            bool inside = true;
            for (int test = 0; test < numPlanes; ++test) {
                if (test == first || test == second)
                    continue;
                if (planes[test].dot4xyz1(intersection).isGreater(tolerance)) {
                    inside = false;
                    break;
                }
            }
            if (inside)
                vertices.pushBack(intersection);
        }
    }

    int dimension;
    if (vertices.getSize() >= 3) {
        hkStridedVertices strided;
        strided.m_vertices = reinterpret_cast<const hkReal*>(vertices.begin());
        strided.m_numVertices = vertices.getSize();
        strided.m_striding = sizeof(hkVector4f);
        dimension = buildPlanar(strided, plane, config);
    } else {
        dimension = -1;
    }
    return dimension;
}
}   // namespace f4m_141812af0

// @f4 0x141819ba0
// hkgpConvexHull::getSupportingVertex   hkgpconvexhull.cpp:2197
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141819bb0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf;

struct hkGeometryProcessing {
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& verts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& out);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& arr, const hkVector4f& dir, hkVector4f& out);
};

struct VertexNode_141819bb0 {
    VertexNode_141819bb0* m_next;
    char pad[8];
    hkVector4f m_pos;
};

struct Inner_141819bb0 {
    char pad[0x30];
    VertexNode_141819bb0* m_head;
    int m_numVerts;
    char pad2[0x78 - 0x3c];
    hkArray<hkFourTransposedPointsf> m_transposed;
};

struct Obj_141819bb0 {
    char pad[0x10];
    Inner_141819bb0* m_inner;

    void hkgpConvexHull_getSupportingVertex(const hkVector4f& dir, hkVector4f& out);
};

void Obj_141819bb0::hkgpConvexHull_getSupportingVertex(const hkVector4f& dir, hkVector4f& out) {
    Inner_141819bb0* inner = m_inner;
    if (inner->m_transposed.isEmpty()) {
        hkArray<hkVector4f> verts;
        hkVector4f* dst = verts.expandBy(inner->m_numVerts);
        for (VertexNode_141819bb0* n = inner->m_head; n; n = n->m_next) {
            *dst++ = n->m_pos;
        }
        hkGeometryProcessing::buildTransposedArray(verts, inner->m_transposed);
    }
    hkGeometryProcessing::getSupportingVertex(inner->m_transposed, dir, out);
}
}   // namespace f4m_141819bb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14181a160
// hkgpConvexHull::getLocalInertia   hkgpconvexhull.cpp:2250
namespace f4m_14181a170 {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(unsigned int u);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

extern const char DAT_142dcb290[];
extern const char DAT_142dcb200[];

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkgpConvexHullImpl
{
public:
    char pad000[0x140];
    hkTransformf m_inertiaSpace;        // 0x140
    hkVector4f m_inertiaDiagonal;       // 0x180
    char pad190[0x1e8 - 0x190];
    unsigned int m_numVertices;         // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    int m_a;
    int m_b;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    void getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const;

    hkgpConvexHullImpl* m_data;     // 0x10
};

// src: PC_PDB_2019 0x14181a170
void hkgpConvexHull::getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const
{
    hkgpConvexHullImpl* impl = m_data;
    if (!impl->m_hasMassProperties)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No mass properties available (" << impl->m_numVertices << DAT_142dcb290;
        if (hkError::messageError(0x79f9d887, assertBuf, DAT_142dcb200, 0x16e))
            __debugbreak();
    }
    inertiaSpace = m_data->m_inertiaSpace;
    inertiaDiagonal.m_quad = m_data->m_inertiaDiagonal.m_quad;
}
}   // namespace f4m_14181a170

// @f4 0x14181a520
// hkgpConvexHull::getMajorPlanes   hkgpconvexhull.cpp:2314
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14181a530 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct PositionAsTransform {};
  template <class Transform>
  void buildBevelPlanes(float maxCosAngle,
                        hkArray<hkVector4f> &bevelPlanes) const;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
};
extern const char DAT_142dcb290[];
extern const char DAT_142dcb200[];
class hkgpConvexHull : public hkReferencedObject {
  hkgpConvexHullImpl *m_data;

public:
  void getLocalInertia(hkTransformf &, hkVector4f &) const;
  hkSimdFloat32 getWidth(const hkVector4f &) const;
  void getMajorPlanes(hkVector4f planes[]) const;
};
// src: PC_PDB_2019 0x14181a530
void hkgpConvexHull::getMajorPlanes(hkVector4f planes[]) const {
  const hkgpConvexHullImpl *impl = m_data;
  if (!impl->m_hasMassProperties) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "No mass properties available (" << impl->m_uid << DAT_142dcb290;
    if (hkError::messageError(0x79f9d887, text, DAT_142dcb200, 366))
      __debugbreak();
  }
  hkTransformf local;
  {
    hkVector4f inertia;
    getLocalInertia(local, inertia);
  }
  int indices[3] = {0, 1, 2};
  hkSimdFloat32 widths[3];
  widths[0] = getWidth(local.getColumn<0>());
  widths[1] = getWidth(local.getColumn<1>());
  widths[2] = getWidth(local.getColumn<2>());
  for (int i = 0; i < 2; ++i) {
    int j = i + 1;
    if (widths[i].isLess(widths[j])) {
      hkMath::swap(widths[i], widths[j]);
      hkMath::swap(indices[i], indices[j]);
      i = -1;
    }
  }
  for (int i = 0; i < 3; ++i) {
    planes[i] = local.getColumn(indices[i]);
    planes[i].normalizeIfNotZero<3>();
    planes[i].setPlaneConstant(local.getTranslation());
  }
}
}   // namespace f4m_14181a530
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14181aa60
// hkgpConvexHull::rayCast   hkgpconvexhull.cpp:2344
namespace f4m_14181aa70 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_intVectorConstants g_intVectorConstants_f
// src: reasoned (only the fields this function reads, at the offsets it uses)
class hkgpConvexHullImpl {
public:
  char meshAndPendingVertices[104];
  hkArray<hkVector4f> m_planes;
  char supportAndMassProperties[368];
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
};
class hkgpConvexHull : public hkReferencedObject {
  hkgpConvexHullImpl *m_data;

public:
  int getDimensions() const;
  hkBool rayCast(const hkVector4f &, const hkVector4f &, float &, int *) const;
};
// src: PC_PDB_2019 0x14181aa70
hkBool hkgpConvexHull::rayCast(const hkVector4f &origin,
                               const hkVector4f &direction,
                               float &minFractionInOut, int *planeOut) const {
  if (getDimensions() == 3) {
    const hkgpConvexHullImpl *impl = m_data;
    if (!impl->m_hasIndexing) {
      char buf[512];
      hkErrStream stream(buf, sizeof(buf));
      stream << "No index available (" << impl->m_uid
             << ") hkgpConvexHull::buildIndices need to be called before this operation.";
      if (hkError::messageError(0x79f9d886, buf,
                                "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/"
                                "GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h",
                                358))
        __debugbreak();
    }
    const hkIntVector one = hkIntVector::getConstant<HK_QUADINT_1>();
    hkSimdFloat32 enter = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    hkSimdFloat32 leave = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkIntVector planeIndex, index;
    index.setZero();
    planeIndex.splatImmediate32<-1>();
    const hkVector4f *planes = m_data->m_planes.begin();
    const int count = m_data->m_planes.getSize();
    for (int i = 0; i < count; ++i) {
      const hkVector4f &plane = planes[i];
      hkSimdFloat32 distance = plane.dot4xyz1(origin),
                    slope = plane.dot<3>(direction);
      if (!(slope * slope)
               .isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        return false;
      hkSimdFloat32 t;
      t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(-distance, slope);
      if (distance.isGreaterZero()) {
        if (slope.isGreaterEqualZero())
          return false;
        hkVector4fComparison closer = enter.less(t);
        planeIndex.setSelect(closer, index, planeIndex);
        enter.setSelect(closer, t, enter);
      } else if (t.isGreaterZero()) {
        leave.setSelect(t.less(leave), t, leave);
      }
      index.setAddS32(index, one);
    }
    hkVector4fComparison hit = enter.lessEqual(leave);
    hit.setAnd(hit, planeIndex.greaterEqualS32(hkIntVector::getConstant<HK_QUADINT_0>()));
    hit.setAnd(hit, enter.greaterZero());
    hit.setAnd(hit, enter.less(hkSimdFloat32(minFractionInOut)));
    if (hit.anyIsSet()) {
      if (planeOut)
        planeIndex.store<1>(reinterpret_cast<hkUint32 *>(planeOut));
      minFractionInOut = enter.getReal();
      return true;
    }
  }
  return false;
}
}   // namespace f4m_14181aa70

// @f4 0x14181b340
// hkgpConvexHull::generateGeometry   hkgpconvexhull.cpp:2515
namespace f4m_14181b350 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

struct hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE,
        INTERNAL
    };

    struct HullVertex
    {
        HullVertex* m_next;
        HullVertex* m_previous;
        hkVector4 m_source;
        int m_position[3];
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        HullVertex* m_vertices[3];
    };

    void generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const;

private:
    __forceinline hkVector4 getPosition(const HullVertex* vertex) const;

    hkgpConvexHullImpl* m_impl;
};

struct hkgpConvexHullImpl
{
    char m_beforeVertices[0x30];
    hkgpConvexHull::HullVertex* m_firstVertex;
    int m_numVertices;
    char m_beforeTriangles[0x0c];
    hkgpConvexHull::Triangle* m_firstTriangle;
    int m_numTriangles;
    char m_beforeDomain[0xbc];
    hkVector4 m_domainOrigin;
    hkVector4 m_domainScale;
    hkVector4 m_inverseDomainScale;
    char m_beforeDimension[0xa0];
    int m_dimension;
};

__forceinline hkVector4 hkgpConvexHull::getPosition(const HullVertex* vertex) const
{
    hkIntVector quantized;
    quantized.set(vertex->m_position[0], vertex->m_position[1], vertex->m_position[2], 0);
    hkVector4 position;
    quantized.convertS32ToF32(position);
    position.zeroComponent<3>();
    position.setAddMul(m_impl->m_domainOrigin, position, m_impl->m_inverseDomainScale);
    return position;
}

// src: PC_PDB_2019 0x14181b350
void hkgpConvexHull::generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const
{
    const bool useSource = inputs == SOURCE;
    switch (m_impl->m_dimension) {
    case 3: {
        const int firstVertex = geometry.m_vertices.getSize();
        hkPointerMap<const HullVertex*, int> vertexIndices;
        hkVector4* positions = geometry.m_vertices.expandBy(m_impl->m_numVertices);
        hkGeometry::Triangle* triangles = geometry.m_triangles.expandBy(m_impl->m_numTriangles);
        vertexIndices.reserve(m_impl->m_numVertices);

        for (const HullVertex* vertex = m_impl->m_firstVertex; vertex; vertex = vertex->m_next) {
            vertexIndices.insert(vertex, firstVertex + vertexIndices.getSize());
            if (useSource) {
                *positions++ = vertex->m_source;
            } else {
                *positions++ = getPosition(vertex);
            }
        }

        for (const Triangle* face = m_impl->m_firstTriangle; face; face = face->m_next) {
            triangles->m_a = vertexIndices.getWithDefault(face->m_vertices[0], -1);
            triangles->m_b = vertexIndices.getWithDefault(face->m_vertices[1], -1);
            triangles->m_c = vertexIndices.getWithDefault(face->m_vertices[2], -1);
            triangles->m_material = material;
            ++triangles;
        }
        break;
    }
    case 2: {
        const int firstVertex = geometry.m_vertices.getSize();
        hkArray<int> vertexIndices;
        const int sides = planarTwoSided ? 2 : 1;
        hkVector4* positions = geometry.m_vertices.expandBy(m_impl->m_numVertices);
        hkGeometry::Triangle* triangles = geometry.m_triangles.expandBy((m_impl->m_numVertices - 2) * sides);
        vertexIndices.reserve(m_impl->m_numVertices);

        for (const HullVertex* vertex = m_impl->m_firstVertex; vertex; vertex = vertex->m_next) {
            vertexIndices.pushBackUnchecked(firstVertex + vertexIndices.getSize());
            if (useSource) {
                *positions++ = vertex->m_source;
            } else {
                *positions++ = getPosition(vertex);
            }
        }

        const int triangleCount = vertexIndices.getSize() - 1;
        for (int i = 1; i < triangleCount; ++i) {
            triangles->m_a = vertexIndices[0];
            triangles->m_b = vertexIndices[i];
            triangles->m_c = vertexIndices[i + 1];
            triangles->m_material = material;
            ++triangles;

            if (planarTwoSided) {
                triangles->m_a = vertexIndices[0];
                triangles->m_b = vertexIndices[i + 1];
                triangles->m_c = vertexIndices[i];
                triangles->m_material = material;
                ++triangles;
            }
        }
        break;
    }
    }
}
}   // namespace f4m_14181b350

// @f4 0x14181ed30
// hkgpConvexHullImpl::buildMassProperties<hkgpConvexHullImpl::PositionAsTransform>   hkgpconvexhullinternals.h:1863
namespace f4m_14181ed40 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS

class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        hkBool m_allowLowerDimensions;
        hkReal m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_ensurePlaneEnclosing;
    };
};

template <typename E, typename V, typename T, typename A>
struct hkgpAbstractMesh
{
    // Partial mesh layout, with vertex and triangle lists in traversal order.
    void* m_vertexStorage;
    void* m_triangleStorage;
    V* m_lastVertex;
    V* m_vertices;
    int m_numVertices;
    T* m_lastTriangle;
    T* m_triangles;
    int m_numTriangles;
};

class hkFourTransposedPointsf;
class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x, m_y, m_z;
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
    };
    struct Edge;

    struct PositionAsTransform
    {
        static __forceinline hkVector4f get(const hkgpConvexHullImpl& hull, Vertex* const& v)
        {
            hkIntVector point;
            point.set(v->m_x, v->m_y, v->m_z, 0);
            hkVector4f world;
            point.convertS32ToF32(world);
            world.setXYZ_0(world);
            world.mul(hull.m_scaleInv);
            world.add(hull.m_origin);
            return world;
        }
    };

    template<class Position> const hkVector4f& getCentroid() const;
    template<class Position> hkResult buildMassProperties();

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

static_assert(sizeof(hkgpConvexHullImpl) == 496, "convex hull");
static_assert(offsetof(hkgpConvexHullImpl, m_localTransform) == 320, "local transform");

// hkMatrix3f::sub and hkError::messageAssert have no bindings in this unit.
void hkMatrix3f_sub(hkMatrix3f*, const hkMatrix3f&);
int hkError_messageWarning(int id, const char* text, const char* file, int line);
extern const char DAT_142dcb200[];

static __forceinline hkVector4f getPlane(hkVector4f c, hkVector4f b, hkVector4f a)
{
    hkVector4f plane;
    b.sub(a);
    c.sub(a);
    plane.setCross(b, c);
    plane.normalizeIfNotZero<3>();
    plane.setW(-plane.dot<3>(a));
    return plane;
}

static __forceinline void getDiagonal(const hkMatrix3f& inertiaM, hkVector4f& result)
{
    result = inertiaM.getColumn<0>();
    result.setSelect<hkVector4ComparisonMask::MASK_Y>(inertiaM.getColumn<1>(), result);

    // Keep the partial column while replacing Z, in the same order as the SIMD blend.
    hkVector4fComparison cmZ;
    cmZ.set<hkVector4ComparisonMask::MASK_Z>();
    result.m_quad = _mm_or_ps(_mm_andnot_ps(cmZ.m_mask, result.m_quad),
                              _mm_and_ps(cmZ.m_mask, inertiaM.getColumn<2>().m_quad));
}

template<int I>
static __forceinline void accumulateMoment(const hkVector4f& x, const hkVector4f& y, const hkVector4f& z,
    const hkSimdFloat32& det, hkVector4f& diagonal, hkVector4f& products)
{
    hkVector4f next;
    next.setPermutation<hkVectorPermutation::YZXW>(x);
    next.add(x);
    diagonal.setComponent<I>(diagonal.getComponent<I>() + det * x.dot<3>(next));
    products.setComponent<I>(products.getComponent<I>() + det * (y.dot<3>(z) + y.horizontalAdd<3>() * z.horizontalAdd<3>()));
}

static __forceinline void setTensor(hkMatrix3f& tensor, const hkVector4f& diagonal, const hkVector4f& products)
{
    hkVector4f d, alt;
    hkVector4f& col0 = tensor.getColumn<0>();
    hkVector4f& col1 = tensor.getColumn<1>();
    hkVector4f& col2 = tensor.getColumn<2>();
    d.setPermutation<hkVectorPermutation::ZZYY>(diagonal);
    alt.setPermutation<hkVectorPermutation::YXXY>(diagonal);
    d.add(alt);
    d.setXYZ_0(d);

    hkVector4f perm0, perm1, perm2;
    perm0.setPermutation<hkVectorPermutation::ZZYY>(products);
    perm1.setPermutation<hkVectorPermutation::ZWXY>(products);
    perm2.setPermutation<hkVectorPermutation::YXZW>(products);
    col0.setSelect<hkVector4ComparisonMask::MASK_XW>(d, perm0);
    col1.setSelect<hkVector4ComparisonMask::MASK_YW>(d, perm1);
    col2.setSelect<hkVector4ComparisonMask::MASK_ZW>(d, perm2);
}

static __forceinline void shiftTensor(hkMatrix3f& tensor, const hkVector4f& offset)
{
    const hkSimdFloat32 mass = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkMatrix3f offsetSkew, originSkew, offsetSquared, originSquared;
    offsetSkew.setCrossSkewSymmetric(offset);
    originSkew.setCrossSkewSymmetric(hkVector4f::getConstant<HK_QUADREAL_0>());
    offsetSquared.setMul(offsetSkew, offsetSkew);
    originSquared.setMul(originSkew, originSkew);
    originSquared.transpose();
    // Translate the unit-mass tensor from the origin to the center of mass.
    hkMatrix3f_sub(&offsetSquared, originSquared);
    tensor.addMul(mass, offsetSquared);
}

// src: PC_PDB_2019 0x14181ed40
template<>
hkResult hkgpConvexHullImpl::buildMassProperties<hkgpConvexHullImpl::PositionAsTransform>()
{
    if (!m_hasMassProperties)
    {
        m_degeneratedMassProperties = false;
        if (m_dimensions == 3)
        {
            hkVector4f center = getCentroid<PositionAsTransform>();
            hkSimdFloat32 volume, surface;
            hkVector4f com, diagonal, products;
            volume.setZero();
            surface.setZero();
            com.setZero();
            diagonal.setZero();
            products.setZero();

            for (const Triangle* t = m_mesh.m_triangles; t; t = t->m_next)
            {
                // Keep the three translated corners together for the in-place transpose.
                hkVector4f xyz[3];
                xyz[0] = PositionAsTransform::get(*this, t->m_vertices[0]);
                xyz[1] = PositionAsTransform::get(*this, t->m_vertices[1]);
                xyz[2] = PositionAsTransform::get(*this, t->m_vertices[2]);
                xyz[0].sub(center);
                xyz[1].sub(center);
                xyz[2].sub(center);
                hkVector4f normal;
                normal.setCross(xyz[1], xyz[2]);
                const hkSimdFloat32 det = xyz[0].dot<3>(normal);
                volume.add(det);
                hkVector4f sum;
                sum.setAdd(xyz[0], xyz[1]);
                sum.add(xyz[2]);
                com.addMul(det, sum);
                hkVector4f edge;
                edge.setSub(xyz[1], xyz[2]);
                hkVector4f cross;
                cross.setCross(xyz[0], edge);
                cross.add(normal);
                surface.add(cross.length<3>());

                // Each row now holds one coordinate across all three corners.
                const __m128 lo = _mm_shuffle_ps(xyz[0].m_quad, xyz[1].m_quad, 0x44);
                const __m128 hi = _mm_shuffle_ps(xyz[0].m_quad, xyz[1].m_quad, 0xee);
                const __m128 clo = _mm_shuffle_ps(xyz[2].m_quad, xyz[2].m_quad, 0x44);
                const __m128 chi = _mm_shuffle_ps(xyz[2].m_quad, xyz[2].m_quad, 0xee);
                xyz[0].m_quad = _mm_shuffle_ps(lo, clo, 0x88);
                xyz[1].m_quad = _mm_shuffle_ps(lo, clo, 0xdd);
                xyz[2].m_quad = _mm_shuffle_ps(hi, chi, 0x88);

                accumulateMoment<0>(xyz[0], xyz[1], xyz[2], det, diagonal, products);
                accumulateMoment<1>(xyz[1], xyz[2], xyz[0], det, diagonal, products);
                {
                    // Integrate the final row while the X and Y rows are still available
                    // for the XY product. Each lane of weighted is one corner's z_i (z_i + z_next).
                    hkVector4f next;
                    next.setPermutation<hkVectorPermutation::YZXW>(xyz[2]);
                    next.add(xyz[2]);
                    hkVector4f weighted;
                    weighted.setMul(xyz[2], next);

                    // Start at the middle corner and add the two endpoints in order.
                    // The broadcasts make the sum a valid replicated hkSimdFloat32.
                    hkVector4f endpoints[2];
                    endpoints[0].setBroadcast<0>(weighted);
                    hkVector4f middle;
                    middle.setBroadcast<1>(weighted);
                    endpoints[1].setBroadcast<2>(weighted);
                    hkVector4f sumZ = middle;
                    sumZ.add(endpoints[0]);
                    sumZ.add(endpoints[1]);
                    const hkSimdFloat32 total = hkSimdFloat32::convert(sumZ.m_quad);
                    diagonal.setComponent<2>(diagonal.getComponent<2>() + det * total);
                    products.setComponent<2>(products.getComponent<2>() + det *
                        (xyz[0].dot<3>(xyz[1]) + xyz[0].horizontalAdd<3>() * xyz[1].horizontalAdd<3>()));
                }
            }

            hkSimdFloat32 inverse;
            inverse.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(volume);
            com.mul(inverse * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>());
            center.add(com);
            m_localTransform.setTranslation(center);

            if (m_config.m_ensurePlaneEnclosing)
            {
                hkSimdFloat32 distance;
                distance.setZero();
                for (const Triangle* t = m_mesh.m_triangles; t; t = t->m_next)
                {
                    hkVector4f c = PositionAsTransform::get(*this, t->m_vertices[2]);
                    hkVector4f b = PositionAsTransform::get(*this, t->m_vertices[1]);
                    hkVector4f a = PositionAsTransform::get(*this, t->m_vertices[0]);
                    hkVector4f plane = getPlane(c, b, a);
                    distance.setMax(distance, plane.dot<3>(center) + plane.getComponent<3>());
                }
                if (distance.isGreaterZero())
                    m_degeneratedMassProperties = true;

                if (m_hasIndexing)
                {
                    distance.setZero();
                    for (int i = 0; i < m_planes.getSize(); ++i)
                    {
                        const hkVector4f plane = m_planes[i];
                        distance.setMax(distance, center.dot<3>(plane) + plane.getComponent<3>());
                    }
                }
                if (distance.isGreaterZero())
                    m_degeneratedMassProperties = true;
            }

            m_surface.setMul(surface, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            m_volume.setMul(volume, hkSimdFloat32::getConstant<HK_QUADREAL_INV_6>());
            hkVector4f absolute;
            absolute.setAbs(diagonal);
            if (m_volume.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                diagonal.mul(hkSimdFloat32::fromFloat(0.1f) * inverse);
                products.mul(hkSimdFloat32::fromFloat(-0.05f) * inverse);
                hkMatrix3f inertiaM;
                setTensor(inertiaM, diagonal, products);
                shiftTensor(inertiaM, com);

                hkRotationf eigenVectors;
                hkVector4f eigenValues;
                if (inertiaM.diagonalizeSymmetric(eigenVectors, eigenValues, 128) == HK_FAILURE)
                {
                    m_degeneratedMassProperties = true;
                    eigenVectors.setIdentity();
                    eigenValues.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Failed to diagonalize inertia matrix (" << m_uid << ")";
                    hkError_messageWarning(0x45465, assertBuf, DAT_142dcb200, 1989);
                }
                eigenVectors.transpose();
                eigenVectors.renormalize();
                m_inertiaMatrix = inertiaM;
                inertiaM.changeBasis(eigenVectors);
                getDiagonal(inertiaM, m_inertia);
                eigenVectors.transpose();
                m_localTransform.setRotation(eigenVectors);
                if (!absolute.horizontalMin<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                    m_degeneratedMassProperties = true;
            }
            else
            {
                m_localTransform.getRotation().setIdentity();
                m_volume.setZero();
                m_degeneratedMassProperties = true;
                m_inertiaMatrix.setZero();
                m_inertia.setZero();
            }
            m_hasMassProperties = true;
        }
        else if (m_dimensions == 2)
        {
            hkVector4f com;
            hkSimdFloat32 surface;
            com.setZero();
            surface.setZero();
            hkArray<hkVector4f> vertices;
            hkVector4f* out = vertices.expandBy(m_mesh.m_numVertices);
            for (Vertex* v = m_mesh.m_vertices; v; v = v->m_next)
                *out++ = PositionAsTransform::get(*this, v);

            for (int i = 1; i < vertices.getSize() - 1; ++i)
            {
                hkVector4f side[3];
                hkVector4f cross;
                hkSimdFloat32 area, scale;
                side[0].setSub(vertices[i], vertices[0]);
                side[1].setSub(vertices[i + 1], vertices[0]);
                cross.setCross(side[0], side[1]);
                area.setAbs(cross.dot<3>(m_projectionPlane));
                side[2].setAdd(side[1], side[0]);
                surface.add(area);
                scale.setMul(area, hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
                side[2].mul(scale);
                com.add(side[2]);
            }
            m_hasMassProperties = true;
            m_surface.setMul(surface, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            m_inertiaMatrix.getColumn<0>().setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            m_inertia = hkVector4f::getConstant<HK_QUADREAL_1000>();
            hkSimdFloat32 inverse;
            inverse.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(surface);
            m_localTransform.getTranslation().setAddMul(vertices[0], com, inverse);
        }
        else
        {
            m_hasMassProperties = true;
            m_surface.setZero();
            m_volume.setZero();
            m_inertiaMatrix.setIdentity();
            m_inertia.setZero();
            m_localTransform.setIdentity();
        }
    }
    return m_hasMassProperties ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace f4m_14181ed40

// @f4 0x141824230
// hkgpConvexHullImpl::hkgpConvexHullImpl   hkgpconvexhullinternals.h:233
namespace f4m_141824240 {
// Havok's global counter of convex hull ids.
extern volatile long hkgpConvexHullImpl_g_uidGenerator;

// src: Havok (hkReferencedObject, reduced)
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject() {}

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: Havok (hkArray)
template <class T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

struct hkContainerHeapAllocator;

// src: Havok (hkgpAbstractMesh item list: used and free chains plus the used count)
template <class T>
struct hkgpAbstractMeshList
{
    hkgpAbstractMeshList() : m_used(0), m_free(0), m_numUsed(0) {}

    T* m_used;       // 00
    T* m_free;       // 08
    int m_numUsed;   // 10
};

// src: symbol map (??_7?$hkgpAbstractMesh@UEdge@hkgpConvexHullImpl@@UVertex@2@UTriangle@2@UhkContainerHeapAllocator@@@@6B@)
template <class EDGE, class VERTEX, class TRIANGLE, class ALLOCATOR>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    hkgpAbstractMesh() {}
    virtual ~hkgpAbstractMesh() {}

    hkgpAbstractMeshList<VERTEX> m_vertices;     // 10
    hkgpAbstractMeshList<TRIANGLE> m_triangles;  // 28
    hkArray<void*> m_vertexPages;                // 40
    hkArray<void*> m_trianglePages;              // 50
    hkArray<void*> m_freeEdges;                  // 60
};

class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        BuildConfig();

        char m_data[0x10];
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Vertex;
    struct Triangle;

    hkgpConvexHullImpl();
    void reset(bool keepConfig);

    hkgpConvexHull::BuildConfig m_config;                                              // 000
    void* m_hull;                                                                      // 010
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;         // 018
    char unk88[0x1e8 - 0x88];
    int m_uid;                                                                         // 1e8
};

// src: symbol map (hkgpConvexHullImpl, ctor reasoned from its callees BuildConfig::BuildConfig and reset)
hkgpConvexHullImpl::hkgpConvexHullImpl()
{
    m_uid = _InterlockedExchangeAdd(&hkgpConvexHullImpl_g_uidGenerator, 1);
    reset(false);
}
}   // namespace f4m_141824240

// @f4 0x141827af0
// hkgpConvexHullImpl::clipLine   hkgpconvexhullinternals.h:952
#pragma push_macro("g_vectorfConstants")
namespace f4m_141827b00 {
#define g_vectorfConstants g_vectorfConstants_f


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  bool clipLine(const hkVector4f &, const hkVector4f &, float &, float &,
                float) const;
};
extern const char DAT_142dcb200[];
// src: PC_PDB_2019 0x141827b00
bool hkgpConvexHullImpl::clipLine(const hkVector4f &aIn, const hkVector4f &bIn,
                                  float &t0, float &t1, float epsilon) const {
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream message(text, sizeof(text));
    message << "No index available (" << m_uid
            << ") hkgpConvexHull::buildIndices need to be called before this "
               "operation.";
    if (hkError::messageError(0x79f9d886, text, DAT_142dcb200, 358))
      __debugbreak();
  }

  hkVector4f start = aIn;
  hkVector4f delta;
  delta.setSub(bIn, start);
  hkVector4f enter, leave, eps, negativeEps;
  enter.setZero();
  leave = hkVector4f::getConstant<HK_QUADREAL_1>();
  eps.setAll(hkSimdFloat32::fromFloat(epsilon));
  hkVector4f zero;
  zero.setZero();
  negativeEps.setSub(zero, eps);
  const int n = m_planes.getSize();
  for (int i = 0; i < n; i += 4) {
    hkVector4f x = m_planes[i], y = m_planes[(i + 1) % n],
               z = m_planes[(i + 2) % n], w = m_planes[(i + 3) % n];
    _MM_TRANSPOSE4_PS(x.m_quad, y.m_quad, z.m_quad, w.m_quad);
    hkVector4f num, den, t;
    num.setAddMul(w, x, start.getComponent<0>());
    num.addMul(y, start.getComponent<1>());
    num.addMul(z, start.getComponent<2>());
    num.setNeg<4>(num);
    den.setMul(x, delta.getComponent<0>());
    den.addMul(y, delta.getComponent<1>());
    den.addMul(z, delta.getComponent<2>());
    hkVector4fComparison in = den.less(negativeEps), out = eps.less(den);
    t.setDiv<HK_ACC_FULL, HK_DIV_SET_MAX>(num, den);

    in.setAnd(in, enter.less(t));
    out.setAnd(out, t.less(leave));
    enter.setSelect(in, t, enter);
    leave.setSelect(out, t, leave);
  }
  hkSimdFloat32 low = enter.horizontalMax<4>(), high = leave.horizontalMin<4>();
  t0 = low.getReal();
  t1 = high.getReal();
  return low.isLess(high) != 0;
}
}   // namespace f4m_141827b00
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14182a7a0
// hkgpConvexHullImpl::getEdgeLengths   hkgpconvexhullinternals.h:1757
namespace f4m_14182a7b0 {
class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  hkSimdFloat32 getEdgeLengths() const;
};
// src: PC_PDB_2019 0x14182a7b0
hkSimdFloat32 hkgpConvexHullImpl::getEdgeLengths() const {
  hkSimdFloat32 length;
  length.setZero();
  switch (m_dimensions) {
  case 1: {
    const HullVertex *v = m_mesh.vertices.first;
    hkVector4f delta;
    delta.setSub(v->m_source, v->m_next->m_source);
    length = delta.length<3>();
    break;
  }
  case 2: {
    hkArray<hkVector4f> vertices;
    hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
    for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
      *out++ = v->m_source;
    for (int j = vertices.getSize() - 1, i = 0; i < vertices.getSize();
         j = i++) {
      const hkVector4f &current = vertices[i];
      hkVector4f delta;
      delta.setSub(vertices[j], current);
      length.add(delta.length<3>());
    }
    break;
  }
  case 3:
    for (const HullTriangle *tri = m_mesh.triangles.first; tri;
         tri = tri->m_next) {
      for (int i = 0; i < 3; ++i) {
        const hkUlong &link = tri->m_links[i];
        const HullVertex *start = tri->m_vertices[i];
        // The two-bit fields of 9 give the next vertex in cyclic order.
        const HullVertex *end = tri->m_vertices[(hkLong(9) >> ((i & 255) * 2)) & 3];

        bool reverse = false;
        for (int axis = 0; axis < 3; ++axis) {
          if (start->m_x[axis] < end->m_x[axis])
            break;
          if (start->m_x[axis] > end->m_x[axis]) {
            reverse = true;
            break;
          }
        }
        // Count a shared edge once and omit edges internal to a plane.
        if (reverse && (link & ~hkUlong(3)))
          continue;
        if (tri->m_plane.m_index != -1 &&
            tri->m_plane.m_index ==
                reinterpret_cast<const HullTriangle *>(link & ~hkUlong(3))
                    ->m_plane.m_index)
          continue;

        length.add(start->m_source.distanceTo(end->m_source));
      }
    }
  }
  return length;
}
}   // namespace f4m_14182a7b0

// @f4 0x14182ab60
// hkgpConvexHullImpl::getOrientedBoundingBox   hkgpconvexhullinternals.h:2453
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14182ab70 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
  hkSimdFloat32 getOrientedRectangle(const hkVector4f &, hkVector4f &,
                                     hkTransformf &) const;
  hkSimdFloat32 getSpan(const hkVector4f &axis, hkSimdFloat32 &minBound,
                        hkSimdFloat32 &maxBound) const;
};

extern const char DAT_142dcb1b0[], DAT_142dcb200[];
// src: PC_PDB_2019 0x14182ab70
void hkgpConvexHullImpl::getOrientedBoundingBox(
    hkVector4f &halfExtents, hkTransformf &worldTransform) const {
  if (m_dimensions < 3) {
    getOrientedRectangle(m_projectionPlane, halfExtents, worldTransform);
    return;
  }
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "No index available (" << m_uid << DAT_142dcb1b0;
    if (hkError::messageError(0x79f9d886, text, DAT_142dcb200, 358))
      __debugbreak();
  }
  hkSimdFloat32 bestDepth = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  hkSimdFloat32 bestVolume = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  for (int i = 0; i < m_planes.getSize(); ++i) {
    hkSimdFloat32 dBounds[2];
    const hkSimdFloat32 depth = getSpan(m_planes[i], dBounds[0], dBounds[1]);
    if (depth < bestDepth) {
      const hkSimdFloat32 newDepth = depth;
      hkVector4f extents;
      hkTransformf xform;
      hkSimdFloat32 area = getOrientedRectangle(m_planes[i], extents, xform);
      hkSimdFloat32 volume = area * (dBounds[1] - dBounds[0]);
      if (volume < bestVolume) {
        bestVolume = volume;
        bestDepth = newDepth;
        halfExtents = extents;
        halfExtents.setComponent<2>(newDepth);
        worldTransform = xform;
      }
    }
  }
  hkSimdFloat32 halfDepth = halfExtents.getComponent<2>() *
                            hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
  halfExtents.setComponent<2>(halfDepth);
  worldTransform.getTranslation().addMul(
      -halfDepth, worldTransform.getRotation().getColumn<2>());
}
}   // namespace f4m_14182ab70
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182ada0
// hkgpConvexHullImpl::getOrientedRectangle   hkgpconvexhullinternals.h:2491
namespace f4m_14182adb0 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// Partial types for the hull and its intrusive mesh.
extern const char DAT_142dcb1b0[];
extern const char DAT_142dcb200[];

template<class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    template<class Item> struct List
    {
        void* m_allocator;
        Item* m_used;
        int m_numUsed;
        unsigned m_uid;
    };
    List<V> m_vertices;
    List<T> m_triangles;

    struct EdgeIterator
    {
        E m_edge;
        void next();
        operator const void*() const { return m_edge.m_triangle ? this : 0; }
        const E* operator->() const { return &m_edge; }
        // src: Havok 2014.1.0 SDK Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:191
        __forceinline EdgeIterator& operator++() { if (m_edge.isValid()) next(); return *this; }
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
        // Lexicographic order on the integer coordinates (hkgpConvexHullInternals.h; equal counts as ordered, per the listing).
        static __forceinline bool isOrdered(const Vertex* a, const Vertex* b)
        {
            for (int i = 0; i < 3; ++i)
            {
                if (a->m_x[i] < b->m_x[i]) return true;
                if (a->m_x[i] > b->m_x[i]) return false;
            }
            return true;
        }
    };
    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        // src: Havok 2013.2 SDK Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:106-109
        __forceinline Vertex*& vertex(int i) { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    // src: Havok 2013.2 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid),
    //      :66-177 (Edge ctors, next, link, index, start/end, isValid, isMaster, isNaked); layout PC_PDB_2019.
    struct Edge
    {
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong uid) { m_index = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); m_triangle = *(Triangle**)&uid; }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Triangle* triangle() const { return m_triangle; }
        __forceinline int index() const { return (int)m_index; }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline Vertex*& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        __forceinline bool isValid() const { return triangle() != 0; }
        __forceinline bool isMaster() const { return Vertex::isOrdered(start(), end()) || isNaked(); }
        __forceinline bool isNaked() const { return !link().isValid(); }
        // src: PC_PDB_2019 0x14182adb0, linked triangle from the packed edge UID
        Triangle* opposite() const
        {
            return reinterpret_cast<Triangle*>(m_triangle->m_links[static_cast<int>(m_index)] & ~hkUlong(3));
        }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> Mesh;
    hkSimdFloat32 getSpan(const hkVector4f&, hkSimdFloat32&, hkSimdFloat32&) const;
    hkSimdFloat32 getOrientedRectangle(const hkVector4f& projectionPlane, hkVector4f& halfExtents,
                                       hkTransformf& worldTransform) const;

    hkUint8 m_config[16];
    class hkgpConvexHull* m_hull;
    Mesh m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkUint8 m_unused78[360];
    int m_dimensions;
    int m_pid;
    unsigned m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};
static_assert(sizeof(hkgpConvexHullImpl::Mesh) == 64 && sizeof(hkgpConvexHullImpl::Mesh::EdgeIterator) == 16, "Mesh");
static_assert(sizeof(hkgpConvexHullImpl::Triangle) == 104 && sizeof(hkgpConvexHullImpl::Vertex) == 64, "Geometry");
static_assert(sizeof(hkgpConvexHullImpl) == 496, "Hull");

// src: Havok 2013.2 SDK Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.inl:99-113
// @f4-second-body 0x14182c3f0
template<class E, class V, class T, class A>
void hkgpAbstractMesh<E, V, T, A>::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = E(m_edge.triangle()->m_next, 0);
            if (m_edge.isValid() && m_edge.isMaster()) break;
        }
        else break;
    }
}

// src: PC_PDB_2019 0x14182adb0
hkSimdFloat32 hkgpConvexHullImpl::getOrientedRectangle(const hkVector4f& projectionPlane,
                                                      hkVector4f& halfExtents,
                                                      hkTransformf& worldTransform) const
{
    if (!m_hasIndexing)
    {
        char buffer[512];
        hkErrStream stream(buffer, sizeof(buffer));
        stream << "No index available (" << m_uid << DAT_142dcb1b0;
        if (hkError::messageError(0x79f9d886, buffer, DAT_142dcb200, 358)) __debugbreak();
    }

    const hkVector4f& proj = projectionPlane;
    const hkSimdFloat32 maxValue = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkVector4f axes[2];
    axes[0].setZero();
    axes[1].setZero();
    hkSimdFloat32 centers[2];
    centers[0] = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    centers[1] = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 widths[2];
    widths[0] = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    widths[1] = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 area = maxValue;
    const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    if (m_dimensions == 3)
    {
        // src: Havok 2014.1.0 SDK Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:187,258
        // src: PC_PDB_2019 0x14182adb0
        // Q14: Spell out the first edge and iterator setup in the order shown by the inlined constructor.
        Mesh::EdgeIterator edge;
        Edge start(m_mesh.m_triangles.m_used, 0);
        edge.m_edge = start;
        if (edge.m_edge.isValid())
        {
            if (!Vertex::isOrdered(edge->start(), edge->end()) && edge.m_edge.opposite()) edge.next();
        }
        for (; edge; ++edge)
        {
            if (edge->triangle()->m_plane.m_index == edge->opposite()->m_plane.m_index) continue;
            const hkVector4f& a = m_planes[edge->triangle()->m_plane.m_index];
            const hkVector4f& b = m_planes[edge->opposite()->m_plane.m_index];
            if ((proj.dot<3>(a) * proj.dot<3>(b)).isGreaterZero()) continue;

            hkVector4f edgePlane, edgeAxis;
            edgePlane.setCross(a, b);
            edgePlane.setCross(proj, edgePlane);
            if (!edgePlane.normalizeIfNotZero<3>()) continue;
            edgeAxis.setCross(edgePlane, proj);
            if (!edgeAxis.normalizeIfNotZero<3>()) continue;
            hkSimdFloat32 wBounds[2], hBounds[2];
            const hkSimdFloat32 w = getSpan(edgePlane, wBounds[0], wBounds[1]);
            const hkSimdFloat32 h = getSpan(edgeAxis, hBounds[0], hBounds[1]);
            const hkSimdFloat32 candidate = w * h;
            const hkVector4fComparison better = candidate.less(area);
            area.setSelect(better, candidate, area);
            axes[0].setSelect(better, edgePlane, axes[0]);
            axes[1].setSelect(better, edgeAxis, axes[1]);
            widths[0].setSelect(better, w, widths[0]);
            widths[1].setSelect(better, h, widths[1]);
            centers[0].setSelect(better, (wBounds[0] + wBounds[1]) * half, centers[0]);
            centers[1].setSelect(better, (hBounds[0] + hBounds[1]) * half, centers[1]);
        }
    }
    else if (m_dimensions == 2)
    {
        for (int i = 0; i < m_planes.getSize(); ++i)
        {
            hkVector4f edgePlane = m_planes[i], edgeAxis;
            edgeAxis.setCross(proj, edgePlane);
            if (!edgeAxis.normalizeIfNotZero<3>()) continue;
            hkSimdFloat32 wBounds[2], hBounds[2];
            const hkSimdFloat32 w = getSpan(edgePlane, wBounds[0], wBounds[1]);
            const hkSimdFloat32 h = getSpan(edgeAxis, hBounds[0], hBounds[1]);
            const hkVector4fComparison better = (w * h).less(area);
            area.setSelect(better, w * h, area);
            axes[0].setSelect(better, edgePlane, axes[0]);
            axes[1].setSelect(better, edgeAxis, axes[1]);
            widths[0].setSelect(better, w, widths[0]);
            widths[1].setSelect(better, h, widths[1]);
            centers[0].setSelect(better, (wBounds[0] + wBounds[1]) * half, centers[0]);
            centers[1].setSelect(better, (hBounds[0] + hBounds[1]) * half, centers[1]);
        }
    }
    worldTransform.getTranslation().setMul(axes[0], centers[0]);
    worldTransform.getTranslation().addMul(axes[1], centers[1]);
    worldTransform.getTranslation().subMul(proj, proj.getComponent<3>());
    worldTransform.getRotation().setCols(axes[0], axes[1], proj);
    halfExtents.set(widths[0], widths[1], hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    halfExtents.mul(half);
    return area;
}
}   // namespace f4m_14182adb0

// @f4 0x14182b5a0
// hkgpConvexHullImpl::getSpan   hkgpconvexhullinternals.h:2441
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14182b5b0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;
class hkGeometryProcessing {
public:
  static void buildTransposedArray(const hkArray<hkVector4f>&, hkArray<hkFourTransposedPointsf>&);
  static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>&, const hkVector4f&, hkVector4f&);
};

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  hkSimdFloat32 getSpan(const hkVector4f& axis, hkSimdFloat32& minBound, hkSimdFloat32& maxBound) const;
};

// src: PC_PDB_2019 0x14182b5b0
hkSimdFloat32 hkgpConvexHullImpl::getSpan(const hkVector4f& axis, hkSimdFloat32& minBound, hkSimdFloat32& maxBound) const {
  hkVector4f negAxis, maxSv, minSv;
  negAxis.setNeg<4>(axis);
    if (!m_supportCache.getSize()) {
      hkArray<hkVector4f> vertices;
      hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
      for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
        *out++ = v->m_source;
      hkGeometryProcessing::buildTransposedArray(vertices, m_supportCache);
    }
  hkGeometryProcessing::getSupportingVertex(m_supportCache, axis, maxSv);
    if (!m_supportCache.getSize()) {
      hkArray<hkVector4f> vertices;
      hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
      for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
        *out++ = v->m_source;
      hkGeometryProcessing::buildTransposedArray(vertices, m_supportCache);
    }
  hkGeometryProcessing::getSupportingVertex(m_supportCache, negAxis, minSv);
  maxBound = axis.dot<3>(maxSv);
  minBound = axis.dot<3>(minSv);
  return maxBound - minBound;
}
}   // namespace f4m_14182b5b0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182b7f0
// hkgpConvexHullImpl::getSupportingVertex   hkgpconvexhullinternals.h:807
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182b800 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf;

struct hkGeometryProcessing {
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& verts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& out);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& arr, const hkVector4f& dir, hkVector4f& out);
};

struct VertexNode_14182b800 {
    VertexNode_14182b800* m_next;
    char pad[8];
    hkVector4f m_pos;
};

struct Obj_14182b800 {
    char pad[0x30];
    VertexNode_14182b800* m_head;
    int m_numVerts;
    char pad2[0x78 - 0x3c];
    hkArray<hkFourTransposedPointsf> m_transposed;

    void hkgpConvexHullImpl_getSupportingVertex(const hkVector4f& dir, hkVector4f& out);
};

void Obj_14182b800::hkgpConvexHullImpl_getSupportingVertex(const hkVector4f& dir, hkVector4f& out) {
    if (m_transposed.isEmpty()) {
        hkArray<hkVector4f> verts;
        hkVector4f* dst = verts.expandBy(m_numVerts);
        for (VertexNode_14182b800* n = m_head; n; n = n->m_next) {
            *dst++ = n->m_pos;
        }
        hkGeometryProcessing::buildTransposedArray(verts, m_transposed);
    }
    hkGeometryProcessing::getSupportingVertex(m_transposed, dir, out);
}
}   // namespace f4m_14182b800
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182bb20
// hkgpConvexHullImpl::isPointInside   hkgpconvexhullinternals.h:927
namespace f4m_14182bb30 {
class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
    float m_scratch;
    int m_refs;
    int m_index;
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      hkInt64 side(const HullVertex &x) const {
        return (hkInt64)m_c[0] * x.m_x[0] + (hkInt64)m_c[1] * x.m_x[1] +
               (hkInt64)m_c[2] * x.m_x[2] + m_d;
      }
      int m_index;
    } m_plane;
    int m_pid, m_index;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  bool isPointInside(const hkVector4f &point, bool usePlanes,
                     float epsilon) const;
};

extern const hkVector4f DAT_142dcb4b0;
extern const char DAT_142dcb1b0[], DAT_142dcb200[];

// src: PC_PDB_2019 0x14182bb30
bool hkgpConvexHullImpl::isPointInside(const hkVector4f &point, bool usePlanes,
                                       float epsilon) const {
  if (!usePlanes) {
    HullVertex x;
    hkVector4f local;
    local.setSub(point, m_origin);
    local.mul(m_scale);
    hkVector4f lower;
    lower.setAll(-8192.0f);
    const bool outside =
        ((local.less(lower).getMask() |
          _mm_movemask_ps(_mm_cmplt_ps(DAT_142dcb4b0.m_quad, local.m_quad))) &
         hkVector4ComparisonMask::MASK_XYZ) != 0;
    hkVector4f clipped;
    clipped.setClamped(local, lower, DAT_142dcb4b0);
    const hkVector4f &half = hkVector4f::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f below, above, rounded;
    below.setSub(clipped, half);
    above.setAdd(clipped, half);
    rounded.setSelect(clipped.lessZero(), below, above);
    hkIntVector xi;
    xi.setConvertF32toS32(rounded);
    xi.store<3>(x.m_x);
    if (outside)
      return false;
    for (const Triangle *t = m_mesh.triangles.first; t; t = t->m_next) {
      if (t->m_plane.side(x) > 0)
        return false;
    }
  } else {
    if (!m_hasIndexing) {
      char message[512];
      hkErrStream out(message, sizeof(message));
      out << "No index available (" << m_uid << DAT_142dcb1b0;
      if (hkError::messageError(0x79f9d886, message, DAT_142dcb200, 358))
        __debugbreak();
    }
    hkSimdFloat32 tolerance;
    tolerance.setFromFloat(epsilon);
    for (int i = 0; i < m_planes.getSize(); ++i) {
      if ((m_planes[i].dot<3>(point) + m_planes[i].getComponent<3>())
              .isGreater(tolerance))
        return false;
    }
  }
  return true;
}
}   // namespace f4m_14182bb30
