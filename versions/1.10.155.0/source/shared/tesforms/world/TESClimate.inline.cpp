// The inline functions and templates of headers that the original's compiler wrote out for TESClimate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/tesclimate.h"

template ConcreteFormFactory<TESClimate, 58>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESClimate, 58>::~ConcreteFormFactory<TESClimate, 58>();
template ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::~ConcreteObjectFormFactory<TESClimate, 58, 56, 7>();
template TESForm * ConcreteFormFactory<TESClimate, 58>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESClimate, 58>::GetFormID() const;
template char const * ConcreteFormFactory<TESClimate, 58>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::GetObjectType() const;
