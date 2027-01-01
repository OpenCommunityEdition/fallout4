#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbScriptGenerator;
struct hkInternalClassMember;

class hkbScriptGenerator : public hkbGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbScriptGenerator(hkFinishLoadedObjectFlag);
    hkbScriptGenerator(const hkbScriptGenerator &);
    hkbScriptGenerator();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual bool canRecycleOutput() const;
    virtual void preUpdate(const hkbContext &, float);
    float hasGenerateScript();
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbGenerator> m_child;  // 0x88
    hkStringPtr m_onActivateScript;  // 0x90
    hkStringPtr m_onPreUpdateScript;  // 0x98
    hkStringPtr m_onGenerateScript;  // 0xa0
    hkStringPtr m_onHandleEventScript;  // 0xa8
    hkStringPtr m_onDeactivateScript;  // 0xb0
private:
    int m_refOnActivate;  // 0xb8
    int m_refOnPreUpdate;  // 0xbc
    int m_refOnGenerate;  // 0xc0
    int m_refOnHandleEvent;  // 0xc4
    int m_refOnDeactivate;  // 0xc8
    float m_timeStep;  // 0xcc
};
