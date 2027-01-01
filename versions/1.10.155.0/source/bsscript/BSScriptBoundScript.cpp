#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptboundscript.local.h"
#include "bssystem/bsfixedstring.h"

namespace BSScript { namespace {

StructElement::StructElement() {}

StructElement::StructElement(const BSFixedString &asName, const BoundScript::SimpleValue &aValue) : sName(asName), Value(aValue) {}

StructElement::~StructElement() {}

}}  // namespace BSScript

namespace BSScript {

BoundScript::SimpleValue::~SimpleValue() {
    DestructValue();
}

void BoundScript::SimpleValue::AsObjectHandle(unsigned __int64 &arhValue) const {
    if (eType == 1)
        arhValue = data[0];
    else
        arhValue = 0;
}

void BoundScript::SimpleValue::AsInt(int &ariValue) const {
    if (eType == 3)
        ariValue = data[0];
    else
        ariValue = 0;
}

void BoundScript::SimpleValue::AsBool(bool &arbValue) const {
    if (eType == 5 && (data[0] & 0xFF) != 0)
        arbValue = true;
    else
        arbValue = false;
}

unsigned int BoundScript::SimpleValue::StructSize() const {
    if (eType == 7)
        return static_cast<unsigned int>(data[0]);
    return 0;
}

}  // namespace BSScript
