#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/igamebryosequencegeneratorholdersingleton.h"

class BGSGamebryoSequenceGenerator;
class BGSGamebryoSequenceGeneratorHolderSingleton;
class BGSGamebryoSequenceTrigger;
class BShkbAnimationGraph;
class NiControllerSequence;
class hkbBehaviorGraph;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSGamebryoSequenceGeneratorHolderSingleton : public BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer>, public IGamebryoSequenceGeneratorHolderSingleton {
public:
    BGSGamebryoSequenceGeneratorHolderSingleton();
    virtual ~BGSGamebryoSequenceGeneratorHolderSingleton();
    static void InitSDM();
    static void KillSDM();
protected:
    virtual bool ActivateSequenceImpl(const hkbBehaviorGraph & arRootGraph, BGSGamebryoSequenceGenerator & arGamebryoSequenceGenerator, float & arfSequenceLength, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> & arEventA);
    virtual bool DeactivateSequenceImpl(const BGSGamebryoSequenceGenerator & arGamebryoSequenceGeneratorC);
    virtual bool UpdateSequenceImpl(const BGSGamebryoSequenceGenerator & arGamebryoSequenceGeneratorC, float & arfSequenceLength);
    void RetrieveEventsFromSequence(const BShkbAnimationGraph & arhkbAnimationGraph, const NiControllerSequence & arSequence, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> & arEventA);
};
