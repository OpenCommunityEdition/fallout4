// The inline functions and templates of headers that the original's compiler wrote out for QuestOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSStoryTeller;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<const BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> & (BGSStoryTeller::*)(), &BGSStoryTeller::QImmediateEvents>;
template struct Emit<const BSTArray<TESQuest *, BSTArrayHeapAllocator> & (BGSStoryTeller::*)(), &BGSStoryTeller::QRunningQuests>;
template struct Emit<const BSTArray<TESQuest *, BSTArrayHeapAllocator> & (BGSStoryTeller::*)(), &BGSStoryTeller::QStartQuests>;
template struct Emit<const BSTArray<TESQuest *, BSTArrayHeapAllocator> & (BGSStoryTeller::*)(), &BGSStoryTeller::QStopQuests>;
template struct Emit<const BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> & (BGSStoryTeller::*)(), &BGSStoryTeller::QStoryEventQueue>;
#endif
