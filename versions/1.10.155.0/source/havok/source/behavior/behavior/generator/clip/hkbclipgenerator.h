#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/playback/multithreaded/sampleandcombine/hkaanimationsampleandcombinejobs.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkaAnimation;
class hkaAnimationBinding;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlMapperData;
class hkaMirroredSkeleton;
class hkbAnimationBindingWithTriggers;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbClipGenerator;
class hkbClipTrigger;
class hkbClipTriggerArray;
class hkbContext;
class hkbEventBase;
class hkbEventQueue;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbNodeChildInfo;
namespace hkTrait { template <int T> struct TraitBool; }

class hkbClipTrigger {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbClipTrigger(hkFinishLoadedObjectFlag);
    hkbClipTrigger(const hkbClipTrigger &);
    hkbClipTrigger(float, const hkbEventBase &, bool, bool, bool);
    hkbClipTrigger();
    float getTriggerTime(float duration) const;
    static const hkInternalClassMember Members[0];
    float m_localTime;  // 0x0
    hkbEventProperty m_event;  // 0x8
    hkBool m_relativeToEndOfClip;  // 0x18
    hkBool m_acyclic;  // 0x19
    hkBool m_isAnnotation;  // 0x1a
};

class hkbClipTriggerArray : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbClipTriggerArray(hkFinishLoadedObjectFlag);
    hkbClipTriggerArray(const hkbClipTriggerArray &);
    hkbClipTriggerArray();
    static const hkInternalClassMember Members[0];
    hkArray<hkbClipTrigger, hkContainerHeapAllocator> m_triggers;  // 0x10
};

class hkbClipGenerator : public hkbGenerator {
public:
    struct Echo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        char operator==(const hkTrait::TraitBool<1> &) const;
        Echo(hkFinishLoadedObjectFlag);
        Echo();
        static const hkInternalClassMember Members[0];
        float m_offsetLocalTime;  // 0x0
        float m_weight;  // 0x4
        float m_dwdt;  // 0x8
    };
    enum PlaybackMode {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG,
        MODE_COUNT,
    };
    enum ClipFlags {
        FLAG_CONTINUE_MOTION_AT_END = 1,
        FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE,
        FLAG_MIRROR = 4,
        FLAG_FORCE_DENSE_POSE = 8,
        FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS = 16,
        FLAG_IGNORE_MOTION = 32,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbClipGenerator(hkFinishLoadedObjectFlag);
protected:
    hkbClipGenerator(const hkbClipGenerator &);
public:
    hkbClipGenerator(hkaDefaultAnimationControl *);
    hkbClipGenerator();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual void setLocalTime(const hkbContext &, float);
    virtual void startEcho(float);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> &, const hkbContext &);
    void setAnimationControl(hkaDefaultAnimationControl *);
    hkaDefaultAnimationControl * getAnimationControl() const;
    float getDurationLocalTime() const;
    void addTrigger(float, const hkbEventBase &, bool, bool, bool);
    bool isPingPongBackwards() const;
    const hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator> & getEchos() const;
    const hkQsTransformf & getExtractedMotion() const;
    float offsetLocalTime(float) const;
    bool hasMapper() const;
    hkaDefaultAnimationControlMapperData * getMapperData() const;
    void removeAnnotationTriggers();
    void computeAnimationData(const hkbContext &, int);
    void resetBindingPointers(const hkbContext &);
    void resetInternalStateAfterLoad();
    void setLocalLocalTime(float);
    float getLocalLocalTime() const;
    hkBool isActive() const;
    void setAnimationBindingIndex(short bindingIndex);
    short getAnimationBindingIndex() const;
private:
    void processCyclicTriggers(float, float, int, hkbEventQueue &, const hkbContext &);
    void processAcyclicTriggers(float, float, hkbEventQueue &, const hkbContext &);
    void processCyclicTriggersNoLoop(float, float, bool, hkbEventQueue &, const hkbContext &);
    void computeBeginAndEndLocalTime(const float, float &, float &, float &, int &, bool &) const;
    void computeFinalFrameTimes(const float, const unsigned int, float &, float &) const;
    void computeMotion(const hkaMirroredSkeleton *, const float, const float, const float, const int, hkQsTransformf &) const;
    float getEndOfClipLocalTime() const;
    float computeSpeed() const;
    float computeStartTime() const;
    void sortTriggers();
    void activateInternal();
    void deactivateInternal();
    void checkAtEnd();
    void getNumTracksNumFloatTracksAndAnimation(const hkbContext &, int, int &, int &, hkaAnimation *&);
    void addTriggersFromBindingSet(const hkbContext &, hkbAnimationBindingWithTriggers *);
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    static signed char m_maxEchos;
    hkStringPtr m_animationBundleName;  // 0x88
    hkStringPtr m_animationName;  // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;  // 0x98
    unsigned int m_userPartitionMask;  // 0xa0
    float m_cropStartAmountLocalTime;  // 0xa4
    float m_cropEndAmountLocalTime;  // 0xa8
    float m_startTime;  // 0xac
    float m_playbackSpeed;  // 0xb0
    float m_enforcedDuration;  // 0xb4
    float m_userControlledTimeFraction;  // 0xb8
private:
    short m_animationBindingIndex;  // 0xbc
public:
    hkEnum<hkbClipGenerator::PlaybackMode, signed char> m_mode;  // 0xbe
    signed char m_flags;  // 0xbf
private:
    hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator> m_animDatas;  // 0xc0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;  // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;  // 0xd8
    hkaDefaultAnimationControlMapperData * m_mapperData;  // 0xe0
    hkaAnimationBinding * m_binding;  // 0xe8
    int m_numAnimationTracks;  // 0xf0
protected:
    hkQsTransformf m_extractedMotion;  // 0x100
    hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator> m_echos;  // 0x130
    float m_localTime;  // 0x140
    float m_time;  // 0x144
    float m_previousUserControlledTimeFraction;  // 0x148
    int m_bufferSize;  // 0x14c
    hkBool m_atEnd;  // 0x150
    hkBool m_ignoreStartTime;  // 0x151
    hkBool m_pingPongBackward;  // 0x152
};
