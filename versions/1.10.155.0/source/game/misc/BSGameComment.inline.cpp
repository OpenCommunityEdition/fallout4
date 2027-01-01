// The inline functions and templates of headers that the original's compiler wrote out for BSGameComment.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) TESFile;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesfile.h"
#endif

#ifdef BETAVERSION
// template BSTArray<BSTEventSink<BCEvents::BetaCommentEvent> *, BSTArrayHeapAllocator>::BSTArray();
#ifndef BETAVERSION
template BSTEventSource<BCEvents::BetaCommentEvent>::BSTEventSource();
#endif
#ifndef BETAVERSION
template BSTArray<BSTEventSink<BCEvents::BetaCommentEvent> *, BSTArrayHeapAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template BSTEventSink<BCEvents::BetaCommentEvent>::~BSTEventSink();
#endif
#ifndef BETAVERSION
template void BSTEventSource<BCEvents::BetaCommentEvent>::RegisterSink(BSTEventSink<BCEvents::BetaCommentEvent> *);
#endif
#ifndef BETAVERSION
template void BSTEventSource<BCEvents::BetaCommentEvent>::UnregisterSink(BSTEventSink<BCEvents::BetaCommentEvent> *);
#endif
#endif
