// The inline functions and templates of headers that the original's compiler wrote out for BGSTerminal.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PlayerCharacter;
struct __declspec(dllexport) REFR_LOCK;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) ExtraLock;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool TESForm::InitItemT<BGSNote>(BGSNote *&, unsigned int &);
template bool TESForm::InitItemT<BGSNote>(BGSNote *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSTerminal>(BGSTerminal *&, unsigned int &);
template bool TESForm::InitItemTT<BGSNote, TESForm::DefaultFormIDResolver<BGSNote>>(BGSNote *&, unsigned int &, TESForm *);
template BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSTerminal::BodyTextItem>::BSTArrayConstIterator(BGSTerminal::BodyTextItem const *);
template BSTArrayConstIterator<BGSTerminal::MenuItem>::BSTArrayConstIterator(BGSTerminal::MenuItem const *);
template BSTArrayIterator<BGSTerminal::BodyTextItem>::BSTArrayIterator(BGSTerminal::BodyTextItem *);
template BSTArrayIterator<BGSTerminal::MenuItem>::BSTArrayIterator(BGSTerminal::MenuItem *);
template ConcreteFormFactory<BGSTerminal, 55>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::ConcreteObjectFormFactory(char const *);
template BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSTerminal::BodyTextItem>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSTerminal::MenuItem>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSTerminal::BodyTextItem>::~BSTArrayIterator();
template BSTArrayIterator<BGSTerminal::MenuItem>::~BSTArrayIterator();
template ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::~ConcreteObjectFormFactory();
template bool BSTArrayConstIterator<BGSTerminal::BodyTextItem>::operator!=(BSTArrayConstIterator<BGSTerminal::BodyTextItem> const &) const;
template bool BSTArrayConstIterator<BGSTerminal::MenuItem>::operator!=(BSTArrayConstIterator<BGSTerminal::MenuItem> const &) const;
template BGSTerminal::BodyTextItem & BSTArrayIterator<BGSTerminal::BodyTextItem>::operator*() const;
template BGSTerminal::MenuItem & BSTArrayIterator<BGSTerminal::MenuItem>::operator*() const;
template BSTArrayIterator<BGSTerminal::BodyTextItem> & BSTArrayIterator<BGSTerminal::BodyTextItem>::operator++();
template BSTArrayIterator<BGSTerminal::MenuItem> & BSTArrayIterator<BGSTerminal::MenuItem>::operator++();
template BGSNote * TESForm::DefaultFormIDResolver<BGSNote>::operator()(unsigned int &);
template unsigned int BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template TESForm * ConcreteFormFactory<BGSTerminal, 55>::Create();
template void BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<TESTexture * (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::GetDisplayImage>;
template ENUM_FORM_ID ConcreteFormFactory<BGSTerminal, 55>::GetFormID() const;
template char const * ConcreteFormFactory<BGSTerminal, 55>::GetFormName() const;
template struct Emit<BGSNote * (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::GetHolotape>;
template BGSTerminal::BodyTextItem & BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::GetLast();
template BGSTerminal::MenuItem & BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>::GetLast();
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::GetObjectType() const;
template struct Emit<BGSTerminal * (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::GetSubMenu>;
template struct Emit<bool (BGSTerminal::MenuItem::*)(BGSTerminal::MenuItem::Flag) const, &BGSTerminal::MenuItem::IsFlagSet>;
template struct Emit<bool (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::QResultIsHolotape>;
template struct Emit<bool (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::QResultIsImage>;
template struct Emit<bool (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::QResultIsSubmenu>;
template struct Emit<bool (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::QResultIsText>;
template bool BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template struct Emit<void (BGSTerminal::MenuItem::*)(BGSTerminal::MenuItem::Flag, bool), &BGSTerminal::MenuItem::SetFlag>;
template BSTArrayIterator<BGSTerminal::BodyTextItem> BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSTerminal::MenuItem> BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSTerminal::BodyTextItem> BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSTerminal::MenuItem> BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSTerminal::BodyTextItem(); }
#pragma inline_depth()
