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
    unsigned short usMasterParticleCap;  // 0x0
    unsigned char cFlags;  // 0x2
};

class BGSAddonNode : public TESBoundObject, public BGSModelMaterialSwap {
public:
    BGSAddonNode();
    virtual ~BGSAddonNode();
    unsigned int GetIndex() const;
    void SetIndex(unsigned int aiIndex);
    BGSSoundDescriptorForm * GetSound() const;
    TESObjectLIGH * GetLight() const;
    void SetLight(TESObjectLIGH *);
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool CheckIsModelMasterParticleSystem();
    unsigned short GetMasterParticleCap();
    void SetMasterParticleCap(unsigned short);
    bool IsMasterParticleSystem();
    void SetMasterParticleSystem(bool);
    bool QAlwaysLoaded() const;
    void SetAlwaysLoaded(bool);
    static BGSAddonNode * GetAddOnNodeByMPSIndex(unsigned int auiMPSIndex);
    static void AddAttachedMasterParticleSystemsToManager(NiNode & arRootNode);
    void AddMasterParticleSystemToManager(BSValueNode * apValueNode);
    static void ForceLoadMasterParticleSystem(unsigned int auiMPSIndex);
    static const unsigned int ADDON_MASTER;
    static const unsigned int ADDON_ALWAYS_LOADED;
protected:
    unsigned int iIndex;  // 0xa8
    BGSSoundDescriptorForm * pSound;  // 0xb0
    TESObjectLIGH * pLight;  // 0xb8
    ADDON_DATA Data;  // 0xc0
    BSNonReentrantSpinLock MasterParticleLock;  // 0xc4
};

class BGSAddonNodeSoundHandleExtra : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    BGSAddonNodeSoundHandleExtra(NiAVObject & arRoot, const BGSSoundDescriptorForm & arSound);
    virtual ~BGSAddonNodeSoundHandleExtra();
    static const BSFixedString & Tag();
    static void InitSDM();
    static void KillSDM();
    static void UpdateLoopingSounds();
    static void RevertLoopingSounds();
    static const NiRTTI ms_RTTI;
    static BSFixedString * pTag;
    BSSoundHandle SoundHandle;  // 0x18
};
