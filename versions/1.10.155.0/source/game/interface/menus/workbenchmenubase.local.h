#pragma once

class TESForm;

namespace `anonymous-namespace' {

struct ComponentSourceData {
    ComponentSourceData(TESForm *, unsigned int, TESForm *, unsigned int);
    TESForm * pObject;  // 0x0
    unsigned int ObjectCount;  // 0x8
    TESForm * pComponent;  // 0x10
    unsigned int ComponentCount;  // 0x18
};

}  // namespace `anonymous-namespace'
