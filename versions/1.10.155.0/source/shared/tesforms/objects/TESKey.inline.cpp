// The inline functions and templates of headers that the original's compiler wrote out for TESKey.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectMISC;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

template ConcreteFormFactory<TESKey, 47>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESKey, 47, 19, 1>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory<TESKey, 47>();
template ConcreteObjectFormFactory<TESKey, 47, 19, 1>::~ConcreteObjectFormFactory<TESKey, 47, 19, 1>();
template TESForm * ConcreteFormFactory<TESKey, 47>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESKey, 47>::GetFormID() const;
template char const * ConcreteFormFactory<TESKey, 47>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESKey, 47, 19, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESKey, 47, 19, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESKey, 47, 19, 1>::GetObjectType() const;
