// The inline functions and templates of headers that the original's compiler wrote out for TESLandTexture.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSTextureSet;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bssimplelist.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/tesgrass.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/teslandtexture.h"

template BSSimpleList<TESGrass *>::BSSimpleList(TESGrass *const &);
template BSSimpleList<TESGrass *>::BSSimpleList();
template ConcreteFormFactory<TESLandTexture, 23>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<TESGrass *>::~BSSimpleList();
template ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::~ConcreteObjectFormFactory();
template void BSSimpleList<TESGrass *>::AddHead(TESGrass *const &, BSSimpleList<TESGrass *> * (*)(TESGrass *, void *), void *);
template void BSSimpleList<TESGrass *>::AddTail(TESGrass *const &, BSSimpleList<TESGrass *> * (*)(TESGrass *, void *), void *);
template ENUM_FORM_ID ConcreteFormFactory<TESLandTexture, 23>::GetFormID() const;
template char const * ConcreteFormFactory<TESLandTexture, 23>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::GetObjectType() const;
template bool BSSimpleList<TESGrass *>::IsInList(TESGrass *const &) const;
template void BSSimpleList<TESGrass *>::SetItem(TESGrass *const &);

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<TESLandTexture, 23>::Create();
#endif
