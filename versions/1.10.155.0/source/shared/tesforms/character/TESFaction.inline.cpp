// The inline functions and templates of headers that the original's compiler wrote out for TESFaction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITimeStamp;
class __declspec(dllexport) TESFaction;

#include "bscore/bssimplelist.h"
#include "game/ai/aitimer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESForm::InitItemT<BGSOutfit>(BGSOutfit *&, unsigned int &);
template bool TESForm::InitItemT<BGSOutfit>(BGSOutfit *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSOutfit, TESForm::DefaultFormIDResolver<BGSOutfit>>(BGSOutfit *&, unsigned int &, TESForm *);
template BSSimpleList<RANK_DATA *>::BSSimpleList(RANK_DATA *const &);
template BSSimpleList<RANK_DATA *>::BSSimpleList<RANK_DATA *>();
template ConcreteFormFactory<TESFaction, 14>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<RANK_DATA *>::~BSSimpleList<RANK_DATA *>();
template ConcreteFormFactory<TESFaction, 14>::~ConcreteFormFactory<TESFaction, 14>();
template ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::~ConcreteObjectFormFactory<TESFaction, 14, 53, 5>();
template BGSOutfit * TESForm::DefaultFormIDResolver<BGSOutfit>::operator()(unsigned int &);
template void BSSimpleList<RANK_DATA *>::AddHead(RANK_DATA *const &, BSSimpleList<RANK_DATA *> * (*)(RANK_DATA *, void *), void *);
template void BSSimpleList<RANK_DATA *>::AddTail(RANK_DATA *const &, BSSimpleList<RANK_DATA *> * (*)(RANK_DATA *, void *), void *);
template TESForm * ConcreteFormFactory<TESFaction, 14>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESFaction, 14>::GetFormID() const;
template char const * ConcreteFormFactory<TESFaction, 14>::GetFormName() const;
template RANK_DATA *const & BSSimpleList<RANK_DATA *>::GetItem() const;
template BSSimpleList<RANK_DATA *> * BSSimpleList<RANK_DATA *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::GetObjectType() const;
template bool BSSimpleList<RANK_DATA *>::IsEmpty() const;
