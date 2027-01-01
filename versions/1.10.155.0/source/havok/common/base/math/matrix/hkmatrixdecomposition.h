#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMatrix3f;
class hkSimdFloat32;
template <class T> struct hkMatrixDecompositionImpl;

template <class T>
struct hkMatrixDecompositionImpl {
    struct Decomposition {
        typedef hkMatrixDecompositionImpl<float>::Decomposition DecompType;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Decomposition);
        hkVector4f m_translation;
        hkQuaternionf m_rotation;
        hkVector4f m_scale;
        hkMatrix4f m_scaleAndSkew;
        hkMatrix4f m_skew;
        hkRotationf m_basis;
        hkBool m_hasScale;
        hkBool m_hasSkew;
        hkBool m_flips;
    };
    typedef hkMatrixDecompositionImpl<T> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrixDecompositionImpl);
    static void decomposeMatrix(const hkMatrix3f &, hkMatrixDecompositionImpl<float>::Decomposition &);
    static void decomposeMatrix(const hkMatrix4f &, hkMatrixDecompositionImpl<float>::Decomposition &);
    static void decompose4x4ColTransform(const T *, hkMatrixDecompositionImpl<float>::Decomposition &);
    static hkSimdFloat32 polarDecompose(const hkMatrix3f &, hkMatrix3f &, int);
};
