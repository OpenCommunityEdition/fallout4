// The inline functions and templates of headers that the original's compiler wrote out for VATSCameraStates.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "game/ai/camera/vatscamera.h"
#include "game/ai/camera/vatscamerastates.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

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
template BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<VATSCamera::ModifierBase *>::BSTArrayConstIterator(VATSCamera::ModifierBase *const *);
template BSTArrayIterator<VATSCamera::ModifierBase *>::BSTArrayIterator(VATSCamera::ModifierBase **);
template BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<VATSCamera::ModifierBase *>::~BSTArrayConstIterator();
template BSTArrayIterator<VATSCamera::ModifierBase *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<VATSCamera::ModifierBase *>::operator!=(BSTArrayConstIterator<VATSCamera::ModifierBase *> const &) const;
template unsigned int BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<VATSCamera::ModifierBase *> BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<VATSCamera::ModifierBase *> BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator>::end();
