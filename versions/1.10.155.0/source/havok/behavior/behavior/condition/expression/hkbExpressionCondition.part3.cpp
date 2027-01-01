#include "f4_common.h"


// @f4 0x1419b0610
// hkbExpressionCondition::isTrue   hkbexpressioncondition.cpp:75
namespace f4m_1419b0620 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;
class hkbCompiledExpressionSet
{
public:
    bool evaluateExpression(const hkbContext& context, int index, float& result) const;
};

struct hkbExpressionCondition
{
    uint8_t unknown000[0x18];
    hkbCompiledExpressionSet* compiledExpressionSet;
};

bool hkbExpressionCondition_isTrue(const hkbExpressionCondition& object, const hkbContext& context)
{
    float result = 0.0f;
    if (object.compiledExpressionSet->evaluateExpression(context, 0, result))
    {
        return result != 0.0f;
    }
    return false;
}
}   // namespace f4m_1419b0620
