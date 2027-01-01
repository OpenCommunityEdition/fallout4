// The inline functions and templates of headers that the original's compiler wrote out for BGSVoiceType.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSVoiceType, 101>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSVoiceType, 101, 48, 5>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSVoiceType, 101>::~ConcreteFormFactory<BGSVoiceType, 101>();
template ConcreteObjectFormFactory<BGSVoiceType, 101, 48, 5>::~ConcreteObjectFormFactory<BGSVoiceType, 101, 48, 5>();
template ENUM_FORM_ID ConcreteFormFactory<BGSVoiceType, 101>::GetFormID() const;
template char const * ConcreteFormFactory<BGSVoiceType, 101>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSVoiceType, 101, 48, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSVoiceType, 101, 48, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSVoiceType, 101, 48, 5>::GetObjectType() const;
