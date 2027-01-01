#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <cstdint>

// @f4 0x142651290
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickC
namespace f4m_1426512a0 {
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
}   // namespace f4m_1426512a0

// @f4 0x1426512c0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickC
namespace f4m_1426512d0 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_1426512d0

// @f4 0x1426512f0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickC
namespace f4m_142651300 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_142651300

// @f4 0x142651320
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind
namespace f4m_142651330 {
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
}   // namespace f4m_142651330

// @f4 0x142651350
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind
namespace f4m_142651360 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_3(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_142651360

// @f4 0x142651380
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?
namespace f4m_142651390 {
void* impl_Memory_New_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_4(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_142651390

// @f4 0x1426513b0
// ??$Create@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00
namespace f4m_1426513c0 {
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
}   // namespace f4m_1426513c0

// @f4 0x1426513e0
// ??$Create@VBeamAuthResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBeamAuthResult@bnet@@@2@PEAVBeamAuthResult@2@@Z
namespace f4m_1426513f0 {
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
}   // namespace f4m_1426513f0

// @f4 0x142651460
// ??$DefaultData@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@AEAAXXZ
namespace f4m_142651470 {
// src: placeholder name bnet_Callback_DefaultData (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142651470

// @f4 0x1426514b0
// ??$Delete@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1426514c0 {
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
}   // namespace f4m_1426514c0

// @f4 0x1426514e0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickC
namespace f4m_1426514f0 {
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
}   // namespace f4m_1426514f0

// @f4 0x142651510
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$Uniqu
namespace f4m_142651520 {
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
}   // namespace f4m_142651520

// @f4 0x142651540
// ??$Delete@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLega
namespace f4m_142651550 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Delete_4(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142651550

// @f4 0x142651570
// ??$Delete@VBeamAuthResult@bnet@@@Memory@_impl@bnet@@SAXPEAVBeamAuthResult@2@@Z
namespace f4m_142651580 {

extern void (*DAT_1465a34c0)(void*);

struct OwnedPointer
{
    ~OwnedPointer()
    {
        if (release)
            release(pointer);
        pointer = 0;
    }

    void* pointer;
    void (*release)(void*);
};

struct CallbackHolder_142651580
{
    OwnedPointer owner;
    OwnedPointer callback;
};

void impl_Memory_Delete_5(CallbackHolder_142651580* holder)
{
    if (holder == 0) {
        return;
    }
    holder->~CallbackHolder_142651580();
    DAT_1465a34c0(holder);
}

}   // namespace f4m_142651580

// @f4 0x1426515d0
// ??$Deleter@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1426515e0 {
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
}   // namespace f4m_1426515e0

// @f4 0x142651600
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuick
namespace f4m_142651610 {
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
}   // namespace f4m_142651610

// @f4 0x142651630
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$Uniq
namespace f4m_142651640 {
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
}   // namespace f4m_142651640

// @f4 0x142651660
// ??$Deleter@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLeg
namespace f4m_142651670 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Deleter_3(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142651670

// @f4 0x142651690
// ??$Deleter@VBeamAuthResult@bnet@@@Memory@_impl@bnet@@SAXPEAVBeamAuthResult@2@@Z
namespace f4m_1426516a0 {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct ReleaseSlot_1426516a0
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot_1426516a0()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object_1426516a0
{
    ReleaseSlot_1426516a0 first;
    ReleaseSlot_1426516a0 second;
};

void impl_Memory_Deleter_4(Object_1426516a0* p)
{
    if (p)
    {
        p->~Object_1426516a0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_1426516a0

// @f4 0x1426516f0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCrea
namespace f4m_142651700 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_14305a5d0[];
}

struct _142651700_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142651700_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142651700_Sub1 {
    uint64_t m00;
    _142651700_Sub1() : m00((uint64_t)-1) {}
};

struct _142651700_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142651700_Sub2() : m00(0), m08(0) {}
};

struct _142651700_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142651700_Zero3 z;
    _142651700_Sub1 s1;
    uint8_t pad38[8];
    _142651700_Sub2 s2;
    uint8_t pad50[0x200];
    _142651700_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142651700_Base(const _142651700_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142651700_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142651700_CallbackBind : public _142651700_Base {
    _142651700_Tail tail;

    _142651700_CallbackBind(const _142651700_CallbackBind& o)
        : _142651700_Base(o)
    {
        vtbl = DAT_14305a5d0;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142651700_CallbackBind* Clone();
};

_142651700_CallbackBind* _142651700_CallbackBind::Clone() {
    return new _142651700_CallbackBind(*this);
}
}   // namespace f4m_142651700

// @f4 0x1426517a0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCrea
namespace f4m_1426517b0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_14305a5d0[];
}

struct _1426517b0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426517b0_MovePair(_1426517b0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426517b0_Sub1 {
    uint64_t m00;
    _1426517b0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426517b0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426517b0_Sub2() : m00(0), m08(0) {}
};

struct _1426517b0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426517b0_MovePair mp;
    uint64_t p28;
    _1426517b0_Sub1 s1;
    uint8_t pad38[8];
    _1426517b0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426517b0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426517b0_Base(_1426517b0_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426517b0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426517b0_CallbackBind : public _1426517b0_Base {
    _1426517b0_Tail tail;

    _1426517b0_CallbackBind(_1426517b0_CallbackBind& o)
        : _1426517b0_Base(o)
    {
        vtbl = DAT_14305a5d0;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426517b0_CallbackBind* MoveClone();
};

_1426517b0_CallbackBind* _1426517b0_CallbackBind::MoveClone() {
    return new _1426517b0_CallbackBind(*this);
}
}   // namespace f4m_1426517b0

// @f4 0x142651860
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$Un
namespace f4m_142651870 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305a4d0[];
    extern void* DAT_14305a588[];
}

struct _142651870_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142651870_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142651870_Sub1 {
    uint64_t m00;
    _142651870_Sub1() : m00((uint64_t)-1) {}
};

struct _142651870_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142651870_Sub2() : m00(0), m08(0) {}
};

struct _142651870_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142651870_Zero3 z;
    _142651870_Sub1 s1;
    uint8_t pad38[8];
    _142651870_Sub2 s2;
    uint8_t pad50[0x200];
    _142651870_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142651870_Base(const _142651870_Base& o)
        : vtbl(DAT_14305a4d0), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142651870_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142651870_CallbackBind : public _142651870_Base {
    _142651870_Tail tail;

    _142651870_CallbackBind(const _142651870_CallbackBind& o)
        : _142651870_Base(o)
    {
        vtbl = DAT_14305a588;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142651870_CallbackBind* Clone();
};

_142651870_CallbackBind* _142651870_CallbackBind::Clone() {
    return new _142651870_CallbackBind(*this);
}
}   // namespace f4m_142651870

// @f4 0x142651910
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$Uniqu
namespace f4m_142651920 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305a4d0[];
    extern void* DAT_14305a588[];
}

struct _142651920_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142651920_MovePair(_142651920_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142651920_Sub1 {
    uint64_t m00;
    _142651920_Sub1() : m00((uint64_t)-1) {}
};

struct _142651920_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142651920_Sub2() : m00(0), m08(0) {}
};

struct _142651920_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142651920_MovePair mp;
    uint64_t p28;
    _142651920_Sub1 s1;
    uint8_t pad38[8];
    _142651920_Sub2 s2;
    uint8_t pad50[0x200];
    _142651920_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142651920_Base(_142651920_Base& o)
        : vtbl(DAT_14305a4d0), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142651920_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142651920_CallbackBind : public _142651920_Base {
    _142651920_Tail tail;

    _142651920_CallbackBind(_142651920_CallbackBind& o)
        : _142651920_Base(o)
    {
        vtbl = DAT_14305a588;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142651920_CallbackBind* MoveClone();
};

_142651920_CallbackBind* _142651920_CallbackBind::MoveClone() {
    return new _142651920_CallbackBind(*this);
}
}   // namespace f4m_142651920

// @f4 0x1426519d0
// ??$New@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDoc
namespace f4m_1426519e0 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x5e8-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* impl_Memory_New_5()
{
    void* memory = impl_Memory_s_allocator(0x5e8);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_1426519e0

// @f4 0x142651a10
// ??$New@VBeamAuthResult@bnet@@V?$UniquePtr@VBeamUserData@bnet@@@2@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@2@@Memory@_impl@bnet
namespace f4m_142651a20 {
extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct Handle_1426526b0
{
    void* a;
    void* b;

    Handle_1426526b0(Handle_1426526b0& other)
        : a(other.a)
        , b(other.b)
    {
        other.a = 0;
        other.b = 0;
    }
};

struct HandlePair_1426526b0
{
    Handle_1426526b0 first;
    Handle_1426526b0 second;

    HandlePair_1426526b0(Handle_1426526b0 a, Handle_1426526b0 b);
};

// src: reasoned name 0x142651a20
HandlePair_1426526b0* impl_Memory_New_6(Handle_1426526b0* a, Handle_1426526b0* b)
{
    return new (impl_Memory_s_allocator(sizeof(HandlePair_1426526b0))) HandlePair_1426526b0(*a, *b);
}
}   // namespace f4m_142651a20

// @f4 0x142651aa0
// ??$New@VBeamQuickCreationRequest@bnet@@AEBVGlobalInfo@2@AEBVAccountQuickCreationInfo@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAcco
namespace f4m_142651ab0 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_1426c1b50
{
public:
    Object_FUN_1426c1b50(void* a, void* b, uint32_t c, void* d);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_1426c1b50* impl_Memory_New_7(void* a, void* b, const uint32_t* c, void* d)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_1426c1b50))) Object_FUN_1426c1b50(a, b, *c, d);
}
}   // namespace f4m_142651ab0

// @f4 0x142651b20
// ??$New@VListRequiredLegalDocumentsRequest@bnet@@PEBDAEAVGlobalInfo@2@AEAW4Language@2@AEAW4Country@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$S
namespace f4m_142651b30 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);
namespace bnet_ListRequiredLegalDocumentsRequest_ctor {
struct Obj {
    Obj(unsigned long long a, void* b, unsigned int c, unsigned int d, unsigned int e, void* f);
};
}
// impl_Memory_New_8: allocate a 0x22668-byte object and construct it in place. src: reasoned
void* impl_Memory_New_8(unsigned long long* a1, void* a2, unsigned int* a3, unsigned int* a4, unsigned int* a5, void* a6)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet_ListRequiredLegalDocumentsRequest_ctor::Obj(*a1, a2, *a3, *a4, *a5, a6);
}
}   // namespace f4m_142651b30

// @f4 0x142651bd0
// ??$StaticCast@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callbac
namespace f4m_142651be0 {
namespace bnet {

class BaseTarget_142651be0 {};
class DerivedSource_142651be0 : public BaseTarget_142651be0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142651be0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142651be0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142651be0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142651be0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142651be0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142651be0>(static_cast<bnet::BaseTarget_142651be0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142651be0

// @f4 0x142651c00
// ??$StaticCast@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callbac
namespace f4m_142651c10 {
struct Request142651c10;
// The completion callback.
void impl_Memory_Deleter_6(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142651c10* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142651c10 {
    Request142651c10* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_6 as its callback.
Request142651c10* Request142651c10::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_6, context, 0);
    return this;
}
}   // namespace f4m_142651c10

// @f4 0x142651c30
// ??$StaticCast@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuic
namespace f4m_142651c40 {
namespace bnet {

class BaseTarget_142651c40 {};
class DerivedSource_142651c40 : public BaseTarget_142651c40 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142651c40> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::DerivedSource_142651c40>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142651c40*))
{
    bnet::UniquePtr<bnet::DerivedSource_142651c40> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142651c40>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142651c40>(static_cast<bnet::BaseTarget_142651c40*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142651c40

// @f4 0x142651c60
// ??$StaticCast@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuic
namespace f4m_142651c70 {
extern const char impl_Memory_Deleter_7[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_7, key, 0);
    return self;
}
}   // namespace f4m_142651c70

// @f4 0x142651c90
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVLegalDocument@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@@0@@Z
namespace f4m_142651ca0 {
typedef uint8_t SlotStorage128[0x128];
extern void bnet_LegalDocument_dtor(SlotStorage128*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride128(SlotStorage128* begin, SlotStorage128* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_LegalDocument_dtor(begin);
        }
    }
}
}   // namespace f4m_142651ca0

// @f4 0x142651cd0
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVLegalDocument@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@@0@U_Nons
namespace f4m_142651ce0 {
typedef uint8_t SlotStorage128[0x128];
extern void bnet_LegalDocument_dtor(SlotStorage128*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride128_142651ce0(SlotStorage128* begin, SlotStorage128* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_LegalDocument_dtor(begin);
        }
    }
}
}   // namespace f4m_142651ce0

// @f4 0x142652220
// ??0?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142652230 {
struct impl_FixedString_ctor;
void detail_FixedString_Append(impl_FixedString_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_ctor();
};

impl_FixedString_ctor::impl_FixedString_ctor() :
	bFlag(false)
{
	detail_FixedString_Append(this);
}
}   // namespace f4m_142652230

// @f4 0x142652250
// ??0?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142652260 {
struct detail_FixedString_ctor;
void detail_FixedString_Append(detail_FixedString_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_ctor();
};

detail_FixedString_ctor::detail_FixedString_ctor() :
	bFlag(false)
{
	detail_FixedString_Append(this);
}
}   // namespace f4m_142652260

// @f4 0x1426526a0
// ??0BeamAuthResult@bnet@@QEAA@V?$UniquePtr@VBeamUserData@bnet@@@1@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@1@@Z
namespace f4m_1426526b0 {
typedef void (*ReleaseFn_1426526b0)(void*);

struct Handle_1426526b0
{
    Handle_1426526b0(Handle_1426526b0&& other)
        : object(other.object), release(other.release)
    {
        other.object = 0;
        other.release = 0;
    }
    ~Handle_1426526b0()
    {
        if (release)
            release(object);
        object = 0;
    }

    void* object;                   // 0x00
    ReleaseFn_1426526b0 release;    // 0x08
};

struct HandlePair_1426526b0
{
    HandlePair_1426526b0(Handle_1426526b0 a, Handle_1426526b0 b);

    Handle_1426526b0 first;         // 0x00
    Handle_1426526b0 second;        // 0x10
};

HandlePair_1426526b0::HandlePair_1426526b0(Handle_1426526b0 a, Handle_1426526b0 b)
    : first(std::move(a)), second(std::move(b))
{
}
}   // namespace f4m_1426526b0

// @f4 0x142652740
// ??0HttpResponseInfo@bnet@@QEAA@HHPEBD0@Z
namespace f4m_142652750 {
extern "C" void detail_FixedString_Append(void* self, void* arg);

struct Sub_142652750 {
    uint8_t unk00[8];
    void* field08;
    uint8_t field10;
};

struct Cls_142652750 {
    uint32_t field0;
    uint32_t field4;
    uint8_t unk08[0x10];
    void* field18;
    uint8_t field20;
    uint8_t unk21[0x1f7];
    uint8_t unk218[0x10];
    void* field228;
    uint8_t field230;
};

extern "C" Cls_142652750* bnet_HttpResponseInfo_ctor(Cls_142652750* self, uint32_t a, uint32_t b, void* c, void* d)
{
    self->field0 = a;
    self->field4 = b;
    Sub_142652750* p = reinterpret_cast<Sub_142652750*>(&self->unk08);
    p->field08 = nullptr;
    p->field10 = 0;
    detail_FixedString_Append(p, c);
    Sub_142652750* q = reinterpret_cast<Sub_142652750*>(self->unk218);
    q->field08 = nullptr;
    q->field10 = 0;
    detail_FixedString_Append(q, d);
    return self;
}
}   // namespace f4m_142652750

// @f4 0x142652790
// ??1?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA@XZ
namespace f4m_1426527a0 {
struct CallbackBase_1426527a0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1426527a0() {}
};

struct Callback_1426527a0 : public CallbackBase_1426527a0 {
    virtual ~Callback_1426527a0();
};

// src: PDB 1.10.155
Callback_1426527a0::~Callback_1426527a0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426527a0

// @f4 0x1426527e0
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlo
namespace f4m_1426527f0 {

struct BaseCallbackStub {
    virtual ~BaseCallbackStub() {}

    uint64_t m_unk08;
    uint64_t m_unk10;
};

struct bnet_CallbackBind_dtor : public BaseCallbackStub {
    void* m_context;
    void (*m_cleanup)(void*);

    virtual ~bnet_CallbackBind_dtor();
};

bnet_CallbackBind_dtor::~bnet_CallbackBind_dtor() {
    if (m_cleanup) {
        m_cleanup(m_context);
    }
    m_context = nullptr;
}
}   // namespace f4m_1426527f0

// @f4 0x142652830
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@UEAA@XZ
namespace f4m_142652840 {
struct CallbackBase_142652840 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142652840() {}
};

struct Callback_142652840 : public CallbackBase_142652840 {
    virtual ~Callback_142652840();
};

// src: PDB 1.10.155
Callback_142652840::~Callback_142652840() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142652840

// @f4 0x142652880
// ??1?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142652890 {

extern void (*DAT_1465a34c0)(void*);

struct Record;
void bnet_LegalDocument_dtor(Record* element);
void impl_FixedVector_clear();

struct Record
{
    ~Record() { bnet_LegalDocument_dtor(this); }

    char data[0x128];
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            Record* const end = last;
            for (Record* item = first; item != end; ++item)
            {
                if (item)
                    item->~Record();
            }
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Record* first;
    Record* last;
    Record* limit;
};

struct Object
{
    __forceinline ~Object() { impl_FixedVector_clear(); }

    HeapVector records;
};

void impl_FixedVector_dtor(Object* apArg1, void* apArg2)
{
    apArg1->~Object();
}

}   // namespace f4m_142652890

// @f4 0x142652900
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142652910 {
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
}   // namespace f4m_142652910

// @f4 0x142652940
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQ
namespace f4m_142652950 {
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
}   // namespace f4m_142652950

// @f4 0x142652980
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142652990 {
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
}   // namespace f4m_142652990

// @f4 0x1426529c0
// ??1?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426529d0 {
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
}   // namespace f4m_1426529d0

// @f4 0x142652a00
// ??1?$UniquePtr@VBeamUserData@bnet@@@bnet@@QEAA@XZ
namespace f4m_142652a10 {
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
}   // namespace f4m_142652a10

// @f4 0x142652a40
// ??1?$UniquePtr@VLegalDocumentContent@bnet@@@bnet@@QEAA@XZ
namespace f4m_142652a50 {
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
}   // namespace f4m_142652a50

// @f4 0x142652a80
// ??1?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142652a90 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142652a90 {
    uint64_t raw[0x128 / 8];
};

struct Vec_142652a90 {
    Elem_142652a90* first;
    Elem_142652a90* last;
    Elem_142652a90* end;

    void std_vector_dtor();
};

void bnet_LegalDocument_dtor(Elem_142652a90* p);

// src: reasoned name (destroy and free element range)
void Vec_142652a90::std_vector_dtor() {
    Elem_142652a90* p = first;
    if (p) {
        for (Elem_142652a90* q = last; p != q; ++p) {
            if (p) {
                bnet_LegalDocument_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142652a90

// @f4 0x142652af0
// ??1AccountQuickCreateFlow@bnet@@UEAA@XZ
namespace f4m_142652b00 {
extern void impl_Observable_Destroy(void*);
extern void bnet_AuthenticationFlow_dtor(void*);
struct JobStorage { virtual ~JobStorage(); __int64 field08; unsigned __int64 field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field020[32]; };
struct OperationStorage { virtual ~OperationStorage(); unsigned __int64 field08, field10, field18, field20; };
struct AuthenticationStorage_FUN_1426befa0 : JobStorage, JobCollectionStorage, OperationStorage { unsigned __int64 field148[9]; virtual ~AuthenticationStorage_FUN_1426befa0(); };
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class bnet_AccountQuickCreateFlow_dtor : public AuthenticationStorage_FUN_1426befa0 { public: CallbackHandle callback; virtual ~bnet_AccountQuickCreateFlow_dtor(); };
// src: RTTI AccountQuickCreateFlow destructor and AuthenticationFlow base cleanup, 0x142652b00
bnet_AccountQuickCreateFlow_dtor::~bnet_AccountQuickCreateFlow_dtor()
{
    field20 = static_cast<unsigned __int64>(_InterlockedOr64(&static_cast<JobStorage*>(this)->field08, 0));
    impl_Observable_Destroy(static_cast<OperationStorage*>(this));
}
}   // namespace f4m_142652b00

// @f4 0x142652b80
// ??1BeamAuthResult@bnet@@QEAA@XZ
namespace f4m_142652b90 {
struct CB
{
    void* ctx;
    void (*fn)(void*);
    ~CB()
    {
        if (fn)
            fn(ctx);
        ctx = 0;
    }
};

struct CBPair
{
    CB a;
    CB b;
    void bnet_BeamAuthResult_dtor();
};

void CBPair::bnet_BeamAuthResult_dtor()
{
    this->~CBPair();
}
}   // namespace f4m_142652b90

// @f4 0x142652bd0
// ??1LegalDocument@bnet@@QEAA@XZ
namespace f4m_142652be0 {
// bnet::_impl::HttpRequestSlot::~HttpRequestSlot (reasoned name: a 0x128-byte Bethesda.net record kept in the
// stride-0x128 slot ranges whose destroy loops call this; layout reasoned from this destructor): releases the two
// owned callback pointers, then frees the three bnet fixed-string buffers.

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString, reduced): heap text once it no longer fits m_local
    template <unsigned int N>
    class FixedString
    {
    public:
        ~FixedString()
        {
            if (m_begin)
            {
                DAT_1465a34c0(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        char* m_begin;      // 00
        char* m_end;        // 08
        char* m_capacity;   // 10
        size_t m_length;    // 18
        char m_local[N];    // 20
    };

    // reasoned: a pointer released through the deleter stored next to it
    struct OwnedPointer
    {
        ~OwnedPointer()
        {
            if (m_deleter)
                m_deleter(m_pointer);
            m_pointer = 0;
        }

        void* m_pointer;              // 00
        void (*m_deleter)(void*);     // 08
    };

    class HttpRequestSlot
    {
    public:
        ~HttpRequestSlot();

        void* m_owner;                // 000
        FixedString<72> m_url;        // 008
        FixedString<32> m_method;     // 070
        FixedString<40> m_body;       // 0b0
        OwnedPointer m_request;       // 0f8
        void* m_context;              // 108
        OwnedPointer m_response;      // 110
        void* m_userData;             // 120
    };

    HttpRequestSlot::~HttpRequestSlot()
    {
    }
}
}
}   // namespace f4m_142652be0

// @f4 0x142652c90
// ??4?$UniquePtr@VBeamUserData@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142652ca0 {
struct CallbackOwnedPointer142652ca0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142652ca0* MoveCallbackOwnedPointer_142652ca0(CallbackOwnedPointer142652ca0* destination, CallbackOwnedPointer142652ca0* source)
{
    const CallbackOwnedPointer142652ca0::Release sourceRelease = source->release;
    const CallbackOwnedPointer142652ca0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142652ca0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142652ca0

// @f4 0x142652d30
// ??_G?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142652d40 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class BeamUserData;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<BeamUserData>, HttpResponseInfo>;

}
}   // namespace f4m_142652d40

// @f4 0x142652da0
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFl
namespace f4m_142652db0 {
// FUN_142652da0  // src: reasoned

void FreeDefaultAlignedAllocation(void*);

namespace bnet {

class LegalDocument {};

namespace _impl {
template<class T> class StdAllocator {};
template<class T, int N, int M, class A> class FixedVector {};
}

template<class T> class UniquePtr {
    T* p;
public:
    ~UniquePtr();
};

class HttpResponseInfo {};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template<class T, class U> class Callback : public BaseCallback {
    void* m_pad0;
    void* m_pad1;
    void* m_arg;
    void (*m_fn)(void*);
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
private:
    virtual ~Callback() {
        if (m_fn) m_fn(m_arg);
        m_arg = 0;
    }
};

} // namespace bnet

template class bnet::Callback<
    bnet::UniquePtr< bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >,
    bnet::HttpResponseInfo>;
}   // namespace f4m_142652db0

// @f4 0x142652e10
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142652e20 {
namespace bnet
{
    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}
    };

    class BeamUserData;
    class HttpResponseInfo;

    template <class T>
    class UniquePtr
    {
    };

    template <class R, class A>
    class Callback : public BaseCallback
    {
    public:
        virtual ~Callback()
        {
            if (m_cleanup)
                m_cleanup(m_object);
            m_object = 0;
        }

        void* FUN_142652e10(uint32_t flags);

        char pad08[0x10];
        void* m_object;                 // 0x18
        void (*m_cleanup)(void*);       // 0x20
    };

    typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamCallback;
}

void* bnet::BeamCallback::FUN_142652e10(uint32_t flags)
{
    this->Callback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142652e20

// @f4 0x142652e80
// ??_G?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142652e90 {
void impl_FixedVector_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142652e80(void* apArg1, int apArg2)
{
    impl_FixedVector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142652e90

// @f4 0x142652eb0
// ??_GAccountQuickCreateFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142652ec0 {
void bnet_AccountQuickCreateFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142652eb0(void* apArg1, int apArg2)
{
    bnet_AccountQuickCreateFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142652ec0

// @f4 0x142652f50
// ??_GLegalDocument@bnet@@QEAAPEAXI@Z
namespace f4m_142652f60 {
void bnet_LegalDocument_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142652f50(void* apArg1, int apArg2)
{
    bnet_LegalDocument_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142652f60

// @f4 0x142652f80
// ?BaseClone@?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_142652f90 {
// src: PC_PDB_2019 0x142652f90

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142652f90 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142652f90> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142652f90::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142652f90

// @f4 0x142652ff0
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreate
namespace f4m_142653000 {
// src: PDB 1.10.155

struct UniquePtr_142653000 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_142653000() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_142653000& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_142653000() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142653000 {
    uint8_t data[0x428];
};

struct BaseA_142653000 { int a; };
struct BaseB_142653000 { int b; };
struct TargetObj_142653000 : BaseA_142653000, BaseB_142653000 {};

struct CallbackBind_142653000 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142653000 up;
    void* arg2;
    Arg3_142653000 arg3;
    TargetObj_142653000* obj;
    void (TargetObj_142653000::*fn)(void*, UniquePtr_142653000&, void*, const Arg3_142653000&);

    void Call();
};

void CallbackBind_142653000::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142653000 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142653000

// @f4 0x142653080
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@UEAAXXZ
namespace f4m_142653090 {
// src: PDB 1.10.155

struct UniquePtr_142653090 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_142653090() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_142653090& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_142653090() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142653090 {
    uint8_t data[0x428];
};

struct BaseA_142653090 { int a; };
struct BaseB_142653090 { int b; };
struct TargetObj_142653090 : BaseA_142653090, BaseB_142653090 {};

struct CallbackBind_142653090 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142653090 up;
    void* arg2;
    Arg3_142653090 arg3;
    TargetObj_142653090* obj;
    void (TargetObj_142653090::*fn)(void*, UniquePtr_142653090&, void*, const Arg3_142653090&);

    void Call();
};

void CallbackBind_142653090::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142653090 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142653090

// @f4 0x142653110
// ?ClearStaticBuffer@?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@AEAAXXZ
namespace f4m_142653120 {
extern "C" void bnet_LegalDocument_dtor(void* self);

struct Cls_142653120 {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x108];
};

extern "C" void impl_FixedVector_ClearStaticBuffer(Cls_142653120* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            bnet_LegalDocument_dtor(p);
            ++i;
            p += 0x128;
        } while (i < self->count);
    }
}
}   // namespace f4m_142653120

// @f4 0x142653160
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreat
namespace f4m_142653170 {
class CallbackBind_142653170;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_7
{
public:
    ~bnet_UniquePtr_dtor_7();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142653170Ptr
{
public:
    ~CallbackBind_142653170Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653170* m_ptr;
    void (*m_deleter)(CallbackBind_142653170*);
};

CallbackBind_142653170Ptr bnet_CallbackFactory_Create(const CallbackBind_142653170& source);
bnet_UniquePtr_dtor_7 impl_UniquePtrFactory_StaticCast(CallbackBind_142653170Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142653170.
class CallbackBind_142653170
{
public:
    virtual bnet_UniquePtr_dtor_7 Clone() const;
};

// src: PDB 1.10.155 0x142653170
bnet_UniquePtr_dtor_7 CallbackBind_142653170::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142653170

// @f4 0x1426531c0
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@b
namespace f4m_1426531d0 {
class CallbackBind_1426531d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426531d0Ptr
{
public:
    ~CallbackBind_1426531d0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426531d0* m_ptr;
    void (*m_deleter)(CallbackBind_1426531d0*);
};

CallbackBind_1426531d0Ptr bnet_CallbackFactory_Create_3(const CallbackBind_1426531d0& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_1426531d0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426531d0.
class CallbackBind_1426531d0
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x1426531d0
bnet_UniquePtr_dtor CallbackBind_1426531d0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_1426531d0

// @f4 0x142653250
// ?GetProgress@AccountQuickCreateFlow@bnet@@UEBAMXZ
namespace f4m_142653260 {
extern float DAT_142c48d60;
extern float DAT_14305a600;
extern float DAT_142c81a7c;
float bnet_AuthenticationFlow_GetProgress(void *self);

float bnet_AccountQuickCreateFlow_GetProgress(void *self)
{
    char *base = static_cast<char *>(self);
    void *sub = base - 0x120;
    void **vtbl = *static_cast<void ***>(sub);
    typedef bool (*Slot5)(void *);
    if (reinterpret_cast<Slot5>(vtbl[5])(sub))
        return DAT_142c48d60;
    float f = *reinterpret_cast<float *>(base + 0x64);
    if (f >= DAT_14305a600)
        f = bnet_AuthenticationFlow_GetProgress(self) * DAT_142c81a7c + *reinterpret_cast<float *>(base + 0x64);
    return f;
}
}   // namespace f4m_142653260

// @f4 0x142653300
// ?MakePtr@?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@2@XZ
namespace f4m_142653310 {
struct QueryResult;
struct QueryRequest;
struct QueryOptions;

struct QueryProvider
{
    virtual void Destroy();
    virtual void Start();
    virtual void Cancel();
    virtual void Reset();
    virtual void Query(QueryResult* result, const QueryRequest& request,
                       const QueryOptions& options, uint32_t flags);

    QueryResult* bnet_Callback_MakePtr(QueryResult* result, const QueryRequest& request, const QueryOptions& options);
};

QueryResult* QueryProvider::bnet_Callback_MakePtr(QueryResult* result, const QueryRequest& request, const QueryOptions& options)
{
    Query(result, request, options, 0);
    return result;
}
}   // namespace f4m_142653310

// @f4 0x142653320
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCre
namespace f4m_142653330 {
class CallbackBind_142653330;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_7
{
public:
    ~bnet_UniquePtr_dtor_7();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142653330Ptr
{
public:
    ~CallbackBind_142653330Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653330* m_ptr;
    void (*m_deleter)(CallbackBind_142653330*);
};

CallbackBind_142653330Ptr bnet_CallbackFactory_Create_2(CallbackBind_142653330& source);
bnet_UniquePtr_dtor_7 impl_UniquePtrFactory_StaticCast(CallbackBind_142653330Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142653330.
class CallbackBind_142653330
{
public:
    virtual bnet_UniquePtr_dtor_7 MakePtr();
};

// src: PDB 1.10.155 0x142653330
bnet_UniquePtr_dtor_7 CallbackBind_142653330::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142653330

// @f4 0x142653380
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@
namespace f4m_142653390 {
class CallbackBind_142653390;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142653390Ptr
{
public:
    ~CallbackBind_142653390Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142653390* m_ptr;
    void (*m_deleter)(CallbackBind_142653390*);
};

CallbackBind_142653390Ptr bnet_CallbackFactory_Create_4(CallbackBind_142653390& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_142653390Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142653390.
class CallbackBind_142653390
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x142653390
bnet_UniquePtr_dtor CallbackBind_142653390::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_142653390

// @f4 0x1426533e0
// ?MoveData@?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAA$$QEAV?$UniquePtr@VBeamUserData@bnet@@@2@XZ
namespace f4m_1426533f0 {
// src: placeholder name bnet_Callback_MoveData (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1426533f0

// @f4 0x142653440
// ?OnRequiredLegalDocumentsForUserListed@AccountQuickCreateFlow@bnet@@AEAAX_K$$QEAV?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@2@W4B
namespace f4m_142653450 {
struct _FUN_1426513f0 {
    void* ptr;
    void (*deleter)(void*);

    _FUN_1426513f0(void* p);
    ~_FUN_1426513f0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

extern "C" void* impl_Memory_New_6(void* a, void* b);
void bnet_AuthenticationFlow_OnBeamAuthenticated(void* self, void* arg2, _FUN_1426513f0* pair, uint64_t arg4, void* arg5);

struct AuthFlowState {
    uint8_t pad0[0x128];
    void* field_128;
    uint8_t pad130[0x54];
    float fWeight;
    uint8_t pad188[8];
    uint8_t field_190[0x10];
    uint8_t field_1a0[8];

    void StartAuthStep(void* unused, void* arg3, uint64_t arg4);
};

// src: reasoned name 0x142653450
void AuthFlowState::StartAuthStep(void* unused, void* arg3, uint64_t arg4) {
    (void)unused;
    _FUN_1426513f0 pair(impl_Memory_New_6(field_190, arg3));
    if (!arg4) {
        fWeight = 0.67f;
        bnet_AuthenticationFlow_OnBeamAuthenticated(this, field_128, &pair, 0x4000000000001ULL, field_1a0);
    } else {
        fWeight = 1.0f;
        bnet_AuthenticationFlow_OnBeamAuthenticated(this, field_128, &pair, arg4, field_1a0);
    }
}
}   // namespace f4m_142653450

// @f4 0x142653870
// ?_Destroy@?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@IEAAXPEAVLegalDocument@bnet@@0@Z
namespace f4m_142653880 {
struct Element_142691c20 {
    char data[0x128];
};
void bnet_LegalDocument_dtor(Element_142691c20* element);

// Destroys the element (when there is one).
inline void Destroy_142691c20(Element_142691c20* element)
{
    if (element) {
        bnet_LegalDocument_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy(void* allocator, Element_142691c20* first, Element_142691c20* last)
{
    for (; first != last; ++first) {
        Destroy_142691c20(first);
    }
}
}   // namespace f4m_142653880

// @f4 0x1426539b0
// ?clear@?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_1426539c0 {
struct ElementArray_1426539c0 {
    uint8_t* begin;
    uint8_t* end;
};

void bnet_LegalDocument_dtor(void* element);

void std_vector_clear(ElementArray_1426539c0* array)
{
    uint8_t* end = array->end;
    uint8_t* element = array->begin;

    if (element != end) {
        do {
            if (element != 0)
                bnet_LegalDocument_dtor(element);
            element += 0x128;
        } while (element != end);
    }

    array->end = array->begin;
}
}   // namespace f4m_1426539c0

// @f4 0x142653a60
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142653a70 {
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
}   // namespace f4m_142653a70

// @f4 0x142653aa0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAcco
namespace f4m_142653ab0 {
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
}   // namespace f4m_142653ab0

// @f4 0x142653ae0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAccountQuickCreateFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142653af0 {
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
}   // namespace f4m_142653af0

// @f4 0x142653b20
// ?reset@?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@QEAAXXZ
namespace f4m_142653b30 {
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
}   // namespace f4m_142653b30

// @f4 0x142653b60
// ?reset@?$UniquePtr@VBeamUserData@bnet@@@bnet@@QEAAXXZ
namespace f4m_142653b70 {
struct ManagedResource
{
    void* resource;
    void (*release)(void*);
};

void bnet_UniquePtr_reset_5(ManagedResource* owner)
{
    if (owner->release)
        owner->release(owner->resource);
    owner->resource = 0;
}
}   // namespace f4m_142653b70

// @f4 0x142653ba0
// ?reset@?$UniquePtr@VLegalDocumentContent@bnet@@@bnet@@QEAAXXZ
namespace f4m_142653bb0 {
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
}   // namespace f4m_142653bb0
