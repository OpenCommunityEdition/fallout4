#include "f4_common.h"


// @f4 0x1421480a0
// Scaleform::Render::MatrixState::~MatrixState
namespace f4m_1421480b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x288];
    void* m288; // +0x288
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Render_MatrixState_dtor(Object* apArg1)
{
    if (apArg1->m288 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m288);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1421480b0

// @f4 0x142148100
// Scaleform::Render::RenderBuffer::~RenderBuffer   render_buffer.h:76
namespace f4m_142148110 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142ebb990[];
void Scaleform_RefCountImplCore_dtor(void*);

void Render_RenderBuffer_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb990;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142148110

// @f4 0x142148140
// Scaleform::Render::D3D1x::RenderSync::~RenderSync
namespace f4m_142148150 {
struct Interface_142147d80;

class RefCounted_142148150
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

extern void* DAT_142ebba58;
void Scaleform_RefCountImpl_Release(Interface_142147d80*);
void Render_RenderSync_dtor(void* object);

void D3D1x_RenderSync_dtor(unsigned char* self)
{
    RefCounted_142148150* a = *(RefCounted_142148150**)(self + 0xe8);
    if (a)
        a->unk10();

    RefCounted_142148150* b = *(RefCounted_142148150**)(self + 0xe0);
    if (b)
        b->unk10();

    void** vtableSlot = (void**)(self + 0xc0);
    *vtableSlot = &DAT_142ebba58;

    RefCounted_142148150* c = *(RefCounted_142148150**)(self + 0xb8);
    if (c)
        c->unk10();

    RefCounted_142148150* d = *(RefCounted_142148150**)(self + 0xb0);
    if (d)
        d->unk10();

    void* e = *(void**)(self + 0xa8);
    if (e)
        Scaleform_RefCountImpl_Release((Interface_142147d80*)e);

    Render_RenderSync_dtor(self);
}
}   // namespace f4m_142148150

// @f4 0x1421481c0
// Scaleform::Render::RenderTarget::~RenderTarget
namespace f4m_1421481d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142ebb990[];
void Scaleform_RefCountImplCore_dtor(void*);

void Render_RenderTarget_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb990;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1421481d0

// @f4 0x142148250
// Scaleform::Render::D3D1x::ShaderManager::~ShaderManager
namespace f4m_142148260 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual __int64 Unk_02();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
};

void Render_StaticShaderManager_dtor(__int64);
void D3D1x_FragShader_Shutdown(__int64);
__int64 D3D1x_VertexShader_Shutdown(__int64);

void D3D1x_ShaderManager_dtor(__int64 obj)
{
    __int64 ptr3;
    __int64 ptr5;
    __int64 ptr = *(__int64*)((char*)obj + 0x37160);
    if (ptr != 0) {
        ((VObject*)ptr)->Unk_02();
    }
    unsigned int count = 506;
    __int64 ptr2 = obj + 225640;
    do {
        ptr2 += -120;
        D3D1x_VertexShader_Shutdown(ptr2 + -8);
        ptr3 = *(__int64*)ptr2;
        if (ptr3 != 0) {
            ((VObject2*)ptr3)->Unk_02();
        }
        --count;
    } while ((int)count >= 0);
    unsigned int count2 = 1286;
    __int64 ptr4 = obj + 164800;
    do {
        ptr4 += -128;
        D3D1x_FragShader_Shutdown(ptr4 + -8);
        ptr5 = *(__int64*)ptr4;
        if (ptr5 != 0) {
            ((VObject3*)ptr5)->Unk_02();
        }
        --count2;
    } while ((int)count2 >= 0);
    Render_StaticShaderManager_dtor(obj);
}
}   // namespace f4m_142148260

// @f4 0x142148310
// Scaleform::Render::D3D1x::VertexShader::~VertexShader   d3d1x_shader.h:42
namespace f4m_142148320 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void D3D1x_VertexShader_Shutdown();

struct ID3D11PixelShader
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct FragShaderDesc;

struct FragShader
{
    const FragShaderDesc* pDesc;
    ID3D11PixelShader* pProg;
};

void D3D1x_VertexShader_dtor(FragShader* const object)
{
    D3D1x_VertexShader_Shutdown();
    ID3D11PixelShader* shader = object->pProg;
    if (shader != NULL)
        shader->unknown010();
}
}   // namespace f4m_142148320

// @f4 0x142148360
// Scaleform::Ptr<ID3D11DepthStencilView>::operator=   sf_refcount.h:455
namespace f4m_142148370 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142148370

// @f4 0x1421483a0
// Scaleform::Ptr<ID3D11Device>::operator=   sf_refcount.h:455
namespace f4m_1421483b0 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_2(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1421483b0

// @f4 0x1421483e0
// Scaleform::Ptr<ID3D11DeviceContext>::operator=   sf_refcount.h:455
namespace f4m_1421483f0 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_3(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1421483f0

// @f4 0x142148420
// Scaleform::Ptr<ID3D11Query>::operator=   sf_refcount.h:455
namespace f4m_142148430 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_4(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142148430

// @f4 0x142148460
// Scaleform::Ptr<ID3D11RenderTargetView>::operator=   sf_refcount.h:455
namespace f4m_142148470 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_5(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142148470

// @f4 0x1421484a0
// Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer>::operator=   sf_refcount.h:462
namespace f4m_1421484b0 {
struct RefTarget_1421484b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder_1421484b0 {
    RefTarget_1421484b0* target;
};

RefHolder_1421484b0* Scaleform_Ptr_op_assign_6(RefHolder_1421484b0* holder, RefTarget_1421484b0* value)
{
    RefTarget_1421484b0* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}
}   // namespace f4m_1421484b0

// @f4 0x1421484e0
// Scaleform::Ptr<Scaleform::Render::Fence>::operator=   sf_refcount.h:455
namespace f4m_1421484f0 {
struct RefCounted_1421484f0
{
    uint64_t unk00;
    uint16_t refCount;   
};

struct Holder_1421484f0
{
    RefCounted_1421484f0* ptr;   
};

void Render_Fence_Release(RefCounted_1421484f0* ptr);

Holder_1421484f0* Scaleform_Ptr_op_assign_7(Holder_1421484f0* holder, RefCounted_1421484f0* value)
{
    if (value != 0)
        ++value->refCount;

    RefCounted_1421484f0* current = holder->ptr;
    if (current != 0)
        Render_Fence_Release(current);

    holder->ptr = value;
    return holder;
}
}   // namespace f4m_1421484f0

// @f4 0x142148530
// Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::operator=   sf_refcount.h:462
namespace f4m_142148540 {
// src: PC_PDB_2019 0x142148540
namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class FenceWrapper;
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

	template class Ptr<Render::D3D1x::FenceWrapper>;
}
}   // namespace f4m_142148540

// @f4 0x142148570
// Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::operator=   sf_refcount.h:455
namespace f4m_142148580 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_8(Object* apArg1, void* apArg2)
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
}   // namespace f4m_142148580

// @f4 0x1421485b0
// Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::operator=   sf_refcount.h:462
namespace f4m_1421485c0 {
// src: PC_PDB_2019 0x1421485c0
namespace Scaleform
{
	namespace Render
	{
		class RenderBufferManager;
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

	template class Ptr<Render::RenderBufferManager>;
}
}   // namespace f4m_1421485c0

// @f4 0x1421485f0
// Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::operator=   sf_refcount.h:447
namespace f4m_142148600 {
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

void* Scaleform_Ptr_op_assign_9(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_142148600

// @f4 0x142148630
// Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator=   sf_refcount.h:462
namespace f4m_142148640 {
struct RefTarget_142148640 {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder_142148640 {
    RefTarget_142148640* target;
};

RefHolder_142148640* Scaleform_Ptr_op_assign_10(RefHolder_142148640* holder, RefTarget_142148640* value)
{
    RefTarget_142148640* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}
}   // namespace f4m_142148640

// @f4 0x142148670
// Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator=   sf_refcount.h:447
namespace f4m_142148680 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*);
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void* Scaleform_Ptr_op_assign_11(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2();
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142148680

// @f4 0x1421486b0
// Scaleform::Ptr<Scaleform::Render::RenderTarget>::operator=   sf_refcount.h:455
namespace f4m_1421486c0 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_12(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1421486c0

// @f4 0x1421486f0
// Scaleform::Ptr<Scaleform::Render::StereoImplBase>::operator=   sf_refcount.h:447
namespace f4m_142148700 {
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

void* Scaleform_Ptr_op_assign_13(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_142148700

// @f4 0x142148730
// Scaleform::Ptr<Scaleform::Render::StereoImplBase>::operator=   sf_refcount.h:455
namespace f4m_142148740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_14(Object* apArg1, void* apArg2)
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
}   // namespace f4m_142148740

// @f4 0x142148770
// Scaleform::Ptr<Scaleform::Render::SystemVertexFormat>::operator=   sf_refcount.h:455
namespace f4m_142148780 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_15(Object* apArg1, void* apArg2)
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
}   // namespace f4m_142148780

// @f4 0x1421487b0
// Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::operator=   sf_refcount.h:462
namespace f4m_1421487c0 {
// src: PC_PDB_2019 0x1421487c0
namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class TextureManager;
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

	template class Ptr<Render::D3D1x::TextureManager>;
}
}   // namespace f4m_1421487c0

// @f4 0x1421487f0
// Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::operator=   sf_refcount.h:455
namespace f4m_142148800 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_16(Object* apArg1, void* apArg2)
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
}   // namespace f4m_142148800

// @f4 0x142148850
// Scaleform::RefCountBase<Scaleform::Render::MatrixState,65>::operator=
namespace f4m_142148860 {
// src: PC_PDB_2019 0x142148860
struct Pair { volatile unsigned __int64 a, b; };
Pair* Scaleform_RefCountBase_op_assign(Pair* self, const Pair* other) {
    Pair tmp;
    tmp.a = self->a; tmp.b = self->b;
    tmp.a = self->a; tmp.b = self->b;
    return self;
}
}   // namespace f4m_142148860

// @f4 0x142148880
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,65>::operator=
namespace f4m_142148890 {
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,65>::operator=
// The ref-count base is not copied: RefCountImplCore declares an empty
// operator=, so the compiler-generated assignment of the derived class keeps
// the base's volatile RefCount and returns the destination.
// src: PC_PDB_2019 0x142148890

namespace Scaleform
{
    // RefCountImplCore holds the RefCount value shared by all ref-count
    // implementations. Its virtual destructor gives every ref-counted object
    // the vtable pointer that leads the copied block.
    class RefCountImplCore
    {
    protected:
        volatile int RefCount;

    public:
        // Reference counted objects start out with RefCount value of 1.
        RefCountImplCore() : RefCount(1) {}
        RefCountImplCore(RefCountImplCore const&) : RefCount(1) {}
        virtual ~RefCountImplCore();

        int GetRefCount() const { return RefCount; }

        // Direct delete calls on reference counted objects are not allowed
        // unless they come in internally from Release.
        static void checkInvalidDelete(RefCountImplCore*) {}

        // Base class ref-count content should not be copied.
        void operator=(RefCountImplCore const&) {}
    };

    // Thread-safe reference counting, the implementation used by default.
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // Adds the new/delete overrides with stat tracking to a ref-count
    // implementation; the base must be one of the RefCountImpl classes.
    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // The game links this instantiation, and with it the assignment operator
    // the compiler generates for it.
    typedef RefCountBaseStatImpl<RefCountImpl, 65>& (RefCountBaseStatImpl<RefCountImpl, 65>::*AssignRef)(
        RefCountBaseStatImpl<RefCountImpl, 65> const&);
    AssignRef s_assignRefCountBaseStat = &RefCountBaseStatImpl<RefCountImpl, 65>::operator=;
}
}   // namespace f4m_142148890

// @f4 0x1421488b0
// Scaleform::Render::MatrixState::operator=
namespace f4m_1421488c0 {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    RefCountImpl& operator=(const RefCountImpl&) { return *this; }
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Scaleform_RefCountImpl_AddRef();
    void Scaleform_RefCountImpl_Release();
};

template <class Base, int StatType>
class RefCountBaseStatImpl : public Base {};

template <class Derived, int StatType>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType> {};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr& operator=(const Ptr& src) {
        if (src.pObject) {
            src.pObject->Scaleform_RefCountImpl_AddRef();
        }
        if (pObject) {
            pObject->Scaleform_RefCountImpl_Release();
        }
        pObject = src.pObject;
        return *this;
    }
};

namespace Render {

class StereoImplBase : public RefCountVImpl {};

class HAL;

enum StereoDisplay {
    StereoCenter = 0
};

template <typename T>
struct __declspec(align(16)) Matrix2x4Data {
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4& operator=(const Matrix2x4& o) {
        for (int r = 0; r < 2; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct __declspec(align(16)) Matrix3x4Data {
    T M[3][4];
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T> {
public:
    Matrix3x4& operator=(const Matrix3x4& o) {
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct __declspec(align(16)) Matrix4x4Data {
    T M[4][4];
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    Matrix4x4& operator=(const Matrix4x4& o) {
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct RectData {
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Rect : public RectData<T> {
public:
    void SetRect(T l, T t, T r, T b) {
        this->x1 = l;
        this->y1 = t;
        this->x2 = r;
        this->y2 = b;
    }

    Rect& operator=(const Rect& r) {
        SetRect(r.x1, r.y1, r.x2, r.y2);
        return *this;
    }
};

class MatrixState : public RefCountBase<MatrixState, 65> {
public:
    Matrix2x4<float> View2D;
    Matrix3x4<float> View3D;
    Matrix4x4<float> Proj3D;
    Matrix4x4<float> Proj3DLeft;
    Matrix4x4<float> Proj3DRight;
    Matrix2x4<float> User;
    Matrix2x4<float> User3D;
    Matrix2x4<float> Orient2D;
    Matrix4x4<float> Orient3D;
    Rect<int> ViewRectOriginal;
    Rect<int> ViewRect;
    Matrix2x4<float> UserView;
    Matrix4x4<float> UVPO;
    Matrix4x4<float> ViewRectCompensated3D;
    bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;
    Matrix2x4<float> FullViewportMVP;

    MatrixState& operator=(const MatrixState& __that);
};

// src: PC_PDB_2019 0x1421488c0
MatrixState& MatrixState::operator=(const MatrixState& __that) {
    RefCountBase<MatrixState, 65>::operator=(__that);
    View2D = __that.View2D;
    View3D = __that.View3D;
    Proj3D = __that.Proj3D;
    Proj3DLeft = __that.Proj3DLeft;
    Proj3DRight = __that.Proj3DRight;
    User = __that.User;
    User3D = __that.User3D;
    Orient2D = __that.Orient2D;
    Orient3D = __that.Orient3D;
    ViewRectOriginal = __that.ViewRectOriginal;
    ViewRect = __that.ViewRect;
    UserView = __that.UserView;
    UVPO = __that.UVPO;
    ViewRectCompensated3D = __that.ViewRectCompensated3D;
    UVPOChanged = __that.UVPOChanged;
    OrientationSet = __that.OrientationSet;
    S3DDisplay = __that.S3DDisplay;
    S3DImpl = __that.S3DImpl;
    pHAL = __that.pHAL;
    FullViewportMVP = __that.FullViewportMVP;
    return *this;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421488c0

// @f4 0x142149ff0
// Scaleform::Render::ProfileModifier::BeginScene   render_profiler.h:92
namespace f4m_14214a000 {
// Empty stub: returns immediately without touching any state.
void Render_ProfileModifier_BeginScene() {
}
}   // namespace f4m_14214a000

// @f4 0x14214a000
// Scaleform::Render::RenderSync::CheckWraparound   render_sync.h:208
namespace f4m_14214a010 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Render_RenderSync_CheckWraparound()
{
    return false;
}
}   // namespace f4m_14214a010

// @f4 0x14214a010
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::Has   sf_hash.h:1244
namespace f4m_14214a020 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
};


void Scaleform_HashsetCachedNodeEntry_Clear(Object* apArg1)
{
    apArg1->m0 = -2;
}
}   // namespace f4m_14214a020

// @f4 0x14214a020
// Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::Clear   sf_refcount.h:521
namespace f4m_14214a030 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_14214a030

// @f4 0x14214a050
// Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::Clear   sf_refcount.h:521
namespace f4m_14214a060 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Clear_2(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_14214a060

// @f4 0x14214a100
// Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::ConstructArray   sf_allocator.h:338
namespace f4m_14214a110 {
void Render_MatrixState_ctor(void* object);

struct Tail_14214a110
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint32_t unk28;      
    uint32_t unk2c;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint32_t unk40;      
};

struct Element_14214a110
{
    void* unk00;                 
    uint64_t unk08;              
    void* unk10;                 
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unka0;              
    uint64_t unka8;              
    uint64_t unkb0;              
    uint64_t unkb8;              
    uint64_t unkc0;              
    uint64_t unkc8;              
    uint64_t unkd0;              
    uint64_t unkd8;              
    uint64_t unke0;              
    uint64_t unke8;              
    uint64_t unkf0;              
    uint64_t unkf8;              
    uint64_t unk100;             
    uint64_t unk108;             
    uint64_t unk110;             
    uint64_t unk118;             
    uint64_t unk120;             
    uint64_t unk128;             
    uint64_t unk130;             
    uint64_t unk138;             
    uint64_t unk140;             
    uint64_t unk148;             
    uint64_t unk150;             
    uint64_t unk158;             
    uint64_t unk160;             
    uint64_t unk168;             
    uint64_t unk170;             
    uint64_t unk178;             
    uint64_t unk180;             
    uint64_t unk188;             
    uint64_t unk190;             
    uint64_t unk198;             
    uint64_t unk1a0;             
    uint64_t unk1a8;             
    uint64_t unk1b0;             
    uint64_t unk1b8;             
    uint64_t unk1c0;             
    uint64_t unk1c8;             
    uint64_t unk1d0;             
    uint64_t unk1d8;             
    uint64_t unk1e0;             
    uint64_t unk1e8;             
    uint64_t unk1f0;             
    uint64_t unk1f8;             
    uint64_t unk200;             
    uint64_t unk208;             
    uint64_t unk210;             
    uint64_t unk218;             
    uint64_t unk220;             
    uint64_t unk228;             
    uint64_t unk230;             
    uint64_t unk238;             
    uint64_t unk240;             
    uint64_t unk248;             
    uint64_t unk250;             
    uint64_t unk258;             
    uint64_t unk260;             
    uint64_t unk268;             
    uint64_t unk270;             
    uint64_t unk278;             
    uint64_t unk280;             
    uint64_t unk288;             
    uint64_t unk290;             
    uint64_t unk298;             
    uint64_t unk2a0;             
    uint64_t unk2a8;             
    uint64_t unk2b0;             
    uint64_t unk2b8;             
    uint64_t unk2c0;             
    Tail_14214a110 tail;         
};

void Scaleform_ConstructorMov_ConstructArray(Element_14214a110* element, uint64_t count)
{
    if (count == 0)
        return;

    do {
        if (element)
        {
            element->unk00 = 0;
            Render_MatrixState_ctor(&element->unk10);

            Tail_14214a110* tail = &element->tail;
            tail->unk08 = 0;
            tail->unk10 = 0;
            tail->unk18 = 0;
            tail->unk20 = 0;
            tail->unk2c = 1;
            tail->unk28 = 1;
            tail->unk38 = 0;
            tail->unk30 = 0;
            tail->unk40 = 0;
        }
        ++element;
    } while (--count != 0);
}
}   // namespace f4m_14214a110

// @f4 0x14214a370
// Scaleform::Render::D3D1x::HAL::CreateRenderTarget   d3d1x_hal.cpp:723
namespace f4m_14214a380 {
struct View_14214a380;
struct RenderBuffer_14214a380;
struct DepthBuffer_14214a380;
struct Texture_14214a380;
struct Resource_14214a380;
struct Manager_14214a380;
struct ViewHolder_14214a380;
struct Device_14214a380;

struct Object_14214a380 {
    uint32_t width; 
    uint32_t height; 
};

struct View_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void release_14214a380();
};

struct Resource_14214a380 {
    uint64_t unk00; 
    void* unk08; 
};

struct ViewHolder_14214a380 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    View_14214a380* view; 
};

typedef ViewHolder_14214a380* (*GetDepthViewFn_14214a380)(DepthBuffer_14214a380*);

struct DepthVtable_14214a380 {
    void* unk00; 
    void* unk08; 
    void* release; 
    GetDepthViewFn_14214a380 getView; 
};

struct DepthBuffer_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void release_14214a380();
    virtual ViewHolder_14214a380* getView_14214a380();
};

struct Texture_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void unk10_14214a380();
    virtual void unk18_14214a380();
    virtual uint32_t getFormat_14214a380();

    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint32_t width; 
    uint32_t height; 
    uint32_t unk38; 
    uint8_t unk3c; 
    uint8_t valid; 
    uint16_t unk3e; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    Resource_14214a380* resource; 
};

typedef int (*GetViewFn_14214a380)(Manager_14214a380*, void*, uint32_t, View_14214a380**);

struct ManagerVtable_14214a380 {
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    GetViewFn_14214a380 getView; 
};

struct Manager_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void unk10_14214a380();
    virtual void unk18_14214a380();
    virtual void unk20_14214a380();
    virtual void unk28_14214a380();
    virtual void unk30_14214a380();
    virtual void unk38_14214a380();
    virtual void unk40_14214a380();
    virtual int getView_14214a380(void* resource, uint32_t index, View_14214a380** view);
};

typedef RenderBuffer_14214a380* (*CreateRenderTargetFn_14214a380)(Device_14214a380*, Object_14214a380*, uint32_t, uint32_t, Texture_14214a380*);
typedef DepthBuffer_14214a380* (*CreateDepthBufferFn_14214a380)(Device_14214a380*, Object_14214a380*, bool);

struct DeviceVtable_14214a380 {
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    CreateRenderTargetFn_14214a380 createRenderTarget; 
    void* unk38; 
    CreateDepthBufferFn_14214a380 createDepthBuffer; 
};

struct Device_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void unk10_14214a380();
    virtual void unk18_14214a380();
    virtual void unk20_14214a380();
    virtual void unk28_14214a380();
    virtual RenderBuffer_14214a380* createRenderTarget_14214a380(Object_14214a380* size, uint32_t arg4, uint32_t format, Texture_14214a380* texture);
    virtual void unk38_14214a380();
    virtual DepthBuffer_14214a380* createDepthBuffer_14214a380(Object_14214a380* size, bool flag);
};

struct Hal_14214a380 {
    uint8_t unk00[0xa0]; 
    Device_14214a380* device; 
    uint8_t unka8[0x385e0]; 
    Manager_14214a380* manager; 
};

void D3D1x_RenderTargetData_UpdateData(RenderBuffer_14214a380* renderBuffer, View_14214a380* renderTargetView, DepthBuffer_14214a380* depthBuffer, View_14214a380* depthStencilView);

RenderBuffer_14214a380* D3D1x_HAL_CreateRenderTarget(Hal_14214a380* hal, Texture_14214a380* texture, bool useDepth)
{
    if (texture == 0 || texture->valid != 1)
        return 0;

    Object_14214a380 size;
    size.width = texture->width;
    size.height = texture->height;

    DeviceVtable_14214a380* vtable = *(DeviceVtable_14214a380**)hal->device;
    Device_14214a380* device = hal->device;
    uint32_t format = texture->getFormat_14214a380();
    RenderBuffer_14214a380* buffer = vtable->createRenderTarget(device, &size, 4, format, texture);
    if (buffer == 0)
        return 0;

    Manager_14214a380* manager = hal->manager;
    Resource_14214a380* resource = texture->resource;
    View_14214a380* depthView = 0;
    View_14214a380* renderView = 0;
    ManagerVtable_14214a380* managerVtable = *(ManagerVtable_14214a380**)manager;
    int status = managerVtable->getView(manager, resource->unk08, 0, &renderView);

    RenderBuffer_14214a380* result = buffer;
    if (status >= 0)
    {
        DepthBuffer_14214a380* depth = 0;
        if (useDepth)
        {
            Object_14214a380 depthSize;
            depthSize.width = texture->width;
            depthSize.height = texture->height;
            DepthBuffer_14214a380* created = hal->device->createDepthBuffer_14214a380(&depthSize, true);
            depth = created;
            if (created != 0)
            {
                DepthVtable_14214a380* depthVtable = *(DepthVtable_14214a380**)created;
                ViewHolder_14214a380* holder = depthVtable->getView(depth);
                if (holder != 0)
                    depthView = holder->view;
            }
        }
        D3D1x_RenderTargetData_UpdateData(buffer, renderView, depth, depthView);
        if (depth != 0)
            depth->release_14214a380();
    }
    else
    {
        result = 0;
    }

    if (renderView != 0)
        renderView->release_14214a380();

    return result;
}
}   // namespace f4m_14214a380

// @f4 0x14214a610
// Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::Destruct   sf_allocator.h:359
namespace f4m_14214a620 {
struct Interface_142147d80;

struct Interface_14214a620
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Holder_14214a620
{
    Interface_14214a620* unk00;
    Interface_14214a620* unk08;
    Interface_14214a620* unk10;
};
void Scaleform_RefCountImpl_Release(Interface_142147d80*);

void Scaleform_ConstructorMov_Destruct(Holder_14214a620* holder)
{
    Interface_14214a620* first = holder->unk10;
    if (first)
        first->unk10();

    Interface_14214a620* second = holder->unk08;
    if (second)
        second->unk10();

    Interface_14214a620* third = holder->unk00;
    if (third)
        Scaleform_RefCountImpl_Release((Interface_142147d80*)third);
}
}   // namespace f4m_14214a620

// @f4 0x14214a760
// Scaleform::ConstructorMov<Scaleform::Render::HAL::MaskStackEntry>::DestructArray   sf_allocator.h:365
namespace f4m_14214a770 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14214a770
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };


    void Scaleform_RefCountImpl_Release(void* object);

    namespace Render
    {
        class MaskPrimitive
        {
        public:
            // RefCountImpl::Release, not yet named in the shared symbol map.
            void Release() { Scaleform_RefCountImpl_Release(this); }
        };

        template<class T>
        struct Rect
        {
            T x1, y1, x2, y2;
        };

        namespace HAL
        {
            struct MaskStackEntry
            {
                Ptr<MaskPrimitive> pPrimitive;
                bool               OldViewportValid;
                Rect<int>          OldViewRect;
            };
        }
    }

    template void ConstructorMov<Render::HAL::MaskStackEntry >::DestructArray(Render::HAL::MaskStackEntry* p, UPInt count);
}
}   // namespace f4m_14214a770

// @f4 0x14214b800
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::DrawableCopyChannel   render_shaderhal.h:61
namespace f4m_14214b810 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
};


void Render_ShaderHAL_DrawableCopyChannel(Object* apArg1)
{
    apArg1->vf55();
}
}   // namespace f4m_14214b810

// @f4 0x14214e680
// Scaleform::Render::D3D1x::HAL::PrepareForReset   d3d1x_hal.cpp:192
namespace f4m_14214e690 {
struct RefCounted_14214e690 {
    virtual void unk00();
    virtual void unk08(int mode);
    virtual void unk10() = 0;
};

struct Child_14214e690 {
    uint8_t unk00[0x20];
    RefCounted_14214e690* first;   
    RefCounted_14214e690* second;  
};

struct Holder_14214e690 {
    uint8_t unk00[0x20];
    Child_14214e690* child;        
};

struct Object_14214e690 {
    uint8_t unk00[0x10];
    uint32_t flags;                
    uint8_t unk14[0x04];
    RefCounted_14214e690* listHead; 
    uint8_t unk20[0x258];
    Holder_14214e690** holders;    
    uint64_t holderCount;          
};

void D3D1x_HAL_PrepareForReset(Object_14214e690* object)
{
    if (object->flags & 0x2000)
        return;

    if (object->holderCount > 0) {
        Holder_14214e690* holder = object->holders[0];
        if (holder != 0) {
            Child_14214e690* child = holder->child;
            if (child != 0) {
                if (child->first != 0) {
                    child->first->unk10();
                    child->first = 0;
                }
                if (child->second != 0) {
                    child->second->unk10();
                    child->second = 0;
                }
            }
        }
    }

    RefCounted_14214e690* node = *(RefCounted_14214e690**)((uint8_t*)object + 0x20);
    RefCounted_14214e690** self = &object->listHead;
    while (node != (self ? (RefCounted_14214e690*)((uint8_t*)self - 8) : 0)) {
        RefCounted_14214e690* next = *(RefCounted_14214e690**)((uint8_t*)node + 0x10);
        node->unk08(2);
        node = next;
    }

    object->flags |= 0x2000;
}
}   // namespace f4m_14214e690

// @f4 0x14214e740
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> > >::PushBack   sf_array.h:503
namespace f4m_14214e750 {
extern void HAL_BlendStackEntry_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x20 + argument1[1] * 0x20;
  if (value1 != 0) {
    HAL_BlendStackEntry_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14214e750

// @f4 0x14214e790
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> > >::PushBack   sf_array.h:503
namespace f4m_14214e7a0 {
extern void HAL_RenderTargetEntry_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_2(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_2((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x310 + argument1[1] * 0x310;
  if (value1 != 0) {
    HAL_RenderTargetEntry_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14214e7a0

// @f4 0x14214e7e0
// Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::PushBack   sf_array.h:242
namespace f4m_14214e7f0 {
extern void HAL_BlendStackEntry_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x20 + argument1[1] * 0x20;
  if (value1 != 0) {
    HAL_BlendStackEntry_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14214e7f0

// @f4 0x14214e830
// Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::PushBack   sf_array.h:242
namespace f4m_14214e840 {
extern void HAL_RenderTargetEntry_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_2(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_2((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x310 + argument1[1] * 0x310;
  if (value1 != 0) {
    HAL_RenderTargetEntry_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14214e840

// @f4 0x142153730
// Scaleform::Render::D3D1x::HAL::destroyBlendStates   d3d1x_hal.cpp:548
namespace f4m_142153740 {
struct Object_142153740
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Host_142153740
{
    uint8_t unk00000[0x389c8];
    Object_142153740* entries[0x29];
};

void D3D1x_HAL_destroyBlendStates(Host_142153740* host)
{
    Object_142153740** slot = host->entries;
    uint64_t remaining = 0x29;
    do
    {
        Object_142153740* entry = *slot;
        if (entry != 0)
            entry->unk10();
        ++slot;
        --remaining;
    } while (remaining != 0);

    memset(host->entries, 0, 0x148);
}
}   // namespace f4m_142153740

// @f4 0x142153790
// Scaleform::Render::D3D1x::HAL::destroyConstantBuffers   d3d1x_hal.cpp:669
namespace f4m_1421537a0 {
struct Object_1421537a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Host_1421537a0 {
    uint8_t unk000[0x38b68];
    Object_1421537a0* objects[8];
};

void D3D1x_HAL_destroyConstantBuffers(Host_1421537a0* host)
{
    Object_1421537a0** slot = host->objects;
    uint64_t remaining = 8;
    do {
        Object_1421537a0* object = *slot;
        if (object != 0) {
            object->unk10();
        }
        ++slot;
        --remaining;
    } while (remaining != 0);

    Object_1421537a0** base = host->objects;
    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    base[3] = 0;
    base[4] = 0;
    base[5] = 0;
    base[6] = 0;
    base[7] = 0;
}
}   // namespace f4m_1421537a0

// @f4 0x142153800
// Scaleform::Render::D3D1x::HAL::destroyDepthStencilStates   d3d1x_hal.cpp:612
namespace f4m_142153810 {
struct Object_142153810
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Host_142153810
{
    uint8_t unk00000[0x38b10];
    Object_142153810* objects[8];
};

void D3D1x_HAL_destroyDepthStencilStates(Host_142153810* host)
{
    Object_142153810** base = host->objects;
    Object_142153810** slot = base;
    uint64_t remaining = 8;
    do
    {
        Object_142153810* object = *slot;
        if (object != 0)
            object->unk10();
        ++slot;
        --remaining;
    } while (remaining != 0);

    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    base[3] = 0;
    base[4] = 0;
    base[5] = 0;
    base[6] = 0;
    base[7] = 0;
}
}   // namespace f4m_142153810

// @f4 0x142153870
// Scaleform::Render::D3D1x::HAL::destroyRasterStates   d3d1x_hal.cpp:642
namespace f4m_142153880 {
struct RasterState
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
};

struct RasterStateArray
{
    RasterState* states[3];
};

struct RasterStateHolder
{
    uint8_t unknown000[0x38b50];
    RasterStateArray rasterStates;
};

void D3D1x_HAL_destroyRasterStates(RasterStateHolder* object)
{
    RasterStateArray* rasterStates = &object->rasterStates;
    for (uint32_t i = 0; i < 3; ++i)
    {
        RasterState* state = rasterStates->states[i];
        if (state)
            state->unknown010();
    }

    rasterStates->states[0] = 0;
    rasterStates->states[1] = 0;
    rasterStates->states[2] = 0;
}
}   // namespace f4m_142153880

// @f4 0x1421538d0
// Scaleform::Render::RenderBuffer::destroyRenderTargetData   render_buffer.h:294
namespace f4m_1421538e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
};


void Render_RenderBuffer_destroyRenderTargetData(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
}
}   // namespace f4m_1421538e0

// @f4 0x1421543d0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::drawFilter   render_shaderhal.h:458
namespace f4m_1421543e0 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93(int, int);
    uint8_t pad8[0x350];
    unsigned char m358; // +0x358
    uint8_t pad359[0x3716f];
    unsigned char m374c8; // +0x374c8
};

void Render_StaticShaderManager_SetFilterFill(void*, void*, void*, void*, void*, void*, int, int, void*, void*);

void Render_ShaderHAL_drawFilter(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, int apArg7, int apArg8, void* apArg9)
{
    Render_StaticShaderManager_SetFilterFill(&apArg1->m358, apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8, apArg9, &apArg1->m374c8);
    apArg1->vf88();
    apArg1->vf93(6, 6 - 5);
}
}   // namespace f4m_1421543e0

// @f4 0x142154460
// Scaleform::Render::D3D1x::HAL::drawIndexedInstanced   d3d1x_hal.cpp:1003
namespace f4m_142154470 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class ScaleformRenderD3D1xDeviceContext
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0(unsigned int indexCount, unsigned int instanceCount, unsigned int startIndexLocation, int baseVertexLocation, unsigned int startInstanceLocation);
};

class ScaleformRenderD3D1xHAL
{
public:
    uint8_t unknown000[0x38690];
    ScaleformRenderD3D1xDeviceContext* pDeviceContext;

    void D3D1x_HAL_drawIndexedInstanced(unsigned int indexCount, unsigned int vertexCount, unsigned int meshCount, unsigned __int64 indexPtr, unsigned __int64 vertexOffset);
};

void ScaleformRenderD3D1xHAL::D3D1x_HAL_drawIndexedInstanced(unsigned int indexCount, unsigned int vertexCount, unsigned int meshCount, unsigned __int64 indexPtr, unsigned __int64 vertexOffset)
{
    pDeviceContext->unknown0a0(indexCount, meshCount, (unsigned int)indexPtr, (int)vertexOffset, 0);
}
}   // namespace f4m_142154470

// @f4 0x142154490
// Scaleform::Render::D3D1x::HAL::drawIndexedPrimitive   d3d1x_hal.cpp:991
namespace f4m_1421544a0 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void D3D1x_HAL_drawIndexedPrimitive(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,uint32_t argument6)
{
                     ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38690) + 0x60)))((uint64_t)(*(int64_t **)(argument1 + 0x38690)), (uint64_t)(argument2), (uint64_t)(argument5), (uint64_t)(argument6));
  return;
}
}   // namespace f4m_1421544a0

// @f4 0x1421548d0
// Scaleform::Render::D3D1x::HAL::drawPrimitive   d3d1x_hal.cpp:979
namespace f4m_1421548e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void D3D1x_HAL_drawPrimitive(int64_t argument1,uint64_t argument2)
{
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38690) + 0x68)))((uint64_t)(*(int64_t **)(argument1 + 0x38690)), (uint64_t)(argument2), (uint64_t)(0));
  return;
}
}   // namespace f4m_1421548e0

// @f4 0x1421548f0
// Scaleform::Render::D3D1x::HAL::drawScreenQuad   d3d1x_hal.cpp:1050
namespace f4m_142154900 {
extern uint32_t stride_f;
extern uint32_t offset_f;

struct SubObject_142154900 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90(uint32_t arg0, uint32_t arg1, uint64_t* value,
                        uint32_t* first, uint32_t* second) = 0;
};

struct MainObject_142154900 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8(uint32_t arg0, uint32_t arg1) = 0;

    uint8_t pad08[0x38688];             
    SubObject_142154900* subObject;     
    uint8_t pad38698[0x228];            
    uint64_t value;                     
};

void D3D1x_HAL_drawScreenQuad(MainObject_142154900* object)
{
    uint64_t current = object->value;
    object->subObject->unk90(0, 1, &current, &stride_f, &offset_f);
    object->unk2e8(6, 1);
}
}   // namespace f4m_142154900

// @f4 0x142155060
// Scaleform::ListAllocBase<Scaleform::Render::BeginDisplayData,127,Scaleform::AllocatorLH_POD<Scaleform::Render::BeginDisplayData,2> >::freeMem   sf_listalloc.h:180
namespace f4m_142155070 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m1fc0;
            Scaleform_Memory_pGlobalHeap->vf12(cur);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
}
}   // namespace f4m_142155070

// @f4 0x1421550a0
// Scaleform::ListAllocBase<Scaleform::Render::Fence,127,Scaleform::AllocatorLH<Scaleform::Render::Fence,2> >::freeMem   sf_listalloc.h:180
namespace f4m_1421550b0 {
struct Object1478a0_1421550b0 {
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
    virtual void unk60(void* arg);
};

struct Node1478a0_1421550b0 {
    uint8_t unk000[0x7f0];
    Node1478a0_1421550b0* next;          
};

extern Object1478a0_1421550b0* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_2(Node1478a0_1421550b0** handle)
{
    Node1478a0_1421550b0* node = *handle;
    if (node == 0)
        return;

    do {
        Node1478a0_1421550b0* next = node->next;
        Scaleform_Memory_pGlobalHeap->unk60(node);
        node = next;
    } while (node != 0);
}
}   // namespace f4m_1421550b0

// @f4 0x1421550e0
// Scaleform::ListAllocBase<Scaleform::Render::FenceFrame,127,Scaleform::AllocatorLH<Scaleform::Render::FenceFrame,2> >::freeMem   sf_listalloc.h:180
namespace f4m_1421550f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_3(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m1fc0;
            Scaleform_Memory_pGlobalHeap->vf12(cur);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
}
}   // namespace f4m_1421550f0

// @f4 0x142155120
// Scaleform::ListAllocBase<Scaleform::Render::FenceImpl,127,Scaleform::AllocatorLH_POD<Scaleform::Render::FenceImpl,2> >::freeMem   sf_listalloc.h:180
namespace f4m_142155130 {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern Interface* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_4(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        Interface* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace f4m_142155130

// @f4 0x142155160
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement,Scaleform::Render::VertexFormat,32,8>::ValueItem,8>::freePages   render_containers.h:627
namespace f4m_142155170 {
namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};


}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class RefCountVImpl;
void Scaleform_RefCountImpl_Release(RefCountVImpl* obj);   // RefCountVImpl::Release

// src: PC_PDB_2019 (Scaleform::RefCountVImpl)
class RefCountVImpl
{
public:
    void Release() { Scaleform_RefCountImpl_Release(this); }
};

// src: Scaleform SDK (Ptr<C>: releases its object when destroyed)
template <class C> class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* pObject;
};

namespace Render {

struct VertexElement;

// src: PC_PDB_2019 (Scaleform::Render::VertexFormat)
class VertexFormat : public RefCountVImpl
{
};

// src: PC_PDB_2019 (Scaleform::Render::MultiKeyCollection)
template <class K, class V, int KeyCount, int PageSize> class MultiKeyCollection
{
public:
    struct ValueItem
    {
        const K* pKeys;      // 00
        uint64_t Hash;       // 08
        uint64_t Index;      // 10
        uint64_t Size;       // 18
        Ptr<V> pValue;       // 20
    };
};

// src: PC_PDB_2019 (Scaleform::Render::PagedItemBuffer)
template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;              // 00
        unsigned int Count;       // 08
        T Items[PageSize];        // 10
    };

    void freePages(bool keepLast);

    Page* pPages;   // 00
    Page* pLast;    // 08
};

// src: PC_PDB_2019 0x142155170
template <class T, int PageSize> void PagedItemBuffer<T, PageSize>::freePages(bool keepLast)
{
    Page* p = pPages;
    Page* last = 0;
    while (p)
    {
        for (unsigned int i = 0; i < p->Count; i++)
            p->Items[i].~T();
        if (last)
            Scaleform_Memory_pGlobalHeap->Free(last);
        last = p;
        p = p->pNext;
    }
    if (last)
    {
        if (keepLast)
            last->Count = 0;
        else
        {
            Scaleform_Memory_pGlobalHeap->Free(last);
            last = 0;
        }
    }
    pPages = last;
    pLast = last;
}

template class PagedItemBuffer<MultiKeyCollection<VertexElement, VertexFormat, 32, 8>::ValueItem, 8>;

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142155170

// @f4 0x142155240
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::VertexElement,32>::freePages   render_containers.h:627
namespace f4m_142155250 {
// src: PC_PDB_2019 0x142155250
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12 (+0x60)
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

namespace Scaleform { namespace Render {

struct VertexElement { unsigned int Offset; unsigned int Attribute; };

template <class T, int PageSize> class PagedItemBuffer
{
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    Page* pPages;
    Page* pLastPage;
    void freePages(bool keepLast);
};

template <>
void PagedItemBuffer<VertexElement, 32>::freePages(bool keepLast)
{
    Page* page = pPages;
    Page* prev = 0;
    while (page)
    {
        if (prev)
            Scaleform_Memory_pGlobalHeap->Free(prev);
        prev = page;
        page = page->pNext;
    }
    if (prev)
    {
        if (keepLast)
            prev->Count = 0;
        else
        {
            Scaleform_Memory_pGlobalHeap->Free(prev);
            prev = 0;
        }
    }
    pPages = prev;
    pLastPage = prev;
}

}}
}   // namespace f4m_142155250

// @f4 0x1421552f0
// Scaleform::Render::D3D1x::HAL::getNextConstantBuffer   d3d1x_hal.cpp:679
namespace f4m_142155300 {
uint64_t D3D1x_HAL_getNextConstantBuffer(int64_t argument1)
{
  uint32_t value1;

  value1 = *(int *)(argument1 + 0x38ba8) + 1U & 7;
  *(uint32_t *)(argument1 + 0x38ba8) = value1;
  return *(uint64_t *)(argument1 + 0x38b68 + (uint64_t)value1 * 8);
}
}   // namespace f4m_142155300

// @f4 0x142155310
// Scaleform::Render::HAL::getThis   render_hal.h:763
namespace f4m_142155320 {
// src: PC_PDB_2019 0x142155320
namespace Scaleform {
namespace Render {
class HAL {
protected:
    class Scaleform::Render::HAL * getThis();
};
}
}

class Scaleform::Render::HAL * Scaleform::Render::HAL::getThis()
{
    return this;
}
}   // namespace f4m_142155320

// @f4 0x142155320
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::initHAL   render_shaderhal.h:1073
namespace f4m_142155330 {
namespace Scaleform { namespace Render {

struct HALInitParams
{
    void* pMemoryManager;
    unsigned int ConfigFlags;
    void* RenderThreadId;
    void* pTextureManager;
    void* pRenderBufferManager;
    unsigned int RenderQueueSize;
};

struct VertexFormat;

class HAL
{
public:
    virtual ~HAL();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void mapVertexFormat(int fill, const VertexFormat* sourceFormat, const VertexFormat** single,
                                 const VertexFormat** batch, const VertexFormat** instanced, unsigned meshType);
protected:
    virtual bool initHAL(const HALInitParams& params);

    char padHAL[0x38658 - 8];
};

namespace D3D1x {
class ShaderManager {};
class ShaderInterface {};
}

extern const VertexFormat Render_VertexXY16iAlpha_Format;

template <class SManager, class SInterface>
class ShaderHAL : public HAL
{
protected:
    virtual bool initHAL(const HALInitParams& params);

    const VertexFormat* MappedXY16iAlphaTexture[3];
    const VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x142155330
template <class SManager, class SInterface>
bool ShaderHAL<SManager, SInterface>::initHAL(const HALInitParams& params)
{
    if (!HAL::initHAL(params))
        return false;
    mapVertexFormat(5, &Render_VertexXY16iAlpha_Format, &MappedXY16iAlphaTexture[0], &MappedXY16iAlphaTexture[1], &MappedXY16iAlphaTexture[2], 0);
    mapVertexFormat(2, &Render_VertexXY16iAlpha_Format, &MappedXY16iAlphaSolid[0], &MappedXY16iAlphaSolid[1], &MappedXY16iAlphaSolid[2], 0);
    return true;
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

}}
}   // namespace f4m_142155330

// @f4 0x1421553c0
// Scaleform::Render::HAL::notifyHandlers   render_hal.h:736
namespace f4m_1421553d0 {
struct ListItem_1421553d0
{
    virtual void unk00();
    virtual void unk08(uint32_t arg);
    uint64_t field08;                       
    ListItem_1421553d0* next;             
};

struct ListOwner_1421553d0
{
    uint64_t unk00;                       
    uint64_t field08;                       
    ListItem_1421553d0 sentinel;          
};

void Render_HAL_notifyHandlers(ListOwner_1421553d0* owner, uint32_t arg)
{
    ListItem_1421553d0* current = owner->sentinel.next;
    uint64_t* mark = &owner->sentinel.field08;
    while (current != (mark ? reinterpret_cast<ListItem_1421553d0*>(reinterpret_cast<char*>(mark) - 8) : 0))
    {
        ListItem_1421553d0* next = current->next;
        current->unk08(arg);
        current = next;
    }
}
}   // namespace f4m_1421553d0

// @f4 0x142155420
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::profilerApplyUniform   render_shaderhal.h:1223
namespace f4m_142155430 {
struct Owner_142155430
{
    uint8_t unk00[0x374c8];    
    uint64_t unk374c8;         
    uint8_t unk374d0[0x1148];  
    uint64_t unk38618;         
};

void Render_ShaderInterfaceBase_SetUniform(void* target, void* data, int id, int other, int value, int zero1, int zero2);

void Render_ShaderHAL_profilerApplyUniform(Owner_142155430* owner, int mode, int value, int other)
{
    void* data = &owner->unk38618;
    switch (mode)
    {
    case 0:
        Render_ShaderInterfaceBase_SetUniform(&owner->unk374c8, data, 22, other, value, 0, 0);
        break;
    case 1:
        Render_ShaderInterfaceBase_SetUniform(&owner->unk374c8, data, 11, other, value, 0, 0);
        break;
    }
}
}   // namespace f4m_142155430

// @f4 0x142155770
// Scaleform::Render::D3D1x::HAL::setBatchUnitSquareVertexStream   d3d1x_hal.cpp:971
namespace f4m_142155780 {
struct ID3D11Buffer;

class ID3D11DeviceContext
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void IASetVertexBuffers(unsigned StartSlot, unsigned NumBuffers, ID3D11Buffer* const* ppVertexBuffers, const unsigned* pStrides, const unsigned* pOffsets);  // 90
};

extern const unsigned stride_2[];  // unit-square vertex stride
extern const unsigned offset_2[];  // unit-square vertex offset

namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class HAL
			{
			public:
				virtual void setBatchUnitSquareVertexStream();

				uint8_t unk00008[0x38688];
				ID3D11DeviceContext* pDeviceContext;  // 38690
				uint8_t unk38698[0x228];
				ID3D11Buffer* pBatchUnitSquareVB;     // 388C0
			};

			// src: PC_PDB_2019 0x142155780
			void HAL::setBatchUnitSquareVertexStream()
			{
				ID3D11Buffer* pb = pBatchUnitSquareVB;
				pDeviceContext->IASetVertexBuffers(0, 1, &pb, stride_2, offset_2);
			}
		}
	}
}
}   // namespace f4m_142155780

// @f4 0x1421557c0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::setBatchUnitSquareVertexStreamPerDraw   render_shaderhal.h:80
namespace f4m_1421557d0 {
// Empty stub: returns immediately without touching any state.
void Render_ShaderHAL_setBatchUnitSquareVertexStreamPerDraw() {
}
}   // namespace f4m_1421557d0

// @f4 0x1421557d0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::setInstancedStreamSource   render_shaderhal.h:85
namespace f4m_1421557e0 {
// Empty stub: returns immediately without touching any state.
void Render_ShaderHAL_setInstancedStreamSource() {
}
}   // namespace f4m_1421557e0

// @f4 0x1421557e0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::setLinearStreamSource   render_shaderhal.h:84
namespace f4m_1421557f0 {
// Empty stub: returns immediately without touching any state.
void Render_ShaderHAL_setLinearStreamSource() {
}
}   // namespace f4m_1421557f0

// @f4 0x1421557f0
// Scaleform::Render::D3D1x::HAL::setVertexArray   d3d1x_hal.cpp:364
namespace f4m_142155800 {
// src: PC_PDB_2019 0x142155800
struct ID3D11Buffer;
struct ID3D11DeviceContext
{
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void __stdcall IASetVertexBuffers(unsigned int StartSlot, unsigned int NumBuffers, ID3D11Buffer* const* ppVertexBuffers, const unsigned int* pStrides, const unsigned int* pOffsets); // slot 18 (+0x90)
    virtual void __stdcall IASetIndexBuffer(ID3D11Buffer* pIndexBuffer, int Format, unsigned int Offset); // slot 19 (+0x98)
};

namespace Scaleform { namespace Render {

struct VertexFormat { unsigned int Size; };

class ComplexMesh
{
public:
    struct FillRecord
    {
        void* pFill;
        const VertexFormat* pFormats[3];   // +0x08
        unsigned int VertexByteOffset;     // +0x20
    };
};

class MeshCacheItem { public: char pad[0x58]; };

namespace D3D1x {

struct MeshBuffer_142155800 { char pad[0x40]; ID3D11Buffer* pBuffer; };

class MeshCacheItem : public Render::MeshCacheItem
{
public:
    MeshBuffer_142155800* pVertexBuffer;   // +0x58
    MeshBuffer_142155800* pIndexBuffer;    // +0x60
    unsigned int VBAllocOffset;            // +0x68
    char pad6c[0xc];
    unsigned __int64 IBAllocOffset;        // +0x78
};

class HAL
{
public:
    virtual unsigned __int64 setVertexArray(const ComplexMesh::FillRecord& fr, unsigned int formatIndex, Render::MeshCacheItem* pmeshBase);
    char pad08[0x38688];
    ID3D11DeviceContext* pDeviceContext;   // +0x38690
};

unsigned __int64 HAL::setVertexArray(const ComplexMesh::FillRecord& fr, unsigned int formatIndex, Render::MeshCacheItem* pmeshBase)
{
    MeshCacheItem* pmesh = (MeshCacheItem*)pmeshBase;
    ID3D11Buffer* pb = pmesh->pVertexBuffer->pBuffer;
    unsigned int byteOffset = fr.VertexByteOffset + pmesh->VBAllocOffset;
    unsigned int vertexSize = fr.pFormats[formatIndex]->Size;
    pDeviceContext->IASetVertexBuffers(0, 1, &pb, &vertexSize, &byteOffset);
    pDeviceContext->IASetIndexBuffer(pmesh->pIndexBuffer->pBuffer, 0x39, 0);
    return (unsigned int)(pmesh->IBAllocOffset / sizeof(unsigned short));
}

} } }
}   // namespace f4m_142155800

// @f4 0x142155890
// Scaleform::Render::D3D1x::HAL::setVertexArray   d3d1x_hal.cpp:353
namespace f4m_1421558a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct HAL;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
    Object5* m60; // +0x60
    int m68; // +0x68
    uint8_t pad6c[0xc];
    unsigned __int64 m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct HAL
{
    unsigned __int64 setVertexArray(Object6* pbatch, Object* pmeshBase);
    uint8_t pad0[0x38690];
    Object4* m38690; // +0x38690
};

struct Object4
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18(int, int, void*, void*, void*);
    virtual void vf19(void*, int, int);
};

struct Object5
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


// src: PC_PDB_2019 0x1421558a0
unsigned __int64 HAL::setVertexArray(Object6* pbatch, Object* pmeshBase)
{
    void* tmp;
    int tmp2;
    int value = pmeshBase->m68;
    Object5* value2 = pmeshBase->m60;
    Object4* value3 = this->m38690;
    tmp = pmeshBase->m58->m40;
    tmp2 = value;
    value3->vf19(value2->m40, 0 + 0x39, 0);
    this->m38690->vf18(0, 0 + 1, &tmp, pbatch->m30, &tmp2);
    return pmeshBase->m78 >> 1;
}
}   // namespace f4m_1421558a0

// @f4 0x142155930
// Scaleform::Render::D3D1x::HAL::shouldRenderFilters   d3d1x_hal.cpp:1015
namespace f4m_142155940 {
struct Vtbl_142155940 {
    virtual void unk00();
    virtual int unk08();
};

struct Obj_142155940 {
    uint8_t pad[0x358];
    Vtbl_142155940 inner;
};

struct Item_142155940 {
    uint8_t pad[0x10];
    int type;
};

struct List_142155940;

int Render_FilterSet_GetFilterCount(List_142155940* list);
Item_142155940* Render_FilterSet_GetFilter(List_142155940* list, int index);

struct Arg_142155940 {
    uint8_t pad[0x50];
    List_142155940* list;
};

bool D3D1x_HAL_shouldRenderFilters(Obj_142155940* obj, Arg_142155940* arg)
{
    if (obj->inner.unk08() >= 2)
        return true;

    List_142155940* list = arg->list;
    uint32_t count = (uint32_t)Render_FilterSet_GetFilterCount(list);
    for (uint32_t i = 0; i < count; i++)
    {
        if (Render_FilterSet_GetFilter(list, (int)i)->type == 8)
            return true;
    }
    return false;
}
}   // namespace f4m_142155940

// @f4 0x1421559b0
// Scaleform::Render::HAL::shouldRenderFilters   render_hal.h:769
namespace f4m_1421559c0 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_HAL_shouldRenderFilters()
{
    return true;
}
}   // namespace f4m_1421559c0

// @f4 0x1421559c0
// Scaleform::Render::HAL::shouldRenderTargetBlend   render_hal.h:484
namespace f4m_1421559d0 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_HAL_shouldRenderTargetBlend()
{
    return true;
}
}   // namespace f4m_1421559d0

// @f4 0x1421559d0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,Scaleform::Render::D3D1x::ShaderInterface>::shutdownHAL   render_shaderhal.h:1094
namespace f4m_1421559e0 {
// src: PC_PDB_2019 0x1421559e0
namespace Scaleform {

class RefCountVImpl
{
public:
    void Scaleform_RefCountImpl_Release(); // RefCountVImpl::Release (non-virtual)
};

namespace Render {

struct ShaderObject_1421559e0
{
    char pad[0x10];
    RefCountVImpl* pProg; // +0x10
    void Shutdown()
    {
        if (pProg)
            pProg->Scaleform_RefCountImpl_Release();
        pProg = 0;
    }
};

class HAL
{
public:
    virtual ~HAL();
protected:
    virtual bool shutdownHAL();
};

namespace D3D1x { class ShaderManager; class ShaderInterface; }

template <class SManager, class SInterface> class ShaderHAL : public HAL
{
public:
    char pad08[0x38650];
    ShaderObject_1421559e0* VertexShaders[3];  // +0x38658
    ShaderObject_1421559e0* PixelShaders[3];   // +0x38670
protected:
    virtual bool shutdownHAL();
};

template <class SManager, class SInterface> bool ShaderHAL<SManager, SInterface>::shutdownHAL()
{
    if (!HAL::shutdownHAL())
        return false;
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (VertexShaders[i])
            VertexShaders[i]->Shutdown();
        VertexShaders[i] = 0;
        if (PixelShaders[i])
            PixelShaders[i]->Shutdown();
        PixelShaders[i] = 0;
    }
    return true;
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

} }
}   // namespace f4m_1421559e0
