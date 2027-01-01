#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14212a340
// Scaleform::Ptr<Scaleform::GFx::LoadStates>::Ptr<Scaleform::GFx::LoadStates>   sf_refcount.h:397
namespace f4m_14212a350 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_4(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14212a350

// @f4 0x14212a3a0
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::Ptr<Scaleform::GFx::MovieDataDef>   sf_refcount.h:397
namespace f4m_14212a3b0 {
void GFx_Resource_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_5(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        GFx_Resource_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14212a3b0

// @f4 0x14212b3e0
// Scaleform::Ptr<Scaleform::GFx::LoadProcess>::operator=   sf_refcount.h:462
namespace f4m_14212b3f0 {
// src: PC_PDB_2019 0x14212b3f0
namespace Scaleform
{
	namespace GFx
	{
		class LoadProcess;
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

	template class Ptr<GFx::LoadProcess>;
}
}   // namespace f4m_14212b3f0

// @f4 0x14212b420
// Scaleform::Ptr<Scaleform::GFx::LoadProcess>::operator=   sf_refcount.h:455
namespace f4m_14212b430 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_3(Object* apArg1, void* apArg2)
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
}   // namespace f4m_14212b430

// @f4 0x14212b460
// Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::operator=   sf_refcount.h:455
namespace f4m_14212b470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_4(Object* apArg1, void* apArg2)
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
}   // namespace f4m_14212b470

// @f4 0x14212b4a0
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::operator=   sf_refcount.h:462
namespace f4m_14212b4b0 {
// src: PC_PDB_2019 0x14212b4b0
namespace Scaleform
{
	namespace GFx
	{
		class MovieDataDef;
	}
	void GFx_Resource_Release(void* apObject);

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
			GFx_Resource_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::MovieDataDef>;
}
}   // namespace f4m_14212b4b0

// @f4 0x14212b4e0
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::operator=   sf_refcount.h:455
namespace f4m_14212b4f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void GFx_Resource_AddRef(void*, void*);
void GFx_Resource_Release(void*);

void* Scaleform_Ptr_op_assign_5(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        GFx_Resource_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        GFx_Resource_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14212b4f0

// @f4 0x14212dbd0
// Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::GetPtr   sf_refcount.h:530
namespace f4m_14212dbe0 {
struct Obj_14212dbe0
{
    void* f;
    void* Scaleform_Ptr_GetPtr_2();
};

void* Obj_14212dbe0::Scaleform_Ptr_GetPtr_2()
{
    return f;
}
}   // namespace f4m_14212dbe0

// @f4 0x14212dbe0
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::GetPtr   sf_refcount.h:530
namespace f4m_14212dbf0 {
struct Obj_14212dbf0
{
    __int64 f;
};

__int64 Scaleform_Ptr_GetPtr_3(Obj_14212dbf0* p)
{
    return p->f;
}
}   // namespace f4m_14212dbf0

// @f4 0x14212dc00
// Scaleform::Ptr<Scaleform::GFx::MovieBindProcess>::GetRawRef   sf_refcount.h:527
namespace f4m_14212dc10 {
struct Obj_14212dc10
{
    void* Scaleform_Ptr_GetRawRef();
};

void* Obj_14212dc10::Scaleform_Ptr_GetRawRef()
{
    return this;
}
}   // namespace f4m_14212dc10
