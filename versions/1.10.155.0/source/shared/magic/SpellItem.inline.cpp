// The inline functions and templates of headers that the original's compiler wrote out for SpellItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) SpellItem;
class __declspec(dllexport) BGSEquipSlot;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool TESFile::GetChunkDataStructStream<SpellItem::Data>(SpellItem::Data &);
template ConcreteFormFactory<SpellItem, 25>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::~ConcreteObjectFormFactory();
template struct Emit<SpellItem::Data & (SpellItem::Data::*)(const SpellItem::Data &), &SpellItem::Data::operator=>;
template TESForm * ConcreteFormFactory<SpellItem, 25>::Create();
template ENUM_FORM_ID ConcreteFormFactory<SpellItem, 25>::GetFormID() const;
template char const * ConcreteFormFactory<SpellItem, 25>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::GetObjectType() const;
template struct Emit<void (SpellItem::Data::*)(), &SpellItem::Data::Initialize>;
template struct Emit<BGSPerk * (SpellItem::Data::*)() const, &SpellItem::Data::QCastingPerk>;
template struct Emit<MagicSystem::CastingType (SpellItem::Data::*)() const, &SpellItem::Data::QCastingType>;
template struct Emit<float (SpellItem::Data::*)() const, &SpellItem::Data::QChargeTime>;
template struct Emit<float (SpellItem::Data::*)() const, &SpellItem::Data::QRange>;
template struct Emit<MagicSystem::SpellType (SpellItem::Data::*)() const, &SpellItem::Data::QSpellType>;
template struct Emit<void (SpellItem::Data::*)(BGSPerk *), &SpellItem::Data::SetCastingPerk>;
template struct Emit<void (SpellItem::Data::*)(MagicSystem::CastingType), &SpellItem::Data::SetCastingType>;
template struct Emit<void (SpellItem::Data::*)(MagicSystem::Delivery), &SpellItem::Data::SetDelivery>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) SpellItem::Data(); }
#pragma inline_depth()
