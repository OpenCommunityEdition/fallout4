// The inline functions and templates of headers that the original's compiler wrote out for DebugProcessMemoryProblemOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) MemoryManager;
#endif

#ifdef BETAVERSION
#include "bscore/bstevent.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bsmenu/bsguioverlay.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#endif

#ifdef BETAVERSION
// template AutoRegisterCreator<DebugProcessMemoryProblemOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::AutoRegisterCreator(BSFixedString const &);
#ifndef BETAVERSION
template AutoRegisterFactory<BSTDerivedCreator<DebugProcessMemoryProblemOverlay, BSGUIOverlay>, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template BSTDerivedCreator<DebugProcessMemoryProblemOverlay, BSGUIOverlay>::BSTDerivedCreator();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<DebugProcessMemoryProblemOverlay, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<DebugProcessMemoryProblemOverlay, BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>::BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template AutoRegisterCreator<DebugProcessMemoryProblemOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::~AutoRegisterCreator();
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<BSTDerivedCreator<DebugProcessMemoryProblemOverlay, BSGUIOverlay>, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::~AutoRegisterFactory();
#endif
#ifndef BETAVERSION
template BSTDerivedCreator<DebugProcessMemoryProblemOverlay, BSGUIOverlay>::~BSTDerivedCreator();
#endif
template BSTEventSink<MemoryManagement::PMPEvent>::~BSTEventSink();
#ifndef BETAVERSION
template BSTSingletonSDM<DebugProcessMemoryProblemOverlay, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<DebugProcessMemoryProblemOverlay, BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>>>::~BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>::~BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BSGUIOverlay * BSTDerivedCreator<DebugProcessMemoryProblemOverlay, BSGUIOverlay>::Create() const;
#endif
#ifndef BETAVERSION
template void BSTDerivedCreator<DebugProcessMemoryProblemOverlay, BSGUIOverlay>::Destroy(BSGUIOverlay const *) const;
#endif
#ifndef BETAVERSION
template DebugProcessMemoryProblemOverlay *& BSTSingletonSDMBase<BSTSDMTraits<DebugProcessMemoryProblemOverlay, BSTSingletonSDMOpStaticBuffer<DebugProcessMemoryProblemOverlay>>>::QInstancePtr();
#endif
#endif
