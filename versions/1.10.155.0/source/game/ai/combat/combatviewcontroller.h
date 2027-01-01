#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
class BSGeometryConstructor;
class CombatDebugText;
#endif

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class CombatPathStateChangeEvent;
class NiPoint3;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class CombatViewController : public CombatObject {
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
    enum FLAGS {
        ACTIVE = 1,
        DISABLED,
    };
    virtual void Update();
    virtual void ClearCombatController() { pCombatController = 0; }
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
    virtual void DisplayDebugTextInternal(const CombatDebugText & arDebugText) const;
    virtual void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
#endif
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    CombatViewController(CombatController * apCombatController, CombatViewController::PRIORITY aePriority);
    CombatViewController() : Flags(0) {}
    virtual ~CombatViewController();
    bool CheckShouldUpdate() const { return !QFlag(DISABLED); }
    void SetView(const NiPoint3 & arViewLocation);
    void ClearView();
    const NiPoint3 & QViewLocation() const { return ViewLocation; }
    CombatViewController::PRIORITY QPriority() const { return ePriority; }
    bool QActive() const { return (Flags.QFlags() & 1) != 0; }
    void Enable() { SetFlag(DISABLED, false); }
    void Disable() { SetFlag(DISABLED, true); }
    bool QEnabled() const { return !QFlag(DISABLED); }
    void SetCombatController(CombatController * apCombatController) { pCombatController = apCombatController; }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatViewController");
        return uiclassType;
    }
protected:
    NiPoint3 ViewLocation;  // 0x10
    CombatController * pCombatController;  // 0x20
    CombatViewController::PRIORITY ePriority;  // 0x28
    CombatFlagsT<int> Flags;  // 0x2c
};

class CombatViewControllerStandard : public CombatViewController {
public:
    CombatViewControllerStandard(CombatController * apCombatController, CombatViewController::PRIORITY aePriority);
    CombatViewControllerStandard() {}
    virtual void Update();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatViewControllerStandard");
        return uiclassType;
    }
};

class CombatViewControllerGlance : public CombatViewController {
public:
    CombatViewControllerGlance(CombatController * apCombatController, CombatViewController::PRIORITY aePriority, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arLocation, float afStartTime, float afTime);
    CombatViewControllerGlance(CombatController * apCombatController, CombatViewController::PRIORITY aePriority, const NiPoint3 & arLocation, float afStartTime, float afTime);
    CombatViewControllerGlance() {}
    virtual void Update();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatViewControllerGlance");
        return uiclassType;
    }
protected:
    void UpdateViewLocation();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x30
    AITimer Timer;  // 0x34
};

class CombatViewControllerPath : public CombatViewController {
public:
    CombatViewControllerPath(CombatController * apCombatController, CombatViewController::PRIORITY aePriority);
    CombatViewControllerPath() {}
    virtual ~CombatViewControllerPath();
    virtual void Update();
    virtual void ClearCombatController();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    void ProcessEvent(const CombatPathStateChangeEvent & arEvent);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatViewControllerPath");
        return uiclassType;
    }
protected:
    AITimer Timer;  // 0x30
};
