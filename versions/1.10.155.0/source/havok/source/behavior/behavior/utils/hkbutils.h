#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/hkclassmember.h"

class hkClass;
class hkQuaternionf;
class hkStringPtr;
class hkVector4f;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEventQueue;
class hkbNode;
class hkbSymbolIdMap;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkbNodeInfo;
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkArray;

class hkbUtils {
public:
    struct NodeBehaviorPair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(NodeBehaviorPair);
        hkbNode * m_nodeTemplate;  // 0x0
        hkbBehaviorGraph * m_behavior;  // 0x8
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbUtils);
    static int computeAllNodeValidities(hkbCharacter *, hkArray<hkbNode *, hkContainerHeapAllocator> &, hkArray<hkbNode *, hkContainerHeapAllocator> &, hkArray<hkStringPtr, hkContainerHeapAllocator> &);
    static void collectNodesLeafFirst(hkbNode *, const hkbBehaviorGraph *, int, hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator> &);
    static void collectActiveNodes(const hkbContext &, hkArray<hkbNodeInfo *, hkContainerHeapAllocator> &);
    static void collectNodesByClass(const hkClass &, hkbNode *, const hkbBehaviorGraph *, int, hkArray<hkbNode *, hkContainerTempAllocator> &);
    static void alignLocalAxis(const hkQuaternionf &, const hkQuaternionf &, const hkVector4f &, const hkVector4f &, hkQuaternionf &, float, float);
    static void * findMemberByPath(void *, const char *, hkClassMember::Type &, const hkClass *&, const hkClassMember *&, hkArray<char, hkContainerHeapAllocator> *&);
    static int convertInternalIdToInternalId(const hkbSymbolIdMap *, const hkbSymbolIdMap *, const int);
    static void removeDuplicateEvents(hkbEventQueue &);
    static void applyIdMap(const hkbSymbolIdMap *, const hkPointerMap<int, bool, hkContainerHeapAllocator> &, hkPointerMap<int, bool, hkContainerHeapAllocator> &, bool);
    static void copyMapToArray(const hkPointerMap<int, bool, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &);
    static float calcTimeDeltaAdjustedGain(float, float, float);
private:
    static void * findMemberByPathForVector4(void *, const char *, hkClassMember::Type &);
    static void * findMemberByPathForQuaternion(void *, const char *, hkClassMember::Type &);
    static void collectNodesLeafFirstInternal(hkbNode *, const hkbBehaviorGraph *, int, hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator> &, hkPointerMap<const hkbNode *, int, hkContainerHeapAllocator> &);
    static void collectActiveNodesInternal(const hkbContext &, hkbNode *, hkArray<hkbNodeInfo *, hkContainerHeapAllocator> &);
};
