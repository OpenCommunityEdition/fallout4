#include "bscore/bsassert.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsthread.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "bssystemmonitor/bsperfbudgetmanager.local.h"

namespace BSGraphics { extern Renderer gRenderer; }
#undef BS_FILE
#define BS_FILE "BSPerfBudgetManager.cpp"
namespace BSThreadEvent { void RegisterSink(BSTEventSink<ThreadEvent> *apSink); void UnregisterSink(BSTEventSink<ThreadEvent> *apSink); }
namespace BSPerfBudget { 
bool bEnabled = false;
bool ProcessGPUEndFrame = false;
volatile int iEnableQueue = 0;
float fFrameCaptureThreshold = 0.0f;
BSPrecisionTimer Timer;
}
namespace BSPerfBudget { 
unsigned int Category::uiIDCounter = 0;
}
namespace BSPerfBudget { 
__declspec(thread) Manager *pInstanceA[NUM_TYPES];
}
namespace BSPerfBudget { 
unsigned int DataCollection::uiBufferSize = DataCollection::uiMinBufferSizeC;
}
namespace BSPerfBudget { 
DataCollection *pDataCollectionA[NUM_TYPES];
}

namespace BSPerfBudget {

BSTHashMap<BSFixedString, float> CategoryBudgetM;

float PerfTimeToMS(const TYPE aeTypeC, __int64 aTime) {
    float ftimeMS;
    if (aeTypeC == TYPE_GPU) {
        unsigned __int64 uifrequency = 0;
        BSGraphics::gRenderer.GetGPUTimerFrequency(uifrequency);
        ftimeMS = static_cast<float>(aTime) / static_cast<float>(uifrequency) * 1000.0f;
    } else
        ftimeMS = static_cast<float>(aTime) * BSPrecisionTimer::GetFrequencyRecip();
    return ftimeMS;
}

bool IsEnabled() { return bEnabled; }

bool ShouldProcessGPUEndFrame() { return ProcessGPUEndFrame; }

void UpdateEnabled() {
    int iq = BSAtomicAssign(iEnableQueue, 0);
    if (iq > 0)
        bEnabled = true;
    else if (iq < 0)
        bEnabled = false;
}

void SetProcessGPUEndFrame(bool aAllowed) { ProcessGPUEndFrame = aAllowed; }

Category::Category(const char *apName, const TYPE aeTypeC) : pName(apName), eType(aeTypeC), StartTime(0), TotalTime(0), uiID(++uiIDCounter) {}

Category::~Category() {
    Clear();
}

void Category::Clear() {
    AutoMemContext tempMemContext(MC_DEBUG_DATA, true, BS_FILE, 112);
    SubCategoryM.ForEach([](const void *, Category *const &arValue) -> BSContainer::ForEachResult {
        delete arValue;
        return BSContainer::Continue;
    });
    SubCategoryM.Clear();
}

const char *Category::QName() const { return pName; }

unsigned int Category::QNumSubCategories() const { return SubCategoryM.QSize(); }

__int64 Category::QTime() const { return TotalTime; }

void Category::Begin(__int64 aTime) {
    if (eType == TYPE_GPU)
        BSGraphics::gRenderer.StartGPUTimer(BSFixedString(pName));
    else
        StartTime = aTime;
}

__int64 Category::End(__int64 aTime) {
    __int64 delta;
    if (eType == TYPE_GPU) {
        BSFixedString name(pName);
        BSGraphics::gRenderer.StopGPUTimer(name);
        unsigned __int64 uidelta = 0;
        BSGraphics::gRenderer.GetGPUTimerDelta(name, uidelta);
        delta = uidelta;
    } else
        delta = aTime - StartTime;
    TotalTime += delta;
    return delta;
}

Category *Category::AddSubCategory(const char *apName) {
    AutoMemContext tempMemContext(MC_DEBUG_DATA, true, BS_FILE, 206);
    Category *pcat = new Category(apName, eType);
    SubCategoryM.SetAt(apName, pcat);
    return pcat;
}

TYPE Category::QType() const { return eType; }

CategoryStack::CategoryStack() : uiCount(0) {}

unsigned int CategoryStack::QSize() const { return uiCount; }

Category *CategoryStack::GetTop() const { return uiCount ? CatA[uiCount - 1] : nullptr; }

Category *CategoryStack::GetTop(bool abDrop) {
    Category *pcat;
    if (uiCount) {
        pcat = CatA[uiCount - 1];
        if (abDrop)
            --uiCount;
    } else
        pcat = nullptr;
    return pcat;
}

void CategoryStack::Push(Category *apValue) {
    BSASSERT(297, uiCount < uiStackSizeC, "Category Stack Overflow");
    CatA[uiCount++] = apValue;
}

Category *CategoryStack::Pop() {
    Category *pcat = GetTop(true);
    BSASSERT(306, pcat, "Category Stack underflow");
    return pcat;
}

void CategoryStack::DropAll() {
    uiCount = 0;
}

Manager::Manager(const TYPE aeTypeC) : RootCategory("Root", aeTypeC), ThreadID(BSGetCurrentThreadID()), bThreadEnabled(true) {}

unsigned int Manager::QNumCategories() const { return RootCategory.QNumSubCategories(); }

unsigned int Manager::QThreadID() const { return ThreadID; }

const Category &Manager::QRootCategory() const { return RootCategory; }

void Manager::BeginFrame() {
    if (bThreadEnabled) {
        RootCategory.Reset();
        Stack.DropAll();
        Stack.Push(&RootCategory);
        RootCategory.Begin(BSPrecisionTimer::GetTimer());
    }
}

__int64 Manager::EndFrame(__int64 aTime) { return bThreadEnabled ? RootCategory.End(aTime) : 0; }

void Manager::BeginCategory(const char *apName) {
    if (bThreadEnabled) {
        Category *pcat = Stack.GetTop();
        BSASSERT(378, pcat, "Stack empty.");
        pcat = pcat->GetSubCategory(apName, true);
        if (pcat) {
            pcat->Begin(BSPrecisionTimer::GetTimer());
            Stack.Push(pcat);
        }
    }
}

void Manager::EndCategory() {
    if (bThreadEnabled) {
        if (Stack.QSize() > 1)
            Stack.Pop()->End(BSPrecisionTimer::GetTimer());
        else
            BSASSERT(406, false, "Popping the root catagory.");
    }
}

const char *Manager::GetCurrentCategoryName() const {
    Category *pcur = Stack.GetTop();
    return pcur ? pcur->QName() : "NoCat";
}

__int64 Manager::QTotalTime() const { return bThreadEnabled ? RootCategory.QTime() : 0; }

bool Manager::QThreadEnabled() const { return bThreadEnabled; }

void Manager::SetThreadEnabled(bool abTF) { bThreadEnabled = abTF; }

BSTArray<Manager *> ManagerA[NUM_TYPES];

BSSpinLock ManagerLock;

void AddInstance(const TYPE aeTypeC, Manager *apManager) {
    BSAutoLock<BSSpinLock> lock(ManagerLock);
    AutoMemContext tempMemContext(MC_DEBUG_DATA, false, BS_FILE, 441);
    ManagerA[aeTypeC].Add(apManager);
}

void RemoveInstance(const TYPE aeTypeC, Manager *apManager) {
    BSAutoLock<BSSpinLock> lock(ManagerLock);
    ManagerA[aeTypeC].ConditionalRemove([apManager](Manager *apCheck, bool &abRemove) -> BSContainer::ForEachResult {
        abRemove = apManager == apCheck;
        return abRemove ? BSContainer::Stop : BSContainer::Continue;
    });
}

ThreadSink::ThreadSink() {
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 472);
    BSThreadEvent::RegisterSink(this);
}

ThreadSink::~ThreadSink() { BSThreadEvent::UnregisterSink(this); }

BSSpinLock DataCollectionLock;

DataCollection::_CatInfo::_CatInfo(const Category &arSource) {
    pName = arSource.QName();
    uiSubCategories = arSource.QNumSubCategories();
    fTime = PerfTimeToMS(arSource.QType(), arSource.QTime());
}

const DataCollection::_CatInfo *DataCollection::_CatInfo::op(DataCollection *apDataCollection, Functor &aFunc, unsigned int auiDepth,
    unsigned int auiCount) const {
    const _CatInfo *pcurrent = this;
    for (; auiCount; --auiCount) {
        aFunc(*pcurrent, auiDepth);
        const _CatInfo *pnext = apDataCollection->NextMemPoint(pcurrent, 1);
        if (pcurrent->uiSubCategories)
            pnext = pnext->op(apDataCollection, aFunc, auiDepth + 1, pcurrent->uiSubCategories);
        pcurrent = pnext;
    }
    return pcurrent;
}

DataCollection::_ThreadInfo::_ThreadInfo(Manager &arManager) {
    ulThreadID = arManager.QThreadID();
    uiCategories = arManager.QNumCategories();
}

const DataCollection::_CatInfo *DataCollection::_ThreadInfo::GetFirstCategory(DataCollection *apDataCollection) const {
    return reinterpret_cast<const _CatInfo *>(apDataCollection->NextMemPoint(this, 1));
}

DataCollection::_FrameInfo::_FrameInfo() : pNext(nullptr) {
    SetThreads(0);
    SetTime(0.0f);
}

DataCollection::_FrameInfo *DataCollection::_FrameInfo::QNext() const { return pNext; }

void DataCollection::_FrameInfo::SetNext(_FrameInfo *apNext) { pNext = apNext; }

void DataCollection::_FrameInfo::SetThreads(unsigned int auiThreads) { uiThreads = auiThreads; }

void DataCollection::_FrameInfo::SetTime(float afTime) { fTime = afTime; }

BSContainer::ForEachResult DataCollection::_FrameInfo::op(DataCollection *apDataCollection, Functor &aFunc, unsigned int auiFrameCount,
    unsigned int auiFrame) const {
    BSContainer::ForEachResult eret = aFunc(*this, auiFrameCount, auiFrame);
    if (eret != BSContainer::Stop && eret != BSContainer::SkipChildren && uiThreads) {
        const _ThreadInfo *pti = GetFirstThread(apDataCollection);
        pti->op(apDataCollection, aFunc, uiThreads);
    }
    return eret;
}

const DataCollection::_ThreadInfo *DataCollection::_FrameInfo::GetFirstThread(DataCollection *apDataCollection) const {
    return reinterpret_cast<const _ThreadInfo *>(apDataCollection->NextMemPoint(this, 1));
}

void DataCollection::RemoveOldestFrame() {
    _FrameInfo *pnext = reinterpret_cast<_FrameInfo *>(pStart)->QNext();
    BSASSERT(702, pnext, "Removing a frame but no next frame.");
    pStart = reinterpret_cast<unsigned char *>(pnext);
    BSASSERT(704, uiFrameCount, "Frame Count underflow.");
    --uiFrameCount;
}

DataCollection::_FrameInfo *DataCollection::NextFrame() {
    _FrameInfo *pframe = new (AllocSpace(sizeof(_FrameInfo))) _FrameInfo;
    pLastFrame->SetNext(pframe);
    pLastFrame = pframe;
    ++uiFrameCount;
    return pframe;
}

unsigned char *DataCollection::AllocSpace(unsigned int auiSize) {
    BSASSERT(745, auiSize <= uiOverflowC, "Allocation size exceeds allowed limit.");
    const unsigned char *pmem = pEnd;
    const unsigned char *ptestEnd = pmem + auiSize;
    while (pStart >= pmem && pStart < ptestEnd)
        RemoveOldestFrame();
    pEnd = NextMemPoint(pEnd, auiSize);
    return const_cast<unsigned char *>(pmem);
}

DataCollection::SubCatFunctor::SubCatFunctor(DataCollection *apDataCollection) : pDataCollection(apDataCollection) {}

BSContainer::ForEachResult DataCollection::SubCatFunctor::operator()(const void *, const Category *apCat) {
    BSASSERT(782, apCat, "Null Category pointer");
    _CatInfo *pci = new (pDataCollection->AllocSpace(sizeof(_CatInfo))) _CatInfo(*apCat);
    apCat->ForEachSubCategory(SubCatFunctor(pDataCollection));
    return BSContainer::Continue;
}

BSEventNotifyControl DataCollection::ProcessEvent(const FrameCaptured &, BSTEventSource<FrameCaptured> *) {
    if (bEnabled) {
        BSAutoLock<BSSpinLock> lock(DataCollectionLock);
        _FrameInfo *pframe = NextFrame();
        Manager *pinstance = pInstanceA[eType];
        float ftotalTime = pinstance ? PerfTimeToMS(eType, pinstance->QTotalTime()) : 0.0f;
        pframe->SetTime(ftotalTime);
        unsigned int uithreadCount = 0;
        for (Manager *pman : ManagerA[eType]) {
            unsigned int uicats = pman->QNumCategories();
            if (uicats) {
                ++uithreadCount;
                _ThreadInfo *pti = new (AllocSpace(sizeof(_ThreadInfo))) _ThreadInfo(*pman);
                pman->QRootCategory().ForEachSubCategory(SubCatFunctor(this));
            }
        }
        pframe->SetThreads(uithreadCount);
    }
    return Continue;
}

void DataCollection::SetBufferSize(unsigned int auiSize) {
    uiBufferSize = BSMAX(uiBufferSize, auiSize);
}

const DataCollection::_FrameInfo *DataCollection::GetFirstFrame() const { return reinterpret_cast<const _FrameInfo *>(pStart); }

unsigned int DataCollection::QFrameCount() const { return uiFrameCount; }

DataCollection::DataCollection(const TYPE aeTypeC) : eType(aeTypeC), pStart(nullptr), pEnd(nullptr), uiFrameCount(0) {
    AutoMemContext tempMemContext(MC_DEBUG_DATA, true, BS_FILE, 861);
    pBuffer = new unsigned char[uiBufferSize + uiOverflowC];
    if (pBuffer) {
        RegisterSink(aeTypeC, this);
        pEnd = pBuffer;
        pLastFrame = new (AllocSpace(sizeof(_FrameInfo))) _FrameInfo;
        pStart = reinterpret_cast<unsigned char *>(pLastFrame);
    }
}

DataCollection::~DataCollection() {
    delete[] pBuffer;
    UnregisterSink(eType, this);
}

template <class Functor>
void ForEachInstance(const TYPE aeTypeC, const Functor &arFunc) {
    BSAutoLock<BSSpinLock> lock(ManagerLock);
    for (Manager *pman : ManagerA[aeTypeC])
        arFunc(pman);
}

BSTEventSource<FrameCaptured> EventSource[NUM_TYPES];

void BeginFrame() {
    UpdateEnabled();
    if (bEnabled) {
        Timer.Reset(0.0f);
        for (unsigned int i = 0; i < NUM_TYPES; ++i) {
            if (i == TYPE_GPU)
                BSGraphics::gRenderer.Lock();
            ForEachInstance(static_cast<TYPE>(i), [](Manager *apManager) { apManager->BeginFrame(); });
            if (i == TYPE_GPU)
                BSGraphics::gRenderer.Unlock();
        }
        SetProcessGPUEndFrame(true);
    }
}

void RegisterSink(const TYPE aeTypeC, BSTEventSink<FrameCaptured> *apSink) { EventSource[aeTypeC].RegisterSink(apSink); }

void UnregisterSink(const TYPE aeTypeC, BSTEventSink<FrameCaptured> *apSink) { EventSource[aeTypeC].UnregisterSink(apSink); }

void SetFrameCaptureThreshold(float afFrameCaptureThreshold) { fFrameCaptureThreshold = afFrameCaptureThreshold; }

float QFrameCaptureThreshold() { return fFrameCaptureThreshold; }

void Initialize(unsigned int auiCollectionBufferSize) {
    ThreadSink::InitSDM();
    DataCollection::SetBufferSize(auiCollectionBufferSize);
    for (unsigned int i = 0; i < NUM_TYPES; ++i) {
        pDataCollectionA[i] = new DataCollection(static_cast<TYPE>(i));
        pInstanceA[i] = new Manager(static_cast<TYPE>(i));
        AddInstance(static_cast<TYPE>(i), pInstanceA[i]);
    }
}

void SetBudget(const char *apName, float afBudget) {
    CategoryBudgetM.SetAt(BSFixedString(apName), afBudget);
}

bool GetBudget(const char *apName, float &arBudget) {
    arBudget = 0.0f;
    return CategoryBudgetM.GetAt(BSFixedString(apName), arBudget);
}

void QueueEnable(bool abTF) {
    if (abTF)
        BSAtomicIncrement(iEnableQueue);
    else
        BSAtomicDecrement(iEnableQueue);
}

void SetThreadEnabled(const TYPE aeTypeC, bool abTF) {
    Manager *pinstance = pInstanceA[aeTypeC];
    if (pinstance)
        pinstance->SetThreadEnabled(abTF);
}

bool IsThreadEnabled(const TYPE aeTypeC) {
    Manager *pinstance = pInstanceA[aeTypeC];
    return pinstance ? pinstance->QThreadEnabled() : false;
}

bool QInitialized() {
    return pInstanceA[TYPE_CPU] != nullptr;
}

void BeginCategory(const TYPE aeTypeC, const char *apName) {
    Manager *pinstance = pInstanceA[aeTypeC];
    if (bEnabled && pinstance)
        pinstance->BeginCategory(apName);
}

void EndCategory(const TYPE aeTypeC) {
    Manager *pinstance = pInstanceA[aeTypeC];
    if (bEnabled && pinstance)
        pinstance->EndCategory();
}

void EndCategory_Check(const TYPE aeTypeC, const char *apName) {
    Manager *pinstance = pInstanceA[aeTypeC];
    if (bEnabled && pinstance) {
        BSASSERT(1125, apName == pinstance->GetCurrentCategoryName(), "PerfBudget Category push/pop missmatch.");
        pinstance->EndCategory();
    }
}

const char *GetCurrentCategoryName(const TYPE aeTypeC) {
    Manager *pinstance = pInstanceA[aeTypeC];
    return pinstance ? pinstance->GetCurrentCategoryName() : "NoInstance";
}

}  // namespace BSPerfBudget
