// The inline functions and templates of headers that the original's compiler wrote out for BSDiagSDM.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace StackTrace { class __declspec(dllexport) PCPolicy; }
namespace StackTrace { class __declspec(dllexport) TranslatedData; }
#endif

#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#endif

#ifdef BETAVERSION
// template BSTSingletonExplicit<StackTrace::StackTraceCapture<StackTrace::PCPolicy>>::BSTSingletonExplicit();
#ifndef BETAVERSION
template BSTSingletonSDM<StackTrace::MemoryTrace<StackTrace::TranslatedData>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTrace<StackTrace::TranslatedData>, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>::BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template StackTrace::MemoryTrace<StackTrace::TranslatedData>::MemoryTrace();
#endif
#ifndef BETAVERSION
template BSTSingletonExplicit<StackTrace::StackTraceCapture<StackTrace::PCPolicy>>::~BSTSingletonExplicit();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<StackTrace::MemoryTrace<StackTrace::TranslatedData>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTrace<StackTrace::TranslatedData>, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>>>::~BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>::~BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template StackTrace::MemoryTrace<StackTrace::TranslatedData>::~MemoryTrace();
#endif
#ifndef BETAVERSION
template StackTrace::StackTraceCapture<StackTrace::PCPolicy>::~StackTraceCapture();
#endif
#ifndef BETAVERSION
template StackTrace::MemoryTrace<StackTrace::TranslatedData> * BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>::Create();
#endif
#ifndef BETAVERSION
template StackTrace::MemoryTraceWrite * BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>::Create();
#endif
#ifndef BETAVERSION
template StackTrace::MemoryTracker * BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>::Create();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>::Destroy(StackTrace::MemoryTrace<StackTrace::TranslatedData> *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>::Destroy(StackTrace::MemoryTraceWrite *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>::Destroy(StackTrace::MemoryTracker *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<StackTrace::MemoryTrace<StackTrace::TranslatedData>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<StackTrace::MemoryTraceWrite, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<StackTrace::MemoryTracker, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTrace<StackTrace::TranslatedData>, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTraceWrite, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTracker, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<StackTrace::MemoryTrace<StackTrace::TranslatedData>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<StackTrace::MemoryTraceWrite, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<StackTrace::MemoryTracker, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTrace<StackTrace::TranslatedData>, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTraceWrite, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTracker, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTrace<StackTrace::TranslatedData>>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTracker>::QBuffer();
#endif
#endif
