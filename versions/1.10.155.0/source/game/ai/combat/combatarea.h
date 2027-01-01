#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#ifdef BETAVERSION
class CombatDebugText;
#endif

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class BSPathingLocation;
class BSTArrayHeapAllocator;
class CombatActorKilledEvent;
class CombatController;
class CombatGroupMergedEvent;
class CombatHoldPositionAreaInvalidatedEvent;
class CombatPathingRequest;
class IAIWorldLocation;
class NiPoint3;
class TESForm;
class TESObjectREFR;
template <class T, class U> struct BSTTuple;
template <int T, int U> class BSUntypedPointerHandle;
namespace CombatMathUtilities { class GenericShape; }

class CombatArea : public CombatObject {
public:
    enum PRIORITY {
        NONE,
        LOW,
        MEDIUM,
        HIGH,
        VERY_HIGH,
        CRITICAL,
        PRIORITY_COUNT,
    };
    virtual bool CheckLocation(const NiPoint3 &, float) const = 0;
    virtual bool CheckLocation(const BGSWorldLocation &, float) const = 0;
    virtual bool CheckLocation(const BSPathingLocation &, float) const = 0;
    virtual bool CheckStraightLine(const NiPoint3 &, NiPoint3 &) const = 0;
    virtual BGSWorldLocation GetWorldLocation() const = 0;
    virtual void SetupPathingRequest(CombatPathingRequest *) const = 0;
    virtual float CalculateDistance(const NiPoint3 &) const = 0;
    virtual void Update();
    virtual void ClearCombatController() { pCombatController = 0; }
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &) const = 0;
    virtual void CreateDebugGeometry(BSGeometryConstructor &) const = 0;
    virtual void DisplayDebugTextInternal(const CombatDebugText & arDebugText) const;
#endif
    CombatArea(CombatController *apCombatController)
        : pCombatController(apCombatController), pOwner(0), ePriority(LOW), bEnabled(true), bActive(true) {}
    CombatArea() {}
    virtual ~CombatArea();
    void ForceTriggerUpdate() { UpdateTimer.ForceTrigger(); }
    bool CheckShouldUpdate() const { return UpdateTimer.Check() && bEnabled; }
    void SetPriority(CombatArea::PRIORITY aePriority) { ePriority = aePriority; }
    CombatArea::PRIORITY QPriority() const { return ePriority; }
    void SetEnabled(bool abValue) { bEnabled = abValue; }
    bool QEnabled() const { return bEnabled; }
    bool QActive() const { return bActive; }
    void SetOwner(TESForm * apOwner) { pOwner = apOwner; }
    TESForm * QOwner() const { return pOwner; }
    void SetCombatController(CombatController * apCombatController) { pCombatController = apCombatController; }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned short GetShapeID();
protected:
    CombatController * pCombatController;  // 0x10
    TESForm * pOwner;  // 0x18
    AITimer UpdateTimer;  // 0x20
    CombatArea::PRIORITY ePriority;  // 0x28
    bool bEnabled;  // 0x2c
    bool bActive;  // 0x2d
};

class CombatAreaShape : public CombatArea {
public:
    CombatAreaShape(CombatController * apCombatController, TESForm * apSpace, const CombatMathUtilities::GenericShape & arShape);
    CombatAreaShape() {}
    const CombatMathUtilities::GenericShape & QShape() const { return Shape; }
    TESForm * QSpace() const { return pSpace; }
    virtual bool CheckLocation(const BSPathingLocation & arLocation, float afBufferRadius) const;
    virtual bool CheckLocation(const BGSWorldLocation & arLocation, float afBufferRadius) const;
    virtual bool CheckLocation(const NiPoint3 & arLocation, float afBufferRadius) const;
    virtual bool CheckStraightLine(const NiPoint3 & arStart, NiPoint3 & arEnd) const;
    virtual BGSWorldLocation GetWorldLocation() const;
    virtual void SetupPathingRequest(CombatPathingRequest * apRequest) const;
    virtual float CalculateDistance(const NiPoint3 & arLocation) const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
    virtual void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
    virtual void DisplayDebugTextInternal(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatAreaShape");
        return uiclassType;
    }
protected:
    void SetShape(const CombatMathUtilities::GenericShape & arShape);
    void SetShapeLocation(const NiPoint3 & arShapeLocation);
    CombatMathUtilities::GenericShape Shape;  // 0x30
    TESForm * pSpace;  // 0xd0
};

class CombatAreaReference : public CombatAreaShape {
public:
    CombatAreaReference(CombatController * apCombatController, TESForm * apForm, const CombatMathUtilities::GenericShape & arShape);
    CombatAreaReference() {}
    virtual void Update();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
    virtual void DisplayDebugTextInternal(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatAreaReference");
        return uiclassType;
    }
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0xd8
    AITimer UpdateRefTimer;  // 0xdc
};

class CombatAreaStandard : public CombatAreaShape {
public:
    CombatAreaStandard(CombatController * apCombatController, const BGSWorldLocation & arWorldLoc);
    CombatAreaStandard() {}
    virtual void Update();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatAreaStandard");
        return uiclassType;
    }
protected:
    float fBaseRadius;  // 0xd8
};

class CombatAreaHoldPosition : public CombatAreaReference {
public:
    class Area {
    public:
        Area(const IAIWorldLocation * apWorldLocation);
        bool QValid() const { return pSpace != 0; }
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRef() const { return hRef; }
    protected:
        CombatMathUtilities::GenericShape Shape;  // 0x0
        TESForm * pSpace;  // 0xa0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0xa8
    };
    enum HOLD_AREA {
        HOLD,
        HOLD_PREFERRED,
        HOLD_UNTIL_ENGAGED,
        HOLD_AREA_COUNT,
    };
    typedef BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> AreaData;
    CombatAreaHoldPosition(CombatController * apCombatController, CombatAreaHoldPosition::Area * arHoldAreaArray);
    CombatAreaHoldPosition() {}
    virtual ~CombatAreaHoldPosition();
    virtual void Update();
    virtual void ClearCombatController();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    void ProcessEvent(const CombatGroupMergedEvent & arEvent);
    void ProcessEvent(const CombatActorKilledEvent & arEvent);
    void ProcessEvent(const CombatHoldPositionAreaInvalidatedEvent & arEvent);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatAreaHoldPosition");
        return uiclassType;
    }
protected:
    bool QActiveAreaValid() const { return iActiveAreaIndex >= 0; }
    CombatAreaHoldPosition::HOLD_AREA QActiveAreaType() const { return HoldAreaArray[iActiveAreaIndex].First; }
    const CombatAreaHoldPosition::Area &QActiveArea() const { return HoldAreaArray[iActiveAreaIndex].Second; }
    bool CheckActiveAreaValid();
    void SetActiveArea(int aiAreaIndex);
    void InvalidateActiveArea();
    float CalculateInvalidateAreaTime();
    BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator> HoldAreaArray;  // 0xe8
    AITimer InvalidateAreaTimer;  // 0x100
    int iActiveAreaIndex;  // 0x108
};
