// The inline functions and templates of headers that the original's compiler wrote out for MultiActivateMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CursorMoveEvent;

#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "game/ai/bgsplayerevents.h"
#include "game/gameenums.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"

template BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>();
template BSTOptional<MultiActivateRolloverMode>::BSTOptional(MultiActivateRolloverMode const &);
template BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4>::BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4>();
template BSTValueEvent<MultiActivateRolloverMode>::BSTValueEvent(MultiActivateRolloverMode const &);
template BSTValueEvent<MultiActivateRolloverMode>::BSTValueEvent<MultiActivateRolloverMode>();
template BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::~BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>();
template BSTEventSink<PickRefUpdateEvent>::~BSTEventSink<PickRefUpdateEvent>();
