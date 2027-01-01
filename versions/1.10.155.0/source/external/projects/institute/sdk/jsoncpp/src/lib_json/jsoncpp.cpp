#include <ctype.h>
#include <deque>
#include <float.h>
#include <iosfwd>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <utility>
#include <windows.h>
#include <xmemory0>
#include <xstring>
#include "external/projects/institute/sdk/jsoncpp/src/lib_json/jsoncpp.local.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilereader.local.h"
#include "sdk/jsoncpp/include/json/json.h"

namespace Json {

Features::Features() : allowComments_(true), strictRoot_(false), allowDroppedNullPlaceholders_(false), allowNumericKeys_(false) {}

}  // namespace Json

Json::Reader::Reader() : begin_(0), end_(0), current_(0), lastValueEnd_(0), lastValue_(0), collectComments_(false) {
}

void Json::Reader::readNumber() {
    const char *current = current_;
    const char *end;
    char i;
    for (i = '0'; i >= '0'; i = *current++) {
        if (i > '9')
            break;
        current_ = current;
        if (current >= end_)
            return;
    }
    if (i == '.') {
        current_ = current;
        end = end_;
        if (current >= end)
            return;
        for (i = *current++; i >= '0'; i = *current++) {
            if (i > '9')
                break;
            current_ = current;
            if (current >= end)
                return;
        }
    }
    if (!(static_cast<unsigned char>(i - 69) & 0xDF)) {
        end = end_;
        current_ = current;
        if (current >= end)
            return;
        i = *current++;
        if (i == '+' || i == '-') {
            current_ = current;
            if (current >= end)
                return;
            i = *current++;
        }
        if (i < '0')
            return;
        for (; i >= '0'; i = *current++) {
            if (i > '9')
                return;
            current_ = current;
            if (current >= end)
                return;
        }
    }
}

bool Json::Reader::readString() {
    char c = '\0';
    while (current_ != end_) {
        c = current_ == end_ ? '\0' : *current_++;
        if (c == '\\') {
            current_ == end_ ? '\0' : *current_++;
        } else if (c == '"')
            break;
    }
    return c == '"';
}

namespace Json {

std::basic_string<char, std::char_traits<char>, std::allocator<char> > Reader::getFormatedErrorMessages() const {
    return getFormattedErrorMessages();
}

bool Reader::good() const {
    return errors_._Mysize == 0;
}

OurFeatures::OurFeatures() : allowComments_(true), strictRoot_(false), allowDroppedNullPlaceholders_(false), allowNumericKeys_(false),
                         allowSingleQuotes_(false), failIfExtra_(false) {}

}  // namespace Json

void Json::OurReader::readNumber() {
    const char *pcString = current_;
    char c = '0';
    while (c >= '0' && c <= '9') {
        if ((current_ = pcString) < end_)
            c = *pcString++;
        else
            c = '\0';
    }
    if (c == '.') {
        if ((current_ = pcString) < end_)
            c = *pcString++;
        else
            c = '\0';
        while (c >= '0' && c <= '9') {
            if ((current_ = pcString) < end_)
                c = *pcString++;
            else
                c = '\0';
        }
    }
    if (c == 'e' || c == 'E') {
        if ((current_ = pcString) < end_)
            c = *pcString++;
        else
            c = '\0';
        if (c == '+' || c == '-') {
            if ((current_ = pcString) < end_)
                c = *pcString++;
            else
                c = '\0';
        }
        while (c >= '0' && c <= '9') {
            if ((current_ = pcString) < end_)
                c = *pcString++;
            else
                c = '\0';
        }
    }
}

bool Json::OurReader::readString() {
    char c = '\0';
    while (current_ != end_) {
        c = current_ == end_ ? '\0' : *current_++;
        if (c == '\\') {
            current_ == end_ ? '\0' : *current_++;
        } else if (c == '"')
            break;
    }
    return c == '"';
}

bool Json::OurReader::readStringSingleQuote() {
    char c = '\0';
    while (current_ != end_) {
        c = current_ == end_ ? '\0' : *current_++;
        if (c == '\\') {
            current_ == end_ ? '\0' : *current_++;
        } else if (c == '\'')
            break;
    }
    return c == '\'';
}

namespace Json {

bool OurReader::good() const {
    return errors_._Mysize == 0;
}

OurCharReader::OurCharReader(bool abValue, const OurFeatures &arOurFeatures) : collectComments_(abValue), reader_(arOurFeatures) {}

ValueIteratorBase::ValueIteratorBase() : isNull_(true) {}

ValueConstIterator::ValueConstIterator() {}

ValueIterator::ValueIterator() {}

const Value &Value::nullRef = Value::null;

Exception::~Exception() {}

}  // namespace Json

const char *Json::Exception::what() const {
    const std::basic_string<char, std::char_traits<char>, std::allocator<char> > *pBasic_string = &msg_;
    if (msg_._Myres >= 16)
        pBasic_string = reinterpret_cast<const std::basic_string<char, std::char_traits<char>,
            std::allocator<char> > *>(pBasic_string->_Bx._Ptr);
    return pBasic_string->_Bx._Buf;
}

namespace Json {

Value::CommentInfo::CommentInfo() : comment_(0) {}

Value::CommentInfo::~CommentInfo() {
    if (comment_)
        free(comment_);
}

Value::CZString::CZString(unsigned int auiValue) : cstr_(0), index_(auiValue) {}

Value::CZString::CZString(const char *apString, unsigned int auiValue, Value::CZString::DuplicationPolicy aeDuplicationPolicy) :
                          cstr_(apString), index_(auiValue * 4 | (aeDuplicationPolicy &3)) {}

}  // namespace Json

bool Json::Value::CZString::operator==(const Json::Value::CZString &a_other) const {
    if (!cstr_)
        return index_ == a_other.index_;
    unsigned int length = index_ >> 2;
    if (length != a_other.index_ >> 2)
        return false;
    return !memcmp(cstr_, a_other.cstr_, length);
}

namespace Json {

unsigned int Value::CZString::index() const {
    return index_;
}

const char *Value::CZString::data() const {
    return cstr_;
}

unsigned int Value::CZString::length() const {
    return index_ >> 2;
}

bool Value::CZString::isStaticString() const {
    return storage_.policy_ == noDuplication;
}

}  // namespace Json

Json::Value::Value(int number) {
    type_ = intValue;
    allocated_ = 0;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
    value_.int_ = number;
}

Json::Value::Value(unsigned int number) {
    type_ = uintValue;
    allocated_ = 0;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
    value_.int_ = number;
}

Json::Value::Value(double number) {
    type_ = realValue;
    allocated_ = 0;
    value_.real_ = number;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
}

Json::Value::Value(const Json::StaticString &source) {
    type_ = stringValue;
    allocated_ = 0;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
    value_.string_ = const_cast<char *>(source.c_str());
}

Json::Value::Value(bool kind) {
    type_ = booleanValue;
    allocated_ = 0;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
    value_.bool_ = kind;
}

namespace Json {

bool Value::operator<=(const Value &arValue) const {
    return !(arValue < *this);
}

bool Value::operator>=(const Value &arValue) const {
    return !(*this < arValue);
}

bool Value::operator>(const Value &arValue) const {
    return arValue < *this;
}

bool Value::operator!=(const Value &arValue) const {
    return !(*this == arValue);
}

__int64 Value::asLargestInt() const {
    return asInt64();
}

unsigned __int64 Value::asLargestUInt() const {
    return asUInt64();
}

bool Value::operator!() const {
    return type_ == nullValue;
}

Value Value::get(unsigned int auiValue, const Value &arValue) const {
    const Value &kValue = (*this)[auiValue];
    return Value(*(&kValue == &nullRef ? &arValue : &kValue));
}

bool Value::isValidIndex(unsigned int auiValue) const {
    return auiValue < size();
}

}  // namespace Json

Json::Value &Json::Value::operator[](const char *text) {
    return resolveReference(text, &text[strlen(text)]);
}

namespace Json {

Value &Value::append(const Value &arValue) {
    return (*this)[size()] = Value(arValue);
}

Value Value::get(const char *apString, const char *apString2, const Value &arValue) const {
    const Value *pFind = find(apString, apString2);
    return Value(*(!pFind ? &arValue : pFind));
}

bool Value::isMember(const char *apString, const char *apString2) const {
    return find(apString, apString2) != 0;
}

}  // namespace Json

bool Json::Value::isMember(const char *key) const {
    unsigned __int64 keyLen = strlen(key);
    const Value *found = find(key, &key[keyLen]);
    return found ? true : false;
}

namespace Json {

bool Value::isNull() const {
    return type_ == nullValue;
}

bool Value::isBool() const {
    return type_ == booleanValue;
}

}  // namespace Json

bool Json::Value::isUInt() const {
    switch (type_) {
    case intValue:
        return value_.int_ >= 0 && static_cast<unsigned __int64>(value_.int_) <= 0xFFFFFFFF;
    case uintValue:
        return static_cast<unsigned __int64>(value_.int_) <= 0xFFFFFFFF;
    case realValue: {
        double integral_part;
        return value_.real_ >= 0.0 && value_.real_ <= 4294967295.0 && modf(value_.real_, &integral_part) == 0.0;
    }
    default:
        break;
    }
    return false;
}

namespace Json {

bool Value::isIntegral() const {
    return isInt64() || isUInt64();
}

bool Value::isDouble() const {
    return type_ == realValue || isInt64() || isUInt64();
}

bool Value::isNumeric() const {
    return isInt64() || isUInt64() || type_ == realValue || isInt64() || isUInt64();
}

bool Value::isString() const {
    return type_ == stringValue;
}

bool Value::isArray() const {
    return type_ == arrayValue;
}

bool Value::isObject() const {
    return type_ == objectValue;
}

}  // namespace Json

void Json::Value::setComment(const char *comment, unsigned __int64 len, Json::CommentPlacement placement) {
    if (!comments_)
        comments_ = new Value::CommentInfo[3];
    if (len > 0 && comment[len - 1] == '\n')
        len -= 1;
    comments_[placement].setComment(comment, len);
}

namespace Json {

void Value::setComment(const char *apString, CommentPlacement aeCommentPlacement) {
    setComment(apString, strlen(apString), aeCommentPlacement);
}

bool Value::hasComment(CommentPlacement aeCommentPlacement) const {
    return comments_ && comments_[aeCommentPlacement].comment_;
}

void Value::setOffsetStart(unsigned __int64 aiValue) {
    start_ = aiValue;
}

void Value::setOffsetLimit(unsigned __int64 aiValue) {
    limit_ = aiValue;
}

unsigned __int64 Value::getOffsetStart() const {
    return start_;
}

unsigned __int64 Value::getOffsetLimit() const {
    return limit_;
}

}  // namespace Json

Json::PathArgument::PathArgument(const char *key) : key_(key) {
    index_ = 0;
    kind_ = kindKey;
}

namespace Json {

void Path::invalidPath(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &arBasic_string, int aiValue) {}

Writer::~Writer() {}

}  // namespace Json

Json::FastWriter::FastWriter() {
    yamlCompatiblityEnabled_ = false;
    dropNullPlaceholders_ = false;
    omitEndingLineFeed_ = false;
}

namespace Json {

void FastWriter::enableYAMLCompatibility() {
    yamlCompatiblityEnabled_ = true;
}

void FastWriter::dropNullPlaceholders() {
    dropNullPlaceholders_ = true;
}

void FastWriter::omitEndingLineFeed() {
    omitEndingLineFeed_ = true;
}

void StyledWriter::pushValue(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &arBasic_string) {
    if (addChildValues_)
        childValues_.push_back(arBasic_string);
    else
        document_.append(arBasic_string, 0, 0xFFFFFFFFFFFFFFFF);
}

void StyledWriter::writeWithIndent(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &arBasic_string) {
    writeIndent();
    document_.append(arBasic_string, 0, 0xFFFFFFFFFFFFFFFF);
}

void StyledStreamWriter::indent() {
    indentString_.append(indentation_, 0, 0xFFFFFFFFFFFFFFFF);
}

void BuiltStyledStreamWriter::indent() {
    indentString_.append(indentation_, 0, 0xFFFFFFFFFFFFFFFF);
}

StreamWriter::StreamWriter() : sout_(0) {}

StreamWriter::~StreamWriter() {}

StreamWriter::Factory::~Factory() {}

StreamWriterBuilder::~StreamWriterBuilder() {}

}  // namespace Json
