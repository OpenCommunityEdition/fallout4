#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14235e7e0
// Scaleform::SysFile::SysFile   sf_sysfile.cpp:92
namespace f4m_14235e7f0 {
extern "C" {
    extern void* DAT_142d274a0;
    extern float DAT_142efffc0;
    extern void Scaleform_SysFile_Open(void* a);
}

struct RefCountImplCore_Scaleform {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" RefCountImplCore_Scaleform* Scaleform_SysFile_ctor(RefCountImplCore_Scaleform* self)
{
    self->vtable = &DAT_142d274a0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = 1;
    self->unk10 = nullptr;
    void* v = (void*)&DAT_142efffc0;
    self->vtable = v;
    Scaleform_SysFile_Open(self);
    return self;
}
}   // namespace f4m_14235e7f0

// @f4 0x14235e930
// Scaleform::SysFile::`scalar deleting destructor'
namespace f4m_14235e940 {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct FUN_14235e8f0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" FUN_14235e8f0_Struct* Scaleform_SysFile_scalar_deleting_destructor(FUN_14235e8f0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk10;
    if (ptr != nullptr) {
        Scaleform_RefCountImpl_Release(ptr);
    }
    Scaleform_RefCountImplCore_dtor(self);
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(&Scaleform_Memory_pGlobalHeap);
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0xc]);
        func(mgr, self);
    }
    return self;
}
}   // namespace f4m_14235e940

// @f4 0x14235ea20
// Scaleform::SysFile::Close   sf_sysfile.cpp:142
namespace f4m_14235ea30 {
extern const void* const DAT_142f00060[];   // Scaleform::UnopenedFile vtable

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    struct AllocInfo;

    // src: Scaleform (MemoryHeap, slots up to Alloc)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(UPInt arena, void* sysAlloc);
        virtual void DestroyArena(UPInt arena);
        virtual bool ArenaIsEmpty(UPInt arena);
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
        virtual void SetLimitHandler(void* handler);
        virtual void SetLimit(UPInt newLimit);
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform (RefCountVImpl)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void Release();
    };

    // src: Scaleform (File interface)
    class File : public RefCountVImpl
    {
    public:
        virtual const char* GetFilePath();
        virtual bool IsValid();
        virtual bool IsWritable();
        virtual int Tell();
        virtual __int64 LTell();
        virtual int GetLength();
        virtual __int64 LGetLength();
        virtual int GetErrorCode();
        virtual int Write(const unsigned char* pbuffer, int numBytes);
        virtual int Read(unsigned char* pbuffer, int numBytes);
        virtual int SkipBytes(int numBytes);
        virtual int BytesAvailable();
        virtual bool Flush();
        virtual int Seek(int offset, int origin);
        virtual int SeekToBegin();
        virtual __int64 LSeek(__int64 offset, int origin);
        virtual bool ChangeSize(int newSize);
        virtual int CopyFromStream(File* pstream, int byteSize);
        virtual bool Close();

        void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void*) {}
    };

    // src: Scaleform (UnopenedFile: placeholder file that is never valid)
    class __declspec(novtable) UnopenedFile : public RefCountImplCore
    {
    public:
        UnopenedFile() { *reinterpret_cast<const void* const**>(this) = DAT_142f00060; }

        void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void*) {}
    };

    // src: Scaleform (DelegatedFile)
    class DelegatedFile : public File
    {
    public:
        File* pFile;   // 10  (Ptr<File>)
    };

    // src: PC_PDB_2019 0x14235ea30
    class SysFile : public DelegatedFile
    {
    public:
        virtual bool Close();
    };

    bool SysFile::Close()
    {
        if (IsValid())
        {
            pFile->Close();
            File* punopened = reinterpret_cast<File*>(new UnopenedFile);
            if (pFile)
                static_cast<RefCountVImpl*>(pFile)->Release();
            pFile = punopened;
            return true;
        }
        return false;
    }
}
}   // namespace f4m_14235ea30

// @f4 0x14235ec60
// Scaleform::SysFile::Open   sf_sysfile.cpp:100
namespace f4m_14235ec70 {
// Scaleform's global heap: slot 10 allocates.  src: modding community (Scaleform::MemoryHeap)
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Alloc(size_t size, void* info);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
// src: RTTI
class RefCountImplCore {
public:
    RefCountImplCore() : refCount(1) {}
    virtual ~RefCountImplCore();
    volatile int refCount;  // updated atomically by AddRef/Release
};
}

// Vtable of the placeholder object stored when loading fails (0x142f00060, no RTTI of its own).
extern void* DAT_142f00060[];

// The placeholder: a bare reference count whose constructor installs the placeholder vtable.
class EmptyRefCounted : public Scaleform::RefCountImplCore {
public:
    EmptyRefCounted() { *(void***)this = DAT_142f00060; }
};

// A loaded object: slot 2 reports whether it is usable.
class Loaded {
public:
    virtual void v00();
    virtual void v01();
    virtual bool IsValid();
};

Loaded* Scaleform_FileFILEOpen(void* source, uint32_t flags, int mode);
void Scaleform_RefCountImpl_Release(Loaded* object);
Loaded* Scaleform_BufferedFile_ctor(void* memory, Loaded* inner);

struct Loader {
    uint8_t pad[0x10];
    Loaded* object;

    void Set(Loaded* value)
    {
        if (object)
            Scaleform_RefCountImpl_Release(object);
        object = value;
    }
};

// Loads the object; with flag 0x20 the result is wrapped in a 0x38-byte holder. On failure an empty
// placeholder is stored and false returned.
bool Scaleform_SysFile_Open(Loader* self, void* source, uint32_t flags, int mode)
{
    self->Set(Scaleform_FileFILEOpen(source, flags, mode));
    if (self->object && self->object->IsValid()) {
        if (flags & 0x20) {
            void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x38, 0);
            self->Set(memory ? Scaleform_BufferedFile_ctor(memory, self->object) : 0);
        }
        return true;
    }
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x10, 0);
    self->Set(memory ? (Loaded*)new (memory) EmptyRefCounted : 0);
    return false;
}
}   // namespace f4m_14235ec70
