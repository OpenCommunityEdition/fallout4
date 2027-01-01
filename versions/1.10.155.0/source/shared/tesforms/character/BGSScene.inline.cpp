// The inline functions and templates of headers that the original's compiler wrote out for BGSScene.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSNumericIDIndex;
struct __declspec(dllexport) FOVDATA;
class __declspec(dllexport) BGSScenePhase;
class __declspec(dllexport) BGSScene;
class __declspec(dllexport) BGSSceneActionConversationBase;
class __declspec(dllexport) BGSSceneAction;
class __declspec(dllexport) MenuTopicManager;
class __declspec(dllexport) BGSBaseAlias;
class __declspec(dllexport) BGSSceneActionDialogue;
class __declspec(dllexport) BGSSceneActionRadio;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsdevices/bsinputenablemanager.h"
#include "game/dialogue/menutopic.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"
#include "shared/tesforms/character/bgssceneactiondialogue.h"
#include "shared/tesforms/character/bgssceneactionradio.h"
#include "shared/tesforms/character/bgsscenephase.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<unsigned int, BSTArrayHeapAllocator>::Add<int>(int);
template unsigned int BSCRC32::CRC<BGSSceneActionDialogue *>(BGSSceneActionDialogue *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSSceneActionDialogue *>(BGSSceneActionDialogue *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<BGSScene const *>(BGSScene const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSScene const *>(BGSScene const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> *, unsigned int, BGSScene const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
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
template BSContainer::ForEachResult BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach<BGSScene::CanActorsRunSceneFunctor>(BGSScene::CanActorsRunSceneFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::DisplaySpeechChallengeFunctor>(BGSScene::DisplaySpeechChallengeFunctor &);
template BSContainer::ForEachResult BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach<BGSScene::FindCenterPointFunctor>(BGSScene::FindCenterPointFunctor &) const;
template BSContainer::ForEachResult BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach<BGSScene::IsDialogueWaitFunctor>(BGSScene::IsDialogueWaitFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::SetCurrentActionCompleteFunctor>(BGSScene::SetCurrentActionCompleteFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::SetInputActionsFunctor>(BGSScene::SetInputActionsFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::SetSoundForRadioActionFunctor>(BGSScene::SetSoundForRadioActionFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::StopAllActionsFunctor>(BGSScene::StopAllActionsFunctor &);
template BSContainer::ForEachResult BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::ForEach<BGSScene::UpdateCurrentPhaseActionsFunctor>(BGSScene::UpdateCurrentPhaseActionsFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSKeywordForm *>(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene const *const &, BGSKeywordForm *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<FOVDATA>(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSSceneActionDialogue *const &, FOVDATA &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<SCENE_QUESTSTAGEDATA>(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene const *const &, SCENE_QUESTSTAGEDATA &) const;
template bool TESFile::GetChunkDataStruct<SCENE_QUESTSTAGEDATA>(SCENE_QUESTSTAGEDATA &);
template bool TESForm::InitItemT<BGSScene>(BGSScene *&, unsigned int &);
template bool TESForm::InitItemT<BGSScene>(BGSScene *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSScene, TESForm::DefaultFormIDResolver<BGSScene>>(BGSScene *&, unsigned int &, TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSScene *const &, float const &)>(void (&)(BGSScene *const &, float const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSScene const *const &, BGSKeywordForm *const &)>(void (&)(BGSScene const *const &, BGSKeywordForm *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSScene const *const &, SCENE_QUESTSTAGEDATA const &)>(void (&)(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &), bool);
template BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSSceneAction *>::BSTArrayConstIterator(BGSSceneAction *const *);
template BSTArrayConstIterator<BGSScenePhase *>::BSTArrayConstIterator(BGSScenePhase *const *);
template BSTArrayIterator<BGSSceneAction *>::BSTArrayIterator(BGSSceneAction **);
template BSTArrayIterator<BGSScenePhase *>::BSTArrayIterator(BGSScenePhase **);
template BSTDefaultScatterTable<BGSScene *, float>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>::BSTDefaultScatterTable();
template BSTHashMap<BGSScene *, float, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>();
template BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>();
template BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>();
template BSTScatterTable<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSScene *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BGSScene const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSScene const *, SCENE_QUESTSTAGEDATA>::BSTScatterTableDefaultKVStorage(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>();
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
template BSTHashMap<BGSScene *, float, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::~BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>();
template BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::~BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>();
template BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::~BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>();
template BSTScatterTable<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSScene *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<BGSScene const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>();
template ConcreteFormFactory<BGSScene, 126>::~ConcreteFormFactory();
template NiTFlags<unsigned int, BGSScene> & NiTFlags<unsigned int, BGSScene>::operator=(unsigned int const &);
template bool BSTArrayConstIterator<BGSSceneAction *>::operator!=(BSTArrayConstIterator<BGSSceneAction *> const &) const;
template bool BSTArrayConstIterator<BGSScenePhase *>::operator!=(BSTArrayConstIterator<BGSScenePhase *> const &) const;
template BGSSceneAction *& BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSSceneAction *const & BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSScenePhase *& BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSScene * TESForm::DefaultFormIDResolver<BGSScene>::operator()(unsigned int &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &) const;
template unsigned int BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::Add(BGSSceneAction *const &);
template unsigned int BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::Add(BGSScenePhase *const &);
template unsigned int BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template TESForm * ConcreteFormFactory<BGSScene, 126>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSScenePhase *const & BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSScene, 126>::GetFormID() const;
template char const * ConcreteFormFactory<BGSScene, 126>::GetFormName() const;
template BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>::Hash(BGSSceneActionDialogue *const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSScene const *>::Hash(BGSScene const *const &) const;
template BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template struct Emit<const BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> & (BGSScene::*)() const, &BGSScene::QActions>;
template unsigned int const & NiTFlags<unsigned int, BGSScene>::QFlags() const;
template BGSSceneActionDialogue *const & BSTScatterTableDefaultKVStorage<BGSSceneActionDialogue *, FOVDATA>::QKey() const;
template BGSScene const *const & BSTScatterTableDefaultKVStorage<BGSScene const *, BGSKeywordForm *>::QKey() const;
template BGSScene const *const & BSTScatterTableDefaultKVStorage<BGSScene const *, SCENE_QUESTSTAGEDATA>::QKey() const;
template BGSSceneActionDialogue *const & BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSScene const *const & BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSScene const *const & BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<const BSTArray<BGSScenePhase *, BSTArrayHeapAllocator> & (BGSScene::*)() const, &BGSScene::QPhases>;
template BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template FOVDATA const & BSTScatterTableDefaultKVStorage<BGSSceneActionDialogue *, FOVDATA>::QValue() const;
template BGSKeywordForm *const & BSTScatterTableDefaultKVStorage<BGSScene const *, BGSKeywordForm *>::QValue() const;
template SCENE_QUESTSTAGEDATA const & BSTScatterTableDefaultKVStorage<BGSScene const *, SCENE_QUESTSTAGEDATA>::QValue() const;
template FOVDATA const & BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSKeywordForm *const & BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>::QValue() const;
template SCENE_QUESTSTAGEDATA const & BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::Remove(BGSScene *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSScene const *, BGSKeywordForm *>>>::Remove(BGSScene const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::Remove(BGSScene const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSScene *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSScene const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BGSScene const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTDefaultScatterTable<BGSScene const *, SCENE_QUESTSTAGEDATA>>>::SetAt(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSScene const *const &, SCENE_QUESTSTAGEDATA const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSScene *, float>::SetValue(float const &);
template void BSTScatterTableDefaultKVStorage<BGSScene const *, BGSKeywordForm *>::SetValue(BGSKeywordForm *const &);
template void BSTScatterTableDefaultKVStorage<BGSScene const *, SCENE_QUESTSTAGEDATA>::SetValue(SCENE_QUESTSTAGEDATA const &);
template void BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>::SetValue(float const &);
template void BSTScatterTableEntry<BGSScene const *, BGSKeywordForm *, BSTScatterTableDefaultKVStorage>::SetValue(BGSKeywordForm *const &);
template void BSTScatterTableEntry<BGSScene const *, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>::SetValue(SCENE_QUESTSTAGEDATA const &);
template BSTArrayIterator<BGSSceneAction *> BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSSceneAction *> BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSScenePhase *> BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSSceneAction *> BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSSceneAction *> BSTArray<BGSSceneAction *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BGSScenePhase *> BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::end();
