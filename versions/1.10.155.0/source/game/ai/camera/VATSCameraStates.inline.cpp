// The inline functions and templates of headers that the original's compiler wrote out for VATSCameraStates.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) State; }

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/vatscamera.h"
#include "game/ai/camera/vatscamerastates.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/misc/lipsynchanimdb.h"

template unsigned int BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring, VATSCamera::ModFuncSpringData<NiPoint3>> *>(VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring, VATSCamera::ModFuncSpringData<NiPoint3>> *);
template unsigned int BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncFOVSpring, VATSCamera::ModFuncSpringData<float>> *>(VATSCamera::Modifier<VATSCamera::ModFuncFOVSpring, VATSCamera::ModFuncSpringData<float>> *);
template unsigned int BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler, NiPoint3> *>(VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler, NiPoint3> *);
template unsigned int BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject, NiPointer<NiAVObject>> *>(VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject, NiPointer<NiAVObject>> *);
template unsigned int BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr, VATSCamera::ModFuncLookAtRefr::Data> *>(VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr, VATSCamera::ModFuncLookAtRefr::Data> *);
template unsigned int BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::Add<VATSCamera::Modifier<VATSCamera::ModFuncStateCopy, VATSCamera::StateOutput> *>(VATSCamera::Modifier<VATSCamera::ModFuncStateCopy, VATSCamera::StateOutput> *);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::ConstructItems<VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring, VATSCamera::ModFuncSpringData<NiPoint3>> *>(unsigned int, unsigned int, VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring, VATSCamera::ModFuncSpringData<NiPoint3>> *);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::ConstructItems<VATSCamera::Modifier<VATSCamera::ModFuncFOVSpring, VATSCamera::ModFuncSpringData<float>> *>(unsigned int, unsigned int, VATSCamera::Modifier<VATSCamera::ModFuncFOVSpring, VATSCamera::ModFuncSpringData<float>> *);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::ConstructItems<VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler, NiPoint3> *>(unsigned int, unsigned int, VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler, NiPoint3> *);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::ConstructItems<VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject, NiPointer<NiAVObject>> *>(unsigned int, unsigned int, VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject, NiPointer<NiAVObject>> *);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::ConstructItems<VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr, VATSCamera::ModFuncLookAtRefr::Data> *>(unsigned int, unsigned int, VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr, VATSCamera::ModFuncLookAtRefr::Data> *);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::ConstructItems<VATSCamera::Modifier<VATSCamera::ModFuncStateCopy, VATSCamera::StateOutput> *>(unsigned int, unsigned int, VATSCamera::Modifier<VATSCamera::ModFuncStateCopy, VATSCamera::StateOutput> *);
template hkSimdFloat32 const hkVector4f::horizontalMax<3>() const;
template BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<VATSCamera::ModifierBase *>::BSTArrayConstIterator(VATSCamera::ModifierBase *const *);
template BSTArrayIterator<VATSCamera::ModifierBase *>::BSTArrayIterator(VATSCamera::ModifierBase **);
template VATSCamera::ModFuncSpringData<float>::ModFuncSpringData();
template VATSCamera::ModFuncSpringData<NiPoint3>::ModFuncSpringData();
template VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring, VATSCamera::ModFuncSpringData<NiPoint3>>::Modifier(VATSCamera::ModFuncSpringData<NiPoint3> &);
template VATSCamera::Modifier<VATSCamera::ModFuncFOVSpring, VATSCamera::ModFuncSpringData<float>>::Modifier(VATSCamera::ModFuncSpringData<float> &);
template VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler, NiPoint3>::Modifier(NiPoint3 &);
template VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject, NiPointer<NiAVObject>>::Modifier(NiPointer<NiAVObject> &);
template VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr, VATSCamera::ModFuncLookAtRefr::Data>::Modifier(VATSCamera::ModFuncLookAtRefr::Data &);
template VATSCamera::Modifier<VATSCamera::ModFuncStateCopy, VATSCamera::StateOutput>::Modifier(VATSCamera::StateOutput &);
template BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<VATSCamera::ModifierBase *>::~BSTArrayConstIterator();
template BSTArrayIterator<VATSCamera::ModifierBase *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<VATSCamera::ModifierBase *>::operator!=(BSTArrayConstIterator<VATSCamera::ModifierBase *> const &) const;
template VATSCamera::ModifierBase *& BSTArrayIterator<VATSCamera::ModifierBase *>::operator*() const;
template BSTArrayIterator<VATSCamera::ModifierBase *> & BSTArrayIterator<VATSCamera::ModifierBase *>::operator++();
template unsigned int BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::AddUninitialized();
template void VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring, VATSCamera::ModFuncSpringData<NiPoint3>>::Call(VATSCamera::StateOutput &);
template void VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler, NiPoint3>::Call(VATSCamera::StateOutput &);
template void VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject, NiPointer<NiAVObject>>::Call(VATSCamera::StateOutput &);
template void VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr, VATSCamera::ModFuncLookAtRefr::Data>::Call(VATSCamera::StateOutput &);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<VATSCamera::ModifierBase *> BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<VATSCamera::ModifierBase *> BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::end();
