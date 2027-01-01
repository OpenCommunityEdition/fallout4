#pragma once
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/packagedata.h"
#ifdef BETAVERSION
class IDebugText;
#endif

class Actor;
class BGSLoadFormBuffer;
class BGSPackageDataNameMap;
class BGSSaveFormBuffer;
class IPackageData;
class IPackageDataAIWorldLocationHandle;
class IPackageDataTypeCheck;
class IProcedureTreeItem;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESPackage;
struct PACK_CUSTOM_DATA;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct PACK_CUSTOM_DATA {
    PACK_CUSTOM_DATA() : iPackageDataCount(0), iTemplateParentFormID(0), iVersion(0) {}
    unsigned int iPackageDataCount;  // 0x0
    unsigned int iTemplateParentFormID;  // 0x4
    unsigned int iVersion;  // 0x8
};

class TESCustomPackageData : public TESPackageData {
public:
    TESCustomPackageData(TESFile * apFile, PACK_CUSTOM_DATA aCustomData);
    TESCustomPackageData();
    virtual ~TESCustomPackageData();
    virtual void Copy(TESPackageData * apCopy, TESForm * apOwner);
    virtual void InitItem(TESForm * apOwner);
    const IProcedureTreeItem * GetProcedureTree() const;
    bool HasNameMap() const;
    void GetNameMap(BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> &arspNameMap) const {
        arspNameMap = spNameMap;
    }
    const BGSPackageDataList & QData() const { return Data; }
    const TESPackage *QTemplateParent() const { return pTemplateParent; }
    const char * GetName(const IPackageData * apPackData) const;
    bool GetPublic(const IPackageData *) const;
    void SetName(const IPackageData * apPackData, const char * acName);
    void SetPublic(const IPackageData *, bool);
    bool QAlwaysRecheckConditions() const { return bAlwaysRecheckConditions; }
    bool IsVersionCurrent(unsigned int auiVersion) const;
    unsigned int QVersion() const { return iVersion; }
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
#ifdef BETAVERSION
    virtual void RenderDebugInfo(IDebugText * apDebugText, Actor * apActor, TESForm * arParentForm) const;
#endif
    void BuildKeepAnEyeOnProcedureTree();
    void InitKeepAnEyeOnPackageData(Actor * apActorToPursue, const IPackageDataAIWorldLocationHandle * apWhileWithinLoc, const IPackageDataAIWorldLocationHandle * apUntilWithinLoc);
    void BuildWarnToLeaveProcedureTree();
    void InitWarnToLeavePackageData(Actor * apActorToPursue, const IPackageDataAIWorldLocationHandle * apWhileWithinLoc);
    void BuildWaitForDialogueProcedureTree();
    void InitWaitForDialoguePackageData();
    void CreateEscortFollowerPackage(Actor & arLeader, const IPackageDataAIWorldLocationHandle * apDestination, float afMinRadius, float afMaxRadius, bool abRideHorse, bool abProtectLeader);
    void BuildFleeProcedureTree();
    void InitFleePackageData(TESObjectREFR * apFleeFromRef, float afFleeDist, float afGoalRadius, float afAvoidNodeRadius, bool abQuiet, bool abFaceFleeTarget);
    static const IPackageDataTypeCheck ** QNumericTypes();
    static const IPackageDataTypeCheck ** QCanBeNullTypes();
    static const IPackageDataTypeCheck ** QReferenceTypes();
    static const IPackageDataTypeCheck ** QLocationTypes();
private:
    static const IPackageDataTypeCheck * pNumericTypesA[0];
    static const IPackageDataTypeCheck * pCanBeNullTypesA[0];
    static const IPackageDataTypeCheck * pReferenceTypesA[0];
    static const IPackageDataTypeCheck * pLocationTypesA[0];
    BGSPackageDataList Data;  // 0x8
    IProcedureTreeItem * pProcedureTree;  // 0x20
    BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> spNameMap;  // 0x28
    TESPackage * pTemplateParent;  // 0x30
    unsigned short iVersion;  // 0x38
    bool bAlwaysRecheckConditions;  // 0x3a
};
