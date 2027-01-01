// The inline functions and templates of headers that the original's compiler wrote out for TESDataHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEquipIndex;
class __declspec(dllexport) BGSLoadFormBuffer;
class __declspec(dllexport) BGSStoryManagerNodeBase;
class __declspec(dllexport) BGSStoryManagerTreeForm;
struct __declspec(dllexport) EXTERIOR_DATA_PERSIST;
class __declspec(dllexport) NavMeshArray;
class __declspec(dllexport) ProjectileLaunchData;
struct __declspec(dllexport) SpawnData;
class __declspec(dllexport) TESFileCollection;
class __declspec(dllexport) BGSDefaultObject;
class __declspec(dllexport) BGSImpactDataSet;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BGSEncounterZone;
class __declspec(dllexport) BGSRelationship;
class __declspec(dllexport) TES;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) BGSSaveLoadScrapBuffer;
class __declspec(dllexport) Main;
class __declspec(dllexport) BGSStoryManagerBranchNode;
class __declspec(dllexport) TESFile;
class __declspec(dllexport) BGSAddonNode;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) TESObjectLIGH;
class __declspec(dllexport) TESTopicInfo;
class __declspec(dllexport) TESObjectLAND;
class __declspec(dllexport) BSSystemFile;
class __declspec(dllexport) TESFaction;
namespace BSResource { class __declspec(dllexport) StreamBase; }
struct __declspec(dllexport) INSTANCE_FILTER;
class __declspec(dllexport) BaseExtraList;
class __declspec(dllexport) ExtraDataList;
class __declspec(dllexport) TESFileArray;
class __declspec(dllexport) TESFileContainer;
namespace BSResource { class __declspec(dllexport) Stream; }
class __declspec(dllexport) TaskQueueInterface;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BSSystemUtility;
class __declspec(dllexport) BSSystemDir;
class __declspec(dllexport) BSGameDataSystemUtility;
class __declspec(dllexport) BGSInventoryItem;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) GameVM;
class __declspec(dllexport) Actor;
class __declspec(dllexport) TESObject;
class __declspec(dllexport) TESLandTexture;
class __declspec(dllexport) BSTaskThread;
class __declspec(dllexport) BGSStoryManager;
class __declspec(dllexport) BSImagespaceShaderLensFlare;
class __declspec(dllexport) TESGlobal;
class __declspec(dllexport) TESObjectWEAP;
#ifdef BETAVERSION
class __declspec(dllexport) TESBipedModelForm;
class __declspec(dllexport) TESTexture;
class __declspec(dllexport) FileFinder;
class __declspec(dllexport) BSMaterialObject;
class __declspec(dllexport) NiBinaryStream;
#endif

#include <functional>
#include <memory>
#include <windows.h>
#include <xtr1common>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bsanimationloadorderevent.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssafesleep.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstaticarray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/unicode.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/iomanager.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playerregionstate.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/misc/calendar.h"
#include "game/misc/main.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "game/script/bgsgamevm.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesdatahandler.local.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesfilecontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bgsobjectvisibilitymanager.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmesh/navmesharray.h"
#include "shared/pathfinding/obstacle/navmeshobstaclecovermanager.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/radiant_story/bgsstorymanager.h"
#include "shared/radiant_story/bgsstorymanagerbranchnode.h"
#include "shared/radiant_story/bgsstorymanagernodebase.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/regions/tesregion.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquest.local.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/teslandtexture.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"
#ifdef BETAVERSION
#include <new>
#include "bscore/bscoreutils.h"
#include "bsmain/bsmaterialobject.h"
#include "bssystem/filefinder.h"
#include "game/interface/menus/consolelog.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/formcomponents/tesbipedmodelform.h"
#include "shared/formcomponents/testexture.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>::operator=<Projectile>(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTArray<TESForm *, BSTArrayHeapAllocator>::Add<TESWorldSpace *>(TESWorldSpace *);
template unsigned int AddUnique<unsigned int, BSScrapArrayAllocator>(BSTArray<unsigned int, BSScrapArrayAllocator> &, unsigned int const &);
template unsigned int AddUnique<TESFile *, BSScrapArrayAllocator>(BSTArray<TESFile *, BSScrapArrayAllocator> &, TESFile *const &);
template unsigned int ArrayPartitionRecursive<TESForm *, int (TESForm *, TESForm *), BSTArrayHeapAllocator>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, int (&)(TESForm *, TESForm *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<TESForm *, int (TESForm *, TESForm *), BSTArrayHeapAllocator>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, int (&)(TESForm *, TESForm *), unsigned int, unsigned int);
template void ClearArray<TESForm, BSTArrayHeapAllocator>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSHotloadCompletedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BGSHotloadCompletedEvent> *const &);
template void BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &>(unsigned int, unsigned int, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &);
template void BSTArray<NavMesh *, BSScrapArrayAllocator>::ConstructItems<NavMesh *const &>(unsigned int, unsigned int, NavMesh *const &);
template void BSTArray<TESFile *, BSScrapArrayAllocator>::ConstructItems<TESFile *const &>(unsigned int, unsigned int, TESFile *const &);
template void BSTArray<TESFile *, BSTArrayHeapAllocator>::ConstructItems<TESFile *const &>(unsigned int, unsigned int, TESFile *const &);
template void BSTArray<TESForm *, BSScrapArrayAllocator>::ConstructItems<TESForm *const &>(unsigned int, unsigned int, TESForm *const &);
template void BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<TESForm *, BSTArrayHeapAllocator>::ConstructItems<TESTopic *>(unsigned int, unsigned int, TESTopic *);
template void BSTArray<TESForm *, BSTArrayHeapAllocator>::ConstructItems<TESWorldSpace *>(unsigned int, unsigned int, TESWorldSpace *);
template unsigned int Find<unsigned int, ArrayEqualFunctor<unsigned int, unsigned int>, BSScrapArrayAllocator, unsigned int>(BSTArray<unsigned int, BSScrapArrayAllocator> const &, unsigned int const &, unsigned int, ArrayEqualFunctor<unsigned int, unsigned int> const &);
template unsigned int Find<unsigned int, BSScrapArrayAllocator, unsigned int>(BSTArray<unsigned int, BSScrapArrayAllocator> const &, unsigned int const &);
template unsigned int Find<BSTEventSink<BGSHotloadCompletedEvent> *, ArrayEqualFunctor<BSTEventSink<BGSHotloadCompletedEvent> *, BSTEventSink<BGSHotloadCompletedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSHotloadCompletedEvent> *>(BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSHotloadCompletedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSHotloadCompletedEvent> *, BSTEventSink<BGSHotloadCompletedEvent> *> const &);
template unsigned int Find<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSHotloadCompletedEvent> *>(BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSHotloadCompletedEvent> *const &);
template unsigned int Find<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, ArrayEqualFunctor<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>, BSTArrayHeapAllocator, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>(BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *> const &);
template unsigned int Find<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>(BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &);
template unsigned int Find<NavMesh *, ArrayEqualFunctor<NavMesh *, NavMesh *>, BSScrapArrayAllocator, NavMesh *>(BSTArray<NavMesh *, BSScrapArrayAllocator> const &, NavMesh *const &, unsigned int, ArrayEqualFunctor<NavMesh *, NavMesh *> const &);
template unsigned int Find<NavMesh *, BSScrapArrayAllocator, NavMesh *>(BSTArray<NavMesh *, BSScrapArrayAllocator> const &, NavMesh *const &);
template unsigned int Find<TESFile *, ArrayEqualFunctor<TESFile *, TESFile *>, BSScrapArrayAllocator, TESFile *>(BSTArray<TESFile *, BSScrapArrayAllocator> const &, TESFile *const &, unsigned int, ArrayEqualFunctor<TESFile *, TESFile *> const &);
template unsigned int Find<TESFile *, ArrayEqualFunctor<TESFile *, TESFile *>, BSTArrayHeapAllocator, TESFile *>(BSTArray<TESFile *, BSTArrayHeapAllocator> const &, TESFile *const &, unsigned int, ArrayEqualFunctor<TESFile *, TESFile *> const &);
template unsigned int Find<TESFile *, BSScrapArrayAllocator, TESFile *>(BSTArray<TESFile *, BSScrapArrayAllocator> const &, TESFile *const &);
template unsigned int Find<TESForm *, ArrayEqualFunctor<TESForm *, TESForm *>, BSScrapArrayAllocator, TESForm *>(BSTArray<TESForm *, BSScrapArrayAllocator> const &, TESForm *const &, unsigned int, ArrayEqualFunctor<TESForm *, TESForm *> const &);
template unsigned int Find<TESForm *, ArrayEqualFunctor<TESForm *, TESWorldSpace *>, BSTArrayHeapAllocator, TESWorldSpace *>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, TESWorldSpace *const &, unsigned int, ArrayEqualFunctor<TESForm *, TESWorldSpace *> const &);
template unsigned int Find<TESForm *, ArrayEqualFunctor<TESForm *, TESForm const *>, BSTArrayHeapAllocator, TESForm const *>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, TESForm const *const &, unsigned int, ArrayEqualFunctor<TESForm *, TESForm const *> const &);
template unsigned int Find<TESForm *, BSTArrayHeapAllocator, TESWorldSpace *>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, TESWorldSpace *const &);
template unsigned int Find<TESForm *, BSTArrayHeapAllocator, TESForm const *>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, TESForm const *const &);
template BSContainer::ForEachResult BSTArray<TESForm *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<TESForm>>(BSContainer::ArrayElementDeleter<TESForm> &);
template void BGSInventoryList::ForEach<BarterFindFunctor>(BarterFindFunctor &) const;
template void TESDataHandler::ForEachFormOfType<TESForm::InitItemFunctor>(ENUM_FORM_ID, TESForm::InitItemFunctor &);
template void TESObjectREFR::ForEachInventoryItem<BarterFindFunctor>(BarterFindFunctor &, bool) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESForm *>(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, TESForm *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<char const *>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTArray<TESForm *, BSTArrayHeapAllocator>::Insert<TESTopic *>(unsigned int, TESTopic *);
template bool BSTArray<TESForm *, BSTArrayHeapAllocator>::Insert<TESWorldSpace *>(unsigned int, TESWorldSpace *);
template bool IsInArray<BSTEventSink<BGSHotloadCompletedEvent> *, ArrayEqualFunctor<BSTEventSink<BGSHotloadCompletedEvent> *, BSTEventSink<BGSHotloadCompletedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSHotloadCompletedEvent> *>(BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSHotloadCompletedEvent> *const &, ArrayEqualFunctor<BSTEventSink<BGSHotloadCompletedEvent> *, BSTEventSink<BGSHotloadCompletedEvent> *> const &);
template bool IsInArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSHotloadCompletedEvent> *>(BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSHotloadCompletedEvent> *const &);
template bool IsInArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, ArrayEqualFunctor<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>, BSTArrayHeapAllocator, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>(BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &, ArrayEqualFunctor<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *> const &);
template bool IsInArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>(BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &);
template bool IsInArray<TESFile *, ArrayEqualFunctor<TESFile *, TESFile *>, BSTArrayHeapAllocator, TESFile *>(BSTArray<TESFile *, BSTArrayHeapAllocator> const &, TESFile *const &, ArrayEqualFunctor<TESFile *, TESFile *> const &);
template bool IsInArray<TESFile *, BSTArrayHeapAllocator, TESFile *>(BSTArray<TESFile *, BSTArrayHeapAllocator> const &, TESFile *const &);
template bool IsInArray<TESForm *, ArrayEqualFunctor<TESForm *, TESForm *>, BSScrapArrayAllocator, TESForm *>(BSTArray<TESForm *, BSScrapArrayAllocator> const &, TESForm *const &, ArrayEqualFunctor<TESForm *, TESForm *> const &);
template bool IsInArray<TESForm *, BSScrapArrayAllocator, TESForm *>(BSTArray<TESForm *, BSScrapArrayAllocator> const &, TESForm *const &);
template bool IsInArray<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template bool IsInArray<BSFixedString, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, TESForm *const &)>(void (&)(unsigned int const &, TESForm *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, bool const &)>(void (&)(unsigned int const &, bool const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *const &)>(void (&)(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, BGSRelationship *const &)>(void (&)(unsigned __int64 const &, BGSRelationship *const &), bool);
template void BSTGlobalEvent::Notify<AnimationDataCleanupEvent>(AnimationDataCleanupEvent const &);
template void BSTGlobalEvent::Notify<AnimationDataSetupEvent>(AnimationDataSetupEvent const &);
template BGSListForm * BGSDefaultObject::QFormT<BGSListForm>() const;
template void QuickSort<TESForm *, int (TESForm *, TESForm *), BSTArrayHeapAllocator>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, int (&)(TESForm *, TESForm *));
template bool RemoveFirstEqual<TESFile *, ArrayEqualFunctor<TESFile *, TESFile *>, BSTArrayHeapAllocator, TESFile *>(BSTArray<TESFile *, BSTArrayHeapAllocator> &, TESFile *const &, ArrayEqualFunctor<TESFile *, TESFile *> const &);
template bool RemoveFirstEqual<TESFile *, BSTArrayHeapAllocator, TESFile *>(BSTArray<TESFile *, BSTArrayHeapAllocator> &, TESFile *const &);
template bool RemoveFirstEqual<TESForm *, ArrayEqualFunctor<TESForm *, TESForm *>, BSTArrayHeapAllocator, TESForm *>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, TESForm *const &, ArrayEqualFunctor<TESForm *, TESForm *> const &);
template bool RemoveFirstEqual<TESForm *, BSTArrayHeapAllocator, TESForm *>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, TESForm *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, TESForm *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, TESForm *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template char const *&& std::forward<char const *>(char const *&);
template BSFixedStringCS && std::move<BSFixedStringCS &>(BSFixedStringCS &);
template BSContainer::ArrayElementDeleter<TESForm>::ArrayElementDeleter();
template HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::AsKeyStorage(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *const &);
template BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT(TESObjectWEAP *, TBO_InstanceData *);
template BSScrapArray<unsigned int>::BSScrapArray();
template BSScrapArray<NavMesh *>::BSScrapArray();
template BSScrapArray<TESFile *>::BSScrapArray(unsigned int);
template BSScrapArray<TESForm *>::BSScrapArray();
template BSScrapArray<TESObjectWEAP *>::BSScrapArray();
template BSSimpleList<TESFile *>::BSSimpleList(TESFile *const &);
template BSSimpleList<TESFile *>::BSSimpleList();
template BSSimpleList<TESRegion *>::BSSimpleList(TESRegion *const &);
template BSTArray<unsigned int, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NavMesh *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESFile *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESFile *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESForm *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSFixedString, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTEventSink<AnimationDataCleanupEvent> *>::BSTArrayConstIterator(BSTEventSink<AnimationDataCleanupEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<AnimationDataSetupEvent> *>::BSTArrayConstIterator(BSTEventSink<AnimationDataSetupEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<BGSHotloadCompletedEvent> *>::BSTArrayConstIterator(BSTEventSink<BGSHotloadCompletedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>::BSTArrayConstIterator(BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const *);
template BSTArrayConstIterator<BGSDefaultObject *>::BSTArrayConstIterator(BGSDefaultObject *const *);
template BSTArrayConstIterator<TESObjectWEAP *>::BSTArrayConstIterator(TESObjectWEAP *const *);
template BSTArrayConstIterator<NiPointer<BSLensFlareSpriteRenderData>>::BSTArrayConstIterator(NiPointer<BSLensFlareSpriteRenderData> const *);
template BSTArrayConstIterator<BGSInventoryItem>::BSTArrayConstIterator(BGSInventoryItem const *);
template BSTArrayIterator<BSTEventSink<AnimationDataCleanupEvent> *>::BSTArrayIterator(BSTEventSink<AnimationDataCleanupEvent> **);
template BSTArrayIterator<BSTEventSink<AnimationDataSetupEvent> *>::BSTArrayIterator(BSTEventSink<AnimationDataSetupEvent> **);
template BSTArrayIterator<BSTEventSink<BGSHotloadCompletedEvent> *>::BSTArrayIterator(BSTEventSink<BGSHotloadCompletedEvent> **);
template BSTArrayIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>::BSTArrayIterator(BSTEventSink<TESDataHandlerPostBuildFileListEvent> **);
template BSTArrayIterator<BGSDefaultObject *>::BSTArrayIterator(BGSDefaultObject **);
template BSTArrayIterator<TESFile *>::BSTArrayIterator(TESFile **);
template BSTArrayIterator<TESObjectWEAP *>::BSTArrayIterator(TESObjectWEAP **);
template BSTArrayIterator<NiPointer<BSLensFlareSpriteRenderData>>::BSTArrayIterator(NiPointer<BSLensFlareSpriteRenderData> *);
template BSTDefaultScatterTable<unsigned int, bool>::BSTDefaultScatterTable(unsigned int);
template BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::BSTDefaultScrapScatterTable();
template BSTEventSource<BGSHotloadCompletedEvent>::BSTEventSource();
template BSTHashMap<unsigned int, bool, ::BSTDefaultScatterTable>::BSTHashMap(unsigned int);
template BSTHashMap<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScatterTable<unsigned int, bool>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, bool>::BSTScatterTableDefaultKVStorage(unsigned int const &, bool const &);
template BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::BSTScatterTableDefaultKVStorage(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, TESForm *const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, bool const &);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *const &);
template BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, TESForm *const &);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::BSTScrapHashMap();
template BSTSingletonSDM<TESDataHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<TESDataHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(ExtraDataList *);
template BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(NavMesh *);
template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::NiTArray(unsigned int, unsigned int);
template NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::NiTArray(unsigned int, unsigned int);
template NiTListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::NiTListBase();
template NiTPrimitiveArray<BGSAddonNode *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTPrimitiveArray<TESObjectCELL *>::NiTPrimitiveArray(unsigned int, unsigned int);
template std::_Unique_ptr_base<InitJL, std::default_delete<InitJL>, 1>::_Unique_ptr_base(InitJL *);
template std::default_delete<InitJL>::default_delete();
template std::unique_ptr<InitJL, std::default_delete<InitJL>>::unique_ptr();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> *);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::~AsKeyStorage();
template BGSObjectInstanceT<TESObjectWEAP>::~BGSObjectInstanceT();
template BSSimpleList<TESFile *>::~BSSimpleList();
template BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NavMesh *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESFile *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESFile *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESForm *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<AnimationDataCleanupEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<AnimationDataSetupEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BGSHotloadCompletedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSDefaultObject *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESObjectWEAP *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<BSLensFlareSpriteRenderData>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSInventoryItem>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<AnimationDataCleanupEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<AnimationDataSetupEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BGSHotloadCompletedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSDefaultObject *>::~BSTArrayIterator();
template BSTArrayIterator<TESFile *>::~BSTArrayIterator();
template BSTArrayIterator<TESObjectWEAP *>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BSLensFlareSpriteRenderData>>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, bool>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::~BSTDefaultScrapScatterTable();
template BSTEventSink<BSResource::Archive2::ClearRegistryEvent>::~BSTEventSink();
template BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>::~BSTEventSink();
template BSTEventSink<BSResource::Archive2::RegisteredEvent>::~BSTEventSink();
template BSTHashMap<unsigned int, bool, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScatterTable<unsigned int, bool>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::~BSTScrapHashMap();
template BSTSingletonSDM<TESDataHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<TESDataHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::~NiTArray();
template NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::~NiTArray();
template NiTListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::~NiTListBase();
template NiTPointerListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::~NiTPointerListBase();
template NiTPrimitiveArray<BGSAddonNode *>::~NiTPrimitiveArray();
template NiTPrimitiveArray<TESObjectCELL *>::~NiTPrimitiveArray();
template std::unique_ptr<InitJL, std::default_delete<InitJL>>::~unique_ptr();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const & BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>::operator=(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const &);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const & BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::operator=(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const &);
template BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator=(ExtraDataList *);
template BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<PlayerCharacter> & NiPointer<PlayerCharacter>::operator=(PlayerCharacter *);
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::operator=(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *);
template std::unique_ptr<InitJL, std::default_delete<InitJL>> & std::unique_ptr<InitJL, std::default_delete<InitJL>>::operator=(std::nullptr_t);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(char const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(TESForm *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator==(BGSInventoryItem::Stack const *) const;
template bool BSTArrayConstIterator<BSTEventSink<AnimationDataCleanupEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<AnimationDataCleanupEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<AnimationDataSetupEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<AnimationDataSetupEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BGSHotloadCompletedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BGSHotloadCompletedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSDefaultObject *>::operator!=(BSTArrayConstIterator<BGSDefaultObject *> const &) const;
template bool BSTArrayConstIterator<TESObjectWEAP *>::operator!=(BSTArrayConstIterator<TESObjectWEAP *> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSLensFlareSpriteRenderData>>::operator!=(BSTArrayConstIterator<NiPointer<BSLensFlareSpriteRenderData>> const &) const;
template bool BSTArrayConstIterator<BGSInventoryItem>::operator!=(BSTArrayConstIterator<BGSInventoryItem> const &) const;
template bool BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BGSInventoryItem::Stack const *) const;
template bool NiPointer<PlayerCharacter>::operator!=(PlayerCharacter *) const;
template bool NiPointer<QueuedPromoteQuestTask>::operator!=(QueuedPromoteQuestTask *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTEventSink<BGSHotloadCompletedEvent> *const & BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const & BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NavMesh *& BSTArray<NavMesh *, BSScrapArrayAllocator>::operator[](unsigned int);
template NavMesh *const & BSTArray<NavMesh *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESFile *& BSTArray<TESFile *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESFile *const & BSTArray<TESFile *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESFile *const & BSTArray<TESFile *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESForm *& BSTArray<TESForm *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESForm *const & BSTArray<TESForm *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSScript::IVirtualMachine * BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template NavMesh * BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BGSInventoryItem::Stack * BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSLensFlareSpriteRenderData * NiPointer<BSLensFlareSpriteRenderData>::operator->() const;
template InitJL * std::unique_ptr<InitJL, std::default_delete<InitJL>>::operator->() const;
template TESForm *const & BSTArrayConstIterator<TESForm *>::operator*() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::operator*() const;
template BGSInventoryItem const & BSTArrayConstIterator<BGSInventoryItem>::operator*() const;
template BSTEventSink<AnimationDataCleanupEvent> *& BSTArrayIterator<BSTEventSink<AnimationDataCleanupEvent> *>::operator*() const;
template BSTEventSink<AnimationDataSetupEvent> *& BSTArrayIterator<BSTEventSink<AnimationDataSetupEvent> *>::operator*() const;
template BSTEventSink<BGSHotloadCompletedEvent> *& BSTArrayIterator<BSTEventSink<BGSHotloadCompletedEvent> *>::operator*() const;
template BSTEventSink<TESDataHandlerPostBuildFileListEvent> *& BSTArrayIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>::operator*() const;
template BGSDefaultObject *& BSTArrayIterator<BGSDefaultObject *>::operator*() const;
template TESFile *& BSTArrayIterator<TESFile *>::operator*() const;
template TESObjectWEAP *& BSTArrayIterator<TESObjectWEAP *>::operator*() const;
template NiPointer<BSLensFlareSpriteRenderData> & BSTArrayIterator<NiPointer<BSLensFlareSpriteRenderData>>::operator*() const;
template ExtraDataList & BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template InitJL & std::unique_ptr<InitJL, std::default_delete<InitJL>>::operator*() const;
template BSTArrayConstIterator<TESForm *> & BSTArrayConstIterator<TESForm *>::operator++();
template BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> & BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::operator++();
template BSTArrayConstIterator<BGSInventoryItem> & BSTArrayConstIterator<BGSInventoryItem>::operator++();
template BSTArrayIterator<BSTEventSink<AnimationDataCleanupEvent> *> & BSTArrayIterator<BSTEventSink<AnimationDataCleanupEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<AnimationDataSetupEvent> *> & BSTArrayIterator<BSTEventSink<AnimationDataSetupEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<BGSHotloadCompletedEvent> *> & BSTArrayIterator<BSTEventSink<BGSHotloadCompletedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *> & BSTArrayIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>::operator++();
template BSTArrayIterator<BGSDefaultObject *> & BSTArrayIterator<BGSDefaultObject *>::operator++();
template BSTArrayIterator<TESFile *> & BSTArrayIterator<TESFile *>::operator++();
template BSTArrayIterator<TESObjectWEAP *> & BSTArrayIterator<TESObjectWEAP *>::operator++();
template BSTArrayIterator<NiPointer<BSLensFlareSpriteRenderData>> & BSTArrayIterator<NiPointer<BSLensFlareSpriteRenderData>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<TESForm>::operator()(TESForm *);
template bool ArrayEqualFunctor<BSTEventSink<BGSHotloadCompletedEvent> *, BSTEventSink<BGSHotloadCompletedEvent> *>::operator()(BSTEventSink<BGSHotloadCompletedEvent> *const &, BSTEventSink<BGSHotloadCompletedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *>::operator()(BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &, BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &) const;
template bool ArrayEqualFunctor<NavMesh *, NavMesh *>::operator()(NavMesh *const &, NavMesh *const &) const;
template bool ArrayEqualFunctor<TESFile *, TESFile *>::operator()(TESFile *const &, TESFile *const &) const;
template bool ArrayEqualFunctor<TESForm *, TESWorldSpace *>::operator()(TESForm *const &, TESWorldSpace *const &) const;
template bool ArrayEqualFunctor<TESForm *, TESForm const *>::operator()(TESForm *const &, TESForm const *const &) const;
template void std::_Func_class<void, char const *, char const *, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(char const *, char const *) const;
template void std::default_delete<InitJL>::operator()(InitJL *) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template struct Emit<BSContainer::ForEachResult (TESForm::InitItemFunctor::*)(TESForm *), &TESForm::InitItemFunctor::operator()>;
template ExtraDataList * BSTSmartPointerIntrusiveRefCount<ExtraDataList>::Acquire(ExtraDataList *);
template BSScript::IVirtualMachine * BSTSmartPointerIntrusiveRefCount<BSScript::IVirtualMachine>::Acquire(BSScript::IVirtualMachine *);
template NavMesh * BSTSmartPointerIntrusiveRefCount<NavMesh>::Acquire(NavMesh *);
template BSResource::Stream * BSTSmartPointerIntrusiveRefCount<BSResource::Stream>::Acquire(BSResource::Stream *);
template PlayerCharacter * NiPointer<PlayerCharacter>::Acquire(PlayerCharacter *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::AcquireWriteCtrl(BSSafeSleep &);
template unsigned int BSTArray<unsigned int, BSScrapArrayAllocator>::Add(unsigned int &&);
template unsigned int BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSHotloadCompletedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<TESDataHandlerPostBuildFileListEvent> *const &);
template unsigned int BSTArray<NavMesh *, BSScrapArrayAllocator>::Add(NavMesh *const &);
template unsigned int BSTArray<TESFile *, BSScrapArrayAllocator>::Add(TESFile *const &);
template unsigned int BSTArray<TESFile *, BSTArrayHeapAllocator>::Add(TESFile *const &);
template unsigned int BSTArray<TESForm *, BSScrapArrayAllocator>::Add(TESForm *const &);
template unsigned int BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::Add(BSFixedStringCS &&);
template unsigned int NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::AddFirstEmpty(BGSAddonNode *const &);
template void BSSimpleList<TESFile *>::AddHead(TESFile *const &, BSSimpleList<TESFile *> * (*)(TESFile *, void *), void *);
template void BSSimpleList<TESRegion *>::AddHead(TESRegion *const &, BSSimpleList<TESRegion *> * (*)(TESRegion *, void *), void *);
template void NiTPointerListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::AddHead(TESForm *const &);
template void NiTListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::AddNodeHead(NiTListItem<TESForm *> *);
template void BSSimpleList<TESFile *>::AddTail(TESFile *const &, BSSimpleList<TESFile *> * (*)(TESFile *, void *), void *);
template unsigned int BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NavMesh *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESFile *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESFile *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESForm *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void * DFALL<NiTListItem<TESForm *>>::Allocate();
template BGSAddonNode ** NiTMallocInterface<BGSAddonNode *>::Allocate(unsigned int);
template TESObjectCELL ** NiTMallocInterface<TESObjectCELL *>::Allocate(unsigned int);
template struct Emit<int (*)(const _FILETIME &, const _FILETIME &), &BSCompareFileTime>;
template struct Emit<int (*)(const char *, char *, unsigned __int64, char *, unsigned __int64, char *, unsigned __int64, char *, unsigned __int64), &BSsplitpath>;
template struct Emit<char * (*)(char *, const char *), &BSstristr>;
template struct Emit<int (*)(char *, unsigned __int64), &BSstrupr>;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template struct Emit<float (*)(int), &CellToWorldCoord>;
template void BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NavMesh *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESFile *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESFile *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESForm *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScatterTable<unsigned int, bool>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BGSRelationship *, BSTDefaultScatterTable<unsigned __int64, BGSRelationship *>>>::Clear(bool);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Clear();
template void BSResource::EntryDB<BShkbHkxDB::DBTraits>::ClearCache();
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::ClearCache();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::Compact();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, TESForm *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template struct Emit<char * (*)(const char *, unsigned int), &ConvertFromUni>;
template Calendar * BSTSingletonSDMOpStaticBuffer<Calendar>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void DFALL<NiTListItem<TESForm *>>::Deallocate(void *);
template void NiTMallocInterface<BGSAddonNode *>::Deallocate(BGSAddonNode **);
template void NiTMallocInterface<TESObjectCELL *>::Deallocate(TESObjectCELL **);
template void NiTPointerListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::DeleteItem(NiTListItem<TESForm *> *);
template void BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>::Destroy(BGSCreatedObjectManager *);
template void BSTSingletonSDMOpStaticBuffer<PlayerRegionState>::Destroy(PlayerRegionState *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NavMesh *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESFile *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESFile *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESForm *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template void * NiTPointerListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::FindPos(TESForm *const &, void *) const;
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>>::FlushReleaseQueue();
template void BSResource::EntryDB<BShkbHkxDB::DBTraits>::FlushReleases(bool);
template BGSDefaultObject *const & BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BGSStoryManagerNodeBase *const & BSTArray<BGSStoryManagerNodeBase *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, TESForm *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>::GetAt(unsigned int const &, TESForm *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>>>::GetAt(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *&) const;
template BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BGSAddonNode *const & NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::GetAt(unsigned int) const;
template TESObjectCELL *const & NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::GetAt(unsigned int) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, TESForm *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, TESForm *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *&) const;
template struct Emit<bool (TESDataHandler::*)(), &TESDataHandler::GetClearingData>;
template unsigned int NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::GetEffectiveSize() const;
template struct Emit<bool (TESActorBaseData::*)(int) const, &TESActorBaseData::GetFlagBit>;
template void * NiTListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::GetHeadPos() const;
template char *const & BSSimpleList<char *>::GetItem() const;
template TESFile *const & BSSimpleList<TESFile *>::GetItem() const;
template unsigned int & BSTArray<unsigned int, BSTArrayHeapAllocator>::GetLast();
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetLoadingMovedRefs>;
template struct Emit<bool (TESActorBaseData::*)() const, &TESActorBaseData::GetMatchesPCLevel>;
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template BSSimpleList<char *> * BSSimpleList<char *>::GetNext() const;
template BSSimpleList<TESFile *> * BSSimpleList<TESFile *>::GetNext() const;
template TESForm *const & NiTPointerListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::GetNext(void *&) const;
template struct Emit<bool (TESActorBaseData::*)(), &TESActorBaseData::GetNotEffectStealthMeter>;
template BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
template BGSInventoryItem::Stack * BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<NavMesh * (*)(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template unsigned int NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::GetSize() const;
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::GetValue(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &) const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::HasInventoryChanges>;
template BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<Calendar, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::InitSDM();
template bool BSTArray<TESFile *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<TESForm *, BSTArrayHeapAllocator>::Insert(unsigned int, TESForm *const &);
template bool BSTArray<TESForm *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<char *>::IsEmpty() const;
template bool BSSimpleList<TESFile *>::IsEmpty() const;
template bool NiTListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::IsEmpty() const;
template bool BSSimpleList<TESFile *>::IsInList(TESFile *const &) const;
template unsigned int BSSimpleList<TESFile *>::ItemsInList() const;
template void BSTSingletonSDM<BGSCreatedObjectManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<PlayerRegionState, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState, BSTSingletonSDMOpStaticBuffer<PlayerRegionState>>>::KillSDM();
template void BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NavMesh *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESFile *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTListItem<TESForm *> * NiTPointerListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::NewItem();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, TESForm *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, bool const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, BGSRelationship *const &);
template void BSTEventSource<AnimationDataCleanupEvent>::Notify(AnimationDataCleanupEvent const &);
template void BSTEventSource<AnimationDataSetupEvent>::Notify(AnimationDataSetupEvent const &);
template void BSTEventSource<BGSHotloadCompletedEvent>::Notify(BGSHotloadCompletedEvent const &);
template void BSTEventSource<TESDataHandlerPostBuildFileListEvent>::Notify(TESDataHandlerPostBuildFileListEvent const &);
template bool BSResource::EntryQueue<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>>::Pop(BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs> *&);
template void * BSTSingletonSDMOpStaticBuffer<Calendar>::QBuffer();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScatterTable<unsigned int, bool>>>::QContainsKey(unsigned int const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::QContainsKey(BSFixedString const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BSFixedString const &) const;
template struct Emit<const ExtraDataList & (BGSInventoryItem::Stack::*)() const, &BGSInventoryItem::Stack::QExtra>;
template struct Emit<void (*)(BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &), &QGlobalScriptVM>;
template bool BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager, BSTSingletonSDMOpStaticBuffer<Projectile::Manager>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>>>::QInitialized();
template TESDataHandlerPostBuildFileListSource & BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource>::QInstance();
template BGSObjectVisibilityManager & BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance();
template NavMeshObstacleCoverManager & BSTSingletonImplicit<NavMeshObstacleCoverManager>::QInstance();
template BGSAnimationSubGraphDataSingleton & BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSStoryManager & BSTSingletonSDM<BGSStoryManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameVM & BSTSingletonSDM<GameVM, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Projectile::Manager & BSTSingletonSDM<Projectile::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template TESIdleManager & BSTSingletonSDM<TESIdleManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSAnimationSubGraphDataSingleton & BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>>>::QInstance();
template BGSStoryManager & BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager, BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>::QInstance();
template GameVM & BSTSingletonSDMBase<BSTSDMTraits<GameVM, BSTSingletonSDMOpStaticBuffer<GameVM>>>::QInstance();
template Projectile::Manager & BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager, BSTSingletonSDMOpStaticBuffer<Projectile::Manager>>>::QInstance();
template TESIdleManager & BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::QInstance();
template BGSStoryManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager, BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>::QInstancePtr();
template GameVM *& BSTSingletonSDMBase<BSTSDMTraits<GameVM, BSTSingletonSDMOpStaticBuffer<GameVM>>>::QInstancePtr();
template Projectile::Manager *& BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager, BSTSingletonSDMOpStaticBuffer<Projectile::Manager>>>::QInstancePtr();
template PlayerRegionState *& BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState, BSTSingletonSDMOpStaticBuffer<PlayerRegionState>>>::QInstancePtr();
template struct Emit<const BGSInventoryList * (TESObjectREFR::*)() const, &TESObjectREFR::QInventoryList>;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::QKey() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, TESForm *>::QKey() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, bool>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::QKey() const;
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, BGSRelationship *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSStaticArray<TESFile *>::QNumElements() const;
template BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template char const *const & HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::QValue() const;
template TESForm *const & BSTScatterTableDefaultKVStorage<unsigned int, TESForm *>::QValue() const;
template bool const & BSTScatterTableDefaultKVStorage<unsigned int, bool>::QValue() const;
template TESForm *const & BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::QValue() const;
template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::QValue() const;
template BGSRelationship *const & BSTScatterTableDefaultKVStorage<unsigned __int64, BGSRelationship *>::QValue() const;
template TESForm *const & BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool const & BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template char const *const & BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template TESForm *const & BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const & BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSRelationship *const & BSTScatterTableEntry<unsigned __int64, BGSRelationship *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template TESDataHandlerPostBuildFileListSource *& BSTSingletonExplicit<TESDataHandlerPostBuildFileListSource>::QinstancePtr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSScript::IVirtualMachine>::Release(BSScript::IVirtualMachine *);
template void BSTSmartPointerIntrusiveRefCount<NavMesh>::Release(NavMesh *);
template void NiPointer<PlayerCharacter>::Release(PlayerCharacter *);
template void BSTArray<TESFile *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESForm *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::RemoveAll();
template void NiTPointerListBase<DFALL<NiTListItem<TESForm *>>, TESForm *>::RemoveAll();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, TESForm *, BSTDefaultScatterTable<unsigned int, TESForm *>>>::RemoveAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::RemoveAt(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::RemoveAt(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &);
template BGSAddonNode * NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::RemoveAt(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &);
template void BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<NavMesh *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::RemoveLast();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, TESForm *>::Set(unsigned int const &, TESForm *const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, TESForm *>::Set(BSTScatterTableDefaultKVStorage<unsigned int, TESForm *> const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::Set(BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>> const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::Set(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, bool, BSTDefaultScatterTable<unsigned int, bool>>>::SetAt(unsigned int const &, bool const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>>>::SetAt(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, TESForm *, BSTDefaultScatterTable<BSFixedString, TESForm *>>>::SetAt(BSFixedString const &, TESForm *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::SetAt(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template void NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::SetAt(unsigned int, BGSAddonNode *const &);
template void NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::SetAt(unsigned int, TESObjectCELL *const &);
template struct Emit<bool (TESForm::AllFormsByEditorID::*)(const char *, TESForm *), &TESForm::AllFormsByEditorID::SetAt>;
template unsigned int NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::SetAtGrow(unsigned int, BGSAddonNode *const &);
template unsigned int NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::SetAtGrow(unsigned int, TESObjectCELL *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, bool const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, char const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, TESForm *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template struct Emit<void (TESDataHandler::*)(bool), &TESDataHandler::SetConstructingObject>;
template struct Emit<void (BGSInventoryItem::Stack::*)(unsigned int), &BGSInventoryItem::Stack::SetCount>;
template struct Emit<void (TESObjectREFR::*)(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>), &TESObjectREFR::SetExtra>;
template struct Emit<void (TESObjectREFR::*)(bool), &TESObjectREFR::SetForcedPersistent>;
template void NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::SetGrowBy(unsigned int);
template struct Emit<void (TESDataHandler::*)(bool), &TESDataHandler::SetLoadingFiles>;
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::SetNextFreeEntry(unsigned int);
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::SetNotInUse();
template struct Emit<void (TESObjectREFR::*)(bool), &TESObjectREFR::SetRefOriginalPersistent>;
template struct Emit<void (TESDataHandler::*)(bool), &TESDataHandler::SetSaveLoad>;
template void NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::SetSize(unsigned int);
template void NiTArray<TESObjectCELL *, NiTMallocInterface<TESObjectCELL *>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *>::SetValue(char const *const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, bool>::SetValue(bool const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, TESForm *>::SetValue(TESForm *const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::SetValue(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableEntry<unsigned int, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
template void BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, char const *, ::BSTScatterTableDefaultKVStorage>::SetValue(char const *const &);
template void BSTScatterTableEntry<BSFixedString, TESForm *, ::BSTScatterTableDefaultKVStorage>::SetValue(TESForm *const &);
template void BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<TESForm *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<TESForm *, 8>::Swap(TESForm **, TESForm **);
template unsigned int BSResource::EntryBucketQueue<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>, 32>::UpdateStep();
template void std::unique_ptr<InitJL, std::default_delete<InitJL>>::_Delete();
template BSTArrayIterator<BSTEventSink<AnimationDataCleanupEvent> *> BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<AnimationDataSetupEvent> *> BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BGSHotloadCompletedEvent> *> BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *> BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSDefaultObject *> BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESFile *> BSTArray<TESFile *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESObjectWEAP *> BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<NiPointer<BSLensFlareSpriteRenderData>> BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSInventoryItem> BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::begin();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::begin();
template BSTArrayIterator<BSTEventSink<AnimationDataCleanupEvent> *> BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<AnimationDataSetupEvent> *> BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BGSHotloadCompletedEvent> *> BSTArray<BSTEventSink<BGSHotloadCompletedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *> BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSDefaultObject *> BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<TESFile *> BSTArray<TESFile *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<TESObjectWEAP *> BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<NiPointer<BSLensFlareSpriteRenderData>> BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSInventoryItem> BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::end();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>>>::end();
template TESObjectREFR * NiPointer<TESObjectREFR>::getPtr() const;
template std::default_delete<InitJL> & std::_Unique_ptr_base<InitJL, std::default_delete<InitJL>, 1>::get_deleter();
template void std::unique_ptr<InitJL, std::default_delete<InitJL>>::reset(InitJL *);

#ifdef BETAVERSION
template TESLeveledList * BSBetaDyncast<TESLeveledList *, TESForm *>(TESForm *);
template void BGSDefaultObject::ForEachDefaultObject<FormAdder>(FormAdder &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, TESForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template struct Emit<int (*)(char *, unsigned __int64, const char *, const char *, const char *, const char *), &BSmakepath>;
template ConsoleLog & BSTSingletonSDM<ConsoleLog, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ConsoleLog & BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::QInstance();
template ConsoleLog *& BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::QInstancePtr();
template struct Emit<void (TESDataHandler::*)(bool), &TESDataHandler::SetCheckingModels>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p, const TESForm * a0) { ::new (p) TESForm::AutoWarningScope(a0); }
void EmitCall2(TESForm::AutoWarningScope *p) { p->TESForm::AutoWarningScope::~AutoWarningScope(); }
#endif
#pragma inline_depth()
