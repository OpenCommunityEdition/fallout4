#include "f4_common.h"
#include <new>
#include <memory>
#include <type_traits>

// @f4 0x142601610
// ??$Create@VAnonymousAuthenticationFlow@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VAnonymousAuthenticationFlow@bnet@@@2@PEAVAnonymousAuthenticationFlow@2@@Z
namespace f4m_142601620 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_142601620

// @f4 0x142601640
// ??$Create@VExternalServiceRetrieveAccountRequest@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VExternalServiceRetrieveAccountRequest@bnet@@@2@PEAVExternalServiceRetrieveAccountRequest@2@@Z
namespace f4m_142601650 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_2(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_2(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_2);
}
}   // namespace f4m_142601650

// @f4 0x142601670
// ??$Create@VGameAccountExternalLinkConflictResolveFlow@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VGameAccountExternalLinkConflictResolveFlow@bnet@@@2@PEAVGameAccountExternalLinkConflictResol
namespace f4m_142601680 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_3(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_3(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_3);
}
}   // namespace f4m_142601680

// @f4 0x1426016a0
// ??$Create@VGameAccountExternalLinkFlow@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VGameAccountExternalLinkFlow@bnet@@@2@PEAVGameAccountExternalLinkFlow@2@@Z
namespace f4m_1426016b0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_4(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_4(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_4);
}
}   // namespace f4m_1426016b0

// @f4 0x1426016d0
// ??$Create@VGameAccountGameCodeAuthenticationFlow@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VGameAccountGameCodeAuthenticationFlow@bnet@@@2@PEAVGameAccountGameCodeAuthenticationFlow@2@@Z
namespace f4m_1426016e0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_5(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_5(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_5);
}
}   // namespace f4m_1426016e0

// @f4 0x142601700
// ??$Create@VGameAccountLinkConflictResolveFlow@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VGameAccountLinkConflictResolveFlow@bnet@@@2@PEAVGameAccountLinkConflictResolveFlow@2@@Z
namespace f4m_142601710 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_6(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_6(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_6);
}
}   // namespace f4m_142601710

// @f4 0x142601730
// ??$Create@VGameAccountLinkFlow@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VGameAccountLinkFlow@bnet@@@2@PEAVGameAccountLinkFlow@2@@Z
namespace f4m_142601740 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_7(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_7(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_7);
}
}   // namespace f4m_142601740

// @f4 0x142601760
// ??$Create@VGameCodeAuthenticationFlow@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VGameCodeAuthenticationFlow@bnet@@@2@PEAVGameCodeAuthenticationFlow@2@@Z
namespace f4m_142601770 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_8(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_8(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_8);
}
}   // namespace f4m_142601770

// @f4 0x142601790
// ??$Create@VRetrieveExternalAccountJob@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VRetrieveExternalAccountJob@bnet@@@2@PEAVRetrieveExternalAccountJob@2@@Z
namespace f4m_1426017a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_9(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_9(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_9);
}
}   // namespace f4m_1426017a0

// @f4 0x1426017c0
// ??$Create@VSessionValidateRequest@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VSessionValidateRequest@bnet@@@2@PEAVSessionValidateRequest@2@@Z
namespace f4m_1426017d0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_10(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_10(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_10);
}
}   // namespace f4m_1426017d0

// @f4 0x142601890
// ??$Delete@VAnonymousAuthenticationFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVAnonymousAuthenticationFlow@2@@Z
namespace f4m_1426018a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426018a0

// @f4 0x1426018c0
// ??$Delete@VExternalServiceRetrieveAccountRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVExternalServiceRetrieveAccountRequest@2@@Z
namespace f4m_1426018d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426018d0

// @f4 0x1426018f0
// ??$Delete@VGameAccountExternalLinkConflictResolveFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountExternalLinkConflictResolveFlow@2@@Z
namespace f4m_142601900 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601900

// @f4 0x142601920
// ??$Delete@VGameAccountExternalLinkFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountExternalLinkFlow@2@@Z
namespace f4m_142601930 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601930

// @f4 0x142601950
// ??$Delete@VGameAccountGameCodeAuthenticationFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountGameCodeAuthenticationFlow@2@@Z
namespace f4m_142601960 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_5(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601960

// @f4 0x142601980
// ??$Delete@VGameAccountLinkConflictResolveFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountLinkConflictResolveFlow@2@@Z
namespace f4m_142601990 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601990

// @f4 0x1426019b0
// ??$Delete@VGameAccountLinkFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountLinkFlow@2@@Z
namespace f4m_1426019c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426019c0

// @f4 0x1426019e0
// ??$Delete@VGameCodeAuthenticationFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameCodeAuthenticationFlow@2@@Z
namespace f4m_1426019f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426019f0

// @f4 0x142601a10
// ??$Delete@VRetrieveExternalAccountJob@bnet@@@Memory@_impl@bnet@@SAXPEAVRetrieveExternalAccountJob@2@@Z
namespace f4m_142601a20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601a20

// @f4 0x142601a40
// ??$Delete@VSessionValidateRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVSessionValidateRequest@2@@Z
namespace f4m_142601a50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601a50

// @f4 0x142601a70
// ??$Deleter@VAnonymousAuthenticationFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVAnonymousAuthenticationFlow@2@@Z
namespace f4m_142601a80 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601a80

// @f4 0x142601aa0
// ??$Deleter@VExternalServiceRetrieveAccountRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVExternalServiceRetrieveAccountRequest@2@@Z
namespace f4m_142601ab0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601ab0

// @f4 0x142601ad0
// ??$Deleter@VGameAccountExternalLinkConflictResolveFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountExternalLinkConflictResolveFlow@2@@Z
namespace f4m_142601ae0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601ae0

// @f4 0x142601b00
// ??$Deleter@VGameAccountExternalLinkFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountExternalLinkFlow@2@@Z
namespace f4m_142601b10 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601b10

// @f4 0x142601b30
// ??$Deleter@VGameAccountGameCodeAuthenticationFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountGameCodeAuthenticationFlow@2@@Z
namespace f4m_142601b40 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_5(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601b40

// @f4 0x142601b60
// ??$Deleter@VGameAccountLinkConflictResolveFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountLinkConflictResolveFlow@2@@Z
namespace f4m_142601b70 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601b70

// @f4 0x142601b90
// ??$Deleter@VGameAccountLinkFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameAccountLinkFlow@2@@Z
namespace f4m_142601ba0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601ba0

// @f4 0x142601bc0
// ??$Deleter@VGameCodeAuthenticationFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVGameCodeAuthenticationFlow@2@@Z
namespace f4m_142601bd0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601bd0

// @f4 0x142601bf0
// ??$Deleter@VRetrieveExternalAccountJob@bnet@@@Memory@_impl@bnet@@SAXPEAVRetrieveExternalAccountJob@2@@Z
namespace f4m_142601c00 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601c00

// @f4 0x142601c20
// ??$Deleter@VSessionValidateRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVSessionValidateRequest@2@@Z
namespace f4m_142601c30 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142601c30

// @f4 0x142601c50
// ??$New@VAccountDeletionRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVAccountDeletionRequest@2@$$QEAVGlobalInfo@2@AEBVUser
namespace f4m_142601c60 {
extern void* (*impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_AccountDeletionRequest_ctor
struct Obj_FUN_142655b60 {
	char data[0x22668];
	Obj_FUN_142655b60(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_142655b60* impl_Memory_New(void* a, void* b, void* c)
{
	return new (impl_Memory_s_allocator(sizeof(Obj_FUN_142655b60))) Obj_FUN_142655b60(a, b, c);
}
}   // namespace f4m_142601c60

// @f4 0x142601cc0
// ??$New@VAccountInfoRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@VAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVAccountInfoRequest@2@$$QEAVGlobal
namespace f4m_142601cd0 {
extern void* (*impl_Memory_s_allocator)(size_t);   // allocator hook

struct Obj_FUN_1426604e0 {
	char data[0x22668];
	Obj_FUN_1426604e0(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_1426604e0* impl_Memory_New_2(void* a, void* b, void* c)
{
	return new (impl_Memory_s_allocator(sizeof(Obj_FUN_1426604e0))) Obj_FUN_1426604e0(a, b, c);
}
}   // namespace f4m_142601cd0

// @f4 0x142601d30
// ??$New@VAccountLinkingRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEBUExternalAuthInfo@2@W4Platform@2@AEBV?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bne
namespace f4m_142601d40 {
class Obj_FUN_142650410
{
public:
    Obj_FUN_142650410(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*impl_Memory_s_allocator)(size_t);

Obj_FUN_142650410* impl_Memory_New_3(void* a1, void* a2, void* a3, const uint32_t& a4, void* a5)
{
    return new (impl_Memory_s_allocator(sizeof(Obj_FUN_142650410))) Obj_FUN_142650410(a1, a2, a3, a4, a5);
}
}   // namespace f4m_142601d40

// @f4 0x142601dc0
// ??$New@VAccountQuickCreateFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBVAccountQuickCreationInfo@2@W4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAcc
namespace f4m_142601dd0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_1426523d0 { public: _FUN_1426523d0(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_1426523d0* impl_Memory_New_4(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(impl_Memory_s_allocator(0x5c8)) _FUN_1426523d0(first,static_cast<InterfaceA*>(second),third,fourth,static_cast<InterfaceB*>(fifth),sixth,seventh);
}
}   // namespace f4m_142601dd0

// @f4 0x142601e80
// ??$New@VAccountUpgradeAnonymousToQuickRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEBVAccountQuickCreationInfo@2@AEBV?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpRe
namespace f4m_142601e90 {
// src: reasoned (Bethesda.net request factory: allocates a 0x22668-byte request with the
// bnet allocation function and constructs it from the four forwarded arguments)

extern void* (*impl_Memory_s_allocator)(size_t size);   // the Bethesda.net allocation function

namespace bnet_AccountUpgradeAnonymousToQuickRequest_ctor
{
    class Request
    {
    public:
        Request(void* apSession, void* apArg1, void* apArg2, void* apArg3);
    };
}

bnet_AccountUpgradeAnonymousToQuickRequest_ctor::Request* impl_Memory_New_5(void* apSession, void* apArg1, void* apArg2, void* apArg3)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet_AccountUpgradeAnonymousToQuickRequest_ctor::Request(apSession, apArg1, apArg2, apArg3);
}
}   // namespace f4m_142601e90

// @f4 0x142601f00
// ??$New@VAddFingerprintRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVAddFingerprintRequest@2@$$QEAVGlobalInfo@2@AEBVUser@2
namespace f4m_142601f10 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
class Obj_FUN_142655e30 {
public:
    Obj_FUN_142655e30(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
};
extern void* (*impl_Memory_s_allocator)(size_t);

// reasoned from the allocation and constructor
Obj_FUN_142655e30* impl_Memory_New_6(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) Obj_FUN_142655e30(first, second, third);
}
}   // namespace f4m_142601f10

// @f4 0x142601f70
// ??$New@VAnonymousAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEAPEBDW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationS
namespace f4m_142601f80 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction impl_Memory_s_allocator;   // the library's allocation hook

struct Context_FUN_142601f80;
struct Handle_FUN_142601f80;

struct HeadA_FUN_142601f80 { uint64_t head; };
struct InterfaceA_FUN_142601f80 { void* p; };
struct OwnerA_FUN_142601f80 : HeadA_FUN_142601f80, InterfaceA_FUN_142601f80 {};

struct HeadB_FUN_142601f80 { uint64_t head[2]; };
struct InterfaceB_FUN_142601f80 { void* p; };
struct OwnerB_FUN_142601f80 : HeadB_FUN_142601f80, InterfaceB_FUN_142601f80 {};

// A library object built through the library's allocation hook.
class Instance_FUN_142654240 {
public:
	Instance_FUN_142654240(Context_FUN_142601f80* context, InterfaceA_FUN_142601f80* a, Handle_FUN_142601f80* handle, int id,
		InterfaceB_FUN_142601f80* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_FUN_142654240* impl_Memory_New_7(Context_FUN_142601f80* context, OwnerA_FUN_142601f80* const& owner, Handle_FUN_142601f80* const& handle,
	const int& id, OwnerB_FUN_142601f80* other, void* user0, void* user1)
{
	return new (impl_Memory_s_allocator(sizeof(Instance_FUN_142654240))) Instance_FUN_142654240(context, owner, handle, id, other, user0, user1);
}
}   // namespace f4m_142601f80

// @f4 0x142602030
// ??$New@VCheckEmailRequest@bnet@@VGlobalInfo@2@AEAPEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVCheckEmailRequest@2@$$QEAVGlobalInfo@2@AEAPEBDAEBV?$Callback@_NVHttpResponseI
namespace f4m_142602040 {
extern void* (*impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_CheckEmailRequest_ctor
struct Obj_FUN_14265e700 {
	char data[0x22668];
	Obj_FUN_14265e700(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_14265e700* impl_Memory_New_8(void* a, void** b, void* c)
{
	return new (impl_Memory_s_allocator(sizeof(Obj_FUN_14265e700))) Obj_FUN_14265e700(a, *b, c);
}
}   // namespace f4m_142602040

// @f4 0x1426020a0
// ??$New@VExternalAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBUExternalAuthInfo@2@AEA_NW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAc
namespace f4m_1426020b0 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct HeadA_142602250 { virtual ~HeadA_142602250(); };
struct HeadB_142602250 { virtual ~HeadB_142602250(); };
struct Src1_142602250 : HeadA_142602250, HeadB_142602250 {};

struct TailA_142602250 { virtual ~TailA_142602250(); void* pad; };
struct TailB_142602250 { virtual ~TailB_142602250(); };
struct Src2_142602250 : TailA_142602250, TailB_142602250 {};
struct Src2_142602250x : TailA_142602250 {};

struct Obj_FUN_142659380 {
    char data[0x5b8];
    Obj_FUN_142659380(void* a, HeadB_142602250* b, void* c, uint8_t d, uint32_t e, TailB_142602250* f, void* g, void* h);
    static void* operator new(size_t, void* p) { return p; }
};

Obj_FUN_142659380* impl_Memory_New_9(void* a, Src1_142602250** b, void* c, uint8_t* d, uint32_t* e, Src2_142602250* f, void* g, void* h)
{
    return new (impl_Memory_s_allocator(sizeof(Obj_FUN_142659380))) Obj_FUN_142659380(a, *b, c, *d, *e, f, g, h);
}
}   // namespace f4m_1426020b0

// @f4 0x142602170
// ??$New@VExternalAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBUExternalAuthInfo@2@AEBU52@W4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@V
namespace f4m_142602180 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_142658ff0 { public: _FUN_142658ff0(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_142658ff0* impl_Memory_New_10(void* first,ContextA* const& second,void* third,void* fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(impl_Memory_s_allocator(0x5b8)) _FUN_142658ff0(first,static_cast<InterfaceA*>(second),third,fourth,fifth,static_cast<InterfaceB*>(sixth),seventh,eighth);
}
}   // namespace f4m_142602180

// @f4 0x142602240
// ??$New@VExternalAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBUExternalAuthInfo@2@_NW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccou
namespace f4m_142602250 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct HeadA_142602250 { virtual ~HeadA_142602250(); };
struct HeadB_142602250 { virtual ~HeadB_142602250(); };
struct Src1_142602250 : HeadA_142602250, HeadB_142602250 {};

struct TailA_142602250 { virtual ~TailA_142602250(); void* pad; };
struct TailB_142602250 { virtual ~TailB_142602250(); };
struct Src2_142602250 : TailA_142602250, TailB_142602250 {};
struct Src2_142602250x : TailA_142602250 {};

struct Obj_FUN_142659380 {
    char data[0x5b8];
    Obj_FUN_142659380(void* a, HeadB_142602250* b, void* c, uint8_t d, uint32_t e, TailB_142602250* f, void* g, void* h);
    static void* operator new(size_t, void* p) { return p; }
};

Obj_FUN_142659380* impl_Memory_New_11(void* a, Src1_142602250** b, void* c, uint8_t* d, uint32_t* e, Src2_142602250* f, void* g, void* h)
{
    return new (impl_Memory_s_allocator(sizeof(Obj_FUN_142659380))) Obj_FUN_142659380(a, *b, c, *d, *e, f, g, h);
}
}   // namespace f4m_142602250

// @f4 0x142602310
// ??$New@VExternalServiceRetrieveAccountRequest@bnet@@VGlobalInfo@2@PEBDAEAW4AuthScheme@2@AEAV?$ArrayView@PEBD@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAlloc
namespace f4m_142602320 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct Payload { unsigned __int64 low,high; };
class _FUN_142665120 { public: _FUN_142665120(void*,void*,unsigned int,Payload,void*); };
_FUN_142665120* impl_Memory_New_12(void* first,void* const& second,const unsigned int& third,const Payload& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_142665120(first,second,third,fourth,fifth);
}
}   // namespace f4m_142602320

// @f4 0x1426023a0
// ??$New@VGameAccountExternalAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBUExternalAuthInfo@2@W4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bne
namespace f4m_1426023b0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_14266c650 { public: _FUN_14266c650(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_14266c650* impl_Memory_New_13(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(impl_Memory_s_allocator(0x5b0)) _FUN_14266c650(first,static_cast<InterfaceA*>(second),third,fourth,static_cast<InterfaceB*>(fifth),sixth,seventh);
}
}   // namespace f4m_1426023b0

// @f4 0x142602460
// ??$New@VGameAccountExternalLinkConflictResolveFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBVUser@2@AEBV52@W4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bne
namespace f4m_142602470 {
extern "C" {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn impl_Memory_s_allocator;
}

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_GameAccountExternalLinkConflictResolveFlow_ctor {
// bnet::GameAccountExternalLinkFlow  // src: PDB 1.10.155
struct GameAccountExternalLinkFlow {
    char storage[0x180];
    GameAccountExternalLinkFlow(void* globalInfo, void* provider, void* user,
                                void* authInfo, int platform, void* network,
                                void* completion, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::GameAccountExternalLinkFlow, ...>  // src: PDB 1.10.155
void* impl_Memory_New_14(void* globalInfo, void** providerRef, void* user,
                    void* authInfo, int* platformRef, void* network,
                    void* completion, void* callback)
{
    void* provider = nullptr;
    void* memory;
    memory = (void*)impl_Memory_s_allocator(0x180);
    return new (memory) bnet_GameAccountExternalLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow(
        globalInfo,
        *providerRef != nullptr ? (char*)*providerRef + 8 : provider,
        user, authInfo, *platformRef,
        network != nullptr ? (char*)network + 0x10 : provider,
        completion, callback);
}
}   // namespace f4m_142602470

// @f4 0x142602530
// ??$New@VGameAccountExternalLinkFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBVUser@2@AEBUExternalAuthInfo@2@W4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bn
namespace f4m_142602540 {
extern "C" {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn impl_Memory_s_allocator;
}

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_GameAccountExternalLinkFlow_ctor {
// bnet::GameAccountExternalLinkFlow  // src: PDB 1.10.155
struct GameAccountExternalLinkFlow {
    char storage[0x180];
    GameAccountExternalLinkFlow(void* globalInfo, void* provider, void* user,
                                void* authInfo, int platform, void* network,
                                void* completion, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::GameAccountExternalLinkFlow, ...>  // src: PDB 1.10.155
void* impl_Memory_New_15(void* globalInfo, void** providerRef, void* user,
                    void* authInfo, int* platformRef, void* network,
                    void* completion, void* callback)
{
    void* provider = nullptr;
    void* memory;
    memory = (void*)impl_Memory_s_allocator(0x180);
    return new (memory) bnet_GameAccountExternalLinkFlow_ctor::GameAccountExternalLinkFlow(
        globalInfo,
        *providerRef != nullptr ? (char*)*providerRef + 8 : provider,
        user, authInfo, *platformRef,
        network != nullptr ? (char*)network + 0x10 : provider,
        completion, callback);
}
}   // namespace f4m_142602540

// @f4 0x142602600
// ??$New@VGameAccountGameCodeAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEAPEBDW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthe
namespace f4m_142602610 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction impl_Memory_s_allocator;   // the library's allocation hook

struct Context_FUN_142602610;
struct Handle_FUN_142602610;

struct HeadA_FUN_142602610 { uint64_t head; };
struct InterfaceA_FUN_142602610 { void* p; };
struct OwnerA_FUN_142602610 : HeadA_FUN_142602610, InterfaceA_FUN_142602610 {};

struct HeadB_FUN_142602610 { uint64_t head[2]; };
struct InterfaceB_FUN_142602610 { void* p; };
struct OwnerB_FUN_142602610 : HeadB_FUN_142602610, InterfaceB_FUN_142602610 {};

// A library object built through the library's allocation hook.
class Instance_FUN_14266e0a0 {
public:
	Instance_FUN_14266e0a0(Context_FUN_142602610* context, InterfaceA_FUN_142602610* a, Handle_FUN_142602610* handle, int id,
		InterfaceB_FUN_142602610* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_FUN_14266e0a0* impl_Memory_New_16(Context_FUN_142602610* context, OwnerA_FUN_142602610* const& owner, Handle_FUN_142602610* const& handle,
	const int& id, OwnerB_FUN_142602610* other, void* user0, void* user1)
{
	return new (impl_Memory_s_allocator(sizeof(Instance_FUN_14266e0a0))) Instance_FUN_14266e0a0(context, owner, handle, id, other, user0, user1);
}
}   // namespace f4m_142602610

// @f4 0x1426026c0
// ??$New@VGameAccountLinkConflictResolveFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBVUser@2@AEBV52@W4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAcco
namespace f4m_1426026d0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// src: reasoned from f4blk_142600000_o2 staging obj (sibling 0x142602e50)
namespace bnet_GameAccountLinkConflictResolveFlow_ctor {
struct Obj {
    Obj(void* a1, void* p2, void* p3, void* p4, unsigned int p5, void* p6, void* p7, void* p8);
};
}

void* impl_Memory_New_17(void* a1, void** a2, void* a3, void* a4,
                    unsigned int* a5, void* a6, void* a7, void* a8)
{
    return new (impl_Memory_s_allocator(0x180)) bnet_GameAccountLinkConflictResolveFlow_ctor::Obj(
        a1,
        *a2 ? (char*)*a2 + 8 : 0,
        a3,
        a4,
        *a5,
        a6 ? (char*)a6 + 0x10 : 0,
        a7,
        a8);
}
}   // namespace f4m_1426026d0

// @f4 0x142602790
// ??$New@VGameAccountLinkFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBVUser@2@AEBW4AuthScheme@2@AEAPEBDW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VA
namespace f4m_1426027a0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_142668cb0 { public: _FUN_142668cb0(void*,InterfaceA*,void*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_142668cb0* impl_Memory_New_18(void* first,ContextA* const& second,void* third,void* fourth,void* const& fifth,const unsigned int& sixth,ContextB* seventh,void* eighth,void* ninth) {
 return new(impl_Memory_s_allocator(0x180)) _FUN_142668cb0(first,static_cast<InterfaceA*>(second),third,fourth,fifth,sixth,static_cast<InterfaceB*>(seventh),eighth,ninth);
}
}   // namespace f4m_1426027a0

// @f4 0x142602870
// ??$New@VGameAccountUserCredentialsAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEAPEBDAEAPEBDW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@
namespace f4m_142602880 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_14266b190 { public: _FUN_14266b190(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_14266b190* impl_Memory_New_19(void* first,ContextA* const& second,void* const& third,void* const& fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(impl_Memory_s_allocator(0x180)) _FUN_14266b190(first,static_cast<InterfaceA*>(second),third,fourth,fifth,static_cast<InterfaceB*>(sixth),seventh,eighth);
}
}   // namespace f4m_142602880

// @f4 0x142602940
// ??$New@VGameCodeAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEAPEBDW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationSt
namespace f4m_142602950 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction impl_Memory_s_allocator;   // the library's allocation hook

struct Context_FUN_142602950;
struct Handle_FUN_142602950;

struct HeadA_FUN_142602950 { uint64_t head; };
struct InterfaceA_FUN_142602950 { void* p; };
struct OwnerA_FUN_142602950 : HeadA_FUN_142602950, InterfaceA_FUN_142602950 {};

struct HeadB_FUN_142602950 { uint64_t head[2]; };
struct InterfaceB_FUN_142602950 { void* p; };
struct OwnerB_FUN_142602950 : HeadB_FUN_142602950, InterfaceB_FUN_142602950 {};

// A library object built through the library's allocation hook.
class Instance_FUN_14265a790 {
public:
	Instance_FUN_14265a790(Context_FUN_142602950* context, InterfaceA_FUN_142602950* a, Handle_FUN_142602950* handle, int id,
		InterfaceB_FUN_142602950* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_FUN_14265a790* impl_Memory_New_20(Context_FUN_142602950* context, OwnerA_FUN_142602950* const& owner, Handle_FUN_142602950* const& handle,
	const int& id, OwnerB_FUN_142602950* other, void* user0, void* user1)
{
	return new (impl_Memory_s_allocator(sizeof(Instance_FUN_14265a790))) Instance_FUN_14265a790(context, owner, handle, id, other, user0, user1);
}
}   // namespace f4m_142602950

// @f4 0x142602a00
// ??$New@VIsAccountLinkableRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEAW4AuthScheme@2@W4Platform@2@AEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVIsAccountLinkableRequest@2@$$QEAVGl
namespace f4m_142602a10 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_142656110 { public: _FUN_142656110(void*,void*,int,int,void*); };
_FUN_142656110* impl_Memory_New_21(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_142656110(first,second,third,fourth,fifth);
}
}   // namespace f4m_142602a10

// @f4 0x142602a90
// ??$New@VNewGameSessionFlow@bnet@@VGlobalInfo@2@AEAPEBDVOnOperationCompleted@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVNewGameSessionFlow@2@$$QEAVGlobalInf
namespace f4m_142602aa0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14266f5f0 { public: _FUN_14266f5f0(void*,void*,void*,void*); };
_FUN_14266f5f0* impl_Memory_New_22(void* first,void* const& second,void* third,void* fourth) {
 return new(impl_Memory_s_allocator(0x168)) _FUN_14266f5f0(first,second,third,fourth);
}
}   // namespace f4m_142602aa0

// @f4 0x142602b10
// ??$New@VRecoverPasswordRequest@bnet@@VGlobalInfo@2@AEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVRecoverPasswordRequest@2@$$QEAVGlobalInfo@2@AEAPEBDAEBV?
namespace f4m_142602b20 {
namespace bnet { class RecoverPasswordRequest {
public:
    RecoverPasswordRequest(char const *, char const *, char const *);
}; }
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and RecoverPasswordRequest constructor
bnet::RecoverPasswordRequest* CreateRecoverPasswordRequest(char const * first, char const * const& second, char const * third) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) bnet::RecoverPasswordRequest(first, second, third);
}
}   // namespace f4m_142602b20

// @f4 0x142602b80
// ??$New@VRecoverUsernameRequest@bnet@@VGlobalInfo@2@AEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVRecoverUsernameRequest@2@$$QEAVGlobalInfo@2@AEAPEBDAEBV?
namespace f4m_142602b90 {
extern void* (*impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_RecoverUsernameRequest_ctor
struct Obj_FUN_14265eb00 {
	char data[0x22668];
	Obj_FUN_14265eb00(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_14265eb00* impl_Memory_New_23(void* a, void** b, void* c)
{
	return new (impl_Memory_s_allocator(sizeof(Obj_FUN_14265eb00))) Obj_FUN_14265eb00(a, *b, c);
}
}   // namespace f4m_142602b90

// @f4 0x142602bf0
// ??$New@VResendVerificationRequest@bnet@@VGlobalInfo@2@AEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVResendVerificationRequest@2@$$QEAVGlobalInfo@2@AEAPEB
namespace f4m_142602c00 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    class Session;
    class ResendVerificationCallback;

    // src: symbol map (bnet::ResendVerificationRequest constructor)
    class ResendVerificationRequest
    {
    public:
        ResendVerificationRequest(const Session* apSession, const char* apEmail, const ResendVerificationCallback& arCallback);

        char data[0x22668];
    };
}

// src: reasoned name, twin of CreateRecoverPasswordRequest (0x142602b20): allocates a Bethesda.net
// "resend verification e-mail" request through the bnet allocation hook.
bnet::ResendVerificationRequest* CreateResendVerificationRequest(const bnet::Session* apSession, const char* const& arEmail,
    const bnet::ResendVerificationCallback& arCallback)
{
    return new (impl_Memory_s_allocator(sizeof(bnet::ResendVerificationRequest)))
        bnet::ResendVerificationRequest(apSession, arEmail, arCallback);
}
}   // namespace f4m_142602c00

// @f4 0x142602c60
// ??$New@VRetrieveExternalAccountJob@bnet@@VGlobalInfo@2@AEBUExternalAuthInfo@2@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl
namespace f4m_142602c70 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Obj_FUN_1426619e0
{
public:
    Obj_FUN_1426619e0(void* a, void* b, void* c, void* d);
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) throw() {}
    char pad[0x1c0];
};

Obj_FUN_1426619e0* impl_Memory_New_24(void* a, void* b, void* c, void* d)
{
    return new (impl_Memory_s_allocator(sizeof(Obj_FUN_1426619e0))) Obj_FUN_1426619e0(a, b, c, d);
}
}   // namespace f4m_142602c70

// @f4 0x142602ce0
// ??$New@VSessionAnonymousCreateFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Memory@_i
namespace f4m_142602cf0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_142654c40 { public: _FUN_142654c40(void*,InterfaceA*,InterfaceB*,void*,void*); };
_FUN_142654c40* impl_Memory_New_25(void* first,ContextA* const& second,ContextB* third,void* fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x180)) _FUN_142654c40(first,static_cast<InterfaceA*>(second),static_cast<InterfaceB*>(third),fourth,fifth);
}
}   // namespace f4m_142602cf0

// @f4 0x142602d80
// ??$New@VSessionQuickCreateFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEBVAccountQuickCreationInfo@2@W4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAcc
namespace f4m_142602d90 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_142655650 { public: _FUN_142655650(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_142655650* impl_Memory_New_26(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(impl_Memory_s_allocator(0x180)) _FUN_142655650(first,static_cast<InterfaceA*>(second),third,fourth,static_cast<InterfaceB*>(fifth),sixth,seventh);
}
}   // namespace f4m_142602d90

// @f4 0x142602e40
// ??$New@VSessionResumeFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEAPEBDW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2
namespace f4m_142602e50 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// src: reasoned from f4blk_142600000_o2 staging obj
namespace bnet_SessionResumeFlow_ctor {
struct Obj {
    Obj(void* a1, void* p2, void* p3, unsigned int v4, void* p5, void* a6, void* a7);
};
}

void* impl_Memory_New_27(void* a1, void** a2, void** a3, unsigned int* a4, void* a5, void* a6, void* a7)
{
    return new (impl_Memory_s_allocator(0x180)) bnet_SessionResumeFlow_ctor::Obj(
        a1,
        *a2 ? (char*)*a2 + 8 : 0,
        *a3,
        *a4,
        a5 ? (char*)a5 + 0x10 : 0,
        a6,
        a7);
}
}   // namespace f4m_142602e50

// @f4 0x142602f00
// ??$New@VSessionValidateRequest@bnet@@PEBDVGlobalInfo@2@AEBV?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVSessionValidateRequest@2@$$QEAPE
namespace f4m_142602f10 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_14265f520 { public: _FUN_14265f520(void*,void*,void*); };
_FUN_14265f520* impl_Memory_New_28(void* const& first,void* second,void* third) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_14265f520(first,second,third);
}
}   // namespace f4m_142602f10

// @f4 0x142602f70
// ??$New@VTwitchAccountInfoRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVTwitchAccountInfoRequ
namespace f4m_142602f80 {
extern void* (*impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_TwitchAccountInfoRequest_ctor
struct Obj_FUN_14265db00 {
	char data[0x22668];
	Obj_FUN_14265db00(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_14265db00* impl_Memory_New_29(void* a, void* b, void* c)
{
	return new (impl_Memory_s_allocator(sizeof(Obj_FUN_14265db00))) Obj_FUN_14265db00(a, b, c);
}
}   // namespace f4m_142602f80

// @f4 0x142602fe0
// ??$New@VUnlinkAccountFlow@bnet@@VGlobalInfo@2@AEBVUser@2@AEBW4AuthScheme@2@AEAPEBDVOnOperationCompleted@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUnlinkAc
namespace f4m_142602ff0 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_14265b980
{
public:
    Object_FUN_14265b980(void* a, void* b, void* c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x170];
};

Object_FUN_14265b980* impl_Memory_New_30(void* a, void* b, void* c, void** d, void* e, void* f)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_14265b980))) Object_FUN_14265b980(a, b, c, *d, e, f);
}
}   // namespace f4m_142602ff0

// @f4 0x142603080
// ??$New@VUnlinkAccountFlow@bnet@@VGlobalInfo@2@AEBVUser@2@AEBW4AuthScheme@2@AEAW4SecretQuestion@2@AEAPEBDVOnOperationCompleted@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_imp
namespace f4m_142603090 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14265bbf0 { public: _FUN_14265bbf0(void*,void*,void*,unsigned int,void*,void*,void*); };
_FUN_14265bbf0* impl_Memory_New_31(void* first,void* second,void* third,const unsigned int& fourth,void* const& fifth,void* sixth,void* seventh) {
 return new(impl_Memory_s_allocator(0x170)) _FUN_14265bbf0(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace f4m_142603090

// @f4 0x142603130
// ??$New@VUserCredentialsAuthenticationFlow@bnet@@VGlobalInfo@2@PEAVNetwork@2@AEAPEBDAEAPEBDW4Platform@2@AEAV42@VOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAu
namespace f4m_142603140 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_1426572a0 { public: _FUN_1426572a0(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_1426572a0* impl_Memory_New_32(void* first,ContextA* const& second,void* const& third,void* const& fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(impl_Memory_s_allocator(0x180)) _FUN_1426572a0(first,static_cast<InterfaceA*>(second),third,fourth,fifth,static_cast<InterfaceB*>(sixth),seventh,eighth);
}
}   // namespace f4m_142603140

// @f4 0x142603200
// ??$New@VUsernameValidationRequest@bnet@@VGlobalInfo@2@AEAPEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUsernameValidationRequest@2@$$QEAVGlobalInfo@2@AEAPEBDAEBV?$Callback@
namespace f4m_142603210 {
extern void* (*impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_UsernameValidationRequest_ctor
struct Obj_FUN_14265cb70 {
	char data[0x22668];
	Obj_FUN_14265cb70(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_14265cb70* impl_Memory_New_33(void* a, void** b, void* c)
{
	return new (impl_Memory_s_allocator(sizeof(Obj_FUN_14265cb70))) Obj_FUN_14265cb70(a, *b, c);
}
}   // namespace f4m_142603210

// @f4 0x142603270
// ??$New@VVerifyFingerprintRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEAPEBDAEAPEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVVerifyFingerprintRequest@2@$$QEAVGlobalInfo@2@AEBVUs
namespace f4m_142603280 {
extern void* (*impl_Memory_s_allocator)(size_t);
void operator delete(void*, void*) {}

namespace bnet_VerifyFingerprintRequest_ctor {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }


    RequestObject(void* context, void* endpoint, void* firstHandle, void* secondHandle, void* userData);
};
}

bnet_VerifyFingerprintRequest_ctor::RequestObject* impl_Memory_New_34(
    void* context,
    void* endpoint,
    void* const* firstHandle,
    void* const* secondHandle,
    void* userData) {
    void* memory = impl_Memory_s_allocator(sizeof(bnet_VerifyFingerprintRequest_ctor::RequestObject));
    return new (memory) bnet_VerifyFingerprintRequest_ctor::RequestObject(context, endpoint, *firstHandle, *secondHandle, userData);
}
}   // namespace f4m_142603280

// @f4 0x142603300
// ??$New@VVerifyFingerprintRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEAPEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVVerifyFingerprintRequest@2@$$QEAVGlobalInfo@2@AEBVUser@2@AE
namespace f4m_142603310 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_VerifyFingerprintRequest_ctor_2 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// impl_Memory_New_35: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* impl_Memory_New_35(void* a, void* b, void** c, void* d)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet_VerifyFingerprintRequest_ctor_2::Obj(a, b, *c, d);
}
}   // namespace f4m_142603310

// @f4 0x142603380
// ??$New@VVerifyLinkRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEBW4AuthScheme@2@AEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVVerifyLinkRequest@2@$$QEAVGlobalInfo@2@AEBVUser@2@AEBW4
namespace f4m_142603390 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_14265d340
{
public:
    Object_FUN_14265d340(void* a, void* b, void* c, void* d);

    char data[0x22670];
};

Object_FUN_14265d340* impl_Memory_New_36(void* a, void* b, void* c, void* d)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_14265d340))) Object_FUN_14265d340(a, b, c, d);
}
}   // namespace f4m_142603390

// @f4 0x1426035f0
// ??1?$UniquePtr@VAnonymousAuthenticationFlow@bnet@@@bnet@@QEAA@XZ
namespace f4m_142603600 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603600

// @f4 0x142603630
// ??1?$UniquePtr@VExternalServiceRetrieveAccountRequest@bnet@@@bnet@@QEAA@XZ
namespace f4m_142603640 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603640

// @f4 0x142603670
// ??1?$UniquePtr@VGameAccountExternalLinkConflictResolveFlow@bnet@@@bnet@@QEAA@XZ
namespace f4m_142603680 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603680

// @f4 0x1426036b0
// ??1?$UniquePtr@VGameAccountExternalLinkFlow@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426036c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426036c0

// @f4 0x1426036f0
// ??1?$UniquePtr@VGameAccountGameCodeAuthenticationFlow@bnet@@@bnet@@QEAA@XZ
namespace f4m_142603700 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_5(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603700

// @f4 0x142603730
// ??1?$UniquePtr@VGameAccountLinkConflictResolveFlow@bnet@@@bnet@@QEAA@XZ
namespace f4m_142603740 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_6(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603740

// @f4 0x142603770
// ??1?$UniquePtr@VGameAccountLinkFlow@bnet@@@bnet@@QEAA@XZ
namespace f4m_142603780 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_7(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603780

// @f4 0x1426037b0
// ??1?$UniquePtr@VGameCodeAuthenticationFlow@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426037c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_8(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426037c0

// @f4 0x1426037f0
// ??1?$UniquePtr@VRetrieveExternalAccountJob@bnet@@@bnet@@QEAA@XZ
namespace f4m_142603800 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_9(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603800

// @f4 0x142603830
// ??1?$UniquePtr@VSessionValidateRequest@bnet@@@bnet@@QEAA@XZ
namespace f4m_142603840 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603840

// @f4 0x142603870
// ?AddFingerprint@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142603880 {
// src: RTTI AddFingerprintRequest in 0x142603880
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class AddFingerprintRequest_FUN_142655e30
    {
    public:
        AddFingerprintRequest_FUN_142655e30(const GlobalInfo& globalInfo, const char* fingerprint,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        AddFingerprintRequest_FUN_142655e30* request;
        void (*destroy)(AddFingerprintRequest_FUN_142655e30* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(AddFingerprintRequest_FUN_142655e30* request);

    AsyncOperationProxy bnet_Account_AddFingerprint(const char* fingerprint, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(AddFingerprintRequest_FUN_142655e30::RequestStorageSize))
                AddFingerprintRequest_FUN_142655e30(globalInfo, fingerprint, callback)));
    }
}
}   // namespace f4m_142603880

// @f4 0x142603920
// ?AnonymousAccountAuthenticate@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Z
namespace f4m_142603930 {
// bnet::Account::AnonymousAccountAuthenticate -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_AnonymousAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow;
}
using bnet_AnonymousAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_AnonymousAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_AnonymousAuthenticationFlow_ctor
using bnet_AnonymousAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> impl_UniquePtrFactory_Create(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy AnonymousAccountAuthenticate(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::AnonymousAccountAuthenticate(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (impl_Memory_s_allocator(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = impl_UniquePtrFactory_Create(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142603930

// @f4 0x142603a60
// ?AnonymousCreate@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Z
namespace f4m_142603a70 {
extern void* (*impl_Memory_s_allocator)(size_t uiSize);

// src: RTTI. The operation a Handle refers to: the AsyncOperation base of a flow, at +0x120 of a
// SessionAnonymousCreateFlow (inside its Observable<AsyncOperation, BNetError> base). Handle's constructor links
// itself in at +0x10 and takes a reference through +0x18 (bnet_AsyncOperationProxy_ctor).
struct Source
{
    void* pVTable;
    void* unk08;
    void* pFirstHandle;
    void* unk18;
    std::aligned_storage<0x40, 8>::type unk20;
};

// src: the constructor the game binds to Handle::Handle(Source*) (bnet_AsyncOperationProxy_ctor); 0x20 bytes
struct Handle
{
    Source* pSource;
    void* unk08;
    void* unk10;
    void* unk18;

    Handle(Source* apSource);
    ~Handle();
};

namespace bnet
{
class Job;

// src: reasoned from impl_UniquePtrFactory_Create_12 and the deleter it installs (impl_Memory_Deleter_11): the owning pointer a job queue
// takes, {object, deleter}
template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other);
    ~UniquePtr();

private:
    UniquePtr(const UniquePtr& other);

    T* object;
    void (*destroy)(T*);
};

// src: RTTI
template <class T>
class IDispenser
{
public:
    virtual T* Take() = 0;
};

// src: the name in the flow's constructor signature (??0SessionAnonymousCreateFlow@bnet@@QEAA@PEAVSession@1@PEAUCredentials@1@...):
// the constructor (bnet_SessionAnonymousCreateFlow_ctor) calls its first slot with 2 and tests the result. Reasoned: the connection provider
// the network hands out derives from it, so its subobject converts to Credentials* without code.
struct Credentials
{
    virtual bool HasConnection(int eConnection);
};

// src: RTTI (bnet::Network's base at +8); that it derives from Credentials is reasoned, see Credentials
class IHttpConnectionProvider : public Credentials
{
public:
    virtual ~IHttpConnectionProvider();
};

// src: RTTI
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<Job> job); // src: reasoned from the ownership transfer
};

// src: RTTI: IDispenser<Job> at +0 and IHttpConnectionProvider at +8; the constructor bnet_Network_ctor builds the
// queue of finished callbacks (ProducerConsumerQueue<UniquePtr<BaseCallback>, ThreadSafe>) at +0x3b0
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    // Q14: the IJobCollection subobject of bnet::Network (RTTI) is modelled as a member: a call through it then
    // reads its vtable from +0x10 directly, as the original does
    IJobCollection jobs;
    std::aligned_storage<0x3b0 - 0x18, 8>::type unk18;
    void* m_callbackQueue;
};

// src: RTTI: the primary base of every flow; 0x18 bytes, the flow's IJobCollection base follows at +0x18
class Job
{
public:
    virtual ~Job();

    void* unk08;
    void* unk10;
};

// src: reasoned: only its address is taken (the flow's constructor passes it on), layout unknown
class Session
{
};

// src: RTTI: Job at +0, IJobCollection at +0x18, the AsyncOperation base at +0x120; 0x180 bytes
class SessionAnonymousCreateFlow : public Job, public IJobCollection
{
public:
    SessionAnonymousCreateFlow(Session* apSession, Credentials* apCredentials, void* apJobs, void* apCompleted,
        void* apCallback);

    std::aligned_storage<0x100, 8>::type unk020;
    Source unk120;
};

UniquePtr<Job> impl_UniquePtrFactory_Create_12(Job* apJob);
}

extern bnet::Network* bnet_g_bnet;

// src: reasoned: creates the job that opens an anonymous session, queues it on the network and returns a
// handle to its operation
Handle bnet_Account_AnonymousCreate(void* pCallback)
{
    using namespace bnet;

    Session session;
    Network* pNetwork = bnet_g_bnet;
    // Q14: a second read of the global for the queue argument: with two distinct conditions the compiler lays
    // the two null checks out as separate blocks sharing one test, as the original does
    Network* pQueue = bnet_g_bnet;
    void* pCompleted = &pNetwork->m_callbackQueue;
    SessionAnonymousCreateFlow* pFlow = new (impl_Memory_s_allocator(sizeof(SessionAnonymousCreateFlow)))
        SessionAnonymousCreateFlow(&session, pNetwork ? static_cast<Credentials*>(pNetwork) : nullptr,
            pQueue ? &pQueue->jobs : nullptr, &pCompleted, pCallback);

    Network* pJobs = bnet_g_bnet;
    pJobs->GetJobs().Submit(impl_UniquePtrFactory_Create_12(pFlow));
    return Handle(pFlow ? &pFlow->unk120 : nullptr);
}
}   // namespace f4m_142603a70

// @f4 0x142603b40
// ?AnonymousUpgradeToQuick@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBVAccountQuickCreationInfo@2@AEBV?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpRe
namespace f4m_142603b50 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_AccountUpgradeAnonymousToQuickRequest_ctor
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_AccountUpgradeAnonymousToQuickRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create_11
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create_11::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_AnonymousUpgradeToQuick(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_142603b50

// @f4 0x142603c00
// ?CheckEmail@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142603c10 {
// src: RTTI CheckEmailRequest in 0x142603c10
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class CheckEmailRequest_FUN_14265e700
    {
    public:
        CheckEmailRequest_FUN_14265e700(const GlobalInfo& globalInfo, const char* email,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        CheckEmailRequest_FUN_14265e700* request;
        void (*destroy)(CheckEmailRequest_FUN_14265e700* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(CheckEmailRequest_FUN_14265e700* request);

    AsyncOperationProxy bnet_Account_CheckEmail(const char* email, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(CheckEmailRequest_FUN_14265e700::RequestStorageSize))
                CheckEmailRequest_FUN_14265e700(globalInfo, email, callback)));
    }
}
}   // namespace f4m_142603c10

// @f4 0x142603dc0
// ?Delete@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142603dd0 {
// src: RTTI AccountDeletionRequest in 0x142603dd0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class AccountDeletionRequest_FUN_142655b60
    {
    public:
        AccountDeletionRequest_FUN_142655b60(const GlobalInfo& globalInfo, const char* account,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        AccountDeletionRequest_FUN_142655b60* request;
        void (*destroy)(AccountDeletionRequest_FUN_142655b60* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(AccountDeletionRequest_FUN_142655b60* request);

    AsyncOperationProxy bnet_Account_Delete(const char* account, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(AccountDeletionRequest_FUN_142655b60::RequestStorageSize))
                AccountDeletionRequest_FUN_142655b60(globalInfo, account, callback)));
    }
}
}   // namespace f4m_142603dd0

// @f4 0x1426043d0
// ?GameAccountExternalLink@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBUExternalAuthInfo@2@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Z
namespace f4m_1426043e0 {
// bnet::Account::GameAccountExternalLink -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountExternalLinkFlow_ctor {
class GameAccountExternalLinkFlow;
}
using bnet_GameAccountExternalLinkFlow_ctor::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountExternalLinkFlow_ctor {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountExternalLinkFlow_ctor
using bnet_GameAccountExternalLinkFlow_ctor::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> impl_UniquePtrFactory_Create_4(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy GameAccountExternalLink(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::GameAccountExternalLink(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (impl_Memory_s_allocator(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = impl_UniquePtrFactory_Create_4(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_1426043e0

// @f4 0x142604520
// ?GameAccountExternalLinkConflictResolve@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@0AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Z
namespace f4m_142604530 {
// bnet::Account::bnet_Account_GameAccountExternalLinkConflictResolve -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountExternalLinkConflictResolveFlow_ctor {
class GameAccountExternalLinkFlow;
}
using bnet_GameAccountExternalLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountExternalLinkConflictResolveFlow_ctor {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountExternalLinkConflictResolveFlow_ctor
using bnet_GameAccountExternalLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> impl_UniquePtrFactory_Create_3(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy bnet_Account_GameAccountExternalLinkConflictResolve(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::bnet_Account_GameAccountExternalLinkConflictResolve(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (impl_Memory_s_allocator(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = impl_UniquePtrFactory_Create_3(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142604530

// @f4 0x142604670
// ?GameAccountGameCodeAuthenticate@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Z
namespace f4m_142604680 {
// bnet::Account::bnet_Account_GameAccountGameCodeAuthenticate -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountGameCodeAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow;
}
using bnet_GameAccountGameCodeAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountGameCodeAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountGameCodeAuthenticationFlow_ctor
using bnet_GameAccountGameCodeAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> impl_UniquePtrFactory_Create_5(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy bnet_Account_GameAccountGameCodeAuthenticate(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::bnet_Account_GameAccountGameCodeAuthenticate(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (impl_Memory_s_allocator(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = impl_UniquePtrFactory_Create_5(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142604680

// @f4 0x1426047b0
// ?GameAccountLink@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBW4AuthScheme@2@PEBDAEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Z
namespace f4m_1426047c0 {
// bnet::Account::GameAccountExternalLink -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountLinkFlow_ctor {
class GameAccountExternalLinkExtraFlow;
}
using bnet_GameAccountLinkFlow_ctor::GameAccountExternalLinkExtraFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkExtraFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow this overload starts (constructor 0x142668cb0, not in the shared symbol map): the sibling's flow
// arguments plus one extra after the authentication info. The class sits in a scope named with that address
// placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountLinkFlow_ctor {
class GameAccountExternalLinkExtraFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkExtraFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                     const ExternalAuthInfo& auth, const void* extra, Platform platform,
                                     IJobCollection& jobs, const OnOperationCompleted& done,
                                     const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountLinkFlow_ctor
using bnet_GameAccountLinkFlow_ctor::GameAccountExternalLinkExtraFlow;

// _impl::UniquePtrFactory::Create<...> for that flow (not in the shared symbol map)
UniquePtr<GameAccountExternalLinkExtraFlow> impl_UniquePtrFactory_Create_7(GameAccountExternalLinkExtraFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy bnet_Account_GameAccountLink(
        const User& user, const ExternalAuthInfo& auth, const void* extra,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


// bnet_Account_GameAccountLink: the Account::GameAccountExternalLink overload (sibling 0x142604920) that passes one extra argument
// through to its flow.
bnet::AsyncOperationProxy bnet::Account::bnet_Account_GameAccountLink(
    const User& user, const ExternalAuthInfo& auth, const void* extra,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkExtraFlow* flow = new (impl_Memory_s_allocator(sizeof(GameAccountExternalLinkExtraFlow))) GameAccountExternalLinkExtraFlow(gi, service ? &service->m_http : 0, user, auth, extra, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkExtraFlow> owned = impl_UniquePtrFactory_Create_7(flow);
    GameAccountExternalLinkExtraFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkExtraFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_1426047c0

// @f4 0x142604910
// ?GameAccountLinkConflictResolve@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@0AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Z
namespace f4m_142604920 {
// bnet::Account::bnet_Account_GameAccountLinkConflictResolve -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountLinkConflictResolveFlow_ctor {
class GameAccountExternalLinkFlow;
}
using bnet_GameAccountLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountLinkConflictResolveFlow_ctor {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountLinkConflictResolveFlow_ctor
using bnet_GameAccountLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> impl_UniquePtrFactory_Create_6(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy bnet_Account_GameAccountLinkConflictResolve(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::bnet_Account_GameAccountLinkConflictResolve(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (impl_Memory_s_allocator(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = impl_UniquePtrFactory_Create_6(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142604920

// @f4 0x142604a60
// ?GameCodeAuthenticate@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@Z
namespace f4m_142604a70 {
// bnet::Account::bnet_Account_GameCodeAuthenticate -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameCodeAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow;
}
using bnet_GameCodeAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameCodeAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameCodeAuthenticationFlow_ctor
using bnet_GameCodeAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> impl_UniquePtrFactory_Create_8(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy bnet_Account_GameCodeAuthenticate(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::bnet_Account_GameCodeAuthenticate(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (impl_Memory_s_allocator(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = impl_UniquePtrFactory_Create_8(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142604a70

// @f4 0x142604ba0
// ?GetAccountInfo@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@VAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_142604bb0 {
// src: RTTI AccountInfoRequest in 0x142604bb0
struct CbBase_1426603d0;

namespace bnet
{
    struct GlobalInfo
    {
    };

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class AccountInfoRequest
    {
    public:
        AccountInfoRequest(const void* globalInfo, void* requestData,
            const CbBase_1426603d0& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        AccountInfoRequest* request;
        void (*destroy)(AccountInfoRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(AccountInfoRequest* request);

    AsyncOperationProxy bnet_Account_GetAccountInfo(void* requestData, const CbBase_1426603d0& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(AccountInfoRequest::RequestStorageSize))
                AccountInfoRequest(&globalInfo, requestData, callback)));
    }
}
}   // namespace f4m_142604bb0

// @f4 0x142604c50
// ?GetTwitchInfo@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_142604c60 {
// src: RTTI TwitchAccountInfoRequest in 0x142604c60
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class TwitchAccountInfoRequest_FUN_14265db00
    {
    public:
        TwitchAccountInfoRequest_FUN_14265db00(const GlobalInfo& globalInfo, const char* account,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        TwitchAccountInfoRequest_FUN_14265db00* request;
        void (*destroy)(TwitchAccountInfoRequest_FUN_14265db00* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(TwitchAccountInfoRequest_FUN_14265db00* request);

    AsyncOperationProxy bnet_Account_GetTwitchInfo(const char* account, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(TwitchAccountInfoRequest_FUN_14265db00::RequestStorageSize))
                TwitchAccountInfoRequest_FUN_14265db00(globalInfo, account, callback)));
    }
}
}   // namespace f4m_142604c60

// @f4 0x142604d00
// ?IsAccountLinkable@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@W4AuthScheme@2@AEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142604d10 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);
extern int bnet_GetCurrentPlatform();

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_IsAccountLinkableRequest_ctor
    {
        struct Job
        {
            Job(Tag akTag, Session* apSession, int aiArg1, int aiPrelude, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_IsAccountLinkableRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create_11
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create_11::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_IsAccountLinkable(Session* apSession, int aiArg1, const void* apArg2)
{
    int nPrelude = bnet_GetCurrentPlatform();
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apSession, aiArg1, nPrelude, apArg2)));
}
}
}   // namespace f4m_142604d10

// @f4 0x142604dd0
// ?LinkAccount@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBUExternalAuthInfo@2@AEBV?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_142604de0 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t val;
    ~AsyncOperationProxy();
};
}

typedef void* (*BnetAllocFn)(size_t size);
typedef void (*BnetFreeFn)(void* ptr);
extern BnetAllocFn impl_Memory_s_allocator;
extern BnetFreeFn DAT_1465a34c0;
extern int32_t bnet_GetCurrentPlatform();

namespace bnet_AccountLinkingRequest_ctor {
struct RequestObj {
    uint8_t data[0x22668];
    void* operator new(size_t, void* p) { return p; }
    RequestObj(void* a1, void* a2, void* a3, int32_t a4, void* a5);
};
}

namespace impl_UniquePtrFactory_Create_11 {
struct SmartPtr {
    void* ptr;
    void (*deleter)(void*);

    SmartPtr(void* p);
    ~SmartPtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}



struct RequestMgr {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create_11::SmartPtr& sp);
};

extern RequestMgr* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Account_LinkAccount(void* a1, void* a2, void* a3) {
    int32_t id = bnet_GetCurrentPlatform();
    uint8_t tag;
    void* mem = impl_Memory_s_allocator(sizeof(bnet_AccountLinkingRequest_ctor::RequestObj));
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create_11::SmartPtr(new (mem) bnet_AccountLinkingRequest_ctor::RequestObj(&tag, a1, a2, id, a3)));
}
}   // namespace f4m_142604de0

// @f4 0x142604fb0
// ?RecoverPassword@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142604fc0 {
// src: RTTI RecoverPasswordRequest in 0x142604fc0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class RecoverPasswordRequest
    {
    public:
        RecoverPasswordRequest(const char* host, const char* username, const char* token);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        RecoverPasswordRequest* request;
        void (*destroy)(RecoverPasswordRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(RecoverPasswordRequest* request);

    AsyncOperationProxy bnet_Account_RecoverPassword(const char* username, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(RecoverPasswordRequest::RequestStorageSize))
                RecoverPasswordRequest(reinterpret_cast<const char*>(&globalInfo), username, reinterpret_cast<const char*>(&callback))));
    }
}
}   // namespace f4m_142604fc0

// @f4 0x142605060
// ?RecoverUsername@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142605070 {
// src: RTTI RecoverUsernameRequest in 0x142605070
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class RecoverUsernameRequest_FUN_14265eb00
    {
    public:
        RecoverUsernameRequest_FUN_14265eb00(const GlobalInfo& globalInfo, const char* email,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        RecoverUsernameRequest_FUN_14265eb00* request;
        void (*destroy)(RecoverUsernameRequest_FUN_14265eb00* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(RecoverUsernameRequest_FUN_14265eb00* request);

    AsyncOperationProxy bnet_Account_RecoverUsername(const char* email, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(RecoverUsernameRequest_FUN_14265eb00::RequestStorageSize))
                RecoverUsernameRequest_FUN_14265eb00(globalInfo, email, callback)));
    }
}
}   // namespace f4m_142605070

// @f4 0x142605110
// ?ResendVerification@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142605120 {
// src: RTTI ResendVerificationRequest in 0x142605120
namespace bnet
{
    class Session
    {
    };

    class ResendVerificationCallback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class ResendVerificationRequest
    {
    public:
        ResendVerificationRequest(const Session* session, const char* email,
            const ResendVerificationCallback& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        ResendVerificationRequest* request;
        void (*destroy)(ResendVerificationRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(ResendVerificationRequest* request);

    AsyncOperationProxy bnet_Account_ResendVerification(const char* email, const ResendVerificationCallback& callback)
    {
        Session session;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(ResendVerificationRequest::RequestStorageSize))
                ResendVerificationRequest(&session, email, callback)));
    }
}
}   // namespace f4m_142605120

// @f4 0x1426052d0
// ?RetrieveAccountFromExternalId@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@W4AuthScheme@2@V?$ArrayView@PEBD@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$S
namespace f4m_1426052e0 {
// src: reasoned RetrieveAccountFromExternalId wrapper 0x1426052e0
struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

namespace bnet_ExternalServiceRetrieveAccountRequest_ctor
{
    struct RetrieveAccountRequest;
}

namespace impl_UniquePtrFactory_Create_2
{
    struct RequestGuard
    {
        RequestGuard(bnet_ExternalServiceRetrieveAccountRequest_ctor::RetrieveAccountRequest* a_request);
        ~RequestGuard()
        {
            if (m_deleter)
                m_deleter(m_object);
            m_object = 0;
        }

        void* m_object;
        void (*m_deleter)(void*);
    };
}

struct RequestOwner_1426052e0
{
    RequestOwner_1426052e0(impl_UniquePtrFactory_Create_2::RequestGuard&& a_guard)
    {
        m_object = a_guard.m_object;
        m_deleter = a_guard.m_deleter;
        a_guard.m_object = 0;
        a_guard.m_deleter = 0;
    }
    ~RequestOwner_1426052e0()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }

    void* m_object;
    void (*m_deleter)(void*);
};

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1426052e0& a_request);
};

struct ArrayView_1426052e0
{
    const char** m_data;
    unsigned long long m_size;
};

namespace bnet_ExternalServiceRetrieveAccountRequest_ctor
{
    struct RetrieveAccountRequest
    {
        RetrieveAccountRequest(void* a_tag, unsigned long long a_user, int a_scheme, ArrayView_1426052e0 a_view, const void* a_callback);
    };
}

struct MemoryFiveArgs_1425e0000
{
    template <class T, class A, class B, class C, class D, class E>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth, E a_fifth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth, a_fifth);
    }
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

unsigned long long bnet_User_GetSessionId(const void* a_user);

bnet::AsyncOperationProxy bnet_Account_RetrieveAccountFromExternalId(const void* a_user, int a_scheme, ArrayView_1426052e0 a_view, const void* a_callback)
{
    AllocatorTag_1425e0000 tag;
    unsigned long long user = bnet_User_GetSessionId(a_user);
    return bnet_g_bnet->bnet_Network_Push(RequestOwner_1426052e0(impl_UniquePtrFactory_Create_2::RequestGuard(MemoryFiveArgs_1425e0000::PlacementNew<bnet_ExternalServiceRetrieveAccountRequest_ctor::RetrieveAccountRequest, void*, unsigned long long, int, const ArrayView_1426052e0&, const void*>(impl_Memory_s_allocator(0x22668), &tag, user, a_scheme, a_view, a_callback))));
}
}   // namespace f4m_1426052e0

// @f4 0x1426053f0
// ?RetrieveExternalAccount@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBUExternalAuthInfo@2@AEBV?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_142605400 {
// bnet::Account::RetrieveExternalAccount -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x28];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};

struct ExternalAuthInfo {
    char m_pad[0x10];
};

class ExternalAccountInfo;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_RetrieveExternalAccountJob_ctor {
class RetrieveExternalAccountJob;
}
using bnet_RetrieveExternalAccountJob_ctor::RetrieveExternalAccountJob;

class IJobCollection {
public:
    virtual void Add(UniquePtr<RetrieveExternalAccountJob> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x198];
};

// The job constructor (0x1426619e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_RetrieveExternalAccountJob_ctor {
class RetrieveExternalAccountJob : public FlowBase, public Source {
public:
    RetrieveExternalAccountJob(const GlobalInfo& info, const ExternalAuthInfo& auth,
                               const OnOperationCompleted& done,
                               const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_RetrieveExternalAccountJob_ctor
using bnet_RetrieveExternalAccountJob_ctor::RetrieveExternalAccountJob;

// _impl::UniquePtrFactory::Create<RetrieveExternalAccountJob> (PDB 1.10.155), not in the shared symbol map
UniquePtr<RetrieveExternalAccountJob> impl_UniquePtrFactory_Create_9(RetrieveExternalAccountJob* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

class Account {
public:
    static AsyncOperationProxy RetrieveExternalAccount(
        const ExternalAuthInfo& auth,
        const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;

bnet::AsyncOperationProxy bnet::Account::RetrieveExternalAccount(
    const ExternalAuthInfo& auth,
    const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb)
{
    Service* service = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    RetrieveExternalAccountJob* flow = new (impl_Memory_s_allocator(sizeof(RetrieveExternalAccountJob))) RetrieveExternalAccountJob(gi, auth, done, cb);
    {
        UniquePtr<RetrieveExternalAccountJob> owned = impl_UniquePtrFactory_Create_9(flow);
        RetrieveExternalAccountJob* p = owned.Get();
        AsyncOperationProxy proxy(p);
        IJobCollection& jobs = bnet_g_bnet->m_jobs;
        jobs.Add(UniquePtr<RetrieveExternalAccountJob>(owned, p));
        return proxy;
    }
}
}   // namespace f4m_142605400

// @f4 0x142605600
// ?StartNewGameSession@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142605610 {
void operator delete(void*, void*) throw();

struct EmptyTag
{
    EmptyTag() {}
};
struct InputArg;
struct ParamArg;
struct ServiceField
{
    uint64_t unk00;
};

struct Source
{
    uint64_t unk00;
};

struct Handle
{
    uint64_t unk00;

    Handle(Source* apSource);
    ~Handle();
};

namespace impl_UniquePtrFactory_Create_12
{
struct JobPtr
{
    void* pJob;
    void* pRefCount;

    JobPtr(void* apJob);
    JobPtr(const JobPtr& arOther);
    ~JobPtr();
};
}

struct Dispatcher
{
    virtual void Submit(impl_UniquePtrFactory_Create_12::JobPtr aJob);
};

struct ClientGlobal
{
    uint64_t unk00[2];
    Dispatcher m_dispatcher;
    uint8_t unk18[0x398];
    ServiceField m_service;
};

extern ClientGlobal* bnet_g_bnet;
typedef void* (*AllocFn)(size_t);
extern AllocFn impl_Memory_s_allocator;

namespace bnet_NewGameSessionFlow_ctor
{
struct NewGameSessionFlow
{
    uint8_t unk000[0x120];
    Source m_source;
    uint8_t unk128[0x40];

    static void* operator new(size_t, void* apMem) { return apMem; }

    NewGameSessionFlow(const EmptyTag& arTag, InputArg* apInput, ServiceField* const& arService, ParamArg* apParam);
};
}

// src: RTTI (bnet::NewGameSessionFlow launcher)
Handle bnet_Account_StartNewGameSession(InputArg* apInput, ParamArg* apParam)
{
    ServiceField* pService = &bnet_g_bnet->m_service;
    bnet_NewGameSessionFlow_ctor::NewGameSessionFlow* pFlow =
        new (impl_Memory_s_allocator(sizeof(bnet_NewGameSessionFlow_ctor::NewGameSessionFlow)))
            bnet_NewGameSessionFlow_ctor::NewGameSessionFlow(EmptyTag(), apInput, pService, apParam);
    Dispatcher& dispatcher = bnet_g_bnet->m_dispatcher;
    dispatcher.Submit(impl_UniquePtrFactory_Create_12::JobPtr(pFlow));
    return Handle(pFlow ? &pFlow->m_source : 0);
}
}   // namespace f4m_142605610

// @f4 0x1426058b0
// ?ValidateSession@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1426058c0 {
// src: reasoned SessionValidateRequest factory 0x1426058c0
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);
extern const char* bnet_User_GetSessionId(void* apSession);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace bnet_SessionValidateRequest_ctor
    {
        struct Request
        {
            Request(const char* apToken, Tag akTag, void* apCallback);

            char data[0x22668];
        };
    }
    using bnet_SessionValidateRequest_ctor::Request;

    namespace impl_UniquePtrFactory_Create_10
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using impl_UniquePtrFactory_Create_10::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_ValidateSession(void* apSession, void* apCallback)
{
    const char* pToken = bnet_User_GetSessionId(apSession);
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (impl_Memory_s_allocator(sizeof(Request))) Request(pToken, Tag(), apCallback))));
}
}
}   // namespace f4m_1426058c0

// @f4 0x1426059a0
// ?ValidateUsername@Account@bnet@@SA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1426059b0 {
// src: RTTI UsernameValidationRequest in 0x1426059b0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class UsernameValidationRequest
    {
    public:
        UsernameValidationRequest(const GlobalInfo& globalInfo, const char* username,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        UsernameValidationRequest* request;
        void (*destroy)(UsernameValidationRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create_11(UsernameValidationRequest* request);

    AsyncOperationProxy bnet_Account_ValidateUsername(const char* username, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_11(
            new (impl_Memory_s_allocator(UsernameValidationRequest::RequestStorageSize))
                UsernameValidationRequest(globalInfo, username, callback)));
    }
}
}   // namespace f4m_1426059b0

// @f4 0x142605a50
// ?VerifyFingerprint@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD1AEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142605a60 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_VerifyFingerprintRequest_ctor
    {
        struct Job
        {
            Job(Tag* apTag, const void* apArg1, const void* apArg2,
                const void* apArg3, const void* apArg4);
            ~Job();

            char data[0x22668];
        };
    }
    using bnet_VerifyFingerprintRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create_11
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create_11::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_VerifyFingerprint(const void* apArg1, const void* apArg2,
                        const void* apArg3, const void* apArg4)
{
    Tag kTag;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(&kTag, apArg1, apArg2, apArg3, apArg4)));
}
}
}   // namespace f4m_142605a60

// @f4 0x142605b20
// ?VerifyFingerprint@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142605b30 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_VerifyFingerprintRequest_ctor_2
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_VerifyFingerprintRequest_ctor_2::Job;

    namespace impl_UniquePtrFactory_Create_11
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create_11::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_VerifyFingerprint_2(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_142605b30

// @f4 0x142605be0
// ?VerifyLink@Account@bnet@@SA?AVAsyncOperationProxy@2@AEBVUser@2@AEBW4AuthScheme@2@AEBV?$Callback@_NVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142605bf0 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_VerifyLinkRequest_ctor
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22670];
        };
    }
    using bnet_VerifyLinkRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create_11
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create_11::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_VerifyLink(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_142605bf0

// @f4 0x142605d20
// ?reset@?$UniquePtr@VAnonymousAuthenticationFlow@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605d30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605d30

// @f4 0x142605d60
// ?reset@?$UniquePtr@VExternalServiceRetrieveAccountRequest@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605d70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605d70

// @f4 0x142605da0
// ?reset@?$UniquePtr@VGameAccountExternalLinkConflictResolveFlow@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605db0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605db0

// @f4 0x142605de0
// ?reset@?$UniquePtr@VGameAccountExternalLinkFlow@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605df0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605df0

// @f4 0x142605e20
// ?reset@?$UniquePtr@VGameAccountGameCodeAuthenticationFlow@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605e30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_5(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605e30

// @f4 0x142605e60
// ?reset@?$UniquePtr@VGameAccountLinkConflictResolveFlow@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605e70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_6(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605e70

// @f4 0x142605ea0
// ?reset@?$UniquePtr@VGameAccountLinkFlow@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605eb0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_7(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605eb0

// @f4 0x142605ee0
// ?reset@?$UniquePtr@VGameCodeAuthenticationFlow@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605ef0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_8(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605ef0

// @f4 0x142605f20
// ?reset@?$UniquePtr@VRetrieveExternalAccountJob@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605f30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_9(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605f30

// @f4 0x142605f60
// ?reset@?$UniquePtr@VSessionValidateRequest@bnet@@@bnet@@QEAAXXZ
namespace f4m_142605f70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605f70
