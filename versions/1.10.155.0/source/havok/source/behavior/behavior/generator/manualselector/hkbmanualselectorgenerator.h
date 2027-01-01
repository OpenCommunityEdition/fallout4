#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbCustomIdSelector;
class hkbGeneratorOutput;
class hkbManualSelectorGenerator;
class hkbNodeInternalStateInfo;
class hkbTransitionEffect;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class hkbManualSelectorGenerator : public hkbGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbManualSelectorGenerator(hkFinishLoadedObjectFlag);
protected:
    hkbManualSelectorGenerator(const hkbManualSelectorGenerator &);
public:
    hkbManualSelectorGenerator();
    virtual ~hkbManualSelectorGenerator();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &) const;
    virtual void setInternalStateUser(const hkbContext &, const hkReferencedObject &, hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> &);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    void setGenerator(int, hkbGenerator *);
    const hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & QActiveTransitions() const;
    hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & QActiveTransitions();
    const short & QCurrentGeneratorIndex() const;
    short & QCurrentGeneratorIndex();
    short & QGeneratorIndexAtActivate();
private:
    short getSelectedGeneratorIndex(const hkbContext &);
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkArray<hkbGenerator *, hkContainerHeapAllocator> m_generators;  // 0x88
    short m_selectedGeneratorIndex;  // 0x98
    hkRefPtr<hkbCustomIdSelector> m_indexSelector;  // 0xa0
    hkBool m_selectedIndexCanChangeAfterActivate;  // 0xa8
    hkbTransitionEffect * m_generatorChangedTransitionEffect;  // 0xb0
protected:
    short m_currentGeneratorIndex;  // 0xb8
    short m_generatorIndexAtActivate;  // 0xba
    hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;  // 0xc0
};
