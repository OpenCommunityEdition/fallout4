// The inline functions and templates of headers that the original's compiler wrote out for BGSLocationRefType.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSKeyword;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgslocationreftype.h"

template ConcreteFormFactory<BGSLocationRefType, 5>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory<BGSLocationRefType, 5>();
template ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>::~ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>();
template ENUM_FORM_ID ConcreteFormFactory<BGSLocationRefType, 5>::GetFormID() const;
template char const * ConcreteFormFactory<BGSLocationRefType, 5>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>::GetObjectType() const;
