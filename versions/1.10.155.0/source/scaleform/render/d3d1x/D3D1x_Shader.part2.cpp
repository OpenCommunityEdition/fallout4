#include "f4_common.h"
#include <new>
#include <string.h>
#include <d3d11.h>

// @f4 0x14233b8e0
// Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc,Scaleform::Render::D3D1x::VertexShaderDesc,Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderInterface,Scale   render_shader.h:536
namespace f4m_14233b8f0 {
namespace Scaleform
{
    namespace Render
    {
        struct VertexElement;
        class SystemVertexFormat;
        class ProfileViews;

        template <class C>
        class VFPtr
        {
        public:
            C* pObject;
        };

        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            VFPtr<SystemVertexFormat> pSysFormat;
        };

        template <class K, class V, int InitArraySize, int PageSize>
        class MultiKeyCollection
        {
        public:
            V* Find(K* pkeys, unsigned count);
            V* Add(K** pkeysCopy, K* pkeys, unsigned count);

            void* unk00;
            void* unk08;
            void* unk10;
            void* unk18;
        };

        inline unsigned AlignUp(unsigned v, unsigned a) { return (v + a - 1) & ~(a - 1); }

        namespace D3D1x
        {
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct Uniform;
            class ShaderInterface;
            class Texture;
        }

        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        class StaticShaderManager
        {
        public:
            virtual ~StaticShaderManager();

            const VertexFormat* GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned align);

            MultiKeyCollection<VertexElement, VertexFormat, 32, 8> VFormats;
            ProfileViews* Profiler;
            void* VertexFormatComputedHash;
        };

        // src: PC_PDB_2019 0x14233b8f0
        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        const VertexFormat* StaticShaderManager<ShaderDesc, VShaderDesc, Uniform, ShaderInterface, NativeTexture>::GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned align)
        {
            VertexElement* pkeys = pelements;
            VertexFormat* pformat = VFormats.Find(pkeys, count);
            if (pformat)
                return pformat;
            pformat = VFormats.Add(&pelements, pkeys, count);
            if (!pformat)
                return 0;
            VertexFormat* __restrict pf = pformat;
            pf->Size = (size + align - 1) & ~(align - 1);
            pf->pElements = pelements;
            return pformat;
        }

        template const VertexFormat* StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface, D3D1x::Texture>::GetVertexFormat(VertexElement*, unsigned, unsigned, unsigned);
    }
}
}   // namespace f4m_14233b8f0

// @f4 0x14233b970
// Scaleform::Render::D3D1x::FragShader::Init   d3d1x_shader.cpp:71
namespace f4m_14233b980 {
// src: PC_PDB_2019 0x14233b980 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
class ID3D11PixelShader;

class ID3D11Device
{
public:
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
        virtual void unknown060() = 0;
        virtual void unknown068() = 0;
        virtual void unknown070() = 0;
        virtual long CreatePixelShader(const void* byteCode, size_t length, void* classLinkage, ID3D11PixelShader** shader) = 0;
};

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (struct, the uniform's location in the constant buffer)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct, the binary, its size and the uniform table; the other members are not used here)
            struct FragShaderDesc
            {
                unsigned char unknown000[0x10];
                const unsigned char* pBinary;
                int BinarySize;
                const UniformVar* Uniforms;
                unsigned char unknown028[8];
            };

            enum { SU_Count = 25 };

            // src: PDB 1.10.155 (struct, the pixel shader and the uniform offsets)
            struct FragShader
            {
                const FragShaderDesc* pDesc;
                ID3D11PixelShader* pProg;
                size_t Offset;
                int UniformOffset[SU_Count];

                bool Init(ID3D11Device* pdevice, const FragShaderDesc* pd);
            };

            bool FragShader::Init(ID3D11Device* pdevice, const FragShaderDesc* pd)
            {
                pDesc = pd;
                if (!(pdevice->CreatePixelShader(pDesc->pBinary, pDesc->BinarySize, 0, &pProg) >= 0))
                    return false;

                for (unsigned uniform = 0; uniform < SU_Count; ++uniform)
                {
                    UniformOffset[uniform] = pd->Uniforms[uniform].Location * 16;
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_14233b980

// @f4 0x14233ba30
// Scaleform::Render::D3D1x::VertexShader::Init   d3d1x_shader.cpp:25
namespace f4m_14233ba40 {
namespace Scaleform
{
// src: PC_PDB_2019 0x14233ba40
template <class T>
class Ptr
{
public:
    T*& GetRawRef() { return pObject; } // src: reasoned from the writable object reference

private:
    T* pObject; // src: reasoned from the stored object pointer
};

namespace Render
{
namespace D3D1x
{
// src: PC_PDB_2019 0x14233ba40
struct ShaderDesc
{
    enum ShaderType : int;
    enum ShaderVersion : int;
};

// src: PC_PDB_2019 0x14233ba40
struct UniformVar
{
    short Location; // src: reasoned from the shader register index
    short ShadowOffset; // src: reasoned from the uniform descriptor layout
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount;
    unsigned char BatchSize;
};

// src: PC_PDB_2019 0x14233ba40
struct BatchVar;

// src: PC_PDB_2019 0x14233ba40
struct VertexShaderDesc
{
    struct VertexAttrDesc
    {
        const char* Name; // src: reasoned from the input semantic name
        unsigned int Index; // src: reasoned from the input semantic index
    };

    ShaderDesc::ShaderType Type;
    ShaderDesc::ShaderVersion Version;
    unsigned int Flags;
    const unsigned char* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
    char NumAttribs;
    VertexAttrDesc Attributes[8];
};

// src: reasoned from the number of shader uniform offsets
struct Uniform
{
    enum UniformType
    {
        SU_Count = 25
    };
};

// src: PC_PDB_2019 0x14233ba40
struct VertexShader
{
    const VertexShaderDesc* pDesc;
    Ptr<ID3D11VertexShader> pProg;
    int UniformOffset[Uniform::SU_Count];

    bool Init(ID3D11Device* pdevice, const VertexShaderDesc* pd);
};

// src: PC_PDB_2019 0x14233ba40
bool VertexShader::Init(ID3D11Device* pdevice, const VertexShaderDesc* pd)
{
    pDesc = pd;
    if (FAILED(pdevice->CreateVertexShader(pDesc->pBinary, pDesc->BinarySize, nullptr,
                                          &pProg.GetRawRef())))
        return false;

    const int BytesPerRegister = 16; // src: reasoned from the shader register width
    for (unsigned int uniform = 0; uniform < Uniform::SU_Count; ++uniform)
        UniformOffset[uniform] = pd->Uniforms[uniform].Location * BytesPerRegister;
    return true;
}
}
}
}
}   // namespace f4m_14233ba40

// @f4 0x14233baf0
// Scaleform::Render::D3D1x::ShaderManager::Initialize   d3d1x_shader.cpp:347
namespace f4m_14233bb00 {
struct Device_14233bb00
{
    virtual void unk00_14233bb00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18_14233bb00() = 0;
    virtual void unk20_14233bb00() = 0;
    virtual void unk28_14233bb00() = 0;
    virtual void unk30_14233bb00() = 0;
    virtual void unk38_14233bb00() = 0;
    virtual void unk40_14233bb00() = 0;
    virtual void unk48_14233bb00() = 0;
    virtual void unk50_14233bb00() = 0;
    virtual void unk58_14233bb00() = 0;
    virtual void unk60_14233bb00() = 0;
    virtual void unk68_14233bb00() = 0;
    virtual void unk70_14233bb00() = 0;
    virtual void unk78_14233bb00() = 0;
    virtual void unk80_14233bb00() = 0;
    virtual void unk88_14233bb00() = 0;
    virtual void unk90_14233bb00() = 0;
    virtual void unk98_14233bb00() = 0;
    virtual void unka0_14233bb00() = 0;
    virtual void unka8_14233bb00() = 0;
    virtual void unkb0_14233bb00() = 0;
    virtual void unkb8_14233bb00() = 0;
    virtual void unkc0_14233bb00() = 0;
    virtual void unkc8_14233bb00() = 0;
    virtual void unkd0_14233bb00() = 0;
    virtual void unkd8_14233bb00() = 0;
    virtual void unke0_14233bb00() = 0;
    virtual void unke8_14233bb00() = 0;
    virtual void unkf0_14233bb00() = 0;
    virtual void unkf8_14233bb00() = 0;
    virtual void unk100_14233bb00() = 0;
    virtual void unk108_14233bb00() = 0;
    virtual void unk110_14233bb00() = 0;
    virtual void unk118_14233bb00() = 0;
    virtual void unk120_14233bb00() = 0;
    virtual uint32_t unk128() = 0;
};

struct HAL_14233bb00
{
    uint8_t unk00[0x38688];                 
    Device_14233bb00* device;               
};

struct ShaderDesc_14233bb00
{
    uint8_t unk00[4];                       
    uint32_t level;                         
    uint8_t unk08[8];                       
    void* code;                             
};

struct VertexShader_14233bb00
{
    uint8_t unk00[0x78];                    
};

struct FragShader_14233bb00
{
    uint8_t unk00[0x80];                    
};

struct ShaderManager_14233bb00
{
    uint8_t unk00[0x38];                         
    FragShader_14233bb00 fragShaders[0x507];     
    VertexShader_14233bb00 vertexShaders[0x1fb]; 
    Device_14233bb00* device;                    
    uint32_t level;                              
};

extern "C" ShaderDesc_14233bb00* D3D1x_VertexShaderDesc_Descs[0x1fb];
extern "C" ShaderDesc_14233bb00* D3D1x_FragShaderDesc_Descs[0x507];

bool D3D1x_ShaderDesc_IsShaderVersionSupported(uint32_t level);
bool D3D1x_VertexShader_Init(VertexShader_14233bb00* shader, Device_14233bb00* device, const ShaderDesc_14233bb00* desc);
bool D3D1x_FragShader_Init(FragShader_14233bb00* shader, Device_14233bb00* device, const ShaderDesc_14233bb00* desc);

bool D3D1x_ShaderManager_Initialize(ShaderManager_14233bb00* manager, HAL_14233bb00* hal)
{
    Device_14233bb00* device = hal->device;
    if (device)
        device->unk08();

    Device_14233bb00* oldDevice = manager->device;
    if (oldDevice)
        oldDevice->unk10();

    manager->device = device;
    manager->level = 3;

    switch (device->unk128())
    {
    case 0x9100:
    case 0x9200:
        manager->level = 0;
        break;
    case 0x9300:
        manager->level = 1;
        break;
    case 0xa000:
    case 0xa100:
        manager->level = 2;
        break;
    }

    if (manager->level == 3 && !D3D1x_ShaderDesc_IsShaderVersionSupported(3))
        manager->level = 2;
    if (manager->level == 2 && !D3D1x_ShaderDesc_IsShaderVersionSupported(2))
        manager->level = 1;
    if (manager->level == 1 && !D3D1x_ShaderDesc_IsShaderVersionSupported(1))
        manager->level = 0;
    if (manager->level == 0 && !D3D1x_ShaderDesc_IsShaderVersionSupported(0))
        return false;

    for (uint32_t vertexIndex = 0; vertexIndex < 0x1fb; ++vertexIndex)
    {
        ShaderDesc_14233bb00* desc = D3D1x_VertexShaderDesc_Descs[vertexIndex];
        if (!desc)
            continue;
        if (desc->level != manager->level)
            continue;
        if (!desc->code)
            continue;
        if (!D3D1x_VertexShader_Init(&manager->vertexShaders[vertexIndex], manager->device, desc))
            return false;
    }

    for (uint32_t fragIndex = 0; fragIndex < 0x507; ++fragIndex)
    {
        ShaderDesc_14233bb00* desc = D3D1x_FragShaderDesc_Descs[fragIndex];
        if (!desc)
            continue;
        if (desc->level != manager->level)
            continue;
        if (!desc->code)
            continue;
        if (!D3D1x_FragShader_Init(&manager->fragShaders[fragIndex], manager->device, desc))
            return false;
    }

    return true;
}
}   // namespace f4m_14233bb00
