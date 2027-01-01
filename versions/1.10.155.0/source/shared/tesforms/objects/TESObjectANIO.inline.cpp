// The inline functions and templates of headers that the original's compiler wrote out for TESObjectANIO.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectANIO;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectanio.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESObjectANIO, 86>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory<TESObjectANIO, 86>();
template ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>::~ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>();
template TESForm * ConcreteFormFactory<TESObjectANIO, 86>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESObjectANIO, 86>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectANIO, 86>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>::GetObjectType() const;
