// The inline functions and templates of headers that the original's compiler wrote out for BSGUIOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSGUIOverlay;
#endif

#ifdef BETAVERSION
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#endif

#ifdef BETAVERSION
template BSGUIWidget * BSTCreateFactoryManager<BSFixedString, BSGUIWidget, 8>::Create(BSFixedString const &);
template IBSTCreator<BSGUIWidget> const * BSTFactoryManager<BSFixedString, IBSTCreator<BSGUIWidget>, 8, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
#endif
