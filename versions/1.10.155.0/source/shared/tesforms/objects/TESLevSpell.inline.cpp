// The inline functions and templates of headers that the original's compiler wrote out for TESLevSpell.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/teslevspell.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESLevSpell, 85>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory<TESLevSpell, 85>();
template ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::~ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>();
template ENUM_FORM_ID ConcreteFormFactory<TESLevSpell, 85>::GetFormID() const;
template char const * ConcreteFormFactory<TESLevSpell, 85>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::GetObjectType() const;
