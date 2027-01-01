#include "bsanimation/bsanimationloadorderevent.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/animation/bgssynchronizedanimationmanager.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern const char SyncAnimDataRelativePathSC[34];
extern const char ResolvedSyncAnimFilePathSC[21];

SettingT<INISettingCollection> fMaxTimeToMarkSecS("fMaxTimeToMarkSec:Animation", 3.0f);
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);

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

BSEventNotifyControl BGSSynchronizedAnimationManager::ProcessEvent(const AnimationDataCleanupEvent &arAnimationDataCleanupEvent,
                                                                   BSTEventSource<AnimationDataCleanupEvent> *apTEventSource) {
    ClearAllSyncAnimData();
    return Continue;
}

SynchronizedAnimationSingleton::~SynchronizedAnimationSingleton() {}

void SynchronizedAnimationSingleton::SynchronizedAnimationCallbackImpl(hkbClipGenerator &arHkbClipGenerator,
                                                                       const hkbContext &arHkbContext) {}
