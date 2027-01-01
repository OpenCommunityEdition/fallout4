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

// @f4 0x1422eebd0
// Scaleform::GFx::AS3Support::DoActionLoader   gfx_as3support.h:86
namespace f4m_1422eebe0 {
// Empty stub: returns immediately without touching any state.
void GFx_AS3Support_DoActionLoader() {
}
}   // namespace f4m_1422eebe0

// @f4 0x1422eebf0
// Scaleform::GFx::AS3Support::DoInitActionLoader   gfx_as3support.h:87
namespace f4m_1422eec00 {
// Empty stub: returns immediately without touching any state.
void GFx_AS3Support_DoInitActionLoader() {
}
}   // namespace f4m_1422eec00

// @f4 0x1422eed00
// Scaleform::GFx::AS3Support::GetAVMVersion   gfx_as3support.h:79
namespace f4m_1422eed10 {
char GFx_AS3Support_GetAVMVersion()
{
    return 2;
}
}   // namespace f4m_1422eed10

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
