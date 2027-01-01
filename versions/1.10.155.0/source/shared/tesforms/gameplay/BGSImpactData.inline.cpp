// The inline functions and templates of headers that the original's compiler wrote out for BGSImpactData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DecalData;
class __declspec(dllexport) BGSImpactData;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/decaldata.h"
#include "shared/tesforms/objects/bgshazard.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESForm::InitItemT<BGSHazard>(BGSHazard *&, unsigned int &);
template bool TESForm::InitItemT<BGSHazard>(BGSHazard *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSHazard, TESForm::DefaultFormIDResolver<BGSHazard>>(BGSHazard *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSImpactData, 103>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory<BGSImpactData, 103>();
template ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::~ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>();
template BGSHazard * TESForm::DefaultFormIDResolver<BGSHazard>::operator()(unsigned int &);
template TESForm * ConcreteFormFactory<BGSImpactData, 103>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSImpactData, 103>::GetFormID() const;
template char const * ConcreteFormFactory<BGSImpactData, 103>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::GetObjectType() const;
