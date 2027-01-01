// The inline functions and templates of headers that the original's compiler wrote out for hknpAllShapeViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hknpAllShapeViewer;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/hknpallshapeviewer.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#endif

#ifdef BETAVERSION
template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpAllShapeViewer *, char const *);
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpAllShapeViewer *, char const *);
template unsigned int AddUnique<hknpWorld *, BSTArrayHeapAllocator>(BSTArray<hknpWorld *, BSTArrayHeapAllocator> &, hknpWorld *const &);
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::ConstructItems<hknpWorld *const &>(unsigned int, unsigned int, hknpWorld *const &);
template unsigned int Find<hknpWorld *, ArrayEqualFunctor<hknpWorld *, hknpWorld *>, BSTArrayHeapAllocator, hknpWorld *>(BSTArray<hknpWorld *, BSTArrayHeapAllocator> const &, hknpWorld *const &, unsigned int, ArrayEqualFunctor<hknpWorld *, hknpWorld *> const &);
template unsigned int Find<hknpWorld *, BSTArrayHeapAllocator, hknpWorld *>(BSTArray<hknpWorld *, BSTArrayHeapAllocator> const &, hknpWorld *const &);
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::Slot * hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::subscribe<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>(hknpAllShapeViewer *, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot * hkSignal2<hknpWorld *, hknpBodyId>::subscribe<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyId)>(hknpAllShapeViewer *, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot * hkSignal2<hknpWorld *, hknpBodyId>::subscribe<hknpAllShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>(hknpAllShapeViewer *, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId), char const *);
template BSTArray<hknpWorld *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<hknpWorld *>::BSTArrayConstIterator(hknpWorld *const *);
template BSTArrayIterator<hknpWorld *>::BSTArrayIterator(hknpWorld **);
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpAllShapeViewer *, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpAllShapeViewer *, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpAllShapeViewer *, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId), char const *);
template BSTArray<hknpWorld *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<hknpWorld *>::~BSTArrayConstIterator();
template BSTArrayIterator<hknpWorld *>::~BSTArrayIterator();
template hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyId)>::~MemberSlot();
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::~MemberSlot();
template void * hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyId)>::operator new(unsigned __int64);
template void * hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::operator new(unsigned __int64);
template void hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template bool BSTArrayConstIterator<hknpWorld *>::operator!=(BSTArrayConstIterator<hknpWorld *> const &) const;
template hknpWorld *const & BSTArray<hknpWorld *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hknpWorld *& BSTArrayIterator<hknpWorld *>::operator*() const;
template BSTArrayIterator<hknpWorld *> & BSTArrayIterator<hknpWorld *>::operator++();
template bool ArrayEqualFunctor<hknpWorld *, hknpWorld *>::operator()(hknpWorld *const &, hknpWorld *const &) const;
template unsigned int BSTArray<hknpWorld *, BSTArrayHeapAllocator>::Add(hknpWorld *const &);
template unsigned int BSTArray<hknpWorld *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<hknpWorld *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<hknpWorld *> BSTArray<hknpWorld *, BSTArrayHeapAllocator>::begin();
template void hkSignal3<hknpWorld *, hknpBodyCinfo const *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyCinfo const *, hknpBodyId)>::call(hknpWorld *, hknpBodyCinfo const *, hknpBodyId);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpAllShapeViewer::*)(hknpWorld *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpAllShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);
template BSTArrayIterator<hknpWorld *> BSTArray<hknpWorld *, BSTArrayHeapAllocator>::end();
#endif
