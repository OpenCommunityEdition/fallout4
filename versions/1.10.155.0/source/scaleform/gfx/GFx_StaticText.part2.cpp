#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422fe4c0
// Scaleform::Render::TextLayout::Builder::~Builder
namespace f4m_1422fe4d0 {
// src: PC_PDB_2019 0x1422fe4d0
// Releases the four static-buffer arrays the text layout builder owns.

class MemoryHeap
{
public:
    virtual void Vtbl00(void);
    virtual void Vtbl08(void);
    virtual void Vtbl10(void);
    virtual void Vtbl18(void);
    virtual void Vtbl20(void);
    virtual void Vtbl28(void);
    virtual void Vtbl30(void);
    virtual void Vtbl38(void);
    virtual void Vtbl40(void);
    virtual void Vtbl48(void);
    virtual void Vtbl50(void);
    virtual void Vtbl58(void);
    virtual void Free(void* apBlock);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
namespace Render
{
namespace TextLayout
{
    template <typename T, int N>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD() : m_pAllocator(0), m_uiSize(0), m_pUnused(0), m_pData(m_buffer) {}
        ~ArrayStaticBuffPOD()
        {
            if (m_pData != m_buffer)
                Scaleform_Memory_pGlobalHeap->Free(m_pData);
            m_pData = m_buffer;
            m_uiSize = 0;
        }
    private:
        void* m_pAllocator;
        unsigned __int64 m_uiSize;
        void* m_pUnused;
        T m_buffer[N];
        T* m_pData;
    };

    class Builder
    {
    public:
        ~Builder();
    private:
        char m_param[0x40];
        char m_bounds[0x10];
        char m_clipBox[0x10];
        ArrayStaticBuffPOD<unsigned char, 1024> Data;
        ArrayStaticBuffPOD<void*, 32> Fonts;
        ArrayStaticBuffPOD<void*, 32> Images;
        ArrayStaticBuffPOD<void*, 32> RefCntData;
        void* m_pLastFont;
        float m_fLastScale;
    };
}
}
}

Scaleform::Render::TextLayout::Builder::~Builder()
{
}
}   // namespace f4m_1422fe4d0

// @f4 0x1422ff6d0
// Scaleform::GFx::GFx_DefineTextLoader   gfx_statictext.cpp:979
namespace f4m_1422ff6e0 {
// Scaleform::GFx::Resource vftable
extern const void* const DAT_142eafc20[];
// Scaleform::GFx::StaticTextDef vftable
extern const void* const DAT_142ee91c0[];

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
        virtual void* Alloc(UPInt size, unsigned flags);
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            T M[2][4];
        };
    }

    namespace GFx
    {
        class ResourceLib;
        class LoadProcess;
        class MovieBindProcess;

        enum TagType
        {
            Tag_End
        };

        struct TagInfo
        {
            TagType TagType;
            int TagOffset;
            int TagLength;
            int TagDataOffset;
        };

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();

            void LogParse(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }
            unsigned short ReadU16()
            {
                Align();
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                unsigned short val = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            void* pLog;
            void* pParseControl;
            unsigned ParseFlags;
            void* pInput;
            unsigned char CurrentByte;
            unsigned char UnusedBits;
            void* FileName[2];
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            unsigned char* pBuffer;
            unsigned BufferSize;
            unsigned char BuiltinBuffer[512];
        };

        class ResourceId
        {
        public:
            enum
            {
                InvalidId = 1 << 18
            };

            ResourceId(unsigned id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned Id;
        };

        // Stand-in without virtuals: the game's Resource vftable (DAT_142eafc20) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            Resource() : vfptr(DAT_142eafc20)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            void Release();

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class CharacterDef : public Resource
        {
        public:
            CharacterDef() : Id(ResourceId::InvalidId) {}

            ResourceId Id;
        };

        class StaticTextDef : public CharacterDef
        {
        public:
            struct TextRecord;

            StaticTextDef() : TextRect((vfptr = DAT_142ee91c0, 0.0f), 0, 0, 0), Flags(0) {}

            void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* heap);

            void Read(LoadProcess* p, TagType tagType);

            Render::Rect<float> TextRect;
            Render::Matrix2x4<float> MatrixPrimary;
            ArrayLH<TextRecord> TextRecords;
            unsigned char Flags;
        };

        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
            public:
                void AddResource(ResourceId rid, Resource* pres);

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                MemoryHeap* pHeap;
            };
        };

        struct SWFProcessInfo
        {
            Stream Stream;
            // stand-in for the rest of SWFProcessInfo (PDB: 784 bytes in all)
            UPInt unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
            UPInt unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308;
        };

        class LoaderTask
        {
        public:
            virtual ~LoaderTask();

            int RefCount;
            int ThisTaskId;
            int CurrentState;
            void* pLoadStates;
        };

        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot
            };

            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
            unsigned short ReadU16() { return GetStream()->ReadU16(); }
            MemoryHeap* GetLoadHeap() const { return pLoadData->pHeap; }
            void AddResource(ResourceId rid, Resource* pres)
            {
                if (LoadState == LS_LoadingRoot)
                    pLoadData->AddResource(rid, pres);
            }

            unsigned ParseFlags;
            MovieBindProcess* pBindProcess;
            MovieDataDef::LoadTaskData* pLoadData;
            MovieDataDef* pDataDef_Unsafe;
            void* unk48;
            SWFProcessInfo ProcessInfo;
            void* pJpegTables;
            unsigned LoadFlags;
            unsigned ImportIndex;
            void* pTempBindData;
            unsigned ImportDataCount;
            unsigned ResourceDataCount;
            unsigned FontDataCount;
            void* pImportDataLast;
            void* pImportData;
            void* pResourceData;
            void* pResourceDataLast;
            void* pFontData;
            void* pFontDataLast;
            LoadStateType LoadState;
            void* pTimelineDef;
            ArrayLH<void*> FrameTags[2];
            ArrayLH<void*> InitActionTags;
            unsigned ASInitActionTagsNum;
            Stream* pAltStream;
        };

        // src: PC_PDB_2019 0x1422ff6e0
        void GFx_DefineTextLoader(LoadProcess* p, const TagInfo& tagInfo)
        {
            unsigned short characterId = p->ReadU16();
            Ptr<StaticTextDef> ptextDef = *new (p->GetLoadHeap()) StaticTextDef();
            p->LogParse("TextCharacter, id = %d\n", characterId);
            ptextDef->Read(p, tagInfo.TagType);
            p->AddResource(ResourceId(characterId), ptextDef);
        }
    }
}
}   // namespace f4m_1422ff6e0
