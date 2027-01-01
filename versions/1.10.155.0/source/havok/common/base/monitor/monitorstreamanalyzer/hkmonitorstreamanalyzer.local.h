#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"

struct hkContainerDebugAllocator;
struct hkMonitorStreamAnalyzerPrintByTypeInfo;

union b4Uint32 {
    union {
        unsigned char b[4];
        unsigned int d;
    };
};

union b4Uint64 {
    union {
        unsigned char b[8];
        unsigned __int64 d;
    };
};

union b4Float {
    union {
        unsigned char b[4];
        float d;
    };
};

struct hkMonitorStreamAnalyzerPrintByTypeInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMonitorStreamAnalyzerPrintByTypeInfo);
    hkMonitorStreamAnalyzerPrintByTypeInfo();
    bool operator<(const hkMonitorStreamAnalyzerPrintByTypeInfo &) const;
    hkMonitorStreamAnalyzer::Node m_this;
    hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator> m_parents;
    hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator> m_children;
};

struct TargaHeader2 {
    unsigned char IDLength;
    unsigned char ColormapType;
    unsigned char ImageType;
    unsigned char ColormapSpecification[5];
    unsigned short XOrigin;
    unsigned short YOrigin;
    unsigned short ImageWidth;
    unsigned short ImageHeight;
    unsigned char PixelDepth;
    unsigned char ImageDescriptor;
};

namespace  {

struct hkMonitorStreamAnalyzer_TimerCollector {
    void init(const char *);
    hkMonitorStreamAnalyzer::Node m_node;
    int m_stringLength;
    const hkMonitorStream::TimerCommand *m_startCommand;
    int m_depth;
};

}  // namespace
