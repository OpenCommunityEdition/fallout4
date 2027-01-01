// The inline functions and templates of headers that the original's compiler wrote out for ScopeMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BSFadeNode;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/scopemenu.h"
#include "game/interface/menus/scopemenu.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"

template BSTSmartPointer<ScopeMenuUtil::FadeCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template NiPointer<ImageSpaceModifierInstance>::NiPointer();
template Scaleform::Ptr<ScopeMenu>::Ptr(ScopeMenu *);
template TMenuFactory<ScopeMenu, g_pScopeMenuNameA>::TMenuFactory(void (*)());
template BSTSmartPointer<ScopeMenuUtil::FadeCallback, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template Scaleform::Ptr<ScopeMenu>::~Ptr();
template BSTSmartPointer<ScopeMenuUtil::FadeCallback, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<ScopeMenuUtil::FadeCallback, ::BSTSmartPointerIntrusiveRefCount>::operator=(ScopeMenuUtil::FadeCallback *);
template Scaleform::Ptr<ScopeMenu> const & Scaleform::Ptr<ScopeMenu>::operator=(ScopeMenu *);
template bool BSTSmartPointer<ScopeMenuUtil::FadeCallback, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template ScopeMenuUtil::FadeCallback * BSTSmartPointer<ScopeMenuUtil::FadeCallback, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template ScopeMenu * Scaleform::Ptr<ScopeMenu>::operator->() const;
template ScopeMenuUtil::FadeCallback * BSTSmartPointerIntrusiveRefCount<ScopeMenuUtil::FadeCallback>::Acquire(ScopeMenuUtil::FadeCallback *);
template IMenu * TMenuFactory<ScopeMenu, g_pScopeMenuNameA>::CreateMenu(UIMessage const &);
template void BSTSmartPointerIntrusiveRefCount<ScopeMenuUtil::FadeCallback>::Release(ScopeMenuUtil::FadeCallback *);
template ImageSpaceModifierInstance * NiPointer<ImageSpaceModifierInstance>::getPtr() const;
