#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <d3d11.h>

// @f4 0x14214f6d0
// Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::ResizeNoConstruct   sf_array.h:176
namespace f4m_14214f6e0 {
namespace Scaleform {
    typedef unsigned __int64 UPInt;

    namespace Render { namespace HAL { struct RenderTargetEntry { char data[0x310]; }; } }

    template <class T, int Stat>
    struct AllocatorLH {};

    template <int MinCap, int Gran, int NoShrink>
    struct ArrayConstPolicy {
        UPInt Capacity;
        UPInt GetCapacity() const { return Capacity; }
    };

    template <class T>
    struct ConstructorMov {
        static void DestructArray(T* p, UPInt count);
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase {
        T* Data;
        UPInt Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, UPInt newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    };

    // src: PC_PDB_2019 0x14214f6e0
    template <>
    void ArrayDataBase<Render::HAL::RenderTargetEntry, AllocatorLH<Render::HAL::RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, 1> >::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            ConstructorMov<Render::HAL::RenderTargetEntry>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_14214f6e0

// @f4 0x14214f780
// Scaleform::Render::D3D1x::HAL::RestoreAfterReset   d3d1x_hal.cpp:223
namespace f4m_14214f790 {
struct Node_14214f790
{
    virtual void unk00();
    virtual void unk08(int code);
    uint64_t unk08Data;                  
    Node_14214f790* next;                
};

struct Result_14214f790
{
    uint8_t unk00[0x20];                 
    void* firstValue;                    
    void* secondValue;                   
};

struct Intermediate_14214f790
{
    uint8_t unk00[0x20];                 
    Result_14214f790* result;            
};

struct Holder_14214f790
{
    Intermediate_14214f790* unk00;       
};

struct Manager_14214f790
{
    virtual void unk00() = 0; virtual void unk08() = 0; virtual void unk10() = 0; virtual void unk18() = 0;
    virtual void unk20() = 0; virtual void unk28() = 0; virtual void unk30() = 0; virtual void unk38() = 0;
    virtual void unk40() = 0; virtual void unk48() = 0; virtual void unk50() = 0; virtual void unk58() = 0;
    virtual void unk60() = 0; virtual void unk68() = 0; virtual void unk70() = 0; virtual void unk78() = 0;
    virtual void unk80() = 0; virtual void unk88() = 0; virtual void unk90() = 0; virtual void unk98() = 0;
    virtual void unka0() = 0; virtual void unka8() = 0; virtual void unkb0() = 0; virtual void unkb8() = 0;
    virtual void unkc0() = 0; virtual void unkc8() = 0; virtual void unkd0() = 0; virtual void unkd8() = 0;
    virtual void unke0() = 0; virtual void unke8() = 0; virtual void unkf0() = 0; virtual void unkf8() = 0;
    virtual void unk100() = 0; virtual void unk108() = 0; virtual void unk110() = 0; virtual void unk118() = 0;
    virtual void unk120() = 0; virtual void unk128() = 0; virtual void unk130() = 0; virtual void unk138() = 0;
    virtual void unk140() = 0; virtual void unk148() = 0; virtual void unk150() = 0; virtual void unk158() = 0;
    virtual void unk160() = 0; virtual void unk168() = 0; virtual void unk170() = 0; virtual void unk178() = 0;
    virtual void unk180() = 0; virtual void unk188() = 0; virtual void unk190() = 0; virtual void unk198() = 0;
    virtual void unk1a0() = 0; virtual void unk1a8() = 0; virtual void unk1b0() = 0; virtual void unk1b8() = 0;
    virtual void unk1c0() = 0; virtual void unk1c8() = 0; virtual void unk1d0() = 0; virtual void unk1d8() = 0;
    virtual void unk1e0() = 0; virtual void unk1e8() = 0; virtual void unk1f0() = 0; virtual void unk1f8() = 0;
    virtual void unk200() = 0; virtual void unk208() = 0; virtual void unk210() = 0; virtual void unk218() = 0;
    virtual void unk220() = 0; virtual void unk228() = 0; virtual void unk230() = 0; virtual void unk238() = 0;
    virtual void unk240() = 0; virtual void unk248() = 0; virtual void unk250() = 0; virtual void unk258() = 0;
    virtual void unk260() = 0; virtual void unk268() = 0; virtual void unk270() = 0; virtual void unk278() = 0;
    virtual void unk280() = 0; virtual void unk288() = 0; virtual void unk290() = 0; virtual void unk298() = 0;
    virtual void unk2a0() = 0; virtual void unk2a8() = 0; virtual void unk2b0() = 0; virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8(int code, void** first, void** second) = 0;
};

struct Object_14214f790
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool unk20() = 0;
    uint64_t unk08Data;                  
    uint32_t flags;                      
    uint32_t unk14;                      
    uint64_t marker;                     
    Node_14214f790* head;                
    uint8_t unk28[0x250];                
    Holder_14214f790* holder;            
    uint64_t count;                      
    uint8_t unk288[0x38408];             
    Manager_14214f790* manager;          
};

static inline Node_14214f790* End_14214f790(uint64_t* marker)
{
    return marker ? reinterpret_cast<Node_14214f790*>(marker - 1) : 0;
}

bool D3D1x_HAL_RestoreAfterReset(Object_14214f790* object)
{
    if (!object->unk20())
        return false;

    if (object->flags & 0x2000)
    {
        if (object->count > 0)
        {
            Manager_14214f790* manager = object->manager;
            Holder_14214f790* holder = object->holder;
            void* first;
            void* second;
            manager->unk2c8(1, &first, &second);

            Intermediate_14214f790* intermediate = holder->unk00;
            if (intermediate && first)
            {
                Result_14214f790* result = intermediate->result;
                result->firstValue = first;
                if (second)
                    result->secondValue = second;
            }
        }

        Node_14214f790* node = object->head;
        while (node != End_14214f790(&object->marker))
        {
            Node_14214f790* next = node->next;
            node->unk08(3);
            node = next;
        }

        object->flags &= ~0x2000u;
    }

    return true;
}
}   // namespace f4m_14214f790

// @f4 0x14214f850
// Scaleform::Render::ProfileModifier::SetBatch   render_profiler.h:89
namespace f4m_14214f860 {
// Empty stub: returns immediately without touching any state.
void Render_ProfileModifier_SetBatch() {
}
}   // namespace f4m_14214f860

// @f4 0x14214f860
// Scaleform::Render::ProfileModifier::SetBatch   render_profiler.h:88
namespace f4m_14214f870 {
// Empty stub: returns immediately without touching any state.
void Render_ProfileModifier_SetBatch_2() {
}
}   // namespace f4m_14214f870

// @f4 0x14214f870
// Scaleform::Render::ProfileViews::SetBatch   render_profiler.h:261
namespace f4m_14214f880 {
// Empty stub: returns immediately without touching any state.
void Render_ProfileViews_SetBatch() {
}
}   // namespace f4m_14214f880

// @f4 0x14214f880
// Scaleform::Render::ProfileViews::SetBatch   render_profiler.h:260
namespace f4m_14214f890 {
// Empty stub: returns immediately without touching any state.
void Render_ProfileViews_SetBatch_2() {
}
}   // namespace f4m_14214f890

// @f4 0x14214f890
// Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc,Scaleform::Render::D3D1x::VertexShaderDesc,Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderInterface,Scale   render_shader.h:1265
namespace f4m_14214f8a0 {
extern unsigned char DAT_14657d42c;
namespace Scaleform {
namespace Render {
enum BlendMode { BlendLayer=2, BlendLighten=5, BlendDarken, BlendDifference, BlendOverlay=13, BlendHardLight };
template<class T> class Matrix2x4 { public: T M[2][4]; };
class Texture;
struct VertexFormat;
struct ImageFillMode {
  unsigned char Fill;
  explicit ImageFillMode(unsigned char mode) : Fill(mode) {}
  ImageFillMode(const ImageFillMode &other) : Fill(other.Fill) {}
};
namespace D3D1x {
struct ShaderDesc { enum ShaderType { DefaultShader=0x20000 }; };
struct VertexShaderDesc;
struct Uniform;
struct ShaderPair {
  const void *pVS, *pVDesc, *pFS, *pFDesc;
  const VertexFormat *pVFormat;
};
class Texture;
}
template<class U, class S> class ShaderInterfaceBase {
public:
  float UniformData[1088];
  bool UniformSet[25];
  Texture *Textures[4];
  bool PrimitiveOpen;
  void BeginPrimitive() {
    if (!PrimitiveOpen) {
      PrimitiveOpen=true;
      memset(UniformSet,0,sizeof(UniformSet));
      memset(Textures,0,sizeof(Textures));
    }
  }
  void SetUniform(const S&, unsigned, const float *, unsigned, unsigned, unsigned);
};
namespace D3D1x {
class ShaderInterface : public ShaderInterfaceBase<Uniform,ShaderPair> {
public:
  void *pHal;
  ShaderPair CurShaders;
  bool SetStaticShader(ShaderDesc::ShaderType, const VertexFormat *);
  void SetTexture(ShaderPair, unsigned, Render::Texture *, ImageFillMode, unsigned);
  void Finish(unsigned);
};
}
template<class S, class V, class U, class I, class T> class StaticShaderManager {
public:
  void SetBlendFill(BlendMode mode, const Matrix2x4<float>& mvp, Texture **ptextures, const Matrix2x4<float>* texgen, const VertexFormat *pvf, I *psi);
};
template<class S, class V, class U, class I, class T>
// src: PC_PDB_2019 0x14214f8a0
void StaticShaderManager<S,V,U,I,T>::SetBlendFill(BlendMode mode, const Matrix2x4<float>& mvp, Texture **ptextures, const Matrix2x4<float>* texgen, const VertexFormat *pvf, I *psi) {
  int shader=S::DefaultShader;
  switch(mode) {
  case BlendLayer: shader=0x160001; break;
  case BlendLighten: shader=0x160000; break;
  case BlendDarken: shader=0x160010; break;
  case BlendDifference: shader=0x160002; break;
  case BlendOverlay: shader=0x160008; break;
  case BlendHardLight: shader=0x160004; break;
  default: if (!DAT_14657d42c) DAT_14657d42c=1; break;
  }
  psi->SetStaticShader(static_cast<typename S::ShaderType>(shader),pvf);
  psi->BeginPrimitive();
  const D3D1x::ShaderPair &shaders=psi->CurShaders;
  psi->SetUniform(shaders,12,mvp.M[0],8,0,0);
  psi->SetUniform(shaders,20,texgen[0].M[0],8,0,0);
  psi->SetTexture(shaders,17,ptextures[0],ImageFillMode(1),0);
  if (ptextures[1]) {
    psi->SetUniform(shaders,20,texgen[1].M[0],8,2,0);
    psi->SetTexture(shaders,7,ptextures[1],ImageFillMode(1),0);
  }
  if (ptextures[2]) {
    psi->SetUniform(shaders,20,texgen[2].M[0],8,2,0);
    psi->SetTexture(shaders,0,ptextures[2],ImageFillMode(1),0);
  }
  psi->Finish(1);
}
template class StaticShaderManager<D3D1x::ShaderDesc,D3D1x::VertexShaderDesc,D3D1x::Uniform,D3D1x::ShaderInterface,D3D1x::Texture>;
}
}
}   // namespace f4m_14214f8a0

// @f4 0x14214fb80
// Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderPair>::SetColor   render_shader.h:218
namespace f4m_14214fb90 {
// Scaleform::Render::ShaderInterfaceBase<D3D1x::Uniform,D3D1x::ShaderPair>::SetColor
// src: PC_PDB_2019 0x14214fb90
namespace Scaleform {
namespace Render {

class Color
{
public:
    unsigned char Blue, Green, Red, Alpha;
    Color(const Color& c) : Blue(c.Blue), Green(c.Green), Red(c.Red), Alpha(c.Alpha) {}
    unsigned char GetRed() const { return Red; }
    unsigned char GetGreen() const { return Green; }
    unsigned char GetBlue() const { return Blue; }
    unsigned char GetAlpha() const { return Alpha; }
    void GetRGBAFloat(float* r, float* g, float* b, float* a) const
    {
        const float scale = 1.0f / 255.0f;
        *r = GetRed() * scale;
        *g = GetGreen() * scale;
        *b = GetBlue() * scale;
        *a = GetAlpha() * scale;
    }
};

namespace D3D1x { struct Uniform; struct ShaderPair; }

struct ShaderInterface_14214fb90
{
    void Render_ShaderInterfaceBase_SetUniform(const D3D1x::ShaderPair& sd, unsigned int var, const float* v, unsigned int n, unsigned int index, unsigned int batch); // SetUniform
    void Render_ShaderInterfaceBase_SetColor(const D3D1x::ShaderPair& sd, unsigned int var, Color c, unsigned int index, unsigned int batch);
};

void ShaderInterface_14214fb90::Render_ShaderInterfaceBase_SetColor(const D3D1x::ShaderPair& sd, unsigned int var, Color c, unsigned int index, unsigned int batch)
{
    float rgba[4];
    c.GetRGBAFloat(&rgba[0], &rgba[1], &rgba[2], &rgba[3]);
    Render_ShaderInterfaceBase_SetUniform(sd, var, rgba, 4, index, batch);
}

}
}
}   // namespace f4m_14214fb90

// @f4 0x14214fc10
// Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderPair>::SetCxform   render_shader.h:252
namespace f4m_14214fc20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Render_ShaderInterfaceBase_SetUniform(void*, void*, int, void*, int, int, int);

void Render_ShaderInterfaceBase_SetCxform(void* apArg1, void* apArg2, Object* apArg3, int apArg4, int apArg5)
{
    Render_ShaderInterfaceBase_SetUniform(apArg1, apArg2, 5, apArg3, 4, apArg4, apArg5);
    Render_ShaderInterfaceBase_SetUniform(apArg1, apArg2, 4, &apArg3->m10, 4, apArg4, apArg5);
}
}   // namespace f4m_14214fc20

// @f4 0x14214fca0
// Scaleform::Render::D3D1x::FenceWrapperList::SetDevice   d3d1x_sync.h:118
namespace f4m_14214fcb0 {
struct Object_14214fcb0;
struct Object2_14214fcb0;
struct Object3_14214fcb0;
struct Object4_14214fcb0;
struct Object5_14214fcb0;

struct Object_14214fcb0
{
    virtual void unk0();
    virtual void unk8(Object_14214fcb0*, void*);
};

struct Object2_14214fcb0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    uint8_t pad8[0x18];
    union {
        struct {
            Object3_14214fcb0* m20; 
            Object5_14214fcb0* m28; 
        };
        void* slots[2];
    };
};

struct Object3_14214fcb0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
};

struct Object4_14214fcb0
{
    virtual void unk0();
    virtual void unk8();
};

struct Object5_14214fcb0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
};


void D3D1x_FenceWrapperList_SetDevice(Object2_14214fcb0* apArg1, Object_14214fcb0* apArg2, Object4_14214fcb0* apArg3)
{
    if (apArg2 != 0)
    {
        apArg2->unk8(apArg2, apArg3);
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->unk10();
    }
    apArg1->m20 = (Object3_14214fcb0*)apArg2;
    if (apArg3 != 0)
    {
        apArg3->unk8();
    }
    if (apArg1->m28 != 0)
    {
        apArg1->m28->unk10();
    }
    apArg1->slots[1] = apArg3;
    if (apArg1->m20 != 0 && apArg3 != 0)
    {
        apArg1->unk8();
        return;
    }
    apArg1->unk10();
}
}   // namespace f4m_14214fcb0

// @f4 0x14214fd40
// Scaleform::Render::D3D1x::RenderSync::SetDevice   d3d1x_sync.h:144
namespace f4m_14214fd50 {
namespace Scaleform {
namespace Render {
class RenderSync {
protected:
    void ReleaseOutstandingFrames();

private:
    unsigned char FrameState[0xb0];
};

namespace D3D1x {
class FenceWrapperList {
public:
    void SetDevice(ID3D11Device* device, ID3D11DeviceContext* context);
};

template <class T> class DevicePtr {
public:
    DevicePtr& operator=(T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }

private:
    T* pObject;
};

class RenderSync : public Render::RenderSync {
public:
    bool SetDevice(ID3D11Device* device, ID3D11DeviceContext* context);

private:
    DevicePtr<ID3D11Device> pDevice;
    DevicePtr<ID3D11DeviceContext> pDeviceContext;
    FenceWrapperList Fences;
};

// src: PC_PDB_2019 0x14214fd50
bool RenderSync::SetDevice(ID3D11Device* device, ID3D11DeviceContext* context)
{
    if (device && context) {
        D3D11_QUERY_DESC desc = {};
        desc.Query = D3D11_QUERY_EVENT;
        ID3D11Query* query = nullptr;
        const HRESULT result = device->CreateQuery(&desc, &query);
        if (query) {
            query->Release();
            pDevice = device;
            pDeviceContext = context;
        }
        if (FAILED(result))
            return false;
    } else {
        pDevice = nullptr;
        pDeviceContext = nullptr;
        ReleaseOutstandingFrames();
    }
    Fences.SetDevice(device, context);
    return true;
}
}
}
}
}   // namespace f4m_14214fd50

// @f4 0x14214fe60
// Scaleform::Render::HAL::SetDisplayPass   render_hal.h:400
namespace f4m_14214fe70 {
struct Obj_14214fe70
{
    char pad[20];
    int f;
    void Render_HAL_SetDisplayPass(int v);
};

void Obj_14214fe70::Render_HAL_SetDisplayPass(int v)
{
    f = v;
}
}   // namespace f4m_14214fe70

// @f4 0x14214fe70
// Scaleform::Render::ProfileViews::SetDrawMode   render_profiler.h:247
namespace f4m_14214fe80 {
// Empty stub: returns immediately without touching any state.
void Render_ProfileViews_SetDrawMode() {
}
}   // namespace f4m_14214fe80

// @f4 0x14214fe80
// Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc,Scaleform::Render::D3D1x::VertexShaderDesc,Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderInterface,Scale   render_shader.h:1204
namespace f4m_14214fe90 {
// ---------------------------------------------------------------------------
// Scaleform render types the target touches. These stand in for the Scaleform
// headers that are not part of the shared set.
// ---------------------------------------------------------------------------

namespace Scaleform
{
namespace Render
{

class Texture;
struct VertexFormat;

template <class T>
class Size
{
public:
    Size() { }
    Size(T width, T height) : Width(width), Height(height) { }
    Size(const Size& src) : Width(src.Width), Height(src.Height) { }

    T Width;
    T Height;
};

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

// The SIMD build gives the matrix rows 16-byte alignment.
template <>
class __declspec(align(16)) Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    enum NoInitType { NoInit };

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(NoInitType) { }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7);
    }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        M[0][0] = v0;
        M[0][1] = v1;
        M[0][2] = v2;
        M[0][3] = v3;
        M[1][0] = v4;
        M[1][1] = v5;
        M[1][2] = v6;
        M[1][3] = v7;
    }

    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }

    // Concatenate m and the current matrix: m happens first, then the original.
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4<T> t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    friend const Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
    {
        return Matrix2x4<T>(m1).Prepend(m2);
    }

    static Matrix2x4 Translation(T dx, T dy)
    {
        return Matrix2x4<T>(1.0, 0.0, 0.0, dx,
                            0.0, 1.0, 0.0, dy);
    }

    static Matrix2x4 Scaling(T sx, T sy)
    {
        return Matrix2x4<T>(sx,  0.0, 0.0, 0.0,
                            0.0, sy,  0.0, 0.0);
    }
};

typedef Matrix2x4<float> Matrix2F;

namespace D3D1x
{

struct ShaderDesc
{
    enum ShaderType
    {
        ST_DrawableCompare = 1179648,
    };
};

struct VertexShaderDesc
{
};

struct Uniform
{
};

class ShaderPair;
class Texture;
class ShaderInterface;

} // namespace D3D1x

// Common base of the platform shader interfaces: the uniform shadow block, the
// "uniform was set" flags, the bound textures and the open-primitive flag.
template <class UniformT, class ShaderPairT>
class ShaderInterfaceBase
{
protected:
    // Stand-in for the uniform shadow block that precedes the tracked state.
    char      pad_UniformData[0x1100];
    bool      UniformSet[25];
    Texture*  Textures[4];
    bool      PrimitiveOpen;

public:
    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
        memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }
};

template <class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
class StaticShaderManager
{
public:
    bool SetDrawableCompare(Texture** tex, const Matrix2F* texgen, const Size<int> texsize,
                            const VertexFormat* pvf, ShaderInterfaceT* psi, unsigned flags = 0);

    bool DrawableFinish(unsigned srcCount, Texture** tex, const Matrix2F* texgen, const Size<int> texsize,
                        const Matrix2F& mvpOriginal, ShaderInterfaceT* psi, unsigned flags = 0);
};

namespace D3D1x
{

class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
{
public:
    bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
};

} // namespace D3D1x

// src: PC_PDB_2019 0x14214fe90
// Selects the drawable-compare shader, opens the primitive, builds the matrix
// that maps the unit quad over the whole viewport and finishes the drawable.
template <class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
bool StaticShaderManager<ShaderDescT, VertexShaderDescT, UniformT, ShaderInterfaceT, TextureT>::SetDrawableCompare(
    Texture** tex, const Matrix2F* texgen, const Size<int> texsize, const VertexFormat* pvf,
    ShaderInterfaceT* psi, unsigned flags)
{
    if (!psi->SetStaticShader(ShaderDescT::ST_DrawableCompare, pvf))
        return false;
    psi->BeginPrimitive();

    // Make the mvp cover the entire viewport.
    Matrix2F mvp = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
    return DrawableFinish(2, tex, texgen, texsize, mvp, psi, flags);
}

template bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform,
                                   D3D1x::ShaderInterface, D3D1x::Texture>::SetDrawableCompare(
    Texture** tex, const Matrix2F* texgen, const Size<int> texsize, const VertexFormat* pvf,
    D3D1x::ShaderInterface* psi, unsigned flags);

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214fe90
