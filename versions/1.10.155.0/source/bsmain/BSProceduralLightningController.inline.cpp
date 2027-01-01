// The inline functions and templates of headers that the original's compiler wrote out for BSProceduralLightningController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSProceduralLightningController;

#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *>::BSTArrayConstIterator(BSTEventSink<BSProceduralGeomEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>::BSTArrayIterator(BSTEventSink<BSProceduralGeomEvent> **);
template BSTEventSource<BSProceduralGeomEvent>::BSTEventSource<BSProceduralGeomEvent>();
template NiPointer<BSDynamicTriShape>::NiPointer<BSDynamicTriShape>();
template NiPointer<NiShadeProperty>::NiPointer(NiShadeProperty *);
template BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::~BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *>::~BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *>();
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>::~BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>();
template BSTEventSource<BSProceduralGeomEvent>::~BSTEventSource<BSProceduralGeomEvent>();
template NiPointer<BSDynamicTriShape>::~NiPointer<BSDynamicTriShape>();
template NiPointer<BSDynamicTriShape> & NiPointer<BSDynamicTriShape>::operator=(NiPointer<BSDynamicTriShape> const &);
template NiPointer<BSDynamicTriShape> & NiPointer<BSDynamicTriShape>::operator=(BSDynamicTriShape *);
template NiPointer<NiShadeProperty> & NiPointer<NiShadeProperty>::operator=(NiPointer<NiShadeProperty> const &);
template bool NiPointer<NiInterpolator>::operator==(NiPointer<NiInterpolator> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *> const &) const;
template BSDynamicTriShape * NiPointer<BSDynamicTriShape>::operator->() const;
template NiShadeProperty * NiPointer<NiShadeProperty>::operator->() const;
template BSTEventSink<BSProceduralGeomEvent> *& BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *> & BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>::operator++();
template BSDynamicTriShape * NiPointer<BSDynamicTriShape>::Acquire(BSDynamicTriShape *);
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTEventSource<BSProceduralGeomEvent>::Notify(BSProceduralGeomEvent const &);
template void NiPointer<BSDynamicTriShape>::Release(BSDynamicTriShape *);
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *> BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *> BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::end();
