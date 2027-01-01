#include "f4_common.h"
#include <utility>

// @f4 0x1426bb4a0
// ??$AddHeader@AEAY0P@$$CB_WAEBQEBD@BaseHttpRequest@bnet@@QEAAXAEAY0P@$$CB_WAEBQEBD@Z
namespace f4m_1426bb4b0 {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc DAT_1465a34c0;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) DAT_1465a34c0(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void impl_FixedVector_push_back(ElementStack* pStack, Element* pElement);
void detail_FixedString_Append(TextBuffer* pBuffer, const char* pText);
unsigned __int64 impl_StringUtil_CodePointLength(const char* pText);
void impl_FixedWString_Set(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void bnet_BaseHttpRequest_AddHeader(const char* pName, const StringRef& kValue);
};

void ElementWriter::bnet_BaseHttpRequest_AddHeader(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        impl_FixedVector_push_back(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    detail_FixedString_Append(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    impl_FixedWString_Set(&pTop->kValue, pText, impl_StringUtil_CodePointLength(pText) + 1);
}
}   // namespace f4m_1426bb4b0

// @f4 0x1426bb710
// ??0ListRequiredLegalDocumentsRequest@bnet@@QEAA@AEBVGlobalInfo@1@W4Country@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_i
namespace f4m_1426bb720 {
extern void (*DAT_1465a34c0)(void*);
extern void* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;

namespace bnet {

struct Buf_FUN_1426ba130
{
    Buf_FUN_1426ba130(void* a, void* g, void* p4, int p3);
    ~Buf_FUN_1426ba130() throw()
    {
        if (p) {
            DAT_1465a34c0(p);
            p = 0;
            q = 0;
            r = 0;
        }
    }
    const char* Text() const
    {
        const char* t = (const char*)p;
        if (r == t)
            t = inlineStorage;
        return t;
    }
    void* p;
    void* q;
    void* r;
    void* pad18;
    char inlineStorage[0xfb0];
};

struct HttpRequestBase_FUN_1426bb620
{
    HttpRequestBase_FUN_1426bb620(int kind, void* a, const char* b, int flag, void* extra, bool c);
    virtual void v0();
    virtual ~HttpRequestBase_FUN_1426bb620();
    char pad[0x215d8 - 8];
};

void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* r);
void bnet_BaseHttpRequest_AddFingerprint(void* r);

// src: PC_PDB_2019 (vtable ??_7ListRequiredLegalDocumentsRequest@bnet@@6B@)
struct ListRequiredLegalDocumentsRequest : HttpRequestBase_FUN_1426bb620
{
    ListRequiredLegalDocumentsRequest(void* a, int p3, void* p4, void* extra);
    virtual void v0();
};

ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(void* a, int p3, void* p4, void* extra)
    : HttpRequestBase_FUN_1426bb620(1, a, Buf_FUN_1426ba130(a, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, p4, p3).Text(), 0, extra, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
}

}
}   // namespace f4m_1426bb720

// @f4 0x1426bb7f0
// ??0ListRequiredLegalDocumentsRequest@bnet@@QEAA@AEBVGlobalInfo@1@W4Language@1@AEBVDocumentFormat@Legal@1@W4Country@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00
namespace f4m_1426bb800 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl(const char*, unsigned, unsigned, const char*, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void bnet_BaseHttpRequest_AddHeader(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl(bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, text, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
}
}
}   // namespace f4m_1426bb800

// @f4 0x1426bb8f0
// ??0ListRequiredLegalDocumentsRequest@bnet@@QEAA@AEBVGlobalInfo@1@W4Language@1@W4Country@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocum
namespace f4m_1426bb900 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_2(const void*, const char*, unsigned, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void bnet_BaseHttpRequest_AddHeader(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_2(service, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
}
}
}   // namespace f4m_1426bb900

// @f4 0x1426bb9e0
// ??0ListRequiredLegalDocumentsRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@W4Country@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocumen
namespace f4m_1426bb9f0 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_3(const void*, const char*, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void bnet_BaseHttpRequest_AddHeader(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_3(service, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options);
}
}
}   // namespace f4m_1426bb9f0

// @f4 0x1426bbae0
// ??0ListRequiredLegalDocumentsRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@W4Language@1@AEBVDocumentFormat@Legal@1@W4Country@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@b
namespace f4m_1426bbaf0 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl(const char*, unsigned, unsigned, const char*, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void bnet_BaseHttpRequest_AddHeader(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl(bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, text, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options);
}
}
}   // namespace f4m_1426bbaf0

// @f4 0x1426bbbf0
// ??0ListRequiredLegalDocumentsRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@W4Language@1@W4Country@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@
namespace f4m_1426bbc00 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_2(const void*, const char*, unsigned, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void bnet_BaseHttpRequest_AddHeader(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_2(service, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options);
}
}
}   // namespace f4m_1426bbc00

// @f4 0x1426bbd00
// ??0ListRequiredLegalDocumentsRequest@bnet@@QEAA@PEBDAEBVGlobalInfo@1@W4Language@1@W4Country@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalD
namespace f4m_1426bbd10 {
struct CbBase_1426bb620;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_2(const void*, const char*, unsigned, unsigned, unsigned);
extern const char DAT_143067048[];

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426bb620&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback);
private:
    void bnet_BaseHttpRequest_AddHeader(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase_1426bb620& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_2(service, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddHeader(DAT_143067048, &value);
}
}
}   // namespace f4m_1426bbd10

// @f4 0x1426bbfd0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@
namespace f4m_1426bbfe0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_2(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426bbfe0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426bbfe0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426bbfe0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426bbfe0() : ptr(0), len(0) {}
    ~NetStringBase_1426bbfe0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426bbfe0 : NetStringBase_1426bbfe0 {
    wchar_t buf[48];

    NetString48_1426bbfe0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_2(this, s, l);
    }
    ~NetString48_1426bbfe0() {}
};

NetString2000_1426bbfe0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader_2(void* req, const NetString48_1426bbfe0& name, const NetString2000_1426bbfe0& val);

struct HttpRequest_1426bbfe0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426bbfe0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader_2(this, NetString48_1426bbfe0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426bbfe0

// @f4 0x1426bc0b0
// ?ApplyResponse@ListRequiredLegalDocumentsRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426bc0c0 {
extern const char DAT_142dd7d98[];  // The shared items key.
extern void (*DAT_1465a34c0)(void*);
namespace bnet {
class ElementNode;
template<class T> class UniquePtr;
class BaseCallback;
namespace _impl {
template<class T> class StdAllocator {};
template<class T, int Capacity, int Grow, class Allocator> class FixedVector {
public:
    T* first;
    T* last;
    T* limit;
    size_t count;
    unsigned char local[sizeof(T) * Capacity];

    FixedVector() : first(0), last(0), limit(0), count(0) {}
    void Clear() {
        if (first != last)
            last = first;
        count = 0;
    }
    ~FixedVector() {
        Clear();
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};
}
class ElementNode {
public:
    enum ErrorCode { Success };
    template<class V> ErrorCode GetElementNodeArray(const char*, V&) const;
};
}
typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 5, 1,
    bnet::_impl::StdAllocator<const bnet::ElementNode*> > ItemNodes;
struct ErrorText {
    size_t capacity, length;
    char text[512];
    ErrorText() : length(0) { text[0] = 0; }
};
struct OwnedItems {
    void* data;
    void (*release)(void*);
    OwnedItems() : data(0), release(0) {}
    ~OwnedItems() { if (release) release(data); }
    OwnedItems& operator=(OwnedItems&& other) {
        void (*oldRelease)(void*) = release;
        release = other.release;
        other.release = oldRelease;
        void* oldData = data;
        data = other.data;
        other.data = oldData;
        if (oldRelease)
            oldRelease(oldData);
        other.data = 0;
        return *this;
    }
};
struct ResponseData {
    char responseHeader[0x10];
    bool completed;
    OwnedItems items;
    const void* status;
};
namespace bnet {
template<> class UniquePtr<BaseCallback> {
public:
    ResponseData* data;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}
typedef bnet::UniquePtr<bnet::BaseCallback> RequestResult;
extern RequestResult* impl_UniquePtrFactory_StaticCast(RequestResult*, const RequestResult*);
inline bnet::UniquePtr<bnet::BaseCallback>::UniquePtr(const bnet::UniquePtr<bnet::BaseCallback>& other) { impl_UniquePtrFactory_StaticCast(this, &other); }
struct HttpResp_1426bc440 {
    unsigned transport;
    unsigned status;
};
extern unsigned bnet_HttpResponse_GetCode(const HttpResp_1426bc440*);
extern const void* bnet_StatusCodeToUslError(unsigned, unsigned);
extern bool bnet_HttpResponse_HasError(const HttpResp_1426bc440*);
extern const bnet::ElementNode* bnet_HttpResponse_GetData(const HttpResp_1426bc440*);
extern OwnedItems bnet_LegalConverter_CreateLegalDocs(ItemNodes&, const void*&, ErrorText&);
class ReqHandler_1426bc440 {
public:
    virtual ~ReqHandler_1426bc440();
    virtual void Start();
    virtual void Cancel();
    virtual void Complete();
    virtual RequestResult Error(const void* status);
    virtual void Prepare();
    virtual void LogError(const char*);
    void OnHttpError(HttpResp_1426bc440*);
    RequestResult bnet_ListRequiredLegalDocumentsRequest_ApplyResponse(HttpResp_1426bc440* response);

    char requestState[0x22640];
    RequestResult result;
};

// src: request handler for an items response
RequestResult ReqHandler_1426bc440::bnet_ListRequiredLegalDocumentsRequest_ApplyResponse(HttpResp_1426bc440* response)
{
    OnHttpError(response);
    unsigned status = response->status;
    const void* error = bnet_StatusCodeToUslError(status, bnet_HttpResponse_GetCode(response));
    if (bnet_HttpResponse_HasError(response))
        return Error(error);
    OwnedItems items;
    ItemNodes nodes;
    if (bnet_HttpResponse_GetData(response)->GetElementNodeArray(DAT_142dd7d98, nodes) == bnet::ElementNode::Success) {
        const void* parseError = 0;
        ErrorText message;
        items = bnet_LegalConverter_CreateLegalDocs(nodes, parseError, message);
        if (parseError) {
            LogError(message.text);
            return Error(parseError);
        }
    }
    result.data->status = error;
    ResponseData* data = result.data;
    data->completed = true;
    data->items = std::move(items);
    return result;
}
}   // namespace f4m_1426bc0c0

// @f4 0x1426bc430
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IE
namespace f4m_1426bc440 {
struct FixedStr_1426bc440;
extern "C" void detail_FixedString_Append_3(FixedStr_1426bc440* dst, const char* src, size_t len);

struct FixedStr_1426bc440 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426bc440& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_3(this, o.buf, o.len);
    }
};

struct RawBody_1426bc440 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426bc440 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426bc440 msg;
    FixedStr_1426bc440 detail;
};

struct ResultObj_1426bc440 {
    uint8_t pad[0x30];
    ErrorBlock_1426bc440 err;
};

struct HttpResp_1426bc440 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426bc440 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426bc440* result;

    void OnHttpError(HttpResp_1426bc440* resp);
};

extern "C" RawBody_1426bc440* bnet_HttpResponse_GetErrorMessage(HttpResp_1426bc440* resp, RawBody_1426bc440* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426bc440* body, FixedStr_1426bc440* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426bc440* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426bc440::OnHttpError(HttpResp_1426bc440* resp) {
    RawBody_1426bc440 rawBody;
    RawBody_1426bc440* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426bc440 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426bc440 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426bc440* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426bc440* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_3(dm, err.msg.buf, mlen);

    FixedStr_1426bc440* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_3(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426bc440*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426bc440*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426bc440
