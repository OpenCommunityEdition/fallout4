#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/tempeffects/bstempeffect.h"

class BGSDecalEmitter;
class BGSImpactData;
class BGSParticleObjectCloneTask;
class BSTempEffectParticle;
class NiAVObject;
class NiNode;
class NiRTTI;
class TESObjectCELL;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

enum TEMPEFFECTPARTICLE_FLAGS {
    TFP_NONE,
    TFP_CACHE,
    TFP_LOAD,
    TFP_FIXLIFETIME = 4,
};

class BSTempEffectParticle : public BSTempEffect {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual ~BSTempEffectParticle();
    static BSTempEffectParticle * Spawn(TESObjectCELL * apCell, float afLifetime, const char * apParticleFilename, const NiMatrix3 & aVector, const NiPoint3 & aPosition, float afScale, unsigned int aiFlags, NiAVObject * apFollowObject);
    static BSTempEffectParticle * Spawn(TESObjectCELL * apCell, float afLifetime, const char * apParticleFilename, const NiPoint3 & aVector, const NiPoint3 & aPosition, float afScale, unsigned int aiFlags, NiAVObject * apFollowObject);
    void PlaySequence(const char * apcSequenceName);
    float GetControllerLifetime(NiAVObject * apAVObject);
    NiAVObject *GetParticleObject() { return spParticleObject; }
    NiAVObject *GetFollowObject() { return spFollowObject; }
    void SetDecalImpactData(BGSImpactData * apObject);
    BGSImpactData * GetDecalImpactData();
    void SetDecalEmitter(BGSDecalEmitter *apObject) { pDecalEmitter = apObject; }
    BGSDecalEmitter * QDecalEmitter();
    virtual TEMP_EFFECT_TYPE GetType() const { return TEMP_EFFECT_PARTICLE; }
    const NiPointer<NiNode> & QParentNode() const;
    void SetParentNode(NiNode *);
    const NiMatrix3 & QRotation() const;
    void SetRotation(const NiMatrix3 &);
    const NiPoint3 & QPosition() const;
    void SetPosition(const NiPoint3 &);
    float QScale() const;
    void SetScale(float);
    unsigned int QFlags() const;
    void SetFlags(unsigned int);
    void StartSounds();
    void StopSounds();
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    bool CheckAttachParticleObject();
private:
    BSTempEffectParticle(const BSTempEffectParticle &);
protected:
    BSTempEffectParticle(TESObjectCELL * apCell, float afLifetime, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > & arModelHandle, NiAVObject * apFollowObject, const NiMatrix3 & arRotation, const NiPoint3 & arPosition, float afScale, unsigned int auiFlags);
    void Init();
    static void ResetGravity(NiAVObject * apObject);
private:
    BSTempEffectParticle & operator=(const BSTempEffectParticle &);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<NiAVObject> spParticleObject;  // 0x30
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;  // 0x38
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;  // 0x40
    NiPointer<NiNode> spParentNode;  // 0x48
    NiMatrix3 Rotation;  // 0x50
    NiPoint3 Position;  // 0x80
    float fScale;  // 0x8c
    unsigned int uiFlags;  // 0x90
    NiPointer<NiAVObject> spFollowObject;  // 0x98
    NiTransform kFollowOffset;  // 0xa0
    BGSImpactData * pDecalImpactData;  // 0xe0
    BGSDecalEmitter * pDecalEmitter;  // 0xe8
    BSSoundHandle Sound1;  // 0xf0
    BSSoundHandle Sound2;  // 0xf8
};
