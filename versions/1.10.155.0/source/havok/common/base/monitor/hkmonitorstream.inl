#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/hkmonitorstream.h"

class hkMonitorStream;

class hkTimeFunctionHelper {
public:
    hkTimeFunctionHelper();
    hkTimeFunctionHelper(hkMonitorStream *ptr);
    ~hkTimeFunctionHelper();
    hkMonitorStream *m_streamPtr;
};

class hkTimeListFunctionHelper {
public:
    hkTimeListFunctionHelper();
    hkTimeListFunctionHelper(hkMonitorStream *);
    ~hkTimeListFunctionHelper();
    hkMonitorStream *m_streamPtr;
};

class hkMultiTimerScopeHelper {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMultiTimerScopeHelper);
    hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand *);
    ~hkMultiTimerScopeHelper();
    hkMonitorStream::MultiTimerCommand *m_timer;
    hkMonitorStream::TimerCommand m_scopeTime;
};
