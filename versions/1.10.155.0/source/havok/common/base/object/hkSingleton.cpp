#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"

namespace hkString { int strCmp(const char *, const char *); }

void hkSingletonInitNode::depopulate(hkSingletonInitNode *dstNodes, const hkSingletonInitNode *srcNodes) {
    hkStringMap<const hkSingletonInitNode *, hkContainerHeapAllocator> srcMap;
    for (const hkSingletonInitNode *src = srcNodes; src; src = src->m_next)
        srcMap.insert(src->m_name, src);
    for (hkSingletonInitNode *dst = dstNodes; dst; dst = dst->m_next) {
        if (srcMap.getWithDefault(dst->m_name, 0)) {
            if (*dst->m_value)
                static_cast<hkReferencedObject *>(*dst->m_value)->removeReference();
            *dst->m_value = 0;
        }
    }
}

hkSingletonInitNode *hkSingletonInitNode::findByName(const char *apString) {
    hkSingletonInitNode *pSingletonInitNode = this;
    do {
        if (pSingletonInitNode->m_name && hkString::strCmp(apString, pSingletonInitNode->m_name) == 0)
            return pSingletonInitNode;
        pSingletonInitNode = pSingletonInitNode->m_next;
    } while (pSingletonInitNode);
    return 0;
}
