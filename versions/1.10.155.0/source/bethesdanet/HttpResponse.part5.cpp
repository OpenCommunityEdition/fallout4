#include "f4_common.h"
#include <new>
#include <algorithm>
#include <intrin.h>
#include <cstring>
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <vector>

// @f4 0x142680780
// ??$_Med3@PEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@std@@YAXPEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@00@Z
namespace f4m_142680790 {
// src: PDB 1.10.155

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}
	};

	int bnet_BasicSubString_Compare(const BasicSubString<char>* apFirst, const BasicSubString<char>* apSecond);

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName = arOther.m_kName;
			m_kValue = arOther.m_kValue;
		}

		bool operator<(const HttpHeader& arOther) const { return bnet_BasicSubString_Compare(&m_kName, &arOther.m_kName) < 0; }
	};
}

template void std::_Med3<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*>(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*);
}   // namespace f4m_142680790

// @f4 0x142680a20
// ??$_Pop_heap@PEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@std@@YAXPEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@0@Z
namespace f4m_142680a30 {
extern "C" void std_Adjust_heap(void* self, void* a, void* b, void* c);

extern "C" void std_Pop_heap(void* self, uint8_t* ptr)
{
    uint64_t tmp[4];
    tmp[0] = *reinterpret_cast<uint64_t*>(ptr - 0x20);
    tmp[1] = *reinterpret_cast<uint64_t*>(ptr - 0x18);
    tmp[2] = *reinterpret_cast<uint64_t*>(ptr - 0x10);
    tmp[3] = *reinterpret_cast<uint64_t*>(ptr - 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x20) = *reinterpret_cast<uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(ptr - 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
    *reinterpret_cast<uint64_t*>(ptr - 0x08) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    int64_t diff = reinterpret_cast<int64_t>(ptr) - reinterpret_cast<int64_t>(self);
    int64_t count = (diff - 0x20) >> 5;
    std_Adjust_heap(self, nullptr, reinterpret_cast<void*>(count), tmp);
}
}   // namespace f4m_142680a30

// @f4 0x142680ac0
// ??$_Pop_heap_0@PEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V12@@std@@YAXPEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@00@Z
namespace f4m_142680ad0 {
extern "C" void std_Adjust_heap(void* self, void* a, void* b, void* c);

extern "C" void std_Pop_heap_0(void* self, uint8_t* ptr)
{
    uint64_t tmp[4];
    tmp[0] = *reinterpret_cast<uint64_t*>(ptr - 0x20);
    tmp[1] = *reinterpret_cast<uint64_t*>(ptr - 0x18);
    tmp[2] = *reinterpret_cast<uint64_t*>(ptr - 0x10);
    tmp[3] = *reinterpret_cast<uint64_t*>(ptr - 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x20) = *reinterpret_cast<uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(ptr - 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
    *reinterpret_cast<uint64_t*>(ptr - 0x08) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    int64_t diff = reinterpret_cast<int64_t>(ptr) - reinterpret_cast<int64_t>(self);
    int64_t count = (diff - 0x20) >> 5;
    std_Adjust_heap(self, nullptr, reinterpret_cast<void*>(count), tmp);
}
}   // namespace f4m_142680ad0

// @f4 0x142680c70
// ??$_Sort@PEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@_J@std@@YAXPEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@0_J@Z
namespace f4m_142680c80 {
// src: PDB 1.10.155

int impl_StringUtil_Compare(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}

		size_t GetLength() const { return m_uiLength; }

		int LengthOrder(const BasicSubString& arOther) const
		{
			int iOrder = 0;
			if (m_uiLength != arOther.m_uiLength)
				iOrder = m_uiLength > arOther.m_uiLength ? 1 : -1;
			return iOrder;
		}

		int Compare(const BasicSubString& arOther) const
		{
			int iResult = impl_StringUtil_Compare(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
			if (iResult == 0)
				iResult = LengthOrder(arOther);
			return iResult;
		}
	};

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName.m_uiLength = arOther.m_kName.m_uiLength;
			m_kName.m_pData = arOther.m_kName.m_pData;
			m_kValue.m_pData = arOther.m_kValue.m_pData;
			m_kValue.m_uiLength = arOther.m_kValue.m_uiLength;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

typedef bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > HttpHeaderT;

std::pair<HttpHeaderT*, HttpHeaderT*> std_Unguarded_partition(HttpHeaderT* apFirst, HttpHeaderT* apLast);
void std_Make_heap(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64* apDiff, HttpHeaderT* apValue);
void std_Sort_heap(HttpHeaderT* apFirst, HttpHeaderT* apLast);
void std_Insertion_sort1(HttpHeaderT* apFirst, HttpHeaderT* apLast, HttpHeaderT* apValue);

void std_Sort(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64 aiIdeal)
{
	__int64 iCount;
	for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
		std::pair<HttpHeaderT*, HttpHeaderT*> kMid = std_Unguarded_partition(apFirst, apLast);
		aiIdeal /= 2;
		aiIdeal += aiIdeal / 2;
		if (kMid.first - apFirst < apLast - kMid.second) {
			std_Sort(apFirst, kMid.first, aiIdeal);
			apFirst = kMid.second;
		} else {
			std_Sort(kMid.second, apLast, aiIdeal);
			apLast = kMid.first;
		}
	}
	if (32 < iCount) {
		if (1 < apLast - apFirst)
			std_Make_heap(apFirst, apLast, 0, 0);
		std_Sort_heap(apFirst, apLast);
	} else if (1 < iCount) {
		std_Insertion_sort1(apFirst, apLast, 0);
	}
}
}   // namespace f4m_142680c80

// @f4 0x142680e60
// ??$_Umove@PEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@?$vector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2
namespace f4m_142680e70 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142680e70

// @f4 0x1426814a0
// ??$_Uninitialized_move@PEAV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@bnet@@@std@@@std@@YAPEAV?$H
namespace f4m_1426814b0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426814b0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426814b0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426814b0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426814b0

// @f4 0x142681620
// ??$lower_bound@PEBV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@PEBDP6A_NAEBV12@PEBD@Z@std@@YAPEBV?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@PEBV12@0AEBQEBDP6A_NAEBV12@PEBD@Z@Z
namespace f4m_142681630 {
void* std_Lower_bound(void* a, void* b, void* c, void* d, void* e);

// Calls std_Lower_bound with a null fifth argument.
void* std_lower_bound(void* a, void* b, void* c, void* d)
{
    return std_Lower_bound(a, b, c, d, 0);
}
}   // namespace f4m_142681630

// @f4 0x142681780
// ??0?$FixedString@$03$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142681790 {
void detail_FixedString_Append(void*, void*, void*);

void* impl_FixedString_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_142681790

// @f4 0x1426817b0
// ??0?$FixedString@$03$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426817c0 {
struct impl_FixedString_ctor_2;
void detail_FixedString_Append(impl_FixedString_ctor_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_ctor_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_ctor_2();
};

impl_FixedString_ctor_2::impl_FixedString_ctor_2() :
	bFlag(false)
{
	detail_FixedString_Append(this);
}
}   // namespace f4m_1426817c0

// @f4 0x1426817f0
// ??0?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_142681800 {
// src: PC_PDB_2019 0x142681800
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142681800 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142681800();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_142681800::FixedVectorImpl2_142681800()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_142681800

// @f4 0x142681830
// ??0?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_142681840 {
// src: PC_PDB_2019 0x142681840
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142681840 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142681840();
};

void detail_FixedString_Append_3(void* apThis);

FixedVectorImpl2_142681840::FixedVectorImpl2_142681840()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_3(this);
}
}   // namespace f4m_142681840

// @f4 0x142681870
// ??0?$FixedString@D$03$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142681880 {
void detail_FixedString_Append(void*, void*, void*);

void* detail_FixedString_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_142681880

// @f4 0x1426818a0
// ??0?$FixedString@D$03$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426818b0 {
struct detail_FixedString_ctor_2;
void detail_FixedString_Append(detail_FixedString_ctor_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_ctor_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_ctor_2();
};

detail_FixedString_ctor_2::detail_FixedString_ctor_2() :
	bFlag(false)
{
	detail_FixedString_Append(this);
}
}   // namespace f4m_1426818b0

// @f4 0x1426818e0
// ??0?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426818f0 {
// src: PC_PDB_2019 0x1426818f0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426818f0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426818f0();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_1426818f0::FixedVectorImpl2_1426818f0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_1426818f0

// @f4 0x142681920
// ??0?$FixedString@D$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_142681930 {
// src: PC_PDB_2019 0x142681930
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142681930 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142681930();
};

void detail_FixedString_Append_3(void* apThis);

FixedVectorImpl2_142681930::FixedVectorImpl2_142681930()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_3(this);
}
}   // namespace f4m_142681930

// @f4 0x142681a60
// ??0GeoLocation@HttpResponse@bnet@@QEAA@AEBU012@@Z
namespace f4m_142681a70 {
// src: reasoned name (no PDB entry). Copy constructor of a Bethesda.net record made of fixed-size strings: five small
// strings and two growable FixedString<char,32>/<char,64> fields, each copied by Append(source text, length).

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    };

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced): inline buffer, heap
    // storage once it outgrows it
    // src: reasoned (the heap storage of a growable FixedString: begin / last / end of the allocation)
    template <class CharT>
    class FixedStringStorage
    {
    public:
        FixedStringStorage() : m_pBegin(0), m_pLast(0), m_pEnd(0) {}
        ~FixedStringStorage();

        CharT* m_pBegin;  // 00
        CharT* m_pLast;   // 08
        CharT* m_pEnd;    // 10
    };

    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other) : m_length(0)
        {
            m_buffer[0] = 0;
            m_storage.m_pLast = m_storage.m_pBegin;
            Append(other.c_str(), other.m_length);
        }
        ~FixedString();

        const CharT* c_str() const { return m_storage.m_pEnd != m_storage.m_pBegin ? m_storage.m_pBegin : m_buffer; }

    private:
        void Append(const CharT* str, unsigned __int64 count);

        FixedStringStorage<CharT> m_storage;  // 00
        unsigned __int64 m_length;    // 18
        CharT m_buffer[N];            // 20
    };
}
}
}

// src: reasoned (the small bnet fixed string the record uses; its Append is unnamed)
class FixedString_142682310
{
public:
    FixedString_142682310(const FixedString_142682310& other) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(other.m_buffer, other.m_length);
    }

    void Append(const char* str, unsigned __int64 count);

private:
    bnet::_impl::StdAllocator<char> m_allocator;  // 00
    unsigned __int64 m_length;                    // 08
    char m_buffer[8];                             // 10
};

namespace HttpResponse_GeoLocation_ctor
{
    // src: reasoned (record of seven strings; its copy constructor is the target)
    struct StringRecord
    {
        StringRecord(const StringRecord& other);

        FixedString_142682310 sField00;                                                                   // 000
        bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > sField18;    // 018
        FixedString_142682310 sField58;                                                                   // 058
        FixedString_142682310 sField70;                                                                   // 070
        FixedString_142682310 sField88;                                                                   // 088
        bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > sFieldA0;    // 0A0
        FixedString_142682310 sField100;                                                                  // 100
    };
}

HttpResponse_GeoLocation_ctor::StringRecord::StringRecord(const StringRecord& other)
    : sField00(other.sField00), sField18(other.sField18), sField58(other.sField58), sField70(other.sField70),
      sField88(other.sField88), sFieldA0(other.sFieldA0), sField100(other.sField100)
{
}
}   // namespace f4m_142681a70

// @f4 0x142681c40
// ??0HttpResponse@bnet@@QEAA@PEBDPEBE_KAEBV?$CustomArrayAllocator@VElementNode@bnet@@@1@@Z
namespace f4m_142681c50 {
// Stand-in for bnet::DataMap; the shared symbol map binds its constructor name to 0x1426cd9f0.  // src: PC_PDB_2019 0x1426cd9f0
class Request_1426cd9f0
{
public:
    Request_1426cd9f0(const char* data, unsigned __int64 size, void* const& allocator);

    unsigned char m_data[0x17e0];
};

namespace bnet {

template <class T>
struct StdAllocator
{
};

namespace _impl {

namespace _detail {

// bnet::_impl::_detail::FixedString<char,512,0,0,bnet::_impl::StdAllocator<char>>  // src: PDB 1.10.155
template <class C, int N, int A, int B, class Alloc>
struct FixedString
{
    struct FakeVector
    {
        void* m_data;
    };

    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }
    ~FixedString();

    FakeVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];
};

}

template <int N, int A, int B, class Alloc>
struct FixedString : _detail::FixedString<char, N, A, B, Alloc>
{
};

}

struct ElementNode
{
};

template <class T>
class CustomArrayAllocator
{
};

// bnet::HttpResponse  // src: PDB 1.10.155
class HttpResponse
{
public:
    HttpResponse(char* statusLine, unsigned char* body, unsigned __int64 bodySize,
                 CustomArrayAllocator<ElementNode>& allocator);

    unsigned __int64 m_state;        // 0x00
    void* m_field08;                 // 0x08
    void* m_field10;                 // 0x10
    int m_status;                    // 0x18
    _impl::FixedString<512, 0, 0, StdAllocator<char> > m_message;  // 0x20
    void* m_field230;                // 0x230
    void* m_field238;                // 0x238
    void* m_field240;                // 0x240
    void* m_field248;                // 0x248
    unsigned char m_pad250[0x400];   // 0x250
    Request_1426cd9f0 m_map;         // 0x650
    unsigned char* m_body;           // 0x1e30
    unsigned __int64 m_bodySize;     // 0x1e38
};

}

// bnet::HttpResponse::ParseResponseString(char*)  // src: PDB 1.10.155
void bnet_HttpResponse_ParseResponseString(void* self, char* statusLine);

// bnet::HttpResponse::HttpResponse(char*,uchar*,unsigned __int64,bnet::CustomArrayAllocator<bnet::ElementNode>&)  // src: PDB 1.10.155
bnet::HttpResponse::HttpResponse(char* statusLine, unsigned char* body, unsigned __int64 bodySize,
                                 bnet::CustomArrayAllocator<bnet::ElementNode>& allocator)
    : m_state(5),
      m_field08(nullptr),
      m_field10(nullptr),
      m_status(-1),
      m_field230(nullptr),
      m_field238(nullptr),
      m_field240(nullptr),
      m_field248(nullptr),
      m_map((const char*)body, bodySize, *(void* const*)&allocator)
{
    __nop();
    m_body = body;
    m_bodySize = bodySize;
    bnet_HttpResponse_ParseResponseString(this, statusLine);
}
}   // namespace f4m_142681c50

// @f4 0x142681da0
// ??1?$FixedString@$0BHHA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142681db0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142681db0

// @f4 0x142681dd0
// ??1?$FixedString@D$0BHHA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142681de0 {
typedef void (*FreeFunction)(void* memory);

extern FreeFunction DAT_1465a34c0;  // installed memory release hook

// Vector-like buffer: begin, end and capacity end.
struct Buffer
{
    void* first;
    void* last;    // 0x08
    void* end;     // 0x10

    void detail_FixedString_dtor();
};

// Releases the storage through the installed hook and empties the buffer.
void Buffer::detail_FixedString_dtor()
{
    if (first)
    {
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142681de0

// @f4 0x142681e00
// ??1?$FixedVector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@$0CA@$00V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142681e10 {
extern unsigned __int64 DAT_1465a34c0;

struct FixedVectorHeader
{
    void *begin;
    void *end;
    void *capacity;
    __int64 size;
};

void impl_FixedVector_dtor(FixedVectorHeader *thisPtr)
{
    void *begin = thisPtr->begin;
    if (begin != thisPtr->end)
        thisPtr->end = begin;
    thisPtr->size = 0;
    if (begin != nullptr)
    {
        ((void(*)(void *))DAT_1465a34c0)(begin);
        thisPtr->begin = nullptr;
        thisPtr->end = nullptr;
        thisPtr->capacity = nullptr;
    }
}
}   // namespace f4m_142681e10

// @f4 0x142681e50
// ??1?$vector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142681e60 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142681e60

// @f4 0x142681e80
// ??1DataMap@bnet@@QEAA@XZ
namespace f4m_142681e90 {

extern void (*DAT_1465a34c0)(void*);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    void* first;
    void* last;
    void* limit;
};

struct SubObject
{
    ~SubObject();
};

struct ManagedObject_142681e90
{
    HeapVector block;
    uint8_t unk18[0x17a0];
    SubObject subObject;    // +0x17b8
};

void bnet_DataMap_dtor(ManagedObject_142681e90* object, uint64_t first, uint64_t second, uint64_t third)
{
    object->~ManagedObject_142681e90();
}

}   // namespace f4m_142681e90

// @f4 0x142681ed0
// ??1ElementNode@bnet@@QEAA@XZ
namespace f4m_142681ee0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void impl_Array_dtor(void*);

void bnet_ElementNode_dtor(Object* apArg1)
{
    impl_Array_dtor(&apArg1->m28);
}
}   // namespace f4m_142681ee0

// @f4 0x142681ee0
// ??1GeoLocation@HttpResponse@bnet@@QEAA@XZ
namespace f4m_142681ef0 {
// src: reasoned name -- releases two three-pointer blocks held by the object
// through the registered cleanup callback, clearing each block afterwards.
typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

struct Holder {
    void* field00;
    void* field08;
    void* field10;
    void* block18;
    void* block20;
    void* block28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* blockA0;
    void* blockA8;
    void* blockB0;

    void HttpResponse_GeoLocation_dtor();
};

void Holder::HttpResponse_GeoLocation_dtor()
{
    if (this->blockA0) {
        DAT_1465a34c0(this->blockA0);
        this->blockA0 = nullptr;
        this->blockA8 = nullptr;
        this->blockB0 = nullptr;
    }
    if (this->block18) {
        DAT_1465a34c0(this->block18);
        this->block18 = nullptr;
        this->block20 = nullptr;
        this->block28 = nullptr;
    }
}
}   // namespace f4m_142681ef0

// @f4 0x142681f60
// ??4?$FixedString@$03$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_142681f70 {
extern "C" void detail_FixedString_Append(void* dst, const char* src, void* ptr);

struct _Base_142681f70 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_142681f70 : _Base_142681f70 {
    char buf[8];

    _MoveObj_142681f70* MoveConstruct_142681f70(_MoveObj_142681f70* rhs);
};

// Move-constructs by zeroing destination, transferring payload via detail_FixedString_Append, and clearing source.
// src: reasoned name
_MoveObj_142681f70* _MoveObj_142681f70::MoveConstruct_142681f70(_MoveObj_142681f70* rhs) {
    ptr = 0;
    buf[0] = 0;
    detail_FixedString_Append(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_142681f70

// @f4 0x142681fb0
// ??4?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_142681fc0 {
struct impl_FixedString_op_assign;
void detail_FixedString_Append_4(impl_FixedString_op_assign* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_op_assign
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_op_assign();
};

impl_FixedString_op_assign::impl_FixedString_op_assign() :
	bFlag(false)
{
	detail_FixedString_Append_4(this);
}
}   // namespace f4m_142681fc0

// @f4 0x142681fe0
// ??4?$FixedString@D$03$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142681ff0 {
extern "C" void detail_FixedString_Append(void* dst, const char* src, void* ptr);

struct _Base_142681ff0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_142681ff0 : _Base_142681ff0 {
    char buf[8];

    _MoveObj_142681ff0* MoveConstruct_142681ff0(_MoveObj_142681ff0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via detail_FixedString_Append, and clearing source.
// src: reasoned name
_MoveObj_142681ff0* _MoveObj_142681ff0::MoveConstruct_142681ff0(_MoveObj_142681ff0* rhs) {
    ptr = 0;
    buf[0] = 0;
    detail_FixedString_Append(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_142681ff0

// @f4 0x142682030
// ??4?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_142682040 {
struct detail_FixedString_op_assign;
void detail_FixedString_Append_4(detail_FixedString_op_assign* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_op_assign
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_op_assign();
};

detail_FixedString_op_assign::detail_FixedString_op_assign() :
	bFlag(false)
{
	detail_FixedString_Append_4(this);
}
}   // namespace f4m_142682040

// @f4 0x142682090
// ??8?$BasicSubString@D@bnet@@QEBA_NAEBV01@@Z
namespace f4m_1426820a0 {
// Character compare over `count` characters (memcmp-like); not named in the map yet.
extern int impl_StringUtil_Compare(const char* lhs, const char* rhs, unsigned __int64 count);

namespace bnet
{
    // Non-owning view of a character range (data pointer + length), as used by bnet::HttpHeader.
    template <class T>
    class BasicSubString
    {
    public:
        const T*         m_data;    // 00
        unsigned __int64 m_length;  // 08

        unsigned __int64 Length() const { return m_length; }

        int Compare(const BasicSubString& rhs) const
        {
            int result = impl_StringUtil_Compare(m_data, rhs.m_data, std::min(Length(), rhs.Length()));
            if (result == 0 && Length() != rhs.Length())
                return Length() > rhs.Length() ? 1 : -1;
            return result;
        }
    };
}

// Equality of two bnet::BasicSubString<char>: same length and same characters.
bool bnet_BasicSubString_op_equals(const bnet::BasicSubString<char>& lhs, const bnet::BasicSubString<char>& rhs)
{
    return lhs.Length() == rhs.Length() && lhs.Compare(rhs) == 0;
}
}   // namespace f4m_1426820a0

// @f4 0x142682120
// ??8?$BasicSubString@D@bnet@@QEBA_NPEBD@Z
namespace f4m_142682130 {
size_t impl_StringUtil_CodePointLength(const char* str);
int impl_StringUtil_Compare(const char* lhs, const char* rhs, size_t count);

struct StringView
{
    const char* data;
    size_t length;

    StringView(const char* str) : data(str), length(impl_StringUtil_CodePointLength(str)) {}

    size_t size() const { return length; }

    int compare(const StringView& other) const
    {
        size_t cmpLen = (std::min)(size(), other.size());
        int cmp = impl_StringUtil_Compare(data, other.data, cmpLen);
        if (cmp != 0) {
            return cmp;
        }
        int res = 0;
        if (length != other.length) {
            res = (length > other.length) ? 1 : -1;
        }
        return res;
    }

    bool bnet_BasicSubString_op_equals_2(const char* str) const;
};

bool StringView::bnet_BasicSubString_op_equals_2(const char* str) const
{
    StringView other(str);
    return length == other.length && compare(other) == 0;
}
}   // namespace f4m_142682130

// @f4 0x1426821e0
// ??M?$BasicSubString@D@bnet@@QEBA_NAEBV01@@Z
namespace f4m_1426821f0 {
int32_t bnet_BasicSubString_Compare(void* a, void* b, void* c, void* d);

// True when bnet_BasicSubString_Compare returns a negative value.
bool bnet_BasicSubString_op_less(void* a, void* b, void* c, void* d)
{
    return bnet_BasicSubString_Compare(a, b, c, d) < 0;
}
}   // namespace f4m_1426821f0

// @f4 0x142682200
// ??M?$BasicSubString@D@bnet@@QEBA_NPEBD@Z
namespace f4m_142682210 {
extern "C" uint64_t impl_StringUtil_CodePointLength(uint64_t);
extern "C" uint32_t impl_StringUtil_Compare(void*, void*, uint64_t);

struct SubString
{
    char* m0;
    uint64_t m8;
};

bool bnet_BasicSubString_op_less_2(const SubString* a1, const char* a2)
{
    uint64_t u2 = impl_StringUtil_CodePointLength((uint64_t)a2);
    uint64_t rdi = u2;
    uint64_t r9 = a1->m8;
    uint64_t h30 = rdi;
    uint64_t h38 = r9;
    uint64_t* r8 = (rdi < r9) ? &h30 : &h38;
    auto t1 = (void*)a2;
    int ecx = impl_StringUtil_Compare(a1->m0, t1, *r8);
    if (ecx == 0)
    {
        uint64_t rax = a1->m8;
        if (rax != rdi)
        {
            ecx |= -1;
            if (rax > rdi)
                ecx = 1;
        }
    }
    return ecx < 0;
}
}   // namespace f4m_142682210

// @f4 0x142682280
// ??M?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@QEBA_NAEBV01@@Z
namespace f4m_142682290 {
int32_t bnet_BasicSubString_Compare(void* a, void* b, void* c, void* d);

// True when bnet_BasicSubString_Compare returns a negative value.
bool bnet_HttpHeader_op_less(void* a, void* b, void* c, void* d)
{
    return bnet_BasicSubString_Compare(a, b, c, d) < 0;
}
}   // namespace f4m_142682290

// @f4 0x1426822c0
// ??_GElementNode@bnet@@QEAAPEAXI@Z
namespace f4m_1426822d0 {
struct Object_1426822d0 {
    char pad00[0x28];
    char member[8];  // 28
};
void impl_Array_clear(void* member, void* value);
void op_delete(void* memory);

// Destroys the member at +0x28 (impl_Array_clear), freeing the object when flags bit 0 is set.
Object_1426822d0* FUN_1426822c0(Object_1426822d0* object, uint32_t flags)
{
    impl_Array_clear(object->member, 0);
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_1426822d0

// @f4 0x142682300
// ?Append@?$FixedString@D$03$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_142682310 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern void bnet_Logger_Log(int32_t level, const char* tag, const char* msg);

struct FixedString_142682310 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x4];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_142682310::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x3)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log(4, DAT_1430383c0, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x3) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142682310

// @f4 0x142682460
// ?Compare@?$BasicSubString@D@bnet@@AEBAHAEBV12@@Z
namespace f4m_142682470 {
int impl_StringUtil_Compare(const void* a, const void* b, size_t count);

struct StringView_142682470
{
    const char* data;   // 0x00
    size_t length;      // 0x08
};

static const size_t& Min(const size_t& a, const size_t& b)
{
    return b < a ? b : a;
}

int bnet_BasicSubString_Compare(const StringView_142682470* a, const StringView_142682470* b)
{
    size_t lengthB = b->length;
    size_t lengthA = a->length;
    int result = impl_StringUtil_Compare(a->data, b->data, Min(lengthA, lengthB));
    if (result == 0 && a->length != b->length)
        result = a->length > b->length ? 1 : -1;
    return result;
}
}   // namespace f4m_142682470

// @f4 0x1426824d0
// ?CopyStaticToDynamic@?$FixedVector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@$0CA@$00V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@_impl@bnet@@AEAAX_K@Z
namespace f4m_1426824e0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426824e0 { uint64_t v[4]; };

struct DynArray_1426824e0;
extern void std_vector_Reallocate(DynArray_1426824e0* self, size_t count);
extern void std_vector_Reserve(DynArray_1426824e0* self, size_t count);

static inline void Construct_1426824e0(Elem_1426824e0* dst, const Elem_1426824e0& src) { new (dst) Elem_1426824e0(src); }

struct DynArray_1426824e0 {
    Elem_1426824e0* m_first;
    Elem_1426824e0* m_last;
    Elem_1426824e0* m_end;
    size_t m_inlineSize;
    Elem_1426824e0 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426824e0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x7ffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426824e0& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_Reserve(this, 1);
            }
            Construct_1426824e0(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_Reserve(this, 1);
            }
            Construct_1426824e0(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426824e0

// @f4 0x1426825f0
// ?DeleteArray@?$CustomArrayAllocator@VElementNode@bnet@@@bnet@@QEAAXPEAVElementNode@2@_K@Z
namespace f4m_142682600 {
// One 0x48-byte record handed to the sub-object reset.  src: reasoned name
struct Record
{
    uint8_t m_auGap00[0x28];
    uint8_t m_auField28[0x20];
};

extern "C" void impl_Array_clear(uint8_t* pField, uint32_t uiFlags);

// Resets every record of the batch, then forwards the batch to the owner's
// second virtual slot.  src: reasoned name
void bnet_CustomArrayAllocator_DeleteArray(void** ppOwner, Record* pRecords, uint64_t uiCount)
{
    if (uiCount != 0)
    {
        Record* pRecord = pRecords;
        for (uint64_t i = 0; i < uiCount; i++)
        {
            if (pRecord != 0)
                impl_Array_clear(pRecord->m_auField28, 0);
            pRecord++;
        }
    }

    void* pOwner = *ppOwner;
    ((void (__fastcall*)(void*, Record*))(*(void***)pOwner)[1])(pOwner, pRecords);
}
}   // namespace f4m_142682600

// @f4 0x142682660
// ?GetCode@HttpResponse@bnet@@QEBAHXZ
namespace f4m_142682670 {
struct Response_142682670
{
    char pad00[0x1790];
    char table[0x48];           // 0x1790
};

struct Client_142682670
{
    char pad00[0x18];
    uint32_t statusCode;        // 0x18
    char pad1c[0x650 - 0x1c];
    Response_142682670 response;    // 0x650

    int bnet_HttpResponse_GetCode();
};

void bnet_DataMap_Initialize(Response_142682670* response);
int bnet_ElementNode_GetInteger(void* table, const char* key, uint32_t* out);

int Client_142682670::bnet_HttpResponse_GetCode()
{
    if (statusCode != 0xffffffff)
        return statusCode;
    uint32_t code = 0;
    uint32_t result = 0;
    Response_142682670* r = &response;
    bnet_DataMap_Initialize(r);
    if (bnet_ElementNode_GetInteger(r->table, "platform.response.status_code", &code) == 0)
        return code;
    bnet_DataMap_Initialize(r);
    if (bnet_ElementNode_GetInteger(r->table, "platform.code", &code) == 0)
        return code;
    bnet_DataMap_Initialize(r);
    if (bnet_ElementNode_GetInteger(r->table, "status_code", &code) == 0)
        return code;
    bnet_DataMap_Initialize(r);
    if (bnet_ElementNode_GetInteger(r->table, "code", &code) == 0)
        result = code;
    return result;
}
}   // namespace f4m_142682670

// @f4 0x142682750
// ?GetData@HttpResponse@bnet@@QEBAAEBVElementNode@2@XZ
namespace f4m_142682760 {
extern "C" {
    void bnet_DataMap_Initialize(void* self);
}

void* bnet_HttpResponse_GetData(void* self) {
    void* rbx = (uint8_t*)self + 0x650;
    bnet_DataMap_Initialize(rbx);
    return (uint8_t*)rbx + 0x1790;
}
}   // namespace f4m_142682760

// @f4 0x142682780
// ?GetErrorMessage@HttpResponse@bnet@@QEBA?AVJsonSubString@2@XZ
namespace f4m_142682790 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0;
    uint8_t pad4[36];
    void* __restrict m28;
    uint8_t pad30[0x620];
    uint8_t pad651[0x178f];
    unsigned char m650;
    unsigned char m1de0;
    uint8_t pad1de1[0x4f];
    void* m1e30;
    void* m1e38;
    Object2* bnet_HttpResponse_GetErrorMessage(Object2* apData);
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_143067870[];
extern unsigned char DAT_142d12238[];
void bnet_DataMap_Initialize(void*);
int bnet_ElementNode_GetString(void*, const char*, void*);

Object2* Object::bnet_HttpResponse_GetErrorMessage(Object2* apData)
{
    Object2* result = apData;
    void* value1 = this->m28;
    if (value1)
    {
        auto t1 = (uint8_t*)this;
        void* __restrict value2 = t1 + 0x30;
        result->m8 = value1;
        result->m0 = value2;
        return result;
    }

    Object3 value3;
    value3.m0 = 0;
    value3.m8 = 0;
    auto t2 = (uint8_t*)this;
    void* value4 = t2 + 1616u;
    void* value5 = (uint8_t*)this + 0x1de0;

    bnet_DataMap_Initialize(value4);
    int result2 = bnet_ElementNode_GetString(value5, (const char*)DAT_143067870, &value3);
    if (result2 == 0)
    {
        (&result->m0)[0] = value3.m0;
        result->m8 = value3.m8;
        return result;
    }

    bnet_DataMap_Initialize(value4);
    int result3 = bnet_ElementNode_GetString(value5, (const char*)DAT_142d12238, &value3);
    if (0 == result3)
    {
        result->m0 = (&value3.m0)[0];
        result->m8 = value3.m8;
        return result;
    }

    if (this->m0 > 2)
    {
        void* value10 = this->m1e30;
        void* value11 = this->m1e38;
        (&result->m0)[0] = value10;
        result->m8 = value11;
        return result;
    }

    result->m0 = 0;
    result->m8 = 0;
    return result;
}
}   // namespace f4m_142682790

// @f4 0x1426836d0
// ?_Reallocate@?$vector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426836e0 {
// src: reasoned name (VS2012 std::vector<T, bnet::_impl::StdAllocator<T>>::_Reallocate for a 32-byte element): moves the
// elements into a new block of the requested capacity and frees the old one.

namespace bnet
{
    extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook
    extern void (*DAT_1465a34c0)(void* p);                  // bnet free hook

    namespace _impl
    {
        // src: reasoned (bnet::_impl::StdAllocator<T>: forwards to the bnet allocation hooks)
        template <class T>
        struct StdAllocator
        {
            T* allocate(size_t count) { return (T*)impl_Memory_s_allocator(count * sizeof(T)); }
            void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
        };
    }
}

struct _Nonscalar_ptr_iterator_tag
{
};

// std::_Ptr_cat: the iterator category of a pointer pair (an empty tag object)
template <class T1, class T2>
inline _Nonscalar_ptr_iterator_tag _Ptr_cat(T1&, T2&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// 32-byte bnet record (contents not used here)
struct Record32
{
    Record32(const Record32& other);
    ~Record32() {}

    unsigned __int64 words[4];
};

typedef bnet::_impl::StdAllocator<Record32> Record32Allocator;

// std::_Uninit_move<Record32*, Record32*, Record32Allocator, Record32>
Record32* std_Uninit_move(Record32* first, Record32* last, Record32* dest, Record32Allocator& al, Record32* valType,
                        _Nonscalar_ptr_iterator_tag tag);

class Record32Vector
{
public:
    Record32Allocator _Getal() const { return Record32Allocator(); }

    void _Reallocate(size_t _Count);

    Record32* _Myfirst;   // 00
    Record32* _Mylast;    // 08
    Record32* _Myend;     // 10
};

void Record32Vector::_Reallocate(size_t _Count)
{
    Record32* _Ptr = _Getal().allocate(_Count);

    try
    {
        Record32Allocator al = _Getal();
        std_Uninit_move(_Myfirst, _Mylast, _Ptr, al, (Record32*)0, _Ptr_cat(_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Getal().deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0)
        _Getal().deallocate(_Myfirst, _Myend - _Myfirst);

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426836e0

// @f4 0x142683770
// ?_Reserve@?$vector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_142683780 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142683de0 {
    char data[0x20];
};
struct Vector_142683de0 {
    Element_142683de0* first;
    Element_142683de0* last;
    Element_142683de0* end;
};
void std_vector_Reallocate(Vector_142683de0* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_142683780(const Vector_142683de0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x20-byte elements (reallocation by std_vector_Reallocate).
void std_vector_Reserve(Vector_142683de0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, GrowTo_142683780(vector, size + count));
    }
}
}   // namespace f4m_142683780

// @f4 0x142683800
// ?_Tidy@?$vector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_142683810 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142683810

// @f4 0x142683840
// ?_Xlen@?$vector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_142683850 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142683850

// @f4 0x142683b30
// ?push_back@?$FixedVector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@$0CA@$00V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAV?$HttpHeader@V?$
namespace f4m_142683b40 {
struct Element_142683b40
{
    Element_142683b40(const Element_142683b40& o) throw() : a(o.a), b(o.b), c(o.c), d(o.d) {}
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct DynArray_1426824e0
{
    void MigrateToDynamic(uint64_t count) throw();

    Element_142683b40* first;       // 0x00
    Element_142683b40* last;        // 0x08
    uint64_t pad10;
    uint64_t count;                 // 0x18
    Element_142683b40 inlineData[32];   // 0x20

    void impl_FixedVector_push_back(const Element_142683b40* element);
};

void std_vector_push_back(DynArray_1426824e0* self, const Element_142683b40* element) throw();

void DynArray_1426824e0::impl_FixedVector_push_back(const Element_142683b40* element)
{
    if (first == last)
    {
        uint64_t needed = count + 1;
        if (needed > 0x20)
        {
            MigrateToDynamic(needed);
            std_vector_push_back(this, element);
            count = last - first;
            return;
        }
        new (&inlineData[needed - 1]) Element_142683b40(*element);
        ++count;
        return;
    }
    std_vector_push_back(this, element);
    count = last - first;
}
}   // namespace f4m_142683b40

// @f4 0x142683bc0
// ?push_back@?$vector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@std@@QEAAX$$QEAV?$HttpHeader@V?$BasicSubString@D@bne
namespace f4m_142683bd0 {
extern "C" void std_vector_Reserve(void* self, int a);

struct Cls_142683bd0 {
    void* begin;
    void* end;
    void* capacityEnd;
};

extern "C" void std_vector_push_back(Cls_142683bd0* self, uint64_t index)
{
    void* rax = self->end;
    void* rdi = reinterpret_cast<void*>(index);
    if (index < reinterpret_cast<uint64_t>(rax) &&
        reinterpret_cast<uint64_t>(self->begin) <= index) {
        rdi = reinterpret_cast<void*>(index - reinterpret_cast<uint64_t>(self->begin));
        if (rax == self->capacityEnd) {
            std_vector_Reserve(self, 1);
        }
        rdi = reinterpret_cast<void*>(reinterpret_cast<uint64_t>(rdi) & 0xffffffffffffffe0ULL);
        rdi = reinterpret_cast<void*>(reinterpret_cast<uint64_t>(rdi) + reinterpret_cast<uint64_t>(self->begin));
    } else {
        if (rax == self->capacityEnd) {
            std_vector_Reserve(self, 1);
        }
    }
    void* rcx = self->end;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 8) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 8);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x18);
    }
    self->end = reinterpret_cast<uint8_t*>(self->end) + 0x20;
}
}   // namespace f4m_142683bd0

// @f4 0x142683c50
// ?reserve@?$FixedString@D$03$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142683c60 {
// Global state consulted before the notice is emitted.  src: executable data symbols
extern void*  bnet_Logger_s_logFct;
extern int    bnet_Logger_s_minSeverity;
extern int    bnet_Logger_s_maxDetail;
extern char   DAT_1430383c0;
extern char   DAT_14303b180;
extern char   DAT_1430679d0;

// Stand-in for the owning object; this arrives in rcx.  src: calling convention
struct LogTarget {
    void detail_FixedString_reserve(uint64_t count);
};

// Emits the notice.  src: callee named in the pack
void bnet_Logger_Log(int level, const void* fmt, const void* arg);

void LogTarget::detail_FixedString_reserve(uint64_t count)
{
    if (count <= 4)
        return;
    int level = bnet_Logger_s_minSeverity;
    if (bnet_Logger_s_logFct == 0)
        return;
    if (level <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, &DAT_1430383c0, &DAT_14303b180);
    }
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        return bnet_Logger_Log(4, &DAT_1430383c0, &DAT_1430679d0);
    }
}
}   // namespace f4m_142683c60

// @f4 0x142683ce0
// ?reserve@?$FixedString@D$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142683cf0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142683cf0 {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log(int level, const char* file, const char* message);
void std_vector_Reallocate_2(Bytes_142683cf0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x40.
void detail_FixedString_reserve_2(Bytes_142683cf0* bytes, size_t count)
{
    if (count > 0x40) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_2(bytes, count);
        }
    }
}
}   // namespace f4m_142683cf0

// @f4 0x142683d70
// ?reserve@?$FixedVector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@$0CA@$00V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_142683d80 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142683de0 {
    char data[0x20];
};
struct Vector_142683de0 {
    Element_142683de0* first;
    Element_142683de0* last;
    Element_142683de0* end;
};
void std_vector_Reallocate(Vector_142683de0* vector, size_t count);

// Reserves room for count 0x20-byte elements.
inline void Reserve_142683d80(Vector_142683de0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (32 when empty).
void impl_FixedVector_reserve(Vector_142683de0* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 32;
    if (count > capacity) {
        Reserve_142683d80(vector, count);
    }
}
}   // namespace f4m_142683d80

// @f4 0x142683dd0
// ?reserve@?$vector@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$BasicSubString@D@bnet@@V12@@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_142683de0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142683de0 {
    char data[0x20];
};
struct Vector_142683de0 {
    Element_142683de0* first;
    Element_142683de0* last;
    Element_142683de0* end;
};
void std_vector_Reallocate(Vector_142683de0* vector, size_t count);

// Reserves room for count 32-byte elements.
void std_vector_reserve(Vector_142683de0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_142683de0
