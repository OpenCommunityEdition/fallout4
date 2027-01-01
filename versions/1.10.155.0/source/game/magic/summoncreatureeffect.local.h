#pragma once
#include "bscore/bstevent.h"
#include "game/magic/referenceeffect.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"
#include "shared/tempeffects/bstempeffect.h"

class ActiveEffectReferenceEffectController;
class BGSArtObject;
class BGSArtObjectCloneTask;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BShkbAnimationGraph;
class NiAVObject;
class NiRTTI;
struct BSAnimationGraphEvent;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual const NiRTTI * GetRTTI() const;
    SummonPlacementEffect(NiPoint3 & arLocation, ActiveEffectReferenceEffectController & arController);
    SummonPlacementEffect();
    virtual ~SummonPlacementEffect();
    virtual bool Init();
    virtual bool Update(float afTimeDelta);
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    NiAVObject * QObject();
    bool QAnimationComplete() const;
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
protected:
    bool CheckArtReady();
private:
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & arspAnimGraph);
public:
    static const NiRTTI ms_RTTI;
private:
    BGSArtObject * pArtObject;  // 0x68
    NiPoint3 FixedLocation;  // 0x70
    NiPointer<NiAVObject> spArtObject3D;  // 0x80
    BGSLoadGameSubBuffer LoadedDataSubBuffer;  // 0x88
    NiPointer<BGSArtObjectCloneTask> spCloneTask;  // 0x90
    bool bAnimationComplete;  // 0x98
};
