#include "f4_common.h"
#include <vector>
#include <emmintrin.h>
#include <utility>
#include <stdexcept>
#include <new>

// @f4 0x142663630
// ??$_Insertion_sort1@PEAVExternalIdAccountInfo@bnet@@V12@@std@@YAXPEAVExternalIdAccountInfo@bnet@@00@Z
namespace f4m_142663640 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is detail_FixedString_Append.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void detail_FixedString_Append(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int impl_StringUtil_Compare(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return impl_StringUtil_Compare(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Move_backward<StringPair*, StringPair*>(_First, _Last, _Dest, _Nonscalar_ptr_iterator_tag)
StringPair_142663960* std_Move_backward(StringPair_142663960* _First, StringPair_142663960* _Last, StringPair_142663960* _Dest, std::_Nonscalar_ptr_iterator_tag);

// std::_Insertion_sort1<StringPair*, StringPair>: insertion sort [_First, _Last), using operator<
void std_Insertion_sort1(StringPair_142663960* _First, StringPair_142663960* _Last)
{
	if (_First != _Last)
		for (StringPair_142663960* _Next = _First; ++_Next != _Last; )
		{	// order next element
			StringPair_142663960* _Next1 = _Next;
			StringPair_142663960 _Val = std::move(*_Next);

			if (_Val < *_First)
			{	// found new earliest element, move to front
				++_Next1;
				std_Move_backward(_First, _Next, _Next1, std::_Ptr_cat(_First, _Next1));
				*_First = std::move(_Val);
			}
			else
			{	// look for insertion point after first
				for (StringPair_142663960* _First1 = _Next1;
					_Val < *--_First1;
					_Next1 = _First1)
					*_Next1 = std::move(*_First1);	// move hole down
				*_Next1 = std::move(_Val);	// insert element in hole
			}
		}
}
}   // namespace f4m_142663640

// @f4 0x142663950
// ??$_Make_heap@PEAVExternalIdAccountInfo@bnet@@_JV12@@std@@YAXPEAVExternalIdAccountInfo@bnet@@0PEA_J0@Z
namespace f4m_142663960 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is detail_FixedString_Append.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
	}

	void detail_FixedString_Append(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

// Element of the heap (0xa8 bytes): two strings.
struct StringPair_142663960
{
	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>
void std_Adjust_heap(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, StringPair_142663960&& _Val);

// std::_Make_heap<StringPair*, ptrdiff_t, StringPair>: make [_First, _Last) into a heap, using operator<
void std_Make_heap(StringPair_142663960* _First, StringPair_142663960* _Last)
{
	ptrdiff_t _Bottom = _Last - _First;
	for (ptrdiff_t _Hole = _Bottom / 2; 0 < _Hole; )
	{
		--_Hole;
		StringPair_142663960 _Val = std::move(*(_First + _Hole));
		std_Adjust_heap(_First, _Hole, _Bottom, std::move(_Val));
	}
}
}   // namespace f4m_142663960

// @f4 0x142663f00
// ??$_Pop_heap_0@PEAVExternalIdAccountInfo@bnet@@V12@@std@@YAXPEAVExternalIdAccountInfo@bnet@@00@Z
namespace f4m_142663f10 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is detail_FixedString_Append.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		detail_FixedString_Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void detail_FixedString_Append(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int impl_StringUtil_Compare(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return impl_StringUtil_Compare(second.c_str(), rhs.second.c_str()) < 0;
	}

	StringPair_142663960& bnet_ExternalIdAccountInfo_op_assign(const StringPair_142663960& rhs);   // operator= (out of line)

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>
void std_Adjust_heap(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, StringPair_142663960&& _Val);

// std::_Pop_heap_0<StringPair*, StringPair>: pop *_First to *(_Last - 1) and reheap, using operator<
void std_Pop_heap_0(StringPair_142663960* _First, StringPair_142663960* _Last)
{
	StringPair_142663960 _Val = std::move(*(_Last - 1));
	// _Pop_heap(_First, _Last - 1, _Last - 1, _STD move(_Val), _Dist_type(_First)), inlined
	StringPair_142663960* _Dest = _Last - 1;
	_Dest->bnet_ExternalIdAccountInfo_op_assign(std::move(*_First));
	std_Adjust_heap(_First, ptrdiff_t(0), ptrdiff_t((_Last - 1) - _First), std::move(_Val));
}
}   // namespace f4m_142663f10

// @f4 0x142664bb0
// ??$swap@VExternalIdAccountInfo@bnet@@@std@@YAXAEAVExternalIdAccountInfo@bnet@@0@Z
namespace f4m_142664bc0 {
extern void* (*impl_Memory_s_allocator)(size_t);   // bnet allocation hook (called by vector _Reallocate)
extern void (*DAT_1465a34c0)(void*);     // bnet free hook

namespace bnet { namespace _impl {
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}

    pointer allocate(size_type uiCount) { return (pointer)impl_Memory_s_allocator(uiCount * sizeof(T)); }
    void deallocate(pointer p, size_type) { DAT_1465a34c0(p); }
};
}}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > FixedStringBuffer;

struct FixedString40;
void detail_FixedString_Append(FixedString40* pString, const char* pText, uint64_t uiLength);   // FixedString40 append

// bnet fixed string with 40 inline characters; its append routine has no symbol.
struct FixedString40
{
    FixedStringBuffer kBuffer;   // heap storage once the text outgrows aStorage
    uint64_t uiSize;
    char aStorage[40];           // real inline text buffer (append caps at 39 characters)

    FixedString40(const FixedString40& kOther) { *this = kOther; }
    FixedString40& operator=(const FixedString40& kOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kBuffer.clear();
        detail_FixedString_Append(this, kOther.c_str(), kOther.uiSize);
        return *this;
    }
    const char* c_str() const { return kBuffer.capacity() != 0 ? kBuffer.data() : aStorage; }
};


// bnet fixed string with 64 inline characters (name from the symbol map).
struct DynFixedString_142665bb0
{
    FixedStringBuffer kBuffer;   // heap storage once the text outgrows aStorage
    uint64_t uiSize;
    char aStorage[64];           // real inline text buffer (append caps at 63 characters)

    DynFixedString_142665bb0(const DynFixedString_142665bb0& kOther) { *this = kOther; }
    DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& kOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kBuffer.clear();
        Append(kOther.c_str(), kOther.uiSize);
        return *this;
    }
    const char* c_str() const { return kBuffer.capacity() != 0 ? kBuffer.data() : aStorage; }
    void Append(const char* pText, uint64_t uiLength);
};

// Two bnet strings copied as one record (field meaning unknown).
struct StringPair
{
    FixedString40 kFirst;
    DynFixedString_142665bb0 kSecond;
};

void bnet_ExternalIdAccountInfo_op_assign(StringPair* pThis, const StringPair& kOther);   // StringPair assignment

// src: reasoned (swaps two string records through a temporary copy)
void std_swap(StringPair& kLeft, StringPair& kRight)
{
    StringPair kTemp(kLeft);
    bnet_ExternalIdAccountInfo_op_assign(&kLeft, kRight);
    kRight.kFirst = kTemp.kFirst;
    kRight.kSecond = kTemp.kSecond;
}
}   // namespace f4m_142664bc0

// @f4 0x142665110
// ??0ExternalServiceRetrieveAccountRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDW4AuthScheme@1@V?$ArrayView@PEBD@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocato
namespace f4m_142665120 {
extern void (*DAT_1465a34c0)(void*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14305dea8[];

size_t impl_StringUtil_CodePointLength(const char*);

namespace bnet
{
class BdkMemoryLogT;
enum LoggerSeverity { kWarning = 4 };
struct Logger
{
    template<class LogType>
    static void Log(LoggerSeverity severity, const char* source, ...);
};

namespace _impl
{
struct JsonBuilder
{
    void AddSeparator();
};
}

struct SchemeString
{
    void* storage;
    size_t length;
    char text[0x200];

    void detail_FixedString_Append_2(const char* source, size_t count);

    void Assign(const char* source)
    {
        length = 0;
        text[0] = '\0';
        detail_FixedString_Append_2(source, impl_StringUtil_CodePointLength(source));
    }
};

struct ExternalIdProvider
{
    unsigned char accountFields[0x248];
    SchemeString scheme;
};
}

template<size_t Capacity>
struct FixedString
{
    char* data;
    char* write;
    char* end;
    size_t capacity;
    char buffer[Capacity];

    const char* CStr() const
    {
        const char* text = data;
        if (end == text)
            text = buffer;
        return text;
    }

    ~FixedString()
    {
        if (data)
            DAT_1465a34c0(data);
    }
};

class __declspec(align(16)) DynFixedString_142684670
{
public:
    union
    {
        struct { char* data; char* write; };
        __m128i pointers;
    };
    char* end;
    size_t capacity;
    char buffer[0xfb0];

    const char* CStr() const
    {
        const char* text = data;
        if (end == text)
            text = buffer;
        return text;
    }

    ~DynFixedString_142684670()
    {
        if (data)
        {
            DAT_1465a34c0(data);
            pointers = _mm_setzero_si128();
            end = 0;
        }
    }
};

DynFixedString_142684670 BuildSecondaryIdsPath(int scheme);

typedef FixedString<0x710> EscapedId;
EscapedId detail_ToValue_ctor(const char* id);

struct JsonWriter : bnet::_impl::JsonBuilder
{
    void BeginObject();

    unsigned char state[0x1070];
};

void impl_JsonBuilder_ArrayBegin(JsonWriter*, const char*);
void detail_FixedString_Append_3(JsonWriter*, const char*, size_t);
void impl_JsonBuilder_ArrayEnd(JsonWriter*);
void impl_JsonBuilder_ObjectEnd(JsonWriter*);


struct CbBase_142664e80;

namespace bnet
{
struct ExternalIds
{
    const char* const* items;
    size_t count;
};

class HttpResponseInfo;
class ExternalIdAccountInfo;
template<class T, class Info> class Callback;
template<class T> class UniquePtr;

namespace _impl
{
template<class T> class StdAllocator;
template<class T, int Capacity, bool Grow, class Allocator> class FixedVector;
}

template<class Completion>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* path,
                unsigned int options, const CbBase_142664e80& callback, bool deferred);
    virtual ~HttpRequest();

    unsigned char httpState[0x215d0];
    JsonWriter writer;
    ExternalIdProvider* response;
    unsigned char callbackState[0x10];
    uint64_t flags;
};

typedef HttpRequest<Callback<UniquePtr<_impl::FixedVector<ExternalIdAccountInfo, 4, true,
    _impl::StdAllocator<ExternalIdAccountInfo> > >, HttpResponseInfo> > RetrieveAccountHttpRequest;

void bnet_BaseHttpRequest_AddBNETorBEAMKey(RetrieveAccountHttpRequest*);
void bnet_BaseHttpRequest_AddFingerprint(RetrieveAccountHttpRequest*);
void bnet_BaseHttpRequest_AddUserToken(RetrieveAccountHttpRequest*, const char*, bool);
void bnet_BaseHttpRequest_AddContentType(RetrieveAccountHttpRequest*, const char*);

inline void AppendEscapedId(JsonWriter& json, const EscapedId& escaped)
{
    const char* text = escaped.CStr();
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
            Logger::Log<BdkMemoryLogT>(kWarning, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        const size_t length = impl_StringUtil_CodePointLength(text);
        detail_FixedString_Append_3(&json, text, length);
    }
}

struct ExternalServiceRetrieveAccountRequest : RetrieveAccountHttpRequest
{
    ExternalServiceRetrieveAccountRequest(const void* context, const char* authorization, int scheme,
                                          const ExternalIds& ids, const CbBase_142664e80& callback);
    virtual ~ExternalServiceRetrieveAccountRequest();
};

// src: RTTI and request path
ExternalServiceRetrieveAccountRequest::ExternalServiceRetrieveAccountRequest(
    const void* context, const char* authorization, int scheme,
    const ExternalIds& ids, const CbBase_142664e80& callback)
    : RetrieveAccountHttpRequest(1, context, BuildSecondaryIdsPath(scheme).CStr(), 1, callback, false)
{
    if (!*authorization)
    {
        flags = 0x1000000000002ULL;
        ExternalIdProvider* provider = response;
        if (provider->scheme.length == 0)
            provider->scheme.Assign(DAT_14305dea8);
    }

    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, authorization, false);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");

    JsonWriter& json = writer;
    json.BeginObject();
    impl_JsonBuilder_ArrayBegin(&json, "external_id");
    const char* const* current = ids.items;
    const char* const* end = current + ids.count;
    for (; current != end; ++current)
    {
        const char* id = *current;
        json.AddSeparator();
        AppendEscapedId(json, detail_ToValue_ctor(id));
    }
    impl_JsonBuilder_ArrayEnd(&json);
    impl_JsonBuilder_ObjectEnd(&json);
}
}
}   // namespace f4m_142665120

// @f4 0x142665ac0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VExternalIdAccountInfo@bnet@@$03$00V?$StdAllocator@VExternalIdAccountInfo@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo
namespace f4m_142665ad0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_4(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142665ad0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142665ad0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142665ad0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142665ad0() : ptr(0), len(0) {}
    ~NetStringBase_142665ad0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142665ad0 : NetStringBase_142665ad0 {
    wchar_t buf[48];

    NetString48_142665ad0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_4(this, s, l);
    }
    ~NetString48_142665ad0() {}
};

NetString2000_142665ad0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142665ad0& name, const NetString2000_142665ad0& val);

struct HttpRequest_142665ad0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142665ad0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142665ad0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142665ad0

// @f4 0x142665ce0
// ?ApplyResponse@ExternalServiceRetrieveAccountRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142665cf0 {
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
enum BNetError : unsigned long long { MissingField = 0x2000000000005ULL };
class ElementNode;
namespace _impl {
template <class T, int Capacity, int Grow, class Allocator> class FixedVector;
template <class T> class StdAllocator;
}
typedef _impl::FixedVector<const ElementNode *, 32, 1, _impl::StdAllocator<const ElementNode *> >
    AccountNodes;
void std_vector_Reallocate(AccountNodes &, size_t);
void std_vector_Reserve(AccountNodes &, size_t);
void impl_FixedVector_CopyStaticToDynamic(AccountNodes &, size_t);

namespace _impl {
template <class T> class StdAllocator {};
template <class T, int Capacity, int Grow, class Allocator> class FixedVector {
public:
  T *first;
  T *last;
  T *limit;
  size_t count;
  unsigned char local[sizeof(T) * Capacity];

  FixedVector() : first(0), last(0), limit(0), count(0) {}
  T *LocalData() { return reinterpret_cast<T *>(local); }
  T &At(size_t i) {
    if (first != last)
      return first[i];
    return LocalData()[i];
  }
  T *Begin() { return first == last ? LocalData() : first; }
  T *End() {
    if (first != last)
      return first + count;
    return LocalData() + count;
  }

  void Reserve(size_t n) {
    if (n > (first != last ? size_t(limit - first) : Capacity) && size_t(limit - first) < n) {
      if (n > size_t(-1) / sizeof(T))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate(*this, n);
    }
  }
  __forceinline void AppendDynamic(const T &value) {
    if (&value < last && first <= &value) {
      size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve(*this, 1);
      new (last) T(first[index]);
    } else {
      if (last == limit)
        std_vector_Reserve(*this, 1);
      new (last) T(value);
    }
    ++last;
  }
  __forceinline void PushBack(const T &value) {
    if (first != last) {
      AppendDynamic(value);
      count = last - first;
    } else {
      size_t needed = count + 1;
      if (needed > Capacity) {
        impl_FixedVector_CopyStaticToDynamic(*this, needed);
        AppendDynamic(value);
        count = last - first;
      } else {
        new (LocalData() + (needed - 1)) T(value);
        ++count;
      }
    }
  }

  ~FixedVector() {
    if (first)
      DAT_1465a34c0(first);
  }
};
} // namespace _impl
class ElementNode {
public:
  enum ErrorCode { Success };
  struct Elements {
    size_t count;
    const ElementNode *items;
    size_t capacity;
    const ElementNode *begin() const { return items; }
    const ElementNode *end() const { return items + count; }
  };
  char elementHeader[48];
  Elements elements;
};
typedef const ElementNode *Node;
struct MoveIteratorTag {};
extern Node *std_Uninit_move(Node *first, Node *last, Node *dest, _impl::StdAllocator<Node> &allocator,
                            Node *valueType, MoveIteratorTag category);

// @f4-second-body 0x142626b60
void std_vector_Reallocate(AccountNodes &nodes, size_t capacity) {
  _impl::StdAllocator<Node> allocator;
  Node *block = static_cast<Node *>(impl_Memory_s_allocator(capacity * sizeof(Node)));
  try {
    std_Uninit_move(nodes.first, nodes.last, block, allocator, 0, MoveIteratorTag());
  } catch (...) {
    DAT_1465a34c0(block);
    throw;
  }
  size_t oldSize = nodes.last - nodes.first;
  if (nodes.first)
    DAT_1465a34c0(nodes.first);
  nodes.limit = block + capacity;
  nodes.last = block + oldSize;
  nodes.first = block;
}

// @f4-second-body 0x142626cf0
void std_vector_Reserve(AccountNodes &nodes, size_t extra) {
  if (size_t(nodes.limit - nodes.last) < extra) {
    const size_t maxSize = size_t(-1) / sizeof(Node);
    size_t size = nodes.last - nodes.first;
    if (maxSize - size < extra)
      std::_Xlength_error("vector<T> too long");
    size_t needed = size + extra;
    size_t capacity = nodes.limit - nodes.first;
    capacity = maxSize - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < needed)
      capacity = needed;
    std_vector_Reallocate(nodes, capacity);
  }
}

// @f4-second-body 0x142666220
void impl_FixedVector_CopyStaticToDynamic(AccountNodes &nodes, size_t needed) {
  if (size_t(nodes.limit - nodes.first) < needed) {
    if (needed > size_t(-1) / sizeof(Node))
      std::_Xlength_error("vector<T> too long");
    std_vector_Reallocate(nodes, needed);
  }
  for (size_t i = 0; i < nodes.count; ++i)
    nodes.AppendDynamic(nodes.LocalData()[i]);
}

extern ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode *, const char *, const ElementNode **, unsigned);
// The array reader receives the element as its first argument and fills the caller's node vector.
// @f4-second-body 0x142662bd0
ElementNode::ErrorCode bnet_ElementNode_GetElementNodeArray(const ElementNode *root, const char *key, AccountNodes &output) {
  if (output.first != output.last)
    output.last = output.first;
  output.count = 0;
  const ElementNode *array;
  ElementNode::ErrorCode result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == ElementNode::Success) {
    const ElementNode *item = array->elements.begin();
    output.Reserve(array->elements.count);
    for (; item != array->elements.end(); ++item)
      output.PushBack(item);
  }
  return result;
}

struct JsonSubString {
  void *data;
  size_t length;
  JsonSubString() : data(0), length(0) {}
};
// Both fixed strings include their own bookkeeping before the string data.
struct AccountId {
  char state[0x48];
};
struct ExternalId {
  char state[0x60];
};
struct ExternalIdAccountInfo {
  AccountId id;
  ExternalId externalId;
};
// The resize call receives the vector base and a 64-bit count.
class AccountList;
extern void impl_FixedVector_resize(AccountList *, size_t);
class AccountList : public _impl::FixedVector<ExternalIdAccountInfo, 4, 1,
                                              _impl::StdAllocator<ExternalIdAccountInfo> > {
public:
  explicit AccountList(size_t n) { impl_FixedVector_resize(this, n); }
};
template <class T> class UniquePtr {
public:
  T *data;
  void (*release)(T *);
  UniquePtr(T *object, void (*deleter)(T *)) : data(object), release(deleter) {}
  UniquePtr(UniquePtr &&other) : data(other.data), release(other.release) {
    other.data = 0;
    other.release = 0;
  }
  ~UniquePtr() {
    if (release)
      release(data);
  }
  UniquePtr &operator=(UniquePtr &&other) {
    void (*oldRelease)(T *) = release;
    release = other.release;
    other.release = oldRelease;
    T *oldData = data;
    data = other.data;
    other.data = oldData;
    if (oldRelease)
      oldRelease(oldData);
    other.data = 0;
    return *this;
  }
};
typedef UniquePtr<AccountList> OwnedAccounts;
extern void impl_Memory_Deleter(AccountList *);
// @f4-second-body 0x142662b30
OwnedAccounts impl_UniquePtrFactory_Create(AccountList *list) {
  return OwnedAccounts(list, impl_Memory_Deleter);
}
class BaseCallback {
public:
  char responseHeader[0x10];
  bool completed;
  OwnedAccounts accounts;
  BNetError status;
};

typedef UniquePtr<BaseCallback> RequestResult;
class HttpResponse {
public:
  int transport;
  int status;
};
extern int bnet_HttpResponse_GetCode(const HttpResponse *);
extern BNetError bnet_StatusCodeToUslError(int, int);
extern bool bnet_HttpResponse_HasError(const HttpResponse *);
extern const ElementNode &bnet_HttpResponse_GetData(const HttpResponse &);
extern ElementNode::ErrorCode bnet_ElementNode_GetString(const ElementNode *, const char *, JsonSubString &);
// The two substring copies take distinct fixed-string destinations.
extern void bnet_JsonSubString_CopyTo(const JsonSubString *, AccountId &);
extern void bnet_JsonSubString_CopyTo_2(const JsonSubString *, ExternalId &);
extern void std_Sort(ExternalIdAccountInfo *, ExternalIdAccountInfo *, ptrdiff_t);
class ExternalServiceRetrieveAccountRequest {
public:
  virtual ~ExternalServiceRetrieveAccountRequest();
  virtual void Start();
  virtual void Cancel();
  virtual void Complete();
  virtual RequestResult Error(BNetError status);
  virtual void Prepare();
  virtual void LogError(const char *);
  // The response arrives by reference after the request object.
  void bnet_HttpRequest_SetResponseInfo(const HttpResponse &);
  virtual RequestResult ApplyResponse(HttpResponse &&response);

  char requestState[0x22640];
  RequestResult result;
};

// src: PDB 1.10.155
RequestResult ExternalServiceRetrieveAccountRequest::ApplyResponse(HttpResponse &&response) {
  bnet_HttpRequest_SetResponseInfo(response);
  int status = response.status;
  BNetError error = bnet_StatusCodeToUslError(status, bnet_HttpResponse_GetCode(&response));
  if (bnet_HttpResponse_HasError(&response))
    return Error(error);
  AccountNodes nodes;
  if (bnet_ElementNode_GetElementNodeArray(&bnet_HttpResponse_GetData(response), "accounts", nodes) != ElementNode::Success) {
    LogError("\"accounts\" not found in response");
    return Error(MissingField);
  }

  OwnedAccounts accounts =
      impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(sizeof(AccountList))) AccountList(nodes.count));
  AccountList *list = accounts.data;
  for (size_t i = 0; i < nodes.count; ++i) {
    const ElementNode *node = nodes.At(i);
    JsonSubString id;
    if (bnet_ElementNode_GetString(node, "account_id", id)) {
      LogError("\"account_id\" not found in \"accounts\"");
      return Error(MissingField);
    }
    JsonSubString externalId;
    if (bnet_ElementNode_GetString(node, "external_id", externalId)) {
      LogError("\"external_id\" not found in \"accounts\"");
      return Error(MissingField);
    }
    bnet_JsonSubString_CopyTo(&id, list->At(i).id);
    bnet_JsonSubString_CopyTo_2(&externalId, list->At(i).externalId);
  }

  ExternalIdAccountInfo *end = list->End();
  ExternalIdAccountInfo *begin = list->Begin();
  std_Sort(begin, end, end - begin);
  BaseCallback *data = result.data;
  data->completed = true;
  data->accounts = std::move(accounts);
  result.data->status = error;
  return std::move(result);
}
} // namespace bnet
}   // namespace f4m_142665cf0
