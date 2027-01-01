#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ab6da0
// hkIndexedTransformSet::setMatrices   hkindexedtransformset.cpp:100
namespace f4m_141ab6db0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <class T>
class hkArrayBase {
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkString {
public:
    static void memCpy16(void* dst, const void* src, int numQuads) {
        __m128* d = static_cast<__m128*>(dst);
        const __m128* s = static_cast<const __m128*>(src);
        while (numQuads--) {
            *d++ = *s++;
        }
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

class hkIndexedTransformSet : public hkReferencedObject {
public:
    void setMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices);
    void getMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const;

    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;
};

// src: PC_PDB_2019 0x141ab6db0
void hkIndexedTransformSet::setMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices) {
    if (numMatrices > 0) {
        hkString::memCpy16(&m_matrices[startIndex], matrices, numMatrices * (sizeof(hkMatrix4f) / 16));
    }
}
}   // namespace f4m_141ab6db0

// @f4 0x141ab6de0
// hkIndexedTransformSet::setInverseMatrices   hkindexedtransformset.cpp:247
namespace f4m_141ab6df0 {
struct hkVector4f
{
    __m128 v;
};

struct hkMatrix4f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    char pad[8];
};

class hkIndexedTransformSet : public hkReferencedObject
{
public:
    void setInverseMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices);

    hkMatrix4f* m_matrices;             // 0x10
    int m_matricesSize;
    int m_matricesCapacity;
    hkMatrix4f* m_inverseMatrices;      // 0x20
    int m_inverseMatricesSize;          // 0x28
    int m_inverseMatricesCapacity;
};

inline void memCpy16(hkVector4f* dst, const hkVector4f* src, int numQuads)
{
    if (numQuads != 0)
    {
        do
        {
            dst->v = src->v;
            ++dst;
            ++src;
            --numQuads;
        } while (numQuads != 0);
    }
}

// src: PC_PDB_2019 0x141ab6df0
void hkIndexedTransformSet::setInverseMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices)
{
    if (m_inverseMatricesSize > 0 && numMatrices > 0)
    {
        hkVector4f* dst = (hkVector4f*)(m_inverseMatrices + startIndex);
        memCpy16(dst, (const hkVector4f*)matrices, (int)(numMatrices * (sizeof(hkMatrix4f) / sizeof(hkVector4f))));
    }
}
}   // namespace f4m_141ab6df0

// @f4 0x141ab6e30
// hkIndexedTransformSet::getMatrices   hkindexedtransformset.cpp:214
namespace f4m_141ab6e40 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <class T>
class hkArrayBase {
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkString {
public:
    static void memCpy16(void* dst, const void* src, int numQuads) {
        __m128* d = static_cast<__m128*>(dst);
        const __m128* s = static_cast<const __m128*>(src);
        while (numQuads--) {
            *d++ = *s++;
        }
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

class hkIndexedTransformSet : public hkReferencedObject {
public:
    void setMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices);
    void getMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const;

    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;
};

// src: PC_PDB_2019 0x141ab6e40
void hkIndexedTransformSet::getMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const {
    if (numMatrices > 0) {
        hkString::memCpy16(matrices, &m_matrices[startIndex], numMatrices * (sizeof(hkMatrix4f) / 16));
    }
}
}   // namespace f4m_141ab6e40

// @f4 0x141ab6e70
// hkIndexedTransformSet::getInverseMatrices   hkindexedtransformset.cpp:226
namespace f4m_141ab6e80 {
class hkVector4f
{
public:
	hkVector4f& operator=(const hkVector4f& v)
	{
		m_quad = v.m_quad;
		return *this;
	}

	__m128 m_quad;
};

// g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0001]
extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;
extern const hkVector4f DAT_143828650;

class hkMatrix4f
{
public:
	void setIdentity()
	{
		m_col0 = DAT_143828620;
		m_col1 = DAT_143828630;
		m_col2 = DAT_143828640;
		m_col3 = DAT_143828650;
	}

	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
	hkVector4f m_col3;
};

template <class T>
class hkArrayMatrices
{
public:
	int getSize() const { return m_size; }
	const T& operator[](int i) const { return m_data[i]; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkString
{
public:
	static void memCpy16(void* dst, const void* src, int numQuads)
	{
		const hkVector4f* srcQuad = reinterpret_cast<const hkVector4f*>(src);
		hkVector4f* dstQuad = reinterpret_cast<hkVector4f*>(dst);
		for (; numQuads != 0; numQuads--)
		{
			*dstQuad = *srcQuad;
			dstQuad++;
			srcQuad++;
		}
	}
};

class hkIndexedTransformSet
{
public:
	void getInverseMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const;

	char pad000[0x10];
	hkArrayMatrices<hkMatrix4f> m_matrices;
	hkArrayMatrices<hkMatrix4f> m_inverseMatrices;
};

// src: PC_PDB_2019 0x141ab6e80
void hkIndexedTransformSet::getInverseMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const
{
	if (m_inverseMatrices.getSize() > 0)
	{
		if (numMatrices > 0)
			hkString::memCpy16(matrices, &m_inverseMatrices[startIndex], static_cast<int>(numMatrices * (sizeof(hkMatrix4f) / 16)));
	}
	else
	{
		for (int i = 0; i < numMatrices; i++)
			matrices[i].setIdentity();
	}
}
}   // namespace f4m_141ab6e80

// @f4 0x141ab6f10
// hkIndexedTransformSet::calculateMatrices   hkindexedtransformset.cpp:111
namespace f4m_141ab6f20 {
class hkIndexedTransformSet : public hkReferencedObject {
  hkArray<hkMatrix4f> m_matrices;
  hkArray<hkMatrix4f> m_inverseMatrices;

public:
  void calculateMatrices(hkArray<hkMatrix4f> &matricesOut) const;
};
// src: PC_PDB_2019 0x141ab6f20
void hkIndexedTransformSet::calculateMatrices(
    hkArray<hkMatrix4f> &matricesOut) const {
  const int n = m_matrices.getSize();
  matricesOut.setSize(n);
  const hkMatrix4f *matrices = m_matrices.begin();
  if (m_inverseMatrices.getSize() > 0) {
    const hkMatrix4f *inverse = m_inverseMatrices.begin();
    for (int i = 0; i < n; ++i)
      matricesOut[i].setMul(matrices[i], inverse[i]);
  } else {
    hkString::memCpy16(matricesOut.begin(), matrices,
                       int(sizeof(hkMatrix4f) / 16 * n));
  }
}
}   // namespace f4m_141ab6f20

// @f4 0x141ab7130
// hkIndexedTransformSet::calculateMatrices   hkindexedtransformset.cpp:132
namespace f4m_141ab7140 {
// src: Havok 2013.2 Source/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp:131 (PC_PDB_2019 0x141ab7140)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hkIndexedTransformSet;
struct hkMeshBoneIndexMapping;
// src: Havok 2013.2 hkIndexedTransformSet.h:87 (size 0x68)
class hkIndexedTransformSet : public hkReferencedObject
{
public:
    __forceinline int getNumMatrices() const { return m_matrices.getSize(); }
    __forceinline bool hasInverseMatrices() const { return m_inverseMatrices.getSize() > 0; }
    void calculateMatrices(hkMatrix4f const & parentToWorld, hkArray<hkMatrix4f,hkContainerHeapAllocator> & matricesOut) const;
    hkArray<hkMatrix4f,hkContainerHeapAllocator> m_matrices;
    hkArray<hkMatrix4f,hkContainerHeapAllocator> m_inverseMatrices;
    hkArray<short,hkContainerHeapAllocator> m_matricesOrder;
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping,hkContainerHeapAllocator> m_indexMappings;
    hkBool m_allMatricesAreAffine;
};
// src: Havok 2013.2 hkIndexedTransformSet.h:19 (size 0x10)
struct hkMeshBoneIndexMapping
{
    hkArray<short,hkContainerHeapAllocator> m_mapping;
};

void hkIndexedTransformSet::calculateMatrices(const hkMatrix4f& parentToWorld, hkArray<hkMatrix4f,hkContainerHeapAllocator>& matricesOut) const
{
    const int numMatrices = getNumMatrices();
    matricesOut.setSize(numMatrices);
    hkMatrix4f* dstMatrices = matricesOut.begin();

    const hkMatrix4f* boneToModel = m_matrices.begin();

    const hkBool32 parentToWorldIsIdentity = parentToWorld.isApproximatelyIdentity(hkSimdFloat32::fromFloat(1e-5f));

    if (parentToWorldIsIdentity)
    {
        if (hasInverseMatrices())
        {
            const hkMatrix4f* localToBone = m_inverseMatrices.begin();
            for (int i = 0; i < numMatrices; i++)
            {
                dstMatrices[i].setMul(boneToModel[i], localToBone[i]);
            }
        }
        else
        {
            hkString::memCpy16(dstMatrices, boneToModel, sizeof(hkMatrix4f) / 16 * numMatrices);
        }
    }
    else
    {
        if (hasInverseMatrices())
        {
            const hkMatrix4f* localToBone = m_inverseMatrices.begin();
            hkMatrix4f boneToWorld;

            for (int i = 0; i < numMatrices; i++)
            {
                boneToWorld.setMul(parentToWorld, boneToModel[i]);
                dstMatrices[i].setMul(boneToWorld, localToBone[i]);
            }
        }
        else
        {
            for (int i = 0; i < numMatrices; i++)
            {
                dstMatrices[i].setMul(parentToWorld, boneToModel[i]);
            }
        }
    }
}
}   // namespace f4m_141ab7140

// @f4 0x141ab77b0
// hkIndexedTransformSet::calculateMatrix   hkindexedtransformset.cpp:183
namespace f4m_141ab77c0 {
// src: PC_PDB_2019 0x141ab77c0
// Havok/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp

struct hkMeshBoneIndexMapping
{
    hkArray<hkInt16> m_mapping;
};

class hkIndexedTransformSet : public hkReferencedObject
{
public:
    void calculateMatrix(int index, hkMatrix4f& matrixOut) const;

    hkArray<hkMatrix4f> m_matrices;
    hkArray<hkMatrix4f> m_inverseMatrices;
    hkArray<hkInt16> m_matricesOrder;
    hkArray<hkStringPtr> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping> m_indexMappings;
    hkBool m_allMatricesAreAffine;
};

void hkIndexedTransformSet::calculateMatrix(int index, hkMatrix4f& matrixOut) const
{
    const hkMatrix4f* matrices = m_matrices.begin();
    if (m_inverseMatrices.getSize() > 0)
    {
        matrixOut.setMul(matrices[index], m_inverseMatrices[index]);
    }
    else
    {
        matrixOut = matrices[index];
    }
}
}   // namespace f4m_141ab77c0

// @f4 0x141ab7950
// hkIndexedTransformSet::calculateMatrix   hkindexedtransformset.cpp:197
namespace f4m_141ab7960 {
// src: Havok 2013.2, Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp:196 (PC_PDB_2019 0x141ab7960)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hkIndexedTransformSet;
struct hkMeshBoneIndexMapping;
// src: Havok 2013.2, Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.h:87 (size 0x68)
class hkIndexedTransformSet : public hkReferencedObject
{
public:
    __forceinline bool hasInverseMatrices() const { return m_inverseMatrices.getSize() > 0; }
    void calculateMatrix(hkMatrix4f const& parentToWorld, int index, hkMatrix4f& matrixOut) const;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseMatrices;
    hkArray<short, hkContainerHeapAllocator> m_matricesOrder;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_indexMappings;
    hkBool m_allMatricesAreAffine;
};
// src: Havok 2013.2, Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.h:19 (size 0x10)
struct hkMeshBoneIndexMapping
{
    hkArray<short, hkContainerHeapAllocator> m_mapping;
};

void hkIndexedTransformSet::calculateMatrix(const hkMatrix4f& parentToWorld, int index, hkMatrix4f& matrixOut) const
{
    const hkMatrix4f* localToBone = m_inverseMatrices.begin();
    const hkMatrix4f* boneToModel = m_matrices.begin();
    if (hasInverseMatrices())
    {
        hkMatrix4f tmp;
        tmp.setMul(parentToWorld, boneToModel[index]);
        matrixOut.setMul(tmp, localToBone[index]);
    }
    else
    {
        matrixOut.setMul(parentToWorld, boneToModel[index]);
    }
}
}   // namespace f4m_141ab7960

// @f4 0x141ab7d00
// hkIndexedTransformSet::hkIndexedTransformSet   hkindexedtransformset.cpp:32
namespace f4m_141ab7d10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e071f0[];

Object* hkIndexedTransformSet_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e071f0;
    return apArg1;
}
}   // namespace f4m_141ab7d10

// @f4 0x141ab7f50
// hkIndexedTransformSet::`scalar deleting destructor'
namespace f4m_141ab7f60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkIndexedTransformSet_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ab7f60(hkObj* self, uint32_t flags) {
    hkIndexedTransformSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ab7f60

// @f4 0x141ab83f0
// hkArrayBase<hkStringPtr>::setSizeUnchecked   hkarray.inl:342
namespace f4m_141ab8400 {
// hkArrayBase_setSizeUnchecked: 142 bytes.
// Real name (PC_PDB_2019): hkArrayBase<hkStringPtr>::setSizeUnchecked
// Declaration: void hkArrayBase<hkStringPtr>::setSizeUnchecked(int n)
// Decorated: ?setSizeUnchecked@?$hkArrayBase@VhkStringPtr@@@@QEAAXH@Z
// Original source file: Havok/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp
// Tag it: // src: PC_PDB_2019 0x141ab8400   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141ab8400` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`



class hkStringPtr
{
public:
    hkStringPtr() throw();
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};

template <typename T>
class hkArrayBase
{
public:
    void setSizeUnchecked(int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ab8400
template <>
void hkArrayBase<hkStringPtr>::setSizeUnchecked(int n)
{
    hkStringPtr* d = m_data + n;
    for (int i = m_size - n - 1; i >= 0; --i)
        d[i].~hkStringPtr();
    int cur = m_size;
    int num = n - cur;
    hkStringPtr* p = m_data + cur;
    if (num > 0)
    {
        uint64_t i = (unsigned)num;
        do
        {
            new (p) hkStringPtr();
            ++p;
            --i;
        } while (i != 0);
    }
    m_size = n;
}
}   // namespace f4m_141ab8400
