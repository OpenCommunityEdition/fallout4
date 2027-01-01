// The inline functions and templates of headers that the original's compiler wrote out for ConsoleLog.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bsmenu/bsguioverlay.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/consolelog.local.h"
#endif

#ifdef BETAVERSION
template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(ConsoleOverlay *);
template AutoRegisterCreator<ConsoleOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<ConsoleOverlay, BSGUIOverlay>, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<ConsoleOverlay, BSGUIOverlay>::BSTDerivedCreator();
template AutoRegisterCreator<ConsoleOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<ConsoleOverlay, BSGUIOverlay>, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::~AutoRegisterFactory();
template BSTDerivedCreator<ConsoleOverlay, BSGUIOverlay>::~BSTDerivedCreator();
template BSGUIOverlay * BSTDerivedCreator<ConsoleOverlay, BSGUIOverlay>::Create() const;
template void BSTDerivedCreator<ConsoleOverlay, BSGUIOverlay>::Destroy(BSGUIOverlay const *) const;
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#endif
