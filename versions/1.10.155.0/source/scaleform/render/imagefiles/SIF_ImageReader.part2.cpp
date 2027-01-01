#include "f4_common.h"
#include <intrin.h>

// @f4 0x142422900
// Scaleform::Render::SIF::SIFFileImageSource::`scalar deleting destructor'
namespace f4m_142422910 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142f1ac90;

namespace Scaleform
{
    namespace Render
    {
        class Palette
        {
        public:
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            volatile long RefCount;
        };

        template <class C>
        class Ptr
        {
        public:
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }

            C* pObject;
        };

        class ImageData
        {
        public:
            ~ImageData() { freePlanes(); }

        private:
            void freePlanes();

        public:
            void* unk00[3];
            Ptr<Palette> pPalette;
            void* unk20[2];
        };

        class FileImageSource
        {
        public:
            virtual ~FileImageSource();

            void* unk08[6];
        };

        namespace SIF
        {
            class SIFFileImageSource : public FileImageSource
            {
            public:
                void* SIF_SIFFileImageSource_scalar_deleting_destructor(unsigned flags);

                ImageData Data;
            };

            // src: PC_PDB_2019 0x142422910 (SIFFileImageSource scalar deleting dtor)
            void* SIFFileImageSource::SIF_SIFFileImageSource_scalar_deleting_destructor(unsigned flags)
            {
                *(void**)this = &DAT_142f1ac90;
                Data.~ImageData();
                this->FileImageSource::~FileImageSource();
                if (flags & 1)
                    Scaleform_Memory_pGlobalHeap->Free(this);
                return this;
            }
        }
    }
}
}   // namespace f4m_142422910
