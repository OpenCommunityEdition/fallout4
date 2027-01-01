// The inline functions and templates of headers that the original's compiler wrote out for StackTraceRecorder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
// template BSTSingletonExplicit<StackTrace::StackTraceRecorder>::BSTSingletonExplicit();
#ifndef BETAVERSION
template BSTSingletonExplicit<StackTrace::StackTraceRecorder>::~BSTSingletonExplicit();
#endif
#ifndef BETAVERSION
template struct Emit<bool (StackTrace::StackTraceRecorder::StackEntryRecord::*)() const, &StackTrace::StackTraceRecorder::StackEntryRecord::IsContinuation>;
#endif
#endif
