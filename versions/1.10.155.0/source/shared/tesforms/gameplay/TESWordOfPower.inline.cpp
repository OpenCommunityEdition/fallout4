// The inline functions and templates of headers that the original's compiler wrote out for TESWordOfPower.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/teswordofpower.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESWordOfPower, 122>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESWordOfPower, 122>::~ConcreteFormFactory<TESWordOfPower, 122>();
template ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>::~ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>();
template ENUM_FORM_ID ConcreteFormFactory<TESWordOfPower, 122>::GetFormID() const;
template char const * ConcreteFormFactory<TESWordOfPower, 122>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>::GetObjectType() const;

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<TESWordOfPower, 122>::Create();
#endif
