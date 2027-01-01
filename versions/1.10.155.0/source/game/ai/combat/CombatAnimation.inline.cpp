// The inline functions and templates of headers that the original's compiler wrote out for CombatAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActionInput;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template void BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::ConstructItems<AnimationSystemUtils::UtilsClipData const &>(unsigned int, unsigned int, AnimationSystemUtils::UtilsClipData const &);
template void Shuffle<TESIdleForm const *, BSScrapArrayAllocator>(BSTArray<TESIdleForm const *, BSScrapArrayAllocator> &);
template BSScrapArray<TESIdleForm const *>::BSScrapArray();
template BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::BSTArray();
template unsigned int BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::Add(AnimationSystemUtils::UtilsClipData const &);
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
