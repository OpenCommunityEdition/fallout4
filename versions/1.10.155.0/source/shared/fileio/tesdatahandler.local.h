#pragma once
#include <memory>
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsjobs.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

class BGSInventoryItem;
class BSFixedString;
class BarterFindFunctor;
class ExtraDataList;
class TESDataHandler;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSResource { namespace Archive2 { struct ClearRegistryEvent; }}

namespace `anonymous-namespace' {

class InitJL : public BSJobs::JobList {
public:
    InitJL(const BSFixedString &, TESDataHandler *);
    static void Signal();
    static void Sync();
    static void Add(ENUM_FORM_ID);
    static void CopyPhasesAndActions();
    static void InitAV();
    static void InitStoryNodes();
    static void TemplateActorBC();
    static void GetNVInfoMap();
    static void ExtInit();
    static void IntInit();
    static void Init(TESDataHandler *);
    static void DoIt();
protected:
    static void DoInits(void *);
    static void DoCopyPhasesAndActions(void *);
    static void DoInitAV(void *);
    static void DoInitStoryNodes(void *);
    static void DoTemplateActorBaseCopy(void *);
    static void DoGetNVInfoMap(void *);
    static void DoExtInit(void *);
    static void DoIntInit(void *);
private:
    static const unsigned int NumThreadsC;
protected:
    static std::unique_ptr<InitJL, std::default_delete<InitJL> > spInitJL;
    TESDataHandler * pHandler;  // 0x8
};

struct ArchiveClearRegistrationListener : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent> {
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &, BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *);
};

struct ObjectCountHelper : public IFormFactory::IFactoryVisitor {
    ObjectCountHelper(int *, char *, unsigned int);
    virtual BSContainer::ForEachResult VisitFactory(const IFormFactory &);
    char pMessageA[260];  // 0x8
    char pMessage2A[260];  // 0x10c
    int * pCount;  // 0x210
    char * pBuffer;  // 0x218
    unsigned int uiSize;  // 0x220
};

struct ObstacleAdder {
    BSContainer::ForEachResult operator()(TESObjectCELL &) const;
};

struct ObstacleRemover {
    BSContainer::ForEachResult operator()(TESObjectCELL &) const;
};

}  // namespace `anonymous-namespace'

class BSSynchTest {
protected:
    BSSynchTest();
public:
    BSSynchTest(unsigned int * apWatchVar);
    ~BSSynchTest();
protected:
    unsigned int * pWatchVar;  // 0x0
};

struct AutoSetConstructingObjectFlag {
    AutoSetConstructingObjectFlag();
    ~AutoSetConstructingObjectFlag();
};

namespace `anonymous-namespace' {

struct FormAdder {
    BSContainer::ForEachResult operator()(TESForm *);
};

}  // namespace `anonymous-namespace'

class BarterFindFunctor {
    BarterFindFunctor(const BarterFindFunctor & arRef);
public:
    BarterFindFunctor(TESObjectREFR & arRef);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const ExtraDataList & arItem);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReference(const BGSInventoryItem & arItem);
    bool QFound() const;
private:
    BarterFindFunctor & operator=(const BarterFindFunctor &);
    TESObjectREFR & rRef;  // 0x0
    bool bFound;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOriginalRef;  // 0xc
};
