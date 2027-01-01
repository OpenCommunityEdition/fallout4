#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSAddonNode;
class BGSSoundDescriptorForm;
class BSFixedString;
class BSValueNode;
class NiAVObject;
class NiNode;
class NiRTTI;
class TESFile;
class TESObjectLIGH;

struct ADDON_DATA {
    unsigned short usMasterParticleCap;
    unsigned char cFlags;
};

class BGSAddonNode : public TESBoundObject, public BGSModelMaterialSwap {
public:
    BGSAddonNode();
    virtual ~BGSAddonNode();
    unsigned int GetIndex() const { return iIndex; }
    void SetIndex(unsigned int aiIndex) { iIndex = aiIndex; }
    BGSSoundDescriptorForm *GetSound() const { return pSound; }
    TESObjectLIGH *GetLight() const { return pLight; }
    void SetLight(TESObjectLIGH *);
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    bool CheckIsModelMasterParticleSystem();
    unsigned short GetMasterParticleCap() { return Data.usMasterParticleCap; }
    void SetMasterParticleCap(unsigned short);
    bool IsMasterParticleSystem() { return (Data.cFlags & 1) ? true : false; }
    void SetMasterParticleSystem(bool);
    bool QAlwaysLoaded() const { return (Data.cFlags >> 1) & 1; }
    void SetAlwaysLoaded(bool);
    static BGSAddonNode *GetAddOnNodeByMPSIndex(unsigned int auiMPSIndex);
    static void AddAttachedMasterParticleSystemsToManager(NiNode &arRootNode);
    void AddMasterParticleSystemToManager(BSValueNode *apValueNode);
    static void ForceLoadMasterParticleSystem(unsigned int auiMPSIndex);
    static const unsigned int ADDON_MASTER = 1;
    static const unsigned int ADDON_ALWAYS_LOADED = 2;
protected:
    unsigned int iIndex;
    BGSSoundDescriptorForm *pSound;
    TESObjectLIGH *pLight;
    ADDON_DATA Data;
    BSNonReentrantSpinLock MasterParticleLock;
};

class BGSAddonNodeSoundHandleExtra : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    BGSAddonNodeSoundHandleExtra(NiAVObject &arRoot, const BGSSoundDescriptorForm &arSound);
    virtual ~BGSAddonNodeSoundHandleExtra();
    static const BSFixedString &Tag() { return *pTag; }
    static void InitSDM();
    static void KillSDM();
    static void UpdateLoopingSounds();
    static void RevertLoopingSounds();
    static const NiRTTI ms_RTTI;
    static BSFixedString *pTag;
    BSSoundHandle SoundHandle;
};
