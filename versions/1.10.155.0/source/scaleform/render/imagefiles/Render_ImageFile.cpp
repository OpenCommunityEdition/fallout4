#include "f4_common.h"
#include <stdarg.h>
#include <new>

// @f4 0x1422fc2a0
// Scaleform::Render::ImageFileHandlerRegistry::ImageFileHandlerRegistry   render_imagefile.cpp:94
namespace f4m_1422fc2b0 {
// Scaleform::Render::ImageFileHandlerRegistry::ImageFileHandlerRegistry(unsigned int, ...)
// src: PC_PDB_2019 0x1422fc2b0 (Scaleform/Render/ImageFiles/Render_ImageFile.cpp); body as in the Scaleform SDK.

namespace Scaleform
{
    typedef size_t UPInt;

    // src: Scaleform SDK (AllocatorGH, reduced)
    template <class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        UPInt GetCapacity() const { return Capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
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

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    // src: Scaleform SDK (ArrayData, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef T ValueType;

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: Scaleform SDK (ArrayBase, reduced)
    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        void PushBack(const ValueType& val) { Data.PushBack(val); }

        ArrayData Data;
    };

    // src: Scaleform SDK (Array<T, SID, SizePolicy>)
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
    {
    };

    namespace Render
    {
        class ImageFileHandler;
        class Image;
        class File;
        struct ImageCreateArgs;

        // src: reasoned name (the class's vtable, not bound in the symbol map)
        extern const void* const DAT_142ee9150[];

        // src: PC_PDB_2019 (Scaleform::Render::ImageFileHandlerRegistry; polymorphic, its vtable set by hand)
        class ImageFileHandlerRegistry
        {
        public:
            ImageFileHandlerRegistry(unsigned int handlerCount, ...);

            void AddHandler(ImageFileHandler* handler) { Handlers.PushBack(handler); }

            const void* const* vftable;                                // 00
            Array<ImageFileHandler*, 2, ArrayDefaultPolicy> Handlers;   // 08
        };

        // src: PC_PDB_2019 0x1422fc2b0
        ImageFileHandlerRegistry::ImageFileHandlerRegistry(unsigned int handlerCount, ...)
            : vftable(DAT_142ee9150)
        {
            va_list args;
            va_start(args, handlerCount);
            for (unsigned int i = 0; i < handlerCount; ++i)
            {
                ImageFileHandler* handler = va_arg(args, ImageFileHandler*);
                if (handler)
                    AddHandler(handler);
            }
            va_end(args);
        }
    }
}
}   // namespace f4m_1422fc2b0

// @f4 0x1422fc450
// Scaleform::Render::ImageFileHandlerRegistry::`scalar deleting destructor'
namespace f4m_1422fc460 {
extern const void* const DAT_142ee9150[];

struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

void op_delete(void* pointer);

namespace Scaleform {
namespace Render {

class ImageFileHandlerRegistry
{
public:
    void* Handlers[2];

    virtual void* scalar_deleting_destructor(unsigned int flags);
};

}
}

// src: PC_PDB_2019 0x1422fc460
void* Scaleform::Render::ImageFileHandlerRegistry::scalar_deleting_destructor(unsigned int flags)
{
    *(const void* const**)((uint8_t*)this + 0) = DAT_142ee9150;
    if (Handlers[0]) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, Handlers[0]);
    }
    if (flags & 1) {
        op_delete(this);
    }
    return this;
}
}   // namespace f4m_1422fc460

// @f4 0x1422fc4a0
// Scaleform::Render::ImageFileHandlerRegistry::AddHandler   render_imagefile.cpp:108
namespace f4m_1422fc4b0 {
// src: PC_PDB_2019 0x1422fc4b0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
public:
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const ValueType& val) {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        ::new ((void*)(this->Data + this->Size - 1)) ValueType(val);
    }
};

template <class ArrayDataType>
class ArrayBase {
public:
    typedef typename ArrayDataType::ValueType ValueType;
    ArrayDataType Data;

    UPInt GetSize() const { return Data.Size; }
    ValueType& operator[](UPInt index) { return Data.Data[index]; }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }

    void PushBack(const ValueType& val) {
        Data.PushBack(val);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > {
};

namespace Render {

class ImageFileHandler {
public:
    virtual ~ImageFileHandler() {}
    virtual UInt32 GetFormat() const = 0;
};

class ImageFileHandlerRegistry {
public:
    virtual ~ImageFileHandlerRegistry() {}
    Array<ImageFileHandler*, 2, ArrayDefaultPolicy> Handlers;

    void AddHandler(ImageFileHandler* handler);
};

void ImageFileHandlerRegistry::AddHandler(ImageFileHandler* handler)
{
    if (!handler)
        return;

    for (UInt32 i = 0; i < Handlers.GetSize(); ++i)
    {
        if (Handlers[i]->GetFormat() == handler->GetFormat())
            return;
    }

    Handlers.PushBack(handler);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422fc4b0

// @f4 0x1422fc5a0
// Scaleform::Render::ImageFileHandlerRegistry::DetectFormat   render_imagefile.cpp:144
namespace f4m_1422fc5b0 {
struct Item_1422fc5b0 {
    virtual void unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual bool unk10() = 0;
    virtual void unk18() = 0;
    virtual bool unk20(void* a, void* b, void* c) = 0;
};

struct Container_1422fc5b0 {
    uint64_t unk00;                  
    Item_1422fc5b0** items;          
    uint64_t count;                  
};

uint32_t Render_ImageFileHandlerRegistry_DetectFormat(Container_1422fc5b0* container, Item_1422fc5b0** result, void* a, void* b, void* c)
{
    Item_1422fc5b0* item;
    Item_1422fc5b0* localResult;
    Item_1422fc5b0** out = result ? result : &localResult;

    for (uint64_t index = 0; index < container->count; ++index) {
        if (container->items[index]->unk10()) {
            item = container->items[index];
            if (item->unk20(a, b, c)) {
                *out = item;
                return item->unk08();
            }
        }
    }

    *out = 0;
    return 1;
}
}   // namespace f4m_1422fc5b0

// @f4 0x1422fc660
// Scaleform::Render::ImageFileHandlerRegistry::GetReader   render_imagefile.cpp:127
namespace f4m_1422fc670 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class ImageFileReader;

enum ImageFileFormat : uint32_t
{
};

class ImageFileHandlerRegistry
{
public:
    ImageFileReader* Render_ImageFileHandlerRegistry_GetReader(ImageFileFormat format);

    uint8_t unknown000[8];
    ImageFileReader** readers;
    uint64_t count;
};

class ImageFileReader
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();
    virtual bool unknown010();
};

ImageFileReader* ImageFileHandlerRegistry::Render_ImageFileHandlerRegistry_GetReader(ImageFileFormat format)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        if (!readers[index]->unknown010())
            continue;
        if (readers[index]->unknown008() == format)
            return readers[index];
    }
    return nullptr;
}

} }
}   // namespace f4m_1422fc670

// @f4 0x1422fc6f0
// Scaleform::Render::ImageFileHandlerRegistry::GetWriter   render_imagefile.cpp:135
namespace f4m_1422fc700 {
// src: PC_PDB_2019 0x1422fc700

enum ImageFileFormat : int {
    IFF_UNKNOWN = 0
};

class ImageFileWriter;

class ImageFileHandler {
public:
    virtual ~ImageFileHandler() {}
    virtual ImageFileFormat GetFormat() const { return IFF_UNKNOWN; }
    virtual ImageFileWriter* CreateWriter() const { return 0; }
    virtual bool IsWriter() const { return false; }
};

class ImageFileWriter : public ImageFileHandler {};

struct ImageFileHandlerArray {
    ImageFileHandler** data;
    size_t count;
    size_t capacity;
};

class ImageFileHandlerRegistry {
public:
    ImageFileWriter* Render_ImageFileHandlerRegistry_GetWriter(ImageFileFormat format);
    void* vfptr;
    ImageFileHandlerArray Handlers;
};

ImageFileWriter* ImageFileHandlerRegistry::Render_ImageFileHandlerRegistry_GetWriter(ImageFileFormat format) {
    for (size_t i = 0; i < Handlers.count; ++i) {
        if (Handlers.data[i]->IsWriter() && Handlers.data[i]->GetFormat() == format)
            return static_cast<ImageFileWriter*>(Handlers.data[i]);
    }
    return 0;
}
}   // namespace f4m_1422fc700

// @f4 0x1422fc790
// Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *,Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1422fc7a0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class ImageFileHandler; }

    template<class T, int SID>
    struct AllocatorGH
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
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422fc7a0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<Render::ImageFileHandler*, AllocatorGH<Render::ImageFileHandler*, 2>, ArrayDefaultPolicy>::PushBack(Render::ImageFileHandler* const& val);
}
}   // namespace f4m_1422fc7a0

// @f4 0x1422fc810
// Scaleform::Render::ImageFileReader::Read   render_imagefile.cpp:30
namespace f4m_1422fc820 {
namespace Scaleform {

class File;

// Stand-in for Scaleform::Ptr<C>, the intrusive smart pointer (one pointer member); layout only.
template <class C>
class Ptr_1422fc820
{
public:
    C* pObject;
};

namespace Render {

class Image;
struct ImageCreateArgs;

struct ImageFileInfo_1422fc820
{
    unsigned int Format;
    void* Ptr0;
    void* Ptr1;
    void* Ptr2;
    unsigned int Flags;
};

class ImageSourceReader_1422fc820
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void Release();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual Image* ReadImage(const ImageCreateArgs& args);
};

class ImageFileHandler_1422fc820
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual ImageSourceReader_1422fc820* MakeReader(File* file, ImageFileInfo_1422fc820* info) const;
};

class ImageFileReader : public ImageFileHandler_1422fc820
{
public:
    virtual Image* Read(File* file, const ImageCreateArgs& args) const;
};

// src: PC_PDB_2019 0x1422fc820
Image* ImageFileReader::Read(File* file, const ImageCreateArgs& args) const
{
    Image* result = 0;
    ImageFileInfo_1422fc820 info;
    info.Format = 0;
    info.Ptr0 = 0;
    info.Ptr1 = 0;
    info.Ptr2 = 0;
    info.Flags = 0;
    Ptr_1422fc820<ImageSourceReader_1422fc820> reader = { MakeReader(file, &info) };
    if (reader.pObject)
    {
        result = reader.pObject->ReadImage(args);
        reader.pObject->Release();
    }
    return result;
}

} }
}   // namespace f4m_1422fc820

// @f4 0x1422fc890
// Scaleform::Render::ImageFileHandlerRegistry::ReadImage   render_imagefile.cpp:167
namespace f4m_1422fc8a0 {
namespace Scaleform {

class File;

namespace Render {

class Image;
struct ImageCreateArgs;

class ImageFileHandler
{
public:
    virtual ~ImageFileHandler() {}
    virtual int GetFormat() const { return 0; }
    virtual bool IsReader() const { return false; }
    virtual int GetUnused3() const { return 0; }
    virtual bool ReadHeader(File* file, void* header, void* extra) const { return false; }
    virtual int GetUnused5() const { return 0; }
    virtual Image* ReadImage(File* file, const ImageCreateArgs& args) const { return 0; }
};

class ImageFileHandlerRegistry
{
public:
    virtual ~ImageFileHandlerRegistry() {}
    virtual Image* ReadImage(File* file, const ImageCreateArgs& args) const;

    ImageFileHandler** Data;        // 0x08
    unsigned __int64 Size;          // 0x10
    unsigned __int64 Capacity;      // 0x18
};

// src: PC_PDB_2019 0x1422fc8a0
Image* ImageFileHandlerRegistry::ReadImage(File* file, const ImageCreateArgs& args) const
{
    for (unsigned __int64 i = 0; i < Size; ++i)
    {
        if (Data[i]->IsReader())
        {
            ImageFileHandler* handler = Data[i];
            if (handler->ReadHeader(file, 0, 0))
                return handler->ReadImage(file, args);
        }
    }
    return 0;
}

} }
}   // namespace f4m_1422fc8a0

// @f4 0x1422fc930
// Scaleform::ArrayDataBase<Scaleform::Render::ImageFileHandler *,Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422fc940 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { class ImageFileHandler; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1422fc940
	template <>
	void ArrayDataBase<Render::ImageFileHandler*, AllocatorGH<Render::ImageFileHandler*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Render::ImageFileHandler*, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::ImageFileHandler**)AllocatorGH<Render::ImageFileHandler*, 2>::Realloc(Data, sizeof(Render::ImageFileHandler*) * newCapacity);
			else
				Data = (Render::ImageFileHandler**)AllocatorGH<Render::ImageFileHandler*, 2>::Alloc(pheapAddr, sizeof(Render::ImageFileHandler*) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1422fc940

// @f4 0x1422fc9d0
// Scaleform::ArrayDataBase<Scaleform::Render::ImageFileHandler *,Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422fc9e0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

void target_1422fc9e0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422fc9e0
