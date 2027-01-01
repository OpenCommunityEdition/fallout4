// The inline functions and templates of headers that the original's compiler wrote out for hclContactPointSetCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/common/base/container/array/hkarray.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template hclSimClothData::ParticleData const & hkArrayBase<hclSimClothData::ParticleData>::operator[](int) const;
