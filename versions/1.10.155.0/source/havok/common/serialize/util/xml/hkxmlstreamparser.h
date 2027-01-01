#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/util/xml/hkxmllexanalyzer.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
        int m_start;  // 0x0
        int m_end;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkXmlStreamParser::Token advance();
    hkXmlStreamParser(hkStreamReader *);
    hkSubString getBlockName() const;
    hkXmlStreamParser::Token getToken() const;
    const hkArray<const char *, hkContainerHeapAllocator> & getKeys() const;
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
    hkXmlStreamParser::Token _parseBlock();
    hkXmlStreamParser::Token _parseQBlock();
    void _extractAttributes();
    hkXmlStreamParser::Token _advance();
    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;  // 0x10
    hkArray<const char *, hkContainerHeapAllocator> m_keys;  // 0x28
    hkArray<char, hkContainerHeapAllocator> m_keyStorage;  // 0x38
    hkXmlLexAnalyzer m_lex;  // 0x48
    hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator> m_lexemes;  // 0xa0
    hkXmlStreamParser::Token m_token;  // 0xb0
};
