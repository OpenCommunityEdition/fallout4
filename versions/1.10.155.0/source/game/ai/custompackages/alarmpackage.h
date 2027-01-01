#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedefs.h"

class Actor;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class Crime;
class TESBoundObject;
class TESFaction;
class TESForm;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class Crime {
public:
    Crime(PackageNS::CRIME_TYPE aeCrime, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, BGSObjectInstance * apObject, int ainumb, TESForm * apownership);
    Crime();
    ~Crime();
    void SetCrimeType(PackageNS::CRIME_TYPE);
    PackageNS::CRIME_TYPE GetCrimeType() const { return ecrime; }
    unsigned int GetRefCount() const;
    void SetCrimeTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCrimeTarget() const { return hCrimetarget; }
    void SetOwnershipCrime(TESForm *);
    TESForm * GetOwnershipCrime() const { return pOwnership; }
    void SetCriminal(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCriminal() const { return hCriminal; }
    void SetReported(bool abflag) { breported = abflag; }
    bool GetReportedflag() const { return breported; }
    void SetCrimeGoldAdded(unsigned int aiAmount) { iCrimeGoldAdded = aiAmount; }
    unsigned int QCrimeGoldAddedAmount() const { return iCrimeGoldAdded; }
    float QWeight() const { return fWeight; }
    void SetCrimeFaction(TESFaction * apFaction) { pCrimeFaction = apFaction; }
    TESFaction * QCrimeFaction() const { return pCrimeFaction; }
    void SetGuardResponding(bool abflag) { bguardrespond = abflag; }
    bool GetGuardResponding() const { return bguardrespond; }
    bool DoesActorKnowaboutCrime(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    void AddtoActorKnowList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void RemoveActorKnowList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    void ClearActorKnowList();
    unsigned int QNumberActorsKnowList() { return pActorsknowofCrime.QSize(); }
    unsigned int GetCrimeNumber() { return iCrimeNumber; }
    AITimeStamp GetCrimeStamp() { return fCrimeTimeStamp; }
    unsigned int GetCrimeDay() { return iCrimeDay; }
    bool ShouldCrimeBeRemoved();
    bool IsCrimeViolent();
    unsigned short QNumberComments() const { return iNumberComments; }
    void IncrementComments() { ++iNumberComments; }
    TESBoundObject * QStolenObject();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadGameBuffer *);
    bool QIsProcessed() { return bProcessed; }
    void SetProcessed(bool abValue) { bProcessed = abValue; }
    unsigned int CalculateValueofStolenItem() const;
private:
    unsigned int iRefCount;  // 0x0
    PackageNS::CRIME_TYPE ecrime;  // 0x4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCrimetarget;  // 0x8
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCriminal;  // 0xc
    bool breported;  // 0x10
    TESBoundObject * pObjectStolen;  // 0x18
    unsigned int iNumberstolen;  // 0x20
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> pActorsknowofCrime;  // 0x28
    TESForm * pOwnership;  // 0x40
    unsigned int iCrimeNumber;  // 0x48
    bool bguardrespond;  // 0x4c
    unsigned int iCrimeStamp;  // 0x50
    AITimeStamp fCrimeTimeStamp;  // 0x54
    unsigned int iCrimeGoldAdded;  // 0x58
    TESFaction * pCrimeFaction;  // 0x60
    bool bCanNotRemove;  // 0x68
    unsigned short iNumberComments;  // 0x6a
    unsigned int iValue;  // 0x6c
    float fWeight;  // 0x70
    bool bProcessed;  // 0x74
    unsigned int iCrimeDay;  // 0x78
    BSReadWriteLock Lock;  // 0x7c
};

class AlarmPackage : public TESPackage {
public:
    AlarmPackage(Crime * apcrime);
    AlarmPackage();
    virtual ~AlarmPackage();
    virtual void Copy(TESForm * apCopy);
    void AddCrime(Crime * apcrime);
    void RemoveCrime(Crime * apcrime, Actor * apActor);
    BSSimpleList<Crime *> * GetCrimeList() { return &Crimes; }
    bool IsCrimeInList(Crime * apCrime);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    bool QForceGreet() const { return bForceGreet; }
    void SetForceGreet(bool abFlag) { bForceGreet = abFlag; }
    static float fwarningtimer;
    static int iwarning;
    static int iwarninglevel;
    static float fAlarmTimer;
private:
    BSSimpleList<Crime *> Crimes;  // 0xc8
    bool bForceGreet;  // 0xd8
};
