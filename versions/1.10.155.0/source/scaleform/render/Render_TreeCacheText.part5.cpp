#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x142457360
// Scaleform::Render::TreeCacheText::TreeCacheText   render_treecachetext.cpp:34
namespace f4m_142457370 {
struct Object_142457370 {
    void* vtable;                 
    uint8_t unk08[0x20];          
    void* owner;                  
    uint8_t unk30[0x88];          
    uint64_t unk_b8;              
    uint8_t unk_c0[0x10];         
};

struct Owner_142457370 {
    uint8_t unk00[0xdd8];
    void* field_dd8;
};

struct Temp_142457370 {
    void* unk00;
    void* unk08;
};

extern uint8_t DAT_143029ed0;

void* Render_SortKey_ctor(Temp_142457370* temp, int zero, uint8_t flag);
void Render_TreeCacheMeshBase_ctor(Object_142457370* object, void* arg, void* temp, void* r9, uint32_t size);
void Render_TextMeshProvider_ctor(void* dest, void* src);

Object_142457370* Render_TreeCacheText_ctor(Object_142457370* object, void* arg, void* r8, uint32_t flags)
{
    Temp_142457370 temp;
    uint8_t flag = (uint8_t)((flags >> 9) & 1);
    void* result = Render_SortKey_ctor(&temp, 0, flag);

    Render_TreeCacheMeshBase_ctor(object, arg, result, r8, flags);

    void* tempObj = temp.unk00;
    void* tempArg = temp.unk08;
    void** vtable = *(void***)tempObj;
    ((void (*)(void*, void*))vtable[2])(tempObj, tempArg);

    Owner_142457370* owner = (Owner_142457370*)object->owner;
    object->vtable = &DAT_143029ed0;
    object->unk_b8 = 0;
    void* src = owner->field_dd8;
    Render_TextMeshProvider_ctor(&object->unk_c0, src);

    return object;
}
}   // namespace f4m_142457370

// @f4 0x142457410
// Scaleform::Render::TreeCacheText::~TreeCacheText   render_treecachetext.cpp:38
namespace f4m_142457420 {
struct Memberc0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xb8];
	Memberc0 kc0;
};
extern void* DAT_143029ed0[];
void Render_TextMeshProvider_dtor(void* apThis);
void Render_TreeCacheMeshBase_dtor(Object* apThis);

void Render_TreeCacheText_dtor(Object* apThis)
{
	apThis->pVtable = DAT_143029ed0;
	Render_TextMeshProvider_dtor(&apThis->kc0);
	Render_TreeCacheMeshBase_dtor(apThis);
}
}   // namespace f4m_142457420

// @f4 0x142457460
// Scaleform::Render::TreeCacheText::`scalar deleting destructor'
namespace f4m_142457470 {
extern "C" void* DAT_143029ed0;
extern "C" void Render_TextMeshProvider_dtor(void* self);
extern "C" void Render_TreeCacheMeshBase_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_142457470 {
    void* vtable;
    uint8_t unk08[0xb8];
    void* fieldC0;
};

extern "C" Cls_142457470* Render_TreeCacheText_scalar_deleting_destructor(Cls_142457470* self, uint32_t flags)
{
    self->vtable = &DAT_143029ed0;
    Render_TextMeshProvider_dtor(&self->fieldC0);
    Render_TreeCacheMeshBase_dtor(self);
    if (flags & 1) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(obj, self);
    }
    return self;
}
}   // namespace f4m_142457470

// @f4 0x142457820
// Scaleform::Render::TreeCacheText::GetMeshProvider   render_treecachetext.cpp:271
namespace f4m_142457830 {
// Reasoned: the part at 0xc0 while bit 5 of the flags at 0xe0 is set, else NULL.
struct FUN_142457830_Object
{
    void* Render_TreeCacheText_GetMeshProvider();
    bool IsBit5() const { return ((flags >> 5) & 1) ? true : false; }

    uint8_t  unk00[0xc0];
    uint8_t  part[0x20]; // 0xc0
    uint32_t flags;      // 0xe0
};

void* FUN_142457830_Object::Render_TreeCacheText_GetMeshProvider()
{
    if (IsBit5())
        return part;
    return NULL;
}
}   // namespace f4m_142457830

// @f4 0x142457850
// Scaleform::Render::TreeCacheText::GetNodeData   render_treecachetext.h:47
namespace f4m_142457860 {
// src: REASONED finds the entry in its owning page and returns its untagged handle.
uintptr_t ReadPageEntryHandleAt20_142457860(const uintptr_t* fields) {
    const uintptr_t entry = fields[4];
    const uintptr_t page = entry & ~uintptr_t(0xfff);
    const uintptr_t* table = *reinterpret_cast<const uintptr_t* const*>(page + 0x28);
    const unsigned index = static_cast<unsigned>((static_cast<intptr_t>(entry - page) - 0x38) / 56);
    return table[static_cast<size_t>(index) + 5] & ~uintptr_t(1);
}
}   // namespace f4m_142457860

// @f4 0x1424578a0
// Scaleform::Render::TreeCacheText::HandleChanges   render_treecachetext.cpp:220
namespace f4m_1424578b0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03(__int64);
};
typedef void (*Callback)(__int64, int, int, __int64);

void Render_TextMeshProvider_Clear(__int64);

void Render_TreeCacheText_HandleChanges(__int64 obj, int value)
{
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value3;
    unsigned int value4;
    unsigned int value5;
    unsigned int value6;
    if ((value & (unsigned int)1024) != 0) {
        ptr = *(__int64*)((char*)obj + 0x98);
        if (ptr != 0) {
            ((VObject*)ptr)->Unk_03(obj + 112);
        }
        Render_TextMeshProvider_Clear(obj + 192);
    }
    if (((unsigned char)(unsigned int)value & 32) != 0) {
        value2 = *(__int64*)((char*)obj + 0x20);
        ptr2 = *(__int64*)((char*)obj + 0x30);
        ptr3 = value2 & -4096;
        value3 = (value2 - ptr3 - 56) / 56;
        if (ptr2 != 0) {
            value4 = (unsigned int)*(unsigned short*)((char*)ptr2 + 0x4a) & 12;
            if (value4 != 12) goto done;
            value5 = value4;
            goto done2;
        }
        value4 = 4;
        done:
        value6 = (unsigned int)*(unsigned short*)((char*)(*(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x28) + (__int64)(unsigned int)value3 * 8 + 40) & -2) + 0xa) & 12;
        value5 = value6 == 0 ? value4 : value6;
        done2:
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x38))(obj, (int)value5, (int)value4, ptr3);
    }
}
}   // namespace f4m_1424578b0

// @f4 0x1424579c0
// Scaleform::Render::TreeCacheText::UpdateChildSubtree   render_treecachetext.cpp:52
namespace f4m_1424579d0 {
namespace Scaleform {
namespace Render {

namespace ContextImpl {
class EntryData {
public:
    uint64_t vptr;
    uint16_t Type;
    uint16_t Flags;
    uint32_t pad0C;

    bool Is3D() const { return (Flags & 0x200) != 0; }
};
} // namespace ContextImpl

class TreeNode {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        uint8_t pad10[128];
    };
};

class TreeCacheNode {
public:
    uint8_t pad08[0x28];
    TreeCacheNode* pParent;
    uint8_t pad38[0x12];
    uint16_t Flags;

    virtual void UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth);
    void updateMaskCache(TreeNode::NodeData const* data, unsigned short depth, bool updateSubtree);
};

class TreeCacheMeshBase : public TreeCacheNode {
public:
    uint8_t pad4C[0x6C];
};

class TreeCacheText : public TreeCacheMeshBase {
public:
    virtual void UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth);
};

// src: PC_PDB_2019 0x1424579d0
void TreeCacheText::UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth) {
    uint16_t oldFlags = Flags;
    unsigned int newFlags = (oldFlags & ~0x40u) | ((pParent->Flags | ((oldFlags & 0x20u) << 1)) & 0xC0u);
    if (data && data->Is3D()) {
        newFlags |= 0x200u;
    }
    if (newFlags != oldFlags) {
        Flags = static_cast<uint16_t>(newFlags);
    }
    if (data) {
        updateMaskCache(data, depth, true);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1424579d0

// @f4 0x142458340
// Scaleform::Render::TreeCacheText::getMatrix4F   render_treecachetext.cpp:277
namespace f4m_142458350 {
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4 {
    T values[3][4];
};

template <class T> class Matrix4x4 {
public:
    void MultiplyMatrix(const Matrix4x4<T>& left, const Matrix3x4<T>& right);
};
}
}

extern "C" const Scaleform::Render::Matrix3x4<float> Render_Matrix3x4_Identity;

struct MatrixLayout {
    unsigned char matrixOffset;
    unsigned char colorTransformOffset;
    unsigned char textureMatrixOffset;
    unsigned char userDataOffset;
    unsigned char size;
};

extern "C" const MatrixLayout DAT_143872fd4[];

namespace Scaleform {
namespace Render {
struct MatrixData {
    unsigned char header[14];
    union {
        unsigned short packedFormat;
        struct {
            unsigned char poolFlags;
            unsigned char format;
        } fields;
    };

    enum {
        OptionalDataMask = 0xF,
        Matrix3DFlag = 0x10,
        OffsetUnit = 16
    };

    const Matrix3x4<float>& GetMatrix() const
    {
        if ((static_cast<unsigned char>(packedFormat >> 8) & Matrix3DFlag) == 0)
            return Render_Matrix3x4_Identity;
        const unsigned char* elements = reinterpret_cast<const unsigned char*>(this + 1);
        return *reinterpret_cast<const Matrix3x4<float>*>(
            elements + DAT_143872fd4[fields.format & OptionalDataMask].matrixOffset * OffsetUnit);
    }
};

struct MatrixHandle {
    const MatrixData* data;
};

class TreeCacheText {
    unsigned char cacheNodeState[0xB0];
    const MatrixHandle* matrix;

protected:
    void getMatrix4F(Matrix4x4<float>* result, const Matrix4x4<float>& view) const;
};

// src: reasoned; combines the view with the cached matrix or the identity transform.
void TreeCacheText::getMatrix4F(Matrix4x4<float>* result, const Matrix4x4<float>& view) const
{
    result->MultiplyMatrix(view, matrix->data->GetMatrix());
}
}
}
}   // namespace f4m_142458350

// @f4 0x142458540
// Scaleform::Render::TreeCacheText::propagateMaskFlag   render_treecachetext.cpp:262
namespace f4m_142458550 {
struct FUN_142458550_Target
{
    uint8_t unk00[0x4a];
    uint16_t value;
};

extern "C" void Render_TreeCacheText_propagateMaskFlag(FUN_142458550_Target* self, uint32_t edx)
{
    uint16_t val = self->value;
    uint32_t r8d = (uint32_t)val & 0xFFFFFFBF;
    r8d |= edx;

    if (r8d != (uint32_t)val)
    {
        self->value = (uint16_t)r8d;
    }
}
}   // namespace f4m_142458550

// @f4 0x142b37fd0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b37fe0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37fe0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37fe0
