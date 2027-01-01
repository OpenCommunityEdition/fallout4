#pragma once
#include "havok/source/common/base/monitor/hkmonitorstream.h"

class hkMonitorStream;

class hkTimeFunctionHelper {
public:
    hkTimeFunctionHelper();
    hkTimeFunctionHelper(hkMonitorStream * ptr);
    ~hkTimeFunctionHelper();
    hkMonitorStream * m_streamPtr;  // 0x0
};

class hkTimeListFunctionHelper {
public:
    hkTimeListFunctionHelper();
    hkTimeListFunctionHelper(hkMonitorStream *);
    ~hkTimeListFunctionHelper();
    hkMonitorStream * m_streamPtr;  // 0x0
};

class hkMultiTimerScopeHelper {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand *);
    ~hkMultiTimerScopeHelper();
    hkMonitorStream::MultiTimerCommand * m_timer;  // 0x0
    hkMonitorStream::TimerCommand m_scopeTime;  // 0x8
};
