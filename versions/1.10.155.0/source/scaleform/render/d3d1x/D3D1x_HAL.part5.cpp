#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214d070
// Scaleform::Render::Color::GetRGBAFloat   render_color.h:517
namespace f4m_14214d080 {
extern void Render_Color_GetRGBAFloat(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Render_Color_GetRGBAFloat_2(uint64_t argument1,int64_t argument2)
{
  Render_Color_GetRGBAFloat((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument2 + 4), (uint64_t)(argument2 + 8), (uint64_t)(argument2 + 0xc));
  return;
}
}   // namespace f4m_14214d080

// @f4 0x14214d100
// Scaleform::Render::HAL::GetRQCacheInterface   render_hal.h:617
namespace f4m_14214d110 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};


void* Render_HAL_GetRQCacheInterface(Object* apArg1)
{
    return &apArg1->mb0;
}
}   // namespace f4m_14214d110

// @f4 0x14214d110
// Scaleform::Render::HAL::GetRQProcessor   render_hal.h:618
namespace f4m_14214d120 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};


void* Render_HAL_GetRQProcessor(Object* apArg1)
{
    return &apArg1->ma8;
}
}   // namespace f4m_14214d120

// @f4 0x14214d120
// Scaleform::Ptr<ID3D11DepthStencilView>::GetRawRef   sf_refcount.h:527
namespace f4m_14214d130 {
struct ID3D11View
{
    void* pVTable;
};

struct ID3D11RenderTargetView : ID3D11View
{
};

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pObject;
    T*& GetRawRef();
};

template <class T>
T*& Ptr<T>::GetRawRef()
{
    return pObject;
}

template class Ptr<ID3D11RenderTargetView>;
}

// src: PC_PDB_2019 0x14214d130
}   // namespace f4m_14214d130

// @f4 0x14214d130
// Scaleform::Ptr<ID3D11Query>::GetRawRef   sf_refcount.h:527
namespace f4m_14214d140 {
struct ID3D11Query;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    T*& GetRawRef();
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214d140
ID3D11Query*& Scaleform::Ptr<ID3D11Query>::GetRawRef()
{
    return pObject;
}
}   // namespace f4m_14214d140

// @f4 0x14214d140
// Scaleform::Ptr<ID3D11RenderTargetView>::GetRawRef   sf_refcount.h:527
namespace f4m_14214d150 {
struct ID3D11Resource;
struct ID3D11Texture2D;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;

    // src: PC_PDB_2019 0x14214d150
    T*& GetRawRef()
    {
        return pObject;
    }
};

} // namespace Scaleform

template class Scaleform::Ptr<ID3D11Texture2D>;
}   // namespace f4m_14214d150

// @f4 0x14214d150
// Scaleform::Ptr<ID3D11Texture2D>::GetRawRef   sf_refcount.h:527
namespace f4m_14214d160 {
// Minimal stand-ins for the Direct3D types; only the pointer's shape matters here.
struct ID3D11Resource {};
struct ID3D11Texture2D : ID3D11Resource {};

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;  // offset 0

    T*& Scaleform_Ptr_GetRawRef()  // src: PC_PDB_2019 0x14214d160
    {
        return pObject;
    }
};

}  // namespace Scaleform

template class Scaleform::Ptr<ID3D11Texture2D>;
}   // namespace f4m_14214d160

// @f4 0x14214d160
// Scaleform::Render::RenderTarget::GetRect   render_buffer.h:174
namespace f4m_14214d170 {
struct Obj_14214d170
{
    char pad[48];
    char f;
};

void* Render_RenderTarget_GetRect(Obj_14214d170* p)
{
    return &p->f;
}
}   // namespace f4m_14214d170

// @f4 0x14214d170
// Scaleform::Render::Color::GetRed   render_color.h:244
namespace f4m_14214d180 {
struct Obj_14214d180
{
    char pad[2];
    unsigned char f;
    unsigned char Render_Color_GetRed();
};

unsigned char Obj_14214d180::Render_Color_GetRed()
{
    return f;
}
}   // namespace f4m_14214d180

// @f4 0x14214d180
// Scaleform::RefCountImplCore::GetRefCount   sf_refcount.h:87
namespace f4m_14214d190 {
// src: PC_PDB_2019 0x14214d190
namespace Scaleform {
class RefCountImplCore {
public:
    int GetRefCount() const;
};
}

int Scaleform::RefCountImplCore::GetRefCount() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x8);
}
}   // namespace f4m_14214d190

// @f4 0x14214d190
// Scaleform::Render::HAL::GetRenderBufferManager   render_hal.h:348
namespace f4m_14214d1a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};


void* Render_HAL_GetRenderBufferManager(Object* apArg1)
{
    return apArg1->ma0;
}
}   // namespace f4m_14214d1a0

// @f4 0x14214d1a0
// Scaleform::Render::D3D1x::HAL::GetRenderSync   d3d1x_hal.h:190
namespace f4m_14214d1b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x388c8];
    unsigned char m388c8; // +0x388c8
};


void* D3D1x_HAL_GetRenderSync(Object* apArg1)
{
    return &apArg1->m388c8;
}
}   // namespace f4m_14214d1b0

// @f4 0x14214d1b0
// Scaleform::Render::HAL::GetRenderSync   render_hal.h:622
namespace f4m_14214d1c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_HAL_GetRenderSync();
};

int BGSActionData::Render_HAL_GetRenderSync() {
    return 0;
}
}   // namespace f4m_14214d1c0

// @f4 0x14214d1c0
// Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc,Scaleform::Render::D3D1x::VertexShaderDesc,Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderInterface,Scale   render_shader.h:366
namespace f4m_14214d1d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_StaticShaderManager_GetShaderVersion();
};

int BGSActionData::Render_StaticShaderManager_GetShaderVersion() {
    return 0;
}
}   // namespace f4m_14214d1d0

// @f4 0x14214d1d0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> > >::GetSize   sf_array.h:451
namespace f4m_14214d1e0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize()
{
    return form;
}
}   // namespace f4m_14214d1e0

// @f4 0x14214d1e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord,Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_14214d1f0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_2()
{
    return form;
}
}   // namespace f4m_14214d1f0

// @f4 0x14214d1f0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry,Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_14214d200 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_3()
{
    return form;
}
}   // namespace f4m_14214d200

// @f4 0x14214d200
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> > >::GetSize   sf_array.h:451
namespace f4m_14214d210 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_4();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_4()
{
    return form;
}
}   // namespace f4m_14214d210

// @f4 0x14214d210
// Scaleform::Render::StrideArray<Scaleform::Render::MatrixPoolImpl::HMatrix>::GetSize   render_containers.h:1490
namespace f4m_14214d220 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Render_StrideArray_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Render_StrideArray_GetSize()
{
    return form;
}
}   // namespace f4m_14214d220

// @f4 0x14214d220
// Scaleform::Render::RenderTarget::GetSize   render_buffer.h:188
namespace f4m_14214d230 {
int * Render_RenderTarget_GetSize(int64_t argument1,int *argument2)
{
  *argument2 = *(int *)(argument1 + 0x38) - *(int *)(argument1 + 0x30);
  argument2[1] = *(int *)(argument1 + 0x3c) - *(int *)(argument1 + 0x34);
  return argument2;
}
}   // namespace f4m_14214d230

// @f4 0x14214d240
// Scaleform::Render::PrimitiveFill::GetSolidColor   render_primitive.h:678
namespace f4m_14214d250 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    int m0; // +0x0
};


Object2* Render_PrimitiveFill_GetSolidColor(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m14;
    return apArg2;
}
}   // namespace f4m_14214d250

// @f4 0x14214d250
// Scaleform::Render::RenderTarget::GetStatus   render_buffer.h:196
namespace f4m_14214d260 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Render_RenderTarget_GetStatus()
{
    return 3;
}
}   // namespace f4m_14214d260

// @f4 0x14214d260
// Scaleform::Render::DepthStencilBuffer::GetSurface   render_buffer.h:241
namespace f4m_14214d270 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_DepthStencilBuffer_GetSurface();
};

int BGSActionData::Render_DepthStencilBuffer_GetSurface() {
    return 0;
}
}   // namespace f4m_14214d270

// @f4 0x14214d270
// Scaleform::Render::PrimitiveFill::GetTexture   render_primitive.h:679
namespace f4m_14214d280 {
namespace Scaleform { namespace Render {

class Texture;
class VertexFormat;
class PrimitiveFillManager;

struct PrimitiveFillData
{
    unsigned int        Type;
    const VertexFormat* pFormat;
    Texture*            Textures[2];
    unsigned int        FillModes[2];
};

class PrimitiveFill
{
public:
    Texture* GetTexture(unsigned int index) const;

    void*                 RefCountBaseVtable;  // RefCountBaseNTS base: vtable + count
    int                   RefCount;
    const PrimitiveFillData Data;
    PrimitiveFillManager* pManager;
};

// src: PC_PDB_2019 0x14214d280
// Returns texture slot index of the fill.
Texture* PrimitiveFill::GetTexture(unsigned int index) const
{
    return Data.Textures[index];
}

} }
}   // namespace f4m_14214d280

// @f4 0x14214d280
// Scaleform::Render::RenderTarget::GetTexture   render_buffer.h:192
namespace f4m_14214d290 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Render_RenderTarget_GetTexture();
};

int BGSActionData::Render_RenderTarget_GetTexture() {
    return 0;
}
}   // namespace f4m_14214d290

// @f4 0x14214d290
// Scaleform::Render::PrimitiveFill::GetTextureCount   render_primitive.h:682
namespace f4m_14214d2a0 {
// src: PC_PDB_2019 0x14214d2a0
namespace Scaleform { namespace Render {

struct PrimitiveFillData
{
    int Type;
};

class PrimitiveFill
{
public:
    unsigned int unk00, unk04, unk08, unk0c;
    const PrimitiveFillData Data;
    unsigned char GetTextureCount() const;
};

}}

unsigned char Scaleform::Render::PrimitiveFill::GetTextureCount() const
{
    unsigned char count = 0;
    if (Data.Type >= 5)
        count = (Data.Type - 9 <= 1u) + 1;
    return count;
}
}   // namespace f4m_14214d2a0

// @f4 0x14214d2b0
// Scaleform::Render::PrimitiveFillData::GetTextureCount   render_primitive.h:558
namespace f4m_14214d2c0 {
// src: PC_PDB_2019 0x14214d2c0

namespace Scaleform
{
namespace Render
{
class PrimitiveFillData
{
public:
    unsigned char GetTextureCount() const;

private:
    // The primitive fill kinds are not described by the shared headers; 9 and 10
    // are the two-texture fills, 5 and up the single-texture ones.
    int m_type;
};
}
}

unsigned char Scaleform::Render::PrimitiveFillData::GetTextureCount() const
{
    if (m_type >= 5)
    {
        return (unsigned char)((m_type == 9 || m_type == 10) ? 2 : 1);
    }
    return 0;
}
}   // namespace f4m_14214d2c0

// @f4 0x14214d2d0
// Scaleform::Render::D3D1x::HAL::GetTextureManager   d3d1x_hal.h:176
namespace f4m_14214d2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x389b8];
    void* m389b8; // +0x389b8
};


void* D3D1x_HAL_GetTextureManager(Object* apArg1)
{
    return apArg1->m389b8;
}
}   // namespace f4m_14214d2e0

// @f4 0x14214d2e0
// Scaleform::Render::D3D1x::HALInitParams::GetTextureManager   d3d1x_hal.h:58
namespace f4m_14214d2f0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* D3D1x_HALInitParams_GetTextureManager();
};

void* Unk142596440::D3D1x_HALInitParams_GetTextureManager() {
    return unk18;
}
}   // namespace f4m_14214d2f0

// @f4 0x14214d2f0
// Scaleform::Render::MatrixPoolImpl::HMatrix::GetTextureMatrix   render_matrixpool.h:367
namespace f4m_14214d300 {
extern const unsigned char MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];
extern const unsigned char Render_Matrix2x4_Identity[];

struct EntryHandle_14214d300 { char unk00[0xf]; unsigned char flags; unsigned char Get() const { return flags; } };
struct HMatrix_14214d300 { EntryHandle_14214d300** pHandle; const char* MatrixPoolImpl_HMatrix_GetTextureMatrix(unsigned int index) const; };

// src: PC_PDB_2019 0x14214d300
const char* HMatrix_14214d300::MatrixPoolImpl_HMatrix_GetTextureMatrix(unsigned int index) const
{
    int bit = (int)index + 1;
    if (!((*pHandle)->flags & (1 << bit)))
        return (const char*)Render_Matrix2x4_Identity;
    EntryHandle_14214d300* h = *pHandle;
    return (const char*)h + 0x10 + (MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[(h->flags & 0xf) * 5 + bit] << 4);
}
}   // namespace f4m_14214d300

// @f4 0x14214d340
// Scaleform::Render::PrimitiveFill::GetTextureMatrixCount   render_primitive.h:683
namespace f4m_14214d350 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render {

struct PrimitiveFillData
{
    uint32_t unknown000;
    uint8_t unknown004[0x24];
};

struct PrimitiveFill
{
    uint8_t unknown000[0x10];
    PrimitiveFillData Data;
    uint8_t unknown038[0x8];
};

}}

unsigned char Render_PrimitiveFill_GetTextureMatrixCount(const Scaleform::Render::PrimitiveFill* object)
{
    uint32_t kind = object->Data.unknown000;
    if (kind - 5 <= 5)
    {
        if (kind - 9 <= 1)
            return 2;
        return 1;
    }
    return 0;
}
}   // namespace f4m_14214d350

// @f4 0x14214d360
// Scaleform::Render::PrimitiveFillData::GetTextureMatrixCount   render_primitive.h:565
namespace f4m_14214d370 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace Render
{
struct PrimitiveFillData
{
    uint32_t Type;
    uint8_t unknown004[0x1c];
};
}
}

unsigned char Render_PrimitiveFillData_GetTextureMatrixCount(const Scaleform::Render::PrimitiveFillData* object)
{
    uint32_t type = object->Type;
    if (type - 5 <= 5)
    {
        uint32_t value = type + 0xfffffff7;
        return (value <= 1 ? 1 : 0) + 1;
    }
    return 0;
}
}   // namespace f4m_14214d370

// @f4 0x14214d380
// Scaleform::Render::MatrixPoolImpl::DataHeader::GetTextureMatrixPtr   render_matrixpool.h:243
namespace f4m_14214d390 {
extern uint8_t MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

int64_t MatrixPoolImpl_DataHeader_GetTextureMatrixPtr(int64_t argument1,int argument2)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable)
                           [(uint64_t)(*(uint8_t *)(argument1 + 0xf) & 0xf) * 5 + (int64_t)argument2] <<
              4) + 0x10 + argument1;
}
}   // namespace f4m_14214d390

// @f4 0x14214d3b0
// Scaleform::Render::MatrixPoolImpl::EntryHandle::GetTextureMatrixPtr   render_matrixpool.h:273
namespace f4m_14214d3c0 {
extern uint8_t MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

int64_t MatrixPoolImpl_EntryHandle_GetTextureMatrixPtr(int64_t *argument1,int argument2)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable)
                           [(uint64_t)(*(uint8_t *)(*argument1 + 0xf) & 0xf) * 5 + (int64_t)argument2] <<
              4) + 0x10 + *argument1;
}
}   // namespace f4m_14214d3c0

// @f4 0x14214d3e0
// Scaleform::Render::Texture::GetTextureStageCount   render_image.h:880
namespace f4m_14214d3f0 {
struct Record_14214d3f0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned int unk38;
    unsigned char unk3c;
    unsigned char value;
};
unsigned char Render_Texture_GetTextureStageCount(const Record_14214d3f0* record)
{
    return record->value;
}
}   // namespace f4m_14214d3f0
