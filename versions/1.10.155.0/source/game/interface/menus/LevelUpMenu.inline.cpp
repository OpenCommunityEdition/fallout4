// The inline functions and templates of headers that the original's compiler wrote out for LevelUpMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyManager;
class __declspec(dllexport) BGSPerk;
class __declspec(dllexport) UIMessage;
class __declspec(dllexport) PlayerCharacter;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/levelupmenu.h"
#include "game/interface/pipboymanager.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsperk.h"

template BGSPerk * BSBetaDyncast<BGSPerk *, TESForm *>(TESForm *);
template void BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::ConstructItems<BGSPerk const *const &>(unsigned int, unsigned int, BGSPerk const *const &);
template unsigned int FindFirstGreaterEqualSorted<BGSPerk const *, ArrayQuickSortFunctor<BGSPerk const *>, BSTArrayHeapAllocator, BGSPerk const *>(BSTArray<BGSPerk const *, BSTArrayHeapAllocator> const &, BGSPerk const *const &, ArrayQuickSortFunctor<BGSPerk const *> const &);
template unsigned int FindFirstGreaterEqualSorted<BGSPerk const *, ArrayQuickSortFunctor<BGSPerk const *>, BSTArrayHeapAllocator, BGSPerk const *>(BSTArray<BGSPerk const *, BSTArrayHeapAllocator> const &, BGSPerk const *const &, ArrayQuickSortFunctor<BGSPerk const *> const &, bool &);
template void TESDataHandler::ForEachFormOfType<PerkAccumulatorFunc>(ENUM_FORM_ID, PerkAccumulatorFunc &);
template unsigned int SortedFind<BGSPerk const *, ArrayQuickSortFunctor<BGSPerk const *>, BSTArrayHeapAllocator, BGSPerk const *>(BSTArray<BGSPerk const *, BSTArrayHeapAllocator> const &, BGSPerk const *const &, ArrayQuickSortFunctor<BGSPerk const *> const &);
template unsigned int SortedFind<BGSPerk const *, BSTArrayHeapAllocator>(BSTArray<BGSPerk const *, BSTArrayHeapAllocator> const &, BGSPerk const *const &);
template unsigned int SortedInsert<BGSPerk const *, ArrayQuickSortFunctor<BGSPerk const *>, BSTArrayHeapAllocator>(BSTArray<BGSPerk const *, BSTArrayHeapAllocator> &, BGSPerk const *const &, ArrayQuickSortFunctor<BGSPerk const *> const &);
template unsigned int SortedInsert<BGSPerk const *, BSTArrayHeapAllocator>(BSTArray<BGSPerk const *, BSTArrayHeapAllocator> &, BGSPerk const *const &);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[26]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[26]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[31]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[31]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[43]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[43]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[14]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[14]);
template BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::BSTArray();
template TMenuFactory<LevelUpMenu, g_pLevelUpMenuNameA>::TMenuFactory(void (*)());
template BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSink<PerkAdded::Event>::~BSTEventSink();
template BGSPerk const *const & BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template int ArrayQuickSortFunctor<BGSPerk const *>::operator()(BGSPerk const *const &, BGSPerk const *const &) const;
template void BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<LevelUpMenu, g_pLevelUpMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSPerk const *const &);
template bool BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
