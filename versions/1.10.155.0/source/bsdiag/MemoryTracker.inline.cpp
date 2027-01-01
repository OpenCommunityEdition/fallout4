// The inline functions and templates of headers that the original's compiler wrote out for MemoryTracker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace StackTrace { class __declspec(dllexport) WatchedAddress; }
#endif

#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#endif

#ifdef BETAVERSION
// template BSTSingletonSDM<StackTrace::MemoryTracker, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTracker, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>::BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<StackTrace::MemoryTracker, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTracker, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>>>::~BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>::~BSTSingletonSDMOpStaticBuffer();
#endif
#endif
