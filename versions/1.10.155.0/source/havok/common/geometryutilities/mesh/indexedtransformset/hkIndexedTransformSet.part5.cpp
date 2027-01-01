#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ab7ef0
// hkIndexedTransformSet::operator delete   hkindexedtransformset.h:96
namespace f4m_141ab7f00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkIndexedTransformSet_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab7f00

// @f4 0x141ab8050
// hkArrayBase<hkMatrix4f>::_reserveExactly   hkarray.inl:65
namespace f4m_141ab8060 {
// src: placeholder name hkArrayBase_reserveExactly_2 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141ab8060 {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_reserveExactly_2(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141ab8060::hkArrayBase_reserveExactly_2(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 64);
    return hkResult(0);
}
}   // namespace f4m_141ab8060

// @f4 0x141ab81f0
// hkArray<hkMatrix4f,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141ab8200 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
class hkMatrix4f { public: hkVector4f m_col0; hkVector4f m_col1; hkVector4f m_col2; hkVector4f m_col3; };
// src: PC_PDB_2019 0x141ab8200
template <>
hkResult hkArray<hkMatrix4f, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkMatrix4f));
    return HK_SUCCESS;
}
}   // namespace f4m_141ab8200
