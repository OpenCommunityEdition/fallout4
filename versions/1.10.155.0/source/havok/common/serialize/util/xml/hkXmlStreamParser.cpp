#include "havok/common/serialize/util/xml/hkxmlstreamparser.h"

hkXmlStreamParser::Token hkXmlStreamParser::advance() {
    hkXmlStreamParser::Token e_advance = _advance();
    m_token = e_advance;
    return e_advance;
}
