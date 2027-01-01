#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141ed1e10
// hkArrayUtil::constructWithArray<hkbExpressionData>   hkarrayutil.inl:52
namespace f4m_141ed1e20 {
typedef signed char hkBool;

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& other);

private:
    const char* m_string;
};

struct hkbExpressionData
{
    hkStringPtr m_expression;
    int m_assignmentVariableIndex;
    int m_assignmentEventIndex;
    signed char m_eventMode;
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141ed1e20
template <>
void hkArrayUtil::constructWithArray<hkbExpressionData>(
    hkbExpressionData* t, int n, const hkbExpressionData* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbExpressionData(tcopy[i]);
}
}   // namespace f4m_141ed1e20
