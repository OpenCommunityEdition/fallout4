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

// @f4 0x142265730
// Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawingContext,322>::`scalar deleting destructor'
namespace f4m_142265740 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142265740

// @f4 0x142265770
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl,322>::`scalar deleting destructor'
namespace f4m_142265780 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142265780

// @f4 0x142266b70
// Scaleform::ArrayDataBase<unsigned char,Scaleform::AllocatorDH<unsigned char,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_142266b80 {
// Scaleform_ArrayDataBase_GetCapacity: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142266b80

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

// @f4 0x142267170
// Scaleform::ArrayDataDH<unsigned char,Scaleform::AllocatorDH<unsigned char,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_142267180 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142267180
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(const unsigned char& val);
}
}   // namespace f4m_142267180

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

// @f4 0x142267f70
// Scaleform::ArrayDataBase<unsigned char,Scaleform::AllocatorDH<unsigned char,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142267f80 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x142267f80
template <>
void ArrayDataBase<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<unsigned char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142267f80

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

// @f4 0x142268780
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteHLine   render_pathdatapacker.h:478
namespace f4m_142268790 {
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

// src: PC_PDB_2019 0x142268790
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteHLine(int x) {
    if (x >= -2048 && x <= 2047) {
        Data->PushBack(static_cast<uint8_t>(x << 4));
        Data->PushBack(static_cast<uint8_t>(x >> 4));
        return 2;
    }
    Data->PushBack(static_cast<uint8_t>((x << 4) | 1));
    Data->PushBack(static_cast<uint8_t>(x >> 4));
    Data->PushBack(static_cast<uint8_t>(x >> 12));
    Data->PushBack(static_cast<uint8_t>(x >> 20));
    return 3;
}
}   // namespace f4m_142268790

// @f4 0x1422689d0
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteLine   render_pathdatapacker.h:512
namespace f4m_1422689e0 {
// src: PC_PDB_2019 0x1422689e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseDH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const T& source) { ::new (place) T(source); }

        // destroys count elements, the last one first
        static void DestructArray(T* first, unsigned __int64 count)
        {
            T* last = first + (count - 1);
            for (unsigned __int64 done = 0; done < count; ++done)
            {
                last->~T();
                --last;
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorDH : AllocatorBaseDH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }

        const MemoryHeap* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteLine)
        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteLine(int x, int y);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };


        // Appends one straight edge: a 4-bit edge code, then the two coordinates as signed values of the smallest
        // width that holds both (6, 10, 14 or 30 bits each), packed from the low bits up. Returns the number of
        // bytes written.
        unsigned int PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::WriteLine(int x, int y)
        {
            // src: PDB 1.10.155 (enumerators): masks of 2 and 6 bits
            enum
            {
                m2 = 3,
                m6 = 0x3F
            };

            // 6 bits each: edge code 4, two bytes
            if (x >= -32 && x <= 31 && y >= -32 && y <= 31)
            {
                Data->PushBack((unsigned char)((x << 4) | 4));
                Data->PushBack((unsigned char)(((x >> 4) & m2) | (y << 2)));
                return 2;
            }
            // 10 bits each: edge code 5, three bytes
            if (x >= -512 && x <= 511 && y >= -512 && y <= 511)
            {
                Data->PushBack((unsigned char)((x << 4) | 5));
                Data->PushBack((unsigned char)(((x >> 4) & m6) | (y << 6)));
                Data->PushBack((unsigned char)(y >> 2));
                return 3;
            }
            // 14 bits each: edge code 6, four bytes
            if (x >= -8192 && x <= 8191 && y >= -8192 && y <= 8191)
            {
                Data->PushBack((unsigned char)((x << 4) | 6));
                Data->PushBack((unsigned char)(x >> 4));
                Data->PushBack((unsigned char)(((x >> 12) & m2) | (y << 2)));
                Data->PushBack((unsigned char)(y >> 6));
                return 4;
            }

            // 30 bits each: edge code 7, eight bytes
            Data->PushBack((unsigned char)((x << 4) | 7));
            Data->PushBack((unsigned char)(x >> 4));
            Data->PushBack((unsigned char)(x >> 12));
            Data->PushBack((unsigned char)(x >> 20));
            Data->PushBack((unsigned char)(((x >> 28) & m2) | (y << 2)));
            Data->PushBack((unsigned char)(y >> 6));
            Data->PushBack((unsigned char)(y >> 14));
            Data->PushBack((unsigned char)(y >> 22));
            return 8;
        }
    }
}
}   // namespace f4m_1422689e0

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

// @f4 0x14226aab0
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteVLine   render_pathdatapacker.h:495
namespace f4m_14226aac0 {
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

// src: PC_PDB_2019 0x14226aac0
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteVLine(int y) {
    if (y >= -2048 && y <= 2047) {
        Data->PushBack(static_cast<uint8_t>((y << 4) | 2));
        Data->PushBack(static_cast<uint8_t>(y >> 4));
        return 2;
    }
    Data->PushBack(static_cast<uint8_t>((y << 4) | 3));
    Data->PushBack(static_cast<uint8_t>(y >> 4));
    Data->PushBack(static_cast<uint8_t>(y >> 12));
    Data->PushBack(static_cast<uint8_t>(y >> 20));
    return 3;
}
}   // namespace f4m_14226aac0
