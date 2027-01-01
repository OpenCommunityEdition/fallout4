#include <stdlib.h>
#include "bsanimation/bsanimationloadorderevent.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/animation/bgssynchronizedanimationmanager.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SyncData *ReadSyncAnimDataForSubgraph(BSResourceNiBinaryStream &arSyncAnimDataFile, unsigned int auiVersion, bool abAdd);
namespace BSStringUtilities { char *Rstrip(char *apString); }
#undef BS_FILE
#define BS_FILE "..\\Shared\\Animation\\BGSSynchronizedAnimationManager.cpp"
bool GetMatchingSyncEvent(const SubgraphIdentifier &arGraphIdentifier, const TESObjectREFR *apTargetRef, const BSFixedString &arEventName, BSFixedString &arFoundEvent);
extern const char SyncAnimDataRelativePathSC[34];
extern const char ResolvedSyncAnimFilePathSC[21];

SettingT<INISettingCollection> fMaxTimeToMarkSecS("fMaxTimeToMarkSec:Animation", 3.0f);
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);

SyncData *ReadSyncAnimData(BSResourceNiBinaryStream &arSyncAnimDataFile) {
    SyncData *psyncData = 0;
    if (arSyncAnimDataFile) {
        char readData[1024];
        arSyncAnimDataFile.GetLine(readData, 1024, 10);
        BSStringUtilities::Rstrip(readData);
        unsigned short version = atoi(&readData[1]);
        unsigned int uinumSyncData = 1;
        if (version > 1) {
            arSyncAnimDataFile.GetLine(readData, 1024, 10);
            BSStringUtilities::Rstrip(readData);
            uinumSyncData = BSstrtoul(readData, 0, 10);
        }
        for (unsigned int i = 0; i != uinumSyncData; ++i)
            psyncData = ReadSyncAnimDataForSubgraph(arSyncAnimDataFile, version, version > 1);
    }
    return psyncData;
}

bool GetMatchingSyncEvent(const TESObjectREFR *apRef, const BSFixedString &arEventName, const TESObjectREFR *apTargetRef,
    BSFixedString &arFoundEvent) {
    AutoMemContext tempMemContext(MC_HAVOK_BEHAVIOR, true, BS_FILE, 531);
    bool bsyncEvent = false;
    if (apRef && apTargetRef) {
        BSScrapArray<BGSBehaviorRootData> behaviorRootA(5);
        const_cast<TESObjectREFR *>(apRef)->GetBehaviorRootData(false, behaviorRootA);
        for (unsigned int ui = 0; ui < behaviorRootA.QSize() && !bsyncEvent; ++ui)
            bsyncEvent = GetMatchingSyncEvent((&behaviorRootA.GetFirst())[ui].Identifier, apTargetRef, arEventName, arFoundEvent);
    }
    return bsyncEvent;
}

BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DeferredSceneRemovalA;

ChangeRegistrationForTransformDelta::ChangeRegistrationForTransformDelta(Actor &arActor, BGSSynchronizedAnimationInstance &arSyncScene,
                                                                         bool abRegisterScene) : rSyncScene(arSyncScene), rActor(arActor),
                                                                         bRegisterScene(abRegisterScene) {}

namespace BGSSynchronizedAnimationUtils {

const char *GetSyncAnimDataRelativePath() {
    return SyncAnimDataRelativePathSC;
}

const char *GetResolvedSyncAnimFileName() {
    return ResolvedSyncAnimFilePathSC;
}

unsigned int GetCurrentStreamingVersion() {
    return 4;
}

}  // namespace BGSSynchronizedAnimationUtils

void BGSSynchronizedAnimationInstance::removeCharacterFromSceneImpl() {
    if (uiCurrentNumCharactersInScene != 0)
        --uiCurrentNumCharactersInScene;
}

void BGSSynchronizedAnimationInstance::setLocalSceneTimeOffsetImpl(float afTimeOffset) {
    if (uiCharacterUpdated == 0)
        fSceneLocalTimeOffset = afTimeOffset;
    uiCharacterUpdated = uiCharacterUpdated + 1 >= uiCurrentNumCharactersInScene ? 0 : uiCharacterUpdated + 1;
}

namespace {

bool FindUniqueRefFunctor::operator()(const CharacterData &arSyncCharacterData,
                                    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arRef) const {
    return arSyncCharacterData.hRefr == arRef;
}

GetAnimTimeFunctor::GetAnimTimeFunctor(const BSFixedString &arAnimationName,
                                       BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData) : AnimationName(arAnimationName),
                                       ClipData(arClipData) {}

}  // namespace

bool BGSSynchronizedAnimationManager::AreReferencesInSameScene(BSPointerHandle<TESObjectREFR> ahRef1,
    BSPointerHandle<TESObjectREFR> ahRef2) const {
    BSScrapArray<BSPointerHandle<TESObjectREFR> > charactersA;
    BSPointerHandle<TESObjectREFR> id = ahRef1;
    FindSceneCharacters(id, charactersA);
    unsigned int isize = 0xFFFFFFFF;
    unsigned int iretIndex = charactersA.QSize();
    for (unsigned int i = 0; i < iretIndex && isize == 0xFFFFFFFF; ++i) {
        if ((&charactersA.GetFirst())[i] == ahRef2)
            isize = i;
    }
    bool b = isize != 0xFFFFFFFF;
    return b;
}

BSEventNotifyControl BGSSynchronizedAnimationManager::ProcessEvent(const AnimationDataCleanupEvent &arAnimationDataCleanupEvent,
                                                                   BSTEventSource<AnimationDataCleanupEvent> *apTEventSource) {
    ClearAllSyncAnimData();
    return Continue;
}

BGSSynchronizedAnimationManager::SceneEventData::SceneEventData() : Offset(NiTransform::IDENTITY), uiLinkCRC(0) {
}

SynchronizedAnimationSingleton::~SynchronizedAnimationSingleton() {}

void SynchronizedAnimationSingleton::SynchronizedAnimationCallbackImpl(hkbClipGenerator &arHkbClipGenerator,
                                                                       const hkbContext &arHkbContext) {}
