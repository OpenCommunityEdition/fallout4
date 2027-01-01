// The inline functions and templates of headers that the original's compiler wrote out for hkaInterleavedUncompressedAnimationReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaInterleavedUncompressedAnimation;
#ifdef BETAVERSION
class __declspec(dllexport) hkaAnimation;
#endif

#include "havok/source/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#endif

#ifdef BETAVERSION
template hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkaAnnotationTrack>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkRefPtr<hkaAnimatedReferenceFrame const>::hkRefPtr(hkFinishLoadedObjectFlag);
#endif
