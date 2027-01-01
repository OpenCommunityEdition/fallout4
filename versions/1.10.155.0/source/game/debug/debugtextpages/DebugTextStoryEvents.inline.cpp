// The inline functions and templates of headers that the original's compiler wrote out for DebugTextStoryEvents.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSStoryEventDebugText;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/events/bgsstoryeventmanager.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template BSTArrayConstIterator<BGSStoryEventDebugText>::BSTArrayConstIterator(BGSStoryEventDebugText const *);
template BSTArrayConstIterator<BGSStoryEventDebugText>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<BGSStoryEventDebugText>::operator!=(BSTArrayConstIterator<BGSStoryEventDebugText> const &) const;
template BGSStoryEventDebugText const & BSTArrayConstIterator<BGSStoryEventDebugText>::operator*() const;
template BSTArrayConstIterator<BGSStoryEventDebugText> & BSTArrayConstIterator<BGSStoryEventDebugText>::operator++();
template struct Emit<const BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator> * (BGSStoryEventManager::*)() const, &BGSStoryEventManager::QDebugTextArray>;
template BSTArrayConstIterator<BGSStoryEventDebugText> BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSStoryEventDebugText> BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator>::end() const;
#endif
