#include "f4_common.h"
#include <f4_common.h>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <string.h>

// @f4 0x1424244d0
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::AllocatorGH<Scaleform::GFx::   sf_hash.h:741
namespace f4m_1424244e0 {
// Open-addressed hash set with cached hash values (the Scaleform HashSetBase layout): a table header of entry count
// and size mask; the 32-byte entries follow the header. NextInChain is -2 for an empty slot and -1 for the end of a chain.
struct HashValue_1424244e0
{
	unsigned long long m_first;
	unsigned long long m_second;
};

struct HashEntry_1424244e0
{
	long long m_nextInChain;
	unsigned long long m_hashValue;
	HashValue_1424244e0 m_value;

	HashEntry_1424244e0(const HashValue_1424244e0& a_value, long long a_next) :
		m_nextInChain(a_next), m_value(a_value) {}
	HashEntry_1424244e0(const HashEntry_1424244e0& a_other) :
		m_nextInChain(a_other.m_nextInChain), m_hashValue(a_other.m_hashValue), m_value(a_other.m_value) {}

	bool IsEmpty() const { return m_nextInChain == -2; }
	unsigned long long GetCachedHash() const { return m_hashValue; }
	void SetCachedHash(unsigned long long a_hash) { m_hashValue = a_hash; }
};

struct HashTable_1424244e0
{
	unsigned long long m_entryCount;
	unsigned long long m_sizeMask;
};

struct HashSet_1424244e0
{
	HashTable_1424244e0* m_table;

	HashEntry_1424244e0& E(unsigned long long a_index) { return reinterpret_cast<HashEntry_1424244e0*>(m_table + 1)[a_index]; }

	void Scaleform_HashSetBase_setRawCapacity(void* a_heap, unsigned long long a_newSize);

	void CheckExpand(void* a_heap)
	{
		if (m_table == 0)
			Scaleform_HashSetBase_setRawCapacity(a_heap, 8);
		else if (m_table->m_entryCount * 5 > (m_table->m_sizeMask + 1) * 4)
			Scaleform_HashSetBase_setRawCapacity(a_heap, (m_table->m_sizeMask + 1) * 2);
	}

	void Scaleform_HashSetBase_add(void* a_heap, const HashValue_1424244e0& a_key, unsigned long long a_hashValue);
};

void HashSet_1424244e0::Scaleform_HashSetBase_add(void* a_heap, const HashValue_1424244e0& a_key, unsigned long long a_hashValue)
{
	CheckExpand(a_heap);

	a_hashValue &= m_table->m_sizeMask;
	m_table->m_entryCount++;

	long long index = a_hashValue;
	HashEntry_1424244e0* naturalEntry = &E(index);

	if (naturalEntry->IsEmpty())
	{
		::new (naturalEntry) HashEntry_1424244e0(a_key, -1);
	}
	else
	{
		long long blankIndex = index;
		do
		{
			blankIndex = (blankIndex + 1) & m_table->m_sizeMask;
		} while (!E(blankIndex).IsEmpty());

		HashEntry_1424244e0* blankEntry = &E(blankIndex);

		if (naturalEntry->GetCachedHash() == (unsigned long long)index)
		{
			::new (blankEntry) HashEntry_1424244e0(*naturalEntry);
			naturalEntry->m_value = a_key;
			naturalEntry->m_nextInChain = blankIndex;
		}
		else
		{
			long long collidedIndex = naturalEntry->GetCachedHash();
			for (;;)
			{
				HashEntry_1424244e0* e = &E(collidedIndex);
				if (e->m_nextInChain == index)
				{
					::new (blankEntry) HashEntry_1424244e0(*naturalEntry);
					e->m_nextInChain = blankIndex;
					break;
				}
				collidedIndex = e->m_nextInChain;
			}
			naturalEntry->m_value = a_key;
			naturalEntry->m_nextInChain = -1;
		}
	}

	naturalEntry->SetCachedHash(a_hashValue);
}
}   // namespace f4m_1424244e0

// @f4 0x142424650
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCo   sf_hash.h:741
namespace f4m_142424660 {
// Open-addressed hash set with cached hash values (the Scaleform HashSetBase layout): a table header of entry count
// and size mask; the 32-byte entries follow the header. NextInChain is -2 for an empty slot and -1 for the end of a chain.
struct HashValue_142424660
{
	unsigned long long m_first;
	unsigned long long m_second;
};

struct HashEntry_142424660
{
	long long m_nextInChain;
	unsigned long long m_hashValue;
	HashValue_142424660 m_value;

	HashEntry_142424660(const HashValue_142424660& a_value, long long a_next) :
		m_nextInChain(a_next), m_value(a_value) {}
	HashEntry_142424660(const HashEntry_142424660& a_other) :
		m_nextInChain(a_other.m_nextInChain), m_hashValue(a_other.m_hashValue), m_value(a_other.m_value) {}

	bool IsEmpty() const { return m_nextInChain == -2; }
	unsigned long long GetCachedHash() const { return m_hashValue; }
	void SetCachedHash(unsigned long long a_hash) { m_hashValue = a_hash; }
};

struct HashTable_142424660
{
	unsigned long long m_entryCount;
	unsigned long long m_sizeMask;
};

struct HashSet_142424660
{
	HashTable_142424660* m_table;

	HashEntry_142424660& E(unsigned long long a_index) { return reinterpret_cast<HashEntry_142424660*>(m_table + 1)[a_index]; }

	void Scaleform_HashSetBase_setRawCapacity_2(void* a_heap, unsigned long long a_newSize);

	void CheckExpand(void* a_heap)
	{
		if (m_table == 0)
			Scaleform_HashSetBase_setRawCapacity_2(a_heap, 8);
		else if (m_table->m_entryCount * 5 > (m_table->m_sizeMask + 1) * 4)
			Scaleform_HashSetBase_setRawCapacity_2(a_heap, (m_table->m_sizeMask + 1) * 2);
	}

	void Scaleform_HashSetBase_add_2(void* a_heap, const HashValue_142424660& a_key, unsigned long long a_hashValue);
};

void HashSet_142424660::Scaleform_HashSetBase_add_2(void* a_heap, const HashValue_142424660& a_key, unsigned long long a_hashValue)
{
	CheckExpand(a_heap);

	a_hashValue &= m_table->m_sizeMask;
	m_table->m_entryCount++;

	long long index = a_hashValue;
	HashEntry_142424660* naturalEntry = &E(index);

	if (naturalEntry->IsEmpty())
	{
		::new (naturalEntry) HashEntry_142424660(a_key, -1);
	}
	else
	{
		long long blankIndex = index;
		do
		{
			blankIndex = (blankIndex + 1) & m_table->m_sizeMask;
		} while (!E(blankIndex).IsEmpty());

		HashEntry_142424660* blankEntry = &E(blankIndex);

		if (naturalEntry->GetCachedHash() == (unsigned long long)index)
		{
			::new (blankEntry) HashEntry_142424660(*naturalEntry);
			naturalEntry->m_value = a_key;
			naturalEntry->m_nextInChain = blankIndex;
		}
		else
		{
			long long collidedIndex = naturalEntry->GetCachedHash();
			for (;;)
			{
				HashEntry_142424660* e = &E(collidedIndex);
				if (e->m_nextInChain == index)
				{
					::new (blankEntry) HashEntry_142424660(*naturalEntry);
					e->m_nextInChain = blankIndex;
					break;
				}
				collidedIndex = e->m_nextInChain;
			}
			naturalEntry->m_value = a_key;
			naturalEntry->m_nextInChain = -1;
		}
	}

	naturalEntry->SetCachedHash(a_hashValue);
}
}   // namespace f4m_142424660
