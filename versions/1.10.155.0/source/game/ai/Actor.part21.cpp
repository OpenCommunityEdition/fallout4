#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140d8ca70
// Actor::GetMissedPacks   actor.cpp:3034
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d8ca80 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class TESPackage;
class Calendar;
class PackageList {};
class BSReadWriteLock {
public:
  unsigned writerThread;
  volatile unsigned lockCount;
};
struct BaseExtraList {
  void *head, *tail, *presence;
};
struct ExtraDataList {
  void *handle;
  BaseExtraList list;
  BSReadWriteLock lock;
  bool HasExtra(unsigned char type);
};
class TESObjectREFR;
class Actor;
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage *pPackage;
  } CurrentPackage;
};
struct PackageDating {
  int iHour, iDay, iMonth, iYear;
};
class TESAIForm : public BaseFormComponent {
public:
  char AIData[0x10];
  PackageList AIPackList;
};
struct TESActorBase {
  char formComponents[0xf8];
  TESAIForm aiForm;
};
class TESObjectREFR : public TESForm {
public:
  char referenceData[0xe0 - sizeof(TESForm)];
  TESActorBase *pObjectReference;
  char referenceState[0x18];
  ExtraDataList *spExtraList;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x1f8];
  AIProcess *pCurrentProcess;
  void GetMissedPacks(BSScrapArray<TESPackage *> &arMissedA) const throw();
};
extern Calendar *DAT_1458d0ac0;
extern float Calendar_GetHour(const Calendar *);
extern int AIProcess_GetProcessedDay(const AIProcess *);
extern int AIProcess_GetProcessedMonth(const AIProcess *);
extern int AIProcess_GetProcessedYear(const AIProcess *);
extern signed char Calendar_GetDay(const Calendar *);
extern int Calendar_GetMonth(const Calendar *);
extern unsigned Calendar_GetYear(const Calendar *);
extern bool TESPackage_IsInterruptPackage(TESPackage *);
extern TESPackage *ExtraDataList_GetPackageExtra(const ExtraDataList *);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern bool BaseExtraList_HasExtra(const BaseExtraList *, unsigned char);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern void ExtraDataList_ForEachAliasInExtraInstanceArray(const ExtraDataList *, void *);
extern void PackageList_VisitPackages(const PackageList *, void *);
extern TESObjectREFR *TESObjectREFR_GetLinkedRef(const TESObjectREFR *, void *);
extern int Calendar_GetDayOfTheWeek(const Calendar *);
extern void Actor_FindMissedPackages(const Actor *, BSScrapArray<TESPackage *> &,
                          BSScrapArray<TESPackage *> &, PackageDating,
                          const PackageDating &, int, TESObjectREFR *);
extern TESPackage *AIProcess_GetPackageThatIsRunning(AIProcess *);
extern void BSTArray_Remove(void *, unsigned, unsigned);
extern const void *DAT_142d40a10[], *DAT_142d40a20[];
struct AddPackagesToListFunc {
  const void **vtable;
  BSScrapArray<TESPackage *> *packages;
};
struct AliasAddPackagesToListFunc {
  const void **vtable;
  BSScrapArray<TESPackage *> *packages;
  TESPackage *current;
  bool found;
};

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock &lock) : pLock(&lock) { BSReadWriteLock_LockForRead(pLock); }
  ~BSAutoReadLock() {
    if (pLock)
      BSReadWriteLock_UnlockRead(pLock);
  }
};
__forceinline bool ExtraDataList::HasExtra(unsigned char type) {
  BSAutoReadLock guard(lock);
  return BaseExtraList_HasExtra(&list, type);
}

// src: PC_PDB_2019 0x140d8ca80
void Actor::GetMissedPacks(BSScrapArray<TESPackage *> &arMissedA) const
    throw() {
  int hour = static_cast<int>(Calendar_GetHour(DAT_1458d0ac0));
  TESAIForm *ai = pObjectReference ? &pObjectReference->aiForm : 0;
  if (!ai)
    return;
  BSScrapArray<TESPackage *> AllA;
  PackageDating startDate, endDate;
  AIProcess *process = pCurrentProcess;
  startDate.iDay = AIProcess_GetProcessedDay(process);
  startDate.iMonth = AIProcess_GetProcessedMonth(process);
  startDate.iYear = AIProcess_GetProcessedYear(process);
  startDate.iHour = hour;
  endDate.iDay = Calendar_GetDay(DAT_1458d0ac0);
  endDate.iHour = static_cast<int>(Calendar_GetHour(DAT_1458d0ac0));
  endDate.iMonth = Calendar_GetMonth(DAT_1458d0ac0);
  endDate.iYear = Calendar_GetYear(DAT_1458d0ac0);
  bool visit = true;
  if (pCurrentProcess) {
    TESPackage *current = pCurrentProcess->CurrentPackage.pPackage;
    if (!current || TESPackage_IsInterruptPackage(current))
      current = ExtraDataList_GetPackageExtra(spExtraList);
    if (current) {
      bool hasAliases = spExtraList->HasExtra(0x88);
      if (hasAliases) {
        AliasAddPackagesToListFunc aliasFunc = {DAT_142d40a20, &AllA, current,
                                                false};
        ExtraDataList_ForEachAliasInExtraInstanceArray(spExtraList, &aliasFunc);
        visit = !aliasFunc.found;
      }
    }
  }
  if (visit) {
    AddPackagesToListFunc func = {DAT_142d40a10, &AllA};
    PackageList_VisitPackages(&ai->AIPackList, &func);
  }
  Calendar *calendar = DAT_1458d0ac0;
  Actor_FindMissedPackages(this, AllA, arMissedA, startDate, endDate,
                Calendar_GetDayOfTheWeek(calendar), TESObjectREFR_GetLinkedRef(this, 0));
  TESPackage *running = 0;
  if (pCurrentProcess)
    running = AIProcess_GetPackageThatIsRunning(pCurrentProcess);
  int found = -1;
  for (unsigned i = 0; i < arMissedA.size && found == -1; ++i)
    if (static_cast<TESPackage **>(arMissedA.data)[i] == running)
      found = i;
  if (found != -1)
    BSTArray_Remove(&arMissedA, found, 1);
}
}   // namespace f4m_140d8ca80
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
