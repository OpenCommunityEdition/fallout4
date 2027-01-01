// The inline functions and templates of headers that the original's compiler wrote out for HUDActorValueMeterBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <memory>
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "game/interface/hud/hudactorvaluemeterbase.h"

template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Add<BSTFunction<HUDActorValueMeterBase> *>(BSTFunction<HUDActorValueMeterBase> *);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::ConstructItems<BSTFunction<HUDActorValueMeterBase> *>(unsigned int, unsigned int, BSTFunction<HUDActorValueMeterBase> *);
