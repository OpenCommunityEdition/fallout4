#pragma once
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkaPoseMatchingUtility;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbNode;
class hkbPoseMatchingGenerator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class hkbPoseMatchingGenerator : public hkbBlenderGenerator {
public:
    enum Mode {
        MODE_MATCH,
        MODE_PLAY,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbPoseMatchingGenerator(hkFinishLoadedObjectFlag);
protected:
    hkbPoseMatchingGenerator(const hkbPoseMatchingGenerator &);
public:
    hkbPoseMatchingGenerator();
    virtual ~hkbPoseMatchingGenerator();
    virtual const hkClass * getClassType() const;
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void updateSync(const hkbContext &);
    float getError();
private:
    void updateInternal(const hkbContext &, float);
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkQuaternionf m_worldFromModelRotation;  // 0xe0
    float m_blendSpeed;  // 0xf0
    float m_minSpeedToSwitch;  // 0xf4
    float m_minSwitchTimeNoError;  // 0xf8
    float m_minSwitchTimeFullError;  // 0xfc
    int m_startPlayingEventId;  // 0x100
    int m_startMatchingEventId;  // 0x104
    short m_rootBoneIndex;  // 0x108
    short m_otherBoneIndex;  // 0x10a
    short m_anotherBoneIndex;  // 0x10c
    short m_pelvisIndex;  // 0x10e
    hkEnum<hkbPoseMatchingGenerator::Mode, signed char> m_mode;  // 0x110
protected:
    int m_currentMatch;  // 0x114
    int m_bestMatch;  // 0x118
    float m_timeSinceBetterMatch;  // 0x11c
    float m_error;  // 0x120
    hkBool m_resetCurrentMatchLocalTime;  // 0x124
    hkaPoseMatchingUtility * m_poseMatchingUtility;  // 0x128
};
