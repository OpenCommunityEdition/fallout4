#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a88d70
// hkArrayBase<hkVector4f>::_insertAt   hkarray.inl:400
namespace f4m_141a88d80 {
class hkMemoryAllocator;
class hkVector4f { public: float v[4]; };

template <class T> class hkArrayBase
{
public:
	void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert);
	void _insertAt(hkMemoryAllocator& alloc, int index, const T* p, int numtoinsert);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a88d80
template <>
void hkArrayBase<hkVector4f>::_insertAt(hkMemoryAllocator& alloc, int index, const hkVector4f* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}
}   // namespace f4m_141a88d80
