#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414a5c80
// BShkbHkxDBUtils::IsHkxDerivativeDBData   bshkbhkxdb.cpp:95
namespace f4m_1414a5c90 {
// The table's second slot resolves the stored value.  src: reasoned name
struct ResolverVTable {
    void* unknown00;
    void* (*Resolve)(void* self);  // 0x08
};

// The object that resolves a value.  src: reasoned name
struct Resolver {
    ResolverVTable* vtable;  // 0x00
};

// The first accepted value.  src: reasoned name
extern "C" void* hkxDBDataName;

// The second accepted value.  src: reasoned name
extern "C" void* ProjecthkxDBDataName;

// Tells whether the resolved value is one of the two accepted ones.
// src: reasoned name
bool Resolver_IsAccepted(Resolver* self)
{
    void* value = self->vtable->Resolve(self);
    return *(void**)value == hkxDBDataName
        || *(void**)value == ProjecthkxDBDataName;
}
}   // namespace f4m_1414a5c90
