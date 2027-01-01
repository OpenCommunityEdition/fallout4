#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425d1e90
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResu   callbackbind.h:41
namespace f4m_1425d1ea0 {
extern "C" extern const void* DAT_1430487f8[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_3(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_3(Obj* self, Obj* other) {
    bnet_Callback_ctor_3(self, other);
    self->vptr = DAT_1430487f8;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1ea0
