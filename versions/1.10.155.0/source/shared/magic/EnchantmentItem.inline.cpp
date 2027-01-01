// The inline functions and templates of headers that the original's compiler wrote out for EnchantmentItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSMod { namespace Property { class __declspec(dllexport) Mod; } }
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) TESObjectWEAP;

#include "bscore/bstarray.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><MagicSystem::CastingType>(MagicSystem::CastingType &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><MagicSystem::Delivery>(MagicSystem::Delivery &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><MagicSystem::SpellType>(MagicSystem::SpellType &) const;
template bool TESForm::InitItemT<BGSListForm>(BGSListForm *&, unsigned int &);
template bool TESForm::InitItemT<BGSListForm>(BGSListForm *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSListForm, TESForm::DefaultFormIDResolver<BGSListForm>>(BGSListForm *&, unsigned int &, TESForm *);
template EffectItem *const & BSTArray<EffectItem *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSListForm * TESForm::DefaultFormIDResolver<BGSListForm>::operator()(unsigned int &);
