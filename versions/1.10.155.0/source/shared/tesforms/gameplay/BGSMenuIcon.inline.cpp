// The inline functions and templates of headers that the original's compiler wrote out for BGSMenuIcon.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmenuicon.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSMenuIcon, 10>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSMenuIcon, 10, 37, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSMenuIcon, 10>::~ConcreteFormFactory<BGSMenuIcon, 10>();
template ConcreteObjectFormFactory<BGSMenuIcon, 10, 37, 9>::~ConcreteObjectFormFactory<BGSMenuIcon, 10, 37, 9>();
template ENUM_FORM_ID ConcreteFormFactory<BGSMenuIcon, 10>::GetFormID() const;
template char const * ConcreteFormFactory<BGSMenuIcon, 10>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSMenuIcon, 10, 37, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSMenuIcon, 10, 37, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSMenuIcon, 10, 37, 9>::GetObjectType() const;
