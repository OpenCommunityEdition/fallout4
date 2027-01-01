#pragma once
#include "bscore/bsstaticarray.h"
#include "bscore/bstsingleton.h"

class BSThreadStages;
class BSThreadStagesManager;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSThreadStagesManager : public BSTSingletonSDM<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer>, private BSStaticArray<BSThreadStages *> {
public:
    BSThreadStagesManager(unsigned int auiThreads);
    ~BSThreadStagesManager();
    void InitStages(unsigned int auiThread, unsigned int auiEventCount);
    void Reset(unsigned int aThread);
    void Reset();
    bool Test(unsigned int auiThread, unsigned int auiStage) const;
    void Wait(unsigned int auiThread, unsigned int auiStage) const;
    static void ResetThreadStages();
    static void SetThreadStage(unsigned int auiStage);
    static bool TestThreadStage(unsigned int auiIndex, unsigned int auiStage);
    static void WaitOnThreadStage(unsigned int auiIndex, unsigned int auiStage);
    static void SetLocalStageIndex(unsigned int auiIndex);
    static unsigned int QLocalStageIndex();
protected:
    template <class Functor>
    void DoTo(unsigned int auiThread, const Functor &aFunctor) {
        TestRange(auiThread);
        aFunctor(pElements[auiThread]);
    }

    template <class Functor>
    void DoTo(unsigned int auiThread, const Functor &aFunctor) const {
        TestRange(auiThread);
        const BSThreadStages *pStages = pElements[auiThread];
        if (pStages)
            aFunctor(*pStages);
    }

    template <class Functor>
    void ForEach(const Functor &aFunctor) {
        for (unsigned int i = 0; i < uiNumElements; ++i)
            aFunctor(pElements[i]);
    }

    void Kill();
    void Signal(unsigned int auiThread, unsigned int auiStage);
private:
    void TestRange(unsigned int auiThread) const {}
#ifdef BETAVERSION
public:
    unsigned int GetCurrentStage(unsigned int auiThread) const;
#endif
};
