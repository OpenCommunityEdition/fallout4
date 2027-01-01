#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14212a4f0
// Scaleform::GFx::ImageResource::ImageResource   gfx_imageresource.h:104
namespace f4m_14212a500 {
// src: PC_PDB_2019 0x14212a500
// Scaleform::GFx::ImageResource::ImageResource(Render::ImageSource* pimageSrc, Resource::ResourceUse use)
// (Scaleform/GFx/GFx_LoaderImpl.cpp): an image resource made from an image source; the source is kept and the
// delegate image is left empty until the image is created.

extern const void* const DAT_142eafc20[];   // Scaleform::GFx::Resource vtable
extern const void* const DAT_142eb02b0[];   // Scaleform::GFx::ImageResource vtable
extern const void* const DAT_142eb01e0[];   // Scaleform::GFx::ImageResource::ImageDelegate vtable

namespace Scaleform
{
    // src: Scaleform SDK (AtomicInt: a volatile value)
    template <class T>
    class AtomicInt
    {
    public:
        // Reads the previous value (kept for its volatile access), then stores the new one.
        void Store_Release(T val)
        {
            T old = Value;
            old = Value;
            Value = val;
        }

        volatile T Value;
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Stores the pointer, then reads it back.
        void Store_Release(T* val)
        {
            Value = val;
            T* check = Value;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform SDK (RefCountVImpl: virtual AddRef/Release)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

namespace Render
{
    // src: Scaleform SDK (Render::ImageBase)
    class ImageBase : public RefCountVImpl
    {
    };

    class Texture;

    // src: Scaleform SDK (Render::Image, reduced)
    class Image : public ImageBase
    {
    public:
        Image() : pUpdateSync(0), pInverseMatrix(0) {}
        virtual ~Image();

        AtomicPtr<Texture> pTexture;   // 10
        void* pUpdateSync;          // 18
        void* pInverseMatrix;       // 20
    };

    class ImageSource : public ImageBase
    {
    };
}

namespace GFx
{
    // src: Scaleform SDK (ResourceKey)
    class ResourceKey
    {
    public:
        ResourceKey();

        void* pKeyInterface;   // 00
        void* hKeyData;        // 08
    };

    // src: Scaleform SDK (Resource: ref count and owning library)
    class Resource
    {
    public:
        enum ResourceUse
        {
            Use_None = 0,
            Use_Bitmap = 1
        };

        // The derived class passes its vtable: the base one is in place while the count is set.
        Resource(const void* const* pvtable)
        {
            vfptr = DAT_142eafc20;
            RefCount.Store_Release(1);
            pLib = 0;
            vfptr = pvtable;
        }

        const void* const* vfptr;   // 00
        AtomicInt<int> RefCount;    // 08
        void* pLib;                 // 10
    };

    // src: Scaleform SDK (ImageResource)
    class ImageResource : public Resource
    {
    public:
        // src: Scaleform SDK (ImageResource::ImageDelegate)
        class ImageDelegate : public Render::Image
        {
        public:
            ImageDelegate()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142eb01e0;
            }

            Ptr<Render::Image> pImage;   // 28
        };

        ImageResource(Render::ImageSource* pimageSrc, ResourceUse use) throw();

        void SetImageSource(Render::ImageSource* pimageSrc)
        {
            if (pImage && pImage != &Delegate)
                pImage->Release();
            pImage = pimageSrc;
            Delegate.pImage = 0;
            if (pImage)
                pImage->AddRef();
        }

        Render::ImageBase* pImage;   // 18
        ImageDelegate Delegate;      // 20
        ResourceKey Key;             // 50
        ResourceUse UseType;         // 60
    };

    ImageResource::ImageResource(Render::ImageSource* pimageSrc, ResourceUse use) throw()
        : Resource(DAT_142eb02b0), pImage(0)
    {
        SetImageSource(pimageSrc);
        UseType = use;
    }
}
}
}   // namespace f4m_14212a500

// @f4 0x14212ab40
// Scaleform::GFx::LoaderTask::LoaderTask   gfx_loaderimpl.cpp:286
namespace f4m_14212ab50 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    volatile int m8;
    uint8_t padc[0x4];
    int m10;
    volatile int m14;
    void* m18;
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60;
};

extern unsigned char DAT_142d274a0[];
extern bool DAT_142eb9f00[];
extern unsigned char DAT_142eb9f18[];
void Scaleform_RefCountImpl_AddRef(void*);
void GFx_LoaderImpl_RegisterLoadProcess(void*, Object*);

Object* GFx_LoaderTask_ctor(Object* apArg1, Object2* apArg2, int apArg3)
{
    (&apArg1->m0)[0] = DAT_142d274a0;
    apArg1->m10 = apArg3;
    (&apArg1->m8)[0] = 1;
    (&apArg1->m0)[0] = DAT_142eb9f00;
    apArg1->m14 = 0;
    apArg1->m0 = DAT_142eb9f18;
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2);
    }
    (&apArg1->m18)[0] = apArg2;
    GFx_LoaderImpl_RegisterLoadProcess(apArg2->m60, apArg1);
    return apArg1;
}
}   // namespace f4m_14212ab50

// @f4 0x14212ac20
// Scaleform::GFx::MovieImageLoadTask::MovieImageLoadTask   gfx_loaderimpl.cpp:607
namespace f4m_14212ac30 {
namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

private:
    volatile int RefCount;
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef();
};

class File : public RefCountVImpl
{};

template <class T>
class Ptr
{
public:

    Ptr() : pObject(nullptr) {}

    explicit Ptr(T* object)
    {
        if (object)
        {
            object->AddRef();
        }
        pObject = object;
    }

    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class MovieDataDef : public Resource
{};
class MovieDefImpl : public Resource
{};

class ImageResource;
class MovieDefBindStates;
class LogState;
class ParseControl;
class ProgressHandler;
class TaskManager;
class ImageFileHandlerRegistry;
class ZlibSupportBase;
class ASSupport;
class ResourceWeakLib;
class LoaderTask;

class LoaderImpl
{
public:
    void RegisterLoadProcess(LoaderTask* task);
};

// src: PC_PDB_2019 type layout
class LoadStates : public RefCountVImpl
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    Ptr<ProgressHandler> pProgressHandler;
    Ptr<TaskManager> pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ZlibSupportBase> pZlibSupport;
    Ptr<ASSupport> pAS2Support;
    Ptr<ASSupport> pAS3Support;
    Ptr<ResourceWeakLib> pWeakResourceLib;
    Ptr<LoaderImpl> pLoaderImpl;
};

class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unknown
    };
};

extern const void* const DAT_142d274a0[];
extern const void* const DAT_142eb9f00[];
extern const void* const DAT_142eb9f18[];
extern const void* const DAT_142eba118[];

// src: PC_PDB_2019 type layout
class MovieImageLoadTask
{
public:
    MovieImageLoadTask(MovieDataDef* pdef, MovieDefImpl* pdefImpl, File* pin,
                       FileTypeConstants::FileFormatType format, LoadStates* pls);

private:
    void InitializeTask();


    // src: Reference-count base layout
    struct RefCountStorage
    {
        const void* const* DispatchTable;
        volatile int RefCount;
    };

    // src: Task initialization and the movie image task type
    enum TaskId
    {
        Task_MovieImage = 0x20002
    };

    enum TaskState
    {
        State_Idle
    };

    RefCountStorage RefCountBase;
    TaskId Id;
    volatile TaskState State;
    Ptr<LoadStates> pLoadStates;
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;
};

inline void MovieImageLoadTask::InitializeTask()
{
    RefCountBase.DispatchTable = DAT_142d274a0;
    Id = Task_MovieImage;
    RefCountBase.RefCount = 1;
    RefCountBase.DispatchTable = DAT_142eb9f00;
    State = State_Idle;
}

// src: PC_PDB_2019 0x14212ac30
MovieImageLoadTask::MovieImageLoadTask(MovieDataDef* pdef, MovieDefImpl* pdefImpl, File* pin,
                                       FileTypeConstants::FileFormatType format, LoadStates* pls)
    : pLoadStates((InitializeTask(), RefCountBase.DispatchTable = DAT_142eb9f18, pls))
    , pDef((pls->pLoaderImpl->RegisterLoadProcess(reinterpret_cast<LoaderTask*>(this)),
            RefCountBase.DispatchTable = DAT_142eba118, pdef))
    , pDefImpl(pdefImpl)
    , pImageFile(pin)
    , ImageFormat(format)
    , pImageRes()
{
}
}
}
}   // namespace f4m_14212ac30

// @f4 0x14212b060
// Scaleform::GFx::LoaderImpl::~LoaderImpl   gfx_loaderimpl.cpp:359
namespace f4m_14212b070 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0x2f];
    unsigned char m70; // +0x70
};

extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142eb9f38[];
extern unsigned char DAT_142eb9f48[];
extern unsigned char DAT_142eb9f50[];
extern unsigned char DAT_142eb9f78[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Lock_dtor(void*);
void Scaleform_HashSetBase_dtor(void*);
void GFx_LoaderImpl_CancelLoading(Object*);

void GFx_LoaderImpl_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eb9f48;
    apArg1->m10 = DAT_142eb9f50;
    apArg1->m18 = DAT_142eb9f78;
    GFx_LoaderImpl_CancelLoading(apArg1);
    Scaleform_HashSetBase_dtor(&apArg1->m70);
    Scaleform_Lock_dtor(&apArg1->m40);
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m18 = DAT_142eb9f38;
    apArg1->m10 = DAT_142eae6e8;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_14212b070

// @f4 0x14212b0e0
// Scaleform::GFx::LoaderTask::~LoaderTask   gfx_loaderimpl.cpp:291
namespace f4m_14212b0f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

extern unsigned char DAT_142eb9f00[];
extern unsigned char DAT_142eb9f18[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void GFx_LoaderImpl_UnRegisterLoadProcess(void*, void*);

void GFx_LoaderTask_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eb9f18;
    GFx_LoaderImpl_UnRegisterLoadProcess(apArg1->m18->m60, apArg1);
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb9f00;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_14212b0f0

// @f4 0x14212b1a0
// Scaleform::GFx::MovieImageLoadTask::~MovieImageLoadTask
namespace f4m_14212b1b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x8];
    void* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

extern unsigned char DAT_142eb9f00[];
extern unsigned char DAT_142eb9f18[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void GFx_Resource_Release(void*);
void GFx_LoaderImpl_UnRegisterLoadProcess(void*, void*);

void GFx_MovieImageLoadTask_dtor(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        GFx_Resource_Release(apArg1->m40);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        GFx_Resource_Release(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        GFx_Resource_Release(apArg1->m20);
    }
    Object2* value = apArg1->m18;
    apArg1->m0 = DAT_142eb9f18;
    GFx_LoaderImpl_UnRegisterLoadProcess(value->m60, apArg1);
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb9f00;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_14212b1b0

// @f4 0x14212b8d0
// Scaleform::GFx::LoaderImpl::`scalar deleting destructor'
namespace f4m_14212b8e0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_LoaderImpl_dtor(void*, int);

void* GFx_LoaderImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_LoaderImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b8e0

// @f4 0x14212b910
// Scaleform::GFx::LoaderTask::`scalar deleting destructor'
namespace f4m_14212b920 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb9f00[];
extern unsigned char DAT_142eb9f18[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void GFx_LoaderImpl_UnRegisterLoadProcess(void*, void*);

void* GFx_LoaderTask_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb9f18;
    GFx_LoaderImpl_UnRegisterLoadProcess(apArg1->m18->m60, apArg1);
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb9f00;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b920

// @f4 0x14212b980
// Scaleform::GFx::MovieImageLoadTask::`scalar deleting destructor'
namespace f4m_14212b990 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_MovieImageLoadTask_dtor(void*, int);

void* GFx_MovieImageLoadTask_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_MovieImageLoadTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b990

// @f4 0x14212cfe0
// Scaleform::GFx::LoaderImpl::CreateMovie_LoadState   gfx_loaderimpl.cpp:1395
namespace f4m_14212cff0 {
namespace Scaleform {
class RefCountVImpl;
namespace GFx {
class LoadStates;
class LoaderImpl;
class MovieBindProcess;
class MovieDataDef;
class MovieDefImpl;
}
}
uint8_t * GFx_LoaderImpl_CreateMovie_LoadState(uint8_t *a1,uint8_t *a2,uint32_t a3,uint64_t a4);
namespace Scaleform {
namespace GFx {
class LoadStates {
public:
    void SetRelativePathForDataDef(Scaleform::GFx::MovieDataDef *);
};
class LoaderImpl {
public:
    struct LoadStackItem;
public:
    static Scaleform::GFx::MovieDefImpl * BindMovieAndWait(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::MovieBindProcess *, Scaleform::GFx::LoadStates *, unsigned int, Scaleform::GFx::LoaderImpl::LoadStackItem *);
};
}
class RefCountVImpl {
public:
    void Release();
};
}

uint8_t * GFx_LoaderImpl_CreateMovieDefImpl(uint8_t *, uint8_t *, uint32_t, uint8_t * *, bool, uint8_t *, uint64_t);

uint8_t * GFx_LoaderImpl_CreateMovie_LoadState(uint8_t *a1,uint8_t *a2,uint32_t a3,uint64_t a4)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *home_10;

    if (a2 != (uint8_t *)0x0) {
        ((Scaleform::GFx::LoadStates *)(a1))->SetRelativePathForDataDef((Scaleform::GFx::MovieDataDef *)(a2));
    }
    v3 = (uint8_t *)0x0;
    home_10 = (uint8_t *)0x0;
    v2 = GFx_LoaderImpl_CreateMovieDefImpl(a1,a2,a3,&home_10,false,(uint8_t *)0x0, a4);
    w_v1.v = home_10;
    if (v2 != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(Scaleform::GFx::LoaderImpl::BindMovieAndWait((Scaleform::GFx::MovieDefImpl *)(v2), (Scaleform::GFx::MovieBindProcess *)(home_10), (Scaleform::GFx::LoadStates *)(a1), a3, (Scaleform::GFx::LoaderImpl::LoadStackItem *)((uint8_t *)0x0))));
    }
    if (w_v1.v != (uint8_t *)0x0) {
        ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    }
    return v3;
}
}   // namespace f4m_14212cff0

// @f4 0x14212d0a0
// Scaleform::GFx::LoaderImpl::DetectFileFormat   gfx_loaderimpl.cpp:1500
namespace f4m_14212d0b0 {
extern "C" char* strrchr(const char*, int);

namespace Scaleform {
class File {
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char*, int);
    virtual int Read(unsigned char*, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int, int);
};
class String {
public:
    static int CompareNoCase(const char*, const char*);
};
namespace GFx {
struct FileTypeConstants {
    enum FileFormatType { File_Unopened, File_Unknown, File_SWF, File_GFX,
        File_JPEG = 10, File_PNG, File_GIF, File_TGA, File_DDS, File_PVR = 21,
        File_GXT = 24, File_KTX = 27 };
};
class LoaderImpl : public FileTypeConstants {
public:
    static FileFormatType DetectFileFormat(File* pfile);
};

// src: PC_PDB_2019 0x14212d0b0
FileTypeConstants::FileFormatType LoaderImpl::DetectFileFormat(File* pfile) {
    if (!pfile) return File_Unopened;
    int position = pfile->Tell();
    unsigned char buffer[4] = {0, 0, 0, 0};
    FileFormatType format = File_Unknown;
    if (pfile->Read(buffer, 4) > 0) {
        switch (buffer[0]) {
        case 'C':
        case 'F':
            if (buffer[1] == 'W' && buffer[2] == 'S') format = File_SWF;
            else if (buffer[1] == 'F' && buffer[2] == 'X') format = File_GFX;
            break;
        case 0xff:
            if (buffer[1] == 0xd8) format = File_JPEG;
            break;
        case 0x89:
            if (buffer[1] == 'P' && buffer[2] == 'N' && buffer[3] == 'G') format = File_PNG;
            break;
        case 0xab:
            if (buffer[1] == 'K' && buffer[2] == 'T' && buffer[3] == 'X') format = File_KTX;
            break;
        case 'G':
            if (buffer[1] == 'I' && buffer[2] == 'F' && buffer[3] == '8') format = File_GIF;
            else if (buffer[1] == 'F' && buffer[2] == 'X') format = File_GFX;
            else if (buffer[1] == 'X' && buffer[2] == 'T' && buffer[3] == 0) format = File_GXT;
            break;
        case 'D':
            if (buffer[1] == 'D' && buffer[2] == 'S') format = File_DDS;
            break;
        case 0x34:
            pfile->Seek(44, 0);
            if (pfile->Read(buffer, 3) == 3 && buffer[0] == 'P' && buffer[1] == 'V' && buffer[2] == 'R') format = File_PVR;
            break;
        }
        pfile->Seek(position, 0);
        if (format == File_Unknown) {
            const char* path = pfile->GetFilePath();
            if (path) {
                const char* ext = strrchr(path, '.');
                if (ext && !String::CompareNoCase(ext, ".tga")) format = File_TGA;
            }
        }
    }
    return format;
}
}
}
}   // namespace f4m_14212d0b0

// @f4 0x14212d5e0
// Scaleform::GFx::LoaderImpl::FileFormat2RenderImageFile   gfx_loaderimpl.cpp:1412
namespace f4m_14212d5f0 {
// src: PC_PDB_2019 0x14212d5f0
// Scaleform::GFx::LoaderImpl::FileFormat2RenderImageFile

namespace Scaleform {

namespace Render {
enum ImageFileFormat {
    IFF_Unknown = 0,
    IFF_1 = 1,
    IFF_2 = 2,
    IFF_3 = 3,
    IFF_4 = 4,
    IFF_5 = 5,
    IFF_6 = 6,
    IFF_7 = 7,
    IFF_8 = 8,
    IFF_9 = 9,
    IFF_10 = 10,
    IFF_11 = 11
};
}

namespace GFx {

namespace FileTypeConstants {
enum FileFormatType {
    FFT_0 = 0,
    FFT_10 = 10, FFT_11 = 11, FFT_12 = 12, FFT_13 = 13,
    FFT_14 = 14, FFT_15 = 15, FFT_16 = 16, FFT_17 = 17,
    FFT_18 = 18, FFT_19 = 19, FFT_20 = 20, FFT_21 = 21,
    FFT_22 = 22, FFT_23 = 23, FFT_24 = 24, FFT_25 = 25,
    FFT_26 = 26, FFT_27 = 27
};
}

class LoaderImpl {
public:
    static Scaleform::Render::ImageFileFormat FileFormat2RenderImageFile(
        Scaleform::GFx::FileTypeConstants::FileFormatType format);
};

}
}

using namespace Scaleform;

Render::ImageFileFormat GFx::LoaderImpl::FileFormat2RenderImageFile(
    GFx::FileTypeConstants::FileFormatType format)
{
    switch (format)
    {
    case GFx::FileTypeConstants::FFT_13: return Render::IFF_5;
    case GFx::FileTypeConstants::FFT_14: return Render::IFF_3;
    case GFx::FileTypeConstants::FFT_10: return Render::IFF_2;
    case GFx::FileTypeConstants::FFT_11: return Render::IFF_4;
    case GFx::FileTypeConstants::FFT_23: return Render::IFF_11;
    case GFx::FileTypeConstants::FFT_24: return Render::IFF_8;
    case GFx::FileTypeConstants::FFT_21: return Render::IFF_6;
    case GFx::FileTypeConstants::FFT_27: return Render::IFF_7;
    case GFx::FileTypeConstants::FFT_12: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_15: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_16: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_17: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_18: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_19: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_20: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_22: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_25: return Render::IFF_1;
    case GFx::FileTypeConstants::FFT_26: return Render::IFF_1;
    default: return Render::IFF_1;
    }
}
}   // namespace f4m_14212d5f0

// @f4 0x14212e590
// Scaleform::Render::Text::WordWrapHelper::IsVowel   text_wwhelper.h:121
namespace f4m_14212e5a0 {
namespace Scaleform
{
	int SFtowlower(wchar_t c);

	namespace Render
	{
		namespace Text
		{
			class WordWrapHelper
			{
			public:
				static bool IsVowel(wchar_t c);
			};
		}
	}
}

// src: PC_PDB_2019 0x14212e5a0
bool Scaleform::Render::Text::WordWrapHelper::IsVowel(wchar_t c)
{
	wchar_t lower = (wchar_t)Scaleform::SFtowlower(c);

	if (lower == L'a' || lower == L'e' || lower == L'i' || lower == L'o' || lower == L'u')
		return true;
	return false;
}
}   // namespace f4m_14212e5a0

// @f4 0x14212e6f0
// Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogError   gfx_log.h:244
namespace f4m_14212e700 {
namespace Scaleform
{
// src: PC_PDB_2019 0x1421afb00
class LogMessageId
{
public:
    explicit LogMessageId(unsigned id) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

private:
    // src: reasoned name for the message identifier.
    unsigned Id;
};

// src: RTTI
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    // src: reasoned name for the object's reference count.
    int RefCount;
};

// src: RTTI
class RefCountImpl : public RefCountImplCore
{
};

// src: RTTI
template <class Base, int Stat>
class RefCountBaseStatImpl : public Base
{
};

// src: RTTI
template <class T, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};

// src: PC_PDB_2019 0x1421af8f0
class Log : public RefCountBase<Log, 2>
{
public:
    virtual ~Log();
    // src: PC_PDB_2019 0x1421afb00
    virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, va_list args);
};

extern "C" void* Scaleform_Log_GetGlobalLog();

namespace GFx
{
// src: RTTI
class State : public RefCountBase<State, 2>
{
public:
    virtual ~State();

private:
    // src: reasoned name for the state discriminator.
    unsigned Type;
};

// src: PC_PDB_2019 0x14212e700
template <class T>
class LogBase
{
public:
    void LogError(const char* pfmt, ...) const;

protected:
    // src: PC_PDB_2019 0x14212a040
    virtual bool IsVerboseActionErrors() const;
};

// src: PC_PDB_2019 0x142129bb0
class LogState : public State, public LogBase<LogState>
{
public:
    // src: PC_PDB_2019 0x1420a7dd0
    Log* GetLog() const
    {
        if (!pLog)
            return static_cast<Log*>(Scaleform_Log_GetGlobalLog());
        return pLog;
    }

private:
    // src: reasoned name for the logger held by this state.
    Log* pLog;
};

// src: PC_PDB_2019 0x14212e700
template <>
void LogBase<LogState>::LogError(const char* pfmt, ...) const
{
    va_list args;
    va_start(args, pfmt);

    const void* stateAddress = this;
    if (this)
        stateAddress = &static_cast<const LogState&>(*this);

    const LogState* state = static_cast<const LogState*>(stateAddress);
    Log* log = state->GetLog();

    // src: reasoned name for the general error message identifier.
    const LogMessageId logError(0x31000);
    log->LogMessageVarg(logError, pfmt, args);

    va_end(args);
}
}
}
}   // namespace f4m_14212e700

// @f4 0x14212e7d0
// Scaleform::GFx::Translator::OnBidirectionalText   gfx_loaderimpl.cpp:1799
namespace f4m_14212e7e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp, Translator::OnBidirectionalText
// src: PC_PDB_2019 0x14212e7e0

extern const unsigned short Scaleform_UnicodeDirectionNeutralBits[];   // UnicodeDirectionNeutralBits
extern const unsigned short Scaleform_UnicodeRightToLeftBits[];   // UnicodeRightToLeftBits

typedef size_t UPInt;

inline int UnicodeCharIs(const unsigned short* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) return 0;
    if (offset == 1) return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}
inline int SFisRightToLeft(wchar_t charCode) { return UnicodeCharIs(Scaleform_UnicodeRightToLeftBits, charCode); }
inline int SFisDirNeutral(wchar_t charCode) { return UnicodeCharIs(Scaleform_UnicodeDirectionNeutralBits, charCode); }

namespace Scaleform { namespace GFx {

class Translator
{
public:
    virtual bool OnBidirectionalText(const wchar_t* text, UPInt textLen, wchar_t* newText,
                                     unsigned* indexMap, bool* mirrorBits);
};

bool Translator::OnBidirectionalText(const wchar_t* text, UPInt textLen, wchar_t* newText,
                                     unsigned* indexMap, bool* mirrorBits)
{
    bool retv = false;
    int prevR2L = false;
    for (UPInt i = 0, j = textLen - 1; i < textLen; )
    {
        int r2l = SFisRightToLeft(text[i]);
        retv = r2l || retv;
        int neut = SFisDirNeutral(text[i]);
        int nextR2L = r2l;
        if (i + 1 < textLen)
            nextR2L = SFisRightToLeft(text[i + 1]);
        if (r2l || neut)
        {
            if ((prevR2L || nextR2L) && neut)
            {
                switch(text[i])
                {
                case '(': newText[j] = ')'; break;
                case ')': newText[j] = '('; break;
                case '[': newText[j] = ']'; break;
                case ']': newText[j] = '['; break;
                case '<': newText[j] = '>'; break;
                case '>': newText[j] = '<'; break;
                case '{': newText[j] = '}'; break;
                case '}': newText[j] = '{'; break;
                default:
                    newText[j] = text[i];
                }
            }
            else
                newText[j] = text[i];
            indexMap[j] = (unsigned)i;
            mirrorBits[j] = false;
            --j; ++i;
        }
        else
        {
            UPInt lrTxtLen = 1;
            UPInt trailingNeutrals = 0;
            for (UPInt k = i + 1; k < textLen && !SFisRightToLeft(text[k]); ++k, ++lrTxtLen)
            {
                if (SFisDirNeutral(text[k]))
                    ++trailingNeutrals;
                else
                    trailingNeutrals = 0;
            }
            lrTxtLen -= trailingNeutrals;
            for (UPInt jj = j - lrTxtLen + 1; jj <= j; ++jj, ++i)
            {
                newText[jj] = text[i];
                indexMap[jj] = (unsigned)i;
                mirrorBits[jj] = false;
            }
            j -= lrTxtLen;
        }
        if (!neut)
            prevR2L = r2l;
    }
    return retv;
}

}}
}   // namespace f4m_14212e7e0

// @f4 0x14212ebe0
// Scaleform::GFx::Translator::OnWordWrapping   gfx_loaderimpl.cpp:1706
namespace f4m_14212ebf0 {
// src: PC_PDB_2019 0x14212ebf0
// virtual bool Scaleform::GFx::Translator::OnWordWrapping(Scaleform::GFx::Translator::LineFormatDesc* pdesc)

namespace Scaleform
{
int Scaleform_SFtowlower(wchar_t c); // SFtowlower
int Scaleform_SFiswspace(wchar_t c); // SFiswspace

namespace Render
{
namespace Text
{
class WordWrapHelper
{
public:
    // FindWordWrapPos
    static size_t Text_WordWrapHelper_FindWordWrapPos(unsigned wwMode, size_t wordWrapPos, const wchar_t* pparaText, size_t paraLen,
                                size_t lineStartPos, size_t lineLen);
};
}
}

namespace GFx
{
class Translator
{
public:
    enum WordWrappingType
    {
        WWT_Default = 0,
        WWT_Asian = 1,
        WWT_Prohibition = 2,
        WWT_NoHangulWrap = 4,
        WWT_Hyphenation = 8
    };

    struct LineFormatDesc
    {
        const wchar_t* pParaText;
        size_t ParaTextLen;
        const float* pWidths;
        size_t LineStartPos;
        size_t NumCharsInLine;
        float VisibleRectWidth;
        float CurrentLineWidth;
        float LineWidthBeforeWordWrap;
        float DashSymbolWidth;
        uint8_t Alignment;
        size_t ProposedWordWrapPoint;
        bool UseHyphenation;
    };

    bool OnWordWrapping(LineFormatDesc* pdesc);

    void* pStateVtable;
    int32_t RefCount;
    int32_t StateType;
    void* pStateData;
    unsigned WWMode;
};

bool Translator::OnWordWrapping(LineFormatDesc* pdesc)
{
    if (WWMode == WWT_Default)
        return false;

    if ((WWMode & (WWT_Asian | WWT_Prohibition | WWT_NoHangulWrap)) && pdesc->NumCharsInLine > 0)
    {
        const size_t wordWrapPos = Render::Text::WordWrapHelper::Text_WordWrapHelper_FindWordWrapPos(
            WWMode, pdesc->ProposedWordWrapPoint, pdesc->pParaText, pdesc->ParaTextLen, pdesc->LineStartPos,
            pdesc->NumCharsInLine);
        if (wordWrapPos != size_t(-1))
        {
            pdesc->ProposedWordWrapPoint = wordWrapPos;
            return true;
        }
        return false;
    }
    if ((WWMode & WWT_Hyphenation) && pdesc->ProposedWordWrapPoint > 0)
    {
        const size_t proposedPos = pdesc->ProposedWordWrapPoint;
        const wchar_t* pstr = pdesc->pParaText + pdesc->LineStartPos;
        size_t i = pdesc->NumCharsInLine;
        const size_t wordStartPos = Scaleform_SFiswspace(pstr[proposedPos - 1]) ? proposedPos : 0;
        for (; i > wordStartPos; --i)
        {
            const wchar_t c = static_cast<wchar_t>(Scaleform_SFtowlower(pstr[i - 1]));
            if (c == L'a' || c == L'e' || c == L'i' || c == L'o' || c == L'u')
            {
                if (pdesc->VisibleRectWidth > pdesc->pWidths[i - 1] + pdesc->DashSymbolWidth)
                {
                    pdesc->ProposedWordWrapPoint = i;
                    pdesc->UseHyphenation = true;
                    return true;
                }
            }
        }
    }
    return false;
}
}
}
}   // namespace f4m_14212ebf0

// @f4 0x14212f590
// Scaleform::SFiswspace   sf_std.h:400
namespace f4m_14212f5a0 {
extern uint16_t Scaleform_UnicodeSpaceBits[];

uint32_t Scaleform_SFiswspace(wchar_t character)
{
    uint32_t kind = Scaleform_UnicodeSpaceBits[character >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (character >> 4) & 0xf;
    uint32_t index = character & 0xf;
    uint32_t bits = Scaleform_UnicodeSpaceBits[kind + field];
    return (bits & (1u << index)) != 0;
}
}   // namespace f4m_14212f5a0

// @f4 0x14212f650
// Scaleform::GFx::ExporterInfoImpl::SetData   gfx_loaderimpl.cpp:64
namespace f4m_14212f660 {
// src: PC_PDB_2019 0x14212f660
// Scaleform::GFx::ExporterInfoImpl::SetData

namespace Scaleform {

struct String {
    uint64_t Size;
    void operator=(const char* text);
};

struct ArrayDefaultPolicy {};

template <class T, int Growth>
struct AllocatorGH {};

template <class T, class Allocator, class Policy>
struct ArrayData {
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    void Resize(uint64_t count);
};

template <class T, int Growth, class Policy>
struct Array {
    ArrayData<T, AllocatorGH<T, Growth>, ArrayDefaultPolicy> Data;
};

struct AllocatorVTable {
    void* Reserved[12];
    void (*Deallocate)(void* instance, void* block);
};

struct AllocatorInstance {
    AllocatorVTable* VTable;
};

extern AllocatorInstance* Scaleform_Memory_pGlobalHeap;

}  // namespace Scaleform

namespace Scaleform {
namespace GFx {
namespace FileTypeConstants {
enum FileFormatType : int {
    SWF = 0,
};
}

class ExporterInfoImpl {
public:
    void SetData(unsigned short version, FileTypeConstants::FileFormatType format,
                 const char* pname, const char* pprefix, unsigned int flags,
                 const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets);

private:
    FileTypeConstants::FileFormatType Format;
    uint64_t PrefixSize;
    uint64_t SWFNameSize;
    unsigned short Version;
    unsigned int Flags;
    String Prefix;
    String SWFName;
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;
};

void ExporterInfoImpl::SetData(unsigned short version, FileTypeConstants::FileFormatType format,
                               const char* pname, const char* pprefix, unsigned int flags,
                               const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets) {
    Version = version;
    Format = format;
    Prefix = pprefix ? pprefix : "";
    SWFName = pname ? pname : "";
    SWFNameSize = (SWFName.Size & ~3ull) + 12;
    PrefixSize = (Prefix.Size & ~3ull) + 12;
    Flags = flags;
    if (codeOffsets) {
        CodeOffsets.Data.Resize(codeOffsets->Data.Size);
        for (uint64_t i = 0; i < CodeOffsets.Data.Size; ++i)
            CodeOffsets.Data.Data[i] = codeOffsets->Data.Data[i];
    } else {
        if (CodeOffsets.Data.Size > 0) {
            if ((CodeOffsets.Data.Capacity & ~1ull) > 0) {
                void* block = CodeOffsets.Data.Data;
                if (block) {
                    AllocatorInstance* allocator = Scaleform_Memory_pGlobalHeap;
                    allocator->VTable->Deallocate(allocator, block);
                    CodeOffsets.Data.Data = nullptr;
                }
                CodeOffsets.Data.Capacity = 0;
            }
        }
        CodeOffsets.Data.Size = 0;
    }
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14212f660

// @f4 0x14212f7c0
// Scaleform::GFx::Translator::TranslateInfo::SetResult   gfx_loaderimpl.cpp:1782
namespace f4m_14212f7d0 {
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);
extern void Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Translator_TranslateInfo_SetResult(int64_t argument1,int64_t argument2,int64_t argument3)
{
  int value1;

  if (argument2 != 0) {
    if (argument3 == -1) {
      argument3 = -1;
      do {
        argument3 = argument3 + 1;
      } while (*(char *)(argument2 + argument3) != '\0');
    }
    value1 = (int)Scaleform_UTF8Util_GetLength((uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_WStringBuffer_Resize((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)((int64_t)(value1 + 1)));
    Scaleform_UTF8Util_DecodeString((uint64_t)(**(uint64_t **)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(argument3));
    *(uint8_t *)(argument1 + 0x18) = *(uint8_t *)(argument1 + 0x18) | 1;
  }
  return;
}
}   // namespace f4m_14212f7d0

// @f4 0x142b15db0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_refcount.h:422
namespace f4m_142b15dc0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b15dc0
