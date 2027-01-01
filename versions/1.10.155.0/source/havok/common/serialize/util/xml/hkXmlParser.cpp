#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/util/xml/hkxmlparser.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkXmlParser::hkXmlParser() {}

void hkXmlParser::putBack(hkXmlParser::Node *apNode) {
    m_pendingNodes.pushBack(apNode);
}
