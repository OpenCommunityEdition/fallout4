// The inline functions and templates of headers that the original's compiler wrote out for AlchemyItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IFormFactory;
class __declspec(dllexport) TESBoundObject;
class __declspec(dllexport) TESObject;
class __declspec(dllexport) AlchemyItem;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BGSDefaultObjectManager;
class __declspec(dllexport) BGSEquipType;
class __declspec(dllexport) TESTexture;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSModelMaterialSwap;
class __declspec(dllexport) BGSPickupPutdownSounds;

#include <new>
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><int>(int &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><float>(float &) const;
template bool TESFile::GetChunkDataStructStream<AlchemyItem::Data>(AlchemyItem::Data &);
template bool TESFile::GetChunkFormID<BGSSoundDescriptorForm>(BGSSoundDescriptorForm *&);
template bool TESForm::InitItemT<SpellItem>(SpellItem *&, unsigned int &);
template bool TESForm::InitItemT<SpellItem>(SpellItem *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<SpellItem, TESForm::DefaultFormIDResolver<SpellItem>>(SpellItem *&, unsigned int &, TESForm *);
template ConcreteFormFactory<AlchemyItem, 48>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::~ConcreteObjectFormFactory();
template struct Emit<AlchemyItem::Data & (AlchemyItem::Data::*)(const AlchemyItem::Data &), &AlchemyItem::Data::operator=>;
template struct Emit<MagicItem::Data & (MagicItem::Data::*)(const MagicItem::Data &), &MagicItem::Data::operator=>;
template SpellItem * TESForm::DefaultFormIDResolver<SpellItem>::operator()(unsigned int &);
template TESForm * ConcreteFormFactory<AlchemyItem, 48>::Create();
template ENUM_FORM_ID ConcreteFormFactory<AlchemyItem, 48>::GetFormID() const;
template char const * ConcreteFormFactory<AlchemyItem, 48>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::GetObjectType() const;
template struct Emit<void (AlchemyItem::Data::*)(), &AlchemyItem::Data::Initialize>;
template struct Emit<void (MagicItem::Data::*)(), &MagicItem::Data::Initialize>;
template struct Emit<bool (MagicItem::Data::*)(unsigned int) const, &MagicItem::Data::IsFlagSet>;
template struct Emit<void (AlchemyItem::Data::*)(TESFile &), &AlchemyItem::Data::LoadAddictionName>;
template struct Emit<unsigned __int64 (MagicItem::Data::*)() const, &MagicItem::Data::NumFlagsAvailable>;
template struct Emit<SpellItem * (AlchemyItem::Data::*)() const, &AlchemyItem::Data::QAddictionItem>;
template struct Emit<BGSSoundDescriptorForm * (AlchemyItem::Data::*)() const, &AlchemyItem::Data::QConsumptionSound>;
template ActorValue & BSTSingletonImplicit<ActorValue>::QInstance();
template BGSDefaultObjectManager & BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
template struct Emit<void (AlchemyItem::Data::*)(SpellItem *), &AlchemyItem::Data::SetAddictionItem>;
template struct Emit<void (AlchemyItem::Data::*)(BGSSoundDescriptorForm *), &AlchemyItem::Data::SetConsumptionSound>;
template struct Emit<void (MagicItem::Data::*)(int), &MagicItem::Data::SetCostOverride>;
template struct Emit<void (MagicItem::Data::*)(unsigned int), &MagicItem::Data::SetFlags>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) AlchemyItem::Data(); }
void EmitCall2(void *p) { ::new (p) MagicItem::Data(); }
#pragma inline_depth()
