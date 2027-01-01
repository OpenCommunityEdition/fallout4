// The inline functions and templates of headers that the original's compiler wrote out for HUDRadiationModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudradiationmodel.h"

template bool ConditionalSetValue<BSTValueEventSource<CurrentRadiationSourceCount>>(BSTValueEventSource<CurrentRadiationSourceCount> &, unsigned int const &, SetValueCondition);
template bool ConditionalSetValue<BSTValueEventSource<CurrentRadsDisplayMagnitude>>(BSTValueEventSource<CurrentRadsDisplayMagnitude> &, float const &, SetValueCondition);
template bool ConditionalSetValue<BSTValueEventSource<CurrentRadsPercentOfLethal>>(BSTValueEventSource<CurrentRadsPercentOfLethal> &, float const &, SetValueCondition);
template void BSTArray<float, BSTSmallArrayHeapAllocator<104>>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template void BSTArray<BSTEventSink<CurrentRadiationSourceCount> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<CurrentRadiationSourceCount> *const &>(unsigned int, unsigned int, BSTEventSink<CurrentRadiationSourceCount> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>> *const &);
