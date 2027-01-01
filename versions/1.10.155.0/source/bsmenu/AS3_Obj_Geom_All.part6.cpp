#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>
#include <string.h>

// @f4 0x1423c6930
// Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::ColorTransform   as3_obj_geom_colortransform.cpp:258
namespace f4m_1423c6940 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142f0ad40;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_geom_ColorTransform_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142f0ad40;
    return object;
}
}   // namespace f4m_1423c6940

// @f4 0x1423c6960
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform::ColorTransform   as3_obj_geom_colortransform.cpp:236
namespace f4m_1423c6970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0acc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_ColorTransform_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_ColorTransform_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0acc0;
    return this;
}
}   // namespace f4m_1423c6970

// @f4 0x1423c69e0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix3D::Matrix3D   as3_obj_geom_matrix3d.cpp:688
namespace f4m_1423c69f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b1b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Matrix3D_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Matrix3D_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b1b0;
    return this;
}
}   // namespace f4m_1423c69f0

// @f4 0x1423c6a10
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D::Matrix3D   as3_obj_geom_matrix3d.cpp:666
namespace f4m_1423c6a20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b130[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Matrix3D_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Matrix3D_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b130;
    return this;
}
}   // namespace f4m_1423c6a20

// @f4 0x1423c6ab0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix::Matrix   as3_obj_geom_matrix.cpp:452
namespace f4m_1423c6ac0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b330[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Matrix_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Matrix_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b330;
    return this;
}
}   // namespace f4m_1423c6ac0

// @f4 0x1423c6ae0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix::Matrix   as3_obj_geom_matrix.cpp:430
namespace f4m_1423c6af0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b2b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Matrix_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Matrix_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b2b0;
    return this;
}
}   // namespace f4m_1423c6af0

// @f4 0x1423c6b10
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::Matrix   as3_obj_geom_matrix.cpp:120
namespace f4m_1423c6b20 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};
extern void* DAT_142f0b210[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_geom_Matrix_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0b210;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	return apThis;
}
}   // namespace f4m_1423c6b20

// @f4 0x1423c6b50
// Scaleform::GFx::AS3::ClassTraits::fl_geom::PerspectiveProjection::PerspectiveProjection   as3_obj_geom_perspectiveprojection.cpp:282
namespace f4m_1423c6b60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b710[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_PerspectiveProjection_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_PerspectiveProjection_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b710;
    return this;
}
}   // namespace f4m_1423c6b60

// @f4 0x1423c6b80
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection::PerspectiveProjection   as3_obj_geom_perspectiveprojection.cpp:260
namespace f4m_1423c6b90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b690[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_PerspectiveProjection_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_PerspectiveProjection_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b690;
    return this;
}
}   // namespace f4m_1423c6b90

// @f4 0x1423c6c20
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Point::Point   as3_obj_geom_point.cpp:281
namespace f4m_1423c6c30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b4b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Point_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Point_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b4b0;
    return this;
}
}   // namespace f4m_1423c6c30

// @f4 0x1423c6c50
// Scaleform::GFx::AS3::Classes::fl_geom::Point::Point   as3_obj_geom_point.cpp:225
namespace f4m_1423c6c60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b510[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Point_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Point_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f0b510;
    return this;
}
}   // namespace f4m_1423c6c60

// @f4 0x1423c6c80
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point::Point   as3_obj_geom_point.cpp:205
namespace f4m_1423c6c90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b430[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Point_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Point_ctor_3()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b430;
    return this;
}
}   // namespace f4m_1423c6c90

// @f4 0x1423c6cb0
// Scaleform::GFx::AS3::Instances::fl_geom::Point::Point   as3_obj_geom_point.cpp:56
namespace f4m_1423c6cc0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
};
extern void* DAT_142f0b390[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_geom_Point_ctor_4(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0b390;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_1423c6cc0

// @f4 0x1423c6ce0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Rectangle::Rectangle   as3_obj_geom_rectangle.cpp:637
namespace f4m_1423c6cf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b8a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Rectangle_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Rectangle_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b8a0;
    return this;
}
}   // namespace f4m_1423c6cf0

// @f4 0x1423c6d10
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle::Rectangle   as3_obj_geom_rectangle.cpp:615
namespace f4m_1423c6d20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b820[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Rectangle_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Rectangle_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b820;
    return this;
}
}   // namespace f4m_1423c6d20

// @f4 0x1423c6d40
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::Rectangle   as3_obj_geom_rectangle.cpp:101
namespace f4m_1423c6d50 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
};
extern void* DAT_142f0b780[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_geom_Rectangle_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0b780;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_1423c6d50

// @f4 0x1423c6d80
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Transform::Transform   as3_obj_geom_transform.cpp:537
namespace f4m_1423c6d90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ba30[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Transform_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Transform_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0ba30;
    return this;
}
}   // namespace f4m_1423c6d90

// @f4 0x1423c6db0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform::Transform   as3_obj_geom_transform.cpp:515
namespace f4m_1423c6dc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b9b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Transform_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Transform_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b9b0;
    return this;
}
}   // namespace f4m_1423c6dc0

// @f4 0x1423c6de0
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::Transform   as3_obj_geom_transform.cpp:70
namespace f4m_1423c6df0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 uiValue;
};
extern void* DAT_142f0b910[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_geom_Transform_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0b910;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1423c6df0

// @f4 0x1423c6e10
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Vector3D::Vector3D   as3_obj_geom_vector3d.cpp:546
namespace f4m_1423c6e20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0af50[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Vector3D_ctor_2();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Vector3D_ctor_2()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0af50;
    return this;
}
}   // namespace f4m_1423c6e20

// @f4 0x1423c7010
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D::Vector3D   as3_obj_geom_vector3d.cpp:461
namespace f4m_1423c7020 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0aed0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Vector3D_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Vector3D_ctor_3()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0aed0;
    return this;
}
}   // namespace f4m_1423c7020

// @f4 0x1423c7040
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::Vector3D   as3_obj_geom_vector3d.cpp:97
namespace f4m_1423c7050 {
struct ListenerBase
{
    const void* dispatch;
    uint8_t listenerState[0x38];
};

struct Listener : ListenerBase
{
    void* source;
    void* target;
    void* callback;
    void* context;
};

extern const void* DAT_142f0ae30[];
void fl_Object_ctor_3(ListenerBase* listener);

Listener* fl_geom_Vector3D_ctor_4(Listener* listener)
{
    fl_Object_ctor_3(listener);
    listener->dispatch = DAT_142f0ae30;
    listener->source = 0;
    listener->target = 0;
    listener->callback = 0;
    listener->context = 0;
    return listener;
}
}   // namespace f4m_1423c7050

// @f4 0x1423c7870
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>
namespace f4m_1423c7880 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7880
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1423c7880 payload;
};

struct SetBoolContext_1423c7880
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7880 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV1_dtor_8(SetBoolContext_1423c7880* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7880

// @f4 0x1423c7a20
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *
namespace f4m_1423c7a30 {
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::~UnboxArgV2  // src: PDB 1.10.155

namespace Scaleform {
    namespace GFx {
        struct ASStringNode {
            const char* pData;
            void* pManager;
            ASStringNode* pNext;
            uint32_t refCount;
            uint32_t hashFlags;
            uint32_t size;
        };

        struct ASString {
            ASStringNode* pNode;
        };

        namespace AS3 {
            struct VM {
                char pad00[0xa8];
                bool HandleException;
            };

            struct Value {
                union V1U {
                    bool VBool;
                    uint64_t pad;
                };

                union V2U {
                    void* VObj;
                    uint64_t pad;
                };

                struct VStruct {
                    V1U _1;
                    V2U _2;
                };

                union VU {
                    long double VNumber;
                    VStruct VS;
                };

                uint32_t Flags;
                char pad04[4];
                void* Bonus;
                VU value;
            };

            struct UnboxArgV2 {
                VM* Vm;
                Value* Result;
                bool r;
                char pad11[7];
                void* a0;
                ASString a1;
            };
        }
    }
}

extern void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* pNode);

void AS3_UnboxArgV2_dtor_3(Scaleform::GFx::AS3::UnboxArgV2* thisPtr)
{
    Scaleform::GFx::ASStringNode* pNode = thisPtr->a1.pNode;
    if (--pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(pNode);

    if (!thisPtr->Vm->HandleException)
    {
        Scaleform::GFx::AS3::Value* result = thisPtr->Result;
        bool r = thisPtr->r;
        result->Flags = (result->Flags & 0xFFFFFFE1) | 1;
        Scaleform::GFx::AS3::Value::VStruct vs;
        vs._1.VBool = r;
        result->value.VS = vs;
    }
}
}   // namespace f4m_1423c7a30

// @f4 0x1423c7b00
// Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::~ColorTransform
namespace f4m_1423c7b10 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_geom_ColorTransform_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7b10

// @f4 0x1423c7b80
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix3D::~Matrix3D
namespace f4m_1423c7b90 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_geom_Matrix3D_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7b90

// @f4 0x1423c7c00
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix::~Matrix
namespace f4m_1423c7c10 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_geom_Matrix_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            return AS3_Traits_dtor(object);
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    return AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7c10

// @f4 0x1423c7c80
// Scaleform::GFx::AS3::ClassTraits::fl_geom::PerspectiveProjection::~PerspectiveProjection
namespace f4m_1423c7c90 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_geom_PerspectiveProjection_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7c90

// @f4 0x1423c7d00
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Point::~Point
namespace f4m_1423c7d10 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_geom_Point_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7d10

// @f4 0x1423c7d90
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Rectangle::~Rectangle
namespace f4m_1423c7da0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_geom_Rectangle_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7da0

// @f4 0x1423c7e10
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Transform::~Transform
namespace f4m_1423c7e20 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_geom_Transform_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7e20

// @f4 0x1423c7e90
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Vector3D::~Vector3D
namespace f4m_1423c7ea0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_geom_Vector3D_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7ea0

// @f4 0x1423c84e0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::`scalar deleting destructor'
namespace f4m_1423c84f0 {
// fl_geom_ColorTransform_scalar_deleting_destructor: deleting destructor: drops the tagged value reference (a tagged pointer just
// loses its tag bit's extra count; an object loses one reference and is checked for release),
// runs the base teardown and frees the object through the global heap when asked.

struct TaggedTarget
{
    void AS3_RefCountBaseGC_ReleaseInternal();

    unsigned char pad00[0x20];
    unsigned int refBits;
};

struct GlobalHeap
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Free(void* a_block);
};

extern GlobalHeap* Scaleform_Memory_pGlobalHeap;

struct TaggedHolder
{
    TaggedHolder* fl_geom_ColorTransform_scalar_deleting_destructor(unsigned int a_flags);
    void AS3_Traits_dtor();

    unsigned char pad00[0xc8];
    unsigned long long tagged;
};

TaggedHolder* TaggedHolder::fl_geom_ColorTransform_scalar_deleting_destructor(unsigned int a_flags)
{
    unsigned long long value = tagged;
    if (value) {
        if (value & 1) {
            tagged = value - 1;
        } else {
            TaggedTarget* target = reinterpret_cast<TaggedTarget*>(value);
            unsigned int bits = target->refBits;
            if (bits & 0x3fffff) {
                target->refBits = bits - 1;
                target->AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
    }
    AS3_Traits_dtor();
    if (a_flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1423c84f0

// @f4 0x1423c8550
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform::`scalar deleting destructor'
namespace f4m_1423c8560 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8560(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8560

// @f4 0x1423c85d0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix3D::`scalar deleting destructor'
namespace f4m_1423c85e0 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void AS3_RefCountBaseGC_ReleaseInternal(GcObject* object);

struct GcPointer
{
    uintptr_t taggedObject;

    void Release()
    {
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff)
                {
                    --object->referenceState;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    void** dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    GcPointer objectLink;
    GcPointer ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    GcPointer retainedObject;

    ScriptObject* fl_geom_Matrix3D_scalar_deleting_destructor(unsigned deleteFlags);
};

void AS3_Traits_dtor(ScriptObject* object);

ScriptObject* ScriptObject::fl_geom_Matrix3D_scalar_deleting_destructor(unsigned deleteFlags)
{
    retainedObject.Release();
    AS3_Traits_dtor(this);
    if (deleteFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1423c85e0

// @f4 0x1423c8640
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D::`scalar deleting destructor'
namespace f4m_1423c8650 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8650(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8650

// @f4 0x1423c86c0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix::`scalar deleting destructor'
namespace f4m_1423c86d0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_geom_Matrix_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c86d0

// @f4 0x1423c8730
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix::`scalar deleting destructor'
namespace f4m_1423c8740 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8740(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8740

// @f4 0x1423c8770
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::`scalar deleting destructor'
namespace f4m_1423c8780 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void* apThis);

void* fl_geom_Matrix_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8780

// @f4 0x1423c87b0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::PerspectiveProjection::`scalar deleting destructor'
namespace f4m_1423c87c0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_geom_PerspectiveProjection_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c87c0

// @f4 0x1423c8820
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection::`scalar deleting destructor'
namespace f4m_1423c8830 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8830(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8830

// @f4 0x1423c88a0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Point::`scalar deleting destructor'
namespace f4m_1423c88b0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_geom_Point_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c88b0

// @f4 0x1423c8910
// Scaleform::GFx::AS3::Classes::fl_geom::Point::`scalar deleting destructor'
namespace f4m_1423c8920 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_geom_Point_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8920

// @f4 0x1423c8950
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point::`scalar deleting destructor'
namespace f4m_1423c8960 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8960(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8960

// @f4 0x1423c8990
// Scaleform::GFx::AS3::Instances::fl_geom::Point::`scalar deleting destructor'
namespace f4m_1423c89a0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void* apThis);

void* fl_geom_Point_scalar_deleting_destructor_3(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c89a0

// @f4 0x1423c89d0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Rectangle::`scalar deleting destructor'
namespace f4m_1423c89e0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_geom_Rectangle_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c89e0

// @f4 0x1423c8a40
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle::`scalar deleting destructor'
namespace f4m_1423c8a50 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8a50(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8a50

// @f4 0x1423c8a80
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::`scalar deleting destructor'
namespace f4m_1423c8a90 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void* apThis);

void* fl_geom_Rectangle_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8a90

// @f4 0x1423c8ac0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Transform::`scalar deleting destructor'
namespace f4m_1423c8ad0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_geom_Transform_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8ad0

// @f4 0x1423c8b30
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform::`scalar deleting destructor'
namespace f4m_1423c8b40 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8b40(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8b40

// @f4 0x1423c8b70
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::`scalar deleting destructor'
namespace f4m_1423c8b80 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void* apThis);

void* fl_geom_Transform_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8b80

// @f4 0x1423c8bb0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Vector3D::`scalar deleting destructor'
namespace f4m_1423c8bc0 {
// Reference-counted pool entry: the low 22 bits of refCount hold the count.
struct PoolEntry {
    void* vtable;
    PoolEntry* next;
    void* data;
    uint64_t hash;
    uint32_t refCount;
};

// Heap interface reached through the global memory manager.
struct ScrapHeap {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Deallocate(void* block);
};

struct FUN_1423c8bc0_Owner {
    uint8_t base[0xc8];
    PoolEntry* entry;
};

extern ScrapHeap* Scaleform_Memory_pGlobalHeap;
void AS3_RefCountBaseGC_ReleaseInternal(PoolEntry* entry);
void AS3_Traits_dtor(FUN_1423c8bc0_Owner* object);

// Scalar deleting destructor: drops the entry reference, runs the base destructor and frees the object on request.
FUN_1423c8bc0_Owner* fl_geom_Vector3D_scalar_deleting_destructor(FUN_1423c8bc0_Owner* object, uint32_t flags)
{
    PoolEntry* entry = object->entry;
    if (entry) {
        if ((uintptr_t)entry & 1) {
            object->entry = (PoolEntry*)((uintptr_t)entry - 1);
        } else if (entry->refCount & 0x3fffff) {
            --entry->refCount;
            AS3_RefCountBaseGC_ReleaseInternal(entry);
        }
    }
    AS3_Traits_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Deallocate(object);
    }
    return object;
}
}   // namespace f4m_1423c8bc0

// @f4 0x1423c8c60
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D::`scalar deleting destructor'
namespace f4m_1423c8c70 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423c8c70(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8c70

// @f4 0x1423c8ca0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::`scalar deleting destructor'
namespace f4m_1423c8cb0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void* apThis);

void* fl_geom_Vector3D_scalar_deleting_destructor_3(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8cb0

// @f4 0x1423c9480
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::AS3Constructor   as3_obj_geom_transform.cpp:472
namespace f4m_1423c9490 {
// Does nothing (an empty override or callback).
void fl_geom_Transform_AS3Constructor()
{
}
}   // namespace f4m_1423c9490

// @f4 0x1423cd3b0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::bottomGet   as3_obj_geom_rectangle.cpp:107
namespace f4m_1423cd3c0 {
struct Record_1423cd3c0 { unsigned char unknown[0x40]; double origin; double unknown2[2]; double extent; };

void fl_geom_Rectangle_bottomGet(const Record_1423cd3c0* self, double* result)
{
    *result = self->origin + self->extent;
}
}   // namespace f4m_1423cd3c0

// @f4 0x1423cd520
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::bottomSet   as3_obj_geom_rectangle.cpp:113
namespace f4m_1423cd530 {
struct Record_1423cd530 { unsigned char unknown[0x40]; double value; unsigned char gap[16]; double offset; };

void fl_geom_Rectangle_bottomSet(Record_1423cd530* self, void*, double value)
{
    self->value = value - self->offset;
}
}   // namespace f4m_1423cd530

// @f4 0x1423cdab0
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::colorGet   as3_obj_geom_colortransform.cpp:62
namespace f4m_1423cdac0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "color" (property getter of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::colorGet(UInt32& result)
{
    result = (static_cast<uint8_t>(redOffset) << 16) | (static_cast<uint8_t>(greenOffset) << 8) | static_cast<uint8_t>(blueOffset);
}

}
}
}
}
}
}   // namespace f4m_1423cdac0

// @f4 0x1423ce070
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::concat   as3_obj_geom_colortransform.cpp:94
namespace f4m_1423ce080 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void concat(const Value& result, fl_geom::ColorTransform* second);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "concat" (method of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::concat(const Value&, fl_geom::ColorTransform* second)
{
    redOffset += redMultiplier * second->redOffset;
    blueOffset += blueMultiplier * second->blueOffset;
    greenOffset += greenMultiplier * second->greenOffset;
    alphaOffset += alphaMultiplier * second->alphaOffset;
    redMultiplier *= second->redMultiplier;
    greenMultiplier *= second->greenMultiplier;
    blueMultiplier *= second->blueMultiplier;
    alphaMultiplier *= second->alphaMultiplier;
}

}
}
}
}
}
}   // namespace f4m_1423ce080

// @f4 0x1423cea60
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::contains   as3_obj_geom_rectangle.cpp:228
namespace f4m_1423cea70 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423cea70;
struct Object2_1423cea70;

struct Object_1423cea70
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
    double m58; // +0x58
};

struct Object2_1423cea70
{
    unsigned char m0; // +0x0
};


void fl_geom_Rectangle_contains(Object_1423cea70* apArg1, Object2_1423cea70* apArg2, double apArg3, double apArg4)
{
    if ((apArg1->m50 + apArg1->m48) > apArg3)
    {
        if (apArg3 >= apArg1->m50)
        {
            if ((apArg1->m58 + apArg1->m40) > apArg4)
            {
                if (apArg4 >= apArg1->m58)
                {
                    apArg2->m0 = 1;
                    return;
                }
            }
        }
    }
    apArg2->m0 = 0;
}
}   // namespace f4m_1423cea70

// @f4 0x1423cf540
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::determinantGet   as3_obj_geom_matrix3d.cpp:122
namespace f4m_1423cf550 {
struct FUN_1423cf550_Part
{
    uint8_t data[8];
};

double Render_Matrix4x4_GetDeterminant(FUN_1423cf550_Part* part);

// Reasoned: writes the value of the part at 0x40.
struct FUN_1423cf550_Owner
{
    void fl_geom_Matrix3D_determinantGet(double* out);

    uint8_t            unk00[0x40];
    FUN_1423cf550_Part part; // 0x40
};

void FUN_1423cf550_Owner::fl_geom_Matrix3D_determinantGet(double* out)
{
    *out = Render_Matrix4x4_GetDeterminant(&part);
}
}   // namespace f4m_1423cf550

// @f4 0x1423cf560
// Scaleform::GFx::AS3::Classes::fl_geom::Point::distance   as3_obj_geom_point.cpp:230
namespace f4m_1423cf570 {
struct Point_1423cf570
{
    uint8_t unk00[0x40];
    double  x; // 0x40
    double  y; // 0x48
};

struct Object_1423cf570
{
    void fl_geom_Point_distance(double* distance, const Point_1423cf570* a, const Point_1423cf570* b);
};

void Object_1423cf570::fl_geom_Point_distance(double* distance, const Point_1423cf570* a, const Point_1423cf570* b)
{
    double dy = a->y - b->y;
    double dx = a->x - b->x;
    *distance = sqrt(dx * dx + dy * dy);
}
}   // namespace f4m_1423cf570

// @f4 0x1423cf5a0
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::distance   as3_obj_geom_vector3d.cpp:504
namespace f4m_1423cf5b0 {
// Writes the distance between the double-precision positions (+40) of two points to the result.

struct DoublePoint
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	double x;        // 40
	double y;        // 48
	double z;        // 50
};

struct PointMath
{
	void fl_geom_Vector3D_distance(double* a_result, const DoublePoint* a_first, const DoublePoint* a_second);
};

void PointMath::fl_geom_Vector3D_distance(double* a_result, const DoublePoint* a_first, const DoublePoint* a_second)
{
	double dy = a_first->y - a_second->y;
	double dx = a_first->x - a_second->x;
	double dz = a_first->z - a_second->z;
	*a_result = sqrt(dx * dx + dy * dy + dz * dz);
}
}   // namespace f4m_1423cf5b0

// @f4 0x1423cf860
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::fieldOfViewGet   as3_obj_geom_perspectiveprojection.cpp:119
namespace f4m_1423cf870 {
struct Record_1423cf870
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void fl_geom_PerspectiveProjection_fieldOfViewGet(const Record_1423cf870* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423cf870

// @f4 0x1423cf950
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::focalLengthGet   as3_obj_geom_perspectiveprojection.cpp:95
namespace f4m_1423cf960 {
struct Record_1423cf960
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void fl_geom_PerspectiveProjection_focalLengthGet(const Record_1423cf960* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423cf960

// @f4 0x1423cff80
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::inflate   as3_obj_geom_rectangle.cpp:291
namespace f4m_1423cff90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Rectangle
{
public:
    void inflate(const Value& result, double dx, double dy);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double height;
    double width;
    double x;
    double y;
};

// src: STRING "inflate" (method of the ActionScript class flash.geom.Rectangle)
void Rectangle::inflate(const Value&, double dx, double dy)
{
    x -= dx;
    width += dx * 2.0;
    y -= dy;
    height += dy * 2.0;
}

}
}
}
}
}
}   // namespace f4m_1423cff90

// @f4 0x1423d07f0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::leftGet   as3_obj_geom_rectangle.cpp:139
namespace f4m_1423d0800 {
struct Record_1423d0800
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void fl_geom_Rectangle_leftGet(const Record_1423d0800* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d0800

// @f4 0x1423d0800
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::leftSet   as3_obj_geom_rectangle.cpp:145
namespace f4m_1423d0810 {
struct Bounds_1423d0810 { unsigned char unknown[0x48]; double extent; double position; };

void fl_geom_Rectangle_leftSet(Bounds_1423d0810* self, void*, double position)
{
    double old = self->position;
    self->position = position;
    self->extent += old - position;
}
}   // namespace f4m_1423d0810

// @f4 0x1423d0820
// Scaleform::GFx::AS3::Instances::fl_geom::Point::lengthGet   as3_obj_geom_point.cpp:62
namespace f4m_1423d0830 {
// The square root.  src: reasoned name
extern "C" double sqrt(double aValue);

// The measured object.  src: reasoned name
struct Self
{
    char pad000[0x40];
    double m_d40;  // 0x40
    double m_d48;  // 0x48
};

// Reports the length of the two components.
// src: reasoned name
void fl_geom_Point_lengthGet(Self* self, double* out)
{
    *out = sqrt(self->m_d40 * self->m_d40 + self->m_d48 * self->m_d48);
}
}   // namespace f4m_1423d0830

// @f4 0x1423d0850
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::lengthGet   as3_obj_geom_vector3d.cpp:103
namespace f4m_1423d0860 {
extern "C" double sqrt_f(double value);

struct FUN_1423d0860_Struct {
    uint64_t unk00[8];
    double x;
    double y;
    double z;
};

extern "C" void fl_geom_Vector3D_lengthGet(FUN_1423d0860_Struct* self, double* out)
{
    double y = self->y;
    double x = self->x;
    double z = self->z;
    *out = sqrt_f(x * x + y * y + z * z);
}
}   // namespace f4m_1423d0860

// @f4 0x1423d0890
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::lengthSquaredGet   as3_obj_geom_vector3d.cpp:109
namespace f4m_1423d08a0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423d08a0;
struct Object2_1423d08a0;

struct Object_1423d08a0
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
};

struct Object2_1423d08a0
{
    double m0; // +0x0
};


double fl_geom_Vector3D_lengthSquaredGet(Object_1423d08a0* apArg1, Object2_1423d08a0* apArg2)
{
    double value = apArg1->m48 * apArg1->m48;
    apArg2->m0 = ((apArg1->m40 * apArg1->m40) + (apArg1->m48 * apArg1->m48)) + (apArg1->m50 * apArg1->m50);
    return value;
}
}   // namespace f4m_1423d08a0

// @f4 0x1423d1600
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::normalize   as3_obj_geom_vector3d.cpp:297
namespace f4m_1423d1610 {
double sqrt_f(double, double, double);

void fl_geom_Vector3D_normalize(uint64_t arg1, uint64_t arg2)
{
    const double value1 = *reinterpret_cast<const double*>(arg1 + 0x48);
    const double value2 = *reinterpret_cast<const double*>(arg1 + 0x40);
    const double value3 = *reinterpret_cast<const double*>(arg1 + 0x50);
    const double callResult1 = sqrt_f((((value2 * value2) + (value1 * value1)) + (value3 * value3)), (value1 * value1), (value3 * value3));
    *reinterpret_cast<double*>(arg2) = callResult1;
    const double value6 = *reinterpret_cast<const double*>(arg1 + 0x40);
    const double value7 = *reinterpret_cast<const double*>(arg1 + 0x48);
    *reinterpret_cast<double*>(arg1 + 0x40) = (value6 / callResult1);
    const double value9 = *reinterpret_cast<const double*>(arg2);
    const double value10 = *reinterpret_cast<const double*>(arg1 + 0x50);
    *reinterpret_cast<double*>(arg1 + 0x48) = (value7 / value9);
    const double value12 = *reinterpret_cast<const double*>(arg2);
    *reinterpret_cast<double*>(arg1 + 0x50) = (value10 / value12);
    return;
}
}   // namespace f4m_1423d1610

// @f4 0x1423d1680
// Scaleform::GFx::AS3::Instances::fl_geom::Point::offset   as3_obj_geom_point.cpp:116
namespace f4m_1423d1690 {
struct Point_1423d1690 { unsigned char unknown[0x40]; double x, y; };

void fl_geom_Point_offset(Point_1423d1690* self, void*, double dx, double dy)
{
    self->x += dx;
    self->y += dy;
}
}   // namespace f4m_1423d1690

// @f4 0x1423d16a0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::offset   as3_obj_geom_rectangle.cpp:398
namespace f4m_1423d16b0 {
struct Point_1423d16b0 { unsigned char unknown[0x50]; double x, y; };

void fl_geom_Rectangle_offset(Point_1423d16b0* self, void*, double dx, double dy)
{
    self->x += dx;
    self->y += dy;
}
}   // namespace f4m_1423d16b0

// @f4 0x1423d31e0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::project   as3_obj_geom_vector3d.cpp:306
namespace f4m_1423d31f0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423d31f0;

struct Object_1423d31f0
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
    double m58; // +0x58
};


double fl_geom_Vector3D_project(Object_1423d31f0* apArg1)
{
    double value = apArg1->m58;
    double value2 = apArg1->m48 / apArg1->m58;
    apArg1->m40 = apArg1->m40 / apArg1->m58;
    double value3 = apArg1->m50;
    apArg1->m48 = value2;
    apArg1->m50 = value3 / value;
    return value3 / value;
}
}   // namespace f4m_1423d31f0

// @f4 0x1423d3aa0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::rightGet   as3_obj_geom_rectangle.cpp:154
namespace f4m_1423d3ab0 {
struct Record_1423d3ab0 { unsigned char unknown[0x48]; double origin; double extent; };

void fl_geom_Rectangle_rightGet(const Record_1423d3ab0* self, double* result)
{
    *result = self->origin + self->extent;
}
}   // namespace f4m_1423d3ab0

// @f4 0x1423d3ab0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::rightSet   as3_obj_geom_rectangle.cpp:160
namespace f4m_1423d3ac0 {
struct Record_1423d3ac0 { unsigned char unknown[0x48]; double value; double offset; };

void fl_geom_Rectangle_rightSet(Record_1423d3ac0* self, void*, double value)
{
    self->value = value - self->offset;
}
}   // namespace f4m_1423d3ac0

// @f4 0x1423d3ac0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::rotate   as3_obj_geom_matrix.cpp:208
namespace f4m_1423d3ad0 {
// src: reasoned name unknown; kept as the placeholder.
// Applies a transform to the object's 3x2 double matrix through a 2x4 working copy.

struct Matrix2x4_1423d3ad0
{
    double m[2][4];
};

void Render_Matrix2x4_AppendRotation(Matrix2x4_1423d3ad0* matrix, double amount);

struct Object1423d3ad0
{
    uint8_t unk00[0x40];
    double m[3][2];

    void fl_geom_Matrix_rotate(void* unused, double amount);
};

void Object1423d3ad0::fl_geom_Matrix_rotate(void* unused, double amount)
{
    Matrix2x4_1423d3ad0 work;
    work.m[0][0] = m[0][0];
    work.m[0][1] = m[1][0];
    work.m[0][2] = 0.0;
    work.m[0][3] = m[2][0];
    work.m[1][0] = m[0][1];
    work.m[1][1] = m[1][1];
    work.m[1][2] = 0.0;
    work.m[1][3] = m[2][1];
    Render_Matrix2x4_AppendRotation(&work, amount);
    m[0][0] = work.m[0][0];
    m[0][1] = work.m[1][0];
    m[1][0] = work.m[0][1];
    m[1][1] = work.m[1][1];
    m[2][0] = work.m[0][3];
    m[2][1] = work.m[1][3];
}
}   // namespace f4m_1423d3ad0

// @f4 0x1423d3c20
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::setEmpty   as3_obj_geom_rectangle.cpp:418
namespace f4m_1423d3c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_geom_Rectangle_setEmpty()
{
}
}   // namespace f4m_1423d3c30

// @f4 0x1423d5fb0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::topGet   as3_obj_geom_rectangle.cpp:186
namespace f4m_1423d5fc0 {
struct Record_1423d5fc0
{
    unsigned char unknown[0x58];
    unsigned __int64 value;
};

void fl_geom_Rectangle_topGet(const Record_1423d5fc0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d5fc0

// @f4 0x1423d6130
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::topSet   as3_obj_geom_rectangle.cpp:192
namespace f4m_1423d6140 {
struct Bounds_1423d6140 { unsigned char unknown[0x40]; double extent; double unknown2[2]; double position; };

void fl_geom_Rectangle_topSet(Bounds_1423d6140* self, void*, double position)
{
    double old = self->position;
    self->position = position;
    self->extent += old - position;
}
}   // namespace f4m_1423d6140

// @f4 0x1423d7290
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::wGet   as3_obj_geom_vector3d.cpp:161
namespace f4m_1423d72a0 {
struct Record_1423d72a0
{
    unsigned char unknown[0x58];
    unsigned __int64 value;
};

void fl_geom_Vector3D_wGet(const Record_1423d72a0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72a0

// @f4 0x1423d72a0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::wSet   as3_obj_geom_vector3d.cpp:154
namespace f4m_1423d72b0 {
struct Record_1423d72b0
{
    unsigned char unknown[0x58];
    double value;
};

void fl_geom_Vector3D_wSet(Record_1423d72b0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72b0

// @f4 0x1423d72b0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::xGet   as3_obj_geom_vector3d.cpp:122
namespace f4m_1423d72c0 {
struct Record_1423d72c0
{
    unsigned char unknown[0x40];
    unsigned __int64 value;
};

void fl_geom_Vector3D_xGet(const Record_1423d72c0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72c0

// @f4 0x1423d72c0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::xSet   as3_obj_geom_vector3d.cpp:115
namespace f4m_1423d72d0 {
struct Record_1423d72d0
{
    unsigned char unknown[0x40];
    double value;
};

void fl_geom_Vector3D_xSet(Record_1423d72d0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72d0

// @f4 0x1423d72d0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::yGet   as3_obj_geom_vector3d.cpp:135
namespace f4m_1423d72e0 {
struct Record_1423d72e0
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void fl_geom_Vector3D_yGet(const Record_1423d72e0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72e0

// @f4 0x1423d72e0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::ySet   as3_obj_geom_vector3d.cpp:128
namespace f4m_1423d72f0 {
struct Record_1423d72f0
{
    unsigned char unknown[0x48];
    double value;
};

void fl_geom_Vector3D_ySet(Record_1423d72f0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72f0

// @f4 0x1423d72f0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::zGet   as3_obj_geom_vector3d.cpp:148
namespace f4m_1423d7300 {
struct Record_1423d7300
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void fl_geom_Vector3D_zGet(const Record_1423d7300* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d7300

// @f4 0x1423d7300
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::zSet   as3_obj_geom_vector3d.cpp:141
namespace f4m_1423d7310 {
struct Record_1423d7310
{
    unsigned char unknown[0x50];
    double value;
};

void fl_geom_Vector3D_zSet(Record_1423d7310* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d7310
