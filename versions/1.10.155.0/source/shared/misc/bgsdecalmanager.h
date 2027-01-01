#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstmessagequeue.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#endif

class BGSDecalEmitter;
class BGSDecalGroup;
class BGSDecalManager;
class BGSDecalNode;
class BGSImpactData;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSTextureSet;
class BSGeometry;
class BSTArrayHeapAllocator;
class BSTempEffect;
class BSTempEffectParticle;
class BSTriShape;
class DECAL_CREATION_DATA;
class HandleManager;
class INIPrefSettingCollection;
class INISettingCollection;
class NiAVObject;
class NiNode;
class NiPoint3;
class TESObjectCELL;
class TESObjectREFR;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T> class BSPointerHandleSmartPointer;
template <class T> class SettingT;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSDeferredDecal { class BSDFDecal; }

class DECAL_CREATION_DATA {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *);
    DECAL_CREATION_DATA(const DECAL_CREATION_DATA &);
    DECAL_CREATION_DATA();
    NiMatrix3 kProjection;  // 0x0
    NiPoint3A pOrigin;  // 0x30
    NiPoint3A pDirection;  // 0x40
    NiPoint3A pSurfaceNormal;  // 0x50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObjRefr;  // 0x60
    NiPointer<NiAVObject> spAVObj;  // 0x68
    NiNode * pClone;  // 0x70
    BGSTextureSet * pTexSet;  // 0x78
    BGSTextureSet * pTexSet2;  // 0x80
    int iIndex;  // 0x88
    float fDecalWidth;  // 0x8c
    float fDecalHeight;  // 0x90
    float fDecalDepth;  // 0x94
    TESObjectCELL * pParentCell;  // 0x98
    float fParallaxOcclusionScale;  // 0xa0
    NiNode * pSkinnedDecalNode;  // 0xa8
    float fSpecular;  // 0xb0
    float fDecalEpsilon;  // 0xb4
    float fPlacementRadius;  // 0xb8
    NiColor fVertexColor;  // 0xbc
    unsigned int iBodyParts;  // 0xc8
    unsigned char cSubTex;  // 0xcc
    bool bPermanent;  // 0xcd
    bool bParallaxOcclusionShadows;  // 0xce
    bool bAlphaTesting;  // 0xcf
    bool bAlphaBlending;  // 0xd0
    bool bMultiplicativeBlending;  // 0xd1
    unsigned char ucParallaxOcclusionMaxPasses;  // 0xd2
    bool bModelSpace;  // 0xd3
    bool bForceFade;  // 0xd4
    bool bTwoSided;  // 0xd5
    bool bPreprocessed;  // 0xd6
    bool bManualSaveLoad;  // 0xd7
    unsigned int uiSceneGraphIndex;  // 0xd8
    float fDecalLifetime;  // 0xdc
    bool bDynamic;  // 0xe0
    bool bUseGbufferNormal;  // 0xe1
#ifdef BETAVERSION
public:
    bool Equal(const DECAL_CREATION_DATA &) const;
#endif
};

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum PendingSkinnedDecalState {
        PSDS_INITIALIZE,
        PSDS_WAIT_FOR_SKINNING,
        PSDS_FINALIZE,
        PSDS_ABORT,
    };
    struct PendingSkinnedDecal {
        NiPointer<BSTempEffect> spTempEffect;  // 0x0
        NiPointer<BSTriShape> spTargetGeom;  // 0x8
        BGSDecalManager::PendingSkinnedDecalState ePendingState;  // 0x10
    };
    BGSDecalManager();
    ~BGSDecalManager();
    void AddDecal(DECAL_CREATION_DATA & arDecalData, bool abForceAdd, BGSDecalGroup * apDecalGroup);
    void AddDecalEmitter(BGSDecalEmitter * apEmitter);
    unsigned int InitializeNonSkinnedDecal(DECAL_CREATION_DATA & arDecalData, bool abForceAdd);
private:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA & arDecalData, BGSDecalNode * apDecalNode, BSTriShape * apGeom);
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA & arDecalData);
    void ProcessQueuedSkinnedDecals();
    void UpdateDecals();
    BGSDecalNode * FindBGSDecalNode(NiNode * apRoot, bool abSkinnedNode);
    BGSDecalNode * CreateDecalNode(NiNode * apRoot, bool abSkinnedNode);
private:
    bool RemoveDecal(NiPointer<BSTempEffect> & auiEffectID, unsigned int abPermanent);
public:
    void RemoveDecal(unsigned int auiEffectID, bool abPermanent);
    void RemoveStaticDecalsIntersecting(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > & arspRef);
private:
    void RemoveAllDecals();
public:
    void RemoveAllDecals(bool abSkipPermanent);
    void RemoveAllDecalsFrom3D(const BSGeometry * apGeom);
    void RemoveAllDecalsFromCell(const TESObjectCELL * apCell);
    void FadeOldestSkinnedDecal();
    void SaveAllDecals(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadAllDecals(BGSLoadGameBuffer * apLoadGameBuffer);
    static bool IsValidDecalImpact(TESObjectREFR * apCollidee);
    void Spray(int, NiPoint3 *, NiPoint3 *, float, float, float, float);
    BSDeferredDecal::BSDFDecal * GetDecal(BSTempEffect * apEffect) const;

    template <class Functor>
    void ForEachDecal(const Functor &arFunctor) const {
        kDecalA.ForEach(arFunctor);
    }

    template <class Functor>
    void ForEachPermanentDecal(const Functor &arFunctor) const {
        kPermanentDecalA.ForEach(arFunctor);
    }

private:
    void DoRemoveDecal(unsigned int uiDecalID, bool abPermanent);
    void ClearDecalsThisFrame();
    void UpdateDecalEmitters();
    void QueueSkinnedDecal(BSTempEffect * apTempEffect, BSTriShape * apGeom);
    void UpdateDecalNodeA();
    bool FindDecal(NiPointer<BSTempEffect> & arTempEffect, unsigned int uiEffectID, bool abPermanent);
    bool RemovePermanentDecal(NiPointer<BSTempEffect> & arTempEffect, unsigned int uiEffectID);
    void RemoveAllPermanentDecals();
    void UpdateDecalLighting(NiAVObject & arAVObject, unsigned short & arStencilRef);
public:
    static SettingT<INIPrefSettingCollection> iMaxDecalsPerFrame;
    static SettingT<INIPrefSettingCollection> iMaxSkinDecalsPerFrame;
    static SettingT<INIPrefSettingCollection> iMaxDecals;
    static SettingT<INISettingCollection> iMaxSkinDecalPerActor;
    static SettingT<INISettingCollection> iMaxSkinDecals;
    static SettingT<INISettingCollection> fDecalLifetime;
    static SettingT<INISettingCollection> bDecalMultithreaded;
    static SettingT<INISettingCollection> bDecals;
    static SettingT<INISettingCollection> bSkinnedDecals;
    static SettingT<INISettingCollection> bForceAllDecals;
    static SettingT<INISettingCollection> bAllowDecalsOnAlpha;
private:
    static const unsigned int MAX_DYNAMIC_OBJECTS_WITH_DECALS;
public:
    unsigned int uiDecalsThisFrame;  // 0x4
    unsigned int uiSkinnedDecalsThisFrame;  // 0x8
    unsigned int uiDecalCount;  // 0xc
    unsigned int uiSkinnedDecalCount;  // 0x10
#ifdef BETAVERSION
    int iDecalDebugFlags;  // 0x14
private:
    NiPointer<NiNode> spDebugDecalBox;  // 0x18
public:
#endif
private:
    BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128> PendingSkinnedDecalAttachQueue;  // 0x80
    BSTArray<BGSDecalEmitter *, BSTArrayHeapAllocator> DecalEmitterA;  // 0x2180
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;  // 0x2198
    unsigned int uiDecalNodeARemoveIter;  // 0x21b0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;  // 0x21b8
    unsigned int uiNextDecalWriteIdx;  // 0x21d0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;  // 0x21d8
    unsigned int uiDynamicObjects[63];  // 0x21f0
};

class BGSDecalEmitter {
public:
    BGSDecalEmitter(BSTempEffectParticle * apParticleData, BGSImpactData * apImpactData, int aiNumDecals);
    ~BGSDecalEmitter();
    void Update();
    bool GetFinished() { return bFinished; }
    void RemoveDecalEmitterFromParticleEffect();
    const BSTempEffectParticle *QParticleData() { return spParticleData; }
private:
    int iDecalsToEmit;  // 0x0
    bool bFinished;  // 0x4
    BGSImpactData * pDecalImpactData;  // 0x8
    NiPointer<BSTempEffectParticle> spParticleData;  // 0x10
};

class BGSDecalGroup {
public:
    BGSDecalGroup(bool abPermanent, bool abManualSaveLoad) : bPermanentGroup(abPermanent), bManualSaveLoad(abManualSaveLoad) {}
    BGSDecalGroup();
    ~BGSDecalGroup();
    void AddDecalID(unsigned int auiDecalID) { kDecalGroupA.Add(auiDecalID); }
    void RemoveDecalID(unsigned int);
    void RemoveAllDecals();
    bool QManualSaveLoad() { return bManualSaveLoad; }
    void SaveDecalGroup(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadDecalGroup(BGSLoadGameBuffer * apLoadGameBuffer);
private:
    bool bPermanentGroup;  // 0x0
    bool bManualSaveLoad;  // 0x1
    BSTArray<unsigned int, BSTArrayHeapAllocator> kDecalGroupA;  // 0x8
    BSTArray<DECAL_CREATION_DATA *, BSTArrayHeapAllocator> PendingDecalsA;  // 0x20
};
