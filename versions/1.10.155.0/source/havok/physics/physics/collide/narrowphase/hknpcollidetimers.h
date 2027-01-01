#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMonitorStream;

struct hknpCvxCvxCollideTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCvxCvxCollideTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_CvxCvx;
    hkMonitorStream::MultiTimerCommand m_Gsk;
    hkPadSpu<unsigned int> m_rerunGskBecauseOfNormal;
    hkPadSpu<unsigned int> m_skippedSinceNoPredictedHit;
};

struct hknpCheckContactCacheTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCheckContactCacheTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_checkContactCache;
    hkPadSpu<unsigned int> m_maxRotationExceeded;
    hkPadSpu<unsigned int> m_maxPositionExceeded;
};

struct hknpReuseContactCacheTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpReuseContactCacheTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_reuseContactCache;
    hkPadSpu<unsigned int> m_compositeNumCachesReused;
};

struct hknpCvxCvxDetectorTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCvxCvxDetectorTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_CvxCvx;
    hknpCheckContactCacheTimers m_checkCacheTimers;
    hknpReuseContactCacheTimers m_reuseContactCache;
    hknpCvxCvxCollideTimers m_cvxCvxTimers;
    hkMonitorStream::MultiTimerCommand m_buildJac;
};

struct hknpSdfDetectorTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSdfDetectorTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_Sdf;
    hkMonitorStream::MultiTimerCommand m_buildJac;
};

struct hknpCvxCompositeKeysTimers : public hknpCheckContactCacheTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCvxCompositeKeysTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_getData;
    hkMonitorStream::MultiTimerCommand m_getLeafShapes;
    hkMonitorStream::MultiTimerCommand m_createNewCache;
    hknpCvxCvxCollideTimers m_cvxCvxTimers;
    hkMonitorStream::MultiTimerCommand m_CvxVsPlane;
    hkMonitorStream::MultiTimerCommand m_buildJac;
    hkMonitorStream::MultiTimerCommand m_weldingModifier;
    hkMonitorStream::MultiTimerCommand m_processModifiers;
};

struct hknpQueryAabbTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpQueryAabbTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_queryAabb;
    hkMonitorStream::MultiTimerCommand m_sort;
    hkPadSpu<unsigned int> m_numHits;
};

struct hknpCvxCompositeTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCvxCompositeTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_CvxVsComposite;
    hknpQueryAabbTimers m_queryAabbTimers;
    hknpReuseContactCacheTimers m_reuseContactCacheTimers;
    hknpCheckContactCacheTimers m_checkCacheTimers;
    hknpCvxCompositeKeysTimers m_cvxCompositeKeysTimers;
};

struct hknpCompositeCompositeTimers {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompositeCompositeTimers);
    void exportTimers(hkMonitorStream *);
    hkMonitorStream::MultiTimerCommand m_CompositeVsComposite;
    hkMonitorStream::MultiTimerCommand m_checkAndQueryAabb;
    hknpQueryAabbTimers m_queryAabbTimers;
    hknpCheckContactCacheTimers m_checkCacheTimers;
    hknpCvxCompositeKeysTimers m_cvxCompositeKeysTimers;
    hknpReuseContactCacheTimers m_reuseContactCacheTimers;
};

class __declspec(align(16)) hknpCollideTimers {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollideTimers);
    hknpCollideTimers(bool);
    hknpCollideTimers() {}
    ~hknpCollideTimers() {}
    void clear(bool);
    void exportTimers(hkMonitorStream *);
    hknpCvxCvxDetectorTimers m_cvxCvxTimers;
    hknpSdfDetectorTimers m_sdfTimers;
    hknpCvxCompositeTimers m_cvxCompositeTimers;
    hknpCompositeCompositeTimers m_compositeCompositeTimers;
    hkBool m_enabled;
};
