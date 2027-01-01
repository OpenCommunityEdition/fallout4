#pragma once
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class BSCyclicBlendTransitionGenerator;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBlenderGenerator;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class BSCyclicBlendTransitionGenerator : public hkbGenerator {
public:
    enum CurrentBlendMode {
        MODE_INACTIVE = -1,
        MODE_DEFAULT,
        MODE_FROZEN,
        MODE_BLENDING,
        MODE_WAITINGFORBLENDING,
        MODE_LOCKED,
        MODE_LOCKED_WAITINGFORBLENDING,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    BSCyclicBlendTransitionGenerator(const BSCyclicBlendTransitionGenerator &);
public:
    BSCyclicBlendTransitionGenerator(hkFinishLoadedObjectFlag);
    BSCyclicBlendTransitionGenerator();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    hkEnum<BSCyclicBlendTransitionGenerator::CurrentBlendMode, signed char> getCurrentBlendMode();
private:
    hkbBlenderGenerator * GetActiveBlenderFromTemplate(const hkbContext &, hkbGenerator *);
    int GetCurrentNumberOfChildren() const;
public:
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_pBlenderGenerator;  // 0x90
    hkbEventProperty m_EventToFreezeBlendValue;  // 0x98
    hkbEventProperty m_EventToCrossBlend;  // 0xa8
    hkbEventProperty m_TransitionOutEvent;  // 0xb8
    hkbEventProperty m_TransitionInEvent;  // 0xc8
    float m_fBlendParameter;  // 0xd8
    float m_fTransitionDuration;  // 0xdc
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_eBlendCurve;  // 0xe0
private:
    hkArray<hkbBlenderGenerator *, hkContainerHeapAllocator> m_pTransitionBlenderGeneratorsA;  // 0xe8
    hkArray<short, hkContainerHeapAllocator> m_sortedChildren;  // 0xf8
    hkbGeneratorOutput * m_pTempOutput;  // 0x108
    hkEnum<BSCyclicBlendTransitionGenerator::CurrentBlendMode, signed char> m_currentMode;  // 0x110
};
