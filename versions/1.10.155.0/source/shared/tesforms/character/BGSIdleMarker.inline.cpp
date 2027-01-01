// The inline functions and templates of headers that the original's compiler wrote out for BGSIdleMarker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSIdleCollection;
class __declspec(dllexport) BGSIdleMarker;

#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsidlemarker.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSIdleMarker, 49>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSIdleMarker, 49>::~ConcreteFormFactory<BGSIdleMarker, 49>();
template ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>::~ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>();
template TESForm * ConcreteFormFactory<BGSIdleMarker, 49>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSIdleMarker, 49>::GetFormID() const;
template char const * ConcreteFormFactory<BGSIdleMarker, 49>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>::GetObjectType() const;
