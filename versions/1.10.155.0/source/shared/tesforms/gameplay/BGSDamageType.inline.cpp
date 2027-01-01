// The inline functions and templates of headers that the original's compiler wrote out for BGSDamageType.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESForm::InitItemT<MagicItem>(MagicItem *&, unsigned int &);
template bool TESForm::InitItemT<MagicItem>(MagicItem *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<MagicItem, TESForm::DefaultFormIDResolver<MagicItem>>(MagicItem *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSDamageType, 12>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory<BGSDamageType, 12>();
template ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::~ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>();
template MagicItem * TESForm::DefaultFormIDResolver<MagicItem>::operator()(unsigned int &);
template ENUM_FORM_ID ConcreteFormFactory<BGSDamageType, 12>::GetFormID() const;
template char const * ConcreteFormFactory<BGSDamageType, 12>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::GetObjectType() const;
