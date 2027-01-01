#include "havok/common/serialize/util/xml/hkxmlstreamparser.h"

hkXmlStreamParser::Token hkXmlStreamParser::advance() {
    hkXmlStreamParser::Token e_advance = _advance();
    m_token = e_advance;
    return e_advance;
}

hkSubString hkXmlStreamParser::getLexeme() const {
    return m_lex.getLexeme();
}
