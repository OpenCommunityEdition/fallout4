#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbGeneratorSyncInfo;
struct hkInternalClassMember;

class hkbGeneratorSyncInfo {
public:
    struct SyncPoint {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SyncPoint);
        static const hkClass & staticClass();
        SyncPoint() {}
        void init() {
            m_id = -1;
            m_time = 0.0f;
        }
        static const hkInternalClassMember Members[0];
        int m_id;  // 0x0
        float m_time;  // 0x4
    };
    struct ActiveInterval {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ActiveInterval);
        static const hkClass & staticClass();
        ActiveInterval(hkFinishLoadedObjectFlag flag) {}
        ActiveInterval();
        bool isValid() const { return -1.0f != m_fraction; }
        void reset() { m_fraction = -1.0f; }
        static const hkInternalClassMember Members[0];
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];  // 0x0
        float m_fraction;  // 0x10
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbGeneratorSyncInfo);
    static const hkClass & staticClass();
    hkbGeneratorSyncInfo(hkFinishLoadedObjectFlag flag);
    hkbGeneratorSyncInfo(const hkbGeneratorSyncInfo &);
    hkbGeneratorSyncInfo();
    void operator=(const hkbGeneratorSyncInfo & other);
    void setUnsyncable();
    bool canSync() const { return 0.0f != m_duration; }
    bool isAdditive() const;
    float getDuration() const { return m_duration; }
    void mirrorSyncInfo(const hkbContext &);
    bool computeActiveIntervalFromCommonPoints(int *, int);
    bool computeActiveIntervalFromOther(const hkbGeneratorSyncInfo &, bool);
    void computeLocalTimeFromOther(const hkbGeneratorSyncInfo &);
    float computeLocalTimeFromActiveInterval() const;
    void setLocalTime(float afValue) {
        m_localTime = afValue;
        m_activeInterval.m_fraction = -1.0f;
    }
protected:
    float computeActiveIntervalFraction(float, float, float) const;
    void findNextSyncPoint(float, const int *, int, hkbGeneratorSyncInfo::SyncPoint &) const;
    void findPreviousSyncPoint(float, const int *, int, hkbGeneratorSyncInfo::SyncPoint &) const;
public:
    static const hkInternalClassMember Members[0];
    static const int MAX_SYNC_POINTS;
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];  // 0x0
    float m_duration;  // 0x80
    float m_localTime;  // 0x84
    float m_playbackSpeed;  // 0x88
    signed char m_numSyncPoints;  // 0x8c
    hkBool m_isCyclic;  // 0x8d
    hkBool m_isMirrored;  // 0x8e
    hkBool m_isAdditive;  // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;  // 0x90
#if HK_SOURCE_STATE != 1  // not in the older sources
    float m_nativePlaybackSpeed;  // 0xa4
#endif
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbReferencedGeneratorSyncInfo);
    static const hkClass & staticClass();
    hkbReferencedGeneratorSyncInfo(hkFinishLoadedObjectFlag flag);
    hkbReferencedGeneratorSyncInfo(const hkbGeneratorSyncInfo &);
    static const hkInternalClassMember Members[0];
    hkbGeneratorSyncInfo m_syncInfo;  // 0x10
};

#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.inl"
