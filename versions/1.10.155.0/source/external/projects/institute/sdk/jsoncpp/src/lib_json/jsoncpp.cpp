#include <deque>
#include <iosfwd>
#include <utility>
#include <windows.h>
#include <xmemory0>
#include <xstring>
#include "external/projects/institute/sdk/jsoncpp/src/lib_json/jsoncpp.local.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilereader.local.h"
#include "sdk/jsoncpp/include/json/json.h"

namespace Json {

Features::Features() : allowComments_(true), strictRoot_(false), allowDroppedNullPlaceholders_(false), allowNumericKeys_(false) {}

std::basic_string<char, std::char_traits<char>, std::allocator<char> > Reader::getFormatedErrorMessages() const {
    return getFormattedErrorMessages();
}

bool Reader::good() const {
    return errors_._Mysize == 0;
}

OurFeatures::OurFeatures() : allowComments_(true), strictRoot_(false), allowDroppedNullPlaceholders_(false), allowNumericKeys_(false),
                         allowSingleQuotes_(false), failIfExtra_(false) {}

bool OurReader::good() const {
    return errors_._Mysize == 0;
}

OurCharReader::OurCharReader(bool abValue, const OurFeatures &arOurFeatures) : collectComments_(abValue), reader_(arOurFeatures) {}

ValueIteratorBase::ValueIteratorBase() : isNull_(true) {}

ValueConstIterator::ValueConstIterator() {}

ValueIterator::ValueIterator() {}

Exception::~Exception() {}

Value::CommentInfo::CommentInfo() : comment_(0) {}

Value::CommentInfo::~CommentInfo() {
    if (comment_)
        free(comment_);
}

Value::CZString::CZString(unsigned int auiValue) : cstr_(0), index_(auiValue) {}

Value::CZString::CZString(const char *apString, unsigned int auiValue, Value::CZString::DuplicationPolicy aeDuplicationPolicy) :
                          cstr_(apString), index_(auiValue * 4 | (aeDuplicationPolicy &3)) {}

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

bool Value::isNull() const {
    return type_ == nullValue;
}

bool Value::isBool() const {
    return type_ == booleanValue;
}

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

void Path::invalidPath(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &arBasic_string, int aiValue) {}

Writer::~Writer() {}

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
