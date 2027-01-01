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
        TokenType m_token;
        hkTrackerTypeTreeNode::Type m_builtInType;
        hkSubString m_string;
    };
    struct TokenRange {
        const Token *m_start;
        const Token *m_end;
    };
    struct TokenContainer {
        TokenContainer() : m_numTokens(0) {}
        void addToken(TokenType token, const hkSubString &string, hkTrackerTypeTreeNode::Type builtInType) {
            Token &t = m_tokens[m_numTokens++];
            t.m_token = token;
            t.m_string = string;
            t.m_builtInType = builtInType;
        }

        int m_numTokens;
        Token m_tokens[64];
    };
    typedef hkTrackerTypeTreeNode Node;
    static const hkTrackerTypeTreeNode *parseType(const hkSubString &, hkTrackerTypeTreeCache &);
    static const hkTrackerTypeTreeNode *parseType(const char *, hkTrackerTypeTreeCache &);
    static const hkTrackerTypeTreeNode *parseNewType(const hkSubString &, hkTrackerTypeTreeCache &);
protected:
    static hkBool _parseTokens(const hkSubString &, TokenContainer &);
    static hkBool _isLetter(char);
    static hkBool _isDigit(char acValue) { return hkBool(static_cast<unsigned char>(acValue - 48) <= 9); }
    static hkTrackerTypeTreeNode::Type _calcBuiltInType(const hkSubString &);
    static const hkTrackerTypeTreeNode *_parseType(TokenRange &, hkTrackerTypeTreeCache &);
    static const hkTrackerTypeTreeNode *_parseTerminalType(TokenRange &, hkTrackerTypeTreeCache &, const hkStringBuf &);
};
