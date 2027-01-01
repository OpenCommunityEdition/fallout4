#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
class TESObjectREFR;
class bhkWorld;
struct PositionPlayerEvent;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;

class BSTerrainEffect : public BSTempEffect, public BSTEventSink<PositionPlayerEvent> {
public:
    class BoneAdjustment {
    public:
        BoneAdjustment(NiAVObject * apBone);
        BoneAdjustment();
        NiAVObject * QBone();
        void ApplyAdjustment();
        void SampleHeight(float afModelBaseHeight);
        void SampleOrientation(const NiMatrix3 & arWorldToSkin);
    private:
        NiMatrix3 Rotation;  // 0x0
        NiAVObject * pBone;  // 0x30
        float fZOffset;  // 0x38
    };
    virtual bool SetupTerrainEffect(const char * apEffectName, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, unsigned int auiPhysWorldCollisionGroup);
    BSTerrainEffect();
    virtual ~BSTerrainEffect();
    void BeginEffect();
    NiNode *QModel() { return spModel; }
    void SetFollowNode(NiAVObject * apFollowNode);
    virtual TEMP_EFFECT_TYPE GetType() const { return TEMP_EFFECT_TERRAIN; }
    virtual bool Update(float afTimeDelta);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
private:
    void SampleAdjustments(BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> & arAdjustmentsA);
    void ApplyAdjustments();
    bool InitializeModel(const char * apModelName);
    NiQuaternion Orientation;  // 0x38
    NiPoint3 Position;  // 0x48
    BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> TerrainAdjustmentsA;  // 0x58
    BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> DynamicAdjustmentsA;  // 0x70
    NiPointer<NiNode> spModel;  // 0x88
    BSResource::ID ModelID;  // 0x90
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x9c
    NiPointer<bhkWorld> spPhysWorld;  // 0xa0
    unsigned int uiPhysGroup;  // 0xa8
    NiPointer<NiAVObject> spFollowNode;  // 0xb0
};
