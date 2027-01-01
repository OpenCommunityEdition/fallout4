// The inline functions and templates of headers that the original's compiler wrote out for BSProceduralLightningController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSProceduralGeomEvent;
namespace BSProceduralGeometry { namespace Lightning { struct __declspec(dllexport) GenerationParams; } }
namespace BSProceduralGeometry { namespace Lightning { struct __declspec(dllexport) ProcessParams; } }
class __declspec(dllexport) BSProceduralLightningController;

#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "bsmain/bsprocedurallightningcontroller.local.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *>::BSTArrayConstIterator(BSTEventSink<BSProceduralGeomEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>::BSTArrayIterator(BSTEventSink<BSProceduralGeomEvent> **);
template BSTEventSource<BSProceduralGeomEvent>::BSTEventSource();
template BSTSingletonSDM<Jobber, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<Jobber, BSTSingletonSDMOpStaticBuffer<Jobber>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<Jobber>::BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSDynamicTriShape>::NiPointer();
template NiPointer<NiShadeProperty>::NiPointer(NiShadeProperty *);
template BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>::~BSTArrayIterator();
template BSTEventSource<BSProceduralGeomEvent>::~BSTEventSource();
template BSTSingletonSDM<Jobber, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<Jobber, BSTSingletonSDMOpStaticBuffer<Jobber>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<Jobber>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSDynamicTriShape>::~NiPointer();
template NiPointer<BSDynamicTriShape> & NiPointer<BSDynamicTriShape>::operator=(NiPointer<BSDynamicTriShape> const &);
template NiPointer<BSDynamicTriShape> & NiPointer<BSDynamicTriShape>::operator=(BSDynamicTriShape *);
template NiPointer<NiShadeProperty> & NiPointer<NiShadeProperty>::operator=(NiPointer<NiShadeProperty> const &);
template bool NiPointer<NiInterpolator>::operator==(NiPointer<NiInterpolator> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSProceduralGeomEvent> *> const &) const;
template struct EmitConversion<NiPointer<BSDynamicTriShape>, BSDynamicTriShape *>;
template struct EmitConversion<NiPointer<NiShadeProperty>, NiShadeProperty *>;
template BSDynamicTriShape * NiPointer<BSDynamicTriShape>::operator->() const;
template NiShadeProperty * NiPointer<NiShadeProperty>::operator->() const;
template BSTEventSink<BSProceduralGeomEvent> *& BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *> & BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *>::operator++();
template BSDynamicTriShape * NiPointer<BSDynamicTriShape>::Acquire(BSDynamicTriShape *);
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<Jobber>::Destroy(Jobber *);
template void BSTSingletonSDM<Jobber, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Jobber, BSTSingletonSDMOpStaticBuffer<Jobber>>>::KillSDM();
template void BSTEventSource<BSProceduralGeomEvent>::Notify(BSProceduralGeomEvent const &);
template void * BSTSingletonSDMOpStaticBuffer<Jobber>::QBuffer();
template Jobber & BSTSingletonSDM<Jobber, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Jobber & BSTSingletonSDMBase<BSTSDMTraits<Jobber, BSTSingletonSDMOpStaticBuffer<Jobber>>>::QInstance();
template Jobber *& BSTSingletonSDMBase<BSTSDMTraits<Jobber, BSTSingletonSDMOpStaticBuffer<Jobber>>>::QInstancePtr();
template void NiPointer<BSDynamicTriShape>::Release(BSDynamicTriShape *);
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *> BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSProceduralGeomEvent> *> BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template Jobber * BSTSingletonSDMOpStaticBuffer<Jobber>::Create();
template void BSTSingletonSDM<Jobber, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Jobber, BSTSingletonSDMOpStaticBuffer<Jobber>>>::InitSDM();
#endif
