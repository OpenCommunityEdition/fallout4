// The inline functions and templates of headers that the original's compiler wrote out for BGSComponent.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSCraftingUseSound;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgscraftingusesound.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

template bool TESFile::GetChunkFormID<TESGlobal>(TESGlobal *&);
template bool TESFile::GetChunkFormID<TESObjectMISC>(TESObjectMISC *&);
template bool TESForm::InitItemT<TESGlobal>(TESGlobal *&, unsigned int &);
template bool TESForm::InitItemT<TESObjectMISC>(TESObjectMISC *&, unsigned int &);
template bool TESForm::InitItemT<TESObjectMISC>(TESObjectMISC *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESObjectMISC, TESForm::DefaultFormIDResolver<TESObjectMISC>>(TESObjectMISC *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSComponent, 8>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSComponent, 8, 109, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSComponent, 8>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSComponent, 8, 109, 4>::~ConcreteObjectFormFactory();
template TESObjectMISC * TESForm::DefaultFormIDResolver<TESObjectMISC>::operator()(unsigned int &);
template TESForm * ConcreteFormFactory<BGSComponent, 8>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSComponent, 8>::GetFormID() const;
template char const * ConcreteFormFactory<BGSComponent, 8>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSComponent, 8, 109, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSComponent, 8, 109, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSComponent, 8, 109, 4>::GetObjectType() const;
