#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <algorithm>
#include <utility>

// @f4 0x1426dddb0
// ??$SetAdditionalInfo@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBV?$FixedString@$0CAA@$0A
namespace f4m_1426dddc0 {
class Target_1426dddc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Call(void* argument);  // slot 6
};

// Forwards the member at +0x10 of the argument to the target's slot 6.
void bnet_HttpRequest_SetAdditionalInfo(Target_1426dddc0* target, char* argument)
{
    target->Call(argument + 0x10);
}
}   // namespace f4m_1426dddc0

// @f4 0x1426dddc0
// ??$SetData@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VBeamAuthResult@bnet@@@1@@Z
namespace f4m_1426dddd0 {
struct MovePair_1426dddd0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426dddd0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426dddd0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426dddd0 pair;

    void bnet_Callback_SetData(MovePair_1426dddd0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426dddd0::bnet_Callback_SetData(MovePair_1426dddd0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426dddd0

// @f4 0x1426dde20
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VBeamAuthRe
namespace f4m_1426dde30 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426dde30;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426dde30* self, size_t cap);
void std_vector_push_back(SmallVec_1426dde30* self, const char* const* val);

struct SmallVec_1426dde30 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_push_back(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                impl_FixedVector_CopyStaticToDynamic(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_1426dde30 {
    uint8_t unk00[0x18];
    ~CbSlot_1426dde30();
};

struct CbBase_1426dde30 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426dde30 Clone() const;
};

struct Member215d8_1426dde30;
void impl_JsonBuilder_ctor(Member215d8_1426dde30* self);
struct Member215d8_1426dde30 {
    uint8_t unk00[0x1070];
    Member215d8_1426dde30() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426dde30();
};

struct HttpRequestBase_1426dde30;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426dde30* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426dde30 {
    virtual ~HttpRequestBase_1426dde30();
    uint8_t unk08[0x1158];
    SmallVec_1426dde30 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426dde30(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426de020 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class BeamAuthResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426dde30 {
public:
    Member215d8_1426dde30 m_215d8;
    CbSlot_1426dde30 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426dde30& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::BeamAuthResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426dde30& cb, bool a7)
    : HttpRequestBase_1426dde30(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426de020*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426dde30

// @f4 0x1426ddf20
// ??0BeamAuthenticationRequest@bnet@@IEAA@AEBVGlobalInfo@1@PEBDAEBV?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426ddf30 {
namespace bnet {

struct HttpRequestBase_FUN_1426dde30
{
    HttpRequestBase_FUN_1426dde30(int kind, void* a, void* b, int flag, void* extra, bool c);
    virtual void v0();
    virtual ~HttpRequestBase_FUN_1426dde30();
    char pad[0x215d8 - 8];
};

void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* r);
void bnet_BaseHttpRequest_AddFingerprint(void* r);
void bnet_BaseHttpRequest_AddContentType(void* r, const char* ct);

// src: PC_PDB_2019 (vtable ??_7BeamAuthenticationRequest@bnet@@6B@)
struct BeamAuthenticationRequest : HttpRequestBase_FUN_1426dde30
{
    BeamAuthenticationRequest(void* a, void* b, void* extra);
    virtual void v0();
};

BeamAuthenticationRequest::BeamAuthenticationRequest(void* a, void* b, void* extra)
    : HttpRequestBase_FUN_1426dde30(1, a, b, 1, extra, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
}

}
}   // namespace f4m_1426ddf30

// @f4 0x1426ddf90
// ??_GBeamAuthenticationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426ddfa0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426ddfa0 {
    ~Member_1426ddfa0();   // 0x14260c2a0
};

struct Base_1426ddfa0 {
    virtual ~Base_1426ddfa0();   // 0x14260c030
};

struct HttpRequest_1426ddfa0 : public Base_1426ddfa0 {
    char unk08[0x215d0];
    Member_1426ddfa0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426ddfa0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426ddfa0(HttpRequest_1426ddfa0* p, unsigned int flags) {
    p->HttpRequest_1426ddfa0::~HttpRequest_1426ddfa0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426ddfa0

// @f4 0x1426de4b0
// ?GetAdditionalInfo@BeamAuthenticationRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_1426de4c0 {
extern uint8_t DAT_143079280;
extern uint8_t DAT_143079238;

struct GameData_1426de4c0
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo(void* gameData, int index, void* extra);

// bnet_BeamAuthenticationRequest_GetAdditionalInfo: 57 bytes. No name is bound to this address in the symbol map.
void* bnet_BeamAuthenticationRequest_GetAdditionalInfo(GameData_1426de4c0* gameData, int index, void* extra)
{
    switch (index)
    {
    case 0x190:
        return &DAT_143079238;
    case 0x191:
        if (index == index)
            return &DAT_143079280;
        break;
    }
    void* result = gameData->unk22648;
    if (result != 0)
        return (char*)result + 0x258;
    return bnet_BaseHttpRequest_GetAdditionalInfo(gameData, index, extra);
}
}   // namespace f4m_1426de4c0
