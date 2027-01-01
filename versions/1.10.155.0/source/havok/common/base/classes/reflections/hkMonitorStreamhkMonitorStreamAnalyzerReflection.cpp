#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkMonitorStreamStringMapClass;
extern const hkClass hkMonitorStreamStringMapStringMapClass;
extern const hkClass hkMonitorStreamFrameInfoClass;
extern const hkClass hkMonitorStreamColorTableClass;
extern const hkClass hkMonitorStreamColorTableColorPairClass;
extern const hkTypeInfo hkMonitorStreamColorTableColorPairTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkMonitorStreamColorTableTypeInfo;
extern const hkClassEnum *hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
extern const hkTypeInfo hkMonitorStreamFrameInfoTypeInfo;
extern const hkTypeInfo hkMonitorStreamStringMapStringMapTypeInfo;
extern const hkTypeInfo hkMonitorStreamStringMapTypeInfo;

static const hkInternalClassMember hkMonitorStreamColorTable_ColorPairClass_Members[] = {
    {"colorName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamColorTable::ColorPair, m_colorName), 0},
    {"color", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamColorTable::ColorPair, m_color), 0},
};

const hkClass hkMonitorStreamColorTableColorPairClass(
    "hkMonitorStreamColorTableColorPair",
    0,
    sizeof(hkMonitorStreamColorTable::ColorPair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMonitorStreamColorTable_ColorPairClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkMonitorStreamColorTable::ColorPair::staticClass() {
    return hkMonitorStreamColorTableColorPairClass;
}

static void finishLoadedObjecthkMonitorStreamColorTableColorPair(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMonitorStreamColorTable::ColorPair(f);
}

static void cleanupLoadedObjecthkMonitorStreamColorTableColorPair(void *p) {
    static_cast<hkMonitorStreamColorTable::ColorPair *>(p)->~ColorPair();
}

const hkTypeInfo hkMonitorStreamColorTableColorPairTypeInfo(
    "hkMonitorStreamColorTableColorPair",
    "!hkMonitorStreamColorTable::ColorPair",
    finishLoadedObjecthkMonitorStreamColorTableColorPair,
    cleanupLoadedObjecthkMonitorStreamColorTableColorPair,
    0,
    sizeof(hkMonitorStreamColorTable::ColorPair));

static const hkInternalClassMember hkMonitorStreamColorTableClass_Members[] = {
    {"colorPairs", &hkMonitorStreamColorTableColorPairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMonitorStreamColorTable, m_colorPairs), 0},
    {"defaultColor", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamColorTable, m_defaultColor), 0},
};

const hkClass hkMonitorStreamColorTableClass(
    "hkMonitorStreamColorTable",
    &hkReferencedObjectClass,
    sizeof(hkMonitorStreamColorTable),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMonitorStreamColorTableClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkMonitorStreamColorTable::staticClass() {
    return hkMonitorStreamColorTableClass;
}

static void finishLoadedObjecthkMonitorStreamColorTable(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMonitorStreamColorTable(f);
}

static void cleanupLoadedObjecthkMonitorStreamColorTable(void *p) {
    static_cast<hkMonitorStreamColorTable *>(p)->~hkMonitorStreamColorTable();
}

static const void *getVtablehkMonitorStreamColorTable() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMonitorStreamColorTable)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMonitorStreamColorTable(f);
    return u.pointer;
}

const hkTypeInfo hkMonitorStreamColorTableTypeInfo(
    "hkMonitorStreamColorTable",
    "!hkMonitorStreamColorTable",
    finishLoadedObjecthkMonitorStreamColorTable,
    cleanupLoadedObjecthkMonitorStreamColorTable,
    getVtablehkMonitorStreamColorTable(),
    sizeof(hkMonitorStreamColorTable));

static const hkInternalClassEnumItem hkMonitorStreamFrameInfoAbsoluteTimeCounterEnumItems[] = {
    {0, "ABSOLUTE_TIME_TIMER_0"},
    {1, "ABSOLUTE_TIME_TIMER_1"},
    {-1, "ABSOLUTE_TIME_NOT_TIMED"},
};

static const hkInternalClassEnum hkMonitorStreamFrameInfoEnums[] = {
    {"AbsoluteTimeCounter", hkMonitorStreamFrameInfoAbsoluteTimeCounterEnumItems, 3, 0, 0},
};

const hkClassEnum *hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum = reinterpret_cast<const hkClassEnum *>(&hkMonitorStreamFrameInfoEnums[0]);

static const hkInternalClassMember hkMonitorStreamFrameInfoClass_Members[] = {
    {"heading", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_heading), 0},
    {"indexOfTimer0", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_indexOfTimer0), 0},
    {"indexOfTimer1", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_indexOfTimer1), 0},
    {"absoluteTimeCounter", 0, hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_absoluteTimeCounter), 0},
    {"timerFactor0", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_timerFactor0), 0},
    {"timerFactor1", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_timerFactor1), 0},
    {"threadId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_threadId), 0},
    {"frameStreamStart", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_frameStreamStart), 0},
    {"frameStreamEnd", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamFrameInfo, m_frameStreamEnd), 0},
};

const hkClass hkMonitorStreamFrameInfoClass(
    "hkMonitorStreamFrameInfo",
    0,
    sizeof(hkMonitorStreamFrameInfo),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkMonitorStreamFrameInfoEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkMonitorStreamFrameInfoClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hkMonitorStreamFrameInfo::staticClass() {
    return hkMonitorStreamFrameInfoClass;
}

static void finishLoadedObjecthkMonitorStreamFrameInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMonitorStreamFrameInfo(f);
}

static void cleanupLoadedObjecthkMonitorStreamFrameInfo(void *p) {
    static_cast<hkMonitorStreamFrameInfo *>(p)->~hkMonitorStreamFrameInfo();
}

const hkTypeInfo hkMonitorStreamFrameInfoTypeInfo(
    "hkMonitorStreamFrameInfo",
    "!hkMonitorStreamFrameInfo",
    finishLoadedObjecthkMonitorStreamFrameInfo,
    cleanupLoadedObjecthkMonitorStreamFrameInfo,
    0,
    sizeof(hkMonitorStreamFrameInfo));

static const hkInternalClassMember hkMonitorStreamStringMap_StringMapClass_Members[] = {
    {"id", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_8, HK_OFFSET_OF(hkMonitorStreamStringMap::StringMap, m_id), 0},
    {"string", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMonitorStreamStringMap::StringMap, m_string), 0},
};

const hkClass hkMonitorStreamStringMapStringMapClass(
    "hkMonitorStreamStringMapStringMap",
    0,
    sizeof(hkMonitorStreamStringMap::StringMap),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMonitorStreamStringMap_StringMapClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkMonitorStreamStringMap::StringMap::staticClass() {
    return hkMonitorStreamStringMapStringMapClass;
}

static void finishLoadedObjecthkMonitorStreamStringMapStringMap(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMonitorStreamStringMap::StringMap(f);
}

static void cleanupLoadedObjecthkMonitorStreamStringMapStringMap(void *p) {
    static_cast<hkMonitorStreamStringMap::StringMap *>(p)->~StringMap();
}

const hkTypeInfo hkMonitorStreamStringMapStringMapTypeInfo(
    "hkMonitorStreamStringMapStringMap",
    "!hkMonitorStreamStringMap::StringMap",
    finishLoadedObjecthkMonitorStreamStringMapStringMap,
    cleanupLoadedObjecthkMonitorStreamStringMapStringMap,
    0,
    sizeof(hkMonitorStreamStringMap::StringMap));

static const hkInternalClassMember hkMonitorStreamStringMapClass_Members[] = {
    {"map", &hkMonitorStreamStringMapStringMapClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMonitorStreamStringMap, m_map), 0},
};

const hkClass hkMonitorStreamStringMapClass(
    "hkMonitorStreamStringMap",
    0,
    sizeof(hkMonitorStreamStringMap),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMonitorStreamStringMapClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkMonitorStreamStringMap::staticClass() {
    return hkMonitorStreamStringMapClass;
}

static void finishLoadedObjecthkMonitorStreamStringMap(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMonitorStreamStringMap(f);
}

static void cleanupLoadedObjecthkMonitorStreamStringMap(void *p) {
    static_cast<hkMonitorStreamStringMap *>(p)->~hkMonitorStreamStringMap();
}

const hkTypeInfo hkMonitorStreamStringMapTypeInfo(
    "hkMonitorStreamStringMap",
    "!hkMonitorStreamStringMap",
    finishLoadedObjecthkMonitorStreamStringMap,
    cleanupLoadedObjecthkMonitorStreamStringMap,
    0,
    sizeof(hkMonitorStreamStringMap));
