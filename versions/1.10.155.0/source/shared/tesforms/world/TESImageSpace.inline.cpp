// The inline functions and templates of headers that the original's compiler wrote out for TESImageSpace.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/tesimagespace.h"

template ConcreteFormFactory<TESImageSpace, 92>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory<TESImageSpace, 92>();
template ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>::~ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>();
template TESForm * ConcreteFormFactory<TESImageSpace, 92>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESImageSpace, 92>::GetFormID() const;
template char const * ConcreteFormFactory<TESImageSpace, 92>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>::GetObjectType() const;
