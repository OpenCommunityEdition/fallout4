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
    void Kill();
    void Signal(unsigned int auiThread, unsigned int auiStage);
private:
    void TestRange(unsigned int auiThread) const;
};
