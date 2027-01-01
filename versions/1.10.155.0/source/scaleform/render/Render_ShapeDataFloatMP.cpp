#include "f4_common.h"
#include <math.h>
#include <new>

// @f4 0x1423ffab0
// Scaleform::Render::ShapeDataFloatMP::~ShapeDataFloatMP
namespace f4m_1423ffac0 {
struct Object;

struct Object
{
	char pad00[0x88];
	unsigned __int64 u88;
};

void Scaleform_RefCountImpl_Release(unsigned __int64);
void Render_ShapeMeshProvider_dtor(Object*);

void Render_ShapeDataFloatMP_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u88;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	Render_ShapeMeshProvider_dtor(apThis);
}
}   // namespace f4m_1423ffac0

// @f4 0x1423ffae0
// Scaleform::Ptr<Scaleform::Render::ShapeDataFloat>::operator=   sf_refcount.h:462
namespace f4m_1423ffaf0 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_1423ffaf0

// @f4 0x1423ffb30
// Scaleform::Render::ShapeDataFloatMP::`scalar deleting destructor'
namespace f4m_1423ffb40 {
struct Target;

extern "C" {
void Scaleform_RefCountImpl_Release(void* obj);
void Render_ShapeMeshProvider_dtor(Target* obj);
struct DispatchTable;
struct GlobalObject;
extern GlobalObject* Scaleform_Memory_pGlobalHeap;
}

// The object whose lifetime this routine manages.
struct Target {
    char reserved[0x88];
    void* child;
};

// First word of the singleton is a dispatch table; slot 12 releases a target.
struct DispatchTable {
    void* reserved[12];
    void (*release)(void* self, Target* target);
};

struct GlobalObject {
    DispatchTable* table;
};

Target* Render_ShapeDataFloatMP_scalar_deleting_destructor(Target* self, int flags) {
    void* child = self->child;
    if (child)
        Scaleform_RefCountImpl_Release(child);
    Render_ShapeMeshProvider_dtor(self);
    if (flags & 1) {
        GlobalObject* manager = Scaleform_Memory_pGlobalHeap;
        manager->table->release(manager, self);
    }
    return self;
}
}   // namespace f4m_1423ffb40

// @f4 0x1423ffb80
// Scaleform::Render::ShapeDataFloatMP::CountLayers   render_shapedatafloatmp.cpp:28
namespace f4m_1423ffb90 {
struct Object;

struct Object
{
	char pad00[0x88];
	unsigned __int64 u88;
};

void Render_ShapeDataFloatTempl_EndShape(unsigned __int64);
void Render_ShapeMeshProvider_AttachShape(Object*, unsigned __int64, unsigned int);

void Render_ShapeDataFloatMP_CountLayers(Object* apThis)
{
	Render_ShapeDataFloatTempl_EndShape(apThis->u88);
	Render_ShapeMeshProvider_AttachShape(apThis, apThis->u88, 0);
}
}   // namespace f4m_1423ffb90

// @f4 0x142b365e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b365f0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b365f0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b365f0
