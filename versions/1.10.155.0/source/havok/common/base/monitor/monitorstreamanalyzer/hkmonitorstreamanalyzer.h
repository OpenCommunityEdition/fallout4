#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkOstream;
struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMonitorStreamColorTable;
struct hkMonitorStreamFrameInfo;
template <class T, class U, class V> class hkPointerMap;
template <class T> class hkArrayBase;

struct hkMonitorStreamStringMap {
    struct StringMap {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        StringMap(hkFinishLoadedObjectFlag);
        StringMap();
        static const hkInternalClassMember Members[0];
        unsigned __int64 m_id;  // 0x0
        hkStringPtr m_string;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMonitorStreamStringMap(hkFinishLoadedObjectFlag);
    hkMonitorStreamStringMap();
    static const hkInternalClassMember Members[0];
    hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator> m_map;  // 0x0
};

struct hkMonitorStreamFrameInfo {
    enum AbsoluteTimeCounter {
        ABSOLUTE_TIME_TIMER_0,
        ABSOLUTE_TIME_TIMER_1,
        ABSOLUTE_TIME_NOT_TIMED = -1,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMonitorStreamFrameInfo(hkFinishLoadedObjectFlag);
    hkMonitorStreamFrameInfo();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_heading;  // 0x0
    int m_indexOfTimer0;  // 0x8
    int m_indexOfTimer1;  // 0xc
    hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int> m_absoluteTimeCounter;  // 0x10
    float m_timerFactor0;  // 0x14
    float m_timerFactor1;  // 0x18
    int m_threadId;  // 0x1c
    int m_frameStreamStart;  // 0x20
    int m_frameStreamEnd;  // 0x24
};

struct hkMonitorStreamColorTable : public hkReferencedObject {
    struct ColorPair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        ColorPair(hkFinishLoadedObjectFlag);
        ColorPair(const char *, unsigned int);
        ColorPair();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_colorName;  // 0x0
        unsigned int m_color;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMonitorStreamColorTable(hkFinishLoadedObjectFlag);
    hkMonitorStreamColorTable();
    unsigned int findColor(const char *);
    void addColor(const char *, unsigned int);
    void setupDefaultColorTable();
    static const hkInternalClassMember Members[0];
    hkArray<hkMonitorStreamColorTable::ColorPair, hkContainerHeapAllocator> m_colorPairs;  // 0x10
    unsigned int m_defaultColor;  // 0x20
};

class hkMonitorStreamAnalyzer {
public:
    struct ThreadDrawInput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static int computePerThreadHeightToFit(int, int, int, int, int);
        int m_frameStart;  // 0x0
        int m_numFrames;  // 0x4
        int m_heightPerThread;  // 0x8
        int m_gapBetweenThreads;  // 0xc
        int m_gapBetweenFrames;  // 0x10
        int m_outputPixelWidth;  // 0x14
        float m_limitFrameTime;  // 0x18
        float m_limitStartTime;  // 0x1c
        hkBool m_warnAboutMissingTimers;  // 0x20
        hkMonitorStreamColorTable * m_colorTable;  // 0x28
    };
    struct CursorKeys {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkBool m_upPressed;  // 0x0
        hkBool m_downPressed;  // 0x1
        hkBool m_leftPressed;  // 0x2
        hkBool m_rightPressed;  // 0x3
    };
    struct CombinedThreadSummaryOptions {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        CombinedThreadSummaryOptions();
        int m_indentationToFirstTimerValue;  // 0x0
        int m_timerColumnWidth;  // 0x4
        int m_tabSpacingForTimerNames;  // 0x8
        int m_tabSpacingForTimerValues;  // 0xc
        bool m_displayPartialTree;  // 0x10
        hkMonitorStreamAnalyzer::Node * m_activeNode;  // 0x18
        char m_rightArrowChar;  // 0x20
        char m_downArrowChar;  // 0x21
        bool m_useTabsNotSpacesForColumns;  // 0x22
        bool m_showUnaccountedForTimes;  // 0x23
    };
    struct Node {
        enum NodeType {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE,
        };
        enum NodeFlags {
            FLAGS_REQUEST_SELF = 1,
            FLAGS_TIME_IS_NOT_ABSOLUTE,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Node(const hkMonitorStreamAnalyzer::Node &);
        Node();
        Node(hkMonitorStreamAnalyzer::Node *, const char *, hkMonitorStreamAnalyzer::Node::NodeType);
        void setTimers(const hkMonitorStreamFrameInfo &, const hkMonitorStream::MultiTimerCommand &);
        void setTimers(const hkMonitorStreamFrameInfo &, const hkMonitorStream::TimerCommand &, const hkMonitorStream::TimerCommand &);
        void createSelfTimer(const hkMonitorStreamFrameInfo &, hkMonitorStreamAnalyzer::Node *);
        float valuesSum() const;
        unsigned int countsSum() const;
        ~Node();
        float m_value[12];  // 0x0
        unsigned int m_count[12];  // 0x30
        hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator> m_children;  // 0x60
        double m_absoluteStartTime;  // 0x70
        hkMonitorStreamAnalyzer::Node * m_parent;  // 0x78
        const char * m_name;  // 0x80
        unsigned int m_userFlags;  // 0x88
        unsigned int m_totalCallCountForChildren;  // 0x8c
        hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short> m_type;  // 0x90
        hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags, unsigned short> m_flags;  // 0x92
    };
    struct SampleInfo {
        static void * operator new(unsigned __int64, void *);
        static void operator delete(void *, unsigned __int64);
        static void operator delete(void *, void *);
        float m_maxSampleTime;  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMonitorStreamAnalyzer(int, int, int);
    hkBool captureFrameDetails(const char *, const char *, hkMonitorStreamFrameInfo &);
    void resetNumThreads(int, int);
    void reset();
    char * getStreamBegin();
    void writeStatistics(hkOstream &, int);
    void writeRawStatistics(hkOstream &);
    void drawThreadsToTga(const hkMonitorStreamAnalyzer::ThreadDrawInput &, hkOstream &);
    static hkMonitorStreamAnalyzer::Node * makeStatisticsTreeForSingleFrame(const char *, const char *, const hkMonitorStreamFrameInfo &, const char *, bool);
    static void mergeTreesForCombinedThreadSummary(hkMonitorStreamAnalyzer::Node *, hkMonitorStreamAnalyzer::Node *, int, int, float);
    static hkMonitorStreamAnalyzer::Node * navigateMonitors(const hkMonitorStreamAnalyzer::CursorKeys &, hkMonitorStreamAnalyzer::Node *);
    static void showCombinedThreadSummaryForSingleFrame(hkMonitorStreamAnalyzer::Node *, int, int, hkOstream &, hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions &);
    static int findMaxTimerNameIndent(hkMonitorStreamAnalyzer::Node *, int, int, bool);
    static void traverseCompleteTreeToFindTotalCallCounts(hkMonitorStreamAnalyzer::Node *, unsigned int);
    static void showCombinedThreadSummaryRec(hkOstream &, hkMonitorStreamAnalyzer::Node *, int, int, int, const hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions &);
    hkMonitorStreamAnalyzer::Node * makeStatisticsTreeForMultipleFrames(int, hkBool);
    void checkAllThreadsCapturedSameNumFrames() const;
    static void writeStatisticsDetails(hkOstream &, hkArrayBase<hkMonitorStreamAnalyzer::Node *> &, int, int, int, const char *, bool);
    static void extractStringMap(const char *, const char *, hkPointerMap<const void *, const char *, hkContainerHeapAllocator> &);
    static void applyStringMap(const char *, const char *, const hkPointerMap<const void *, const char *, hkContainerHeapAllocator> &, hkBool);
    static void writeStatisticsDetailsToTexture(const hkArrayBase<hkMonitorStreamAnalyzer::Node *> &, const hkMonitorStreamAnalyzer::ThreadDrawInput &, hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> &, int *&, int &, hkMonitorStreamAnalyzer::SampleInfo *);
    static void writeStatisticsDetailsToTga(const hkArrayBase<hkMonitorStreamAnalyzer::Node *> &, const hkMonitorStreamAnalyzer::ThreadDrawInput &, hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> &, hkOstream &, hkMonitorStreamAnalyzer::SampleInfo *);
    static hkMonitorStreamAnalyzer::Node * reverseLookupNodeAtTgaSample(int, int, const hkArrayBase<hkMonitorStreamAnalyzer::Node *> &, const hkMonitorStreamAnalyzer::ThreadDrawInput &, hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> &);
    static void getTimerLimits(const hkArrayBase<hkMonitorStreamAnalyzer::Node *> &, const hkMonitorStreamAnalyzer::ThreadDrawInput &, hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> &, float &, hkArray<float, hkContainerHeapAllocator> &);
    static void gatherRawStreamTimerValues(const char *, const char *, const hkMonitorStreamFrameInfo &, const char **, int, float *);
    static float g_lastFrameTime;
protected:
    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;  // 0x0
    hkArray<char, hkContainerDebugAllocator> m_data;  // 0x10
    int m_numThreads;  // 0x20
    int m_numSpus;  // 0x24
public:
    const char * m_nodeIdForFrameOverview;  // 0x28
};
