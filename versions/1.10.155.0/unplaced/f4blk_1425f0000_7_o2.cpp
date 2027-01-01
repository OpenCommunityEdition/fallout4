#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>


// 1.10.163: 0x1425f7310
namespace f4m_1425f7310 {
// src: PDB 1.10.155  bnet::NetworkLoop
struct NetworkLoop;

typedef void (*NetworkLoopDestroy_t)(NetworkLoop* loop, int freeMemory);

struct NetworkLoopVtable
{
    NetworkLoopDestroy_t destroy;
};

struct NetworkLoop
{
    NetworkLoopVtable* vtbl;
    char pad[0xd590 - sizeof(void*)];
};

// src: PDB 1.10.155
// bnet::_impl::Array<bnet::NetworkLoop,bnet::Network::NetworkLoopArrayAllocator>
struct NetworkLoopArray
{
    char allocator[0xd048];
    unsigned __int64 count;
    NetworkLoop* data;
};

typedef void (*NetworkLoopArrayFree_t)(void* block);

extern NetworkLoopArrayFree_t DAT_1465a34c0;
extern void* FUN_1425f5270(NetworkLoopArray* self, unsigned __int64 count);

// Destroys the current elements, releases their storage and resizes the array
// to the requested count (zero means empty).
// src: PDB 1.10.155  Array<NetworkLoop,...>::clear(unsigned __int64)
void FUN_1425f7310(NetworkLoopArray* self, unsigned __int64 size)
{
    NetworkLoop* data = self->data;
    if (data)
    {
        unsigned __int64 n = self->count;
        if (n != 0)
        {
            NetworkLoop* loop = self->data;
            do
            {
                if (loop)
                    loop->vtbl->destroy(loop, 0);
                ++loop;
            } while (--n != 0);
        }
        DAT_1465a34c0(data);
    }
    if (size)
    {
        self->data = (NetworkLoop*)FUN_1425f5270(self, size);
    }
    else
    {
        self->data = 0;
    }
    self->count = size;
}
}   // namespace f4m_1425f7310

// 1.10.163: 0x1425f73d0
namespace f4m_1425f73d0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_FUN_1425ed7e0
{
    char bytes[0x20];
    ~Elem_FUN_1425ed7e0();
};

struct Holder_1425f73d0
{
    char pad00[0x88];
    uint64_t count;                 // 0x88
    Elem_FUN_1425ed7e0* items;      // 0x90

    void SetCount(uint64_t n);
};

Elem_FUN_1425ed7e0* FUN_1425f5320(Holder_1425f73d0* self, uint64_t n);

void Holder_1425f73d0::SetCount(uint64_t n)
{
    Elem_FUN_1425ed7e0* p = items;
    if (p)
    {
        uint64_t c = count;
        if (c)
        {
            Elem_FUN_1425ed7e0* it = p;
            do
            {
                if (it)
                    it->~Elem_FUN_1425ed7e0();
                ++it;
                --c;
            } while (c);
        }
        DAT_1465a34c0(p);
    }
    Elem_FUN_1425ed7e0* a = 0;
    if (n)
        a = FUN_1425f5320(this, n);
    count = n;
    items = a;
}
}   // namespace f4m_1425f73d0

// 1.10.163: 0x1425f7860
namespace f4m_1425f7860 {
namespace bnet {

struct NetworkErrorEntry {
    unsigned __int64 uiCode;
    unsigned __int64 uiReserved;
    unsigned __int64 uiLength;
    char acText[0x100];
};

}  // namespace bnet

typedef std::vector<bnet::NetworkErrorEntry> NetworkErrorVector;

bnet::NetworkErrorEntry* FUN_1425ef2e0(
    bnet::NetworkErrorEntry* apFirst,
    bnet::NetworkErrorEntry* apLast,
    bnet::NetworkErrorEntry* apDest,
    std::_Nonscalar_ptr_iterator_tag);

template <class InIt, class OutIt>
inline OutIt MoveNetworkErrors(InIt apFirst, InIt apLast, OutIt apDest)
{
    return FUN_1425ef2e0(apFirst, apLast, apDest, std::_Ptr_cat(apFirst, apDest));
}

struct NetworkErrorFixedVector {
    bool IsUsingStaticBuffer() const { return kHeap._Myfirst == kHeap._Mylast; }
    bnet::NetworkErrorEntry* begin() { return !IsUsingStaticBuffer() ? &*kHeap.begin() : acStatic; }
    bnet::NetworkErrorEntry* end() { return !IsUsingStaticBuffer() ? &*kHeap.begin() + uiCount : acStatic + uiCount; }
    bnet::NetworkErrorEntry* erase(const bnet::NetworkErrorEntry* apFirst, const bnet::NetworkErrorEntry* apLast);

    NetworkErrorVector::iterator EraseHeap(NetworkErrorVector::const_iterator akFirst, NetworkErrorVector::const_iterator akLast)
    {
        if (akFirst == kHeap.begin() && akLast == kHeap.end()) {
            kHeap.clear();
        } else if (akFirst != akLast) {
            NetworkErrorVector::iterator kFirst = kHeap._Make_iter(akFirst);
            NetworkErrorVector::iterator kLast = kHeap._Make_iter(akLast);
            if (kFirst != kLast) {
                bnet::NetworkErrorEntry* pEnd = MoveNetworkErrors(kLast._Ptr, kHeap._Mylast, kFirst._Ptr);
                kHeap._Mylast = pEnd;
            }
        }
        return kHeap._Make_iter(akFirst);
    }

    NetworkErrorVector kHeap;
    unsigned __int64 uiCount;
    bnet::NetworkErrorEntry acStatic[3];
};

// src: reasoned name 0x1425f7860: bnet::_impl::FixedVector<NetworkErrorEntry, 3>::erase(first, last)
bnet::NetworkErrorEntry* NetworkErrorFixedVector::erase(const bnet::NetworkErrorEntry* apFirst, const bnet::NetworkErrorEntry* apLast)
{
    if (!IsUsingStaticBuffer()) {
        NetworkErrorVector::iterator kIt = EraseHeap(kHeap.begin() + (apFirst - &*kHeap.begin()), kHeap.begin() + (apLast - &*kHeap.begin()));
        bnet::NetworkErrorEntry* pResult = begin() + (kIt - kHeap.begin());
        uiCount = kHeap.size();
        return pResult;
    }

    // Q14: separate pointer for the static base matches the register assignment of the base and position.
    bnet::NetworkErrorEntry* const pStatic = acStatic;
    bnet::NetworkErrorEntry* pPosition = acStatic + (apFirst - pStatic);
    if (apFirst == pStatic && apLast == acStatic + uiCount) {
        uiCount = 0;
    } else if (apFirst != apLast) {
        const unsigned __int64 uiErased = apLast - apFirst;
        // Q14: explicit temporaries for the move range match the argument register schedule.
        bnet::NetworkErrorEntry* pLast = pPosition + uiErased;
        bnet::NetworkErrorEntry* pEnd = end();
        MoveNetworkErrors(pLast, pEnd, pPosition);
        uiCount -= uiErased;
    }
    return pPosition;
}
}   // namespace f4m_1425f7860

// 1.10.163: 0x1425f7a20
namespace f4m_1425f7a20 {
struct BNetErrorResult_1425f7a20
{
	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
};

struct MoveTag_1425f7a20
{
};

BNetErrorResult_1425f7a20* FUN_1425ef2e0(BNetErrorResult_1425f7a20* a_first, BNetErrorResult_1425f7a20* a_last, BNetErrorResult_1425f7a20* a_dest, MoveTag_1425f7a20 a_tag);

struct ElementCursor_1425f7a20
{
	BNetErrorResult_1425f7a20* ptr;
};

struct FixedVector_1425f7a20
{
	BNetErrorResult_1425f7a20* m_begin;
	BNetErrorResult_1425f7a20* m_end;
	unsigned long long unk10;
	long long m_count;
	BNetErrorResult_1425f7a20 m_inline;

	BNetErrorResult_1425f7a20* FUN_1425f7a20(BNetErrorResult_1425f7a20* a_where);
};

BNetErrorResult_1425f7a20* FUN_1425f7860(FixedVector_1425f7a20* a_vector, BNetErrorResult_1425f7a20* a_first, BNetErrorResult_1425f7a20* a_last);

BNetErrorResult_1425f7a20* FixedVector_1425f7a20::FUN_1425f7a20(BNetErrorResult_1425f7a20* a_where)
{
	if (m_begin != m_end) {
		ElementCursor_1425f7a20 element = { &m_begin[a_where - m_begin] };
		MoveTag_1425f7a20 tag;
		FUN_1425ef2e0(element.ptr + 1, m_end, element.ptr, tag);
		--m_end;
		BNetErrorResult_1425f7a20* data = m_begin;
		if (m_begin == m_end)
			data = &m_inline;
		m_count = m_end - m_begin;
		return data + (element.ptr - m_begin);
	}
	return FUN_1425f7860(this, a_where, a_where + 1);
}
}   // namespace f4m_1425f7a20

// 1.10.163: 0x1425f7b10
namespace f4m_1425f7b10 {
struct CallbackOwner_1425f7b10
{
	void* m_object;
	void (*m_deleter)(void*);
	~CallbackOwner_1425f7b10()
	{
		if (m_deleter)
			m_deleter(m_object);
		m_object = 0;
	}
};

struct MoveTag_1425f7b10
{
};

struct CallbackIterator_1425f7b10
{
	CallbackOwner_1425f7b10* m_ptr;
	CallbackIterator_1425f7b10(CallbackOwner_1425f7b10* a_ptr) : m_ptr(a_ptr) {}
};

CallbackOwner_1425f7b10* FUN_1425ef250(CallbackOwner_1425f7b10* a_first, CallbackOwner_1425f7b10* a_last, CallbackOwner_1425f7b10* a_dest, MoveTag_1425f7b10 a_tag);

struct CallbackVector_1425f7b10
{
	CallbackOwner_1425f7b10* m_first;
	CallbackOwner_1425f7b10* m_last;
	CallbackOwner_1425f7b10* m_end;

	CallbackIterator_1425f7b10 FUN_1425f7b10(CallbackIterator_1425f7b10 a_where);
};

CallbackIterator_1425f7b10 CallbackVector_1425f7b10::FUN_1425f7b10(CallbackIterator_1425f7b10 a_where)
{
	MoveTag_1425f7b10 tag;
	FUN_1425ef250(a_where.m_ptr + 1, m_last, a_where.m_ptr, tag);
	CallbackOwner_1425f7b10* last = m_last;
	for (CallbackOwner_1425f7b10* current = last - 1; current != last; ++current) {
		if (current)
			current->~CallbackOwner_1425f7b10();
	}
	--m_last;
	return a_where;
}
}   // namespace f4m_1425f7b10
