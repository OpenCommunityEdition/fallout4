// The inline functions and templates of headers that the original's compiler wrote out for hkaAnimationContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<hkaBoneAttachment> const & hkArrayBase<hkRefPtr<hkaBoneAttachment>>::operator[](int) const;
template hkRefPtr<hkaSkeleton> const & hkArrayBase<hkRefPtr<hkaSkeleton>>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkaBoneAttachment>, hkaBoneAttachment *>;
template hkaBoneAttachment * hkRefPtr<hkaBoneAttachment>::operator->() const;
template hkaSkeleton * hkRefPtr<hkaSkeleton>::operator->() const;
template int hkArrayBase<hkRefPtr<hkaBoneAttachment>>::getSize() const;
template hkaBoneAttachment * hkRefPtr<hkaBoneAttachment>::val() const;
