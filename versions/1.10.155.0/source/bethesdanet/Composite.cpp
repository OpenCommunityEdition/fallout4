#include "f4_common.h"
#include <vector>
#include <new>
#include <utility>
#include <intrin.h>
#include <stdint.h>
#include <xutility>

// @f4 0x1425eb8f0
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$UniquePtr@VJob@bnet@@@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$Uniqu
namespace f4m_1425eb900 {
struct JobOwner_1425eb900
{
	void* m_object;
	void (*m_deleter)(void*);
};
struct NonscalarPtrTag_1425eb900
{
};
struct JobOwnerAlloc_1425eb900
{
};
struct JobOwnerIter_1425eb900
{
	JobOwner_1425eb900* ptr;
};
struct JobOwnerVector_1425eb900
{
	JobOwner_1425eb900* first;
	JobOwner_1425eb900* last;
	JobOwner_1425eb900* end;
};

inline NonscalarPtrTag_1425eb900 PtrCat(JobOwner_1425eb900*&, JobOwner_1425eb900*&)
{
	NonscalarPtrTag_1425eb900 cat;
	return cat;
}
inline JobOwner_1425eb900* ValType(JobOwner_1425eb900*)
{
	return 0;
}

extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

JobOwner_1425eb900* std_Uninit_move(JobOwner_1425eb900* first, JobOwner_1425eb900* last, JobOwner_1425eb900* dest, JobOwnerAlloc_1425eb900& al, JobOwner_1425eb900* valType, NonscalarPtrTag_1425eb900 tag);
JobOwner_1425eb900* std_Uninit_copy(JobOwnerIter_1425eb900 first, JobOwnerIter_1425eb900 last, JobOwner_1425eb900* dest, JobOwnerAlloc_1425eb900& al, NonscalarPtrTag_1425eb900 tag);
void std_Rotate(JobOwner_1425eb900* first, JobOwner_1425eb900* mid, JobOwner_1425eb900* last, long long* dist, JobOwner_1425eb900* valType);

struct CallbackEntry;
void ClearCallbackRange(void* owner, CallbackEntry* first, CallbackEntry* last);

inline void Rotate(JobOwner_1425eb900* first, JobOwner_1425eb900* mid, JobOwner_1425eb900* last)
{
	if (first != mid && mid != last)
		std_Rotate(first, mid, last, 0, 0);
}

inline size_t GrowTo(const JobOwnerVector_1425eb900* self, size_t count)
{
	size_t capacity = self->end - self->first;
	capacity = 0xfffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
	if (capacity < count)
		capacity = count;
	return capacity;
}

void std_vector_Insert(JobOwnerVector_1425eb900* self, JobOwnerIter_1425eb900 where, JobOwnerIter_1425eb900 first, JobOwnerIter_1425eb900 last)
{
	size_t count = last.ptr - first.ptr;
	if (count == 0)
		;
	else if ((size_t)(self->end - self->last) < count)
	{
		if (0xfffffffffffffffull - (size_t)(self->last - self->first) < count)
			std::_Xlength_error("vector<T> too long");
		size_t capacity = GrowTo(self, (size_t)(self->last - self->first) + count);
		JobOwner_1425eb900* newvec = (JobOwner_1425eb900*)impl_Memory_s_allocator(capacity * sizeof(JobOwner_1425eb900));
		JobOwner_1425eb900* ptr = newvec;
		JobOwner_1425eb900* oldFirst = self->first;
		JobOwnerAlloc_1425eb900 al;
		try
		{
			ptr = std_Uninit_move(oldFirst, where.ptr, newvec, al, ValType(oldFirst), PtrCat(oldFirst, newvec));
			ptr = std_Uninit_copy(first, last, ptr, al, PtrCat(first.ptr, ptr));
			std_Uninit_move(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
		}
		catch (...)
		{
			ClearCallbackRange(self, (CallbackEntry*)newvec, (CallbackEntry*)ptr);
			DAT_1465a34c0(newvec);
			throw;
		}
		count += self->last - self->first;
		if (self->first != 0)
		{
			ClearCallbackRange(self, (CallbackEntry*)self->first, (CallbackEntry*)self->last);
			DAT_1465a34c0(self->first);
		}
		self->end = newvec + capacity;
		self->last = newvec + count;
		self->first = newvec;
	}
	else
	{
		JobOwnerAlloc_1425eb900 al;
		std_Uninit_copy(first, last, self->last, al, PtrCat(first.ptr, self->last));
		Rotate(where.ptr, self->last, self->last + count);
		self->last += count;
	}
}
}   // namespace f4m_1425eb900

// @f4 0x1425ebbc0
// ??$_Rotate@PEAV?$UniquePtr@VJob@bnet@@@bnet@@@std@@YAXPEAV?$UniquePtr@VJob@bnet@@@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_1425ebbd0 {
void std_Rotate(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_2(void* apA, void* apB, void* apC)
{
	std_Rotate(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1425ebbd0

// @f4 0x1425ebbe0
// ??$_Rotate@PEAV?$UniquePtr@VJob@bnet@@@bnet@@_JV12@@std@@YAXPEAV?$UniquePtr@VJob@bnet@@@bnet@@00PEA_J0@Z
namespace f4m_1425ebbf0 {
struct UniquePtr {
    uint8_t data[0x10];
};

extern void std_swap(UniquePtr* a, UniquePtr* b);

void std_Rotate(UniquePtr* _First, UniquePtr* _Mid, UniquePtr* _Last, int64_t* pDiff, UniquePtr* pTy)
{
    int64_t _Shift = _Mid - _First;
    int64_t _Count = _Last - _First;

    for (int64_t _Factor = _Shift; _Factor != 0; )
    {
        int64_t _Tmp = _Count % _Factor;
        _Count = _Factor;
        _Factor = _Tmp;
    }

    if (_Count < _Last - _First && 0 < _Count)
    {
        for (; 0 < _Count; --_Count)
        {
            UniquePtr* _Hole = _First + _Count;
            UniquePtr* _Next = _Hole;
            UniquePtr* _Next1 = _Next + _Shift == _Last ? _First : _Next + _Shift;
            for (; ; )
            {
                std_swap(_Next, _Next1);
                _Next = _Next1;
                if (_Shift < _Last - _Next1)
                    _Next1 += _Shift;
                else
                    _Next1 = _First + (_Shift - (_Last - _Next1));
                if (_Next1 == _Hole)
                    break;
            }
        }
    }
}
}   // namespace f4m_1425ebbf0

// @f4 0x1425ebcc0
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$UniquePtr@VJob@bnet@@@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$Unique
namespace f4m_1425ebcd0 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectorebcd0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectorebcd0::std_vector_Ucopy(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1425ebcd0

// @f4 0x1425ebd00
// ??$_Umove@PEAV?$UniquePtr@VJob@bnet@@@bnet@@@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@IEAAPEAV?$UniquePtr@VJob@bnet@@@bnet@@PEAV23@00@Z
namespace f4m_1425ebd10 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1425ebd10

// @f4 0x1425ebd50
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$UniquePtr@VJob@bnet@@@bnet@@@std@@@std@@@std@@@std@@PEAV?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniqueP
namespace f4m_1425ebd60 {
struct OwnedHandle_1425ebd60
{
    void* pointer;
    void (*destroy)(void*);
    OwnedHandle_1425ebd60(OwnedHandle_1425ebd60&& other) : pointer(other.pointer), destroy(other.destroy)
    {
        other.pointer = 0;
        other.destroy = 0;
    }
    ~OwnedHandle_1425ebd60()
    {
        if (destroy)
            destroy(pointer);
        pointer = 0;
    }
};

struct MoveIterator_1425ebd60
{
    OwnedHandle_1425ebd60* m_current;
    OwnedHandle_1425ebd60& operator*() const { return *m_current; }
    MoveIterator_1425ebd60& operator++() { ++m_current; return *this; }
    bool operator!=(const MoveIterator_1425ebd60& a_other) const { return m_current != a_other.m_current; }
};

OwnedHandle_1425ebd60* std_Uninit_copy(MoveIterator_1425ebd60 first, MoveIterator_1425ebd60 last, OwnedHandle_1425ebd60* output, void* a_alloc)
{
    OwnedHandle_1425ebd60* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) OwnedHandle_1425ebd60(static_cast<OwnedHandle_1425ebd60&&>(*first));
    } catch (...) {
        for (; next != output; ++next) {
            if (next)
                next->~OwnedHandle_1425ebd60();
        }
        throw;
    }
    return output;
}
}   // namespace f4m_1425ebd60

// @f4 0x1425ebdd0
// ??$_Uninit_def_fill_n@PEAV?$UniquePtr@VJob@bnet@@@bnet@@_KV?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@V12@@std@@YAXPEAV?$UniquePtr@VJob@bnet@@@bnet@@_KAEAU?$_Wrap_alloc@V?$StdAllocator@V?$
namespace f4m_1425ebde0 {
struct UniquePtr_1425ebde0 {
    void* ptr;
    void (*deleter)(void*);

    UniquePtr_1425ebde0() : ptr(0), deleter(0) {}
    ~UniquePtr_1425ebde0() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
};

void std_Uninit_def_fill_n(UniquePtr_1425ebde0* apItems, size_t auiCount) {
    UniquePtr_1425ebde0* pFirst = apItems;
    try {
        for (; auiCount; --auiCount) {
            ::new (static_cast<void*>(apItems)) UniquePtr_1425ebde0();
            ++apItems;
        }
    } catch (...) {
        for (; pFirst != apItems; ++pFirst) {
            if (pFirst) {
                pFirst->~UniquePtr_1425ebde0();
            }
        }
        throw;
    }
}
}   // namespace f4m_1425ebde0

// @f4 0x1425ebe10
// ??$_Uninit_move@PEAV?$UniquePtr@VJob@bnet@@@bnet@@PEAV12@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@V12@@std@@YAPEAV?$UniquePtr@VJob@bnet@@@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocato
namespace f4m_1425ebe20 {
// 16-byte element moved as a pair of pointers; the second member is a
// release callback invoked with the first when an element is destroyed.
// src: PDB 1.10.155 (std::_Uninit_move<bnet::UniquePtr<bnet::BaseCallback>*...>)
struct MoveElement_1425efa50 {
    void* value;
    void (*release)(void*);
};

// std::_Uninit_move over bnet::UniquePtr<bnet::BaseCallback>
// src: PDB 1.10.155
MoveElement_1425efa50* std_Uninit_move(MoveElement_1425efa50* first, MoveElement_1425efa50* last, MoveElement_1425efa50* dest)
{
    MoveElement_1425efa50* constructed = dest;
    try {
        while (first != last) {
            if (dest != nullptr) {
                dest->value = first->value;
                dest->release = first->release;
                first->value = nullptr;
                first->release = nullptr;
            }
            ++dest;
            ++first;
        }
    } catch (...) {
        for (MoveElement_1425efa50* item = constructed; item != dest; ++item) {
            if (item != nullptr) {
                if (item->release != nullptr)
                    item->release(item->value);
                item->value = nullptr;
            }
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1425ebe20

// @f4 0x1425ebe70
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$UniquePtr@VJob@bnet@@@bnet@@@std@@@std@@@std@@@std@@PEAV?$UniquePtr@VJob@bnet@@@bnet@@U?$_Wrap_alloc@V?$S
namespace f4m_1425ebe80 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1425ebe80

// @f4 0x1425ebe90
// ??$_Uninitialized_default_fill_n@PEAV?$UniquePtr@VJob@bnet@@@bnet@@_KU?$_Wrap_alloc@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAV?$UniquePtr@VJob@bnet@@@bnet@@_KAEAU?
namespace f4m_1425ebea0 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_1425ebea0

// @f4 0x1425ebeb0
// ??$_Uninitialized_move@PEAV?$UniquePtr@VJob@bnet@@@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@bnet@@@std@@@std@@YAPEAV?$UniquePtr@VJob@bnet@@@bnet@@PEAV12@00AEAU
namespace f4m_1425ebec0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1425ebec0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1425ebec0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1425ebec0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1425ebec0

// @f4 0x1425ebf00
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$UniquePtr@VJob@bnet@@@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$Unique
namespace f4m_1425ebf10 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1425ebf10
{
};

// An element of the array (only its address is used here).
struct Element_1425ebf10
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1425ebf10
{
	const Element_1425ebf10* m_ptr;
};

inline ForwardIteratorTag_1425ebf10 IteratorCategory_1425ebf10(const ElementIterator_1425ebf10&)
{
	ForwardIteratorTag_1425ebf10 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1425ebf10
{
	Element_1425ebf10* m_begin;
	Element_1425ebf10* m_last;
	Element_1425ebf10* m_end;

	void std_vector_clear();
	void std_vector_Insert(Element_1425ebf10* a_where, ElementIterator_1425ebf10 a_first, ElementIterator_1425ebf10 a_last, ForwardIteratorTag_1425ebf10 a_category);
	void Insert(Element_1425ebf10* a_where, ElementIterator_1425ebf10 a_first, ElementIterator_1425ebf10 a_last)
	{
		std_vector_Insert(a_where, a_first, a_last, IteratorCategory_1425ebf10(a_first));
	}
	void std_vector_assign(ElementIterator_1425ebf10 a_first, ElementIterator_1425ebf10 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1425ebf10::std_vector_assign(ElementIterator_1425ebf10 a_first, ElementIterator_1425ebf10 a_last)
{
	std_vector_clear();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1425ebf10

// @f4 0x1425ebfc0
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@V?$UniquePtr@VJob@bnet@@@bnet@@@std@@@std@@@std@@@std@@@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$Unique
namespace f4m_1425ebfd0 {
struct JobOwner_1425ebfd0
{
	void* m_object;
	void (*m_deleter)(void*);
};

struct InsertTag_1425ebfd0
{
};

struct JobIterator_1425ebfd0
{
	JobOwner_1425ebfd0* m_ptr;
	JobIterator_1425ebfd0(JobOwner_1425ebfd0* a_ptr) : m_ptr(a_ptr) {}
};

struct MoveIterator_1425ebfd0
{
	JobOwner_1425ebfd0* m_current;
};

struct JobVector_1425ebfd0
{
	JobOwner_1425ebfd0* m_first;
	JobOwner_1425ebfd0* m_last;
	JobOwner_1425ebfd0* m_end;

	void std_vector_Insert(JobIterator_1425ebfd0 a_where, MoveIterator_1425ebfd0 a_first, MoveIterator_1425ebfd0 a_last, InsertTag_1425ebfd0 a_tag);
	JobIterator_1425ebfd0 std_vector_insert(JobIterator_1425ebfd0 a_where, MoveIterator_1425ebfd0 a_first, MoveIterator_1425ebfd0 a_last);
};

JobIterator_1425ebfd0 JobVector_1425ebfd0::std_vector_insert(JobIterator_1425ebfd0 a_where, MoveIterator_1425ebfd0 a_first, MoveIterator_1425ebfd0 a_last)
{
	unsigned long long offset = a_where.m_ptr - m_first;
	InsertTag_1425ebfd0 tag;
	std_vector_Insert(a_where, a_first, a_last, tag);
	return JobIterator_1425ebfd0(m_first + offset);
}
}   // namespace f4m_1425ebfd0

// @f4 0x1425ec070
// ??$rotate@PEAV?$UniquePtr@VJob@bnet@@@bnet@@@std@@YAPEAV?$UniquePtr@VJob@bnet@@@bnet@@PEAV12@00@Z
namespace f4m_1425ec080 {
// src: reasoned (16-byte element)
struct Element16_1425ec080
{
    uint64_t a;
    uint64_t b;
};

void std_Rotate(Element16_1425ec080* first, Element16_1425ec080* mid, Element16_1425ec080* last, void* unused1, void* unused2);

// std::rotate-style: rotates [first, last) so mid comes first; returns where the old first element now lives.
Element16_1425ec080* std_rotate(Element16_1425ec080* first, Element16_1425ec080* mid, Element16_1425ec080* last)
{
    if (first != mid && mid != last)
    {
        std_Rotate(first, mid, last, NULL, NULL);
    }
    return first + (last - mid);
}
}   // namespace f4m_1425ec080

// @f4 0x1425ec0c0
// ??$swap@V?$UniquePtr@VJob@bnet@@@bnet@@@std@@YAXAEAV?$UniquePtr@VJob@bnet@@@bnet@@0@Z
namespace f4m_1425ec0d0 {
struct UniquePtr {
    void* ptr;
    void (*del)(void*);

    void reset() { if (del) del(ptr); }
    ~UniquePtr() { reset(); }
    UniquePtr(UniquePtr&& rhs) : ptr(rhs.ptr), del(rhs.del) { rhs.ptr = 0; rhs.del = 0; }
    void Swap(UniquePtr& rhs) {

        void (*td)(void*) = del; del = rhs.del; rhs.del = td;
        void* tp = ptr; ptr = rhs.ptr; rhs.ptr = tp;
        rhs.reset();
    }
    UniquePtr& operator=(UniquePtr&& rhs) {

        void (*td)(void*) = del; del = rhs.del; rhs.del = td;
        ptr = rhs.ptr; rhs.ptr = 0;
        rhs.reset();
        return *this;
    }
};

void std_swap(UniquePtr& x, UniquePtr& y) {
    UniquePtr tmp((UniquePtr&&)x);
    x.Swap(y);
    y = (UniquePtr&&)tmp;
}
}   // namespace f4m_1425ec0d0

// @f4 0x1425ec170
// ??0?$FixedVector@V?$UniquePtr@VJob@bnet@@@bnet@@$09$00V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1425ec180 {
// src: PC_PDB_2019 0x1425ec180
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1425ec180 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1425ec180(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1425ec180::FixedVectorImpl_1425ec180(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign(this, apFirst, apLast);
}
}   // namespace f4m_1425ec180

// @f4 0x1425ec2a0
// ??0Composite@_detail@bnet@@IEAA@$$QEAV?$FixedVector@V?$UniquePtr@VJob@bnet@@@bnet@@$09$00V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@_impl@2@@Z
namespace f4m_1425ec2b0 {
extern void bnet_Job_dtor(void*);
extern void bnet_Job_ctor(void*);
extern void impl_FixedVector_op_assign(void*, const void*);
extern void impl_FixedVector_clear(void*);
extern void std_vector_Tidy(void*);
namespace bnet {
class __declspec(novtable) Job { public: unsigned __int64 field08,field10; Job(){bnet_Job_ctor(this);} virtual ~Job(){bnet_Job_dtor(this);} virtual void Execute()=0; };
class IJobCollection { public: virtual ~IJobCollection(){} };
namespace _detail {
struct CollectionStorage { unsigned __int64 data, end, capacity; CollectionStorage():data(0),end(0),capacity(0){} ~CollectionStorage(){std_vector_Tidy(this);} };
struct Collection : CollectionStorage { unsigned __int64 allocator; Collection(const Collection& other):CollectionStorage(),allocator(0){impl_FixedVector_op_assign(this,&other);} ~Collection(){impl_FixedVector_clear(this);} };
class Composite: public Job, public IJobCollection { public: Collection entries; Composite(const Collection&); virtual ~Composite(){} virtual void Execute(); };
}}
// src: RTTI Composite vtables and paired destructor, 0x1425ec2b0
bnet::_detail::Composite::Composite(const Collection& other):Job(),IJobCollection(),entries(other) {}
}   // namespace f4m_1425ec2b0

// @f4 0x1425ec310
// ??0Composite@_detail@bnet@@IEAA@XZ
namespace f4m_1425ec320 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};
extern void* DAT_14304bd98[];
void bnet_Job_ctor(Object* apThis);
extern void* DAT_14304bde8[];

Object* detail_Composite_ctor(Object* apThis)
{
	bnet_Job_ctor(apThis);
	apThis->pVtable = DAT_14304bd98;
	apThis->pVtable18 = DAT_14304bde8;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_1425ec320

// @f4 0x1425ec360
// ??1?$FixedVector@V?$UniquePtr@VJob@bnet@@@bnet@@$09$00V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1425ec370 {
// src: PDB 1.10.155 0x1425ec370
// A fixed-vector destructor: clear the owned elements, then hand the object
// to the base destructor for buffer release.

void impl_FixedVector_clear(void* self);
void std_vector_Tidy(void* self);

struct ElementGuard
{
    void* unused;
    ~ElementGuard()
    {
        std_vector_Tidy(this);
    }
};

struct FixedVector
{
    ElementGuard elements;
    ~FixedVector()
    {
        impl_FixedVector_clear(this);
    }
};

void impl_FixedVector_dtor(FixedVector* self)
{
    self->FixedVector::~FixedVector();
}
}   // namespace f4m_1425ec370

// @f4 0x1425ec390
// ??1Composite@_detail@bnet@@MEAA@XZ
namespace f4m_1425ec3a0 {
extern void bnet_Job_dtor(void*);
extern void impl_FixedVector_clear(void*);
extern void std_vector_Tidy(void*);
namespace bnet {
class __declspec(novtable) Job { public: unsigned __int64 field08,field10; virtual ~Job(){bnet_Job_dtor(this);} virtual void Execute()=0; };
class IJobCollection { public: virtual ~IJobCollection(){} };
namespace _detail {
struct CollectionStorage { unsigned __int64 data, end, capacity, allocator; ~CollectionStorage(){std_vector_Tidy(this);} };
struct Collection : CollectionStorage { ~Collection(){impl_FixedVector_clear(this);} };
class Composite: public Job, public IJobCollection { public: Collection entries; virtual ~Composite(); virtual void Execute(); };
}}
// src: RTTI Composite vtables and destructor member/base cleanup, 0x1425ec3a0
bnet::_detail::Composite::~Composite() {}
}   // namespace f4m_1425ec3a0

// @f4 0x1425ec400
// ??1IJobCollection@bnet@@IEAA@XZ
namespace f4m_1425ec410 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304bd80[];
}

void bnet_IJobCollection_dtor(void* self)
{
    *(void**)self = DAT_14304bd80;
}
}   // namespace f4m_1425ec410

// @f4 0x1425ec410
// ??4?$FixedVector@V?$UniquePtr@VJob@bnet@@@bnet@@$09$00V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1425ec420 {
struct OwnedEntry
{
    void* object;
    void (*release)(void* object);

    explicit OwnedEntry(OwnedEntry* source)
        : object(source->object), release(source->release)
    {
        source->object = 0;
        source->release = 0;
    }
};

struct InlineEntryArray;
void impl_FixedVector_clear(InlineEntryArray* array);
void std_vector_Tidy(InlineEntryArray* array);

struct InlineEntryArray
{
    OwnedEntry* heapBegin;
    OwnedEntry* heapEnd;
    OwnedEntry* heapCapacityEnd;
    size_t inlineCount;

    OwnedEntry* InlineEntries() { return reinterpret_cast<OwnedEntry*>(this + 1); }
    InlineEntryArray* impl_FixedVector_op_assign(InlineEntryArray& source);
};

InlineEntryArray* InlineEntryArray::impl_FixedVector_op_assign(InlineEntryArray& source)
{
    impl_FixedVector_clear(this);
    if (source.heapBegin == source.heapEnd)
    {
        for (size_t index = 0; index < source.inlineCount; ++index)
            new (InlineEntries() + index) OwnedEntry(source.InlineEntries() + index);
        inlineCount = source.inlineCount;
        impl_FixedVector_clear(&source);
    }
    else
    {
        if (this != &source)
        {
            std_vector_Tidy(this);
            heapBegin = source.heapBegin;
            heapEnd = source.heapEnd;
            heapCapacityEnd = source.heapCapacityEnd;
            source.heapBegin = 0;
            source.heapEnd = 0;
            source.heapCapacityEnd = 0;
        }
        inlineCount = source.inlineCount;
        source.inlineCount = 0;
    }
    return this;
}
}   // namespace f4m_1425ec420

// @f4 0x1425ec4f0
// ??4?$UniquePtr@VJob@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1425ec500 {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* source)
{
    const CallbackOwnedPointer::Release sourceRelease = source->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425ec500

// @f4 0x1425ec560
// ??4?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1425ec570 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy(Value* object);

Value* std_vector_op_assign(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1425ec570

// @f4 0x1425ec6d0
// ??_GComposite@_detail@bnet@@MEAAPEAXI@Z
namespace f4m_1425ec6e0 {
void detail_Composite_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425ec6d0(void* apArg1, int apArg2)
{
    detail_Composite_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425ec6e0

// @f4 0x1425ecd30
// ?Push@Composite@_detail@bnet@@MEAAXV?$UniquePtr@VJob@bnet@@@3@@Z
namespace f4m_1425ecd40 {
struct Cleanup;

struct ActionTable
{
    char pad[0x18];
    void (*invoke)(void*, Cleanup*);
};

struct Action
{
    ActionTable* table;
};

struct SourceTable
{
    char pad[0x40];
    Action* (*get)(void*);
};

struct Source
{
    SourceTable* table;
};

struct Cleanup
{
    void* object;
    void (*release)(void*);
    ~Cleanup()
    {
        if (release)
            release(object);
        object = 0;
    }
};

void detail_Composite_Push(Source* source, Cleanup cleanup)
{
    Source* base = reinterpret_cast<Source*>(reinterpret_cast<char*>(source) - 0x18);
    Action* action = base->table->get(base);
    action->table->invoke(action, &cleanup);
}
}   // namespace f4m_1425ecd40

// @f4 0x1425ece60
// ?_Reallocate@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1425ece70 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct OwnedResource {
    void* object;
    void (*destroy)(void*);
    ~OwnedResource() {
        if (destroy) destroy(object);
        object = nullptr;
    }
};
typedef OwnedResource Element;
static_assert(sizeof(Element) == 16, "resource stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1425ece70 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1425ece70::std_vector_Reallocate(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1425ece70

// @f4 0x1425ecf40
// ?_Reserve@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1425ecf50 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426a0a60 {
    char data[0x10];
};
struct Vector_1426a0a60 {
    Element_1426a0a60* first;
    Element_1426a0a60* last;
    Element_1426a0a60* end;
};
void std_vector_Reallocate(Vector_1426a0a60* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_1426a05a0(const Vector_1426a0a60* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xFFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x10-byte elements (reallocation by std_vector_Reallocate).
void std_vector_Reserve(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, GrowTo_1426a05a0(vector, size + count));
    }
}
}   // namespace f4m_1425ecf50

// @f4 0x1425ecfd0
// ?_Unused_capacity@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@QEBA_KXZ
namespace f4m_1425ecfe0 {
// A 16-byte element.
struct Element16_1425ecfe0
{
	void* unk00;
	void* unk08;
};

// An object holding a range of 16-byte elements as begin (+8) and end (+0x10) pointers.
struct ElementRange_1425ecfe0
{
	void* unk00;
	Element16_1425ecfe0* m_begin;  // 08
	Element16_1425ecfe0* m_end;    // 10

	__int64 std_vector_Unused_capacity() const;
};

// Returns the number of elements in the range.
__int64 ElementRange_1425ecfe0::std_vector_Unused_capacity() const
{
	return m_end - m_begin;
}
}   // namespace f4m_1425ecfe0

// @f4 0x1425ecfe0
// ?_Xlen@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1425ecff0 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425ecff0

// @f4 0x1425ed320
// ?push_back@?$FixedVector@V?$UniquePtr@VJob@bnet@@@bnet@@$09$00V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAV?$UniquePtr@VJob@bnet@@@3@@Z
namespace f4m_1425ed330 {
// src: reasoned name unknown; kept as the placeholder.

// A movable pair of pointers: moving leaves the source empty.
struct Element1425ed330 {
    void* first;
    void* second;

    Element1425ed330(Element1425ed330& arOther) : first(arOther.first), second(arOther.second)
    {
        arOther.first = 0;
        arOther.second = 0;
    }
};

// Up to ten elements live inline; past that they move to a heap vector.
struct SmallVector1425ed330 {
    Element1425ed330* heapBegin;
    Element1425ed330* heapEnd;
    Element1425ed330* heapCapacity;
    size_t count;
    uint8_t inlineStorage[10 * sizeof(Element1425ed330)];

    void impl_FixedVector_push_back(Element1425ed330& arElement);
};

void impl_FixedVector_CopyStaticToDynamic(SmallVector1425ed330* apVector, size_t auiCount);
void std_vector_push_back(SmallVector1425ed330* apVector, Element1425ed330& arElement);

// Appends an element, moving it into the inline storage while it fits.
void SmallVector1425ed330::impl_FixedVector_push_back(Element1425ed330& arElement)
{
    if (heapBegin != heapEnd) {
        std_vector_push_back(this, arElement);
    } else {
        size_t newCount = count + 1;
        if (newCount > 10) {
            impl_FixedVector_CopyStaticToDynamic(this, newCount);
            std_vector_push_back(this, arElement);
        } else {
            new (reinterpret_cast<Element1425ed330*>(inlineStorage) + newCount - 1) Element1425ed330(arElement);
            ++count;
            return;
        }
    }
    count = heapEnd - heapBegin;
}
}   // namespace f4m_1425ed330

// @f4 0x1425ed3b0
// ?push_back@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@QEAAX$$QEAV?$UniquePtr@VJob@bnet@@@bnet@@@Z
namespace f4m_1425ed3c0 {
extern "C" void std_vector_Reserve(void* self, int32_t flag);

struct Container_1425ed3c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_push_back(Container_1425ed3c0* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            std_vector_Reserve(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            std_vector_Reserve(self, 1);
        }
        ptr = param;
    }

    uint64_t dst = self->unk08;
    if (dst != 0) {
        *(uint64_t*)dst = *(uint64_t*)ptr;
        *(uint64_t*)(dst + 8) = *(uint64_t*)(ptr + 8);
        *(uint64_t*)ptr = 0;
        *(uint64_t*)(ptr + 8) = 0;
    }
    self->unk08 += 0x10;
}
}   // namespace f4m_1425ed3c0

// @f4 0x1425ed440
// ?reserve@?$FixedVector@V?$UniquePtr@VJob@bnet@@@bnet@@$09$00V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1425ed450 {
struct _1425ed450_Item {
    uint8_t data[0x10];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);

struct _1425ed450_Vec {
    _1425ed450_Item* first;
    _1425ed450_Item* last;
    _1425ed450_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0xfffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 10;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1425ed450_Helper {
    // src: reasoned name
    static void EnsureVecCap_1425ed450(_1425ed450_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1425ed450_Helper::EnsureVecCap_1425ed450(_1425ed450_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1425ed450

// @f4 0x1425ed4a0
// ?reserve@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1425ed4b0 {
uint64_t std_vector_Reallocate();

extern unsigned char DAT_142c67f50[];

uint64_t std_vector_reserve(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 4)) >= arg2)) {
        if (!(arg2 <= 0xfffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return std_vector_Reallocate();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 4));
}
}   // namespace f4m_1425ed4b0

// @f4 0x1425ed4e0
// ?resize@?$FixedVector@V?$UniquePtr@VJob@bnet@@@bnet@@$09$00V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1425ed4f0 {
// Callback table with a small inline buffer of sixteen slots.
struct CallbackSlot1425ed4f0 {
    void* object;
    void (*release)(void*);
};

inline void ClearSlot1425ed4f0(CallbackSlot1425ed4f0* slot) {
    if (slot) {
        slot->object = 0;
        slot->release = 0;
    }
}

struct CallbackTable1425ed4f0 {
    CallbackSlot1425ed4f0* begin;
    CallbackSlot1425ed4f0* end;
    CallbackSlot1425ed4f0* capacity;
    uint64_t count;
    CallbackSlot1425ed4f0 slots[1];
};

extern void std_vector_resize(CallbackTable1425ed4f0* table, uint64_t count);
extern void impl_FixedVector_CopyStaticToDynamic(CallbackTable1425ed4f0* table, uint64_t count);

void impl_FixedVector_resize(CallbackTable1425ed4f0* table, uint64_t count)
{
    if (table->begin != table->end) {
        std_vector_resize(table, count);
        table->count = static_cast<uint64_t>(table->end - table->begin);
        return;
    }

    if (count > table->count) {
        if (count > 10) {
            impl_FixedVector_CopyStaticToDynamic(table, count);
            std_vector_resize(table, count);
            table->count = static_cast<uint64_t>(table->end - table->begin);
            return;
        }
        const uint64_t current = table->count;
        for (uint64_t i = current; i < count; ++i) {
            ClearSlot1425ed4f0(&table->slots[i]);
        }
    } else {
        for (uint64_t i = count; i < table->count; ++i) {
            CallbackSlot1425ed4f0& slot = table->slots[i];
            if (slot.release)
                slot.release(slot.object);
            slot.object = 0;
        }
    }
    table->count = count;
}
}   // namespace f4m_1425ed4f0

// @f4 0x1425ed600
// ?resize@?$vector@V?$UniquePtr@VJob@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1425ed610 {
namespace bnet
{
namespace _impl
{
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

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

// src: PDB 1.10.155
class Job;

template <class T>
class UniquePtr
{
    void* unk00;
    void* unk08;
};

typedef UniquePtr<Job> UniquePtrJob;
}

typedef std::vector<bnet::UniquePtrJob, bnet::_impl::StdAllocator<bnet::UniquePtrJob> > JobVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::UniquePtrJob> > JobAlloc;

bnet::UniquePtrJob* std_Move(bnet::UniquePtrJob* first, bnet::UniquePtrJob* last, bnet::UniquePtrJob* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void std_Uninit_def_fill_n(bnet::UniquePtrJob* first, size_t count, JobAlloc& al, bnet::UniquePtrJob* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::UniquePtrJob* first, size_t count, JobAlloc& al)
{
    std_Uninit_def_fill_n(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct JobVector : JobVec
{
    void std_vector_clear();
    void std_vector_Tidy();  // _Tidy
    void std_vector_Destroy(bnet::UniquePtrJob* first, bnet::UniquePtrJob* last);
    void std_vector_Reallocate(size_t count);
    void std_vector_resize(size_t _Newsize);
};

// src: PDB 1.10.155
// std::vector<bnet::UniquePtr<bnet::Job>, bnet::_impl::StdAllocator<bnet::UniquePtr<bnet::Job> > >::resize
void JobVector::std_vector_resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::UniquePtrJob* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            std_vector_clear();
        else if (newLast != this->_Mylast)
        {
            bnet::UniquePtrJob* ptr = std_Move(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            std_vector_Destroy(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            std_vector_Reallocate(capacity);
        }
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_1425ed610
