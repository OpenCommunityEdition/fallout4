#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14263f830
// ??0UgcRemoveReleaseNoteRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD2AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14263f840 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143052db8[];
extern unsigned char DAT_1430573d8[];
extern unsigned char DAT_1430573f0[];
extern unsigned char DAT_143057498[];
void impl_JsonBuilder_AddKeyValue(__int64, __int64, __int64);
void bnet_HttpRequest_ctor(__int64, int, __int64, __int64, int, __int64, unsigned char);
void impl_JsonBuilder_AddKeyValue_2(__int64, __int64, int);
void impl_JsonBuilder_ObjectBegin(__int64);
void impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken(__int64, __int64, unsigned char);
int bnet_ConversionUtil_ToInt(__int64);

struct M0_14263f840_FUN_14260bd40 { __int64 d[1]; M0_14263f840_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14263f840_FUN_14260bd40(); };
struct C_14263f840 {
    M0_14263f840_FUN_14260bd40 m0;
    C_14263f840(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 arg5);
};
C_14263f840::C_14263f840(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 arg5)
    : m0(6, arg2, (__int64)DAT_1430573f0, 3, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143057498;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)DAT_1430501f8);
    bnet_BaseHttpRequest_AddUserToken(self, value, 1);
    impl_JsonBuilder_ObjectBegin(self + 136664);
    impl_JsonBuilder_AddKeyValue(self + 136664, (__int64)DAT_143052db8, value2);
    impl_JsonBuilder_AddKeyValue_2(self + 136664, (__int64)DAT_1430573d8, (unsigned int)bnet_ConversionUtil_ToInt(value3));
    impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace f4m_14263f840

// @f4 0x14263f920
// ??1UgcRemoveReleaseNoteRequest@bnet@@UEAA@XZ
namespace f4m_14263f930 {
struct Member_14263f930 {
    ~Member_14263f930();   // 0x14260c2a0
};

struct Base_14263f930 {
    virtual ~Base_14263f930();   // 0x14260c030
};

struct HttpRequest_14263f930 : public Base_14263f930 {
    char unk08[0x215d0];
    Member_14263f930 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263f930();
};

// src: PDB 1.10.155
HttpRequest_14263f930::~HttpRequest_14263f930() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263f930

// @f4 0x14263f980
// ??_GUgcRemoveReleaseNoteRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263f990 {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace bnet_std { struct void_t {}; }

namespace bnet
{
	class HttpResponseInfo;

	struct RequestBuffers
	{
		~RequestBuffers() { impl_JsonBuilder_dtor(); }
		void impl_JsonBuilder_dtor();
		uint8_t unk00[0x1070];
	};

	class __declspec(novtable) HttpRequestBase
	{
	public:
		virtual ~HttpRequestBase() { bnet_BaseHttpRequest_dtor(); }
		void bnet_BaseHttpRequest_dtor();
		uint8_t unk08[0x215D0];
	};

	template <class R, class A> class Callback
	{
	public:
		~Callback()
		{
			if (release)
				release(context);
			context = 0;
		}
		void* context;
		void (*release)(void*);
	};

	template <class C> class HttpRequest : public HttpRequestBase
	{
	public:
		virtual ~HttpRequest() {}
		static void operator delete(void* a_ptr) { FreeDefaultAlignedAllocation(a_ptr); }

		RequestBuffers buffers;  // 215D8
		C callback;              // 22648
	};

	template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_14263f990

// @f4 0x14263fa00
// ?ApplyResponse@UgcRemoveReleaseNoteRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263fa10 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void bnet_HttpRequest_SetResponseInfo(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t bnet_HttpResponse_GetCode(Input* input);
void* bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
char bnet_HttpResponse_HasError(Input* input);
void impl_UniquePtrFactory_StaticCast(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* bnet_UgcRemoveReleaseNoteRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
{
    bnet_HttpRequest_SetResponseInfo(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = bnet_HttpResponse_GetCode(input);
    void* value = bnet_StatusCodeToUslError(first, second);
    if (bnet_HttpResponse_HasError(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        impl_UniquePtrFactory_StaticCast(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14263fa10
