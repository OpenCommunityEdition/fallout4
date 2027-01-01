#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x142644270
// ??4?$FixedString@$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142644280 {
// A text buffer with 2048 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142644280
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2048];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append(const char* a_text, unsigned long long a_length);
	TextBuffer_142644280* impl_FixedString_op_assign(const TextBuffer_142644280& a_other);
};

TextBuffer_142644280* TextBuffer_142644280::impl_FixedString_op_assign(const TextBuffer_142644280& a_other)
{
	Clear();
	detail_FixedString_Append(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142644280
