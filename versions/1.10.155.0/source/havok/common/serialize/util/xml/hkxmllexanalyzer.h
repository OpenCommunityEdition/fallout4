#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/util/xml/hkparserbuffer.h"

class hkBool;
class hkStreamReader;
struct hkSubString;

class hkXmlLexAnalyzer : public hkReferencedObject {
public:
    enum Token {
        TOKEN_START_BLOCK,
        TOKEN_START_QBLOCK,
        TOKEN_TEXT,
        TOKEN_WHITESPACE,
        TOKEN_COMMENT,
        TOKEN_EOF,
        TOKEN_END_BLOCK,
        TOKEN_END_QBLOCK,
        TOKEN_IDENTIFIER,
        TOKEN_EQUALS,
        TOKEN_QUOTED_STRING,
        TOKEN_SLASH,
        TOKEN_ERROR,
        TOKEN_COUNT_OF,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkXmlLexAnalyzer);
    hkXmlLexAnalyzer(hkStreamReader *);
    Token advance();
    hkSubString getLexeme(int start, int end) const { return m_buffer.getLexeme(start, end); }
    hkSubString getLexeme() const { return hkSubString(m_buffer.getLexemeStart(), m_buffer.getLexemeEnd()); }
    int getLexemeStartIndex() const { return m_buffer.getLexemeStartIndex(); }
    int getLexemeEndIndex() const { return m_buffer.getLexemeEndIndex(); }
    void bufferCommit() { m_buffer.bufferCommit(); }
    static hkBool isLetter(char c) { return hkBool((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')); }
    static hkBool isDigit(char acValue) { return hkBool(static_cast<unsigned char>(acValue - 48) <= 9); }
    static hkBool isHexDigit(char c) { return hkBool((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')); }
    static hkBool isAlphaNumeric(char);
    static hkBool isWhiteSpace(char c) { return hkBool(c == ' ' || c == '\t' || c == '\n' || c == '\r'); }
protected:
    Token _lexComment();
    Token _matchInBrackets();
    Token _lexText();
    Token _matchOutsideBrackets();
    Token _lexQuotedString();
    Token _handleError(const char *);
    Token _lexIdentifier();
    Token _lexWhiteSpace();
public:
    static const char *const tokenNames[0];
protected:
    hkParserBuffer m_buffer;
    int m_state;
};
