#pragma once
#include "bscore/bscoretypes.h"

namespace BSPerfBudget { struct CatInfo; struct FrameInfo; struct ThreadInfo; }

namespace BSPerfBudget {

enum TYPE {
    TYPE_CPU,
    TYPE_GPU,
    NUM_TYPES,
};

struct FrameCaptured {
    FrameCaptured(float afTime);
    float QFrameTimeMS() const;
protected:
    float fTime;
};

struct CatInfo {
    const char *QName() const;
    unsigned int QNumSubCategories() const;
    float QTime() const;
protected:
    CatInfo();
    const char *pName;
    float fTime;
    unsigned int uiSubCategories;
};

struct ThreadInfo {
    unsigned __int64 QID() const;
    unsigned int QNumCategories() const;
protected:
    ThreadInfo();
    unsigned __int64 ulThreadID;
    unsigned int uiCategories;
};

struct FrameInfo {
    unsigned int QNumThreads() const;
    float QTime() const;
protected:
    FrameInfo();
    unsigned int uiThreads;
    float fTime;
};

class Functor {
public:
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::FrameInfo &, unsigned int, unsigned int) = 0;
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::ThreadInfo &) = 0;
    virtual BSContainer::ForEachResult operator()(const BSPerfBudget::CatInfo &, unsigned int) = 0;
};

}  // namespace BSPerfBudget

class BSAutoPerf {
public:
    BSAutoPerf(const BSPerfBudget::TYPE aeTypeC, const char *apName);
    ~BSAutoPerf();
    BSPerfBudget::TYPE eType;
};
