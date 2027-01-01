// The inline functions and templates of headers that the original's compiler wrote out for MemoryBlockWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#endif

#ifdef BETAVERSION
// template BSTSingletonImplicit<MemoryBlockWriterEventSink>::BSTSingletonImplicit();
#ifndef BETAVERSION
template bool BSTSingletonExplicit<StackTrace::StackTraceRecorder>::QInitialized();
#endif
#ifndef BETAVERSION
template StackTrace::StackTraceRecorder & BSTSingletonExplicit<StackTrace::StackTraceRecorder>::QInstance();
#endif
#ifndef BETAVERSION
template StackTrace::StackTraceRecorder *& BSTSingletonExplicit<StackTrace::StackTraceRecorder>::QinstancePtr();
#endif
#endif
