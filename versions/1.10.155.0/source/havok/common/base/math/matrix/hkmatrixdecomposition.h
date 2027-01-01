#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"

template <class T> struct hkMatrixDecompositionImpl;

template <class T>
struct hkMatrixDecompositionImpl {
    struct Decomposition {
        typedef hkMatrixDecompositionImpl<float>::Decomposition DecompType;
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator new: DEPENDENT * operator new(DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
        // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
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
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO decomposeMatrix: DEPENDENT decomposeMatrix(const hkMatrix3f &, hkMatrixDecompositionImpl<float>::Decomposition &)
    // TODO decomposeMatrix: DEPENDENT decomposeMatrix(const hkMatrix4f &, hkMatrixDecompositionImpl<float>::Decomposition &)
    // TODO decompose4x4ColTransform: DEPENDENT decompose4x4ColTransform(const T *, hkMatrixDecompositionImpl<float>::Decomposition &)
    // TODO polarDecompose: hkSimdFloat32 polarDecompose(const hkMatrix3f &, hkMatrix3f &, DEPENDENT)
};
