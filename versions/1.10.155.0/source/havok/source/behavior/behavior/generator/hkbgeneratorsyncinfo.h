#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        SyncPoint();
        void init();
        static const hkInternalClassMember Members[0];
        int m_id;  // 0x0
        float m_time;  // 0x4
    };
    struct ActiveInterval {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        ActiveInterval(hkFinishLoadedObjectFlag);
        ActiveInterval();
        bool isValid() const;
        void reset();
        static const hkInternalClassMember Members[0];
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];  // 0x0
        float m_fraction;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbGeneratorSyncInfo(hkFinishLoadedObjectFlag);
    hkbGeneratorSyncInfo(const hkbGeneratorSyncInfo &);
    hkbGeneratorSyncInfo();
    void operator=(const hkbGeneratorSyncInfo &);
    void setUnsyncable();
    bool canSync() const;
    bool isAdditive() const;
    float getDuration() const;
    void mirrorSyncInfo(const hkbContext &);
    bool computeActiveIntervalFromCommonPoints(int *, int);
    bool computeActiveIntervalFromOther(const hkbGeneratorSyncInfo &, bool);
    void computeLocalTimeFromOther(const hkbGeneratorSyncInfo &);
    float computeLocalTimeFromActiveInterval() const;
    void setLocalTime(float);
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
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbReferencedGeneratorSyncInfo(hkFinishLoadedObjectFlag);
    hkbReferencedGeneratorSyncInfo(const hkbGeneratorSyncInfo &);
    static const hkInternalClassMember Members[0];
    hkbGeneratorSyncInfo m_syncInfo;  // 0x10
};
