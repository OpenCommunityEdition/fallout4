#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214a650
// Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::Destruct   sf_allocator.h:359
namespace f4m_14214a660 {
extern "C" void Scaleform_RefCountImplCore_dtor(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    ~RefCountImplCore() { Scaleform_RefCountImplCore_dtor(this); }

protected:
    void* vftable;
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

class RefCountVImpl {
public:
    void AddRef();
    void Release();

protected:
    void* vftable;
    volatile int RefCount;
};

template <class Base, int Stat> class RefCountBaseStatImpl : public Base {};
template <class T, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {};
template <class T, int Stat> class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> {};

template <class T> class Ptr {
public:
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

protected:
    T* pObject;
};

namespace Render {
class HAL;
class RenderBufferManager;

enum { Stat_Default_Mem = 2, StatRender_Mem = 65 };
enum RenderBufferType : int;
enum StereoDisplay : int;

template <class T> struct Rect {
    T x1, y1, x2, y2;
};

template <class T> struct Size {
    T Width, Height;
};

class Viewport {
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
};

class RenderBuffer {
    class RenderTargetData;

public:
    virtual ~RenderBuffer();
    virtual void AddRef();
    virtual void Release();

private:
    volatile int RefCount;
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    Size<unsigned> BufferSize;
};

class RenderTarget : public RenderBuffer {
    Rect<int> ViewRect;
};

struct StereoParams {
    float DisplayWidthCm;
    float DisplayDiagInches;
    float Distortion;
    float EyeSeparationCm;
};

template <class T> class Matrix2x4 {
    __declspec(align(16)) T M[2][4];
};

template <class T> class Matrix3x4 {
    __declspec(align(16)) T M[3][4];
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];
};

typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

class StereoImplBase : public RefCountBaseV<StereoImplBase, Stat_Default_Mem> {
protected:
    StereoParams S3DParams;
};

class MatrixState : public RefCountBase<MatrixState, StatRender_Mem> {
public:
    Matrix2F View2D;
    Matrix3F View3D;
    Matrix4F Proj3D;
    mutable Matrix4F Proj3DLeft, Proj3DRight;
    Matrix2F User, User3D, Orient2D;
    Matrix4F Orient3D;
    Rect<int> ViewRectOriginal;
    mutable Rect<int> ViewRect;
    mutable Matrix2F UserView;
    mutable Matrix4F UVPO, ViewRectCompensated3D;
    mutable bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;

protected:
    Matrix2F FullViewportMVP;
};

class HAL {
public:
    struct RenderTargetEntry {
        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
        unsigned PushFlags;
        bool StencilChecked;
        bool StencilAvailable;
        bool MultiBitStencil;
        bool DepthBufferAvailable;
    };
};

}

template <class T> struct ConstructorMov {
    static void Destruct(T* value);
};

// src: PC_PDB_2019 0x14214a660
template <>
void ConstructorMov<Render::HAL::RenderTargetEntry>::Destruct(Render::HAL::RenderTargetEntry* value) {
    value->~RenderTargetEntry();
}
}
}   // namespace f4m_14214a660
