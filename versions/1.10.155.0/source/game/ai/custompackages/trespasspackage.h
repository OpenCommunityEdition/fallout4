#pragma once
#include "shared/ai/package.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESForm;

namespace Trespass {

struct Event {
    Event(const Actor * apTrespasser);
    const Actor * pTrespasser;  // 0x0
};

}  // namespace Trespass

class TrespassPackage : public TESPackage {
public:
    TrespassPackage(Actor * apCriminal, TESForm * apOwner, int aiwarninglevel);
    TrespassPackage();
    virtual ~TrespassPackage();
    float GetWarningTimer();
    int GetWarning();
    void ModWarning(int ainumb);
    void ModWarningTimer(float aftime);
    TESForm * GetTrespassOwner();
    void SetTrespassOwner(TESForm *);
    void SetCrimeNumber(int ainumb);
    int GetCrimeNumber();
    int GetWarningMaxLevel();
    void SetWarningMaxLevel(int);
    int GetNumberActors();
    void ModNumberActors(int aiNumber);
    virtual bool IsPackageOwner(Actor *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    float fwarningtimer;  // 0xc8
    int iwarning;  // 0xcc
    TESForm * pOwner;  // 0xd0
    int iCrimeNumber;  // 0xd8
    int iwarninglevel;  // 0xdc
    int iNumberActors;  // 0xe0
};
