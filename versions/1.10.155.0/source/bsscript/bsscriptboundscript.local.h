#pragma once
#include "bsscript/bsscriptboundscript.h"
#include "bssystem/bsfixedstring.h"


namespace BSScript {

namespace `anonymous-namespace' {

struct StructElement {
    StructElement(BSScript::`anonymous-namespace'::StructElement &&);
    StructElement(const BSScript::`anonymous-namespace'::StructElement &);
    StructElement(const BSFixedString &, const BSScript::BoundScript::SimpleValue &);
    StructElement();
    ~StructElement();
    BSScript::`anonymous-namespace'::StructElement & operator=(BSScript::`anonymous-namespace'::StructElement &&);
    BSScript::`anonymous-namespace'::StructElement & operator=(const BSScript::`anonymous-namespace'::StructElement &);
    bool operator==(const BSScript::`anonymous-namespace'::StructElement &);
    bool operator!=(const BSScript::`anonymous-namespace'::StructElement &);
    BSFixedString sName;  // 0x0
    BSScript::BoundScript::SimpleValue Value;  // 0x8
};

}  // namespace `anonymous-namespace'

}  // namespace BSScript
