// The inline functions and templates of headers that the original's compiler wrote out for WorldCamera.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace WorldCameraStates { class __declspec(dllexport) Exit; }
namespace WorldCameraStates { class __declspec(dllexport) Transition; }
class __declspec(dllexport) TransitionState;
class __declspec(dllexport) IWorldCameraCallbacks;
namespace WorldCameraStates { class __declspec(dllexport) World; }
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/camera/worldcamera.local.h"
#include "shared/camera/tescamerastate.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<WorldCameraStates::Exit, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<WorldCameraStates::Transition, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<WorldCameraStates::World, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::operator==<WorldCameraStates::World, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<WorldCameraStates::World, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSTSingletonImplicit<NullWorldCameraCallbacks>::BSTSingletonImplicit();
template BSTSmartPointer<WorldCameraStates::Exit, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<WorldCameraStates::Transition, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<WorldCameraStates::World, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSingletonImplicit<NullWorldCameraCallbacks>::~BSTSingletonImplicit();
template BSTSmartPointer<WorldCameraStates::Exit, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<WorldCameraStates::Transition, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<WorldCameraStates::World, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<WorldCameraStates::Exit, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<WorldCameraStates::Exit, ::BSTSmartPointerIntrusiveRefCount>::operator=(WorldCameraStates::Exit *);
template BSTSmartPointer<WorldCameraStates::Transition, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<WorldCameraStates::Transition, ::BSTSmartPointerIntrusiveRefCount>::operator=(WorldCameraStates::Transition *);
template BSTSmartPointer<WorldCameraStates::World, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<WorldCameraStates::World, ::BSTSmartPointerIntrusiveRefCount>::operator=(WorldCameraStates::World *);
template WorldCameraStates::Transition * BSTSmartPointer<WorldCameraStates::Transition, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template WorldCameraStates::World * BSTSmartPointer<WorldCameraStates::World, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template WorldCameraStates::Exit * BSTSmartPointerIntrusiveRefCount<WorldCameraStates::Exit>::Acquire(WorldCameraStates::Exit *);
template WorldCameraStates::Transition * BSTSmartPointerIntrusiveRefCount<WorldCameraStates::Transition>::Acquire(WorldCameraStates::Transition *);
template WorldCameraStates::World * BSTSmartPointerIntrusiveRefCount<WorldCameraStates::World>::Acquire(WorldCameraStates::World *);
template NullWorldCameraCallbacks & BSTSingletonImplicit<NullWorldCameraCallbacks>::QInstance();
template struct Emit<BSTSmartPointer<WorldCameraStates::World, BSTSmartPointerIntrusiveRefCount> & (WorldCamera::*)(), &WorldCamera::QWorldState>;
template void BSTSmartPointerIntrusiveRefCount<WorldCameraStates::Exit>::Release(WorldCameraStates::Exit *);
template void BSTSmartPointerIntrusiveRefCount<WorldCameraStates::Transition>::Release(WorldCameraStates::Transition *);
template void BSTSmartPointerIntrusiveRefCount<WorldCameraStates::World>::Release(WorldCameraStates::World *);
#endif
