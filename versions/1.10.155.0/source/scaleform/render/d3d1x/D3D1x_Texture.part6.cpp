#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>

// @f4 0x142145030
// Scaleform::Render::D3D1x::TextureManager::SetSamplerState   d3d1x_texture.cpp:696
namespace f4m_142145040 {
// src: PC_PDB_2019 0x142145040 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (class TextureManager: the context at +0xb8 and the two caches of the bound sampler states and views)
            class TextureManager
            {
            public:
                void SetSamplerState(unsigned stage, unsigned viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state);

                unsigned char unknown000[0xb8];
                ID3D11DeviceContext* pDeviceContext;
                unsigned char unknown0c0[0x128];
                enum { MaximumStages = 4 };
                ID3D11SamplerState* CurrentSamplers[MaximumStages];
                ID3D11View* CurrentTextures[MaximumStages];
            };

            void TextureManager::SetSamplerState(unsigned stage, unsigned viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state)
            {
                bool loadSamplers = false;
                bool loadTextures = false;
                ID3D11SamplerState* states[16];
                for (unsigned i = 0; i < viewCount; ++i)
                {
                    states[i] = state;
                    if (CurrentSamplers[i + stage] != state)
                    {
                        loadSamplers = true;
                    }

                    if (CurrentTextures[i + stage] != views[i])
                    {
                        loadTextures = true;
                    }
                }
                if (loadSamplers)
                {
                    pDeviceContext->PSSetSamplers(stage, viewCount, states);
                    memcpy(&CurrentSamplers[stage], states, viewCount * sizeof(ID3D11SamplerState*));
                }
                if (loadTextures)
                {
                    pDeviceContext->PSSetShaderResources(stage, viewCount, views);
                    memcpy(&CurrentTextures[stage], views, viewCount * sizeof(ID3D11ShaderResourceView*));
                }
            }
        }
    }
}
}   // namespace f4m_142145040

// @f4 0x142145370
// Scaleform::Render::D3D1x::Texture::Update   d3d1x_texture.cpp:403
namespace f4m_142145380 {
// src: PC_PDB_2019 0x142145380 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class Palette;
        class Texture;

        // src: PDB 1.10.155 (enum type)
        enum ImageFormat
        {
        };

        typedef void (*ScanlineCopyFn)(unsigned char* dest, const unsigned char* source, unsigned __int64 size,
                                       Palette* palette, void* arg);

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members, GetSize)
        template <class T>
        class Rect
        {
        public:
            Size<T> GetSize() const { return Size<T>(x2 - x1, y2 - y1); }

            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members, constructors, SetSize)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
            ImagePlane(const ImagePlane& other)
                : Width(other.Width), Height(other.Height), Pitch(other.Pitch), DataSize(other.DataSize),
                  pData(other.pData)
            {
            }

            void SetSize(const Size<unsigned long>& size)
            {
                Width = size.Width;
                Height = size.Height;
            }

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (GetPlane, layout)
        class ImageData
        {
        public:
            void GetPlane(unsigned int index, ImagePlane* plane) const;

            uint8_t unknown000[0x40];
        };

        void ConvertImagePlane(const ImagePlane& dest, const ImagePlane& source, ImageFormat format,
                               unsigned int formatPlaneIndex, ScanlineCopyFn copyScanline, Palette* palette,
                               void* arg);

        // src: PDB 1.10.155 (slot 0, member)
        class MappedTextureBase
        {
        public:
            virtual ~MappedTextureBase();

            uint8_t unknown008[0x10];
            ImageData Data;
        };

        // src: PDB 1.10.155 (slot 0, mapTexture's and unmapTexture's slots)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual MappedTextureBase* mapTexture(Texture* texture, unsigned int mipLevel, unsigned int levelCount);
            virtual void unmapTexture(Texture* texture, bool applyUpdate);
        };

        // src: PDB 1.10.155 (members)
        class TextureManagerLocks
        {
        public:
            uint8_t unknown000[0x10];
            TextureManager* pManager;
        };

        // src: PDB 1.10.155 (slots)
        struct TextureFormat
        {
            virtual ~TextureFormat();
            virtual ImageFormat GetImageFormat() const = 0;
            virtual ScanlineCopyFn GetScanlineCopyFn() const = 0;
        };

        // src: PDB 1.10.155 (slots, members, UpdateDesc)
        class Texture
        {
        public:
            struct UpdateDesc
            {
                ImagePlane SourcePlane;
                Rect<unsigned long> DestRect;
                unsigned int PlaneIndex;
            };

            virtual ~Texture();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual ImageFormat GetImageFormat() const;

            uint8_t unknown008[0x18];
            Ptr<TextureManagerLocks> pManagerLocks;
            uint8_t unknown028[0x20];
            MappedTextureBase* pMap;
            const TextureFormat* pFormat;
            uint8_t unknown058[0x8];
        };

        namespace D3D1x
        {
            class TextureManager : public Render::TextureManager
            {
            };

            // src: PDB 1.10.155 (base, members)
            struct TextureFormat : public Render::TextureFormat
            {
                // src: PDB 1.10.155 (members)
                struct Mapping
                {
                    ImageFormat Format;
                    int D3DFormat;
                    unsigned char BytesPerPixel;
                };

                const Mapping* pMapping;
            };

            // src: PDB 1.10.155 (base, Update, GetManager, GetTextureFormat)
            class Texture : public Render::Texture
            {
            public:
                TextureManager* GetManager() const { return static_cast<TextureManager*>(pManagerLocks->pManager); }
                const TextureFormat* GetTextureFormat() const { return static_cast<const TextureFormat*>(pFormat); }

                virtual bool Update(const UpdateDesc* updates, unsigned int count, unsigned int mipLevel);
            };

            bool Texture::Update(const UpdateDesc* updates, unsigned int count, unsigned int mipLevel)
            {
                if (!GetManager()->mapTexture(this, mipLevel, 1))
                {
                    return false;
                }

                ImageFormat imageFormat = GetImageFormat();
                ImagePlane dplane;

                // copy each update's source plane into its rectangle of the mapped texture
                for (unsigned int index = 0; index < count; index++)
                {
                    const UpdateDesc& update = updates[index];
                    ImagePlane splane(update.SourcePlane);

                    pMap->Data.GetPlane(update.PlaneIndex, &dplane);
                    dplane.pData += update.DestRect.y1 * dplane.Pitch +
                                    update.DestRect.x1 * GetTextureFormat()->pMapping->BytesPerPixel;

                    splane.SetSize(update.DestRect.GetSize());
                    dplane.SetSize(update.DestRect.GetSize());
                    ConvertImagePlane(dplane, splane, imageFormat, update.PlaneIndex, pFormat->GetScanlineCopyFn(), 0, 0);
                }

                GetManager()->unmapTexture(this, true);
                return true;
            }
        }
    }
}
}   // namespace f4m_142145380
