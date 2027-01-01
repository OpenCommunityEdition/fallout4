#pragma once
#include <deque>
#include <iosfwd>
#include <istream>
#include <map>
#include <ostream>
#include <stack>
#include <utility>
#include <vector>
#include <xmemory0>
#include <xstddef>
#include <xstring>
#include <xtree>
#include <xutility>

namespace Json { class CharReader; class Features; class PathArgument; class StaticString; class StreamWriter; class Value; class ValueConstIterator; class ValueIterator; class ValueIteratorBase; }

namespace Json {

class Features {
public:
    static Json::Features all();
    static Json::Features strictMode();
    Features();
    bool allowComments_;  // 0x0
    bool strictRoot_;  // 0x1
    bool allowDroppedNullPlaceholders_;  // 0x2
    bool allowNumericKeys_;  // 0x3
};

enum ValueType {
    nullValue,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue,
};

enum CommentPlacement {
    commentBefore,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement,
};

class StaticString {
public:
    explicit StaticString(const char *czstring) : c_str_(czstring) {}
    operator const char *() const;
    const char * c_str() const { return c_str_; }
private:
    const char * c_str_;  // 0x0
};

class Value {
public:
    class CZString {
    public:
        enum DuplicationPolicy {
            noDuplication,
            duplicate,
            duplicateOnCopy,
        };
        struct StringStorage {
            Json::Value::CZString::DuplicationPolicy policy_ : 2;  // 0x0
            unsigned int length_ : 30;  // 0x0
        };
        CZString(const Json::Value::CZString &);
        CZString(const char *, unsigned int, Json::Value::CZString::DuplicationPolicy);
        CZString(unsigned int);
        ~CZString();
        Json::Value::CZString & operator=(Json::Value::CZString);
        bool operator<(const Json::Value::CZString &) const;
        bool operator==(const Json::Value::CZString &) const;
        unsigned int index() const;
        const char * data() const;
        unsigned int length() const;
        bool isStaticString() const;
    private:
        void swap(Json::Value::CZString &);
        const char * cstr_;  // 0x0
        union {
            unsigned int index_;  // 0x8
            Json::Value::CZString::StringStorage storage_;  // 0x8
        };
    };
    struct CommentInfo {
        CommentInfo();
        ~CommentInfo();
        void setComment(const char *, unsigned __int64);
        char * comment_;  // 0x0
    };
    union ValueHolder {
        union {
            __int64 int_;  // 0x0
            unsigned __int64 uint_;  // 0x0
            double real_;  // 0x0
            bool bool_;  // 0x0
            char * string_;  // 0x0
            std::map<Json::Value::CZString, Json::Value, std::less<Json::Value::CZString>, std::allocator<std::pair<const Json::Value::CZString, Json::Value> > > * map_;  // 0x0
        };
    };
    typedef std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > Members;
    typedef Json::ValueIterator iterator;
    typedef Json::ValueConstIterator const_iterator;
    typedef unsigned int UInt;
    typedef int Int;
    typedef unsigned __int64 UInt64;
    typedef __int64 Int64;
    typedef __int64 LargestInt;
    typedef unsigned __int64 LargestUInt;
    typedef unsigned int ArrayIndex;
    typedef std::map<Json::Value::CZString, Json::Value, std::less<Json::Value::CZString>, std::allocator<std::pair<const Json::Value::CZString, Json::Value> > > ObjectValues;
    Value(const Json::Value &);
    Value(bool);
    Value(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    Value(const Json::StaticString &);
    Value(const char *, const char *);
    Value(const char *);
    Value(double);
    Value(unsigned __int64);
    Value(__int64);
    Value(unsigned int);
    Value(int);
    Value(Json::ValueType type = nullValue);
    ~Value();
    Json::Value & operator=(Json::Value);
    void swap(Json::Value &);
    void swapPayload(Json::Value &);
    Json::ValueType type() const;
    bool operator<(const Json::Value &) const;
    bool operator<=(const Json::Value &) const;
    bool operator>=(const Json::Value &) const;
    bool operator>(const Json::Value &) const;
    bool operator==(const Json::Value &) const;
    bool operator!=(const Json::Value &) const;
    int compare(const Json::Value &) const;
    const char * asCString() const;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > asString() const;
    bool getString(const char **, const char **) const;
    int asInt() const;
    unsigned int asUInt() const;
    __int64 asInt64() const;
    unsigned __int64 asUInt64() const;
    __int64 asLargestInt() const;
    unsigned __int64 asLargestUInt() const;
    float asFloat() const;
    double asDouble() const;
    bool asBool() const;
    bool isNull() const;
    bool isBool() const;
    bool isInt() const;
    bool isInt64() const;
    bool isUInt() const;
    bool isUInt64() const;
    bool isIntegral() const;
    bool isDouble() const;
    bool isNumeric() const;
    bool isString() const;
    bool isArray() const;
    bool isObject() const;
    bool isConvertibleTo(Json::ValueType) const;
    unsigned int size() const;
    bool empty() const;
    bool operator!() const;
    void clear();
    void resize(unsigned int);
    Json::Value & operator[](const Json::StaticString &);
    const Json::Value & operator[](const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &) const;
    Json::Value & operator[](const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    const Json::Value & operator[](const char *) const;
    Json::Value & operator[](const char *);
    const Json::Value & operator[](int) const;
    const Json::Value & operator[](unsigned int) const;
    Json::Value & operator[](int);
    Json::Value & operator[](unsigned int);
    Json::Value get(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const Json::Value &) const;
    Json::Value get(const char *, const char *, const Json::Value &) const;
    Json::Value get(const char *, const Json::Value &) const;
    Json::Value get(unsigned int, const Json::Value &) const;
    bool isValidIndex(unsigned int) const;
    Json::Value & append(const Json::Value &);
    const Json::Value * find(const char *, const char *) const;
    const Json::Value * demand(const char *, const char *);
    bool removeMember(const char *, const char *, Json::Value *);
    bool removeMember(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, Json::Value *);
    bool removeMember(const char *, Json::Value *);
    Json::Value removeMember(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    Json::Value removeMember(const char *);
    bool removeIndex(unsigned int, Json::Value *);
    bool isMember(const char *, const char *) const;
    bool isMember(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &) const;
    bool isMember(const char *) const;
    std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > getMemberNames() const;
    void setComment(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, Json::CommentPlacement);
    void setComment(const char *, unsigned __int64, Json::CommentPlacement);
    void setComment(const char *, Json::CommentPlacement);
    bool hasComment(Json::CommentPlacement) const;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > getComment(Json::CommentPlacement) const;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > toStyledString() const;
    Json::ValueIterator begin();
    Json::ValueConstIterator begin() const;
    Json::ValueIterator end();
    Json::ValueConstIterator end() const;
    void setOffsetStart(unsigned __int64);
    void setOffsetLimit(unsigned __int64);
    unsigned __int64 getOffsetStart() const;
    unsigned __int64 getOffsetLimit() const;
private:
    void initBasic(Json::ValueType, bool);
    Json::Value & resolveReference(const char *, const char *);
    Json::Value & resolveReference(const char *);
public:
    static const Json::Value & null;
    static const Json::Value & nullRef;
    static const __int64 minLargestInt;
    static const __int64 maxLargestInt;
    static const unsigned __int64 maxLargestUInt;
    static const int minInt;
    static const int maxInt;
    static const unsigned int maxUInt;
    static const __int64 minInt64;
    static const __int64 maxInt64;
    static const unsigned __int64 maxUInt64;
private:
    Json::Value::ValueHolder value_;  // 0x0
    Json::ValueType type_ : 8;  // 0x8
    unsigned int allocated_ : 1;  // 0x8
    Json::Value::CommentInfo * comments_;  // 0x10
    unsigned __int64 start_;  // 0x18
    unsigned __int64 limit_;  // 0x20
};

class PathArgument {
public:
    enum Kind {
        kindNone,
        kindIndex,
        kindKey,
    };
    PathArgument(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    PathArgument(const char *);
    PathArgument(unsigned int);
    PathArgument();
private:
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > key_;  // 0x0
    unsigned int index_;  // 0x20
    Json::PathArgument::Kind kind_;  // 0x24
};

class Path {
public:
    typedef std::vector<const Json::PathArgument *, std::allocator<const Json::PathArgument *> > InArgs;
    typedef std::vector<Json::PathArgument, std::allocator<Json::PathArgument> > Args;
    Path(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const Json::PathArgument &, const Json::PathArgument &, const Json::PathArgument &, const Json::PathArgument &, const Json::PathArgument &);
    Json::Value resolve(const Json::Value &, const Json::Value &) const;
    const Json::Value & resolve(const Json::Value &) const;
    Json::Value & make(Json::Value &) const;
private:
    void makePath(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const std::vector<const Json::PathArgument *, std::allocator<const Json::PathArgument *> > &);
    void addPathInArg(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const std::vector<const Json::PathArgument *, std::allocator<const Json::PathArgument *> > &, std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<const Json::PathArgument *> > > &, Json::PathArgument::Kind);
    void invalidPath(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, int);
    std::vector<Json::PathArgument, std::allocator<Json::PathArgument> > args_;  // 0x0
};

class ValueIteratorBase {
public:
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef unsigned int size_t;
    typedef int difference_type;
    typedef Json::ValueIteratorBase SelfType;
    ValueIteratorBase(const std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > > &);
    ValueIteratorBase();
    bool operator==(const Json::ValueIteratorBase &) const;
    bool operator!=(const Json::ValueIteratorBase & other) const { return !isEqual(other); }
    int operator-(const Json::ValueIteratorBase &) const;
    Json::Value key() const;
    unsigned int index() const;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > name() const;
    const char * memberName(const char **) const;
    const char * memberName() const;
protected:
    Json::Value & deref() const;
    void increment();
    void decrement();
    int computeDistance(const Json::ValueIteratorBase &) const;
    bool isEqual(const Json::ValueIteratorBase &) const;
    void copy(const Json::ValueIteratorBase &);
private:
    std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > > current_;  // 0x0
    bool isNull_;  // 0x8
};

class ValueConstIterator : public Json::ValueIteratorBase {
public:
    typedef const Json::Value value_type;
    typedef const Json::Value & reference;
    typedef const Json::Value * pointer;
    typedef Json::ValueConstIterator SelfType;
private:
    ValueConstIterator(const std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > > &);
public:
    ValueConstIterator();
    Json::ValueConstIterator & operator++();
    Json::ValueConstIterator operator++(int);
    Json::ValueConstIterator & operator--();
    Json::ValueConstIterator operator--(int);
    const Json::Value & operator*() const;
    const Json::Value * operator->() const;
};

class ValueIterator : public Json::ValueIteratorBase {
public:
    typedef Json::Value value_type;
    typedef unsigned int size_t;
    typedef int difference_type;
    typedef Json::Value & reference;
    typedef Json::Value * pointer;
    typedef Json::ValueIterator SelfType;
private:
    ValueIterator(const std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > > &);
public:
    ValueIterator(const Json::ValueIterator &);
    ValueIterator(const Json::ValueConstIterator &);
    ValueIterator();
    Json::ValueIterator & operator=(const Json::ValueIterator &);
    Json::ValueIterator & operator++() {
        increment();
        return *this;
    }
    Json::ValueIterator operator++(int);
    Json::ValueIterator & operator--();
    Json::ValueIterator operator--(int);
    Json::Value & operator*() const { return deref(); }
    Json::Value * operator->() const;
};

class Reader {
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
        Json::Reader::TokenType type_;  // 0x0
        const char * start_;  // 0x8
        const char * end_;  // 0x10
    };
    class ErrorInfo {
    public:
        Json::Reader::Token token_;  // 0x0
        std::basic_string<char, std::char_traits<char>, std::allocator<char> > message_;  // 0x18
        const char * extra_;  // 0x38
    };
    typedef char Char;
    typedef const char * Location;
    typedef std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> > Errors;
    typedef std::stack<Json::Value *, std::deque<Json::Value *, std::allocator<Json::Value *> > > Nodes;
    Reader(const Json::Features &);
    Reader();
    bool parse(std::basic_istream<char, std::char_traits<char> > &, Json::Value &, bool);
    bool parse(const char *, const char *, Json::Value &, bool);
    bool parse(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, Json::Value &, bool);
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > getFormatedErrorMessages() const;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > getFormattedErrorMessages() const;
    std::vector<Json::Reader::StructuredError, std::allocator<Json::Reader::StructuredError> > getStructuredErrors() const;
    bool pushError(const Json::Value &, const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, const Json::Value &);
    bool pushError(const Json::Value &, const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    bool good() const;
private:
    bool readToken(Json::Reader::Token &);
    void skipSpaces();
    bool match(const char *, int);
    bool readComment();
    bool readCStyleComment();
    bool readCppStyleComment();
    bool readString();
    void readNumber();
    bool readValue();
    bool readObject(Json::Reader::Token &);
    bool readArray(Json::Reader::Token &);
    bool decodeNumber(Json::Reader::Token &, Json::Value &);
    bool decodeNumber(Json::Reader::Token &);
    bool decodeString(Json::Reader::Token &, std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    bool decodeString(Json::Reader::Token &);
    bool decodeDouble(Json::Reader::Token &, Json::Value &);
    bool decodeDouble(Json::Reader::Token &);
    bool decodeUnicodeCodePoint(Json::Reader::Token &, const char *&, const char *, unsigned int &);
    bool decodeUnicodeEscapeSequence(Json::Reader::Token &, const char *&, const char *, unsigned int &);
    bool addError(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, Json::Reader::Token &, const char *);
    bool recoverFromError(Json::Reader::TokenType);
    bool addErrorAndRecover(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &, Json::Reader::Token &, Json::Reader::TokenType);
    void skipUntilSpace();
    Json::Value & currentValue();
    char getNextChar();
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > getLocationLineAndColumn(const char *) const;
    void getLocationLineAndColumn(const char *, int &, int &) const;
    void addComment(const char *, const char *, Json::CommentPlacement);
    void skipCommentTokens(Json::Reader::Token &);
    std::stack<Json::Value *, std::deque<Json::Value *, std::allocator<Json::Value *> > > nodes_;  // 0x0
    std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> > errors_;  // 0x28
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > document_;  // 0x50
    const char * begin_;  // 0x70
    const char * end_;  // 0x78
    const char * current_;  // 0x80
    const char * lastValueEnd_;  // 0x88
    Json::Value * lastValue_;  // 0x90
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > commentsBefore_;  // 0x98
    Json::Features features_;  // 0xb8
    bool collectComments_;  // 0xbc
};

class CharReader {
public:
    class Factory {
    public:
        virtual ~Factory();
        virtual Json::CharReader * newCharReader() const = 0;
    };
    virtual ~CharReader() {}
    virtual bool parse(const char *, const char *, Json::Value *, std::basic_string<char, std::char_traits<char>, std::allocator<char> > *) = 0;
};

class CharReaderBuilder : public Json::CharReader::Factory {
public:
    CharReaderBuilder();
    virtual ~CharReaderBuilder();
    virtual Json::CharReader * newCharReader() const;
    bool validate(Json::Value *) const;
    Json::Value & operator[](std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    static void setDefaults(Json::Value *);
    static void strictMode(Json::Value *);
    Json::Value settings_;  // 0x8
};

class StreamWriter {
public:
    class Factory {
    public:
        virtual ~Factory();
        virtual Json::StreamWriter * newStreamWriter() const = 0;
    };
    virtual ~StreamWriter();
    virtual int write(const Json::Value &, std::basic_ostream<char, std::char_traits<char> > *) = 0;
    StreamWriter();
protected:
    std::basic_ostream<char, std::char_traits<char> > * sout_;  // 0x8
};

class StreamWriterBuilder : public Json::StreamWriter::Factory {
public:
    StreamWriterBuilder();
    virtual ~StreamWriterBuilder();
    virtual Json::StreamWriter * newStreamWriter() const;
    bool validate(Json::Value *) const;
    Json::Value & operator[](std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    static void setDefaults(Json::Value *);
    Json::Value settings_;  // 0x8
};

class Writer {
public:
    virtual ~Writer();
    virtual std::basic_string<char, std::char_traits<char>, std::allocator<char> > write(const Json::Value &) = 0;
};

class FastWriter : public Json::Writer {
public:
    FastWriter();
    virtual ~FastWriter() {}
    void enableYAMLCompatibility();
    void dropNullPlaceholders();
    void omitEndingLineFeed();
    virtual std::basic_string<char, std::char_traits<char>, std::allocator<char> > write(const Json::Value &);
private:
    void writeValue(const Json::Value &);
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > document_;  // 0x8
    bool yamlCompatiblityEnabled_;  // 0x28
    bool dropNullPlaceholders_;  // 0x29
    bool omitEndingLineFeed_;  // 0x2a
};

class StyledWriter : public Json::Writer {
public:
    typedef std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > ChildValues;
    StyledWriter();
    virtual ~StyledWriter();
    virtual std::basic_string<char, std::char_traits<char>, std::allocator<char> > write(const Json::Value &);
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
    bool hasCommentForValue(const Json::Value &);
    static std::basic_string<char, std::char_traits<char>, std::allocator<char> > normalizeEOL(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > childValues_;  // 0x8
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > document_;  // 0x20
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > indentString_;  // 0x40
    int rightMargin_;  // 0x60
    int indentSize_;  // 0x64
    bool addChildValues_;  // 0x68
};

class StyledStreamWriter {
public:
    typedef std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > ChildValues;
    StyledStreamWriter(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    ~StyledStreamWriter();
    void write(std::basic_ostream<char, std::char_traits<char> > &, const Json::Value &);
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
    bool hasCommentForValue(const Json::Value &);
    static std::basic_string<char, std::char_traits<char>, std::allocator<char> > normalizeEOL(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &);
    std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > childValues_;  // 0x0
    std::basic_ostream<char, std::char_traits<char> > * document_;  // 0x18
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > indentString_;  // 0x20
    int rightMargin_;  // 0x40
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > indentation_;  // 0x48
    bool addChildValues_ : 1;  // 0x68
    bool indented_ : 1;  // 0x68
};

}  // namespace Json
