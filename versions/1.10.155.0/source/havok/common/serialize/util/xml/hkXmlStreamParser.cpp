#include "havok/common/serialize/util/xml/hkxmllexanalyzer.h"
#include "havok/common/serialize/util/xml/hkxmlstreamparser.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkXmlStreamParser::hkXmlStreamParser(hkStreamReader *reader) : m_lex(reader), m_token(TOKEN_ERROR) {
}

hkXmlStreamParser::Token hkXmlStreamParser::_parseBlock() {
    hkXmlLexAnalyzer::Token tok = m_lex.advance();
    if (tok == hkXmlLexAnalyzer::TOKEN_SLASH) {
        if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_IDENTIFIER)
            return TOKEN_ERROR;
        _pushLexeme();
        return static_cast<Token>(m_lex.advance() == hkXmlLexAnalyzer::TOKEN_END_BLOCK ? 3 : 6);
    }
    if (tok != hkXmlLexAnalyzer::TOKEN_IDENTIFIER)
        return TOKEN_ERROR;
    _pushLexeme();
    tok = m_lex.advance();
    for (;;) {
        if (tok == hkXmlLexAnalyzer::TOKEN_END_BLOCK) {
            _extractAttributes();
            return TOKEN_BLOCK_START;
        }
        if (tok != hkXmlLexAnalyzer::TOKEN_IDENTIFIER) {
            if (tok != hkXmlLexAnalyzer::TOKEN_SLASH)
                return TOKEN_ERROR;
            hkXmlLexAnalyzer::Token t = m_lex.advance();
            _extractAttributes();
            return static_cast<Token>(t == hkXmlLexAnalyzer::TOKEN_END_BLOCK ? 2 : 6);
        }
        _pushLexeme();
        if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_EQUALS || m_lex.advance() != hkXmlLexAnalyzer::TOKEN_QUOTED_STRING)
            return TOKEN_ERROR;
        _pushLexeme();
        tok = m_lex.advance();
    }
}

hkXmlStreamParser::Token hkXmlStreamParser::_parseQBlock() {
    if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_IDENTIFIER)
        return TOKEN_ERROR;
    _pushLexeme();
    for (;;) {
        switch (m_lex.advance()) {
        case hkXmlLexAnalyzer::TOKEN_END_QBLOCK:
            _extractAttributes();
            return TOKEN_QBLOCK;
        case hkXmlLexAnalyzer::TOKEN_IDENTIFIER:
            break;
        default:
            return TOKEN_ERROR;
        }
        _pushLexeme();
        if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_EQUALS)
            return TOKEN_ERROR;
        if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_QUOTED_STRING)
            return TOKEN_ERROR;
        _pushLexeme();
    }
}

hkXmlStreamParser::Token hkXmlStreamParser::advance() {
    hkXmlStreamParser::Token e_advance = _advance();
    m_token = e_advance;
    return e_advance;
}

hkSubString hkXmlStreamParser::getLexeme() const {
    return m_lex.getLexeme();
}
