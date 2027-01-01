// The inline functions and templates of headers that the original's compiler wrote out for CameraCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCollisionQueryRequest;
struct __declspec(dllexport) bhkCollisionQueryResultHandle;

#include "bshavok/bhkcollisionquery.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsspring.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "game/ai/combat/vats.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSSpring::SpringState<NiPoint2>::SpringState();
template hkRefPtr<hknpShape>::hkRefPtr(hknpShape *);
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QTarget>;
template struct Emit<const NiPointer<TESObjectREFR> & (VATS::*)() const, &VATS::QTarget>;
template struct Emit<void (BSSpring::SpringState<NiPoint2>::*)(), &BSSpring::SpringState<NiPoint2>::Reset>;

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkDisplayGeometry *>(hkDisplayGeometry **, int, hkDisplayGeometry *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkDisplayGeometry *>(hkDisplayGeometry **, int, hkTrait::TraitBool<1>);
template hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::hkArray(hkDisplayGeometry **, int, int);
template hkArrayBase<hkDisplayGeometry *>::hkArrayBase(hkDisplayGeometry **, int, int);
template hkInplaceArray<hkDisplayGeometry *, 8, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkDisplayGeometry *>::~hkArrayBase();
template hkInplaceArray<hkDisplayGeometry *, 8, hkContainerHeapAllocator>::~hkInplaceArray();
template void hkArrayBase<hkDisplayGeometry *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDisplayGeometry *>::_pushBack(hkMemoryAllocator &, hkDisplayGeometry *const &);
template void hkArrayBase<hkDisplayGeometry *>::clear();
template void hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkDisplayGeometry *>::getCapacity() const;
template void hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::pushBack(hkDisplayGeometry *const &);
#endif
