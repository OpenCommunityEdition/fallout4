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
    hkSubString getLexeme(int, int) const;
    hkSubString getLexeme() const;
    int getLexemeStartIndex() const { return m_buffer.getLexemeStartIndex(); }
    int getLexemeEndIndex() const;
    void bufferCommit() { m_buffer.bufferCommit(); }
    static hkBool isLetter(char);
    static hkBool isDigit(char acValue) { return hkBool(static_cast<unsigned char>(acValue - 48) <= 9); }
    static hkBool isHexDigit(char);
    static hkBool isAlphaNumeric(char);
    static hkBool isWhiteSpace(char);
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
