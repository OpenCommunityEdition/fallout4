#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include <new>

// @f4 0x14228e6a0
// Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::Ptr<Scaleform::GFx::Text::EditorKit><Scaleform::GFx::Text::EditorKit>   sf_refcount.h:409
namespace f4m_14228e6b0 {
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
}   // namespace f4m_14228e6b0

// @f4 0x14228e6e0
// Scaleform::Ptr<Scaleform::GFx::MovieDef>::Ptr<Scaleform::GFx::MovieDef><Scaleform::GFx::MovieDef>   sf_refcount.h:409
namespace f4m_14228e6f0 {
void GFx_Resource_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        GFx_Resource_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14228e6f0

// @f4 0x14228f210
// Scaleform::Ptr<Scaleform::GFx::TextFieldDef>::Ptr<Scaleform::GFx::TextFieldDef>   sf_refcount.h:397
namespace f4m_14228f220 {
void GFx_Resource_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_3(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        GFx_Resource_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14228f220

// @f4 0x14228f250
// Scaleform::Ptr<Scaleform::GFx::Text::CompositionString>::Ptr<Scaleform::GFx::Text::CompositionString>   sf_refcount.h:397
namespace f4m_14228f260 {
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
}   // namespace f4m_14228f260

// @f4 0x14228f2a0
// Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::Ptr<Scaleform::GFx::Text::EditorKit>   sf_refcount.h:397
namespace f4m_14228f2b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*);

void* Scaleform_Ptr_ctor_5(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14228f2b0

// @f4 0x14228f430
// Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::S   sf_stringhash.h:137
namespace f4m_14228f440 {
extern void Scaleform_StringLH_CopyConstructHelper(void);

int64_t Scaleform_StringLH_HashNode_ctor(int64_t argument1,int64_t argument2)
{
  int *value1;

  Scaleform_StringLH_CopyConstructHelper();
  if (*(int64_t *)(argument2 + 8) != 0) {
    value1 = (int *)(*(int64_t *)(argument2 + 8) + 8);
    *value1 = *value1 + 1;
  }
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return argument1;
}
}   // namespace f4m_14228f440

// @f4 0x14228f470
// Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::S   sf_stringhash.h:138
namespace f4m_14228f480 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

int64_t Scaleform_StringLH_HashNode_ctor_2(int64_t argument1,uint64_t *argument2)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1), (uint64_t)(*argument2));
  value2 = (int64_t *)argument2[1];
  value3 = *value2;
  if (value3 != 0) {
    value1 = (int *)(value3 + 8);
    *value1 = *value1 + 1;
  }
  *(int64_t *)(argument1 + 8) = *value2;
  return argument1;
}
}   // namespace f4m_14228f480

// @f4 0x14228f710
// Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>::NodeRef::NodeRef   sf_stringhash.h:127
namespace f4m_14228f720 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* StringLH_HashNode_NodeRef_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_14228f720

// @f4 0x1422904c0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,74>::operator new   sf_refcount.h:223
namespace f4m_1422904d0 {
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
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x4a;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1422904d0

// @f4 0x142290590
// Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>::operator=   sf_refcount.h:447
namespace f4m_1422905a0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422905a0

// @f4 0x1422905d0
// Scaleform::Ptr<Scaleform::GFx::Clipboard>::operator=   sf_refcount.h:455
namespace f4m_1422905e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_2(Object* apArg1, void* apArg2)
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
}   // namespace f4m_1422905e0

// @f4 0x142290610
// Scaleform::Ptr<Scaleform::Render::Text::DocView>::operator=   sf_refcount.h:462
namespace f4m_142290620 {
// src: PC_PDB_2019 0x142290620
namespace Scaleform
{
	class Unnamed_142290620;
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

	template class Ptr<Unnamed_142290620>;
}
}   // namespace f4m_142290620

// @f4 0x142290650
// Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::operator=   sf_refcount.h:462
namespace f4m_142290660 {
class ScaleformEditorKit;

class ScaleformPtr
{
public:
    ScaleformEditorKit* m_pObject; // 0x00
};

void Scaleform_RefCountImpl_Release(void* apObject);

// src: PC_PDB_2019 0x142290660
ScaleformPtr* Scaleform_Ptr_op_assign_3(ScaleformPtr* apThis, ScaleformEditorKit& arSrc)
{
    if (apThis->m_pObject != 0)
        Scaleform_RefCountImpl_Release(apThis->m_pObject);
    apThis->m_pObject = &arSrc;
    return apThis;
}
}   // namespace f4m_142290660

// @f4 0x142290690
// Scaleform::Ptr<Scaleform::GFx::Text::EditorKit>::operator=   sf_refcount.h:447
namespace f4m_1422906a0 {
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

void* Scaleform_Ptr_op_assign_4(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_1422906a0

// @f4 0x1422906d0
// Scaleform::Ptr<Scaleform::Render::FilterSet>::operator=   sf_refcount.h:462
namespace f4m_1422906e0 {
// src: PC_PDB_2019 0x1422906e0
namespace Scaleform
{
	namespace Render
	{
		class FilterSet;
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

	template class Ptr<Render::FilterSet>;
}
}   // namespace f4m_1422906e0

// @f4 0x142290710
// Scaleform::Ptr<Scaleform::Render::FilterSet>::operator=   sf_refcount.h:455
namespace f4m_142290720 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_5(Object* apArg1, void* apArg2)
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
}   // namespace f4m_142290720

// @f4 0x142290750
// Scaleform::Ptr<Scaleform::Render::Text::StyledText>::operator=   sf_refcount.h:462
namespace f4m_142290760 {
// src: PC_PDB_2019 0x142290760
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class StyledText;
		}
	}
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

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
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::Text::StyledText>;
}
}   // namespace f4m_142290760

// @f4 0x1422907d0
// Scaleform::Ptr<Scaleform::GFx::TextKeyMap>::operator=   sf_refcount.h:455
namespace f4m_1422907e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_7(Object* apArg1, void* apArg2)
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
}   // namespace f4m_1422907e0

// @f4 0x1422908e0
// Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>::operator=   sf_stringhash.h:139
namespace f4m_1422908f0 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
    int RefCount;                       // 0x08
};

class String
{
public:
    struct NoCaseHashFunctor {};
    void operator=(const String& src);
    void* pData;
};

class StringLH : public String { public: using String::operator=; };

namespace Render { namespace Text {
struct ImageDesc : public RefCountNTSImpl {};
} }

template <class C>
class Ptr
{
public:
    void operator=(const Ptr& other)
    {
        if (other.pObject)
            ++other.pObject->RefCount;
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
    }
    C* pObject;
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeRef
    {
        const String* pFirst;
        const C* pSecond;
    };
    StringLH First;
    C Second;
    void operator=(const NodeRef& src);
};

// src: PC_PDB_2019 0x1422908f0
template <>
void StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor>::operator=(const NodeRef& src)
{
    First = *src.pFirst;
    Second = *src.pSecond;
}

}
}   // namespace f4m_1422908f0

// @f4 0x142290df0
// Scaleform::RefCountBase<Scaleform::Render::Filter,2>::`scalar deleting destructor'
namespace f4m_142290e00 {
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
}   // namespace f4m_142290e00

// @f4 0x142290e30
// Scaleform::RefCountBaseNTS<Scaleform::Render::Text::DocView::DocumentListener,74>::`scalar deleting destructor'
namespace f4m_142290e40 {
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
}   // namespace f4m_142290e40
