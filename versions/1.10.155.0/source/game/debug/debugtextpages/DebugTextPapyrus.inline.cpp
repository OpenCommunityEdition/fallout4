// The inline functions and templates of headers that the original's compiler wrote out for DebugTextPapyrus.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptevents.h"
#endif

#ifdef BETAVERSION
template BSTArray<BSScript::ErrorLogger::Severity, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSScript::ErrorLogger::Severity, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSink<BSScript::LogEvent>::~BSTEventSink();
template BSScript::ErrorLogger::Severity & BSTArray<BSScript::ErrorLogger::Severity, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<BSScript::ErrorLogger::Severity, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSScript::ErrorLogger::Severity, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSScript::ErrorLogger::Severity, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSScript::ErrorLogger::Severity, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
