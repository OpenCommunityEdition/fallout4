// The inline functions and templates of headers that the original's compiler wrote out for BGSDamageType.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/gameplay/bgsdamagetype.local.h"
#endif

template bool TESForm::InitItemT<MagicItem>(MagicItem *&, unsigned int &);
template bool TESForm::InitItemT<MagicItem>(MagicItem *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<MagicItem, TESForm::DefaultFormIDResolver<MagicItem>>(MagicItem *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSDamageType, 12>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::~ConcreteObjectFormFactory();
template MagicItem * TESForm::DefaultFormIDResolver<MagicItem>::operator()(unsigned int &);
template ENUM_FORM_ID ConcreteFormFactory<BGSDamageType, 12>::GetFormID() const;
template char const * ConcreteFormFactory<BGSDamageType, 12>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::GetObjectType() const;

#ifdef BETAVERSION
template bool TESFile::GetChunkDataStructStream<BGSDamageType::Data>(BGSDamageType::Data &);
template bool TESFile::GetChunkDataStructStream<OLD_Data>(OLD_Data &);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSDamageType::Data(); }
#pragma inline_depth()
