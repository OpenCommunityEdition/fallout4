#include "f4_common.h"
#include <vector>
#include <memory>
#include <utility>
#include <stdint.h>


// 1.10.163: 0x1426634c0
namespace f4m_1426634c0 {
// src: reasoned name -- walks a run of large nodes and releases the two
// three-pointer holders each node owns through the registered cleanup callback.
typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

struct HeldBlock {
    void* object;
    void* field08;
    void* field10;
};

struct Node {
    HeldBlock first;   // 0x00
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HeldBlock second;  // 0x48
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
};

void FUN_1426634c0(Node* begin, Node* end)
{
    if (begin == end)
        return;

    Node* it = begin;
    do {
        if (it) {
            if (it->second.object) {
                DAT_1465a34c0(it->second.object);
                it->second.object = nullptr;
                it->second.field08 = nullptr;
                it->second.field10 = nullptr;
            }
            if (it->first.object) {
                DAT_1465a34c0(it->first.object);
                it->first.object = nullptr;
                it->first.field08 = nullptr;
                it->first.field10 = nullptr;
            }
        }
        it = reinterpret_cast<Node*>(reinterpret_cast<char*>(it) + 0xa8);
    } while (it != end);
}
}   // namespace f4m_1426634c0

// 1.10.163: 0x1426635b0
namespace f4m_1426635b0 {
extern void (*DAT_1465a34c0)(void* memory);  // installed free routine

// A begin/end/capacity buffer released through the installed free routine.
struct FreeRoutineBuffer
{
    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* begin;     // 00
    void* end;       // 08
    void* capacity;  // 10
};

struct BufferPairOwner
{
    FreeRoutineBuffer first;   // 00
    char              pad18[0x30];
    FreeRoutineBuffer second;  // 48
};

void FUN_1426635b0(void* context, void* userData, BufferPairOwner* owner)
{
    if (owner)
    {
        owner->second.Release();
        owner->first.Release();
    }
}
}   // namespace f4m_1426635b0

// 1.10.163: 0x142663bd0
namespace f4m_142663bd0 {
void FUN_142663b10(void* first, void* last, void* result);

void FUN_142663bd0(void* first, void* middle, void* last)
{
    ptrdiff_t count = (static_cast<char*>(last) - static_cast<char*>(first)) / 0xa8;

    if (count > 0x28)
    {
        ptrdiff_t step = (count + 1) / 8;
        char* p1 = static_cast<char*>(first) + step * 0xa8;
        char* p2 = static_cast<char*>(first) + step * 0x150;

        FUN_142663b10(first, p1, p2);
        FUN_142663b10(static_cast<char*>(middle) - step * 0xa8, middle, static_cast<char*>(middle) + step * 0xa8);
        FUN_142663b10(static_cast<char*>(last) - step * 0x150, static_cast<char*>(last) - step * 0xa8, last);
        return FUN_142663b10(p1, middle, static_cast<char*>(last) - step * 0xa8);
    }

    return FUN_142663b10(first, middle, last);
}
}   // namespace f4m_142663bd0

// 1.10.163: 0x142663ce0
namespace f4m_142663ce0 {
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

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is FUN_1425ab850.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
		return *this;
	}

	void FUN_1425ab850(const char* text, size_t length);   // Append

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

int FUN_14259b780(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return FUN_14259b780(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Copy_impl<StringPair*, StringPair*>(_First, _Last, _Dest, _Nonscalar_ptr_iterator_tag)
StringPair_142663960* FUN_142663ce0(StringPair_142663960* _First, StringPair_142663960* _Last, StringPair_142663960* _Dest)
{
	for (; _First != _Last; ++_Dest, ++_First)
		*_Dest = *_First;
	return (_Dest);
}
}   // namespace f4m_142663ce0

// 1.10.163: 0x142663dc0
namespace f4m_142663dc0 {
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

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is FUN_1425ab850.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
		return *this;
	}

	void FUN_1425ab850(const char* text, size_t length);   // Append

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

int FUN_14259b780(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return FUN_14259b780(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Move_backward<StringPair*, StringPair*>(_First, _Last, _Dest, _Nonscalar_ptr_iterator_tag)
StringPair_142663960* FUN_142663dc0(StringPair_142663960* _First, StringPair_142663960* _Last, StringPair_142663960* _Dest)
{	// move [_First, _Last) backwards to [..., _Dest), arbitrary iterators
	while (_First != _Last)
		*--_Dest = std::move(*--_Last);
	return (_Dest);
}
}   // namespace f4m_142663dc0
