// The inline functions and templates of headers that the original's compiler wrote out for TESSoulGem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tessoulgem.h"

template bool TESForm::InitItemT<TESSoulGem>(TESSoulGem *&, unsigned int &);
template bool TESForm::InitItemT<TESSoulGem>(TESSoulGem *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESSoulGem, TESForm::DefaultFormIDResolver<TESSoulGem>>(TESSoulGem *&, unsigned int &, TESForm *);
template ConcreteFormFactory<TESSoulGem, 54>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory<TESSoulGem, 54>();
template ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::~ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>();
template TESSoulGem * TESForm::DefaultFormIDResolver<TESSoulGem>::operator()(unsigned int &);
template TESForm * ConcreteFormFactory<TESSoulGem, 54>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESSoulGem, 54>::GetFormID() const;
template char const * ConcreteFormFactory<TESSoulGem, 54>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::GetObjectType() const;
