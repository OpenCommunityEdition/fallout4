// The inline functions and templates of headers that the original's compiler wrote out for hknpBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"

template hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant> hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::invalid();
template unsigned char hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::valueUnchecked() const;
