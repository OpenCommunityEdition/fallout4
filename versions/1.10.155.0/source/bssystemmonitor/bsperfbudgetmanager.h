#pragma once
#include "bscore/bstevent.h"
#include "bscore/bscoretypes.h"

namespace BSPerfBudget { struct CatInfo; struct FrameInfo; struct ThreadInfo; }

namespace BSPerfBudget {

enum TYPE {
    TYPE_CPU,
    TYPE_GPU,
    NUM_TYPES,
};

struct FrameCaptured {
    FrameCaptured(float afTime) : fTime(afTime) {}
    float QFrameTimeMS() const { return fTime; }
protected:
    float fTime;
};

struct CatInfo {
    const char *QName() const { return pName; }
    unsigned int QNumSubCategories() const { return uiSubCategories; }
    float QTime() const { return fTime; }
protected:
    CatInfo() {}
    const char *pName;
    float fTime;
    unsigned int uiSubCategories;
};

struct ThreadInfo {
    unsigned __int64 QID() const { return ulThreadID; }
    unsigned int QNumCategories() const { return uiCategories; }
protected:
    ThreadInfo() {}
    unsigned __int64 ulThreadID;
    unsigned int uiCategories;
};

struct FrameInfo {
    unsigned int QNumThreads() const { return uiThreads; }
    float QTime() const { return fTime; }
protected:
    FrameInfo() {}
    unsigned int uiThreads;
    float fTime;
};

class Functor {
public:
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::FrameInfo &, unsigned int, unsigned int) = 0;
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::ThreadInfo &) = 0;
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::CatInfo &, unsigned int) = 0;
};

bool IsEnabled();
void SetProcessGPUEndFrame(bool aAllowed);
bool ShouldProcessGPUEndFrame();
void BeginFrame();
void EndFrame(const TYPE aeTypeC);
void RegisterSink(const TYPE aeTypeC, BSTEventSink<FrameCaptured> *apSink);
void UnregisterSink(const TYPE aeTypeC, BSTEventSink<FrameCaptured> *apSink);
void SetFrameCaptureThreshold(float afFrameCaptureThreshold);
float QFrameCaptureThreshold();
void ProcessData(const TYPE aeTypeC, Functor &arFunctor, bool abOnlyProcessLastFrame);
void Initialize(unsigned int auiCollectionBufferSize);
void Shutdown();
void SetBudget(const char *apName, float afBudget);
bool GetBudget(const char *apName, float &arBudget);
void QueueEnable(bool abTF);
void SetThreadEnabled(const TYPE aeTypeC, bool abTF);
bool IsThreadEnabled(const TYPE aeTypeC);
bool QInitialized();
void BeginCategory(const TYPE aeTypeC, const char *apName);
void EndCategory(const TYPE aeTypeC);
void EndCategory_Check(const TYPE aeTypeC, const char *apName);
const char *GetCurrentCategoryName(const TYPE aeTypeC);

}  // namespace BSPerfBudget

// Measures the time until the end of a block.
class BSAutoPerf {
public:
    BSAutoPerf(const BSPerfBudget::TYPE aeTypeC, const char *apName) : eType(aeTypeC) { BSPerfBudget::BeginCategory(eType, apName); }
    ~BSAutoPerf() { BSPerfBudget::EndCategory(eType); }
    BSPerfBudget::TYPE eType;
};
