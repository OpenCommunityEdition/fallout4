#include "f4_common.h"
#include <new>

// @f4 0x142265950
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::AddFillStyle   render_shapedatapacked.h:373
#pragma push_macro("SF_INLINE")
namespace f4m_142265960 {
// src: PC_PDB_2019 0x142265960

#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned long UInt32;

namespace Render {
struct ComplexFill;
}

// Adds a reference to a Scaleform reference-counted object (out of line).
void Scaleform_RefCountImpl_AddRef(Render::ComplexFill* pobject);

template <class C>
class Ptr {
public:
    SF_INLINE Ptr(const Ptr<C>& src) {
        if (src.pObject) {
            Scaleform_RefCountImpl_AddRef(src.pObject);
        }
        pObject = src.pObject;
    }

    C* pObject;
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH {
    static SF_INLINE void Construct(void* p, const T& source) { ::new (p) T(source); }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    SF_INLINE void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(&this->Data[this->Size - 1], val);
    }
};

template <class ArrayData>
class ArrayBase {
public:
    SF_INLINE UPInt GetSize() const { return Data.Size; }
    template <class T>
    SF_INLINE void PushBack(const T& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > {};

template <class T, int SID, class SizePolicy>
class ArrayDH;

namespace Render {

struct ComplexFill;
struct StrokeStyleType;

struct FillStyleType {
    UInt32 Color;
    Ptr<ComplexFill> pFill;
};

class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();

    int RefCount;
};

template <class Container>
class ShapeDataPackedDecoder {
public:
    Container* pContainer;
    UPInt uUnknown08;
};

template <class Container>
class ShapeDataPacked : public ShapeDataInterface {
public:
    unsigned AddFillStyle(const FillStyleType& fill);

    Container* pContainer;
    ShapeDataPackedDecoder<Container> Decoder;
    unsigned StartingPos;
    float Multiplier;
    ArrayLH<FillStyleType, 2, ArrayDefaultPolicy> FillStyles;
    ArrayLH<StrokeStyleType, 2, ArrayDefaultPolicy> StrokeStyles;
};

// Appends a fill style and returns the new number of fill styles.
template <>
unsigned ShapeDataPacked<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::AddFillStyle(const FillStyleType& fill) {
    FillStyles.PushBack(fill);
    return static_cast<unsigned>(FillStyles.GetSize());
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142265960
#pragma pop_macro("SF_INLINE")
