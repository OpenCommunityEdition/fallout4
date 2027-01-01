#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdefs.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class BSTArrayHeapAllocator;
class CombatBehaviorController;
class CombatBehaviorResource;
class CombatBehaviorThread;
template <class T, class U> struct BSTTuple;

class CombatBehaviorResource : public NiRefObject {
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
    CombatBehaviorResource(CombatBehaviorController * apController, const BSFixedString & arResourceID);
    virtual ~CombatBehaviorResource();
    bool AcquireResource(CombatBehaviorThread * apThread, unsigned int auiPriority, bool abInterrupt);
    void ReleaseResource(CombatBehaviorThread * apThread);
    bool ForceAcquireResource(CombatBehaviorThread * apThread);
    void ForceReleaseResource(CombatBehaviorThread * apThread);
    bool ResetResource(CombatBehaviorThread * apThread);
    void FinishReset(CombatBehaviorThread * apThread);
    CombatBehaviorThread *QCurrentThread() const { return ThreadArray.QSize() ? ThreadArray[ThreadArray.QSize() - 1].Second : 0; }
    unsigned int QCurrentPriority() const { return ThreadArray.QSize() ? ThreadArray[ThreadArray.QSize() - 1].First : 0; }
    unsigned int ChangePriority(const CombatBehaviorThread & arThread, unsigned int auiPriority);
    CombatBehaviorThread * QOwner() const { return pOwner; }
    void SetOwner(CombatBehaviorThread * apThread);
    void ClearOwner(CombatBehaviorThread * apThread);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    const BSFixedString & QID() const { return ResourceID; }
protected:
    CombatBehaviorController * pController;  // 0x10
    BSFixedString ResourceID;  // 0x18
    CombatBehaviorThread * pOwner;  // 0x20
    BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> InterruptedThreadStack;  // 0x28
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator> ThreadArray;  // 0x40
};

class CombatBehaviorAcquireResource : public CombatBehaviorBranch {
public:
    enum FLAGS {
        INTERRUPT = 1,
        IMMEDIATE,
        DONT_RETRY = 4,
        ACTIVE = -2147483648,
    };
    CombatBehaviorAcquireResource(const BSFixedString & arResourceID, unsigned int auiPriority, CombatFlagsT<int> aFlags = 0);
    CombatBehaviorAcquireResource();
    ~CombatBehaviorAcquireResource();
private:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
public:
    void Enter();
    void Update();
    void Exit();
    void Abort();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatBehaviorResource> spResource;  // 0x0
    unsigned int uiPriority;  // 0x8
    CombatFlagsT<int> Flags;  // 0xc
    CombatBehaviorThread * pChildThread;  // 0x10
};

class CombatBehaviorResetResource : public CombatBehaviorAction {
public:
    CombatBehaviorResetResource(const BSFixedString & arResourceID);
    CombatBehaviorResetResource() {}
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatBehaviorResource> spResource;  // 0x0
};

class CombatBehaviorChangeResourcePriority : public CombatBehaviorBranch {
public:
    CombatBehaviorChangeResourcePriority(const BSFixedString & arResourceID, unsigned int auiPriority);
    CombatBehaviorChangeResourcePriority() {}
    void Enter();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatBehaviorResource> spResource;  // 0x0
    unsigned int uiPriority;  // 0x8
    unsigned int uiPreviousPriority;  // 0xc
};
