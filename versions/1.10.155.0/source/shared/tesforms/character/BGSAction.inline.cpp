// The inline functions and templates of headers that the original's compiler wrote out for BGSAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSAction, 6>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSAction, 6, 76, 0>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSAction, 6>::~ConcreteFormFactory<BGSAction, 6>();
template ConcreteObjectFormFactory<BGSAction, 6, 76, 0>::~ConcreteObjectFormFactory<BGSAction, 6, 76, 0>();
template ENUM_FORM_ID ConcreteFormFactory<BGSAction, 6>::GetFormID() const;
template char const * ConcreteFormFactory<BGSAction, 6>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSAction, 6, 76, 0>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSAction, 6, 76, 0>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSAction, 6, 76, 0>::GetObjectType() const;
