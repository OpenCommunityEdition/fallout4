// The inline functions and templates of headers that the original's compiler wrote out for TESObjectMISC.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

template ConcreteFormFactory<TESObjectMISC, 35>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory<TESObjectMISC, 35>();
template ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::~ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>();
template TESForm * ConcreteFormFactory<TESObjectMISC, 35>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESObjectMISC, 35>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectMISC, 35>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::GetObjectType() const;
