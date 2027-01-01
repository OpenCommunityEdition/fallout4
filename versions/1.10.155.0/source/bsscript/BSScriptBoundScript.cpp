#include <new>
#include "bscore/bstscraphashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptboundscript.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript { namespace { void MergeScripts(const BSScript::BoundScript *apkChild, const BSScript::BoundScript *apkParent, BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> &arkPropertyValueMap); } }

namespace BSScript { namespace {

StructElement::StructElement() {}

StructElement::StructElement(const BSFixedString &asName, const BoundScript::SimpleValue &aValue) : sName(asName), Value(aValue) {}

StructElement::~StructElement() {}

}}  // namespace BSScript

namespace BSScript {

BoundScript::SimpleValue::~SimpleValue() {
    DestructValue();
}

}  // namespace BSScript

BSScript::BoundScript::SimpleValue &BSScript::BoundScript::SimpleValue::operator=(const BSScript::BoundScript::SimpleValue &arOther) {
    if (&arOther != this) {
        DestructValue();
        if (this)
            new (this) SimpleValue(arOther);
    }
    return *this;
}

namespace BSScript {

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

void BSScript::BoundScript::MergeWithParent(BSTSmartPointer<BSScript::BoundScript> &arOutMerged, const BSScript::BoundScript &arChild,
    const BSScript::BoundScript &arParent) {
    AutoMemContext tempMemContext(MC_VM_BINDING, false, __FILE__, __LINE__);
    BSTScrapHashMap<BSFixedString, SimpleValue> kmergeMap;
    MergeScripts(&arChild, &arParent, kmergeMap);
    Create(arOutMerged, arChild.QType(), arChild.QDiffType(), kmergeMap);
}

void BSScript::MergedBoundScript::GetProperties(BSTScrapHashMap<BSFixedString,
    BSScript::BoundScript::SimpleValue> &arkPropertyValueMap) const {
    MergeScripts(pkChildScript.GetPtr(), pkParentScript.GetPtr(), arkPropertyValueMap);
}

unsigned int BSScript::MergedBoundScript::GetMaxPropertyCount() const {
    unsigned int first = pkChildScript.GetPtr() ? pkChildScript->QPropertyCount() : 0;
    unsigned int second = pkParentScript.GetPtr() ? pkParentScript->QPropertyCount() : 0;
    return second + first;
}
