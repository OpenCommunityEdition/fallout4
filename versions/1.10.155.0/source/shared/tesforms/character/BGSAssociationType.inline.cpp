// The inline functions and templates of headers that the original's compiler wrote out for BGSAssociationType.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsassociationtype.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSAssociationType, 127>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSAssociationType, 127, 82, 5>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSAssociationType, 127>::~ConcreteFormFactory<BGSAssociationType, 127>();
template ConcreteObjectFormFactory<BGSAssociationType, 127, 82, 5>::~ConcreteObjectFormFactory<BGSAssociationType, 127, 82, 5>();
template TESForm * ConcreteFormFactory<BGSAssociationType, 127>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSAssociationType, 127>::GetFormID() const;
template char const * ConcreteFormFactory<BGSAssociationType, 127>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSAssociationType, 127, 82, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSAssociationType, 127, 82, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSAssociationType, 127, 82, 5>::GetObjectType() const;
