#pragma once
#include "bsscript/bsscriptboundscript.h"
#include "bssystem/bsfixedstring.h"


namespace BSScript {

namespace {

struct StructElement {
    StructElement(StructElement &&);
    StructElement(const StructElement &);
    StructElement(const BSFixedString &, const BoundScript::SimpleValue &);
    StructElement();
    ~StructElement();
    StructElement &operator=(StructElement &&);
    StructElement &operator=(const StructElement &);
    bool operator==(const StructElement &);
    bool operator!=(const StructElement &);
    BSFixedString sName;
    BoundScript::SimpleValue Value;
};

}  // namespace

}  // namespace BSScript
