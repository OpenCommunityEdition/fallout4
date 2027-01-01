#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkMonitorStream;

struct hknpCvxCvxCollideTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_CvxCvx;  // 0x0
    hkMonitorStream::MultiTimerCommand m_Gsk;  // 0x18
    hkPadSpu<unsigned int> m_rerunGskBecauseOfNormal;  // 0x30
    hkPadSpu<unsigned int> m_skippedSinceNoPredictedHit;  // 0x34
};

struct hknpCheckContactCacheTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_checkContactCache;  // 0x0
    hkPadSpu<unsigned int> m_maxRotationExceeded;  // 0x18
    hkPadSpu<unsigned int> m_maxPositionExceeded;  // 0x1c
};

struct hknpReuseContactCacheTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_reuseContactCache;  // 0x0
    hkPadSpu<unsigned int> m_compositeNumCachesReused;  // 0x18
};

struct hknpCvxCvxDetectorTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_CvxCvx;  // 0x0
    hknpCheckContactCacheTimers m_checkCacheTimers;  // 0x18
    hknpReuseContactCacheTimers m_reuseContactCache;  // 0x38
    hknpCvxCvxCollideTimers m_cvxCvxTimers;  // 0x58
    hkMonitorStream::MultiTimerCommand m_buildJac;  // 0x90
};

struct hknpSdfDetectorTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_Sdf;  // 0x0
    hkMonitorStream::MultiTimerCommand m_buildJac;  // 0x18
};

struct hknpCvxCompositeKeysTimers : public hknpCheckContactCacheTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_getData;  // 0x20
    hkMonitorStream::MultiTimerCommand m_getLeafShapes;  // 0x38
    hkMonitorStream::MultiTimerCommand m_createNewCache;  // 0x50
    hknpCvxCvxCollideTimers m_cvxCvxTimers;  // 0x68
    hkMonitorStream::MultiTimerCommand m_CvxVsPlane;  // 0xa0
    hkMonitorStream::MultiTimerCommand m_buildJac;  // 0xb8
    hkMonitorStream::MultiTimerCommand m_weldingModifier;  // 0xd0
    hkMonitorStream::MultiTimerCommand m_processModifiers;  // 0xe8
};

struct hknpQueryAabbTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_queryAabb;  // 0x0
    hkMonitorStream::MultiTimerCommand m_sort;  // 0x18
    hkPadSpu<unsigned int> m_numHits;  // 0x30
};

struct hknpCvxCompositeTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_CvxVsComposite;  // 0x0
    hknpQueryAabbTimers m_queryAabbTimers;  // 0x18
    hknpReuseContactCacheTimers m_reuseContactCacheTimers;  // 0x50
    hknpCheckContactCacheTimers m_checkCacheTimers;  // 0x70
    hknpCvxCompositeKeysTimers m_cvxCompositeKeysTimers;  // 0x90
};

struct hknpCompositeCompositeTimers {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_CompositeVsComposite;  // 0x0
    hkMonitorStream::MultiTimerCommand m_checkAndQueryAabb;  // 0x18
    hknpQueryAabbTimers m_queryAabbTimers;  // 0x30
    hknpCheckContactCacheTimers m_checkCacheTimers;  // 0x68
    hknpCvxCompositeKeysTimers m_cvxCompositeKeysTimers;  // 0x88
    hknpReuseContactCacheTimers m_reuseContactCacheTimers;  // 0x188
};

class hknpCollideTimers {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollideTimers(bool);
    hknpCollideTimers();
    ~hknpCollideTimers();
    void clear(bool);
    void exportTimers(hkMonitorStream *);
    hknpCvxCvxDetectorTimers m_cvxCvxTimers;  // 0x0
    hknpSdfDetectorTimers m_sdfTimers;  // 0xa8
    hknpCvxCompositeTimers m_cvxCompositeTimers;  // 0xd8
    hknpCompositeCompositeTimers m_compositeCompositeTimers;  // 0x268
    hkBool m_enabled;  // 0x410
};
