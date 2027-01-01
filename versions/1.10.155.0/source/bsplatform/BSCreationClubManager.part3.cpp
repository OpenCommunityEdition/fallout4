#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425d1710
// bnet::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::CallbackBind<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>,BSPlatform::BSCreati   callbackbind.h:41
namespace f4m_1425d1720 {
struct Object
{
	void** pVtable;
	char pad08[0x440];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

struct Source
{
	char pad00[0x448];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

void bnet_Callback_ctor(Object* apThis, Source* apOther);
extern void* DAT_143048590[];

Object* bnet_CallbackBind_ctor(Object* apThis, Source* apOther)
{
	bnet_Callback_ctor(apThis, apOther);
	apThis->pVtable = DAT_143048590;
	apThis->u448 = apOther->u448;
	apThis->u450 = apOther->u450;
	return apThis;
}
}   // namespace f4m_1425d1720

// @f4 0x1425d1850
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent,25,1,bnet::_impl::StdAllocator<bnet::UgcContent> > >,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManag   callbackbind.h:41
namespace f4m_1425d1860 {
extern "C" extern const void* DAT_143048668[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_2(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_2(Obj* self, Obj* other) {
    bnet_Callback_ctor_2(self, other);
    self->vptr = DAT_143048668;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d1860

// @f4 0x1425d1990
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::Balance>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Walle   callbackbind.h:41
namespace f4m_1425d19a0 {
extern "C" extern const void* DAT_143048528[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_3(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_3(Obj* self, Obj* other) {
    bnet_Callback_ctor_3(self, other);
    self->vptr = DAT_143048528;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d19a0

// @f4 0x1425d1ad0
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Catalog::Item>,bnet::HttpResponseInfo>,BSPlatform::BSCreationClubManager>::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Catalog   callbackbind.h:41
namespace f4m_1425d1ae0 {
struct CatalogCallback
{
    const void* dispatch;
    void* request;
    bool dataSet;
    void* responseData;
    void* responseOwner;
    void* responseInfo;
    int64_t completionToken;
    void* completionContext;
    void* item;
    bool itemSet;
    uint8_t itemStorage[0x207];
    void* httpResponse;
    bool httpResponseSet;
    uint8_t httpResponseStorage[0x1ff];
};

struct CreationClubManager;
typedef void (*CatalogResponseHandler)();

struct CatalogCallbackBinding : CatalogCallback
{
    CreationClubManager* manager;
    CatalogResponseHandler handler;

    CatalogCallbackBinding* bnet_CallbackBind_ctor_4(const CatalogCallbackBinding& source);
};

extern const void* const DAT_143048790[];
void bnet_Callback_ctor_4(CatalogCallback* callback, const CatalogCallback& source);

CatalogCallbackBinding* CatalogCallbackBinding::bnet_CallbackBind_ctor_4(const CatalogCallbackBinding& source)
{
    bnet_Callback_ctor_4(this, source);
    dispatch = DAT_143048790;
    manager = source.manager;
    handler = source.handler;
    return this;
}
}   // namespace f4m_1425d1ae0
