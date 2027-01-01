#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141d82be0
// bhkNPCollisionProxyObject::~bhkNPCollisionProxyObject
namespace f4m_141d82bf0 {
extern "C" {
    void NiCollisionObject_dtor(void* param);
}

struct RefCounted {
    void* vtable;
    int32_t refCount;
    uint32_t pad;
};

struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void bhkNPCollisionProxyObject_dtor(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    NiCollisionObject_dtor(self);
}
}   // namespace f4m_141d82bf0
