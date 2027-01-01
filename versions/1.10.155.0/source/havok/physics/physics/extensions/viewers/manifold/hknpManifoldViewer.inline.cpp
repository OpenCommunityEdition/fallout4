// The inline functions and templates of headers that the original's compiler wrote out for hknpManifoldViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpManifoldViewer;
class __declspec(dllexport) hknpViewer;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpManifoldViewer *, char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<hknpManifoldViewer, void (hknpManifoldViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>(hknpManifoldViewer *, void (hknpManifoldViewer::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpManifoldViewer, void (hknpManifoldViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpManifoldViewer *, void (hknpManifoldViewer::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpManifoldViewer, void (hknpManifoldViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpManifoldViewer, void (hknpManifoldViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpManifoldViewer, void (hknpManifoldViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpManifoldViewer, void (hknpManifoldViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
