#pragma once

class BSTArrayHeapAllocator;
class bhkNPCollisionObject;
class hknpSolverData;
struct hkTaskGraph;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;

class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener() {}
private:
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void BeforeWholePhysicsUpdate_FinishImpl();
    virtual void BeforeAnyPhysicsStep_GenerateGraphImpl(int, hkTaskGraph *, float, float);
    virtual void BeforeAnyPhysicsStep_FinishImpl(float, float);
    virtual void BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int, hkTaskGraph *, hknpSolverData *, float, float);
    virtual void BetweenPhysicsCollideAndSolve_FinishImpl(hknpSolverData *, float, float);
    virtual void AfterAnyPhysicsStep_GenerateGraphImpl(int, hkTaskGraph *, float, float);
    virtual void AfterAnyPhysicsStep_FinishImpl(float, float);
    virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void AfterWholePhysicsUpdate_FinishImpl();
public:
    bhkIWorldStepListener() : pDeferredReleaseColObjs(0) {}
    void BeforeWholePhysicsUpdate_GenerateGraph(int aiNumThreads, hkTaskGraph *apTaskGraphOut, BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs) {
        pDeferredReleaseColObjs = apDeferredReleaseColObjs;
        BeforeWholePhysicsUpdate_GenerateGraphImpl(aiNumThreads, apTaskGraphOut);
    }
    void BeforeWholePhysicsUpdate_Finish() { BeforeWholePhysicsUpdate_FinishImpl(); }
    void BeforeAnyPhysicsStep_GenerateGraph(int aiNumThreads, hkTaskGraph *apTaskGraphOut, float afPctTotalStep, float afSubStepTime) {
        BeforeAnyPhysicsStep_GenerateGraphImpl(aiNumThreads, apTaskGraphOut, afPctTotalStep, afSubStepTime);
    }
    void BeforeAnyPhysicsStep_Finish(float afPctTotalStep, float afSubStepTime) {
        BeforeAnyPhysicsStep_FinishImpl(afPctTotalStep, afSubStepTime);
    }
    void BetweenPhysicsCollideAndSolve_GenerateGraph(int aiNumThreads, hkTaskGraph *apTaskGraphOut, hknpSolverData *apSolverData, float afPctTotalStep, float afSubStepTime) {
        BetweenPhysicsCollideAndSolve_GenerateGraphImpl(aiNumThreads, apTaskGraphOut, apSolverData, afPctTotalStep, afSubStepTime);
    }
    void BetweenPhysicsCollideAndSolve_Finish(hknpSolverData *apSolverData, float afPctTotalStep, float afSubStepTime) {
        BetweenPhysicsCollideAndSolve_FinishImpl(apSolverData, afPctTotalStep, afSubStepTime);
    }
    void AfterAnyPhysicsStep_GenerateGraph(int aiNumThreads, hkTaskGraph *apTaskGraphOut, float afPctTotalStep, float afSubStepTime) {
        AfterAnyPhysicsStep_GenerateGraphImpl(aiNumThreads, apTaskGraphOut, afPctTotalStep, afSubStepTime);
    }
    void AfterAnyPhysicsStep_Finish(float afPctTotalStep, float afSubStepTime) {
        AfterAnyPhysicsStep_FinishImpl(afPctTotalStep, afSubStepTime);
    }
    void AfterWholePhysicsUpdate_GenerateGraph(int aiNumThreads, hkTaskGraph *apTaskGraphOut) {
        AfterWholePhysicsUpdate_GenerateGraphImpl(aiNumThreads, apTaskGraphOut);
    }
    void AfterWholePhysicsUpdate_Finish() { AfterWholePhysicsUpdate_FinishImpl(); }
protected:
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *pDeferredReleaseColObjs;
};
