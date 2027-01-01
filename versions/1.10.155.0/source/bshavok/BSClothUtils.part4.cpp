#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiTransform.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

// @f4 0x141dafe60
// <lambda_2fc68331f553379646c9d22e042eb059>::operator()   bsclothutils.cpp:1841
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141dafe70 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct PackedRotation {
  __m128 row[3];

  __m128 rotate(__m128 v) const {
    // Q14: Broadcast the lanes in XYZ order, then weight the basis in YXZ order.
    PackedRotation lanes;
    lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
    lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
    lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
    PackedRotation weighted;
    weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
    weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
    weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
    return _mm_add_ps(_mm_add_ps(weighted.row[0], weighted.row[1]), weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  static TransposePairs Load(const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    pairs.translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    return pairs;
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline AffineMatrix loadTransform(const NiTransform &src) {
  AffineMatrix value;
  value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
  value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
  value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
  value.setVector(_mm_load_ps(&src.m_Translate.x));
  return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src) {
  _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
  _mm_store_ps(&dest.m_Translate.x, src.vector());
}

static inline NiTransform compose(const NiTransform &left, const NiTransform &right) {
  AffineMatrix product;
  PackedRotation basis = loadTransform(left).rotation;
  PackedRotation input;
  input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
  input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
  product.rotation.row[0] = basis.rotate(input.row[0]);
  input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
  product.rotation.row[1] = basis.rotate(input.row[1]);
  product.rotation.row[2] = basis.rotate(input.row[2]);
  __m128 origin = _mm_load_ps(&left.m_Translate.x);
  __m128 position = _mm_load_ps(&right.m_Translate.x);
  __m128 rotated = Rotate(left.m_Rotate, position);
  __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
  __m128 translation = _mm_and_ps(origin, DirectX_g_XMMask3);
  __m128 w = _mm_and_ps(position, DirectX_g_XMMaskW);
  __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
  __m128 composed = _mm_or_ps(w, xyz);
  product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
  NiTransform result;
  result.m_fScale = 1.0f;
  storeTransform(result, product);
  return result;
}

static inline void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
  dest.m_pt[0] = src.m_pt[0];
  dest.m_pt[1] = src.m_pt[1];
  dest.m_pt[2] = src.m_pt[2];
  dest.m_pt[3] = src.m_pt[3];
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
  for (int i = 0; i < 3; ++i)
    copyRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

class NiNode;
class NiAVObject {
public:
  unsigned char objectNet[0x28];
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
};
class NiNode : public NiAVObject {};

// The closure holds the transform reference and receives the node as its first argument.
struct lambda_2fc68331f553379646c9d22e042eb059 {
  const NiTransform &transform;
  int operator()(NiNode *apNode) const;
};

// src: PC_PDB_2019 0x141dafe70
int lambda_2fc68331f553379646c9d22e042eb059::operator()(NiNode *apNode) const {
  NiTransform newWorldFromBone = transform * apNode->m_kWorld;
  apNode->m_kWorld.m_Translate = newWorldFromBone.m_Translate;
  copyRotation(apNode->m_kWorld.m_Rotate, newWorldFromBone.m_Rotate);
  apNode->m_kWorld.m_fScale = newWorldFromBone.m_fScale;
  if (apNode->m_pkParent) {
    NiTransform parentFromWorld;
    parentFromWorld.m_fScale = 1.0f;
    InvertTransform(parentFromWorld, TransposePairs::Load(apNode->m_pkParent->m_kWorld));
    NiTransform local = compose(parentFromWorld, newWorldFromBone);
    copyRotation(apNode->m_kLocal.m_Rotate, local.m_Rotate);
    apNode->m_kLocal.m_Translate = local.m_Translate;
    apNode->m_kLocal.m_fScale = local.m_fScale;
  }
  return 0;
}
}   // namespace f4m_141dafe70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141db3f20
// BSClothUtils::BSTriShapeBuffer::notifyEndAccess   bsclothutils.cpp:1264
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141db3f30 {
// src: PC_PDB_2019 0x141db3f30
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;
extern const __m128 DirectX_g_XMQNaN, DAT_142c68f70;

class NiBound {
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
    NiBound& operator=(const NiBound& b) {
        m_kCenter = b.m_kCenter;
        m_fRadius = b.m_fRadius;
        return *this;
    }
    void Calculate(unsigned count, const __m128* vertices);
};
class BSGeometry {
public:
    char sceneObject[288];
    NiBound kModelBound;
    char renderState[32];
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    char flags[7];
};
class BSTriShape : public BSGeometry {
public:
    char counts[16];
};
class BSDynamicTriShape : public BSTriShape {
public:
    void UnlockDynamicData();
    char dynamicState[64];
};
const void* BSDynamicTriShape_LockDynamicData(BSDynamicTriShape*);
template<class T> class NiPointer;
template<> class NiPointer<BSTriShape> {
public:
    BSTriShape* m_pObject;
    BSTriShape* operator->() const { return m_pObject; }
};
struct hclVectorBuffer {
    void* m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void* m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh, m_meshFromWorld;
    unsigned m_currentShadowIndex;
};
namespace BSClothUtils {
class BSTriShapeBuffer : public hclBuffer {
public:
    virtual hkResult notifyEndAccess();
    NiPointer<BSTriShape> spTriShape;
    __m128 *pPositionBuffer, *pNormalBuffer, *pBiNormalBuffer, *pTangentBuffer;
};
}
static_assert(sizeof(BSDynamicTriShape)==432 && sizeof(NiBound)==16,"shape");
static_assert(sizeof(BSClothUtils::BSTriShapeBuffer)==320 && sizeof(hclBuffer)==272,"buffers");
namespace BSGraphics { namespace Utility {
    void ConvertFloatToUByteStream(unsigned char*,unsigned,float*,unsigned,unsigned,float,float,unsigned short*);
    void ConvertFloatToHalfStream(unsigned short*,unsigned,float*,unsigned,unsigned,unsigned short*);
} }
namespace DirectX { namespace PackedVector {
    unsigned short* XMConvertFloatToHalfStream(unsigned short*,size_t,const float*,size_t,size_t);
} }
namespace DirectX {
typedef __m128 XMVECTOR;
inline XMVECTOR lengthSquared(const XMVECTOR& V) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));

  return vLengthSq;
}
inline XMVECTOR XMVector3Normalize(const XMVECTOR& V, XMVECTOR infinity, XMVECTOR nan) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
  XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);

  XMVECTOR vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vZeroMask, vResult);
  vLengthSq = _mm_cmpneq_ps(vLengthSq, infinity);
  vResult = _mm_div_ps(V, vResult);
  vResult = _mm_and_ps(vResult, vZeroMask);

  XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, nan);
  XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
  vResult = _mm_or_ps(vTemp2, vTemp1);
  return vResult;
}

} // namespace DirectX

inline void NiBound::Calculate(unsigned count, const __m128 *vertices) {
    __m128 lo = vertices[0], hi = lo;
    for(unsigned i=1; i<count; ++i) {
        lo = _mm_min_ps(lo,vertices[i]);
        hi = _mm_max_ps(hi,vertices[i]);
    }
    __m128 middle = _mm_mul_ps(_mm_add_ps(lo,hi),DAT_142c68f70);
    _mm_store_ss(&m_kCenter.x,middle);
    _mm_store_ss(&m_kCenter.y,_mm_shuffle_ps(middle,middle,0x55));
    _mm_store_ss(&m_kCenter.z,_mm_shuffle_ps(middle,middle,0xaa));
    __m128 largest = _mm_setzero_ps();
    for(unsigned i=0;i<count;++i)
        largest = _mm_max_ps(largest,DirectX::lengthSquared(_mm_sub_ps(vertices[i],middle)));
    _mm_store_ss(&m_fRadius,_mm_sqrt_ps(largest));
}

// src: PC_PDB_2019 0x141db3f30
hkResult BSClothUtils::BSTriShapeBuffer::notifyEndAccess() {
    BSDynamicTriShape *shape = static_cast<BSDynamicTriShape *>(spTriShape.m_pObject);
    if (shape->ucType == 4) {
        unsigned char *data = static_cast<unsigned char *>(const_cast<void*>(BSDynamicTriShape_LockDynamicData(shape)));
        unsigned stride = static_cast<unsigned>((spTriShape->uiVertexDesc >> 2) & 60);
        if (pPositionBuffer) {
            unsigned short *dest = reinterpret_cast<unsigned short *>(data);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 0, stride, &pPositionBuffer->m128_f32[0], 16, m_positions.m_numElements);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 1, stride, &pPositionBuffer->m128_f32[1], 16, m_positions.m_numElements);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 2, stride, &pPositionBuffer->m128_f32[2], 16, m_positions.m_numElements);
        }
        const __m128& inf=DirectX_g_XMInfinity;
        const __m128& qnan=DirectX_g_XMQNaN;
        if (pNormalBuffer) {
            for(unsigned i=0; i<m_normals.m_numElements; ++i)
                pNormalBuffer[i] = DirectX::XMVector3Normalize(pNormalBuffer[i], inf, qnan);
            unsigned offset = static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u;
            unsigned char *dest = data + offset;
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 0, stride, &pNormalBuffer->m128_f32[0], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 1, stride, &pNormalBuffer->m128_f32[1], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 2, stride, &pNormalBuffer->m128_f32[2], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
        }
        if (pBiNormalBuffer) {
            for(unsigned i=0; i<m_biTangents.m_numElements; ++i)
                pBiNormalBuffer[i] = DirectX::XMVector3Normalize(pBiNormalBuffer[i], inf, qnan);
            unsigned offset = static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u;
            unsigned char *dest = data + offset;
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 0, stride, &pBiNormalBuffer->m128_f32[0], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 1, stride, &pBiNormalBuffer->m128_f32[1], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 2, stride, &pBiNormalBuffer->m128_f32[2], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
        }
        if (pTangentBuffer) {
            for(unsigned i=0; i<m_tangents.m_numElements; ++i)
                pTangentBuffer[i] = DirectX::XMVector3Normalize(pTangentBuffer[i], inf, qnan);
            unsigned normalOffset = static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u;
            unsigned binormalOffset = static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u;
            BSGraphics::Utility::ConvertFloatToHalfStream(reinterpret_cast<unsigned short *>(data) + 3, stride, &pTangentBuffer->m128_f32[0], 16, m_tangents.m_numElements, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(data + normalOffset + 3, stride, &pTangentBuffer->m128_f32[1], 16, m_tangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(data + binormalOffset + 3, stride, &pTangentBuffer->m128_f32[2], 16, m_tangents.m_numElements, -1.0f, 1.0f, 0);
        }
        shape->UnlockDynamicData();
        NiBound bound;
        if (m_positions.m_numElements && pPositionBuffer)
            bound.Calculate(m_positions.m_numElements, pPositionBuffer);
        shape->kModelBound = bound;
    }
    m_positions.m_bufferStart = 0;
    m_normals.m_bufferStart = 0;
    m_tangents.m_bufferStart = 0;
    m_biTangents.m_bufferStart = 0;
    return HK_SUCCESS;
}
}   // namespace f4m_141db3f30
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
