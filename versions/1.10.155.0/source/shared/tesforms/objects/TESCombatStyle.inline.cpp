// The inline functions and templates of headers that the original's compiler wrote out for TESCombatStyle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESCombatStyle;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESCombatStyle, 83>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory<TESCombatStyle, 83>();
template ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::~ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>();
template TESForm * ConcreteFormFactory<TESCombatStyle, 83>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESCombatStyle, 83>::GetFormID() const;
template char const * ConcreteFormFactory<TESCombatStyle, 83>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESCombatStyle, 83, 25, 4>::GetObjectType() const;
