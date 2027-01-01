// The inline functions and templates of headers that the original's compiler wrote out for TESGrass.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESGrass;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesgrass.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESGrass, 39>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESGrass, 39, 9, 3>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory<TESGrass, 39>();
template ConcreteObjectFormFactory<TESGrass, 39, 9, 3>::~ConcreteObjectFormFactory<TESGrass, 39, 9, 3>();
template TESForm * ConcreteFormFactory<TESGrass, 39>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESGrass, 39>::GetFormID() const;
template char const * ConcreteFormFactory<TESGrass, 39>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESGrass, 39, 9, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESGrass, 39, 9, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESGrass, 39, 9, 3>::GetObjectType() const;
