#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"

namespace BSPerfBudget { class Category; class Functor; class Manager; class ThreadSink; struct FrameCaptured; }
namespace BSThreadEvent { struct ThreadEvent; }

namespace BSPerfBudget {

class Category {
public:
    typedef BSTHashMap<const void *, BSPerfBudget::Category *> CategoryContainer;
    Category(const char *apName, const BSPerfBudget::TYPE aeTypeC);
    ~Category();
    void Clear();
    const char *QName() const;
    BSPerfBudget::Category *GetSubCategory(const char *apName, bool abCreateIfNotFound);
    unsigned int QNumSubCategories() const;
    __int64 QTime() const;
    void Reset();
    void Begin(__int64 aTime);
    __int64 End(__int64 aTime);
    BSPerfBudget::Category *AddSubCategory(const char *apName);
    BSPerfBudget::TYPE QType() const;

    template <class Functor>
    void ForEachSubCategory(Functor aFunc) const {
        SubCategoryM.ForEach(aFunc);
    }

private:
    static unsigned int uiIDCounter;
    const char *pName;
    BSPerfBudget::TYPE eType;
    BSTHashMap<const void *, BSPerfBudget::Category *> SubCategoryM;
    __int64 StartTime;
    __int64 TotalTime;
    unsigned int uiID;
};

class CategoryStack {
public:
    CategoryStack();
    unsigned int QSize() const;
    BSPerfBudget::Category *GetTop(bool abDrop);
    BSPerfBudget::Category *GetTop() const;
    void Push(BSPerfBudget::Category *apValue);
    BSPerfBudget::Category *Pop();
    void DropAll();
    static const unsigned int uiStackSizeC = 32;
private:
    BSPerfBudget::Category *CatA[32];
    unsigned int uiCount;
};

class Manager {
public:
    Manager(const BSPerfBudget::TYPE aeTypeC);
    unsigned int QNumCategories() const;
    unsigned int QThreadID() const;
    const BSPerfBudget::Category &QRootCategory() const;
    void BeginFrame();
    __int64 EndFrame(__int64 aTime);
    void BeginCategory(const char *apName);
    void EndCategory();
    const char *GetCurrentCategoryName() const;
    __int64 QTotalTime() const;
    bool QThreadEnabled() const;
    void SetThreadEnabled(bool abTF);
private:
    BSPerfBudget::CategoryStack Stack;
    BSPerfBudget::Category RootCategory;
    unsigned int ThreadID;
    bool bThreadEnabled;
};

class ThreadSink : public BSTEventSink<BSThreadEvent::ThreadEvent>, public BSTSingletonSDM<BSPerfBudget::ThreadSink, BSTSingletonSDMOpStaticBuffer> {
public:
    ThreadSink();
    virtual ~ThreadSink();
    virtual BSEventNotifyControl ProcessEvent(const BSThreadEvent::ThreadEvent &, BSTEventSource<BSThreadEvent::ThreadEvent> *);
};

class DataCollection : public BSTEventSink<BSPerfBudget::FrameCaptured> {
public:
    struct _CatInfo : public BSPerfBudget::CatInfo {
        _CatInfo(const BSPerfBudget::Category &arSource);
        const BSPerfBudget::DataCollection::_CatInfo *op(BSPerfBudget::DataCollection *apDataCollection, BSPerfBudget::Functor &aFunc, unsigned int auiDepth, unsigned int auiCount) const;
    };
    struct _ThreadInfo : public BSPerfBudget::ThreadInfo {
        _ThreadInfo(BSPerfBudget::Manager &arManager);
        const BSPerfBudget::DataCollection::_ThreadInfo *op(BSPerfBudget::DataCollection *apDataCollection, BSPerfBudget::Functor &aFunc, unsigned int auiCount) const;
    private:
        const BSPerfBudget::DataCollection::_CatInfo *GetFirstCategory(BSPerfBudget::DataCollection *apDataCollection) const;
    };
    struct _FrameInfo : public BSPerfBudget::FrameInfo {
        _FrameInfo();
        BSPerfBudget::DataCollection::_FrameInfo *QNext() const;
        void SetNext(BSPerfBudget::DataCollection::_FrameInfo *apNext);
        void SetThreads(unsigned int auiThreads);
        void SetTime(float afTime);
        BSContainer::ForEachResult op(BSPerfBudget::DataCollection *apDataCollection, BSPerfBudget::Functor &aFunc, unsigned int auiFrameCount, unsigned int auiFrame) const;
    private:
        const BSPerfBudget::DataCollection::_ThreadInfo *GetFirstThread(BSPerfBudget::DataCollection *apDataCollection) const;
        BSPerfBudget::DataCollection::_FrameInfo *pNext;
    };
    struct SubCatFunctor {
        SubCatFunctor(BSPerfBudget::DataCollection *apDataCollection);
        BSContainer::ForEachResult operator()(const void *, const BSPerfBudget::Category *);
        BSPerfBudget::DataCollection *pDataCollection;
    };
private:
    void RemoveOldestFrame();

    // The place in the ring buffer that comes auiCount objects after apCurrent.
    template <class T>
    const T *NextMemPoint(const T *apCurrent, unsigned int auiCount) {
        const T *pnext = apCurrent;
        pnext += auiCount;
        if (reinterpret_cast<const unsigned char *>(pnext) >= pBuffer + uiBufferSize)
            pnext = reinterpret_cast<const T *>(pBuffer);
        return pnext;
    }

    BSPerfBudget::DataCollection::_FrameInfo *NextFrame();
    unsigned char *AllocSpace(unsigned int auiSize);
    virtual BSEventNotifyControl ProcessEvent(const BSPerfBudget::FrameCaptured &, BSTEventSource<BSPerfBudget::FrameCaptured> *);
public:
    static void SetBufferSize(unsigned int auiSize);
    const BSPerfBudget::DataCollection::_FrameInfo *GetFirstFrame() const;
    unsigned int QFrameCount() const;
    DataCollection(const BSPerfBudget::TYPE aeTypeC);
    virtual ~DataCollection();
private:
    static const unsigned int uiMinBufferSizeC = 16384;
    static const unsigned int uiOverflowC = 50;
    static unsigned int uiBufferSize;
    BSPerfBudget::TYPE eType;
    unsigned char *pBuffer;
    unsigned char *pStart;
    const unsigned char *pEnd;
    BSPerfBudget::DataCollection::_FrameInfo *pLastFrame;
    unsigned int uiFrameCount;
};

}  // namespace BSPerfBudget
