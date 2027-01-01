// The inline functions and templates of headers that the original's compiler wrote out for BGSScene.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSNumericIDIndex;
struct __declspec(dllexport) FOVDATA;
namespace REFREventCallbacks { class __declspec(dllexport) IEventCallbackFactory; }
class __declspec(dllexport) BGSSceneActionDialogue;
class __declspec(dllexport) BGSScenePhase;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSScene;
class __declspec(dllexport) BGSSceneActionConversationBase;
class __declspec(dllexport) BGSSceneAction;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) MenuTopicManager;
class __declspec(dllexport) BGSSceneActionStartScene;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSBaseAlias;
class __declspec(dllexport) BGSSceneActionRadio;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/dialogue/menutopic.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsscene.local.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"
#include "shared/tesforms/character/bgssceneactiondialogue.h"
#include "shared/tesforms/character/bgssceneactionradio.h"
#include "shared/tesforms/character/bgssceneactionstartscene.h"
#include "shared/tesforms/character/bgsscenephase.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(SceneResultsCallBack *);
template unsigned int BSTArray<unsigned int, BSTArrayHeapAllocator>::Add<int>(int);
template unsigned int BSCRC32::CRC<BGSSceneActionDialogue *>(BGSSceneActionDialogue *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSSceneActionDialogue *>(BGSSceneActionDialogue *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<BGSScene const *>(BGSScene const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSScene const *>(BGSScene const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ConstructItems<BGSSceneAction *const &>(unsigned int, unsigned int, BGSSceneAction *const &);
template void BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::ConstructItems<BGSScenePhase *const &>(unsigned int, unsigned int, BGSScenePhase *const &);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::ConstructItems<int>(unsigned int, unsigned int, int);
template unsigned int Find<BGSSceneAction *, bool (BGSSceneAction *, unsigned int), BSTArrayHeapAllocator, unsigned int>(BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, bool (&)(BGSSceneAction *, unsigned int));
template unsigned int Find<BGSSceneAction *, ArrayEqualFunctor<BGSSceneAction *, BGSSceneAction *>, BSTArrayHeapAllocator, BGSSceneAction *>(BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> const &, BGSSceneAction *const &, unsigned int, ArrayEqualFunctor<BGSSceneAction *, BGSSceneAction *> const &);
template unsigned int Find<BGSSceneAction *, BSTArrayHeapAllocator, BGSSceneAction *>(BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> const &, BGSSceneAction *const &);
template unsigned int Find<BGSScenePhase *, ArrayEqualFunctor<BGSScenePhase *, BGSScenePhase *>, BSTArrayHeapAllocator, BGSScenePhase *>(BSTArray<BGSScenePhase *, BSTArrayHeapAllocator> const &, BGSScenePhase *const &, unsigned int, ArrayEqualFunctor<BGSScenePhase *, BGSScenePhase *> const &);
template unsigned int Find<BGSScenePhase *, BSTArrayHeapAllocator, BGSScenePhase *>(BSTArray<BGSScenePhase *, BSTArrayHeapAllocator> const &, BGSScenePhase *const &);
template BSContainer::ForEachResult BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach<BGSScene::AddorRemoveSceneOnActorsFunctor>(BGSScene::AddorRemoveSceneOnActorsFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::AllowFaceTargetFunctor>(BGSScene::AllowFaceTargetFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<CalculateDialogueActionPlayerFOVFunctor>(CalculateDialogueActionPlayerFOVFunctor &);
template BSContainer::ForEachResult BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach<BGSScene::CanActorsRunSceneFunctor>(BGSScene::CanActorsRunSceneFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<CompleteReferenceCurrentActionFunctor>(CompleteReferenceCurrentActionFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::DisplaySpeechChallengeFunctor>(BGSScene::DisplaySpeechChallengeFunctor &);
template BSContainer::ForEachResult BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach<BGSScene::FindCenterPointFunctor>(BGSScene::FindCenterPointFunctor &) const;
template BSContainer::ForEachResult BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach<BGSScene::IsDialogueWaitFunctor>(BGSScene::IsDialogueWaitFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::SetCurrentActionCompleteFunctor>(BGSScene::SetCurrentActionCompleteFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::SetInputActionsFunctor>(BGSScene::SetInputActionsFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::SetSoundForRadioActionFunctor>(BGSScene::SetSoundForRadioActionFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::StopAllActionsFunctor>(BGSScene::StopAllActionsFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::UpdateCurrentPhaseActionsFunctor>(BGSScene::UpdateCurrentPhaseActionsFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSKeywordForm *>(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene const *const &, BGSKeywordForm *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<FOVDATA>(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSSceneActionDialogue *const &, FOVDATA &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<SCENE_QUESTSTAGEDATA>(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene const *const &, SCENE_QUESTSTAGEDATA &) const;
template bool TESFile::GetChunkDataStruct<SCENE_QUESTSTAGEDATA>(SCENE_QUESTSTAGEDATA &);
template bool TESForm::InitItemT<BGSScene>(BGSScene *&, unsigned int &);
template bool TESForm::InitItemT<BGSScene>(BGSScene *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSScene, TESForm::DefaultFormIDResolver<BGSScene>>(BGSScene *&, unsigned int &, TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSScene *const &, float const &)>(void (&)(BGSScene *const &, float const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSScene const *const &, BGSKeywordForm *const &)>(void (&)(BGSScene const *const &, BGSKeywordForm *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSScene const *const &, SCENE_QUESTSTAGEDATA const &)>(void (&)(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene *const &, float const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene const *const &, BGSKeywordForm *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene const *const &, SCENE_QUESTSTAGEDATA const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSScene *const &, float const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSScene const *const &, BGSKeywordForm *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSSceneAction *>::BSTArrayConstIterator(BGSSceneAction *const *);
template BSTArrayConstIterator<BGSScenePhase *>::BSTArrayConstIterator(BGSScenePhase *const *);
template BSTArrayIterator<BGSSceneAction *>::BSTArrayIterator(BGSSceneAction **);
template BSTArrayIterator<BGSScenePhase *>::BSTArrayIterator(BGSScenePhase **);
template BSTDefaultScatterTable<BGSScene *, float>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>::BSTDefaultScatterTable();
template BSTHashMap<BGSScene *, float, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BGSScene const *, BGSKeywordForm *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::BSTHashMapBase();
template BSTScatterTable<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSScene *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BGSScene const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSScene *, float>::BSTScatterTableDefaultKVStorage(BGSScene *const &, float const &);
template BSTScatterTableDefaultKVStorage<BGSScene const *, BGSKeywordForm *>::BSTScatterTableDefaultKVStorage(BGSScene const *const &, BGSKeywordForm *const &);
template BSTScatterTableDefaultKVStorage<BGSScene const *, SCENE_QUESTSTAGEDATA>::BSTScatterTableDefaultKVStorage(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *, BGSScene *const &, float const &);
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *, BGSScene const *const &, BGSKeywordForm *const &);
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *, BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template REFREventCallbacks::ConcreteEventCallbackFactory<SceneResultsCallBack>::ConcreteEventCallbackFactory(char const *);
template ConcreteFormFactory<BGSScene, 126>::ConcreteFormFactory(char const *);
template NiTFlags<unsigned int, BGSScene>::NiTFlags();
template BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSSceneAction *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSScenePhase *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSSceneAction *>::~BSTArrayIterator();
template BSTArrayIterator<BGSScenePhase *>::~BSTArrayIterator();
template BSTDefaultScatterTable<BGSScene *, float>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>::~BSTDefaultScatterTable();
template BSTHashMap<BGSScene *, float, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BGSScene const *, BGSKeywordForm *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::~BSTHashMapBase();
template BSTScatterTable<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSScene *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BGSScene const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template REFREventCallbacks::ConcreteEventCallbackFactory<SceneResultsCallBack>::~ConcreteEventCallbackFactory();
template ConcreteFormFactory<BGSScene, 126>::~ConcreteFormFactory();
template BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount> &&);
template NiTFlags<unsigned int, BGSScene> & NiTFlags<unsigned int, BGSScene>::operator=(unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BGSKeywordForm *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(SCENE_QUESTSTAGEDATA const &);
template bool BSTArrayConstIterator<BGSSceneAction *>::operator!=(BSTArrayConstIterator<BGSSceneAction *> const &) const;
template bool BSTArrayConstIterator<BGSScenePhase *>::operator!=(BSTArrayConstIterator<BGSScenePhase *> const &) const;
template BGSSceneAction *& BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSSceneAction *const & BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSScenePhase *& BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSSceneAction *const & BSTArrayConstIterator<BGSSceneAction *>::operator*() const;
template BGSSceneAction *& BSTArrayIterator<BGSSceneAction *>::operator*() const;
template BGSScenePhase *& BSTArrayIterator<BGSScenePhase *>::operator*() const;
template BSTArrayConstIterator<BGSSceneAction *> & BSTArrayConstIterator<BGSSceneAction *>::operator++();
template BSTArrayIterator<BGSSceneAction *> & BSTArrayIterator<BGSSceneAction *>::operator++();
template BSTArrayIterator<BGSScenePhase *> & BSTArrayIterator<BGSScenePhase *>::operator++();
template bool ArrayEqualFunctor<BGSSceneAction *, BGSSceneAction *>::operator()(BGSSceneAction *const &, BGSSceneAction *const &) const;
template bool ArrayEqualFunctor<BGSScenePhase *, BGSScenePhase *>::operator()(BGSScenePhase *const &, BGSScenePhase *const &) const;
template BGSScene * TESForm::DefaultFormIDResolver<BGSScene>::operator()(unsigned int &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BGSScene *const &, float const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BGSScene const *const &, BGSKeywordForm *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &) const;
template unsigned int BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::Add(BGSSceneAction *const &);
template unsigned int BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::Add(BGSScenePhase *const &);
template unsigned int BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *, BGSScene *const &, float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *, BGSScene const *const &, BGSKeywordForm *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *, BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template TESForm * ConcreteFormFactory<BGSScene, 126>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSScenePhase *const & BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSSceneActionDialogue *, FOVDATA, BSTDefaultScatterTable<BGSSceneActionDialogue *, FOVDATA>>>::GetAt(BGSSceneActionDialogue *const &, FOVDATA &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::GetAt(BGSScene const *const &, BGSKeywordForm *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::GetAt(BGSScene const *const &, SCENE_QUESTSTAGEDATA &) const;
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSSceneActionDialogue *const &) const;
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene const *const &) const;
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSSceneActionDialogue *const &, FOVDATA &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSScene const *const &, BGSKeywordForm *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSScene const *const &, SCENE_QUESTSTAGEDATA &) const;
template char const * REFREventCallbacks::ConcreteEventCallbackFactory<SceneResultsCallBack>::GetCallbackType() const;
template ENUM_FORM_ID ConcreteFormFactory<BGSScene, 126>::GetFormID() const;
template char const * ConcreteFormFactory<BGSScene, 126>::GetFormName() const;
template BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *);
template REFREventCallbacks::IEventCallbackFactory * REFREventCallbacks::ConcreteEventCallbackFactory<SceneResultsCallBack>::GetNext() const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>::Hash(BGSSceneActionDialogue *const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSScene const *>::Hash(BGSScene const *const &) const;
template BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSScenePhase *const &);
template bool BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSScene *const &, float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSScene const *const &, BGSKeywordForm *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template struct Emit<const BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> & (BGSScene::*)() const, &BGSScene::QActions>;
template unsigned int const & NiTFlags<unsigned int, BGSScene>::QFlags() const;
template BGSSceneActionDialogue *const & BSTScatterTableDefaultKVStorage<BGSSceneActionDialogue *, FOVDATA>::QKey() const;
template BGSScene const *const & BSTScatterTableDefaultKVStorage<BGSScene const *, BGSKeywordForm *>::QKey() const;
template BGSScene const *const & BSTScatterTableDefaultKVStorage<BGSScene const *, SCENE_QUESTSTAGEDATA>::QKey() const;
template BGSSceneActionDialogue *const & BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSScene const *const & BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSScene const *const & BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<const BSTArray<BGSScenePhase *, BSTArrayHeapAllocator> & (BGSScene::*)() const, &BGSScene::QPhases>;
template BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template FOVDATA const & BSTScatterTableDefaultKVStorage<BGSSceneActionDialogue *, FOVDATA>::QValue() const;
template BGSKeywordForm *const & BSTScatterTableDefaultKVStorage<BGSScene const *, BGSKeywordForm *>::QValue() const;
template SCENE_QUESTSTAGEDATA const & BSTScatterTableDefaultKVStorage<BGSScene const *, SCENE_QUESTSTAGEDATA>::QValue() const;
template FOVDATA const & BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSKeywordForm *const & BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template SCENE_QUESTSTAGEDATA const & BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::Remove(BGSScene *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::Remove(BGSScene const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::Remove(BGSScene const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSScene *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSScene const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSScene const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::SetAt(BGSScene *const &, float const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::SetAt(BGSScene const *const &, BGSKeywordForm *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::SetAt(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSScene *const &, float const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSScene const *const &, BGSKeywordForm *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template void REFREventCallbacks::ConcreteEventCallbackFactory<SceneResultsCallBack>::SetNext(REFREventCallbacks::IEventCallbackFactory *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSScene *, float>::SetValue(float const &);
template void BSTScatterTableDefaultKVStorage<BGSScene const *, BGSKeywordForm *>::SetValue(BGSKeywordForm *const &);
template void BSTScatterTableDefaultKVStorage<BGSScene const *, SCENE_QUESTSTAGEDATA>::SetValue(SCENE_QUESTSTAGEDATA const &);
template void BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>::SetValue(float const &);
template void BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>::SetValue(BGSKeywordForm *const &);
template void BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, ::BSTScatterTableDefaultKVStorage>::SetValue(SCENE_QUESTSTAGEDATA const &);
template BSTArrayIterator<BGSSceneAction *> BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSSceneAction *> BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSScenePhase *> BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSSceneAction *> BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSSceneAction *> BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BGSScenePhase *> BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::PrintActiveActionsFunctor>(BGSScene::PrintActiveActionsFunctor &);
template BSContainer::ForEachResult BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach<BGSScene::PrintActorInfoFunctor>(BGSScene::PrintActorInfoFunctor &) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSScene::AddorRemoveSceneOnActorsFunctor(); }
void EmitCall2(void *p, BGSScene * a0) { ::new (p) BGSScene::AllowFaceTargetFunctor(a0); }
void EmitCall3(void *p) { ::new (p) BGSScene::CanActorsRunSceneFunctor(); }
void EmitCall4(void *p, BGSScene * a0) { ::new (p) BGSScene::CompleteAllActionsFunctor(a0); }
void EmitCall5(void *p, unsigned int a0) { ::new (p) BGSScene::DisplaySpeechChallengeFunctor(a0); }
void EmitCall6(void *p, BGSScene * a0) { ::new (p) BGSScene::FindCenterPointFunctor(a0); }
void EmitCall7(void *p, BGSScene * a0, BGSSceneActionStartScene * a1) { ::new (p) BGSScene::GetOnlyStartSceneActionActiveInPhaseFunctor(a0, a1); }
void EmitCall8(void *p) { ::new (p) BGSScene::IsDialogueWaitFunctor(); }
void EmitCall9(void *p, BGSScene * a0) { ::new (p) BGSScene::IsScenePackageActionActiveFunctor(a0); }
void EmitCall10(void *p, BGSScene * a0) { ::new (p) BGSScene::ResetAllSceneActionsFunctor(a0); }
void EmitCall11(void *p) { ::new (p) BGSScene::ResetSpeechChallengeInfosFunctor(); }
void EmitCall12(void *p, BGSScene * a0) { ::new (p) BGSScene::RestartActionFunctor(a0); }
void EmitCall13(void *p, BGSScene * a0) { ::new (p) BGSScene::RestartAllCurrentPhaseActionsFunctor(a0); }
void EmitCall14(void *p, BGSScene * a0) { ::new (p) BGSScene::SetCurrentActionCompleteFunctor(a0); }
void EmitCall15(void *p, BGSScene * a0) { ::new (p) BGSScene::SetInputActionsFunctor(a0); }
void EmitCall16(void *p, BGSScene * a0, TESObjectREFR * a1) { ::new (p) BGSScene::SetSoundForRadioActionFunctor(a0, a1); }
void EmitCall17(void *p, BGSScene * a0) { ::new (p) BGSScene::StartSceneActionsOnEarlyExit(a0); }
void EmitCall18(void *p, BGSScene * a0) { ::new (p) BGSScene::StopAllActionsFunctor(a0); }
void EmitCall19(void *p, BGSScene * a0) { ::new (p) BGSScene::UpdateCurrentPhaseActionsFunctor(a0); }
#ifdef BETAVERSION
void EmitCall20(void *p, BGSScene * a0) { ::new (p) BGSScene::PrintActiveActionsFunctor(a0); }
void EmitCall21(void *p) { ::new (p) BGSScene::PrintActorInfoFunctor(); }
#endif
#pragma inline_depth()
