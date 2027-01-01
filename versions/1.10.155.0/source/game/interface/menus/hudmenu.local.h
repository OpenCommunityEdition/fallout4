#pragma once
#include "bscore/bstevent.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

class ActorValueInfo;
class BSFixedString;
template <class T> class BSTEventSource;
namespace MainStatus { struct StageEvent; }

namespace HUDMenuUtils {

enum SWF_HUD_CODE_FUNCS {
    SHCF_GET_BUTTON_FROM_USER_EVENT,
    SHCF_PLAY_SOUND,
};

}  // namespace HUDMenuUtils

namespace PowerArmorHUDUtils {

struct PowerAmorHUDStatus {
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    const ActorValueInfo *pActorValue;
    const BSFixedString *pColor;
    const BSFixedString *pLamp;
};

class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent> {
public:
    MainStatusHandler();
    virtual ~MainStatusHandler();
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent &arEvt, BSTEventSource<MainStatus::StageEvent> *apSrc);
};

}  // namespace PowerArmorHUDUtils
