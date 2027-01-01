#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkXmlLexAnalyzer(hkStreamReader *);
    hkXmlLexAnalyzer::Token advance();
    hkSubString getLexeme(int, int) const;
    hkSubString getLexeme() const;
    int getLexemeStartIndex() const;
    int getLexemeEndIndex() const;
    void bufferCommit();
    static hkBool isLetter(char);
    static hkBool isDigit(char);
    static hkBool isHexDigit(char);
    static hkBool isAlphaNumeric(char);
    static hkBool isWhiteSpace(char);
protected:
    hkXmlLexAnalyzer::Token _lexComment();
    hkXmlLexAnalyzer::Token _matchInBrackets();
    hkXmlLexAnalyzer::Token _lexText();
    hkXmlLexAnalyzer::Token _matchOutsideBrackets();
    hkXmlLexAnalyzer::Token _lexQuotedString();
    hkXmlLexAnalyzer::Token _handleError(const char *);
    hkXmlLexAnalyzer::Token _lexIdentifier();
    hkXmlLexAnalyzer::Token _lexWhiteSpace();
public:
    static const char * const tokenNames[0];
protected:
    hkParserBuffer m_buffer;  // 0x10
    int m_state;  // 0x50
};
