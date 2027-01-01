#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x1422ed760
// Scaleform::Ptr<Scaleform::GFx::ASIMEManager>::Ptr<Scaleform::GFx::ASIMEManager><Scaleform::GFx::ASIMEManager>   sf_refcount.h:409
namespace f4m_1422ed770 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422ed770

// @f4 0x1422ed7a0
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::AS3::DoAbc>   gfx_loadprocess.h:296
namespace f4m_1422ed7b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142ee8a80[];
void* GFx_DataAllocator_OverflowAlloc(void*, int, void*);

void* GFx_LoadProcess_AllocTag(Object* apArg1)
{
    Object4* value6;
    if ((unsigned __int64)((unsigned __int64)apArg1->m38->m18) >= 0x10)
    {
        Object2* value = apArg1->m38;
        void* value2 = apArg1->m38->m18;
        void* value3 = apArg1->m38->m10;
        apArg1->m38->m10 = (Object3*)&apArg1->m38->m10->m10;
        value->m18 = ((uint8_t*)value2 - 0x10);
        value6 = (Object4*)value3;
    }
    else
    {
        void* result = GFx_DataAllocator_OverflowAlloc(&apArg1->m38->m10, 0x10, apArg1->m38);
        value6 = (Object4*)result;
    }
    if (value6 != 0)
    {
        value6->m0 = DAT_142ee8a80;
        (&value6->m8)[0] = 0;
        return value6;
    }
    return 0;
}
}   // namespace f4m_1422ed7b0

// @f4 0x1422ed9e0
// Scaleform::GFx::AS3::AvmMovieClip::AvmMovieClip   as3_avmsprite.h:271
namespace f4m_1422ed9f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    void* m50; // +0x50
};

extern unsigned char DAT_142eb15d0[];
extern unsigned char DAT_142eb16c0[];
extern unsigned char DAT_142eb1770[];
extern unsigned char DAT_142eb1830[];
void AS3_AvmSprite_ctor(void*);

void* AS3_AvmMovieClip_ctor(Object* apArg1)
{
    AS3_AvmSprite_ctor(apArg1);
    apArg1->m0 = DAT_142eb15d0;
    apArg1->m38 = DAT_142eb16c0;
    apArg1->m48 = DAT_142eb1770;
    apArg1->m50 = DAT_142eb1830;
    return apArg1;
}
}   // namespace f4m_1422ed9f0

// @f4 0x1422edb90
// Scaleform::GFx::AS3::AbcDataBuffer::~AbcDataBuffer
namespace f4m_1422edba0 {
struct RefCountedBlock_1422edba0
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Owner_1422edba0
{
    uint8_t unk00[0x10];
    RefCountedBlock_1422edba0* block10;
    uint8_t unk18[0x08];
    RefCountedBlock_1422edba0* block20;
};

struct Allocator_1422edba0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern void* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);

void AS3_AbcDataBuffer_dtor(Owner_1422edba0* owner)
{
    RefCountedBlock_1422edba0* block20 = (RefCountedBlock_1422edba0*)((uintptr_t)owner->block20 & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block20->refCount) == 0)
        (*reinterpret_cast<Allocator_1422edba0**>(&Scaleform_Memory_pGlobalHeap))->unk60(block20);

    RefCountedBlock_1422edba0* block10 = (RefCountedBlock_1422edba0*)((uintptr_t)owner->block10 & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block10->refCount) == 0)
        (*reinterpret_cast<Allocator_1422edba0**>(&Scaleform_Memory_pGlobalHeap))->unk60(block10);

    Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace f4m_1422edba0

// @f4 0x1422edbf0
// Scaleform::GFx::AS3::DoAbc::~DoAbc
namespace f4m_1422edc00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142eba370[];
void Scaleform_RefCountImpl_Release(void*);

void* AS3_DoAbc_dtor(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8);
    }
    apArg1->m0 = DAT_142eba370;
    return DAT_142eba370;
}
}   // namespace f4m_1422edc00

// @f4 0x1422edc50
// Scaleform::GFx::AS3::MemoryContextImpl::~MemoryContextImpl   as3_movieroot.h:287
namespace f4m_1422edc60 {
extern uint8_t DAT_142ee8a78;
extern void* DAT_142ee8920;
extern uint8_t DAT_142ee89c0;

void Scaleform_RefCountNTSImpl_Release(void* object);
void* Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountImplCore_dtor(void* object);

struct Interface_1422edc60
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28(int arg) = 0;
};

struct State_1422edc60
{
    void* unk00;                        
    void* unk08;                        
    Interface_1422edc60* unk10;         
    void* unk18;                        
    void* unk20;                        
    void* unk28;                        
    void* unk30;                        
};

void AS3_MemoryContextImpl_dtor(State_1422edc60* state)
{
    state->unk00 = &DAT_142ee8a78;
    state->unk10->unk28(0);

    void** slot = &state->unk30;
    *slot = &DAT_142ee8920;

    if (state->unk28)
        Scaleform_RefCountNTSImpl_Release(state->unk28);
    if (state->unk20)
        Scaleform_RefCountImpl_Release(state->unk20);
    if (state->unk18)
        Scaleform_RefCountImpl_Release(state->unk18);

    state->unk00 = &DAT_142ee89c0;
    return Scaleform_RefCountImplCore_dtor(state);
}
}   // namespace f4m_1422edc60

// @f4 0x1422eddd0
// Scaleform::Ptr<Scaleform::GFx::AS3::ASRefCountCollector>::operator=   sf_refcount.h:462
namespace f4m_1422edde0 {
// src: PC_PDB_2019 0x1422edde0
namespace Scaleform
{
	class Unnamed_1422edde0;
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

	template class Ptr<Unnamed_1422edde0>;
}
}   // namespace f4m_1422edde0

// @f4 0x1422ede10
// Scaleform::Ptr<Scaleform::GFx::ASStringManager>::operator=   sf_refcount.h:462
namespace f4m_1422ede20 {
// src: PC_PDB_2019 0x1422ede20
namespace Scaleform
{
	class Unnamed_1422ede20;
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

	template class Ptr<Unnamed_1422ede20>;
}
}   // namespace f4m_1422ede20

// @f4 0x1422ede50
// Scaleform::Ptr<Scaleform::GFx::AS3::AbcDataBuffer>::operator=   sf_refcount.h:447
namespace f4m_1422ede60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422ede60

// @f4 0x1422edec0
// Scaleform::RefCountBase<Scaleform::GFx::AS3::AbcDataBuffer,263>::`scalar deleting destructor'
namespace f4m_1422eded0 {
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
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eded0

// @f4 0x1422edf00
// Scaleform::RefCountBase<Scaleform::GFx::MemoryContext,2>::`scalar deleting destructor'
namespace f4m_1422edf10 {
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
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422edf10

// @f4 0x1422edf40
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,263>::`scalar deleting destructor'
namespace f4m_1422edf50 {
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
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422edf50

// @f4 0x1422edf80
// Scaleform::GFx::AS3Support::`scalar deleting destructor'
namespace f4m_1422edf90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_AS3Support_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422edf90

// @f4 0x1422edfd0
// Scaleform::GFx::ASSupport::`scalar deleting destructor'
namespace f4m_1422edfe0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_ASSupport_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422edfe0

// @f4 0x1422ee020
// Scaleform::GFx::AS3::AbcDataBuffer::`scalar deleting destructor'
namespace f4m_1422ee030 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unk08();
        virtual void unk10();
        virtual void unk18();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual void unk40();
        virtual void unk48();
        virtual void unk50();
        virtual void unk58();
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
        typedef volatile T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };
}

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;  // 08
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        static void checkInvalidDelete(RefCountImpl*) {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        void operator delete(void* p)
        {
            Base::checkInvalidDelete((Base*)p);
            Memory::Free(p);
        }
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
    {
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class AbcDataBuffer : public RefCountBase<AbcDataBuffer, 263>
            {
            public:
                void* AS3_AbcDataBuffer_scalar_deleting_destructor(unsigned int flags);

                String Name;            // 10
                unsigned int DataSize;  // 18
                unsigned char Flags;    // 1C
                StringLH FileName;      // 20
                unsigned char Data[1];  // 28
            };

            // Q14: the compiler-generated scalar deleting destructor, written by hand.
            // src: PC_PDB_2019 0x1422ee030
            void* AbcDataBuffer::AS3_AbcDataBuffer_scalar_deleting_destructor(unsigned int flags)
            {
                FileName.~StringLH();
                Name.~String();
                this->RefCountImplCore::~RefCountImplCore();
                if (flags & 1)
                    operator delete(this);
                return this;
            }
        }
    }
}
}   // namespace f4m_1422ee030

// @f4 0x1422ee0a0
// Scaleform::GFx::AS3::DoAbc::`scalar deleting destructor'
namespace f4m_1422ee0b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// ExecuteTag's vtable
extern unsigned char DAT_142eba370[];
void* op_delete(void*);
void* Scaleform_RefCountImpl_Release(void*, int);

struct DoAbc
{
    void* vtable;
    void* pAbc; // Ptr<AbcDataBuffer>
};

// src: PC_PDB_2019 0x1422ee0b0 (Scaleform::GFx::AS3::DoAbc scalar deleting destructor)
void* DoAbc_ScalarDeletingDestructor(DoAbc* self, int flags)
{
    if (self->pAbc != 0)
    {
        Scaleform_RefCountImpl_Release(self->pAbc, flags);
    }
    self->vtable = DAT_142eba370;
    if ((flags & 1) != 0)
    {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1422ee0b0

// @f4 0x1422ee0f0
// Scaleform::GFx::AS3::MemoryContextImpl::HeapLimit::`scalar deleting destructor'
namespace f4m_1422ee100 {
void op_delete(void *object);

extern void *DAT_142ee8920;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *MemoryContextImpl_HeapLimit_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ee8920;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1422ee100

// @f4 0x1422ee120
// Scaleform::MemoryHeap::LimitHandler::`scalar deleting destructor'
namespace f4m_1422ee130 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee8920[];
void op_delete(Object*, unsigned char);

void* MemoryHeap_LimitHandler_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ee8920;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422ee130

// @f4 0x1422ee150
// Scaleform::GFx::MemoryContext::`scalar deleting destructor'
namespace f4m_1422ee160 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee89c0[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_MemoryContext_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee89c0;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422ee160

// @f4 0x1422ee1a0
// Scaleform::GFx::AS3::MemoryContextImpl::`scalar deleting destructor'
namespace f4m_1422ee1b0 {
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
void AS3_MemoryContextImpl_dtor(void*, int);

void* AS3_MemoryContextImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_MemoryContextImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422ee1b0

// @f4 0x1422ee1e0
// Scaleform::GFx::AS3Support::AllocPlaceObject2Tag   gfx_as3support.cpp:374
namespace f4m_1422ee1f0 {
extern const void* const DAT_142eba410[];

namespace Scaleform {
namespace GFx {

class DataAllocator
{
public:
    uint8_t* pCurrent;
    unsigned __int64 BytesLeft;
};

struct MovieDataDef_LoadTaskData
{
    uint8_t pad0[0x10];
    DataAllocator TagMemAllocator;
};

class LoadProcess
{
public:
    uint8_t pad0[0x38];
    MovieDataDef_LoadTaskData* pLoadData;
};

class GFxPlaceObjectBase
{
public:
    const void* vtable;
};

class PlaceObject2Tag : public GFxPlaceObjectBase
{
public:
    uint8_t pData[1];
};

class ASSupport
{
public:
    uint8_t pad0[24];
};

class AS3Support : public ASSupport
{
public:
    virtual PlaceObject2Tag* AllocPlaceObject2Tag(LoadProcess* p, unsigned __int64 dataSz, unsigned char flags);
};

void* GFx_DataAllocator_OverflowAlloc(DataAllocator* allocator, unsigned __int64 bytes);

// src: PC_PDB_2019 0x1422ee1f0
PlaceObject2Tag* AS3Support::AllocPlaceObject2Tag(LoadProcess* p, unsigned __int64 dataSz, unsigned char)
{
    DataAllocator* allocator = &p->pLoadData->TagMemAllocator;
    unsigned __int64 allocSize = (dataSz + 0x16) & ~(unsigned __int64)7;
    unsigned __int64 bytesLeft = allocator->BytesLeft;
    void* memory;

    if (allocSize <= bytesLeft)
    {
        uint8_t* current = allocator->pCurrent;
        unsigned __int64 remaining = bytesLeft - allocSize;
        allocator->pCurrent = current + allocSize;
        allocator->BytesLeft = remaining;
        memory = current;
    }
    else
    {
        memory = GFx_DataAllocator_OverflowAlloc(allocator, allocSize);
    }

    if (memory != 0)
    {
        PlaceObject2Tag* tag = static_cast<PlaceObject2Tag*>(memory);
        tag->vtable = DAT_142eba410;
        return tag;
    }
    return 0;
}

}
}
}   // namespace f4m_1422ee1f0

// @f4 0x1422ee240
// Scaleform::GFx::AS3Support::AllocPlaceObject3Tag   gfx_as3support.cpp:379
namespace f4m_1422ee250 {
// src: PC_PDB_2019 0x1422ee250
// Allocates a PlaceObject3Tag (with dataSz trailing bytes) from the load data's tag allocator and constructs it.
extern void* DAT_142eba4d0; // PlaceObject3Tag vtable

namespace Scaleform { namespace GFx {

class DataAllocator
{
public:
    void* Alloc(unsigned __int64 bytes)
    {
        bytes = (bytes + 7) & ~(unsigned __int64)7;
        if (bytes <= BytesLeft)
        {
            void* p = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return p;
        }
        return OverflowAlloc(bytes);
    }
private:
    void* OverflowAlloc(unsigned __int64 bytes);
    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
};

class MovieDataDef { public: class LoadTaskData { public: char pad[0x10]; DataAllocator TagMemAllocator; }; };

class LoadProcess
{
public:
    char pad[0x38];
    MovieDataDef::LoadTaskData* pLoadData;
};

class PlaceObject3Tag
{
public:
    PlaceObject3Tag() { vtbl = &DAT_142eba4d0; }
    void** vtbl;
    unsigned char pData[1];
};

class AS3Support
{
public:
    virtual PlaceObject3Tag* AllocPlaceObject3Tag(LoadProcess* p, unsigned __int64 dataSz);
};

PlaceObject3Tag* AS3Support::AllocPlaceObject3Tag(LoadProcess* p, unsigned __int64 dataSz)
{
    void* mem = p->pLoadData->TagMemAllocator.Alloc(sizeof(PlaceObject3Tag) - 1 + dataSz);
    return new (mem) PlaceObject3Tag;
}

} }
}   // namespace f4m_1422ee250

// @f4 0x1422ee2a0
// Scaleform::GFx::AS3Support::AllocRemoveObject2Tag   gfx_as3support.cpp:389
namespace f4m_1422ee2b0 {
extern void* DAT_142eba530;

struct Object_1422ee2b0
{
    uint8_t unk00[0x10];
    uint8_t* cursor;   
    uint64_t remaining; 
};

struct Source_1422ee2b0
{
    uint8_t unk00[0x38];
    Object_1422ee2b0* buffer; 
};

void* GFx_DataAllocator_OverflowAlloc(uint8_t* buffer, uint32_t size);

void* GFx_AS3Support_AllocRemoveObject2Tag(void* unused, Source_1422ee2b0* source)
{
    Object_1422ee2b0* buffer = source->buffer;
    uint8_t* result;

    if (buffer->remaining >= 0x10)
    {
        result = buffer->cursor;
        buffer->cursor = result + 0x10;
        buffer->remaining -= 0x10;
    }
    else
    {
        result = (uint8_t*)GFx_DataAllocator_OverflowAlloc((uint8_t*)buffer + 0x10, 0x10);
    }

    if (result != 0)
    {
        *(void**)result = &DAT_142eba530;
        return result;
    }
    return 0;
}
}   // namespace f4m_1422ee2b0

// @f4 0x1422ee300
// Scaleform::GFx::AS3Support::AllocRemoveObjectTag   gfx_as3support.cpp:384
namespace f4m_1422ee310 {
extern uint8_t DAT_142eba580;
void* GFx_DataAllocator_OverflowAlloc(uint8_t*,uint32_t);

struct Object_1422ee310
{
    uint8_t unk00[0x10];   
    uint8_t* cursor;       
    uint64_t remaining;    
};

struct Context_1422ee310
{
    uint8_t unk00[0x38];   
    Object_1422ee310* allocator; 
};

void* GFx_AS3Support_AllocRemoveObjectTag(void* unused, Context_1422ee310* context)
{
    Object_1422ee310* allocator = context->allocator;
    void* result;

    if (allocator->remaining >= 0x18)
    {
        result = allocator->cursor;
        allocator->cursor += 0x18;
        allocator->remaining -= 0x18;
    }
    else
    {
        result = GFx_DataAllocator_OverflowAlloc((uint8_t*)&allocator->cursor, 0x18);
    }

    if (result != 0)
    {
        *(void**)result = &DAT_142eba580;
        return result;
    }
    return 0;
}
}   // namespace f4m_1422ee310

// @f4 0x1422ee360
// Scaleform::GFx::AS3Support::CreateASIMEManager   gfx_as3support.cpp:216
namespace f4m_1422ee370 {
struct Object;
struct Object2;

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
    virtual void* vf10(int, int);
};

struct Object2
{
    void* m0; // +0x0
};

extern Object* Scaleform_Memory_pGlobalHeap;
void* AS3_IMEManager_ctor(void*);

void* GFx_AS3Support_CreateASIMEManager(void* apArg1, Object2* apArg2)
{
    void* result = Scaleform_Memory_pGlobalHeap->vf10(0xe0, 0);
    if (result != 0)
    {
        void* result2 = AS3_IMEManager_ctor(result);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1422ee370

// @f4 0x1422ee900
// Scaleform::GFx::AS3Support::CreateMovie   gfx_as3support.cpp:206
namespace f4m_1422ee910 {
struct Component1422ee910_1422ee910
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50(uint32_t type, uint32_t flags);
};

struct Holder1422ee910_1422ee910
{
    uint64_t unk00;
    uint64_t unk08;
    Component1422ee910_1422ee910* component;
};

void* GFx_MovieImpl_ctor(void* component, Component1422ee910_1422ee910* owner);
void* AS3_MovieRoot_ctor(void* object, Holder1422ee910_1422ee910* holder, void* arg, void* self);
void* Scaleform_RefCountImpl_Release(void*);

void* GFx_AS3Support_CreateMovie(void* self, Holder1422ee910_1422ee910* holder)
{
    Component1422ee910_1422ee910* component = holder->component;

    void* first = component->unk50(0x3140, 0);
    void* intermediate;
    if (first)
        intermediate = GFx_MovieImpl_ctor(first, component);
    else
        intermediate = 0;

    Component1422ee910_1422ee910* second = (Component1422ee910_1422ee910*)component->unk50(0x4a8, 0);
    if (second)
    {
        void* result = AS3_MovieRoot_ctor(second, holder, intermediate, self);
        if (result)
            Scaleform_RefCountImpl_Release(result);
    }

    return intermediate;
}
}   // namespace f4m_1422ee910

// @f4 0x1422eebd0
// Scaleform::GFx::AS3Support::DoActionLoader   gfx_as3support.h:86
namespace f4m_1422eebe0 {
// Empty stub: returns immediately without touching any state.
void GFx_AS3Support_DoActionLoader() {
}
}   // namespace f4m_1422eebe0

// @f4 0x1422eebe0
// Scaleform::GFx::AS3Support::DoActions   gfx_as3support.cpp:368
namespace f4m_1422eebf0 {
// Empty stub: returns immediately without touching any state.
void GFx_AS3Support_DoActions() {
}
}   // namespace f4m_1422eebf0

// @f4 0x1422eebf0
// Scaleform::GFx::AS3Support::DoInitActionLoader   gfx_as3support.h:87
namespace f4m_1422eec00 {
// Empty stub: returns immediately without touching any state.
void GFx_AS3Support_DoInitActionLoader() {
}
}   // namespace f4m_1422eec00

// @f4 0x1422eece0
// Scaleform::GFx::AS3::DoAbc::ExecuteWithPriority   gfx_as3support.cpp:71
namespace f4m_1422eecf0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void AS3_DoAbc_ExecuteWithPriority(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_1422eecf0

// @f4 0x1422eecf0
// Scaleform::GFx::LoadProcess::GetASInitActionTagsNum   gfx_loadprocess.h:486
namespace f4m_1422eed00 {
struct SettingHolder {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408;
    uint32_t value;   // +0x410
};

uint32_t GFx_LoadProcess_GetASInitActionTagsNum(SettingHolder* holder)
{
    return holder->value;
}
}   // namespace f4m_1422eed00

// @f4 0x1422eed00
// Scaleform::GFx::AS3Support::GetAVMVersion   gfx_as3support.h:79
namespace f4m_1422eed10 {
char GFx_AS3Support_GetAVMVersion()
{
    return 2;
}
}   // namespace f4m_1422eed10

// @f4 0x1422eed10
// Scaleform::GFx::LoadProcess::IncASInitActionTagsNum   gfx_loadprocess.h:487
namespace f4m_1422eed20 {
// src: PC_PDB_2019 0x1422eed20

namespace Scaleform
{
    namespace GFx
    {
        // The load process; only the init-action tag counter is touched here.
        class LoadProcess
        {
        public:
            void IncASInitActionTagsNum();

        private:
            uint8_t m_reserved[0x410];
            unsigned int ASInitActionTagsNum;
        };

        // src: PC_PDB_2019 0x1422eed20
        void LoadProcess::IncASInitActionTagsNum()
        {
            ++ASInitActionTagsNum;
        }
    }
}
}   // namespace f4m_1422eed20

// @f4 0x1422eed20
// Scaleform::GFx::AS3::DoAbc::IsActionTag   gfx_as3support.cpp:79
namespace f4m_1422eed30 {
// Constant affirmative answer for the interior-cell world location query.
bool AS3_DoAbc_IsActionTag()
{
    return true;
}
}   // namespace f4m_1422eed30

// @f4 0x1422eed30
// Scaleform::GFx::AS3Support::ReadButton2ActionConditions   gfx_as3support.h:92
namespace f4m_1422eed40 {
// Empty stub: returns immediately without touching any state.
void GFx_AS3Support_ReadButton2ActionConditions() {
}
}   // namespace f4m_1422eed40

// @f4 0x1422eed40
// Scaleform::GFx::AS3Support::ReadButtonActions   gfx_as3support.h:90
namespace f4m_1422eed50 {
// Empty stub: returns immediately without touching any state.
void GFx_AS3Support_ReadButtonActions() {
}
}   // namespace f4m_1422eed50

// @f4 0x1422eef40
// Scaleform::GFx::AS3::DoAbc::Trace   gfx_as3support.cpp:84
namespace f4m_1422eef50 {
// Empty stub: returns immediately without touching any state.
void AS3_DoAbc_Trace() {
}
}   // namespace f4m_1422eef50

// @f4 0x142b24410
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b24420 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24420
