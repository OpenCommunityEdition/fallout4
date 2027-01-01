#pragma once

class Actor;
class BGSProcedureSandboxExecState;
class BSPathingLocation;
class IAIWorldLocation;
class PackageTarget;
class SandBoxRefEvalFilter;
class TESQuest;

class SandBoxRefEvalFilter {
    SandBoxRefEvalFilter(const SandBoxRefEvalFilter &);
public:
    SandBoxRefEvalFilter(Actor & arActor, TESQuest * apQuest, BGSProcedureSandboxExecState * apPackData, const PackageTarget * apAllowedTargets, float afRadius, BSPathingLocation * apCenter, const IAIWorldLocation * apLoc);
    Actor & GetActor();
    TESQuest * GetQuest();
    BGSProcedureSandboxExecState * GetSandBoxActorPackageData();
    float GetRadius();
    BSPathingLocation * GetCenter();
    const IAIWorldLocation * GetLocation() const;
    const PackageTarget * GetAllowedTargets() const;
private:
    const SandBoxRefEvalFilter & operator=(const SandBoxRefEvalFilter &);
    Actor & rActor;  // 0x0
    TESQuest * pQuest;  // 0x8
    BGSProcedureSandboxExecState * pPackData;  // 0x10
    const PackageTarget * pAllowedTargets;  // 0x18
    float fRadius;  // 0x20
    BSPathingLocation * pCenter;  // 0x28
    const IAIWorldLocation * pLoc;  // 0x30
};
