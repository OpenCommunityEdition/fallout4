#include "f4_common.h"
#include <new>
#include <algorithm>


// 1.10.163: 0x142680240
namespace f4m_142680240 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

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
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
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

void FUN_142680b50(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiTop, HttpHeaderT&& arValue);

void FUN_142680240(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiBottom, HttpHeaderT&& arValue)
{
	__int64 iTop = aiHole;
	__int64 iIdx = 2 * aiHole + 2;
	for (; iIdx < aiBottom; iIdx = 2 * iIdx + 2) {
		if (*(apFirst + iIdx) < *(apFirst + (iIdx - 1)))
			--iIdx;
		*(apFirst + aiHole) = std::move(*(apFirst + iIdx));
		aiHole = iIdx;
	}
	if (iIdx == aiBottom) {
		*(apFirst + aiHole) = std::move(*(apFirst + (aiBottom - 1)));
		aiHole = aiBottom - 1;
	}
	FUN_142680b50(apFirst, aiHole, iTop, std::move(arValue));
}
}   // namespace f4m_142680240

// 1.10.163: 0x142680450
namespace f4m_142680450 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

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
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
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

template void std::_Insertion_sort1<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > >(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*);
}   // namespace f4m_142680450

// 1.10.163: 0x142680660
namespace f4m_142680660 {
struct Elem_142680660 { char data[32]; };

typedef bool (*Pred_142680660)(const Elem_142680660&, void*);

Elem_142680660* FUN_142680660(Elem_142680660* first, Elem_142680660* last, void** value, Pred_142680660 pred)
{
    int64_t count = last - first;
    while (count > 0) {
        int64_t half = count / 2;
        Elem_142680660* mid = first + half;
        if (pred(*mid, *value)) {
            first = mid + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_142680660

// 1.10.163: 0x1426806f0
namespace f4m_1426806f0 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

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
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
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
			m_kName = arOther.m_kName;
			m_kValue = arOther.m_kValue;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

typedef bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > HttpHeaderT;

void FUN_142680240(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiBottom, HttpHeaderT&& arValue);

void FUN_1426806f0(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64* apDiff, HttpHeaderT* apValue)
{
	__int64 iBottom = apLast - apFirst;
	for (__int64 iHole = iBottom / 2; 0 < iHole;) {
		--iHole;
		HttpHeaderT kValue = std::move(*(apFirst + iHole));
		FUN_142680240(apFirst, iHole, iBottom, std::move(kValue));
	}
}
}   // namespace f4m_1426806f0

// 1.10.163: 0x1426808a0
namespace f4m_1426808a0 {
struct Entry_1426808a0 {
    unsigned __int64 unk00, unk08, unk10, unk18;
};
void FUN_142680790(Entry_1426808a0*, Entry_1426808a0*, Entry_1426808a0*);

void FUN_1426808a0(Entry_1426808a0* first, Entry_1426808a0* middle, Entry_1426808a0* last)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        FUN_142680790(first, first + step, first + 2 * step);
        FUN_142680790(middle - step, middle, middle + step);
        FUN_142680790(last - 2 * step, last - step, last);
        FUN_142680790(first + step, middle, last - step);
    } else {
        FUN_142680790(first, middle, last);
    }
}
}   // namespace f4m_1426808a0

// 1.10.163: 0x142680b50
namespace f4m_142680b50 {
// src: PDB 1.10.155

int FUN_14259b790(const void* apFirst, const void* apSecond, size_t auiCount);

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
			int iResult = FUN_14259b790(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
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

template void std::_Push_heap<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, __int64, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >>(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, __int64, __int64, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >&&);
}   // namespace f4m_142680b50
