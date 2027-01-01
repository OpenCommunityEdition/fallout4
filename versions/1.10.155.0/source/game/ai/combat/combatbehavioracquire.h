#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#ifdef BETAVERSION
class CombatAcquireSearchDebugData;
#endif

class Actor;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class CombatAcquireObject;
class CombatAimController;
class CombatBehaviorAcquireFurniture;
class CombatBehaviorAcquireItem;
class CombatBehaviorContextAcquireObject;
class CombatController;
class CombatDebugText;
class CombatPath;
class TESObjectREFR;
template <class T> class BGSObjectInstanceT;
template <int T, int U> class BSUntypedPointerHandle;

class CombatAcquireObject {
public:
    CombatAcquireObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BGSObjectInstance & arObject, float afRadius, const NiPoint3 & arLocation, float afAngle) :
        hRef(ahRef),
        Object(arObject),
        fRadius(afRadius),
        Location(arLocation),
        fAngle(afAngle) {
    }
    CombatAcquireObject() : Object(0, 0), fRadius(-1.0f), Location(NiPoint3::ZERO), fAngle(-FLT_MAX) {}
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRef() const { return hRef; }
    const BGSObjectInstance & QObject() const { return Object; }
    float QRadius() const { return fRadius; }
    const NiPoint3 & QLocation() const { return Location; }
    float QAngle() const { return fAngle; }
    void SetRadius(float afRadius) { fRadius = afRadius; }
    bool IsSet() const { return fRadius >= 0.0f; }
    bool IsValid() const;

    void Clear() {
        hRef = BSUntypedPointerHandle<>::hNull;
        Object = BGSObjectInstance(0, 0);
        fRadius = -1.0f;
        Location = NiPoint3::ZERO;
        fAngle = -FLT_MAX;
    }

    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
    BGSObjectInstance Object;  // 0x8
    float fRadius;  // 0x18
    NiPoint3 Location;  // 0x1c
    float fAngle;  // 0x28
};

class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject> {
public:
    void Enter();
    void Update();
    void Exit();
    const CombatAcquireObject & QObject() const { return Object; }
    const CombatAcquireObject & QSecondaryObject() const { return SecondaryObject; }

    ENUM_FORM_ID GetObjectType() {
        return static_cast<ENUM_FORM_ID>(Object.QObject().QObject() ? Object.QObject().QObject()->GetFormType() : 0);
    }

    bool IsFurniture() {
        ENUM_FORM_ID eformType = GetObjectType();
        return eformType == FURN_ID || eformType == TERM_ID;
    }

    bool QHasSecondaryObject() const { return SecondaryObject.IsSet(); }
    void SetObject(const CombatAcquireObject &arObject) { Object = arObject; }
    void SetSecondaryObject(const CombatAcquireObject &arObject) { SecondaryObject = arObject; }

    void ClearObject(const CombatAcquireObject &arObject) {
        if (Object.QObject() == arObject.QObject())
            Object.Clear();
        else if (SecondaryObject.QObject() == arObject.QObject())
            SecondaryObject.Clear();
    }

    bool AcquireObject(const CombatAcquireObject & arObject);
    void StorePath(const NiPointer<CombatPath> &arspPath) { spPath = arspPath; }

    NiPointer<CombatPath> RetrievePath() {
        NiPointer<CombatPath> spcurrentPath = spPath;
        spPath = 0;
        return spcurrentPath;
    }

    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    bool CheckObject(const CombatAcquireObject & arObject) const;
    CombatAcquireObject Object;  // 0x0
    CombatAcquireObject SecondaryObject;  // 0x30
    NiPointer<CombatPath> spPath;  // 0x60
};

class CombatBehaviorFindObject : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject> {
public:
    class SearchData {
    public:
        SearchData(CombatController * apCombatController);
        ~SearchData();
        ACQUIRE_RESULT CheckLocation(const BGSWorldLocation & arWorldLocation, float afDistanceSquared) const;
        float CalculateModifiedMaxRadius(float afObjectScore, float afCurrentScore) const;
        CombatController * pCombatController;  // 0x0
        Actor * pAttacker;  // 0x8
        float fAttackerRadius;  // 0x10
        float fAttackerSpeed;  // 0x14
        BGSWorldLocation AttackerWorldLocation;  // 0x18
        BGSWorldLocation TargetWorldLocation;  // 0x30
        float fCurrentOffensiveScore;  // 0x48
        float fCurrentDefensiveScore;  // 0x4c
        CombatRange AcquireRange;  // 0x50
        bool bTargetUnreachable;  // 0x58
#ifdef BETAVERSION
        NiPointer<CombatAcquireSearchDebugData> spDebugData;  // 0x60
#endif
    };
    class ObjectData {
    public:
        ObjectData(const CombatAcquireObject & arObject, const CombatAcquireObject & arSecondaryObject, float afScore);
        ObjectData(const CombatAcquireObject &, float);
        ObjectData();
        bool operator>(const CombatBehaviorFindObject::ObjectData & arObjectData) const;
        CombatAcquireObject Object;  // 0x0
        CombatAcquireObject SecondaryObject;  // 0x30
        float fScore;  // 0x60
    };
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    void FindWeapons(const CombatBehaviorFindObject::SearchData & arSearchData);
    void FindFurniture(const CombatBehaviorFindObject::SearchData & arSearchData);
    void EvaluateWeapon(TESObjectREFR * apWeaponRef, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, float afDistanceSquared, const CombatBehaviorFindObject::SearchData & arSearchData);
    void EvaluateTurret(TESObjectREFR * apTurret, float afDistanceSquared, const CombatBehaviorFindObject::SearchData & arSearchData);
    void EvaluateArmor(TESObjectREFR * apArmorRef, float afDistanceSquared, const CombatBehaviorFindObject::SearchData & arSearchData);
    BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator> ObjectArray;  // 0x0
    NiPointer<CombatPath> spPath;  // 0x18
};

class CombatBehaviorAcquireItem : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject> {
protected:
    CombatBehaviorAcquireItem(CombatBehaviorAcquireItem & arItem);
public:
    CombatBehaviorAcquireItem(const CombatAcquireObject &arItem) : Item(arItem) {}
    CombatBehaviorAcquireItem() {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    CombatAcquireObject Item;  // 0x8
    AITimer PickupTimer;  // 0x38
    AITimer WaitTimer;  // 0x40
};

class CombatBehaviorAcquireFurniture : public CombatBehaviorAction {
protected:
    CombatBehaviorAcquireFurniture(CombatBehaviorAcquireFurniture & arFurniture);
public:
    CombatBehaviorAcquireFurniture(const CombatAcquireObject &arFurniture) : Furniture(arFurniture) {}
    CombatBehaviorAcquireFurniture() {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatAimController> spAimController;  // 0x8
    CombatAcquireObject Furniture;  // 0x10
};

class CombatBehaviorUseTurret : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer UpdateTimer;  // 0x0
};

class CombatAcquireSearchDebugData : public CombatObject {
public:
    struct ObjectData {
        ObjectData(const CombatAcquireObject & arObject, const CombatAcquireObject & arSecondaryObject, float afScore, ACQUIRE_RESULT aeResult);
        ObjectData() {}
        CombatAcquireObject Object;  // 0x0
        CombatAcquireObject SecondaryObject;  // 0x30
        float fScore;  // 0x60
        ACQUIRE_RESULT eResult;  // 0x64
    };
    CombatAcquireSearchDebugData(Actor *apAttacker = nullptr, Actor *apTarget = nullptr, const CombatRange &arAcquireRange = CombatRange::ZERO);
    virtual ~CombatAcquireSearchDebugData();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatAcquireSearchDebugData");
        return uiclassType;
    }

#ifdef BETAVERSION
    void AddObject(const CombatAcquireObject &arObject, const CombatAcquireObject &arSecondaryObject, float afScore, ACQUIRE_RESULT aeResult);
    void SetObjectResult(const CombatAcquireObject &arObject, ACQUIRE_RESULT aeResult);
    unsigned int QObjectCount() const { return ObjectDataArray.QSize(); }
    const CombatAcquireSearchDebugData::ObjectData &QObjectData(unsigned int auiIndex) const { return ObjectDataArray.GetAt(auiIndex); }
    const NiPoint3 &QAttackerLocation() const { return AttackerLocation; }
    const NiPoint3 &QTargetLocation() const { return TargetLocation; }
    const CombatRange &QAcquireRange() const { return AcquireRange; }
#endif

protected:
    BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator> ObjectDataArray;  // 0x10
    NiPoint3 AttackerLocation;  // 0x28
    NiPoint3 TargetLocation;  // 0x34
    CombatRange AcquireRange;  // 0x40
};
