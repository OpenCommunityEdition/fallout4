#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb8b0
// hclGatherAllVerticesOperator::hclGatherAllVerticesOperator   hclgatherallverticesoperator.h:95
namespace f4m_141dfb8c0 {
// Trivial out-of-line constructor shared by the operator class hierarchy.
extern "C" void hkStringPtr_ctor(void* object);

// Secondary base occupying offset 0x10 of an operator object.
struct OperatorStorage {
    OperatorStorage() { hkStringPtr_ctor(this); }
    uint64_t m_storage;
};

// Common operator base.  src: RTTI
struct hclOperator {
    virtual ~hclOperator();
    uint64_t m_operand;
};

// hclGatherAllVerticesOperator constructor.  src: RTTI (class vtable name)
struct hclGatherAllVerticesOperator : hclOperator, OperatorStorage {
    hclGatherAllVerticesOperator();
    int m_type;
};

hclGatherAllVerticesOperator::hclGatherAllVerticesOperator() : m_type(2) {}
}   // namespace f4m_141dfb8c0
