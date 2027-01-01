// The inline functions and templates of headers that the original's compiler wrote out for TESGlobal.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESGlobal;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESGlobal, 11>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESGlobal, 11, 58, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESGlobal, 11>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESGlobal, 11, 58, 4>::~ConcreteObjectFormFactory();
template ENUM_FORM_ID ConcreteFormFactory<TESGlobal, 11>::GetFormID() const;
template char const * ConcreteFormFactory<TESGlobal, 11>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESGlobal, 11, 58, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESGlobal, 11, 58, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESGlobal, 11, 58, 4>::GetObjectType() const;
