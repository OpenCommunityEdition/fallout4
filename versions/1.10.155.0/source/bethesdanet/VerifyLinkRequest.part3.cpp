#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265d330
// ??0VerifyLinkRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBW4AuthScheme@1@AEBV?$Callback@_NVHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265d340 {
extern "C" {
    extern const void* DAT_1438ba040;
    void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* self);
    void bnet_BaseHttpRequest_AddFingerprint(void* self);
}

void bnet_BaseHttpRequest_AddUserToken(void* self, const void*);

struct _FUN_14264c750 {
    _FUN_14264c750(uint32_t, const void*, const void*, uint32_t, const void*, bool);
    virtual ~_FUN_14264c750();
    uint8_t pad[0x22660];
};

namespace bnet {

class VerifyLinkRequest : public _FUN_14264c750 {
public:
    VerifyLinkRequest(const void* arg2, const void* arg3, const uint32_t& arg4, const void* arg5);
    virtual ~VerifyLinkRequest();

    uint32_t field22668;
};

// src: RTTI 0x14265d340
VerifyLinkRequest::VerifyLinkRequest(const void* arg2, const void* arg3, const uint32_t& arg4, const void* arg5)
    : _FUN_14264c750(1, arg2, DAT_1438ba040, 0, arg5, false)
    , field22668(arg4)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, arg3);
}

} // namespace bnet
}   // namespace f4m_14265d340

// @f4 0x14265d3d0
// ??1VerifyLinkRequest@bnet@@UEAA@XZ
namespace f4m_14265d3e0 {
struct Member_14265d3e0 {
    ~Member_14265d3e0();   // 0x14260c2a0
};

struct Base_14265d3e0 {
    virtual ~Base_14265d3e0();   // 0x14260c030
};

struct HttpRequest_14265d3e0 : public Base_14265d3e0 {
    char unk08[0x215d0];
    Member_14265d3e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265d3e0();
};

// src: PDB 1.10.155
HttpRequest_14265d3e0::~HttpRequest_14265d3e0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265d3e0

// @f4 0x14265d430
// ??Y?$FixedString@D$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_14265d440 {
extern void detail_FixedString_Append(void* string, const char* suffix);
// src: reasoned name; callee diagnostic identifies FixedString append operation.
void* AppendFixedStringAndReturn(void* string, const char* suffix)
{
    detail_FixedString_Append(string, suffix);
    return string;
}
}   // namespace f4m_14265d440

// @f4 0x14265d450
// ??_GVerifyLinkRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14265d460 {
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

	template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace f4m_14265d460
