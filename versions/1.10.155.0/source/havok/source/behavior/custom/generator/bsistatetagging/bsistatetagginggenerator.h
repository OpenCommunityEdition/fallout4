#pragma once
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class BSiStateTaggingGenerator;
class BSiStateTaggingStateListener;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbStateMachine;
struct hkInternalClassMember;

class BSiStateTaggingGenerator : public hkbGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    BSiStateTaggingGenerator(const BSiStateTaggingGenerator &);
public:
    BSiStateTaggingGenerator(hkFinishLoadedObjectFlag);
    BSiStateTaggingGenerator();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_pDefaultGenerator;  // 0x90
    int m_iStateToSetAs;  // 0x98
    int m_iPriority;  // 0x9c
};

class BSiStateTaggingStateListener : public hkbStateListener {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    BSiStateTaggingStateListener(const BSiStateTaggingStateListener &);
    BSiStateTaggingStateListener(hkFinishLoadedObjectFlag);
    BSiStateTaggingStateListener(int, int);
    BSiStateTaggingStateListener & operator=(const BSiStateTaggingStateListener &);
    virtual const hkClass * getClassType() const;
    virtual hkbStateListener * clone();
    virtual void onEnterImplementation(const hkbContext &, hkbStateMachine &);
    virtual void onExitImplementation(const hkbContext &, hkbStateMachine &);
    static const hkInternalClassMember Members[0];
private:
    int m_iStateToSetAs;  // 0x10
    int m_iPriority;  // 0x14
};
