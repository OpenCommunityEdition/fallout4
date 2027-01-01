// The inline functions and templates of headers that the original's compiler wrote out for ScopeMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFadeNode;

#include "bsshader/bsfadenode.h"
#include "game/interface/menus/scopemenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"

template NiPointer<ImageSpaceModifierInstance>::NiPointer<ImageSpaceModifierInstance>();
template Scaleform::Ptr<ScopeMenu>::Ptr(ScopeMenu *);
template Scaleform::Ptr<ScopeMenu>::~Ptr<ScopeMenu>();
template Scaleform::Ptr<ScopeMenu> const & Scaleform::Ptr<ScopeMenu>::operator=(ScopeMenu *);
template ScopeMenu * Scaleform::Ptr<ScopeMenu>::operator->() const;
template ImageSpaceModifierInstance * NiPointer<ImageSpaceModifierInstance>::getPtr() const;
