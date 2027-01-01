#pragma once
#include "havok/script/vm/virtualmachine/compiler/compilerreader.h"
#include "havok/script/vm/virtualmachine/compiler/hksbuffer.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class CompilerStateInterface; class CompilerToken; class HksCharacterBuffer; class InternString; }}

namespace hkbInternal {

namespace hks {

class CompilerTokens {
public:
    static const int c_firstTokenId = 0x400000;  // the characters are tokens too

    enum {
        TK_AND = c_firstTokenId + 1,
        TK_BREAK,
        TK_DO,
        TK_ELSE,
        TK_ELSEIF,
        TK_END,
        TK_FALSE,
        TK_FOR,
        TK_FUNCTION,
        TK_IF,
        TK_IN,
        TK_LOCAL,
        TK_NIL,
        TK_NOT,
        TK_OR,
        TK_REPEAT,
        TK_RETURN,
        TK_THEN,
        TK_TRUE,
        TK_UNTIL,
        TK_WHILE,
        TK_HSTRUCTURE,
        TK_HMAKE,
        TK_INVALID,
        TK_CONCAT,
        TK_DOTS,
        TK_EQ,
        TK_GE,
        TK_LE,
        TK_NE,
        TK_NUMBER,
        TK_64BIT_LITERAL,
        TK_60BIT_LITERAL,
        TK_NAME,
        TK_STRING,
        TK_EOS,
        TK_BOM_INVALID,
        TK_BOM_UTF8,
        TK_BOM_UTF16LE,
        TK_BOM_UTF16BE,
        TK_BOM_UTF32LE,
        TK_BOM_UTF32BE,
    };
};

class CompilerToken {
public:
    CompilerToken() : m_id(CompilerTokens::c_firstTokenId + 0x24) {}
    CompilerToken(char character) : m_id(character) {}

    CompilerToken(hkbInternal::lua_State * state, int id, const hkbInternal::hks::HksCharacterBuffer & buffer) : m_id(id) {
        m_string = intern_stringPinned(state, buffer.getBuffer(), buffer.getDataLen());
    }

    CompilerToken(int id) : m_id(id) {}
    CompilerToken(int id, float number) : m_id(id), m_number(number) {}
    CompilerToken(int id, unsigned __int64 literal) : m_id(id), m_literalInt(literal) {}
    int getId() const { return m_id; }
    bool operator==(int id) const { return m_id == id; }
    bool operator!=(int id) const { return m_id != id; }
    hkbInternal::hks::InternString * getStr() const { return m_string; }
    float getNumber() const { return m_number; }
    unsigned __int64 getIntLiteral() const { return m_literalInt; }
    int isBOM() const { return static_cast<unsigned int>(m_id - CompilerTokens::TK_BOM_INVALID) <= CompilerTokens::TK_BOM_UTF32BE - CompilerTokens::TK_BOM_INVALID; }
    int isValidBOM() const { return static_cast<unsigned int>(m_id - CompilerTokens::TK_BOM_UTF8) <= CompilerTokens::TK_BOM_UTF32BE - CompilerTokens::TK_BOM_UTF8; }
    void toString(char *, const unsigned __int64) const;
protected:
    int m_id;  // 0x0
    union {
        float m_number;  // 0x8
        hkbInternal::hks::InternString * m_string;  // 0x8
        unsigned __int64 m_literalInt;  // 0x8
    };
};

class TrivialHash {
public:
    struct TokenData {
        int m_id;  // 0x0
        char m_str[11];  // 0x4
        unsigned char m_size;  // 0xf
    };
    static int getToken(const char *, const unsigned __int64);
    static unsigned int hashString(const char *, const unsigned __int64);
    static int tokenHashmapInit(unsigned int);
    static const unsigned __int64 m_tokensSize = 23;
    static const hkbInternal::hks::TrivialHash::TokenData m_tokens[];
    static const unsigned int m_hashSeed = 0x3be7d3e7;
    static const int m_hashedTokens[];
};

class CompilerLexer : public hkbInternal::hks::CompilerTokens {
public:
    enum TextModes {
        ASCII,
        UTF8,
    };
    CompilerLexer(hkbInternal::lua_State *, hkbInternal::hks::CompilerReader, const char *, hkbInternal::hks::CompilerStateInterface *);
    void readToken();
    const hkbInternal::hks::CompilerToken & getCurrentToken() const;
    const char * getSourceName() const;
    unsigned int getLineNumber() const;
    unsigned int getLastLineNumber() const { return m_lastLineNumber; }
    const hkbInternal::hks::HksCharacterBuffer & getCurrentTokBuffer() const;
    void signalError(const char *);
    const hkbInternal::hks::CompilerToken & peekNextToken();
    void readFirstToken();
    void setTextMode(hkbInternal::hks::CompilerLexer::TextModes);
protected:
    hkbInternal::hks::CompilerToken getToken();
    char advanceAndSave();
    int skipStringSeparator(const char);
    void skipNewline(const char);
    hkbInternal::hks::CompilerToken readTwoCharToken(const char, const char, const int);
    void readLongString(const int, const int);
    void readString(const char);
    hkbInternal::hks::CompilerToken readNumeral(const char);
    static int isNewline(const char);
    int bufferLiteralType();
    hkbInternal::hks::CompilerToken readBOM();
public:
    static const unsigned __int64 c_maxKeywordLen = 10;
    static const char * const c_tokenNames[];
    static const unsigned __int64 c_numKeywordTokens = 23;
protected:
    hkbInternal::lua_State * const m_state;  // 0x0
    hkbInternal::hks::HksCharacterBuffer m_currentBuffer;  // 0x8
    hkbInternal::hks::CompilerReader m_reader;  // 0x28
    unsigned int m_lineNumber;  // 0x58
    unsigned int m_lastLineNumber;  // 0x5c
    hkbInternal::hks::CompilerToken m_curToken;  // 0x60
    hkbInternal::hks::CompilerToken m_nextToken;  // 0x70
    const char * const m_sourceName;  // 0x80
    hkbInternal::hks::CompilerStateInterface * const m_compilerState;  // 0x88
    char m_localeDecPoint;  // 0x90
    hkbInternal::hks::CompilerLexer::TextModes m_textMode;  // 0x94
};

}  // namespace hks

}  // namespace hkbInternal
