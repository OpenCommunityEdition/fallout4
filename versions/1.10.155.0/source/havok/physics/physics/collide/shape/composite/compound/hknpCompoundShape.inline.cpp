// The inline functions and templates of headers that the original's compiler wrote out for hknpCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

template hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::hkFlags(unsigned char);
template unsigned char hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::get() const;
template void hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::orWith(unsigned char);
