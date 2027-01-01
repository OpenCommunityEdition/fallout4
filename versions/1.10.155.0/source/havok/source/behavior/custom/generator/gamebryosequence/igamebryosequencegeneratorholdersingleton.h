#pragma once

class BGSGamebryoSequenceGenerator;
class BGSGamebryoSequenceTrigger;
class IGamebryoSequenceGeneratorHolderSingleton;
class hkbBehaviorGraph;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class IGamebryoSequenceGeneratorHolderSingleton {
protected:
    virtual ~IGamebryoSequenceGeneratorHolderSingleton() {}
private:
    virtual bool ActivateSequenceImpl(const hkbBehaviorGraph &, BGSGamebryoSequenceGenerator &, float &, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> &) = 0;
    virtual bool DeactivateSequenceImpl(const BGSGamebryoSequenceGenerator &) = 0;
    virtual bool UpdateSequenceImpl(const BGSGamebryoSequenceGenerator &, float &) = 0;
public:

    static bool ActivateSequence(const hkbBehaviorGraph &a0, BGSGamebryoSequenceGenerator &a1, float &a2, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> &a3) {
        return pInstance ? pInstance->ActivateSequenceImpl(a0, a1, a2, a3) : false;
    }

    static bool DeactivateSequence(const BGSGamebryoSequenceGenerator &a0) {
        return pInstance ? pInstance->DeactivateSequenceImpl(a0) : false;
    }

    static bool UpdateSequence(const BGSGamebryoSequenceGenerator &a0, float &a1) {
        return pInstance ? pInstance->UpdateSequenceImpl(a0, a1) : false;
    }

protected:
    static void SetInstance(IGamebryoSequenceGeneratorHolderSingleton * apInstance) { pInstance = apInstance; }
    IGamebryoSequenceGeneratorHolderSingleton() {}
private:
    static IGamebryoSequenceGeneratorHolderSingleton * pInstance;
};
