#pragma once
#include <intrin.h>
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/hkmonitorstream.h"

inline void hkMonitorStream::TimerCommand::setTime() {
    m_time0 = static_cast<unsigned int>(__rdtsc());
}

class hkTimeFunctionHelper {
public:
    hkTimeFunctionHelper(hkMonitorStream *ptr) : m_streamPtr(ptr) {}
    hkTimeFunctionHelper() : m_streamPtr(hkMonitorStream::getInstancePtr()) {}

    ~hkTimeFunctionHelper() {
        hkMonitorStream &stream = *m_streamPtr;
        if (stream.memoryAvailable()) {
            hkMonitorStream::TimerCommand *command = reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
            command->m_commandAndMonitor = "Et";
            command->setTime();
            stream.setEnd(reinterpret_cast<char *>(command + 1));
        }
    }

    hkMonitorStream *m_streamPtr;
};

class hkTimeListFunctionHelper {
public:
    hkTimeListFunctionHelper(hkMonitorStream *ptr) : m_streamPtr(ptr) {}
    hkTimeListFunctionHelper() : m_streamPtr(hkMonitorStream::getInstancePtr()) {}

    ~hkTimeListFunctionHelper() {
        hkMonitorStream &stream = *m_streamPtr;
        if (stream.memoryAvailable()) {
            hkMonitorStream::TimerCommand *command = reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
            command->m_commandAndMonitor = "lt";
            command->setTime();
            stream.setEnd(reinterpret_cast<char *>(command + 1));
        }
    }

    hkMonitorStream *m_streamPtr;
};

inline void hkAppendScopeToMultiTimer(hkMonitorStream::MultiTimerCommand *__restrict timer, const hkMonitorStream::TimerCommand *scopeTime) {
    timer->m_timerCommand += *scopeTime;
    timer->m_callCount++;
}

class hkMultiTimerScopeHelper {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMultiTimerScopeHelper);
    
    hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand *__restrict timer) : m_timer(timer) {
        if (m_timer->m_timerCommand.m_time1 == 0) {
            m_scopeTime.setTime();
        }
    }

    ~hkMultiTimerScopeHelper() {
        hkMonitorStream::MultiTimerCommand *timer = m_timer;
        if (timer->m_timerCommand.m_time1 == 0) {
            hkMonitorStream::TimerCommand now;
            now.setTime();
            timer->m_timerCommand.m_time0 += hkMonitorStream::TimerCommand::subtract(now.m_time0, m_scopeTime.m_time0);
            timer->m_callCount++;
        }
    }

    hkMonitorStream::MultiTimerCommand *m_timer;
    hkMonitorStream::TimerCommand m_scopeTime;
};
