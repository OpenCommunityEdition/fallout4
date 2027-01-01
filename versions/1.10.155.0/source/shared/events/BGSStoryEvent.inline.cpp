// The inline functions and templates of headers that the original's compiler wrote out for BGSStoryEvent.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSRegisteredStoryEvent;
class __declspec(dllexport) BGSStoryEvent;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventmember.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * (BGSRegisteredStoryEvent::*)() const, &BGSRegisteredStoryEvent::QMemberArray>;
