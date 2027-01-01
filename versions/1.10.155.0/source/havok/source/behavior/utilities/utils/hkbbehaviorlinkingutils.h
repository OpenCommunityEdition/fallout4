#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"

class hkBool;
class hkStringBuf;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterSetup;
class hkbCharacterStringData;
class hkbClipGenerator;
class hkbContext;
class hkbGenerator;
class hkbSequence;
class hkbSymbolIdMap;
class hkbSymbolLinker;
struct hkContainerHeapAllocator;
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkArray;
template <class T, class U> class hkStorageStringMap;
template <class T> class hkArrayBase;

class hkbBehaviorLinkingUtils {
public:
    struct BundleBindingInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int m_startingIndex;  // 0x0
        hkStringMap<int, hkContainerHeapAllocator> m_animationNameToIndex;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void linkCharacterAndBehaviors(hkbCharacter &, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    static void linkCharacterAndBehaviors(hkbCharacter &, hkbBehaviorGraph *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    static void unlinkCharacterAndBehaviors(hkbCharacter &);
    static void unlinkCharacterAndBehaviors(hkbCharacter &, hkbBehaviorGraph *);
    static void allocateBehaviorDataAndStringData(hkbBehaviorGraph &);
    static void linkBehavior(hkbBehaviorGraph &, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    static void linkBehaviors(hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator> &, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    static void linkBehaviorAttributes(hkbBehaviorGraph &, hkbSymbolLinker &);
    static void linkBehaviorVariables(hkbBehaviorGraph &, hkbSymbolLinker &);
    static void linkBehaviorEvents(hkbBehaviorGraph &, hkbSymbolLinker &);
    static void linkSequenceVariables(hkbSequence &, hkbSymbolLinker &);
    static void linkSequenceEvents(hkbSequence &, hkbSymbolLinker &);
    static void linkCharacterProperties(hkbCharacterSetup &, hkbSymbolLinker &);
    static void linkBehaviorCharacterProperties(hkbBehaviorGraph &, hkbSymbolLinker &);
    static void unlinkBehavior(hkbBehaviorGraph &);
    static unsigned int SplitAnnotationToEventAndPayload(const char *, hkStringBuf &, hkStringBuf &);
    static void convertAnnotationsToTriggers(hkbAnimationBindingSet *, const hkStringMap<int, hkContainerHeapAllocator> &);
    static void convertAnnotationsToTriggers(hkbAnimationBindingWithTriggers *, const hkStringMap<int, hkContainerHeapAllocator> &);
    static void convertAnnotationsToTriggers(hkbBehaviorGraph &, const hkStringMap<int, hkContainerHeapAllocator> &);
    static void convertAnnotationsToTriggers(hkbClipGenerator &, const hkStringMap<int, hkContainerHeapAllocator> &, const hkbSymbolIdMap *);
    static void removeAnnotationTriggers(hkbBehaviorGraph &);
    static void linkClipBindings(const hkbCharacterStringData *, hkbBehaviorGraph *, hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator> &);
    static void reactivateClips(const hkArrayBase<hkbCharacter *> &, const hkArrayBase<hkBool> &);
    static void initAnimationBindingSet(const hkbCharacterStringData *, hkbAnimationBindingSet *);
    static void connectAllReferenceBehaviors(hkbGenerator *, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &);
    static void copyIdMappersAndAnimationBindings(hkbBehaviorGraph *, hkbBehaviorGraph *);
    static void compileExpressions(hkbBehaviorGraph *, bool);
    static void precomputeNodeTemplates(hkbContext &, hkbBehaviorGraph *);
    static void publicLinkSubBehavior(hkbBehaviorGraph & rootBehavior, hkbBehaviorGraph & subBehavior, hkbSymbolLinker * attributeLinker, hkbSymbolLinker * variableLinker, hkbSymbolLinker * eventLinker, hkbSymbolLinker * characterPropertyLinker);
    static void publicCompileExpressionConditions(const hkbContext & arContext, hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator> & arTransitions);
private:
    static void linkSubBehavior(hkbBehaviorGraph &, hkbBehaviorGraph &, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    static void copyIdMappersAndAnimationBindingsInternal(hkbBehaviorGraph *, hkbBehaviorGraph *, hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator> &);
    static void compileExpressionConditions(const hkbContext &, hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator> &);
    static void buildClipNameDataToBundleNameData(const hkbCharacterStringData *, hkStringMap<hkbBehaviorLinkingUtils::BundleBindingInfo *, hkContainerHeapAllocator> &, hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator> &, hkStringMap<int, hkContainerHeapAllocator> &);
};
