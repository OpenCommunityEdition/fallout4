// The inline functions and templates of headers that the original's compiler wrote out for TESEyes.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/teseyes.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESEyes, 16>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESEyes, 16, 51, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESEyes, 16>::~ConcreteFormFactory<TESEyes, 16>();
template ConcreteObjectFormFactory<TESEyes, 16, 51, 9>::~ConcreteObjectFormFactory<TESEyes, 16, 51, 9>();
template TESForm * ConcreteFormFactory<TESEyes, 16>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESEyes, 16>::GetFormID() const;
template char const * ConcreteFormFactory<TESEyes, 16>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESEyes, 16, 51, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESEyes, 16, 51, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESEyes, 16, 51, 9>::GetObjectType() const;
