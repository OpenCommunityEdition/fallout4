// The inline functions and templates of headers that the original's compiler wrote out for BGSBodyPartData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSBodyPart;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSBodyPartData, 96>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSBodyPartData, 96>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<BGSBodyPartData, 96>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSBodyPartData, 96>::GetFormID() const;
template char const * ConcreteFormFactory<BGSBodyPartData, 96>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>::GetObjectType() const;
