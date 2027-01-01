#include "f4_common.h"
#include <stdint.h>

// @f4 0x14021cb00
// <lambda_a3ebd9f70314a547167d74a7bfd74781>::operator()   workshop.cpp:1062
namespace f4m_14021cb10 {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch(void* instance, void* payload);
extern int lambda_9dace970_op_call(void* context, ObjectReference* reference);
extern const void* DAT_1458e0b10;

int lambda_a3ebd9f7_op_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0b10 &&
          ConnectPointNamesMatch(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_9dace970_op_call(state->context, reference);
        return 1;
    }
    return lambda_9dace970_op_call(state->context, reference);
}
}   // namespace f4m_14021cb10
