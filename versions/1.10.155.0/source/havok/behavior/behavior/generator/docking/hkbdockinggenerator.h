#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbClipGenerator;
class hkbContext;
class hkbDockingGenerator;
class hkbGeneratorOutput;
struct hkInternalClassMember;

class hkbDockingGenerator : public hkbGenerator {
public:
    enum BlendType {
        BLEND_TYPE_BLEND_IN,
        BLEND_TYPE_FULL_ON,
    };
    enum DockingFlagBits {
        FLAG_NONE,
        FLAG_DOCK_TO_FUTURE_POSITION,
        FLAG_OVERRIDE_MOTION,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbDockingGenerator(hkFinishLoadedObjectFlag);
protected:
    hkbDockingGenerator(const hkbDockingGenerator &);
public:
    hkbDockingGenerator();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual bool canRecycleOutput() const;
protected:
    void intializeDockingInterval(const hkbContext &);
    hkbClipGenerator * findFirstLeafWardClip(const hkbContext &, hkbNode *) const;
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    short m_dockingBone;  // 0x88
    hkVector4f m_translationOffset;  // 0x90
    hkQuaternionf m_rotationOffset;  // 0xa0
    hkEnum<hkbDockingGenerator::BlendType, signed char> m_blendType;  // 0xb0
    hkFlags<hkbDockingGenerator::DockingFlagBits, unsigned short> m_flags;  // 0xb2
    hkRefPtr<hkbGenerator> m_child;  // 0xb8
    int m_intervalStart;  // 0xc0
    int m_intervalEnd;  // 0xc4
protected:
    float m_localTime;  // 0xc8
    float m_previousLocalTime;  // 0xcc
    float m_intervalStartLocalTime;  // 0xd0
    float m_intervalEndLocalTime;  // 0xd4
};
