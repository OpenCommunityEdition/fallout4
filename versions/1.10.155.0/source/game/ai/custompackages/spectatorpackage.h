#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/package.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSPathingAvoidNode;
class BSPathingAvoidNodeArray;
class BSTArrayHeapAllocator;
class NiAVObject;
class SpectatorThreatInfo;
class TESForm;
class TESObjectREFR;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;

class SpectatorThreatInfo {
public:
    enum THREAT_LEVEL {
        THREAT_LEVEL_NONE,
        THREAT_LEVEL_MELEE_WEAPONS,
        THREAT_LEVEL_PROJECTILE_WEAPONS,
        THREAT_LEVEL_EXPLOSION,
        THREAT_LEVEL_INSANE,
    };
    SpectatorThreatInfo()
        : eThreatLevel(static_cast<THREAT_LEVEL>(0)), iLastPerceivedTime(0), fRadius(1.0f), LastKnownPosSource(NiPoint3::ZERO), LastKnownPosTarget(NiPoint3::ZERO),
          bHasSource(false), bHasTarget(false) {
        spDebugGeometry = 0;
    }
    ~SpectatorThreatInfo();
    void SetupThreatFromActorToCombatTarget(Actor & aSource);
    void Update();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTarget() const { return hTarget; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetSource() const { return hSource; }
    SpectatorThreatInfo::THREAT_LEVEL GetThreatLevel() const;
    NiPoint3 GetLastKnownPosSource() const { return LastKnownPosSource; }
    NiPoint3 GetLastKnownPosTarget() const { return LastKnownPosTarget; }
    unsigned __int64 GetLastPerceivedTime() const { return iLastPerceivedTime; }
    void UpdateDebugGeometry();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer *);
private:
    void GetAvoidNode(BSPathingAvoidNode & nodeOut) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSource;  // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x4
    SpectatorThreatInfo::THREAT_LEVEL eThreatLevel;  // 0x8
    unsigned __int64 iLastPerceivedTime;  // 0x10
    float fRadius;  // 0x18
    NiPoint3 LastKnownPosSource;  // 0x1c
    NiPoint3 LastKnownPosTarget;  // 0x28
    bool bHasSource;  // 0x34
    bool bHasTarget;  // 0x35
    NiPointer<NiAVObject> spDebugGeometry;  // 0x38
};

class SpectatorPackage : public TESPackage {
public:
    SpectatorPackage();
    virtual ~SpectatorPackage();
    virtual void Copy(TESForm * apCopy);
    bool IsComplete() const;
    void Update(Actor * pOwner);
    void MakeCombatComment(Actor * apActor, bool bflag);
    void LookAtCombatants(Actor * apActor, bool bflag);
    bool IsActorWithinThreatArea(Actor & arActor) const;
    void AddThreatFromActorToCombatTarget(Actor & aSourceActor);
    void AddThreatFromObject(TESObjectREFR & obj);
    void RemoveActorAsThreatSourceOrTarget(Actor & aActor);
    void RemoveAllThreats();
    BSPathingAvoidNodeArray * CreateAvoidNodeArray() const;
    void CreateThreatArray(BSScrapArray<Actor *> & aArray);
    NiPoint3 GetEventCenter() const;
    float GetEventRadius() const;
    void UpdateDebugGeometry(Actor * pOwner) {}
    unsigned __int64 GetLastPathRequestTime() const { return iLastPathRequestTime; }
    void SetLastPathRequestTime(unsigned __int64 aiTime) { iLastPathRequestTime = aiTime; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    void ComputeCenterPoint();
    unsigned __int64 iLastPathRequestTime;  // 0xc8
    float fTimer;  // 0xd0
    float fConversationTimer;  // 0xd4
    float fEventRadius;  // 0xd8
    bool bFlagCompleted;  // 0xdc
    NiPoint3 EventCenter;  // 0xe0
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;  // 0xf0
    NiPointer<NiAVObject> spDebugGeometry;  // 0x108
};
