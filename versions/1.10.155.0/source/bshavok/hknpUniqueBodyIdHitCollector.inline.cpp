// The inline functions and templates of headers that the original's compiler wrote out for hknpUniqueBodyIdHitCollector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpClosestUniqueBodyIdHitCollector;

#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bshavok/hknpuniquebodyidhitcollector.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpUniqueBodyIdHitCollector *, char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot * hkSignal2<hknpWorld *, hknpBodyId>::subscribe<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId)>(hknpUniqueBodyIdHitCollector *, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpUniqueBodyIdHitCollector *, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId)>::~MemberSlot();
template void * hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId)>::operator new(unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template hknpCollisionResult & hkArrayBase<hknpCollisionResult>::operator[](int);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);
template unsigned int hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld *, hknpBodyId)>::matchMethod(void const *, int) const;
template void hkArrayBase<hknpCollisionResult>::removeAt(int);
