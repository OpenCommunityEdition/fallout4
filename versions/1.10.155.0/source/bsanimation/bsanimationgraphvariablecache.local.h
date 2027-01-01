#pragma once
#include "bssystem/bsfixedstring.h"

class hkbVariableValue;
struct AnimVariableCacheInfo;

struct AnimVariableCacheInfo {
private:
    AnimVariableCacheInfo(const AnimVariableCacheInfo &);
public:
    AnimVariableCacheInfo(const BSFixedString & arVariableName, hkbVariableValue * apVariable);
private:
    AnimVariableCacheInfo & operator=(const AnimVariableCacheInfo &);
public:
    BSFixedString VariableName;  // 0x0
    hkbVariableValue * pVariable;  // 0x8
};
