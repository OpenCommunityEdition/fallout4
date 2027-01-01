#pragma once
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBlenderGenerator;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbProceduralBlenderGenerator;
struct hkInternalClassMember;

class hkbProceduralBlenderGenerator : public hkbGenerator {
    virtual int getNumGenerators() const = 0;
    virtual hkbGenerator * getGenerator(int) const = 0;
    virtual void computeBlendWeights(float *) const = 0;
protected:
    virtual void cleanup();
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    hkbProceduralBlenderGenerator(const hkbProceduralBlenderGenerator &);
public:
    hkbProceduralBlenderGenerator(hkFinishLoadedObjectFlag);
    hkbProceduralBlenderGenerator(hkbNodeType);
    virtual ~hkbProceduralBlenderGenerator();
    virtual void activate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void precompute(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const = 0;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    virtual void preUpdate(const hkbContext &, float);
protected:
    hkbBlenderGenerator * getBlender() const;
    void setBlender(hkbBlenderGenerator *);
private:
    void createBlender(const hkbContext &);
    void destroyBlender();
    void updateWeights(const hkbContext &);
public:
    static const hkInternalClassMember Members[0];
private:
    hkRefPtr<hkbBlenderGenerator> m_blender;  // 0x88
};
