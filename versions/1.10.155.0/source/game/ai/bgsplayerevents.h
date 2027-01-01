#pragma once
#include "bsmain/bspointerhandle.h"

class TESObjectREFR;
struct PickRefUpdateEvent;
struct PositionPlayerEvent;
template <int T, int U> class BSUntypedPointerHandle;

struct PositionPlayerEvent {
    enum EVENT_TYPE {
        PRE_POSITION_PLAYER,
        POSITION_PLAYER_PRE_UPDATE_PACKAGES,
        POSITION_PLAYER_POST_UPDATE_PACKAGES,
        POST_POSITION_PLAYER,
        FINISH_POSITION_PLAYER,
    };
    PositionPlayerEvent(PositionPlayerEvent::EVENT_TYPE aeType, bool abNoLoadScreen) : eType(aeType), bNoLoadScreen(abNoLoadScreen) {}
    PositionPlayerEvent::EVENT_TYPE QType() const { return eType; }
    bool QNoLoadScreen() const { return bNoLoadScreen; }
private:
    const PositionPlayerEvent & operator=(const PositionPlayerEvent &);
    PositionPlayerEvent::EVENT_TYPE eType;  // 0x0
    bool bNoLoadScreen;  // 0x4
};

struct PickRefUpdateEvent {
    PickRefUpdateEvent(const PickRefUpdateEvent &);
    PickRefUpdateEvent()
        : Handle(BSUntypedPointerHandle<>::hNull), HasChanged(false), ActivateDistChange(false), ConnectionTypeChange(false) {}
    PickRefUpdateEvent & operator=(const PickRefUpdateEvent &);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;  // 0x0
    bool HasChanged;  // 0x4
    bool ActivateDistChange;  // 0x5
    bool ConnectionTypeChange;  // 0x6
};
