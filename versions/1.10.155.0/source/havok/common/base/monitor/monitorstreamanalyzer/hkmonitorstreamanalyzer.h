#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkOstream;
struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMonitorStreamColorTable;
struct hkMonitorStreamFrameInfo;
template <class KEY, class VAL, class Allocator> class hkPointerMap;
template <class T> class hkArrayBase;

struct hkMonitorStreamStringMap {
    struct StringMap {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(StringMap);
        static const hkClass &staticClass();
        StringMap(hkFinishLoadedObjectFlag);
        StringMap();
        static const hkInternalClassMember Members[];
        unsigned __int64 m_id;
        hkStringPtr m_string;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMonitorStreamStringMap);
    static const hkClass &staticClass();
    hkMonitorStreamStringMap(hkFinishLoadedObjectFlag);
    hkMonitorStreamStringMap();
    static const hkInternalClassMember Members[];
    hkArray<StringMap, hkContainerHeapAllocator> m_map;
};

struct hkMonitorStreamFrameInfo {
    enum AbsoluteTimeCounter {
        ABSOLUTE_TIME_TIMER_0,
        ABSOLUTE_TIME_TIMER_1,
        ABSOLUTE_TIME_NOT_TIMED = -1,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMonitorStreamFrameInfo);
    static const hkClass &staticClass();
    hkMonitorStreamFrameInfo(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_heading(aFinishLoadedObjectFlag) {}
    hkMonitorStreamFrameInfo();
    static const hkInternalClassMember Members[];
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, unsigned int> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

struct hkMonitorStreamColorTable : public hkReferencedObject {
    struct ColorPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ColorPair);
        static const hkClass &staticClass();
        ColorPair(hkFinishLoadedObjectFlag f) : m_colorName(f) {}
        ColorPair(const char *colorName, unsigned int color) : m_colorName(colorName), m_color(color) {}
        ColorPair();
        static const hkInternalClassMember Members[];
        hkStringPtr m_colorName;
        unsigned int m_color;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkMonitorStreamColorTable);
    static const hkClass &staticClass();
    hkMonitorStreamColorTable(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_colorPairs(f) {}
    hkMonitorStreamColorTable();
    unsigned int findColor(const char *);
    void addColor(const char *, unsigned int);
    void setupDefaultColorTable();
    static const hkInternalClassMember Members[];
    hkArray<ColorPair, hkContainerHeapAllocator> m_colorPairs;
    unsigned int m_defaultColor;
};

class hkMonitorStreamAnalyzer {
public:
    struct Node;
    struct ThreadDrawInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ThreadDrawInput);
        static int computePerThreadHeightToFit(int, int, int, int, int);
        int m_frameStart;
        int m_numFrames;
        int m_heightPerThread;
        int m_gapBetweenThreads;
        int m_gapBetweenFrames;
        int m_outputPixelWidth;
        float m_limitFrameTime;
        float m_limitStartTime;
        hkBool m_warnAboutMissingTimers;
        hkMonitorStreamColorTable *m_colorTable;
    };
    struct CursorKeys {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CursorKeys);
        hkBool m_upPressed;
        hkBool m_downPressed;
        hkBool m_leftPressed;
        hkBool m_rightPressed;
    };
    struct CombinedThreadSummaryOptions {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CombinedThreadSummaryOptions);
        CombinedThreadSummaryOptions() : m_indentationToFirstTimerValue(0), m_timerColumnWidth(16), m_tabSpacingForTimerNames(4), m_tabSpacingForTimerValues(2), m_displayPartialTree(false),
      m_activeNode(0), m_rightArrowChar('>'), m_downArrowChar('_'), m_useTabsNotSpacesForColumns(false), m_showUnaccountedForTimes(false) {

        }

        int m_indentationToFirstTimerValue;
        int m_timerColumnWidth;
        int m_tabSpacingForTimerNames;
        int m_tabSpacingForTimerValues;
        bool m_displayPartialTree;
        Node *m_activeNode;
        char m_rightArrowChar;
        char m_downArrowChar;
        bool m_useTabsNotSpacesForColumns;
        bool m_showUnaccountedForTimes;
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Node);
        Node(const Node &);
        Node() {}
        Node(Node *, const char *, Node::NodeType);
        void setTimers(const hkMonitorStreamFrameInfo &, const hkMonitorStream::MultiTimerCommand &);
        void setTimers(const hkMonitorStreamFrameInfo &, const hkMonitorStream::TimerCommand &, const hkMonitorStream::TimerCommand &);
        void createSelfTimer(const hkMonitorStreamFrameInfo &, Node *);
        float valuesSum() const {
            float sum = 0.0f;
            for (int i = 0; i < 12; ++i) {
                sum += m_value[i];
            }
            return sum;
        }

        unsigned int countsSum() const;
        ~Node();
        float m_value[12];
        unsigned int m_count[12];
        hkArray<Node *, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node *m_parent;
        const char *m_name;
        unsigned int m_userFlags;
        unsigned int m_totalCallCountForChildren;
        hkEnum<Node::NodeType, unsigned short> m_type;
        hkFlags<Node::NodeFlags, unsigned short> m_flags;
    };
    struct SampleInfo {
        HK_DECLARE_PLACEMENT_ALLOCATOR();
        float m_maxSampleTime;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMonitorStreamAnalyzer);
    hkMonitorStreamAnalyzer(int, int, int);
    hkBool captureFrameDetails(const char *, const char *, hkMonitorStreamFrameInfo &);
    void resetNumThreads(int, int);
    void reset();
    char *getStreamBegin();
    void writeStatistics(hkOstream &, int);
    void writeRawStatistics(hkOstream &);
    void drawThreadsToTga(const ThreadDrawInput &, hkOstream &);
    static Node *makeStatisticsTreeForSingleFrame(const char *, const char *, const hkMonitorStreamFrameInfo &, const char *, bool);
    static void mergeTreesForCombinedThreadSummary(Node *, Node *, int, int, float);
    static Node *navigateMonitors(const CursorKeys &, Node *);
    static void showCombinedThreadSummaryForSingleFrame(Node *, int, int, hkOstream &, CombinedThreadSummaryOptions &);
    static int findMaxTimerNameIndent(Node *, int, int, bool);
    static void traverseCompleteTreeToFindTotalCallCounts(Node *, unsigned int);
    static void showCombinedThreadSummaryRec(hkOstream &, Node *, int, int, int, const CombinedThreadSummaryOptions &);
    Node *makeStatisticsTreeForMultipleFrames(int, hkBool);
    void checkAllThreadsCapturedSameNumFrames() const;
    static void writeStatisticsDetails(hkOstream &, hkArrayBase<Node *> &, int, int, int, const char *, bool);
    static void extractStringMap(const char *, const char *, hkPointerMap<const void *, const char *, hkContainerHeapAllocator> &);
    static void applyStringMap(const char *, const char *, const hkPointerMap<const void *, const char *, hkContainerHeapAllocator> &, hkBool);
    static void writeStatisticsDetailsToTexture(const hkArrayBase<Node *> &, const ThreadDrawInput &, hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> &, int *&, int &, SampleInfo *);
    static void writeStatisticsDetailsToTga(const hkArrayBase<Node *> &, const ThreadDrawInput &, hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> &, hkOstream &, SampleInfo *);
    static Node *reverseLookupNodeAtTgaSample(int, int, const hkArrayBase<Node *> &, const ThreadDrawInput &, hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> &);
    static void getTimerLimits(const hkArrayBase<Node *> &, const ThreadDrawInput &, hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> &, float &, hkArray<float, hkContainerHeapAllocator> &);
    static void gatherRawStreamTimerValues(const char *, const char *, const hkMonitorStreamFrameInfo &, const char **, int, float *);
    static float g_lastFrameTime;
protected:
    hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_frameInfos;
    hkArray<char, hkContainerDebugAllocator> m_data;
    int m_numThreads;
    int m_numSpus;
public:
    const char *m_nodeIdForFrameOverview;
};
