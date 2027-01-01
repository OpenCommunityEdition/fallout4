#pragma once
#include "bscore/bstevent.h"
#include "game/magic/referenceeffect.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"
#include "shared/misc/bgsattachtechniques.h"
#include "shared/tempeffects/bstempeffect.h"

class BGSArtObject;
class BGSArtObjectCloneTask;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BShkbAnimationGraph;
class NiAVObject;
class NiRTTI;
class ReferenceEffectController;
struct BSAnimationGraphEvent;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    enum Flags {
        ATTACHED = 1,
        THIRDPERSON,
        WAITING = 4,
        DONE = 8,
        ART_READY = 16,
    };
    virtual const NiRTTI * GetRTTI() const;
    ModelReferenceEffect(ReferenceEffectController & arController);
    ModelReferenceEffect();
    virtual ~ModelReferenceEffect();
    NiAVObject * GetArtObject3D() const;
    virtual NiAVObject * Get3D() const;
    virtual bool Init();
    virtual bool Update(float afTimeDelta);
    virtual void UpdatePosition();
    virtual void UpdateParentCell(NiAVObject * apRoot);
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual NiAVObject * GetAttachRoot();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    BGSArtObject * QArtObject() const;
    bool IsFlagSet(ModelReferenceEffect::Flags aeFlag) const;
    void SetFlag(ModelReferenceEffect::Flags aeFlag, bool abValue);
    virtual bool GetAttached() const;
protected:
    virtual void DetachImpl();
    bool AttachHitEffectArt();
    void DetachHitEffectArt();
    void SwitchFirstThirdPerson();
    bool CheckArtReady();
private:
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspNewAnimGraphMgr, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspOldAnimGraphMgr);
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> > & arChannelA);
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & arspAnimGraph);
    void RestoreLoadedAnimationData();
    void FinishArtReady();
public:
    static const NiRTTI ms_RTTI;
protected:
    RefAttachTechniqueInput HitEffectArtData;  // 0x68
    BGSLoadGameSubBuffer LoadedDataSubBuffer;  // 0xb0
    BGSArtObject * pArtObject;  // 0xb8
    NiPointer<BGSArtObjectCloneTask> spCloneTask;  // 0xc0
    NiPointer<NiAVObject> spArtObject3D;  // 0xc8
    unsigned int uiFlags;  // 0xd0
};
