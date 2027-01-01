// The inline functions and templates of headers that the original's compiler wrote out for hknpCollisionSkinViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCollisionSkinViewer;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCollisionSkinViewer *, char const *);
template hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCollisionSkinViewer *, char const *);
template hkSignal3<hknpWorld *, hknpBodyId, bool>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpCollisionSkinViewer *, char const *);










template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId)>::~MemberSlot();
template hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &)>::~MemberSlot();
template hkSignal3<hknpWorld *, hknpBodyId, bool>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId, bool)>::~MemberSlot();


template hkSignal3<hknpWorld *, hknpBodyId, bool>::Slot::~Slot();
template void * hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId)>::operator new(unsigned __int64);
template void * hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &)>::operator new(unsigned __int64);
template void * hkSignal3<hknpWorld *, hknpBodyId, bool>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId, bool)>::operator new(unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &)>::operator delete(void *, unsigned __int64);
template void hkSignal3<hknpWorld *, hknpBodyId, bool>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId, bool)>::operator delete(void *, unsigned __int64);
template void hkSignal3<hknpWorld *, hknpBodyId, bool>::Slot::operator delete(void *, unsigned __int64);




template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpCollisionSkinViewer, void (hknpCollisionSkinViewer::*)(hknpWorld *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);







