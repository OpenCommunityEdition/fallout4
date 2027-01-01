// The inline functions and templates of headers that the original's compiler wrote out for BSContextOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSGUIOverlay;
#endif

#ifdef BETAVERSION
#include "bscore/bstscattertable.h"
#include "bsmenu/bsguioverlay.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/debug/overlay/bscontextoverlay.local.h"
#endif

#ifdef BETAVERSION
template AutoRegisterCreator<BSContextOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BSContextOverlay, BSGUIOverlay>, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BSContextOverlay, BSGUIOverlay>::BSTDerivedCreator();
template AutoRegisterCreator<BSContextOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BSContextOverlay, BSGUIOverlay>, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64>>::~AutoRegisterFactory();
template BSTDerivedCreator<BSContextOverlay, BSGUIOverlay>::~BSTDerivedCreator();
template BSGUIOverlay * BSTDerivedCreator<BSContextOverlay, BSGUIOverlay>::Create() const;
template void BSTDerivedCreator<BSContextOverlay, BSGUIOverlay>::Destroy(BSGUIOverlay const *) const;
#endif
