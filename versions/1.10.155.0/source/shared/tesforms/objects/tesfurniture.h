#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"

class Actor;
class BGSKeyword;
class BSFurnitureMarker;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint3;
class TESBoundObject;
class TESContainer;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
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
    WorkbenchData();
    void Endian();
    char cType;  // 0x0
};

class TESFurniture : public TESObjectACTI {
public:
    class InstanceData : public TBO_InstanceData {
    };
    struct EntryPointData {
        bool operator==(const TESFurniture::EntryPointData &) const;
        unsigned int uiEntryPoint;  // 0x0
        unsigned int uiFlags;  // 0x4
    };
    TESFurniture();
    virtual ~TESFurniture();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    void LoadFurnitureData(TESFile * apFile);
    virtual void InitItemImpl();
    bool CanSitOn() const;
    bool CanSleepOn() const;
    bool QMustExitToTalk() const;
    bool IsSpecial() const;
    bool GetMarkerEnabled(unsigned int aiMarkerIndex) const;
    void SetMarkerEnabled(unsigned int aiMarkerIndex, bool abVal);
    bool QDisablesActivation() const;
    bool QIsPerch() const;
    bool QPlayAnimWhenFull() const;
    bool QEnterWithWeaponDrawn() const;
    bool QAllowAwakeSound() const;
    bool QDropStaticAvoidNode() const;
    void SetDropStaticAvoidNode(bool aFlagValue);
    bool IsWorkbench(const TESObjectREFR * apRef) const;
    WorkbenchData::Type QWorkbenchType() const;
    unsigned int QNumMarkers() const;
    BGSAttachParentArray & QAttachParents();
    TESContainer * GetContainer();
    static bool IsFirstOnly(const TESObjectREFR & arRefrC);
    static bool IsThirdOnly(const TESObjectREFR & arRefrC);
    static bool ShouldPlayerPathTo(const TESObjectREFR & arRefrC);
    static bool CanUseForCombat(const TESObjectREFR & arRefrC);
    static BGSKeyword * GetIgnoreWorkbenchDataKeyword();
    const BSFurnitureMarker * GetMarker(unsigned int aiMarkerIndex);
    void VerifyMarkers(bool abOnModelChanged);
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d);
    BGSKeyword * GetMarkerActorMustHaveKeyword(unsigned int auiMarkerIndex);
    void SetMarkerActorMustHaveKeyword(unsigned int auiMarkerIndex, BGSKeyword * apKeyword);
    unsigned int GetEntryPointFlags(unsigned int auiEntryPoint) const;
    void SetEntryPointFlags(unsigned int auiEntryPoint, unsigned int auiFlags);
    TESForm * QAssociatedForm() const;
    void SetAssociatedForm(TESForm *);
    virtual bool LoopingActivate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR * apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> & arstrResultString);
    NiPoint3 GetMarkerTargetOffset(unsigned int, float);
    float GetMarkerHeadingOffset(unsigned int);
    static void ServeTime(char acButtonPressed);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *, bool, TESObjectREFR *, float) const;
    bool ShouldPrioritizeForMultiActorUse(Actor & arActor, TESObjectREFR & arRef);
    void HandleMultiActorFurniture(TESObjectREFR & arFurnitureRef, TESObjectREFR & arInteractingRefr, bool abEntering) const;
    void HandleMultiActorFurnitureFullOnLoad(TESObjectREFR & arFurnitureRef) const;
    void HandleMultiActorFurnitureFullRevert(TESObjectREFR & arFurnitureRef) const;
    bool ShouldIgnoreNavmeshObstacleCutting() const;
    virtual bool GetObstacle() const;
protected:
    void ClearContainer();
    TESContainer * GetOrAddContainer();
    void SetCanSitOn(bool abVal);
    void SetCanSleepOn(bool abVal);
    void SetupSpecial();
    void SetMustExitToTalk(bool abVal);
public:
    static const unsigned int uiTypeID;
protected:
    BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator> EntryPointDataArray;  // 0x148
    BGSAttachParentArray AttachParents;  // 0x160
    WorkbenchData WBData;  // 0x178
    unsigned int iFurnFlags;  // 0x17c
    TESForm * pAssociatedForm;  // 0x180
    BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator> MarkersArray;  // 0x188
};
