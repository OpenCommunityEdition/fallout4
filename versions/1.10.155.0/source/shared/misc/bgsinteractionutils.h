#pragma once
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class TESIdleForm;
namespace AnimationSystemUtils { struct UtilsClipData; }
namespace InteractionUtils { struct EntryPoint; struct InteractionData; }

namespace InteractionUtils {

struct InteractionData {
    InteractionData(const InteractionUtils::InteractionData &);
    InteractionData(const TESIdleForm & arIdleToPlayC, const BSFixedString & arDynamicAnimationFilenameC, const SubgraphIdentifier & arIdentifierC);
    InteractionUtils::InteractionData & operator=(const InteractionUtils::InteractionData &);
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;  // 0x0
    SubgraphIdentifier Identifier;  // 0x20
    const BSFixedString DynamicAnimationFilename;  // 0x28
    const TESIdleForm & rIdleToPlay;  // 0x30
};

struct InteractionCombatData {
    InteractionCombatData(const AnimationClipDataSingleton::AnimationClipData & arClipData, const SubgraphIdentifier & arIdentifier, const BSFixedString & arEventName, bool abMotionDriven);
    AnimationClipDataSingleton::AnimationClipData ClipData;  // 0x0
    SubgraphIdentifier Identifier;  // 0x10
    BSFixedString EventName;  // 0x18
    bool bMotionDriven;  // 0x20
};

struct EntryPoint {
    NiPoint3 Position;  // 0x0
    const TESIdleForm * pIdle;  // 0x10
    SubgraphIdentifier SubGraphID;  // 0x18
    float fRotation;  // 0x20
    float fLeftFootAnimTime;  // 0x24
    float fRightFootAnimTime;  // 0x28
};

struct MarkerData {
    unsigned int iMarkerId;  // 0x0
    BSScrapArray<InteractionUtils::EntryPoint> EntriesA;  // 0x8
};

}  // namespace InteractionUtils
