#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425d1c10
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::VCCS   callbackbind.h:41
namespace f4m_1425d1c20 {
extern "C" extern const void* DAT_143048498[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor(Obj* self, Obj* other) {
    bnet_Callback_ctor(self, other);
    self->vptr = DAT_143048498;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1c20

// @f4 0x1425d1d50
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>,bnet::Http   callbackbind.h:41
namespace f4m_1425d1d60 {
extern "C" extern const void* DAT_143048418[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_2(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_2(Obj* self, Obj* other) {
    bnet_Callback_ctor_2(self, other);
    self->vptr = DAT_143048418;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1d60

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

// @f4 0x1425d1fd0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcListCa   callbackbind.h:41
namespace f4m_1425d1fe0 {
extern "C" extern const void* DAT_1430486c8[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_4(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_4(Obj* self, Obj* other) {
    bnet_Callback_ctor_4(self, other);
    self->vptr = DAT_1430486c8;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1fe0
