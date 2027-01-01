#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreecache.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"

const hkTrackerTypeTreeNode *hkTrackerTypeTreeCache::getNamedNode(const char *apArg2) const {
    return m_namedTypeMap.getWithDefault(apArg2, 0);
}

void hkTrackerTypeTreeCache::clear() {
    m_nodeFreeList.freeAllMemory();
    m_textMap.clear();
    m_expressionTypeMap.clear();
    m_namedTypeMap.clear();
}
