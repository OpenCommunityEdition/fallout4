// The inline functions and templates of headers that the original's compiler wrote out for hknpCollideSharedData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"

template void hkPadSpu<hkBlockStream<char> *>::operator=(hkBlockStream<char> *);
template void hkPadSpu<hkIntSpaceUtil *>::operator=(hkIntSpaceUtil *);
template void hkPadSpu<hknpBody *>::operator=(hknpBody *);
template void hkPadSpu<hknpMotion *>::operator=(hknpMotion *);
