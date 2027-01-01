#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/util/xml/hkparserbuffer.h"
#include "havok/common/serialize/util/xml/hkxmllexanalyzer.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkXmlLexAnalyzer::hkXmlLexAnalyzer(hkStreamReader *apStreamReader) : m_buffer(apStreamReader), m_state(0) {}

hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexIdentifier() {
    for (;;) {
        char c = m_buffer.getChar();
        if (!(hkBool(hkBool((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) || hkBool(c >= '0' && c <= '9')) || c == '_' || c == ':'))
            return TOKEN_IDENTIFIER;
        m_buffer.nextChar();
    }
}

hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexWhiteSpace() {
    for (;;) {
        char c = m_buffer.getChar();
        if (!(c == ' ' || c == '\t' || c == '\n' || c == '\r'))
            return TOKEN_WHITESPACE;
        m_buffer.nextChar();
    }
}

hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_handleError(const char *apString) {
    return TOKEN_ERROR;
}

hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::advance() {
    m_buffer.lexemeCommit();
    if ((m_state & 1) != 0)
        return _matchInBrackets();
    return _matchOutsideBrackets();
}
