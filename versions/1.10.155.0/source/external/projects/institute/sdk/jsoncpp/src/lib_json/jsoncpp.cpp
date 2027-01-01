#include <deque>
#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include "external/projects/institute/sdk/jsoncpp/src/lib_json/jsoncpp.local.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilereader.local.h"
#include "sdk/jsoncpp/include/json/json.h"

namespace Json {

bool Reader::good() const {
    return errors_._Mysize == 0;
}

OurFeatures::OurFeatures() : allowComments_(true), strictRoot_(false), allowDroppedNullPlaceholders_(false), allowNumericKeys_(false), allowSingleQuotes_(false), failIfExtra_(false) {}

bool OurReader::good() const {
    return errors_._Mysize == 0;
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

bool Value::isNull() const {
    return type_ == nullValue;
}

bool Value::isBool() const {
    return type_ == booleanValue;
}

bool Value::isString() const {
    return type_ == stringValue;
}

void Value::setOffsetStart(unsigned __int64 aiValue) {
    start_ = aiValue;
}

void Value::setOffsetLimit(unsigned __int64 aiValue) {
    limit_ = aiValue;
}

void Path::invalidPath(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &arBasic_string, int aiValue) {}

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

void StyledStreamWriter::indent() {
    indentString_.append(indentation_, 0, 0xFFFFFFFFFFFFFFFF);
}

void BuiltStyledStreamWriter::indent() {
    indentString_.append(indentation_, 0, 0xFFFFFFFFFFFFFFFF);
}

}  // namespace Json
