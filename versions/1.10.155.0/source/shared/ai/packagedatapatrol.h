#pragma once
#include "shared/ai/packagedata.h"
#include "shared/ai/packageeventaction.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class PatrolRefData;
class TESForm;
class TESIdleForm;
class TESObjectREFR;
class TESTopicInfo;
struct PACK_PATROL_DATA;
struct REF_PATROL_DATA;

struct PACK_PATROL_DATA {
    void Endian();
    bool bRepeatable;  // 0x0
    bool bStartAtNearestPoint;  // 0x1
};

class TESPatrolPackageData : public TESPackageData {
public:
    TESPatrolPackageData(PACK_PATROL_DATA aPatrolData);
    TESPatrolPackageData();
    virtual ~TESPatrolPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData * apCompare);
    virtual void InitItem(TESForm *);
    bool GetRepeatable() const { return bRepeatable; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    bool bRepeatable;  // 0x8
    bool bStartAtNearestPoint;  // 0x9
};

class PatrolRefData {
public:
    PatrolRefData(const REF_PATROL_DATA & aData);
    PatrolRefData();
    ~PatrolRefData();
    void Copy(PatrolRefData * apCopy);
    bool Compare(PatrolRefData * apCompare);
    void InitItem(TESForm * apOwner);
    void SetTimeAtRef(float afTime) { fTimeAtRef = afTime; }
    void SetOnPatrolIdle(TESIdleForm *);
    float GetTimeAtRef() const { return fTimeAtRef; }
    TESIdleForm * GetOnPatrolIdle();
    TESTopicInfo * GetOnPatrolTopicInfo(TESObjectREFR * apSpeaker) const;
private:
    float fTimeAtRef;  // 0x0
    PackageEventAction OnPatrol;  // 0x8
};

struct REF_PATROL_DATA {
    REF_PATROL_DATA(PatrolRefData &);
    REF_PATROL_DATA() {}
    float fTimeAtRef;  // 0x0
};
