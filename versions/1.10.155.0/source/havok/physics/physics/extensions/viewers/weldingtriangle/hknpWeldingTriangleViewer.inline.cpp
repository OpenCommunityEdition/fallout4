// The inline functions and templates of headers that the original's compiler wrote out for hknpWeldingTriangleViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpWeldingTriangleViewer;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpWeldingTriangleViewer *, char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::Slot * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::subscribe<hknpWeldingTriangleViewer, void (hknpWeldingTriangleViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>(hknpWeldingTriangleViewer *, void (hknpWeldingTriangleViewer::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWeldingTriangleViewer, void (hknpWeldingTriangleViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpWeldingTriangleViewer *, void (hknpWeldingTriangleViewer::*)(hknpEventHandlerInput const &, hknpEvent const &), char const *);
template hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWeldingTriangleViewer, void (hknpWeldingTriangleViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::~MemberSlot();
template void * hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWeldingTriangleViewer, void (hknpWeldingTriangleViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator new(unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWeldingTriangleViewer, void (hknpWeldingTriangleViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::MemberSlot<hknpWeldingTriangleViewer, void (hknpWeldingTriangleViewer::*)(hknpEventHandlerInput const &, hknpEvent const &)>::call(hknpEventHandlerInput const &, hknpEvent const &);
