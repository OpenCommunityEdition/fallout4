// The inline functions and templates of headers that the original's compiler wrote out for BGSAddonNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSAddonNode;
class __declspec(dllexport) BSParticleSystemManager;
class __declspec(dllexport) BGSAddonNodeSoundHandleExtra;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template unsigned int BSCRC32::CRC<BGSAddonNodeSoundHandleExtra *>(BGSAddonNodeSoundHandleExtra *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSAddonNodeSoundHandleExtra *>(BGSAddonNodeSoundHandleExtra *const &, unsigned int, BSIntToType<8>);
template BSTScatterTableDefaultHashPolicy<BGSAddonNodeSoundHandleExtra *>::BSTScatterTableDefaultHashPolicy();
template ConcreteFormFactory<BGSAddonNode, 97>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSAddonNode, 97, 41, 6>::ConcreteObjectFormFactory(char const *);
template BSTScatterTableDefaultHashPolicy<BGSAddonNodeSoundHandleExtra *>::~BSTScatterTableDefaultHashPolicy();
template ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSAddonNode, 97, 41, 6>::~ConcreteObjectFormFactory();
template NiPointer<BSParticleSystemManager>::operator BSParticleSystemManager *() const;
template TESForm * ConcreteFormFactory<BGSAddonNode, 97>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSAddonNode, 97>::GetFormID() const;
template char const * ConcreteFormFactory<BGSAddonNode, 97>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSAddonNode, 97, 41, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSAddonNode, 97, 41, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSAddonNode, 97, 41, 6>::GetObjectType() const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSAddonNodeSoundHandleExtra *>::Hash(BGSAddonNodeSoundHandleExtra *const &) const;
