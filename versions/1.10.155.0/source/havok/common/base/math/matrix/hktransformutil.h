#pragma once
#include "havok/common/base/math/header/hkmathheaderforwarddeclarations.h"
#include "havok/common/base/math/matrix/hktransformd.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qtransform/hkqtransformd.h"
#include "havok/common/base/math/qtransform/hkqtransformf.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

template <class T>
class hkTransformUtilImpl {
public:
    typedef hkTransformUtilImpl<T> ThisType;
    typedef typename hkRealTypes<T>::Vector Vector;
    typedef typename hkRealTypes<T>::Quaternion Quaternion;
    typedef typename hkRealTypes<T>::Rotation Rotation;
    typedef typename hkRealTypes<T>::Transform Transform;
    typedef typename hkRealTypes<T>::QTransform QTransform;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTransformUtilImpl);
    static void _computeMulInverse(const Transform &, const Transform &, Transform &);
    static void _convert(const Quaternion &, const Vector &, Transform &);
    static void _convert(const QTransform &, Transform &);
    static void _mulTransformTransform(const Transform &aTb, const Transform &bTc, Transform *tOut);
};

typedef hkTransformUtilImpl<float> hkTransformfUtil;
typedef hkTransformUtilImpl<double> hkTransformdUtil;
typedef hkTransformUtilImpl<float> hkTransformUtil;

#include "havok/common/base/math/matrix/hktransformutil.inl"
