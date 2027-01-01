#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/ai/tesconditionitem.h"

class TESObjectREFR;
struct CONDITION_ITEM_DATA;
struct FUNCTION_DATA;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

struct FUNCTION_DATA_SAVE {
    FUNCTION_DATA_SAVE();
    void CopyFrom(const FUNCTION_DATA &);
    void CopyTo(FUNCTION_DATA &) const;
    unsigned short iFunction;  // 0x0
    unsigned int pParamA[2];  // 0x4
};

struct PersistConditionItem {
    PersistConditionItem(const CONDITION_ITEM_DATA &);
    PersistConditionItem();
    ~PersistConditionItem();
    char iFlags;  // 0x0
    union {
        unsigned int uiGlobal;  // 0x4
        float fValue;  // 0x4
    };
    `anonymous-namespace'::FUNCTION_DATA_SAVE FunctionData;  // 0x8
    CONDITIONITEMOBJECT eObject;  // 0x14
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRunOnRef;  // 0x18
    unsigned int uiDataID;  // 0x1c
};

}  // namespace `anonymous-namespace'
