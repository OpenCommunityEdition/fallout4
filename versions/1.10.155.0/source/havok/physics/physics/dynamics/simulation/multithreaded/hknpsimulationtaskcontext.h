#pragma once

class hkMonitorStream;

struct hknpCollideTaskContext {
    hknpCollideTaskContext();
    ~hknpCollideTaskContext();
    const int m_threadIndex;  // 0x0
    hkMonitorStream & m_monitorStream;  // 0x8
};

struct hknpSolveTaskContext {
    hknpSolveTaskContext();
    ~hknpSolveTaskContext();
    const int m_threadIndex;  // 0x0
    hkMonitorStream & m_monitorStream;  // 0x8
};
