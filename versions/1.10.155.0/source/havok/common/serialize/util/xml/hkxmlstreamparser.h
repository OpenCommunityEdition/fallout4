#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/util/xml/hkxmllexanalyzer.h"

class hkBool;
class hkOstream;
class hkStreamReader;
class hkStringBuf;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkSubString;

class hkXmlStreamParser : public hkReferencedObject {
public:
    enum Token {
        TOKEN_QBLOCK,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT,
        TOKEN_WHITESPACE,
        TOKEN_ERROR,
        TOKEN_EOF,
    };
    struct SubString {
        int m_start;
        int m_end;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkXmlStreamParser);
    Token advance();
    hkXmlStreamParser(hkStreamReader *);
    hkSubString getBlockName() const;
    Token getToken() const { return m_token; }
    const hkArray<const char *, hkContainerHeapAllocator> &getKeys() const { return m_keys; }
    hkResult getValue(const char *, hkSubString &) const;
    hkResult getIntAttribute(const char *, int &) const;
    hkResult getRealAttribute(const char *, float &) const;
    hkBool hasAttribute(const char *) const;
    hkSubString getLexeme() const;
    void dumpParse(hkOstream &);
    static hkBool needsDecode(const hkSubString &);
    static hkResult decodeString(const hkSubString &, hkStringBuf &);
    static hkResult parseInt(const hkSubString &, __int64 &);
    static hkResult parseInt(const hkSubString &, int &, unsigned __int64 &);
    static hkResult parseReal(const hkSubString &, float &);
protected:
    void _pushLexeme();
    Token _parseBlock();
    Token _parseQBlock();
    void _extractAttributes();
    Token _advance();
    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;
    hkArray<const char *, hkContainerHeapAllocator> m_keys;
    hkArray<char, hkContainerHeapAllocator> m_keyStorage;
    hkXmlLexAnalyzer m_lex;
    hkArray<SubString, hkContainerHeapAllocator> m_lexemes;
    Token m_token;
};
