// The inline functions and templates of headers that the original's compiler wrote out for RagDollData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) HasRagdollFunctor; }
namespace RagdollSystemUtils { struct __declspec(dllexport) InitRagdollFunctor; }
namespace AnimationSystemUtils { struct __declspec(dllexport) SyncFromTargetFunctor; }
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) CFilter;

#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ragdollsystemutils.h"

template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::HasRagdollFunctor>(RagdollSystemUtils::HasRagdollFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::HasRagdollFunctor>(RagdollSystemUtils::HasRagdollFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::InitRagdollFunctor>(RagdollSystemUtils::InitRagdollFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::InitRagdollFunctor>(RagdollSystemUtils::InitRagdollFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SyncFromTargetFunctor>(AnimationSystemUtils::SyncFromTargetFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<AnimationSystemUtils::SyncFromTargetFunctor>(AnimationSystemUtils::SyncFromTargetFunctor &);
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template bool NiTFlags<unsigned short, bhkNPCollisionObjectBase>::GetBit(unsigned short) const;
template void NiTFlags<unsigned short, bhkNPCollisionObjectBase>::SetBit(bool, unsigned short);
