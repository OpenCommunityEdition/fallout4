#include "f4_common.h"
#include <new>
#include <float.h>
#include <string.h>

// @f4 0x1422651c0
// Scaleform::Ptr<Scaleform::GFx::ImageCreator>::Ptr<Scaleform::GFx::ImageCreator>   sf_refcount.h:397
namespace f4m_1422651d0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1422651d0

// @f4 0x142265530
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::~ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >
namespace f4m_142265540 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void Render_ShapeDataPacked_dtor(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_2(&apArg1->m48);
    Scaleform_ArrayDataBase_dtor(&apArg1->m30);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142265540

// @f4 0x142265670
// Scaleform::Ptr<Scaleform::Render::ComplexFill>::operator=   sf_refcount.h:455
namespace f4m_142265680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142265680

// @f4 0x1422656b0
// Scaleform::Ptr<Scaleform::GFx::DrawingContext::PackedShape>::operator=   sf_refcount.h:462
namespace f4m_1422656c0 {
// src: PC_PDB_2019 0x1422656c0
namespace Scaleform
{
	namespace GFx
	{
		namespace DrawingContext
		{
			class PackedShape;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::DrawingContext::PackedShape>;
}
}   // namespace f4m_1422656c0

// @f4 0x1422659c0
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::AddStrokeStyle   render_shapedatapacked.h:377
namespace f4m_1422659d0 {
extern void Render_StrokeStyleType_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

uint32_t Render_ShapeDataPacked_AddStrokeStyle(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1 + 0x48), (uint64_t)(argument1 + 0x48), (uint64_t)(*(int64_t *)(argument1 + 0x50) + 1));
  value1 = *(int64_t *)(argument1 + 0x48) + (*(int64_t *)(argument1 + 0x50) * 5 + -5) * 8;
  if (value1 != 0) {
    Render_StrokeStyleType_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(uint32_t *)(argument1 + 0x50);
}
}   // namespace f4m_1422659d0

// @f4 0x142266a00
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndPath   render_shapedatapacked.h:416
namespace f4m_142266a10 {
namespace Scaleform {

struct ArrayDefaultPolicy {
};

template <class T, int N, class P>
class ArrayDH {
    char mData[8];
};

namespace Render {

struct ShapeDataInterface {
    char mPad[16];
};

template <class C>
struct PathDataEncoder {
    C* pContainer;
    float Multiplier;

    unsigned int WriteEndPath();
};

template <class C>
class ShapeDataPacked : public ShapeDataInterface {
public:
    C* pContainer;
    char Decoder[16];
    unsigned int StartingPos;
    float Multiplier;

    void EndPath();
};

// src: PC_PDB_2019 0x142266a10
template <class C>
void ShapeDataPacked<C>::EndPath()
{
    PathDataEncoder<C> encoder;
    encoder.pContainer = this->pContainer;
    encoder.Multiplier = this->Multiplier;
    encoder.WriteEndPath();
}

template class ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142266a10

// @f4 0x142266a40
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndShape   render_shapedatapacked.h:422
namespace f4m_142266a50 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template<class T, int N> struct AllocatorDH {};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void Reserve(void const* heap, unsigned __int64 capacity);

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* Heap;
};

template<class T, int N, class P>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, N>, P>
{
};

namespace Render {

template<class ArrayType>
class ShapeDataPacked
{
public:
    void* pad0;
    void* pad8;
    ArrayType* pContainer;
    void EndShape();
};

} // namespace Render
} // namespace Scaleform

template<class ArrayType>
void Scaleform::Render::ShapeDataPacked<ArrayType>::EndShape()
{
    typedef Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy> DataT;
    DataT* data = this->pContainer;
    unsigned __int64 oldSize = data->Size;
    void* heap = data->Heap;
    unsigned __int64 newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        if (newSize < (data->Capacity >> 1))
            data->Reserve(heap, newSize);
    }
    else
    {
        if (newSize > data->Capacity)
            data->Reserve(heap, newSize + (newSize >> 2));
    }
    data->Size = newSize;
    unsigned char* end = data->Data + newSize - 1;
    if (end)
        *end = 0;
}

// src: PC_PDB_2019 0x142266a50
template class Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;
}   // namespace f4m_142266a50

// @f4 0x142266ab0
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::EndShape   render_shapedatapacked.h:255
namespace f4m_142266ac0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template<class T, int N> struct AllocatorDH {};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void Reserve(void const* heap, unsigned __int64 capacity);

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* Heap;
};

template<class T, int N, class P> class ArrayDH {};

namespace Render {

struct PathDataEncoder {
    ArrayDataBase<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>* Data;
};

template<class ArrayType>
class ShapeDataPackedEncoder
{
public:
    PathDataEncoder Encoder;
    float Multiplier;
    void EndShape();
};

} // namespace Render
} // namespace Scaleform

template<class ArrayType>
void Scaleform::Render::ShapeDataPackedEncoder<ArrayType>::EndShape()
{
    typedef Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy> DataT;
    unsigned __int64 size = this->Encoder.Data->Size;
    DataT* data = this->Encoder.Data;
    void* heap = data->Heap;
    size = size + 1;
    if (size < data->Size)
    {
        if (size < (data->Capacity >> 1))
            data->Reserve(heap, size);
    }
    else
    {
        if (size > data->Capacity)
            data->Reserve(heap, size + (size >> 2));
    }
    data->Size = size;
    unsigned char* end = data->Data + size - 1;
    if (end)
        *end = 0;
}

// src: PC_PDB_2019 0x142266ac0
template class Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;
}   // namespace f4m_142266ac0

// @f4 0x142266b80
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetFillStyle   render_shapedatapacked.h:443
namespace f4m_142266b90 {
// src: PC_PDB_2019 0x142266b90
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct FillStyleType {
    unsigned int type;
    unsigned char pad[4];
    void* ptr;
};

struct ShapeDataPacked {
    unsigned char pad[0x30];
    FillStyleType* fillStyles;
};

void Render_ShapeDataPacked_GetFillStyle(const ShapeDataPacked* self, unsigned int idx, FillStyleType* out)
{
    FillStyleType* src = self->fillStyles + (idx - 1);
    out->type = src->type;
    if (src->ptr != nullptr) {
        Scaleform_RefCountImpl_AddRef(src->ptr);
    }
    if (out->ptr != nullptr) {
        Scaleform_RefCountImpl_Release(out->ptr);
    }
    out->ptr = src->ptr;
}
}   // namespace f4m_142266b90

// @f4 0x142266bd0
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetFillStyleCount   render_shapedatapacked.h:432
namespace f4m_142266be0 {
struct Record_142266be0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    int value;
};
int Render_ShapeDataPacked_GetFillStyleCount(const Record_142266be0* record)
{
    return record->value;
}
}   // namespace f4m_142266be0

// @f4 0x142266be0
// Scaleform::GFx::DrawingContext::GetHeap   gfx_drawingcontext.h:160
namespace f4m_142266bf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};


void* GFx_DrawingContext_GetHeap(Object* apArg1)
{
    return apArg1->m28->m0;
}
}   // namespace f4m_142266bf0

// @f4 0x142266c30
// Scaleform::Render::ShapeMeshProvider::GetShapeData   render_shapemeshprovider.h:161
namespace f4m_142266c40 {
struct Record_142266c40
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 value;
};
unsigned __int64 Render_ShapeMeshProvider_GetShapeData(const Record_142266c40* record)
{
    return record->value;
}
}   // namespace f4m_142266c40

// @f4 0x142266c40
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned char,Scaleform::AllocatorDH<unsigned char,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_142266c50 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize()
{
    return form;
}
}   // namespace f4m_142266c50

// @f4 0x142266c50
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStartingPos   render_shapedatapacked.h:457
namespace f4m_142266c60 {
struct Record_142266c60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    int value;
};
int Render_ShapeDataPacked_GetStartingPos(const Record_142266c60* record)
{
    return record->value;
}
}   // namespace f4m_142266c60

// @f4 0x142266c60
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStrokeStyle   render_shapedatapacked.h:449
namespace f4m_142266c70 {
// src: PC_PDB_2019 0x142266c70
// Scaleform::Render::ShapeDataPacked<
//     Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class ArrayDH
{
};

template <class T, int N, class Policy>
class ArrayLH
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataPackedDecoder
{
public:
	char m_state[16];
};

template <class T>
class ShapeDataPacked : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* pContainer;   // 0x10
	ShapeDataPackedDecoder<T> Decoder;                                                 // 0x18
	unsigned int StartingPos;                                                          // 0x28
	float Multiplier;                                                                  // 0x2c
	Scaleform::ArrayLH<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> FillStyles;    // 0x30
	Scaleform::ArrayLH<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> StrokeStyles;  // 0x48
};

template <class T>
void ShapeDataPacked<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = StrokeStyles.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace f4m_142266c70

// @f4 0x142266c80
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::GetStrokeStyleCount   render_shapedatapacked.h:437
namespace f4m_142266c90 {
struct Record_142266c90
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    int value;
};
int Render_ShapeDataPacked_GetStrokeStyleCount(const Record_142266c90* record)
{
    return record->value;
}
}   // namespace f4m_142266c90

// @f4 0x142266c90
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::IsEmpty   render_shapedatapacked.h:426
namespace f4m_142266ca0 {
namespace Scaleform
{
	struct ArrayDefaultPolicy {};

	template <class T, int SID, class SizePolicy>
	class ArrayDH
	{
	public:
		size_t GetSize() const { return Size; }
		T* Data;
		size_t Size;
		size_t Policy;
		void* pHeap;
	};

	namespace Render
	{
		template <class Container>
		class ShapeDataPacked
		{
		public:
			virtual bool IsEmpty() const;

			uint64_t unk08;          // 08
			Container* pContainer;   // 10
			uint64_t unk18;          // 18
			uint64_t unk20;          // 20
			unsigned StartPos;       // 28
		};

		// src: PC_PDB_2019 0x142266ca0
		template <>
		bool ShapeDataPacked<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::IsEmpty() const
		{
			return pContainer == 0 || pContainer->GetSize() <= StartPos;
		}
	}
}
}   // namespace f4m_142266ca0

// @f4 0x142266cb0
// Scaleform::GFx::DrawingContext::IsEmpty   gfx_drawingcontext.h:123
namespace f4m_142266cc0 {
struct Interface
{
    virtual void unknown000() = 0;
    virtual bool unknown008() = 0;
};

struct Context
{
    uint8_t unknown000[0x38];
    Interface* unknown038;
};

bool GFx_DrawingContext_IsEmpty(const Context* object)
{
    Interface* iface = object->unknown038;
    if (iface != NULL)
    {
        if (!iface->unknown008())
            return false;
    }
    return true;
}
}   // namespace f4m_142266cc0

// @f4 0x1422670c0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1422670d0 {
extern void Render_StrokeStyleType_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] * 5 + -5) * 8;
  if (value1 != 0) {
    Render_StrokeStyleType_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1422670d0

// @f4 0x142267120
// Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorLH<Scaleform::Render::StrokeStyleType,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142267130 {
extern void Render_StrokeStyleType_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] * 5 + -5) * 8;
  if (value1 != 0) {
    Render_StrokeStyleType_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_142267130

// @f4 0x142267920
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadEdge   render_shapedatapacked.h:475
namespace f4m_142267930 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Render_ShapeDataPackedDecoder_ReadEdge(void*);

void Render_ShapeDataPacked_ReadEdge(Object* apArg1)
{
    Render_ShapeDataPackedDecoder_ReadEdge(&apArg1->m18);
}
}   // namespace f4m_142267930

// @f4 0x142267a70
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadPathInfo   render_shapedatapacked.h:467
namespace f4m_142267a80 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Render_ShapeDataPackedDecoder_ReadPathInfo(void*);

void Render_ShapeDataPacked_ReadPathInfo(Object* apArg1)
{
    Render_ShapeDataPackedDecoder_ReadPathInfo(&apArg1->m18);
}
}   // namespace f4m_142267a80

// @f4 0x142267a80
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadPathInfo   render_shapedatapacked.h:93
namespace f4m_142267a90 {
// src: PC_PDB_2019 0x142267a90
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayDH<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/GFx/GFx_DrawingContext.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the shape arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Array of plain data with a heap-allocated buffer.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_EndShape = 0,
    Shape_NewPath  = 1,
    Shape_NewLayer = 2
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt15(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        if (!(t & 1))
        {
            *v = t >> 1;
            return 1;
        }
        *v = (t >> 1) | (pData->ValueAt(pos+1) << 7);
        return 2;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

    unsigned ReadSInt30(unsigned pos, int* v) const;

private:
    const ContainerType* pData;
};

// Packed shape data: a byte container plus the multiplier that turns the
// stored integer coordinates into floats.
template<class ContainerType>
class ShapeDataPackedDecoder
{
    enum DataTags
    {
        Tag_EndShape = 0,
        Tag_NewPath  = 1,
        Tag_NewLayer = 2
    };

public:
    ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                               unsigned* styles) const;

private:
    PathDataDecoder<ContainerType> Decoder;
    float                          OneOverMultiplier;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataPackedDecoder<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    unsigned tag;
    pos->Pos += Decoder.ReadUInt15(pos->Pos, &tag);
    if (tag != Tag_EndShape)
    {
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[0]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[1]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[2]);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartX);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartY);

        pos->LastX = pos->StartX;
        pos->LastY = pos->StartY;
        coord[0] = pos->StartX * OneOverMultiplier;
        coord[1] = pos->StartY * OneOverMultiplier;
    }
    return (ShapePathType)tag;
}

template class ShapeDataPackedDecoder<
    ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace f4m_142267a90

// @f4 0x142267d40
// Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadRawEdge   render_pathdatapacker.h:763
namespace f4m_142267d50 {
extern "C" const unsigned char Render_PathDataDecoder_Sizes[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    const T& operator[](size_t index) const { return Data[index]; }
    T* Data;
    size_t Size;
};

namespace Render {
class PathDataPackerTypes {};

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    unsigned ReadRawEdge(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x142267d50
template <>
unsigned PathDataDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = Render_PathDataDecoder_Sizes[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace f4m_142267d50

// @f4 0x142267db0
// Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadSInt30   render_pathdatapacker.h:808
namespace f4m_142267dc0 {
namespace Scaleform
{
    struct ArrayDefaultPolicy {};

    template <class T, int SID, class Policy>
    class ArrayDH
    {
    public:
        const T& operator[](unsigned int i) const { return Data[i]; }
        T* Data;
    };

    namespace Render
    {
        struct PathDataPackerTypes {};

        template <class ArrayType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned int ReadSInt30(unsigned int pos, int* v) const;
            const ArrayType* Data;
        };

        // src: PC_PDB_2019 0x142267dc0
        template <class ArrayType>
        unsigned int PathDataDecoder<ArrayType>::ReadSInt30(unsigned int pos, int* v) const
        {
            const unsigned char* d = &(*Data)[0];
            int b = (signed char)d[pos];
            switch (b & 3)
            {
            case 0:
                *v = (b >> 2);
                return 1;
            case 1:
                *v = ((signed char)d[pos + 1] << 6) | ((b >> 2) & 0x3f);
                return 2;
            case 2:
                *v = ((((signed char)d[pos + 2] << 8) | d[pos + 1]) << 6) | ((b >> 2) & 0x3f);
                return 3;
            default:
                *v = (((((signed char)d[pos + 3] << 8) | d[pos + 2]) << 8 | d[pos + 1]) << 6) | ((b >> 2) & 0x3f);
                return 4;
            }
        }
    }
}

template unsigned int Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadSInt30(unsigned int, int*) const;
}   // namespace f4m_142267dc0

// @f4 0x142267e60
// Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadUInt15   render_pathdatapacker.h:733
namespace f4m_142267e70 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    class MemoryHeap;
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
            MemoryHeap* pHeap;
        } Data;
    };

    namespace Render
    {
        class PathDataPackerTypes
        {
        };

        template<class ContainerType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned ReadUInt15(unsigned pos, unsigned* v) const;

            const ContainerType* Data;
        };
    }
}

// Decodes an unsigned value stored in 1-2 bytes: bit 0 of the first byte says whether a second byte follows.
// src: PC_PDB_2019 0x142267e70
template<class ContainerType>
unsigned Scaleform::Render::PathDataDecoder<ContainerType>::ReadUInt15(unsigned pos, unsigned* v) const
{
    const ContainerType& data = *Data;
    unsigned t = data[pos];
    if ((t & 1) == 0)
    {
        *v = t >> 1;
        return 1;
    }
    *v = (t >> 1) | (data[pos + 1] << 7);
    return 2;
}

template unsigned Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadUInt15(unsigned pos, unsigned* v) const;
}   // namespace f4m_142267e70

// @f4 0x142267ea0
// Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadUInt30   render_pathdatapacker.h:778
namespace f4m_142267eb0 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    class MemoryHeap;
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
            MemoryHeap* pHeap;
        } Data;
    };

    namespace Render
    {
        class PathDataPackerTypes
        {
        };

        template<class ContainerType>
        class PathDataDecoder : public PathDataPackerTypes
        {
        public:
            unsigned ReadUInt30(unsigned pos, unsigned* v) const;

            const ContainerType* Data;
        };
    }
}

// Decodes an unsigned value stored in 1-4 bytes: the low two bits of the first byte give the extra byte count.
// src: PC_PDB_2019 0x142267eb0
template<class ContainerType>
unsigned Scaleform::Render::PathDataDecoder<ContainerType>::ReadUInt30(unsigned pos, unsigned* v) const
{
    const ContainerType& data = *Data;
    unsigned t = data[pos];
    switch (t & 3)
    {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (data[pos + 1] << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (data[pos + 1] << 6) | (data[pos + 2] << 14);
        return 3;
    }
    *v = (t >> 2) | (data[pos + 1] << 6) | (data[pos + 2] << 14) | (data[pos + 3] << 22);
    return 4;
}

template unsigned Scaleform::Render::PathDataDecoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::ReadUInt30(unsigned pos, unsigned* v) const;
}   // namespace f4m_142267eb0

// @f4 0x142267f40
// Scaleform::ListNode<Scaleform::GFx::DrawingContext>::RemoveNode   sf_list.h:49
namespace f4m_142267f50 {
void Scaleform_ListNode_RemoveNode(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 0x18) = argument1[1];
  *(int64_t *)(argument1[1] + 0x10) = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142267f50

// @f4 0x142268310
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::StartPath   render_shapedatapacked.h:392
namespace f4m_142268320 {
struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x14];
    float m2c;
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    int m10;
};

struct StackObj20
{
    void* m0;
    float m8;
};

void Render_PathDataEncoder_WriteUInt15(void*, int, int, int);
void Render_PathDataEncoder_WriteUInt30(void*, int);
void Render_PathDataEncoder_WriteSInt30(void*, int);

void Render_ShapeDataPacked_StartPath(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, int apArg5, int apArg6, float apArg7, float apArg8)
{
    StackObj20 tmp;
    void* value = apArg1->m10;
    tmp.m8 = apArg1->m2c;
    float value2 = apArg1->m2c;
    tmp.m0 = value;
    Render_PathDataEncoder_WriteUInt15(&tmp, apArg3, apArg3, apArg4);
    Render_PathDataEncoder_WriteUInt30(&tmp, apArg4);
    Render_PathDataEncoder_WriteUInt30(&tmp, apArg5);
    Render_PathDataEncoder_WriteUInt30(&tmp, apArg6);
    int x = (int)(value2 * apArg7);
    apArg2->mc = x;
    apArg2->m4 = x;
    Render_PathDataEncoder_WriteSInt30(&tmp, x);
    int y = (int)(value2 * apArg8);
    apArg2->m10 = y;
    apArg2->m8 = y;
    Render_PathDataEncoder_WriteSInt30(&tmp, y);
}
}   // namespace f4m_142268320

// @f4 0x1422683c0
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::StartPath   render_shapedatapacked.h:199
namespace f4m_1422683d0 {
// src: PC_PDB_2019 0x1422683d0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    struct ArrayDefaultPolicy;

    template <class, int, class> class ArrayDH;

    namespace Render
    {
        struct ShapePosInfo
        {
            uint8_t unknown000[0x4];
            int StartX;
            int StartY;
            int LastX;
            int LastY;
        };

        enum ShapePathType
        {
        };

        struct PathDataPackerTypes
        {
        };

        template <class> class PathDataEncoder;
        template <class> class ShapeDataPackedEncoder;

        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            // src: PC_PDB_2019 0x14226a5d0
            unsigned WriteUInt15(unsigned v);
            // src: PC_PDB_2019 0x14226a720
            unsigned WriteUInt30(unsigned v);
            // src: PC_PDB_2019 0x14226a220
            unsigned WriteSInt30(int v);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        template <>
        class ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned leftStyle, unsigned rightStyle,
                           unsigned strokeStyle, float startX, float startY);

            PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > Encoder;
            float Multiplier;
        };

        void ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::StartPath(
            ShapePosInfo* pos, ShapePathType type, unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle,
            float startX, float startY)
        {
            Encoder.WriteUInt15(type);
            Encoder.WriteUInt30(leftStyle);
            Encoder.WriteUInt30(rightStyle);
            Encoder.WriteUInt30(strokeStyle);
            pos->StartX = pos->LastX = int(startX * Multiplier);
            Encoder.WriteSInt30(pos->StartX);
            pos->StartY = pos->LastY = int(startY * Multiplier);
            Encoder.WriteSInt30(pos->StartY);
        }
    }
}
}   // namespace f4m_1422683d0

// @f4 0x142268450
// Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::UpdateFillStyle   render_shapedatapacked.h:381
namespace f4m_142268460 {
struct Element142268460_142268460
{
    uint32_t value;
    uint32_t unk04;
    void* unk08;
};

struct Container142268460_142268460
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Element142268460_142268460* elements;
};

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

void Render_ShapeDataPacked_UpdateFillStyle(Container142268460_142268460* container, uint32_t index, Element142268460_142268460* source)
{
    uint32_t value = source->value;
    size_t slot = (size_t)(index - 1) * 16;
    Element142268460_142268460* dest = (Element142268460_142268460*)((char*)container->elements + slot);
    dest->value = value;

    void* old = source->unk08;
    if (old != 0)
        Scaleform_RefCountImpl_AddRef(old);

    void* replaced = dest->unk08;
    if (replaced != 0)
        Scaleform_RefCountImpl_Release(replaced);

    dest->unk08 = source->unk08;
}
}   // namespace f4m_142268460

// @f4 0x142268710
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteEndPath   render_pathdatapacker.h:642
namespace f4m_142268720 {
struct Object_142268720
{
    uint8_t* data;              
    uint64_t count;             
    uint64_t capacity;          
    uint64_t unk18;             
};

struct Holder_142268720
{
    Object_142268720* buffer;   
};

void Scaleform_ArrayDataBase_Reserve(Object_142268720* buffer, uint64_t tag, uint64_t newCapacity);

int Render_PathDataEncoder_WriteEndPath(Holder_142268720* holder)
{
    uint64_t newCount = holder->buffer->count;
    ++newCount;
    uint64_t tag = holder->buffer->unk18;
    Object_142268720* buffer = holder->buffer;

    if (newCount < buffer->count)
    {
        if (newCount < (buffer->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve(buffer, tag, newCount);
    }
    else
    {
        if (newCount > buffer->capacity)
            Scaleform_ArrayDataBase_Reserve(buffer, tag, newCount + (newCount >> 2));
    }

    uint8_t* marker = buffer->data;
    buffer->count = newCount;
    int result = 1;
    --marker;
    marker += newCount;
    if (marker)
        *marker = 0xf;
    return result;
}
}   // namespace f4m_142268720

// @f4 0x14226a210
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteSInt30   render_pathdatapacker.h:449
namespace f4m_14226a220 {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x14226a220
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteSInt30(int v) {
    if (v >= -32 && v <= 31) {
        Data->PushBack(static_cast<uint8_t>(v << 2));
        return 1;
    }
    if (v >= -8192 && v <= 8191) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 1));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        return 2;
    }
    if (v >= -2097152 && v <= 2097151) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 2));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        Data->PushBack(static_cast<uint8_t>(v >> 14));
        return 3;
    }
    Data->PushBack(static_cast<uint8_t>((v << 2) | 3));
    Data->PushBack(static_cast<uint8_t>(v >> 6));
    Data->PushBack(static_cast<uint8_t>(v >> 14));
    Data->PushBack(static_cast<uint8_t>(v >> 22));
    return 4;
}
}   // namespace f4m_14226a220

// @f4 0x14226a5c0
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteUInt15   render_pathdatapacker.h:391
namespace f4m_14226a5d0 {
struct ScaleformArrayData
{
    unsigned char* Data;       // 0x00
    unsigned __int64 Size;      // 0x08
    unsigned __int64 Capacity;  // 0x10
    void* Heap;                 // 0x18
};

struct PathDataEncoder
{
    ScaleformArrayData* Data;  // 0x00
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ScaleformArrayData* self, void* heap, unsigned __int64 capacity);

unsigned int Render_PathDataEncoder_WriteUInt15(PathDataEncoder* encoder, unsigned int v)
{
    unsigned __int64 newSize = encoder->Data->Size + 1;
    ScaleformArrayData* data = encoder->Data;
    if (v <= 0x7F)
    {
        unsigned char byte = (unsigned char)(v * 2);
        void* heap = data->Heap;
        if (newSize < data->Size)
        {
            if (newSize < (data->Capacity >> 1))
                Scaleform_ArrayDataBase_Reserve(data, heap, newSize);
        }
        else
        {
            if (newSize > data->Capacity)
                Scaleform_ArrayDataBase_Reserve(data, heap, newSize + (newSize >> 2));
        }
        unsigned char* buffer = data->Data;
        data->Size = newSize;
        unsigned char* dest = &buffer[newSize - 1];
        if (dest != nullptr)
            *dest = byte;
        return 1;
    }
    unsigned char firstByte = (unsigned char)((v * 2) | 1);
    void* firstHeap = data->Heap;
    if (newSize < data->Size)
    {
        if (newSize < (data->Capacity >> 1))
            Scaleform_ArrayDataBase_Reserve(data, firstHeap, newSize);
    }
    else
    {
        if (newSize > data->Capacity)
            Scaleform_ArrayDataBase_Reserve(data, firstHeap, newSize + (newSize >> 2));
    }
    unsigned char* firstBuffer = data->Data;
    data->Size = newSize;
    unsigned char* firstDest = &firstBuffer[newSize - 1];
    if (firstDest != nullptr)
        *firstDest = firstByte;

    unsigned __int64 secondSize = encoder->Data->Size + 1;
    ScaleformArrayData* nextData = encoder->Data;
    unsigned char secondByte = (unsigned char)(v >> 7);
    void* secondHeap = nextData->Heap;
    if (secondSize < nextData->Size)
    {
        if (secondSize < (nextData->Capacity >> 1))
            Scaleform_ArrayDataBase_Reserve(nextData, secondHeap, secondSize);
    }
    else
    {
        if (secondSize > nextData->Capacity)
            Scaleform_ArrayDataBase_Reserve(nextData, secondHeap, secondSize + (secondSize >> 2));
    }
    unsigned char* secondBuffer = nextData->Data;
    nextData->Size = secondSize;
    unsigned char* secondDest = &secondBuffer[secondSize - 1];
    if (secondDest != nullptr)
        *secondDest = secondByte;
    return 2;
}
}   // namespace f4m_14226a5d0

// @f4 0x14226a710
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteUInt30   render_pathdatapacker.h:419
namespace f4m_14226a720 {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x14226a720
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteUInt30(unsigned int v) {
    if (v <= 63) {
        Data->PushBack(static_cast<uint8_t>(v << 2));
        return 1;
    }
    if (v <= 16383) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 1));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        return 2;
    }
    if (v <= 4194303) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 2));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        Data->PushBack(static_cast<uint8_t>(v >> 14));
        return 3;
    }
    Data->PushBack(static_cast<uint8_t>((v << 2) | 3));
    Data->PushBack(static_cast<uint8_t>(v >> 6));
    Data->PushBack(static_cast<uint8_t>(v >> 14));
    Data->PushBack(static_cast<uint8_t>(v >> 22));
    return 4;
}
}   // namespace f4m_14226a720
