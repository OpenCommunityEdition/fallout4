// The inline functions and templates of headers that the original's compiler wrote out for BGSStoryManagerNodeBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/radiant_story/bgsstorymanagerbranchnode.h"
#include "shared/radiant_story/bgsstorymanagernodebase.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator> & (BGSStoryManagerBranchNode::*)() const, &BGSStoryManagerBranchNode::QChildren>;
