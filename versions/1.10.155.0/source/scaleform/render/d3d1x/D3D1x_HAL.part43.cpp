#include "f4_common.h"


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
