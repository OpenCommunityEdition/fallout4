#pragma once

class BGSGamebryoSequenceGenerator;
class BGSGamebryoSequenceTrigger;
class IGamebryoSequenceGeneratorHolderSingleton;
class hkbBehaviorGraph;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class IGamebryoSequenceGeneratorHolderSingleton {
protected:
    virtual ~IGamebryoSequenceGeneratorHolderSingleton();
private:
    virtual bool ActivateSequenceImpl(const hkbBehaviorGraph &, BGSGamebryoSequenceGenerator &, float &, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> &) = 0;
    virtual bool DeactivateSequenceImpl(const BGSGamebryoSequenceGenerator &) = 0;
    virtual bool UpdateSequenceImpl(const BGSGamebryoSequenceGenerator &, float &) = 0;
public:
    static bool ActivateSequence(const hkbBehaviorGraph &, BGSGamebryoSequenceGenerator &, float &, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> &);
    static bool DeactivateSequence(const BGSGamebryoSequenceGenerator &);
    static bool UpdateSequence(const BGSGamebryoSequenceGenerator &, float &);
protected:
    static void SetInstance(IGamebryoSequenceGeneratorHolderSingleton * apInstance);
    IGamebryoSequenceGeneratorHolderSingleton();
private:
    static IGamebryoSequenceGeneratorHolderSingleton * pInstance;
};
