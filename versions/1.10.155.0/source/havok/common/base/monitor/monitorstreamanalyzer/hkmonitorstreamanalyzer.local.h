#pragma once
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"

struct hkContainerDebugAllocator;
struct hkMonitorStreamAnalyzerPrintByTypeInfo;

union b4Uint32 {
    union {
        unsigned char b[4];  // 0x0
        unsigned int d;  // 0x0
    };
};

union b4Uint64 {
    union {
        unsigned char b[8];  // 0x0
        unsigned __int64 d;  // 0x0
    };
};

union b4Float {
    union {
        unsigned char b[4];  // 0x0
        float d;  // 0x0
    };
};

struct hkMonitorStreamAnalyzerPrintByTypeInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMonitorStreamAnalyzerPrintByTypeInfo();
    bool operator<(const hkMonitorStreamAnalyzerPrintByTypeInfo &) const;
    hkMonitorStreamAnalyzer::Node m_this;  // 0x0
    hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator> m_parents;  // 0x98
    hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator> m_children;  // 0xa8
};

struct TargaHeader2 {
    unsigned char IDLength;  // 0x0
    unsigned char ColormapType;  // 0x1
    unsigned char ImageType;  // 0x2
    unsigned char ColormapSpecification[5];  // 0x3
    unsigned short XOrigin;  // 0x8
    unsigned short YOrigin;  // 0xa
    unsigned short ImageWidth;  // 0xc
    unsigned short ImageHeight;  // 0xe
    unsigned char PixelDepth;  // 0x10
    unsigned char ImageDescriptor;  // 0x11
};

namespace `anonymous-namespace' {

struct hkMonitorStreamAnalyzer_TimerCollector {
    void init(const char *);
    hkMonitorStreamAnalyzer::Node m_node;  // 0x0
    int m_stringLength;  // 0x98
    const hkMonitorStream::TimerCommand * m_startCommand;  // 0xa0
    int m_depth;  // 0xa8
};

}  // namespace `anonymous-namespace'
