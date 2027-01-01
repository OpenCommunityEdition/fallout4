#pragma once
#include <deque>
#include <exception>
#include <iosfwd>
#include <ostream>
#include <stack>
#include <vector>
#include <xmemory0>
#include <xstring>
#include "external/externalenums.h"
#include "sdk/jsoncpp/include/json/json.h"

namespace Json { class OurFeatures; class OurReader; class Value; }

namespace Json {

class OurFeatures {
public:
    static Json::OurFeatures all();
    OurFeatures();
    bool allowComments_;  // 0x0
    bool strictRoot_;  // 0x1
    bool allowDroppedNullPlaceholders_;  // 0x2
    bool allowNumericKeys_;  // 0x3
    bool allowSingleQuotes_;  // 0x4
    bool failIfExtra_;  // 0x5
    bool rejectDupKeys_;  // 0x6
    int stackLimit_;  // 0x8
};

class OurReader {
public:
    enum TokenType {
        tokenEndOfStream,
        tokenObjectBegin,
        tokenObjectEnd,
        tokenArrayBegin,
        tokenArrayEnd,
        tokenString,
        tokenNumber,
        tokenTrue,
        tokenFalse,
        tokenNull,
        tokenArraySeparator,
        tokenMemberSeparator,
        tokenComment,
        tokenError,
    };
    struct StructuredError {
        unsigned __int64 offset_start;  // 0x0
        unsigned __int64 offset_limit;  // 0x8
        std::basic_string<char, std::char_traits<char>, std::allocator<char> > message;  // 0x10
    };
    class Token {
    public:
        Json::OurReader::TokenType type_;  // 0x0
        const char * start_;  // 0x8
        const char * end_;  // 0x10
    };
    class ErrorInfo {
    public:
        Json::OurReader::Token token_;  // 0x0
        std::basic_string<char, std::char_traits<char>, std::allocator<char> > message_;  // 0x18
        const char * extra_;  // 0x38
    };
    typedef char Char;
    typedef const char * Location;
    typedef std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> > Errors;
    typedef std::stack<Json::Value *, std::deque<Json::Value *, std::allocator<Json::Value *> > > Nodes;
private:
    OurReader(const Json::OurReader &);
public:
    OurReader(const Json::OurFeatures &);
    bool parse(const char *, const char *, Json::Value &, bool);
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > getFormattedErrorMessages() const;
    std::vector<Json::OurReader::StructuredError, std::allocator<Json::OurReader::StructuredError> > getStructuredErrors() const;
    bool pushError(const Json::Value &, const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const Json::Value &);
    bool pushError(const Json::Value &, const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    bool good() const;
private:
    void operator=(const Json::OurReader &);
    bool readToken(Json::OurReader::Token &);
    void skipSpaces();
    bool match(const char *, int);
    bool readComment();
    bool readCStyleComment();
    bool readCppStyleComment();
    bool readString();
    bool readStringSingleQuote();
    void readNumber();
    bool readValue();
    bool readObject(Json::OurReader::Token &);
    bool readArray(Json::OurReader::Token &);
    bool decodeNumber(Json::OurReader::Token &, Json::Value &);
    bool decodeNumber(Json::OurReader::Token &);
    bool decodeString(Json::OurReader::Token &, std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    bool decodeString(Json::OurReader::Token &);
    bool decodeDouble(Json::OurReader::Token &, Json::Value &);
    bool decodeDouble(Json::OurReader::Token &);
    bool decodeUnicodeCodePoint(Json::OurReader::Token &, const char *&, const char *, unsigned int &);
    bool decodeUnicodeEscapeSequence(Json::OurReader::Token &, const char *&, const char *, unsigned int &);
    bool addError(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, Json::OurReader::Token &, const char *);
    bool recoverFromError(Json::OurReader::TokenType);
    bool addErrorAndRecover(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, Json::OurReader::Token &, Json::OurReader::TokenType);
    void skipUntilSpace();
    Json::Value & currentValue();
    char getNextChar();
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > getLocationLineAndColumn(const char *) const;
    void getLocationLineAndColumn(const char *, int &, int &) const;
    void addComment(const char *, const char *, Json::CommentPlacement);
    void skipCommentTokens(Json::OurReader::Token &);
    std::stack<Json::Value *, std::deque<Json::Value *, std::allocator<Json::Value *> > > nodes_;  // 0x0
    std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> > errors_;  // 0x28
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > document_;  // 0x50
    const char * begin_;  // 0x70
    const char * end_;  // 0x78
    const char * current_;  // 0x80
    const char * lastValueEnd_;  // 0x88
    Json::Value * lastValue_;  // 0x90
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > commentsBefore_;  // 0x98
    int stackDepth_;  // 0xb8
    const Json::OurFeatures features_;  // 0xbc
    bool collectComments_;  // 0xc8
};

class OurCharReader : public Json::CharReader {
public:
    OurCharReader(bool, const Json::OurFeatures &);
    virtual bool parse(const char *, const char *, Json::Value *, std::basic_string<char, std::char_traits<char>, std::allocator<char> > *);
private:
    const bool collectComments_;  // 0x8
    Json::OurReader reader_;  // 0x10
};

class Exception : public std::exception {
public:
    Exception(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    virtual ~Exception();
    virtual const char * what() const;
protected:
    const std::basic_string<char, std::char_traits<char>, std::allocator<char> > msg_;  // 0x18
};

class RuntimeError : public Json::Exception {
public:
    RuntimeError(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
};

class LogicError : public Json::Exception {
public:
    LogicError(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
};

struct BuiltStyledStreamWriter : public Json::StreamWriter {
    typedef std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > ChildValues;
    BuiltStyledStreamWriter(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, Json::CommentStyle::Enum, const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    virtual int write(const Json::Value &, std::basic_ostream<char, std::char_traits<char> > *);
private:
    void writeValue(const Json::Value &);
    void writeArrayValue(const Json::Value &);
    bool isMultineArray(const Json::Value &);
    void pushValue(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    void writeIndent();
    void writeWithIndent(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    void indent();
    void unindent();
    void writeCommentBeforeValue(const Json::Value &);
    void writeCommentAfterValueOnSameLine(const Json::Value &);
    static bool hasCommentForValue(const Json::Value &);
    std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > childValues_;  // 0x10
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > indentString_;  // 0x28
    int rightMargin_;  // 0x48
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > indentation_;  // 0x50
    Json::CommentStyle::Enum cs_;  // 0x70
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > colonSymbol_;  // 0x78
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > nullSymbol_;  // 0x98
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > endingLineFeedSymbol_;  // 0xb8
    bool addChildValues_ : 1;  // 0xd8
    bool indented_ : 1;  // 0xd8
};

}  // namespace Json
