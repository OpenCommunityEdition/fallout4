#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/uidebug.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/pipboyinventorydata.h"
#ifdef BETAVERSION
class HUDActiveEffectsOverlay;
#endif

class ActiveEffect;
struct ActiveEffectIcon;
struct EndLoadGameEvent;
struct PlayerActiveEffectData;
struct PlayerActiveEffectIcons;
struct PlayerActiveEffectIconsEvent;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace PlayerActiveEffectChanged { struct Event; }

enum EffectIconColor {
    EIC_GREEN,
    EIC_YELLOW,
    EIC_ORANGE,
    EIC_RED,
    EIC_COUNT,
};

struct ActiveEffectIcon {
    PipboyInventoryData::ITEM_ICON_ID eIcon;
    EffectIconColor eColor;
};

struct PlayerActiveEffectData {
    PlayerActiveEffectData(const BSTSmartPointer<ActiveEffect> &arspEffect);
    bool operator==(const PlayerActiveEffectData &arRHS) const;
    bool ShouldDisplayOnPipboy() const;
    bool ShouldDisplayOnHUD() const;
    bool ShouldStore() const;
    bool IsDetrimental() const;
    float GetFullDuration() const;
    PipboyInventoryData::ITEM_ICON_ID QItemIconID() const;
    EffectIconColor QColor() const { return eColor; }
    const BSTSmartPointer<ActiveEffect> &QEffect() const { return spEffect; }
private:
    BSTSmartPointer<ActiveEffect> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

struct PlayerActiveEffectIcons {
    typedef unsigned __int64 BitFieldType;
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons &arRHS);
    PlayerActiveEffectIcons();
    PlayerActiveEffectIcons &operator=(const PlayerActiveEffectIcons & arRHS);
    bool operator==(const PlayerActiveEffectIcons &arRHS) const;
    void SetIcon(const PlayerActiveEffectData &arIconData);
    void GetIconArray(BSScrapArray<ActiveEffectIcon> &arOutArray) const;
    bool HasIcons() const;
private:
    unsigned __int64 GetMergedField() const;
    static const unsigned int NumBitsInField;
    static const unsigned int NumBytesInArray;
    unsigned __int64 pEffectIconA[4];
};

struct PlayerActiveEffectIconsEvent : public BSTValueEvent<PlayerActiveEffectIcons> {
    PlayerActiveEffectIconsEvent(const PlayerActiveEffectIcons &arValue) : BSTValueEvent(arValue) {}
    PlayerActiveEffectIconsEvent(BSTValueEventFlag) {}
};

class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>,
#ifdef BETAVERSION
        public nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay> > {
#else
        public nsUIDebug::UIDebugLogger_NoOp {
#endif
public:
    typedef BSTSmallArray<PlayerActiveEffectData, 64> PlayerActiveEffects;
    HUDActiveEffectsModel();
    virtual ~HUDActiveEffectsModel();
    void UpdateHUDModel();
private:
    virtual BSEventNotifyControl ProcessEvent(const EndLoadGameEvent &, BSTEventSource<EndLoadGameEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event &, BSTEventSource<PlayerActiveEffectChanged::Event> *);
    void PopulateActiveEffects();
    void AddActiveEffect(const PlayerActiveEffectData &arEffectData);
    void RemoveActiveEffect(const PlayerActiveEffectData &arEffectData);
    BSTSmallArray<PlayerActiveEffectData, 64> PlayerActiveEffectsA;
    BSSpinLock PlayerActiveEffectsLock;
    BSTValueEventSource<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
};
