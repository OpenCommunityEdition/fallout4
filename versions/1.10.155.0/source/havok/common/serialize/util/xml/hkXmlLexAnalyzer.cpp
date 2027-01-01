#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/util/xml/hkxmllexanalyzer.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkXmlLexAnalyzer::hkXmlLexAnalyzer(hkStreamReader *apStreamReader) : m_buffer(apStreamReader), m_state(0) {}

hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_handleError(const char *apString) {
    return TOKEN_ERROR;
}

hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::advance() {
    m_buffer.lexemeCommit();
    if ((m_state & 1) != 0)
        return _matchInBrackets();
    return _matchOutsideBrackets();
}
