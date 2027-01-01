#pragma once
#include "havok/script/vm/virtualmachine/compiler/compilerreader.h"
#include "havok/script/vm/virtualmachine/compiler/hksbuffer.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class CompilerStateInterface; class CompilerToken; class HksCharacterBuffer; class InternString; }}

namespace hkbInternal {

namespace hks {

class CompilerTokens {
public:
    static const int c_firstTokenId;
};

class CompilerToken {
public:
    CompilerToken(int, unsigned __int64);
    CompilerToken(int, float);
    CompilerToken(int);
    CompilerToken(hkbInternal::lua_State *, int, const hkbInternal::hks::HksCharacterBuffer &);
    CompilerToken(char);
    CompilerToken();
    int getId() const;
    bool operator==(int) const;
    bool operator!=(int) const;
    hkbInternal::hks::InternString * getStr() const;
    float getNumber() const;
    unsigned __int64 getIntLiteral() const;
    int isBOM() const;
    int isValidBOM() const;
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
    static const unsigned __int64 m_tokensSize;
    static const hkbInternal::hks::TrivialHash::TokenData m_tokens[0];
    static const unsigned int m_hashSeed;
    static const int m_hashedTokens[0];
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
    unsigned int getLastLineNumber() const;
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
    static const unsigned __int64 c_maxKeywordLen;
    static const char * const c_tokenNames[0];
    static const unsigned __int64 c_numKeywordTokens;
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
