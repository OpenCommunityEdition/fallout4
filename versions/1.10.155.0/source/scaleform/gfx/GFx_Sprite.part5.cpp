#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdarg.h>
#include <string.h>

// @f4 0x14226aef0
// Scaleform::Ptr<Scaleform::GFx::MovieDef>::Ptr<Scaleform::GFx::MovieDef>   sf_refcount.h:397
namespace f4m_14226af00 {
void GFx_Resource_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        GFx_Resource_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14226af00

// @f4 0x14226af30
// Scaleform::Ptr<Scaleform::GFx::TimelineDef>::Ptr<Scaleform::GFx::TimelineDef>   sf_refcount.h:397
namespace f4m_14226af40 {
void GFx_Resource_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        GFx_Resource_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14226af40

// @f4 0x14226b350
// Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement,50,Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement,2> >::~ListAllocBase<Scaleform::GFx::TimelineSnap   sf_listalloc.h:96
namespace f4m_14226b360 {
struct Node
{
    uint8_t unknown000[0x15e0];
    Node* unknown15e0;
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

void Scaleform_ListAllocBase_dtor(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    for (;;)
    {
        Interface* iface = Scaleform_Memory_pGlobalHeap;
        Node* next = current->unknown15e0;
        iface->unknown060(current);
        current = next;
        if (next == NULL)
            break;
    }
}
}   // namespace f4m_14226b360

// @f4 0x14226b650
// Scaleform::Ptr<Scaleform::GFx::FontHandle>::operator=   sf_refcount.h:462
namespace f4m_14226b660 {
// src: PC_PDB_2019 0x14226b660
namespace Scaleform
{
	namespace GFx
	{
		class FontHandle;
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

	template class Ptr<GFx::FontHandle>;
}
}   // namespace f4m_14226b660

// @f4 0x14226b6c0
// Scaleform::RefCountBase<Scaleform::Render::Text::FontHandle,74>::`scalar deleting destructor'
namespace f4m_14226b6d0 {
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
}   // namespace f4m_14226b6d0

// @f4 0x14226b700
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,74>::`scalar deleting destructor'
namespace f4m_14226b710 {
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
}   // namespace f4m_14226b710

// @f4 0x14226bf80
// Scaleform::GFx::Sprite::GetCurrentFrame   gfx_sprite.h:284
namespace f4m_14226bf90 {
// GFx_Sprite_GetCurrentFrame: virtual unsigned int Scaleform::GFx::Sprite::GetCurrentFrame() const
// src: PC_PDB_2019 0x14226bf90
struct SpriteStub {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned int unk118;
    unsigned int CurrentFrame; // 0x11c
};

unsigned int GFx_Sprite_GetCurrentFrame(const SpriteStub* self)
{
    return self->CurrentFrame;
}
}   // namespace f4m_14226bf90

// @f4 0x14226c1f0
// Scaleform::GFx::Sprite::GetHitAreaHolder   gfx_sprite.h:288
namespace f4m_14226c200 {
struct Object;

struct Object
{
    uint8_t pad0[0x130];
    void* m130; // +0x130
};


void* GFx_Sprite_GetHitAreaHolder(Object* apArg1)
{
    return apArg1->m130;
}
}   // namespace f4m_14226c200

// @f4 0x14226c290
// Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement,Scaleform::GFx::TimelineSnapshot::SnapshotElement>::GetNext   sf_list.h:159
namespace f4m_14226c2a0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetNext();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetNext()
{
    return form;
}
}   // namespace f4m_14226c2a0

// @f4 0x14226c670
// Scaleform::GFx::Sprite::GetType   gfx_sprite.h:204
namespace f4m_14226c680 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int GFx_Sprite_GetType()
{
    return 3;
}
}   // namespace f4m_14226c680

// @f4 0x14226c9c0
// Scaleform::GFx::Sprite::HasLooped   gfx_sprite.h:213
namespace f4m_14226c9d0 {
struct UnkObject_14226c9d0 {
    uint8_t unk00[0x138];
    uint8_t flags;                  
};

uint32_t GFx_Sprite_HasLooped(const UnkObject_14226c9d0* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_14226c9d0

// @f4 0x14226db10
// Scaleform::GFx::DisplayObjectBase::SetSpriteFlag   gfx_displayobject.h:229
namespace f4m_14226db20 {
struct FlagsObject_14226db20
{
    uint8_t unk00[0x6a];
    uint16_t flags;      
};

void GFx_DisplayObjectBase_SetSpriteFlag(FlagsObject_14226db20* object)
{
    object->flags |= 0x400;
}
}   // namespace f4m_14226db20

// @f4 0x14226dbf0
// Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement,50,Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement,2> >::freeMem   sf_listalloc.h:180
namespace f4m_14226dc00 {
struct Node
{
    uint8_t unknown000[0x15e0];
    Node* unknown15e0;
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

void Scaleform_ListAllocBase_freeMem(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    for (;;)
    {
        Interface* iface = Scaleform_Memory_pGlobalHeap;
        Node* next = current->unknown15e0;
        iface->unknown060(current);
        current = next;
        if (next == NULL)
            break;
    }
}
}   // namespace f4m_14226dc00
