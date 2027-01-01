// The inline functions and templates of headers that the original's compiler wrote out for BeamProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Setting;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) NiPSysCylinderEmitter;
class __declspec(dllexport) NiAVObject;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/niparticle/nipsyscylinderemitter.h"
#include "shared/tesforms/objects/bgsprojectile.h"

template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSProceduralGeomEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSProceduralGeomEvent> *const &);
template unsigned int Find<BSTEventSink<BSProceduralGeomEvent> *, ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSProceduralGeomEvent> *>(BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSProceduralGeomEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *> const &);
template unsigned int Find<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSProceduralGeomEvent> *>(BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSProceduralGeomEvent> *const &);
template bool IsInArray<BSTEventSink<BSProceduralGeomEvent> *, ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSProceduralGeomEvent> *>(BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSProceduralGeomEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *> const &);
template bool IsInArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSProceduralGeomEvent> *>(BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSProceduralGeomEvent> *const &);
template SettingT<INISettingCollection>::SettingT(char const *, char);
template BSTEventSink<BSProceduralGeomEvent>::~BSTEventSink();
template BSTEventSink<BSProceduralGeomEvent> *const & BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BSProceduralGeomEvent> *, BSTEventSink<BSProceduralGeomEvent> *>::operator()(BSTEventSink<BSProceduralGeomEvent> *const &, BSTEventSink<BSProceduralGeomEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSProceduralGeomEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSProceduralGeomEvent>::RegisterSink(BSTEventSink<BSProceduralGeomEvent> *);
template void BSTArray<BSTEventSink<BSProceduralGeomEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSProceduralGeomEvent>::UnregisterSink(BSTEventSink<BSProceduralGeomEvent> *);
