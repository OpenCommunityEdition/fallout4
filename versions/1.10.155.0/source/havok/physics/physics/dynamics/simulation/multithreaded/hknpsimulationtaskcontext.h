#pragma once

class hkMonitorStream;

struct hknpCollideTaskContext {
    hknpCollideTaskContext();
    ~hknpCollideTaskContext() {}
    const int m_threadIndex;
    hkMonitorStream &m_monitorStream;
};

struct hknpSolveTaskContext {
    hknpSolveTaskContext();
    ~hknpSolveTaskContext() {}
    const int m_threadIndex;
    hkMonitorStream &m_monitorStream;
};
