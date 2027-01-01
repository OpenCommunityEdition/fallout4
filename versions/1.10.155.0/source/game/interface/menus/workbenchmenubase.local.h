#pragma once

class TESForm;

namespace {

struct ComponentSourceData {
    ComponentSourceData(TESForm *, unsigned int, TESForm *, unsigned int);
    TESForm *pObject;
    unsigned int ObjectCount;
    TESForm *pComponent;
    unsigned int ComponentCount;
};

}  // namespace
