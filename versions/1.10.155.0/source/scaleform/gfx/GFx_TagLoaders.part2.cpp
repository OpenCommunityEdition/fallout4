#include "f4_common.h"
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x1421307c0
// Scaleform::GFx::GFx_PlaceObject2Loader   gfx_tagloaders.cpp:829
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421307d0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::PlaceObject2Tag / PlaceObject2Taga vftables (unnamed in the symbol map)
extern const void* const DAT_142eba410[];
extern const void* const DAT_142eba470[];
// "  PlaceObject2Tag\n"
extern const char DAT_142ebaa70[];
// "GFx_PlaceObject2Loader - AS2 support is not installed. Tag is skipped."
extern const char DAT_142ebaa90[];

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

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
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
            void LogError(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }
            int Tell() const { return (int)(FilePos - DataSize + Pos); }
            unsigned short ReadU16()
            {
                Align();
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                unsigned short val = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

            int ReadToBuffer(unsigned char* pdestBuf, unsigned sz);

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

        class ExecuteTag
        {
        public:
            virtual ~ExecuteTag();
        };

        class SF_NOVTABLE PlaceObject2Tag : public ExecuteTag
        {
        public:
            PlaceObject2Tag() { *reinterpret_cast<const void* const**>(this) = DAT_142eba410; }

            static bool HasEventHandlers(Stream* pin);
            static void RestructureForEventHandlers(unsigned char* pdata);

            unsigned char pData[1];
        };

        class SF_NOVTABLE PlaceObject2Taga : public PlaceObject2Tag
        {
        public:
            PlaceObject2Taga() { *reinterpret_cast<const void* const**>(this) = DAT_142eba470; }
        };

        class ASSupport
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual PlaceObject2Tag* AllocPlaceObject2Tag(LoadProcess* p, UPInt dataSz, unsigned char swfVer);
        };

        class LoadStates
        {
        public:
            ASSupport* GetAS2Support() const { return pAS2Support; }

            char Pad[0x48];
            ASSupport* pAS2Support;
        };

        class DataAllocator
        {
        public:
            void* Alloc(UPInt bytes)
            {
                bytes = (bytes + 7) & ~UPInt(7);
                if (bytes <= BytesLeft)
                {
                    void* pmem = pCurrent;
                    pCurrent += bytes;
                    BytesLeft -= bytes;
                    return pmem;
                }
                return OverflowAlloc(bytes);
            }

        private:
            void* OverflowAlloc(UPInt bytes);

        public:
            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        struct MovieHeaderData
        {
            unsigned FileLength;
            unsigned Version;
        };

        class MovieDataDef
        {
        public:
            enum FileAttrFlags
            {
                FileAttr_UseActionScript3 = 0x0008
            };

            class LoadTaskData
            {
            public:
                void* AllocTagMemory(UPInt bytes) { return TagMemAllocator.Alloc(bytes); }

                void* vfptr;
                int RefCount;
                DataAllocator TagMemAllocator;
                char Pad30[0x20];
                MovieHeaderData Header;
                char Pad58[0x78];
                unsigned FileAttributes;
            };
        };

        struct SWFProcessInfo
        {
            Stream Stream;
        };

        class LoaderTask
        {
        public:
            virtual ~LoaderTask();

            int RefCount;
            int ThisTaskId;
            int CurrentState;
            LoadStates* pLoadStates;
        };

        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
            unsigned GetVersion() const { return pLoadData->Header.Version; }
            unsigned GetFileAttributes() const { return pLoadData->FileAttributes; }
            LoadStates* GetLoadStates() const { return pLoadStates; }

            template <class T>
            T* AllocTag(UPInt dataSz)
            {
                return new (pLoadData->AllocTagMemory(sizeof(T) - 1 + dataSz)) T;
            }

            void AddExecuteTag(ExecuteTag* ptag);

            unsigned ParseFlags;
            void* pBindProcess;
            MovieDataDef::LoadTaskData* pLoadData;
            void* pDataDef_Unsafe;
            void* unk48;
            SWFProcessInfo ProcessInfo;
            char Pad[0x418 - 0x50 - sizeof(SWFProcessInfo)];
            Stream* pAltStream;
        };
    }
}

// shares its body with PlaceObject3Tag::ComputeDataSize (identical code); no bound name
Scaleform::UPInt GFx_PlaceObject2Tag_ComputeDataSize(Scaleform::GFx::Stream* pin, unsigned swfVersion);

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 0x1421307d0
        void GFx_PlaceObject2Loader(LoadProcess* p, const TagInfo& tagInfo)
        {
            p->LogParse(DAT_142ebaa70);

            Stream* pin = p->GetStream();
            UPInt dataSz = GFx_PlaceObject2Tag_ComputeDataSize(pin, p->GetVersion());
            bool hasEventHandlers = PlaceObject2Tag::HasEventHandlers(pin);
            PlaceObject2Tag* ptag;
            if (hasEventHandlers)
                dataSz += sizeof(void*);
            if (hasEventHandlers && !(p->GetFileAttributes() & MovieDataDef::FileAttr_UseActionScript3))
            {
                ASSupport* pas2 = p->GetLoadStates()->GetAS2Support();
                if (!pas2)
                {
                    p->LogError(DAT_142ebaa90);
                    return;
                }
                ptag = pas2->AllocPlaceObject2Tag(p, dataSz, (unsigned char)p->GetVersion());
            }
            else if (p->GetVersion() >= 6)
                ptag = p->AllocTag<PlaceObject2Tag>(dataSz);
            else
                ptag = p->AllocTag<PlaceObject2Taga>(dataSz);

            if (!ptag)
                return;
            if (hasEventHandlers)
            {
                pin->ReadToBuffer(ptag->pData + sizeof(void*), (unsigned)(dataSz - sizeof(void*)));
                PlaceObject2Tag::RestructureForEventHandlers(ptag->pData);
            }
            else
                pin->ReadToBuffer(ptag->pData, (unsigned)dataSz);
            p->AddExecuteTag(ptag);
        }
    }
}
}   // namespace f4m_1421307d0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142130a80
// Scaleform::GFx::GFx_DefineBitsLossless2Loader   gfx_tagloaders.cpp:568
namespace f4m_142130a90 {
// Loading a DefineBitsLossless / DefineBitsLossless2 tag: the character id, bitmap format and size are read, and a
// zlib-compressed image source for the tag's remaining data is registered as the character's image resource.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned long UInt32;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class File;

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

template <class T>
class Size
{
public:
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;
    T Height;
};

typedef Size<UInt32> ImageSize;

enum ImageFormat
{
    Image_None = 0,
    Image_R8G8B8A8 = 1,
    Image_B8G8R8A8 = 2,
    Image_R8G8B8 = 3
};

class ImageSource
{
public:
    virtual ~ImageSource();
    virtual void AddRef();
    virtual void Release();
};

}

namespace GFx {

class ZlibSupportBase;

class ZlibImageSource : public Render::ImageSource
{
public:
    enum SourceBitmapDataFormat
    {
        ColorMappedRGB,
        RGB16,
        RGB24,
        ColorMappedRGBA,
        RGBA
    };

    ZlibImageSource(ZlibSupportBase* zlib, File* file, const Render::ImageSize& sz, SourceBitmapDataFormat bitmapFormat,
                    Render::ImageFormat format, UInt16 colorTableSize, UPInt dataLength);

    static void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void operator delete(void* p);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

class ResourceId
{
public:
    explicit ResourceId(unsigned id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

    unsigned Id;
};

class Stream
{
public:
    void Align() { UnusedBits = 0; }

    UByte ReadU8()
    {
        Align();
        if ((int)(DataSize - Pos) < 1)
            PopulateBuffer1();
        return pBuffer[Pos++];
    }
    UInt16 ReadU16()
    {
        Align();
        if ((int)(DataSize - Pos) < 2)
            PopulateBuffer(2);
        UInt16 val = UInt16(pBuffer[Pos]) | UInt16(pBuffer[Pos + 1] << 8);
        Pos += 2;
        return val;
    }
    int Tell() const { return FilePos + Pos - DataSize; }

private:
    bool PopulateBuffer(int size);
    bool PopulateBuffer1();

public:
    unsigned char unk00[0x29];
    UByte UnusedBits;
    unsigned char unk2A[0x22];
    unsigned Pos;
    unsigned DataSize;
    int FilePos;
    unsigned char unk58[0x8];
    UByte* pBuffer;
};

struct TagInfo
{
    int TagType;
    int unk04;
    int TagDataOffset;
    int TagLength;
};

template <class D>
class LogBase
{
public:
    void LogParse(const char* fmt, ...) const;
    void LogError(const char* fmt, ...) const;
};

struct LoadStates
{
    unsigned char unk00[0x40];
    ZlibSupportBase* pZlibSupport;
};

extern const char DAT_142eba930[];
extern const char DAT_142eba980[];

class LoadProcessBase
{
public:
    virtual ~LoadProcessBase();

    void* unk08;
    void* unk10;
    LoadStates* pLoadStates;
};

class LoadProcess : public LoadProcessBase, public LogBase<LoadProcess>
{
public:
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfoStream; }
    UByte ReadU8() { return GetStream()->ReadU8(); }
    UInt16 ReadU16() { return GetStream()->ReadU16(); }
    int Tell() { return GetStream()->Tell(); }
    File* GetUnderlyingFile();
    void AddImageResource(ResourceId rid, Render::ImageSource* pimgSrc);
    ZlibSupportBase* GetZlibSupport() const { return pLoadStates->pZlibSupport; }

    unsigned char unk020[0x30];
    Stream ProcessInfoStream;
    unsigned char unk0B8[0x360];
    Stream* pAltStream;
};

// src: PC_PDB_2019 0x142130a90
void GFx_DefineBitsLossless2Loader(LoadProcess* p, const TagInfo& tagInfo)
{
    UInt16 characterId = p->ReadU16();
    UByte bitmapFormat = p->ReadU8();
    UInt16 width = p->ReadU16();
    UInt16 height = p->ReadU16();

    p->LogParse(DAT_142eba930, tagInfo.TagType, characterId, bitmapFormat, width, height);

    Ptr<Render::ImageSource> imgSrc;
    ZlibSupportBase* zlib = p->GetZlibSupport();
    if (!zlib)
    {
        p->LogError(DAT_142eba980);
    }
    else if (tagInfo.TagType == 20)
    {
        if (bitmapFormat == 3)
        {
            UInt16 colorTableSize = UInt16(p->ReadU8()) + 1;
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::ColorMappedRGB, Render::Image_R8G8B8, colorTableSize, dataSize);
        }
        else if (bitmapFormat == 4)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB16, Render::Image_R8G8B8, 0, dataSize);
        }
        else if (bitmapFormat == 5)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB24, Render::Image_R8G8B8, 0, dataSize);
        }
    }
    else
    {
        if (bitmapFormat == 3)
        {
            UInt16 colorTableSize = UInt16(p->ReadU8()) + 1;
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::ColorMappedRGBA, Render::Image_R8G8B8A8, colorTableSize, dataSize);
        }
        else if (bitmapFormat == 4)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB16, Render::Image_R8G8B8A8, 0, dataSize);
        }
        else if (bitmapFormat == 5)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGBA, Render::Image_R8G8B8A8, 0, dataSize);
        }
    }
    p->AddImageResource(ResourceId(characterId), imgSrc.GetPtr());
}

}
}
}   // namespace f4m_142130a90

// @f4 0x142130fd0
// Scaleform::GFx::GFx_SpriteLoader   gfx_tagloaders.cpp:913
namespace f4m_142130fe0 {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;
	typedef unsigned char UByte;
	typedef unsigned short UInt16;

	class MemoryHeap
	{
	public:
		virtual void Pad00();
		virtual void Pad01();
		virtual void Pad02();
		virtual void Pad03();
		virtual void Pad04();
		virtual void Pad05();
		virtual void Pad06();
		virtual void Pad07();
		virtual void Pad08();
		virtual void Pad09();
		virtual void* Alloc(UPInt size, const void* pinfo = 0);
	};

	namespace GFx
	{
		class ResourceId
		{
		public:
			ResourceId(unsigned int aId) : Id(aId) {}
			ResourceId(const ResourceId& arId) : Id(arId.Id) {}

			unsigned int Id;
		};

		class Resource
		{
		public:
			static void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
			static void operator delete(void*, MemoryHeap*) {}
			static void operator delete(void* p);

			void SetId(ResourceId aId) { Id = aId.Id; }
			void Release();

			unsigned char pad00[0x18];
			unsigned int Id;
			unsigned char pad1c[0x60 - 0x1c];
		};

		class Stream
		{
		public:
			void Align() { UnusedBits = 0; }

			UInt16 ReadU16()
			{
				Align();
				if (int(DataSize - Pos) < 2)
				{
					PopulateBuffer(2);
				}
				UInt16 val = static_cast<UInt16>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
				Pos += 2;
				return val;
			}

		private:
			bool PopulateBuffer(int size);

		public:
			unsigned char pad00[0x29];
			UByte UnusedBits;
			unsigned char pad2a[0x4c - 0x2a];
			unsigned int Pos;
			unsigned int DataSize;
			unsigned char pad54[0x60 - 0x54];
			UByte* pBuffer;
		};

		class MovieDataDef
		{
		public:
			class LoadTaskData
			{
			public:
				void AddResource(ResourceId rid, Resource* pres);

				unsigned char pad00[0x38];
				MemoryHeap* pHeap;
			};
		};

		class LoadProcess;

		template <class T>
		class LogBase
		{
		public:
			void LogParse(const char* pfmt, ...) const;

			void* pLogVtbl;
		};

		struct SWFProcessInfo
		{
			Stream ProcessStream;
		};

		class LoaderTask
		{
		public:
			virtual ~LoaderTask();

			unsigned char pad08[0x20 - 8];
		};

		class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
		{
		public:
			Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.ProcessStream; }
			UInt16 ReadU16() { return GetStream()->ReadU16(); }
			MemoryHeap* GetLoadHeap() const { return pLoadData->pHeap; }
			MovieDataDef* GetDataDef() const { return pDataDef_Unsafe; }
			void AddResource(ResourceId rid, Resource* pres)
			{
				MovieDataDef::LoadTaskData* pdata = pLoadData;
				pres->SetId(rid);
				pdata->AddResource(rid, pres);
			}

			unsigned int ParseFlags;
			void* pBindProcess;
			MovieDataDef::LoadTaskData* pLoadData;
			MovieDataDef* pDataDef_Unsafe;
			unsigned char pad48[0x50 - 0x48];
			SWFProcessInfo ProcessInfo;
			unsigned char padSWF[0x418 - 0x50 - sizeof(SWFProcessInfo)];
			Stream* pAltStream;
		};

		class SpriteDef : public Resource
		{
		public:
			SpriteDef(MovieDataDef* pmd);

			void Read(LoadProcess* p, ResourceId charId);
		};

		enum TagType
		{
		};

		struct TagInfo
		{
			TagType TagType;
			int TagOffset;
			int TagLength;
			int TagDataOffset;
		};

		void GFx_SpriteLoader(LoadProcess* p, const TagInfo& tagInfo);
	}
}

// src: PC_PDB_2019 0x142130fe0
void Scaleform::GFx::GFx_SpriteLoader(LoadProcess* p, const TagInfo& tagInfo)
{
	UInt16 characterId = p->ReadU16();
	p->LogParse("  sprite\n  char id = %d\n", characterId);

	SpriteDef* ch = new (p->GetLoadHeap()) SpriteDef(p->GetDataDef());
	ResourceId rid(characterId);
	ch->Read(p, rid);
	p->AddResource(rid, ch);
	ch->Release();
}
}   // namespace f4m_142130fe0

// @f4 0x1421311a0
// Scaleform::GFx::GFx_RemoveObject2Loader   gfx_tagloaders.cpp:975
namespace f4m_1421311b0 {
// src: PC_PDB_2019 0x1421311b0 (Scaleform/GFx/GFx_TagLoaders.cpp)

extern const void* const DAT_142eba530[];   // RemoveObject2Tag vftable

namespace Scaleform {
namespace GFx {

class LoadProcess;
class DisplayObjContainer;
class TimelineSnapshot;

class ExecuteTag
{
public:
    virtual ~ExecuteTag();
    virtual void Execute(DisplayObjContainer* m);
    virtual void ExecuteWithPriority(DisplayObjContainer* m, int prio);
    virtual bool IsRemoveTag() const;
    virtual bool IsActionTag() const;
    virtual bool IsInitImportActionsTag() const;
    virtual void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned int frame);
    virtual void Trace(const char* prefix);
};

class __declspec(novtable) RemoveObject2Tag : public ExecuteTag
{
public:
    RemoveObject2Tag() { *reinterpret_cast<const void* const**>(this) = DAT_142eba530; }

    virtual void Read(LoadProcess* p);

    unsigned short Depth;
};

class ASSupport
{
public:
    virtual ~ASSupport();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual RemoveObject2Tag* AllocRemoveObject2Tag(LoadProcess* p);
};

class LoadStates
{
public:
    virtual ~LoadStates();
    volatile int RefCount;
    void* pWeakResourceLib;
    void* pLogState;
    void* pParseControl;
    void* pProgressHandler;
    void* pTaskManager;
    void* pFileOpener;
    void* pZlibSupport;
    ASSupport* pAS2Support;
};

class DataAllocator
{
public:
    void* Alloc(unsigned __int64 bytes)
    {
        if (bytes <= BytesLeft)
        {
            void* p = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return p;
        }
        return OverflowAlloc(bytes);
    }

private:
    void* OverflowAlloc(unsigned __int64 bytes);

    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
};

class LoadTaskData
{
public:
    virtual ~LoadTaskData();
    volatile int RefCount;
    DataAllocator TagMemAllocator;
};

class LoaderTask
{
public:
    virtual ~LoaderTask();
    volatile int RefCount;
    int TaskType;
    unsigned __int64 TaskId;
    LoadStates* pLoadStates;
};

template<class Derived>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char* pfmt, ...) const;
    void LogParse(const char* pfmt, ...) const;
};

struct TagInfo
{
    int TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    void AddExecuteTag(ExecuteTag* ptag);

    // MovieDataDef::LoadTaskData::FileAttributes, FileAttr_DoAbc = 8
    unsigned int GetFileAttributes() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pLoadData) + 0xd0);
    }

    template<class T>
    T* AllocTag()
    {
        void* pmem = pLoadData->TagMemAllocator.Alloc(sizeof(T));
        return new (pmem) T;
    }

    unsigned int ParseFlags;
    void* pBindProcess;
    LoadTaskData* pLoadData;
};

void GFx_RemoveObject2Loader(LoadProcess* p, const TagInfo& tagInfo)
{
    RemoveObject2Tag* ptag;
    if (!(p->GetFileAttributes() & 8))
    {
        ASSupport* pas = p->pLoadStates->pAS2Support;
        if (!pas)
        {
            p->LogError("GFx_PlaceObject3Loader - AS2 support is not installed. Tag is skipped.");
            return;
        }
        ptag = pas->AllocRemoveObject2Tag(p);
    }
    else
    {
        ptag = p->AllocTag<RemoveObject2Tag>();
    }
    if (ptag)
    {
        ptag->Read(p);
        p->LogParse("  RemoveObject2(%d)\n", ptag->Depth);
        p->AddExecuteTag(ptag);
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421311b0

// @f4 0x142131e00
// Scaleform::GFx::GFx_DefineExternalImageLoader   gfx_tagloaders.cpp:1286
namespace f4m_142131e10 {
namespace Scaleform {
class MemoryHeap {
public:
  virtual ~MemoryHeap();
  virtual void op1();
  virtual void op2();
  virtual void op3();
  virtual void op4();
  virtual void op5();
  virtual void op6();
  virtual void op7();
  virtual void op8();
  virtual void op9();
  virtual void *Alloc(size_t, const void *);
  virtual void Resize(void*, size_t);
  virtual void Free(void*);
};
 }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const char DAT_142ebad10[];
namespace Scaleform {
class String {
    struct DataDesc { size_t Size; long RefCount; char Data[1]; };
    size_t HeapTypeBits;
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~size_t(3)); }
public:
    String();
    ~String() { DataDesc* d = GetData(); if (!_InterlockedDecrement(&d->RefCount)) Scaleform_Memory_pGlobalHeap->Free(d); }
    const char* ToCStr() const { return GetData()->Data; }
};
namespace GFx {
template<class T> class LogBase {
public:
    void LogParse(const char*, ...) const;
};
class Stream : public LogBase<Stream> {
public:
  char streamState[41];
  unsigned char UnusedBits;
  char fileState[34];
  unsigned Pos, DataSize;
  char positionState[12];
  unsigned char *pBuffer;

private:
  bool PopulateBuffer(int);

public:
  bool ReadStringWithLength(String*);
  __forceinline unsigned ReadU32() {
    UnusedBits = 0;
    if (int(DataSize - Pos) < 4) PopulateBuffer(4);
    unsigned v = pBuffer[Pos+3];
    v = (v << 8) | pBuffer[Pos+2];
    v = (v << 8) | pBuffer[Pos+1];
    v = (v << 8) | pBuffer[Pos];
    Pos += 4;
    return v;
  }
  unsigned short ReadU16() {
    UnusedBits = 0;
    if (int(DataSize - Pos) < 2)
      PopulateBuffer(2);
    unsigned short v =
        static_cast<unsigned short>((pBuffer[Pos + 1] << 8) | pBuffer[Pos]);
    Pos += 2;
    return v;
  }
};
class ResourceId {
public:
  unsigned Id;
  ResourceId(unsigned id) : Id(id) {}
  ResourceId(const ResourceId &r) : Id(r.Id) {}
};
class Resource {
public:
  void Release();
};
class ResourceHandle {
public:
  unsigned HType;
  Resource *pResource;
  ~ResourceHandle() {
    if (!HType && pResource)
      pResource->Release();
  }
};
class LoadProcess {
public:
  char loadState[80];
  Stream Str;
  char loadData[0x418 - 80 - sizeof(Stream)];
  Stream *pAltStream;
  Stream &stream() { return pAltStream ? *pAltStream : Str; }

};
struct TagInfo { unsigned TagType; };
extern ResourceHandle Scaleform_GFx_GFx_CreateImageFileResourceHandle(LoadProcess*, ResourceId, const char*, const char*, unsigned short, unsigned short, unsigned short);
// src: PC_PDB_2019 0x142131e10
void GFx_DefineExternalImageLoader(LoadProcess* p, const TagInfo& tagInfo) {
    Stream* stream;
    if (!p->pAltStream)
        stream = &p->Str;
    else
        stream = p->pAltStream;
    unsigned id = p->stream().ReadU32();
    unsigned short format = p->stream().ReadU16();
    unsigned short width = p->stream().ReadU16();
    unsigned short height = p->stream().ReadU16();
    String imageExportName, imageFileName;
    stream->ReadStringWithLength(&imageExportName);
    stream->ReadStringWithLength(&imageFileName);
    stream->LogParse(DAT_142ebad10, tagInfo.TagType, id, format, imageFileName.ToCStr(), imageExportName.ToCStr(), width, height);
    Scaleform_GFx_GFx_CreateImageFileResourceHandle(p, ResourceId(id & 0x9ffff), imageFileName.ToCStr(), imageExportName.ToCStr(), format, width, height);
}
} }
}   // namespace f4m_142131e10

// @f4 0x142132c90
// Scaleform::GFx::GFx_DefineExternalGradientImageLoader   gfx_tagloaders.cpp:1659
namespace f4m_142132ca0 {
extern const char DAT_142ebaec0[];
extern const char DAT_142c4bb83[];

namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0) {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
    };

    String();
    ~String() {
        GetData()->Release();
    }

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    size_t HeapTypeBits;
};

namespace GFx {

enum TagType {
    Tag_End = 0
};

struct TagInfo {
    TagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

class Resource {
public:
    void Release();
};

class ResourceId {
public:
    ResourceId(uint32_t id) : Id(id) {}
    uint32_t Id;
};

class ResourceHandle {
public:
    ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }

    int HType;
    Resource* pResource;
};

template <class Derived>
class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream> {
public:
    uint8_t pad00[0x29];
    uint8_t UnusedBits;
    uint8_t pad2a[0x22];
    uint32_t Pos;
    uint32_t DataSize;
    uint8_t pad54[0x0c];
    uint8_t* pBuffer;

    void Align() {
        UnusedBits = 0;
    }

    uint16_t ReadU16() {
        Align();
        if (static_cast<int>(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        uint16_t val = static_cast<uint16_t>(pBuffer[Pos] | (static_cast<uint16_t>(pBuffer[Pos + 1]) << 8));
        Pos += 2;
        return val;
    }

    bool ReadStringWithLength(String* pstr);

private:
    bool PopulateBuffer(int size);
};

class LoadProcess {
public:
    uint8_t pad00[0x50];
    Stream ProcessStream;
    uint8_t padB8[0x418 - 0x50 - sizeof(Stream)];
    Stream* pAltStream;

    Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessStream;
    }
};

ResourceHandle Scaleform_GFx_GFx_CreateImageFileResourceHandle(
    LoadProcess* p,
    const ResourceId& rid,
    const char* pimageFileName,
    const char* pexportName,
    uint16_t bitmapFormat,
    uint16_t targetWidth,
    uint16_t targetHeight);

// src: PC_PDB_2019 0x142132ca0
void GFx_DefineExternalGradientImageLoader(LoadProcess* p, const TagInfo& tagInfo) {
    Stream* in = p->GetStream();
    uint32_t bitmapResourceId = static_cast<uint32_t>(in->ReadU16()) | 0x50000;
    uint16_t bitmapFormat = in->ReadU16();
    uint16_t gradientSize = in->ReadU16();

    String imageFileName;
    in->ReadStringWithLength(&imageFileName);

    in->LogParse(DAT_142ebaec0, tagInfo.TagType, bitmapResourceId, bitmapFormat, imageFileName.ToCStr(), gradientSize);

    Scaleform_GFx_GFx_CreateImageFileResourceHandle(p, ResourceId(bitmapResourceId), imageFileName.ToCStr(), DAT_142c4bb83, bitmapFormat, 0, 0);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142132ca0

// @f4 0x142132e80
// Scaleform::GFx::GFx_DefineSubImageLoader   gfx_tagloaders.cpp:1328
namespace f4m_142132e90 {
namespace Scaleform {
class MemoryHeap {
public:
  virtual ~MemoryHeap();
  virtual void op1();
  virtual void op2();
  virtual void op3();
  virtual void op4();
  virtual void op5();
  virtual void op6();
  virtual void op7();
  virtual void op8();
  virtual void op9();
  virtual void *Alloc(size_t, const void *);
};
class RefCountNTSImpl {
public:
  virtual ~RefCountNTSImpl();
  int RefCount;
  RefCountNTSImpl() : RefCount(1) {}
  void Release() const;
};
} // namespace Scaleform
extern Scaleform::MemoryHeap *Scaleform_Memory_pGlobalHeap;
extern const void *DAT_142eba310[];
namespace Scaleform {
namespace GFx {
class Stream {
public:
  char streamState[41];
  unsigned char UnusedBits;
  char fileState[34];
  unsigned Pos, DataSize;
  char positionState[12];
  unsigned char *pBuffer;

private:
  bool PopulateBuffer(int);

public:
  unsigned short ReadU16() {
    UnusedBits = 0;
    if (int(DataSize - Pos) < 2)
      PopulateBuffer(2);
    unsigned short v =
        static_cast<unsigned short>((pBuffer[Pos + 1] << 8) | pBuffer[Pos]);
    Pos += 2;
    return v;
  }
};
class ResourceId {
public:
  unsigned Id;
  ResourceId(unsigned id) : Id(id) {}
  ResourceId(const ResourceId &r) : Id(r.Id) {}
};
class Resource {
public:
  void Release();
};
class ResourceHandle {
public:
  unsigned HType;
  Resource *pResource;
  ~ResourceHandle() {
    if (!HType && pResource)
      pResource->Release();
  }
};
class ResourceData {
public:
  struct DataInterface {
    virtual ~DataInterface();
    virtual void AddRef(void *);
    virtual void Release(void *);
  };
  DataInterface *pInterface;
  void *Data;
  ~ResourceData() {
    if (pInterface)
      pInterface->Release(Data);
  }
};
struct SubImageResourceBase {
  const void **table;
  int RefCount;
  SubImageResourceBase() : RefCount(1) {}
};
struct SubImageResourceType : SubImageResourceBase {
  SubImageResourceType() { table = DAT_142eba310; }
};
struct SubImageResourceInfo : SubImageResourceType {
  ResourceId ImageId;
  void *Image;
  struct RectangleData {
    unsigned x1, y1, x2, y2;
  };
  struct Rectangle : RectangleData {
    Rectangle() {
      x1 = 0;
      y1 = 0;
      x2 = 0;
      y2 = 0;
    }
    Rectangle(unsigned a, unsigned b, unsigned c, unsigned d) {
      x1 = a;
      y1 = b;
      x2 = c;
      y2 = d;
    }
    Rectangle &operator=(const Rectangle &r) {
      x1 = r.x1;
      y1 = r.y1;
      x2 = r.x2;
      y2 = r.y2;
      return *this;
    }
  } Rect;
  SubImageResourceInfo() : ImageId(0x40000), Image(0) {}
};
class SubImageResourceCreator {
public:
  static ResourceData CreateSubImageResourceData(SubImageResourceInfo *);
};
class LoadProcess {
public:
  char loadState[80];
  Stream Str;
  char loadData[0x418 - 80 - sizeof(Stream)];
  Stream *pAltStream;
  Stream &stream() { return pAltStream ? *pAltStream : Str; }
  ResourceHandle AddDataResource(ResourceId, const ResourceData &);
};
struct SubImageOwner {
  SubImageResourceInfo *info;
  ~SubImageOwner() {
    if (info)
      reinterpret_cast<RefCountNTSImpl *>(info)->Release();
  }
};
struct TagInfo;
// src: PC_PDB_2019 0x142132e90
void GFx_DefineSubImageLoader(LoadProcess *p, const TagInfo &info) {
  unsigned id = p->stream().ReadU16();
  unsigned base = p->stream().ReadU16();
  unsigned short x1 = p->stream().ReadU16(), y1 = p->stream().ReadU16(),
                 x2 = p->stream().ReadU16(), y2 = p->stream().ReadU16();
  SubImageOwner owner = {new (Scaleform_Memory_pGlobalHeap->Alloc(sizeof(SubImageResourceInfo),
                                                   0)) SubImageResourceInfo};
  SubImageResourceInfo *sub = owner.info;
  sub->ImageId.Id = base | 0x90000;
  sub->Rect = SubImageResourceInfo::Rectangle(x1, y1, x2, y2);
  ResourceData rdata = SubImageResourceCreator::CreateSubImageResourceData(sub);
  p->AddDataResource(ResourceId(id), rdata);
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142132e90

// @f4 0x142133180
// Scaleform::GFx::GFx_DefineSceneAndFrameLabelData   gfx_tagloaders.cpp:1818
namespace f4m_142133190 {
// src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap
namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern const char DAT_142ebb168[];  // "  Scene and Frame Label Data, numscenes = %d\n"
extern const char DAT_142ebb198[];  // "   Scene[%d] = { %d, \"%s\" }\n"
extern const char DAT_142ebb1b8[];  // "  frameLabelCount = %d\n"
extern const char DAT_142ebb1d0[];  // "   Label[%d] = { %d, \"%s\" }\n"

namespace Scaleform
{
class MemoryHeap;
struct String;
struct StringDH;

namespace GFx
{
struct Stream;
}
}

// Callees of this loader, by their addresses.
namespace Scaleform
{
namespace GFx
{
unsigned int GFx_Stream_ReadVU32(Stream* pStream);                  // Stream::ReadVU32
bool GFx_Stream_ReadString(Stream* pStream, Scaleform::String* pStr);  // Stream::ReadString
void GFx_LogBase_LogParse(void* pLog, const char* pFormat, ...);      // LogBase<LoadProcess>::LogParse
void Scaleform_StringDH_ctor(Scaleform::StringDH* pThis, Scaleform::MemoryHeap* pHeap);  // StringDH::StringDH
void Scaleform_StringDH_CopyConstructHelper(Scaleform::StringDH* pThis, const Scaleform::String* pSrc,
                   Scaleform::MemoryHeap* pHeap);              // StringDH::CopyConstructHelper
}
}

namespace Scaleform
{

// src: PDB 1.10.155 Scaleform::MemoryHeap; Free() is vtable slot 12 (offset 0x60)
class MemoryHeap
{
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

// src: PDB 1.10.155 Scaleform::String::DataDesc
struct StringData
{
    unsigned __int64 Size;  // 0x00
    long RefCount;          // 0x08
    char Text[1];           // 0x0C
};

// src: PDB 1.10.155 Scaleform::String
struct String
{
    unsigned __int64 HeapTypeBits;  // 0x00, StringData pointer with heap flags in the low two bits

    const char* ToCStr() const
    {
        return ((const StringData*)(HeapTypeBits & ~(unsigned __int64)3))->Text;
    }
};

// src: PDB 1.10.155 Scaleform::StringDH
struct StringDH : String
{
    MemoryHeap* pHeap;  // 0x08

    explicit StringDH(MemoryHeap* heap);
    StringDH(MemoryHeap* heap, const String& src);
    StringDH(const StringDH& src);
    ~StringDH();

    MemoryHeap* GetHeap() const { return pHeap; }
};

}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{

// src: PDB 1.10.155 Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>
template <class T>
struct LogBase
{
    void* __vftable;  // 0x00
};

// src: PDB 1.10.155 Scaleform::GFx::Stream (used through the stream methods only)
struct Stream
{
};

// src: PDB 1.10.155 Scaleform::GFx::SWFProcessInfo
struct SWFProcessInfo
{
    Stream Stream;          // 0x00
    char pad_0001[0x30F];   // 0x01
};

// src: PDB 1.10.155 Scaleform::GFx::MovieHeaderData
struct MovieHeaderData
{
    unsigned int FileLength;  // 0x00
    int Version;              // 0x04
    char pad_0008[0x1C];      // 0x08
    unsigned int FrameCount;  // 0x24
};

// src: PDB 1.10.155 Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,...> >
struct SceneArrayPtr
{
    void* pObject;  // 0x00
    bool Owner;     // 0x08
};

struct MovieDataDef
{
    // src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::FrameLabelInfo
    struct FrameLabelInfo
    {
        Scaleform::StringDH Name;  // 0x00
        unsigned int Number;       // 0x10

        FrameLabelInfo(Scaleform::MemoryHeap* heap, const Scaleform::String& name, unsigned int num)
            : Name(heap, name), Number(num) {}
    };

    // src: PDB 1.10.155 Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2,...>
    struct LabelsArray
    {
        FrameLabelInfo* Data;           // 0x00
        unsigned __int64 Size;          // 0x08
        unsigned __int64 Capacity;      // 0x10
        Scaleform::MemoryHeap* pHeap;   // 0x18

        void PushBack(const FrameLabelInfo& val);
    };

    // src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::SceneInfo
    struct SceneInfo
    {
        Scaleform::StringDH Name;      // 0x00
        unsigned int Offset;           // 0x10
        unsigned int NumFrames;        // 0x14
        LabelsArray Labels;            // 0x18

        void AddFrameLabel(const Scaleform::String& n, unsigned int num)
        {
            Labels.PushBack(FrameLabelInfo(Name.GetHeap(), n, num));
        }
    };
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::LoadTaskData
struct LoadTaskData
{
    char pad_0000[0x38];              // 0x00
    Scaleform::MemoryHeap* pHeap;     // 0x38
    char pad_0040[0x10];              // 0x40
    MovieHeaderData Header;           // 0x50
    char pad_0078[0x188];             // 0x78
    SceneArrayPtr Scenes;             // 0x200

    Scaleform::MemoryHeap* GetLoadHeap() const { return pHeap; }
    bool HasScenes() const { return Scenes.pObject != nullptr; }
};

// src: PDB 1.10.155 Scaleform::GFx::LoadProcess
struct LoadProcess
{
    char pad_0000[0x20];             // 0x00, vftable and LoaderTask
    LogBase<LoadProcess> Log;        // 0x20
    unsigned int ParseFlags;         // 0x28
    char pad_002C[0x0C];             // 0x2C
    struct
    {
        LoadTaskData* pObject;       // 0x38
    } pLoadData;
    char pad_0040[0x10];             // 0x40
    SWFProcessInfo ProcessInfo;      // 0x50
    char pad_0360[0xB8];             // 0x360
    Stream* pAltStream;              // 0x418

    Scaleform::MemoryHeap* GetLoadHeap() const { return pLoadData.pObject->GetLoadHeap(); }
    bool HasScenes() const { return pLoadData.pObject->HasScenes(); }
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
    unsigned int GetTotalFrames() const { return pLoadData.pObject->Header.FrameCount; }
};

// src: PDB 1.10.155 Scaleform::GFx::TagInfo
struct TagInfo
{
    int TagType;        // 0x00
    int TagOffset;      // 0x04
    int TagLength;      // 0x08
    int TagDataOffset;  // 0x0C
};

}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
void Scaleform_ArrayDataBase_ResizeNoConstruct(void* pArrayData, const void* pHeap, unsigned __int64 newSize);  // ResizeNoConstruct
void MovieDataDef_LoadTaskData_AddScene(LoadTaskData* pData, const Scaleform::String* pName,
                   unsigned int off);                                              // LoadTaskData::AddScene
MovieDataDef::SceneInfo* MovieDataDef_LoadTaskData_GetScene(LoadTaskData* pData, unsigned __int64 index);  // LoadTaskData::GetScene
}
}

inline Scaleform::StringDH::StringDH(Scaleform::MemoryHeap* heap)
{
    Scaleform::GFx::Scaleform_StringDH_ctor(this, heap);
}

inline Scaleform::StringDH::StringDH(Scaleform::MemoryHeap* heap, const Scaleform::String& src)
{
    Scaleform::GFx::Scaleform_StringDH_CopyConstructHelper(this, &src, heap);
}

inline Scaleform::StringDH::StringDH(const Scaleform::StringDH& src)
{
    Scaleform::GFx::Scaleform_StringDH_CopyConstructHelper(this, &src, src.pHeap);
}

inline Scaleform::StringDH::~StringDH()
{
    Scaleform::StringData* pData = (Scaleform::StringData*)(HeapTypeBits & ~(unsigned __int64)3);
    if (_InterlockedDecrement(&pData->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(pData);
}

inline void Scaleform::GFx::MovieDataDef::LabelsArray::PushBack(const FrameLabelInfo& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(this, pHeap, Size + 1);
    FrameLabelInfo* pNew = &Data[Size - 1];
    if (pNew != nullptr)
        new (pNew) FrameLabelInfo(val);
}

namespace Scaleform
{
namespace GFx
{

// Loads the scene table and the frame labels of a SWF tag, then converts the scene
// frame offsets into frame counts.
// src: PC_PDB_2019 0x142133190
void GFx_DefineSceneAndFrameLabelData(LoadProcess* p, const TagInfo& tagInfo)
{
    if (p->HasScenes())  // not first call, ignore
        return;

    Stream* in = p->GetStream();
    unsigned int sceneCount = GFx_Stream_ReadVU32(in);

    GFx_LogBase_LogParse((void*)&p->Log, DAT_142ebb168, sceneCount);

    for (unsigned int i = 0; i < sceneCount; ++i)
    {
        unsigned int off = GFx_Stream_ReadVU32(in);
        StringDH name(p->GetLoadHeap());
        GFx_Stream_ReadString(in, &name);

        GFx_LogBase_LogParse((void*)&p->Log, DAT_142ebb198, i, off, name.ToCStr());
        MovieDataDef_LoadTaskData_AddScene(p->pLoadData.pObject, &name, off);
    }
    unsigned int frameLabelCount = GFx_Stream_ReadVU32(in);
    GFx_LogBase_LogParse((void*)&p->Log, DAT_142ebb1b8, frameLabelCount);

    unsigned int sceneIdx = 0;
    MovieDataDef::SceneInfo* curScene = MovieDataDef_LoadTaskData_GetScene(p->pLoadData.pObject, sceneIdx);
    for (unsigned int i = 0; i < frameLabelCount; ++i)
    {
        unsigned int num = GFx_Stream_ReadVU32(in);
        StringDH label(p->GetLoadHeap());
        GFx_Stream_ReadString(in, &label);

        GFx_LogBase_LogParse((void*)&p->Log, DAT_142ebb1d0, i, num, label.ToCStr());

        // check if this frame within the current scene
        MovieDataDef::SceneInfo* nextScene;
        while ((nextScene = MovieDataDef_LoadTaskData_GetScene(p->pLoadData.pObject, sceneIdx + 1)) != nullptr && num >= nextScene->Offset)
        {
            curScene->NumFrames = nextScene->Offset;
            curScene = nextScene;
            ++sceneIdx;
        }
        curScene->AddFrameLabel(label, num);
    }
    curScene->NumFrames = p->GetTotalFrames() - curScene->Offset;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142133190

// @f4 0x142133760
// Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObjectTag>   gfx_loadprocess.h:299
namespace f4m_142133770 {
namespace Scaleform
{
    namespace GFx
    {
        class PlaceObjectTag
        {
        public:
            PlaceObjectTag();

            uint8_t m_pad[0x10];
        };

        class DataAllocator
        {
        public:
            void* Alloc(size_t size)
            {
                size = (size + 7) & ~static_cast<size_t>(7);
                if (size <= BytesLeft)
                {
                    void* p = pCurrent;
                    pCurrent += size;
                    BytesLeft -= size;
                    return p;
                }
                return OverflowAlloc(size);
            }

        private:
            void* OverflowAlloc(size_t bytes);

            uint8_t* pCurrent;
            size_t BytesLeft;
        };

        class LoadTaskData
        {
        public:
            uint8_t m_pad[0x10];
            DataAllocator TagDataAllocator;
        };

        class LoadProcess
        {
        public:
            template <class TagType>
            TagType* AllocTag(unsigned __int64 len);

            uint8_t m_pad[0x38];
            LoadTaskData* pLoadData;
        };
    }
}

// src: PC_PDB_2019 0x142133770
template <>
Scaleform::GFx::PlaceObjectTag* Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObjectTag>(unsigned __int64 len)
{
    void* mem = pLoadData->TagDataAllocator.Alloc(sizeof(PlaceObjectTag) + len - 1);
    if (mem)
    {
        return new (mem) PlaceObjectTag();
    }
    return 0;
}
}   // namespace f4m_142133770

// @f4 0x142136d00
// Scaleform::ArrayData<Scaleform::Render::TextureGlyph,Scaleform::AllocatorLH<Scaleform::Render::TextureGlyph,261>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_142136d10 {
// Scaleform::Render::TextureGlyph vftable
extern const void* const DAT_142eba348[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        RefCountImplCore(const RefCountImplCore&) : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }

        C* pObject;
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(const Point& pt) { SetPoint(pt.x, pt.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }

            T x, y;
        };

        // The game's TextureGlyph vftable (DAT_142eba348) has no symbol-map name,
        // so the copy ctor stores it by hand.
        struct __declspec(novtable) TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
            TextureGlyph() : pImage((*reinterpret_cast<const void* const**>(this) = DAT_142eba348, (Image*)0)), BindIndex(~0u) {}
            TextureGlyph(const TextureGlyph& __that);

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned int BindIndex;
        };

    }

    typedef unsigned __int64 UPInt;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p) { ::new (p) T(); }
        static void ConstructArray(void* p, UPInt count)
        {
            unsigned char* pdata = (unsigned char*)p;
            for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
                Construct(pdata);
        }
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize);
    };

    // src: PC_PDB_2019 0x142136d10
    template <>
    void ArrayData<Render::TextureGlyph, AllocatorLH<Render::TextureGlyph, 261>, ArrayDefaultPolicy>::Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocatorLH<Render::TextureGlyph, 261>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
}
}   // namespace f4m_142136d10
