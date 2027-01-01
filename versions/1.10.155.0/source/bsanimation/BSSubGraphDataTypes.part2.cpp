#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414a5b90
// SubgraphHandle::SubgraphHandle   bssubgraphdatatypes.cpp:15
namespace f4m_1414a5ba0 {
struct Pointer {
    void* ptr;
};

Pointer* SubgraphHandle_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1414a5ba0

// @f4 0x1414a5bb0
// SubgraphHandle::SubgraphHandle   bssubgraphdatatypes.cpp:20
namespace f4m_1414a5bc0 {
void* SubgraphHandle_ctor_2(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1414a5bc0

// @f4 0x1414a5bc0
// SubgraphIdentifier::SubgraphIdentifier   bssubgraphdatatypes.cpp:24
namespace f4m_1414a5bd0 {
struct Pointer {
    void* ptr;
};

Pointer* SubgraphIdentifier_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1414a5bd0

// @f4 0x1414a5be0
// SubgraphIdentifier::SubgraphIdentifier   bssubgraphdatatypes.cpp:29
namespace f4m_1414a5bf0 {
unsigned __int64* SubgraphIdentifier_ctor_2(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_1414a5bf0
