#include "havok/common/base/object/hksingleton.h"

namespace hkString { int strCmp(const char *, const char *); }

hkSingletonInitNode *hkSingletonInitNode::findByName(const char *apString) {
    hkSingletonInitNode *pSingletonInitNode = this;
    do {
        if (pSingletonInitNode->m_name && hkString::strCmp(apString, pSingletonInitNode->m_name) == 0)
            return pSingletonInitNode;
        pSingletonInitNode = pSingletonInitNode->m_next;
    } while (pSingletonInitNode);
    return 0;
}
