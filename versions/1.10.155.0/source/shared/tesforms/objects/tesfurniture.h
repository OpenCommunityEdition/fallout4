#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#ifdef BETAVERSION
class NiNode;
#endif

class Actor;
class BGSKeyword;
class BSFurnitureMarker;
class NiAVObject;
class NiPoint3;
class TESBoundObject;
class TESContainer;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T> class NiPointer;

struct WorkbenchData {
    enum Type {
        NONE,
        CREATE_OBJECT,
        SMITHING_WEAPON,
        ENCHANTING,
        LEARN_ENCHANT_EFFECTS,
        ALCHEMY,
        ALCHEMY_EXPERIMENT,
        SMITHING_ARMOR,
        POWER_ARMOR_MOD,
        ROBOT_MOD,
        COUNT,
    };
    WorkbenchData() : cType(0) {}
    void Endian();
    char cType;
};

class TESFurniture : public TESObjectACTI {
public:
    class InstanceData : public TBO_InstanceData {
    };
    struct EntryPointData {
        bool operator==(const TESFurniture::EntryPointData &) const;
        unsigned int uiEntryPoint;
        unsigned int uiFlags;
    };
    TESFurniture();
    virtual ~TESFurniture();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    void LoadFurnitureData(TESFile *apFile);
    virtual void InitItemImpl();
    bool CanSitOn() const;
    bool CanSleepOn() const;
    bool QMustExitToTalk() const;
    bool IsSpecial() const;
    bool GetMarkerEnabled(unsigned int aiMarkerIndex) const;
    void SetMarkerEnabled(unsigned int aiMarkerIndex, bool abVal);
    bool QDisablesActivation() const { return (iFurnFlags >> 25) & 1; }
    bool QIsPerch() const { return (iFurnFlags >> 26) & 1; }
    bool QPlayAnimWhenFull() const { return (iFurnFlags & 0x1000000) != 0; }
    bool QEnterWithWeaponDrawn() const { return (iFurnFlags >> 23) & 1; }
    bool QAllowAwakeSound() const { return (iFurnFlags >> 22) & 1; }
    bool QDropStaticAvoidNode() const { return (iFurnFlags >> 28) & 1; }
    void SetDropStaticAvoidNode(bool aFlagValue);
    bool IsWorkbench(const TESObjectREFR *apRef) const;
    WorkbenchData::Type QWorkbenchType() const { return static_cast<WorkbenchData::Type>(WBData.cType); }
    unsigned int QNumMarkers() const { return MarkersArray.QSize(); }
    BGSAttachParentArray &QAttachParents() { return AttachParents; }
    TESContainer *GetContainer();
    static bool IsFirstOnly(const TESObjectREFR &arRefrC);
    static bool IsThirdOnly(const TESObjectREFR &arRefrC);
    static bool ShouldPlayerPathTo(const TESObjectREFR &arRefrC);
    static bool CanUseForCombat(const TESObjectREFR &arRefrC);
    static BGSKeyword *GetIgnoreWorkbenchDataKeyword();
    const BSFurnitureMarker *GetMarker(unsigned int aiMarkerIndex);
    void VerifyMarkers(bool abOnModelChanged);
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d);
#ifdef BETAVERSION
    virtual bool GetAttachedMarkersVisible(NiAVObject *apObject) const;
    virtual void SetAttachedMarkersVisible(NiAVObject *apObject, bool abVisible);
#endif
    BGSKeyword *GetMarkerActorMustHaveKeyword(unsigned int auiMarkerIndex);
    void SetMarkerActorMustHaveKeyword(unsigned int auiMarkerIndex, BGSKeyword *apKeyword);
    unsigned int GetEntryPointFlags(unsigned int auiEntryPoint) const;
    void SetEntryPointFlags(unsigned int auiEntryPoint, unsigned int auiFlags);
    TESForm *QAssociatedForm() const { return pAssociatedForm; }
    void SetAssociatedForm(TESForm *);
    virtual bool LoopingActivate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef);
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSString &arstrResultString);
    NiPoint3 GetMarkerTargetOffset(unsigned int, float);
    float GetMarkerHeadingOffset(unsigned int);
    static void ServeTime(char acButtonPressed);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *, bool, TESObjectREFR *, float) const;
    bool ShouldPrioritizeForMultiActorUse(Actor &arActor, TESObjectREFR &arRef);
    void HandleMultiActorFurniture(TESObjectREFR &arFurnitureRef, TESObjectREFR &arInteractingRefr, bool abEntering) const;
    void HandleMultiActorFurnitureFullOnLoad(TESObjectREFR &arFurnitureRef) const;
    void HandleMultiActorFurnitureFullRevert(TESObjectREFR &arFurnitureRef) const;
    bool ShouldIgnoreNavmeshObstacleCutting() const;
    virtual bool GetObstacle() const;
protected:
    void ClearContainer();
    TESContainer *GetOrAddContainer();
    void SetCanSitOn(bool abVal);
    void SetCanSleepOn(bool abVal);
    void SetupSpecial();
    void SetMustExitToTalk(bool abVal);
public:
    template <class Functor>
    void ForEachEnabledMarker(Functor &arFunc) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; eresult == BSContainer::Continue && i < MarkersArray.QSize(); ++i) {
            if (GetMarkerEnabled(i))
                eresult = arFunc(i, MarkersArray[i]);
        }
    }

    template <class Functor>
    void ForEachEnabledMarkerIndex(Functor &arFunc) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; eresult == BSContainer::Continue && i < 22; ++i) {
            if (GetMarkerEnabled(i))
                eresult = arFunc(i);
        }
    }
public:
    static const unsigned int uiTypeID = FURN_ID;
protected:
#ifdef BETAVERSION
    BSTArray<unsigned int> uiMarkerPropertiesA;
    TESModel MarkerModel;
#endif
    BSTArray<TESFurniture::EntryPointData> EntryPointDataArray;
    BGSAttachParentArray AttachParents;
    WorkbenchData WBData;
    unsigned int iFurnFlags;
    TESForm *pAssociatedForm;
    BSTArray<BSFurnitureMarker> MarkersArray;
#ifdef BETAVERSION
public:
    static void DoVisualization(TESObjectREFR *apRef, bool abCull);
    static void UnVisualize(NiAVObject *apObject);
    void Visualize(NiAVObject *apObject, TESObjectREFR *apRefr);
    void CreateEntryPointMarkerNode(NiPointer<NiAVObject> &arspOutMarker, const BSFurnitureMarker &arMarker, TESObjectREFR *apRefr, NiPointer<NiNode> spMarkerNode);
#endif
};
