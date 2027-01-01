#include "f4_common.h"


// @f4 0x142628ce0
// ??0UgcImageUploadRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD22PEBE_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@1@@Z
namespace f4m_142628cf0 {
extern void (*DAT_1465a34c0)(void*);

struct CbBase_142627c20;

struct UrlText {
	char* pFirst;
	char* pLast;
	char* pCapacityEnd;
	uint64_t uiLength;
	char acInline[4000];
	uint64_t unkFC0;
	uint64_t unkFC8;

	size_t capacity() const { return pCapacityEnd - pFirst; }
	const char* c_str() const { return capacity() == 0 ? acInline : pFirst; } // Q14: capacity() test, not a pointer compare, for the original registers

	~UrlText() throw()
	{
		if (pFirst)
			DAT_1465a34c0(pFirst);
	}
};

UrlText FUN_142628e80(const char* apMediaId);

// Q14: one-field wrapper around the size argument, kept to get the original code.
struct UploadSize {
	unsigned __int64 uiValue;
	operator unsigned __int64() const { return uiValue; }
};

namespace bnet {
namespace UgcType {
enum UploadStatus {};
}
class HttpResponseInfo;
template <class S, class I>
class Callback;

template <class C>
class UgcUploadRequest {
public:
	virtual ~UgcUploadRequest();
	UgcUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const void* a6, unsigned __int64 a7, const void* apUrl, const CbBase_142627c20& a8);
};

typedef UgcUploadRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> > UploadBase;

class UgcImageUploadRequest : public UploadBase {
public:
	UgcImageUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* apMediaId, const void* a6, UploadSize a7, const CbBase_142627c20& a8);
	virtual ~UgcImageUploadRequest();
};

// src: RTTI (bnet::UgcImageUploadRequest)
UgcImageUploadRequest::UgcImageUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* apMediaId, const void* a6, UploadSize a7, const CbBase_142627c20& a8)
	: UploadBase(a1, a2, a3, a4, a6, a7, FUN_142628e80(apMediaId).c_str(), a8)
{
}

}
}   // namespace f4m_142628cf0
