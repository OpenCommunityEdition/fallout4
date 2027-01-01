// The inline functions and templates of headers that the original's compiler wrote out for HUDActiveEffectsModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/hud/hudevents.h"

template int BSLimit<int>(int, int, int);
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<EndLoadGameEvent> *const &>(unsigned int, unsigned int, BSTEventSink<EndLoadGameEvent> *const &);
template void BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::ConstructItems<ActiveEffectIcon const &>(unsigned int, unsigned int, ActiveEffectIcon const &);
