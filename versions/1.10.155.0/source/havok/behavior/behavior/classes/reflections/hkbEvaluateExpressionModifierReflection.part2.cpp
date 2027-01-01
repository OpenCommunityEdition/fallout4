#include "f4_common.h"
#include <new>

// @f4 0x141de1d70
// finishLoadedObjecthkbEvaluateExpressionModifier   hkbevaluateexpressionmodifierreflection.cpp:140
namespace f4m_141de1d80 {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkbEvaluateExpressionModifier {
public:
    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141de1d80
void finishLoadedObjecthkbEvaluateExpressionModifier(hkbEvaluateExpressionModifier* object, int flags)
{
    if (object)
        new (object) hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag(flags));
}
}   // namespace f4m_141de1d80

// @f4 0x141de1dd0
// finishLoadedObjecthkbExpressionData   hkbevaluateexpressionmodifierreflection.cpp:283
namespace f4m_141de1de0 {
// src: PC_PDB_2019 0x141de1de0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

void finishLoadedObjecthkbExpressionData(void* p, bool finishing)
{
    if (p)
        new (p) hkStringPtr(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141de1de0
