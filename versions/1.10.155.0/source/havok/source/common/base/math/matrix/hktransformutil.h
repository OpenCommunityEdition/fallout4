#pragma once

template <class T> class hkTransformUtilImpl;

template <class T>
class hkTransformUtilImpl {
public:
    typedef hkTransformUtilImpl<T> ThisType;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO _computeMulInverse: DEPENDENT _computeMulInverse(const hkTransformf &, const hkTransformf &, hkTransformf &)
    // TODO _convert: DEPENDENT _convert(const hkQuaternionf &, const hkVector4f &, hkTransformf &)
    // TODO _convert: DEPENDENT _convert(const hkQTransformf &, hkTransformf &)
    // TODO _mulTransformTransform: DEPENDENT _mulTransformTransform(const hkTransformf &, const hkTransformf &, hkTransformf *)
};
