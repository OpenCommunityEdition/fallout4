#pragma once
#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"

class hkBool;
class hkStringBuf;
class hkTrackerTypeTreeCache;

class hkTrackerTypeTreeParser {
public:
    enum TokenType {
        TOKEN_REFERENCE,
        TOKEN_POINTER,
        TOKEN_IDENTIFIER,
        TOKEN_CLASS,
        TOKEN_ENUM,
        TOKEN_BUILT_IN,
        TOKEN_UNSIGNED,
        TOKEN_SIGNED,
        TOKEN_LT,
        TOKEN_GT,
        TOKEN_COMMA,
        TOKEN_TERMINATOR,
        TOKEN_OPEN_SQUARE,
        TOKEN_CLOSE_SQUARE,
        TOKEN_INT_VALUE,
    };
    struct Token {
        hkTrackerTypeTreeParser::TokenType m_token;  // 0x0
        hkTrackerTypeTreeNode::Type m_builtInType;  // 0x4
        hkSubString m_string;  // 0x8
    };
    struct TokenRange {
        const hkTrackerTypeTreeParser::Token * m_start;  // 0x0
        const hkTrackerTypeTreeParser::Token * m_end;  // 0x8
    };
    struct TokenContainer {
        TokenContainer();
        void addToken(hkTrackerTypeTreeParser::TokenType, const hkSubString &, hkTrackerTypeTreeNode::Type);
        int m_numTokens;  // 0x0
        hkTrackerTypeTreeParser::Token m_tokens[64];  // 0x8
    };
    typedef hkTrackerTypeTreeNode Node;
    static const hkTrackerTypeTreeNode * parseType(const hkSubString &, hkTrackerTypeTreeCache &);
    static const hkTrackerTypeTreeNode * parseType(const char *, hkTrackerTypeTreeCache &);
    static const hkTrackerTypeTreeNode * parseNewType(const hkSubString &, hkTrackerTypeTreeCache &);
protected:
    static hkBool _parseTokens(const hkSubString &, hkTrackerTypeTreeParser::TokenContainer &);
    static hkBool _isLetter(char);
    static hkBool _isDigit(char);
    static hkTrackerTypeTreeNode::Type _calcBuiltInType(const hkSubString &);
    static const hkTrackerTypeTreeNode * _parseType(hkTrackerTypeTreeParser::TokenRange &, hkTrackerTypeTreeCache &);
    static const hkTrackerTypeTreeNode * _parseTerminalType(hkTrackerTypeTreeParser::TokenRange &, hkTrackerTypeTreeCache &, const hkStringBuf &);
};
