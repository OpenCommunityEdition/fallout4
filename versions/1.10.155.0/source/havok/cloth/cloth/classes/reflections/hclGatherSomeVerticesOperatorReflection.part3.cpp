#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfbb10
// hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator   hclgathersomeverticesoperator.h:105
namespace f4m_141dfbb20 {
struct OperatorName;
OperatorName* hkStringPtr_ctor(OperatorName* name);

struct OperatorName
{
    const char* text;

    OperatorName()
    {
        hkStringPtr_ctor(this);
    }
};

class hclOperator
{
public:
    virtual ~hclOperator();

protected:
    uint32_t referenceState;
    OperatorName name;
    uint32_t operatorType;

    hclOperator() {}
};

class hclGatherSomeVerticesOperator : public hclOperator
{
public:
    hclGatherSomeVerticesOperator()
    {
        operatorType = 3;
    }

    hclGatherSomeVerticesOperator* hclGatherSomeVerticesOperator_ctor();
};

hclGatherSomeVerticesOperator* hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator_ctor()
{
    this->hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator();
    return this;
}
}   // namespace f4m_141dfbb20
