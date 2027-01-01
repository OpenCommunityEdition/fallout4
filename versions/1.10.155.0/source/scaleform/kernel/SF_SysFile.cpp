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

// @f4 0x14235e8e0
// Scaleform::DelegatedFile::`scalar deleting destructor'
namespace f4m_14235e8f0 {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct FUN_14235e8f0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" FUN_14235e8f0_Struct* Scaleform_DelegatedFile_scalar_deleting_destructor(FUN_14235e8f0_Struct* self, uint32_t flags)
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
}   // namespace f4m_14235e8f0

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

// @f4 0x14235e980
// Scaleform::UnopenedFile::`scalar deleting destructor'
namespace f4m_14235e990 {
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* DAT_142f00060;

struct Cls_1423281a0 {
    void* vtable;
};

extern "C" Cls_1423281a0* Scaleform_UnopenedFile_scalar_deleting_destructor(Cls_1423281a0* self, uint32_t flags)
{
    self->vtable = &DAT_142f00060;
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_14235e990

// @f4 0x14235e9d0
// Scaleform::DelegatedFile::BytesAvailable   sf_file.h:319
namespace f4m_14235e9e0 {
// Scaleform_DelegatedFile_BytesAvailable: calls virtual function 12 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235e9e0 {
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
    virtual void Unk0C();  // 60
};

struct Object_14235e9e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235e9e0* inner;  // 10

    void Scaleform_DelegatedFile_BytesAvailable();
};

void Object_14235e9e0::Scaleform_DelegatedFile_BytesAvailable()
{
    inner->Unk0C();
}
}   // namespace f4m_14235e9e0

// @f4 0x14235e9e0
// Scaleform::UnopenedFile::BytesAvailable   sf_sysfile.cpp:54
namespace f4m_14235e9f0 {
// Returns zero.
int Scaleform_UnopenedFile_BytesAvailable() { return 0; }
}   // namespace f4m_14235e9f0

// @f4 0x14235e9f0
// Scaleform::DelegatedFile::ChangeSize   sf_file.h:328
namespace f4m_14235ea00 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void target();
};
struct Obj {
    char m_pad[0x10];
    Base* m_obj;
};

void Scaleform_DelegatedFile_ChangeSize(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14235ea00

// @f4 0x14235ea00
// Scaleform::UnopenedFile::ChangeSize   sf_sysfile.cpp:59
namespace f4m_14235ea10 {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_ChangeSize()
{
    return false;
}
}   // namespace f4m_14235ea10

// @f4 0x14235ea10
// Scaleform::DelegatedFile::Close   sf_file.h:332
namespace f4m_14235ea20 {
// The object reached through the field at 0x10 is polymorphic; the call is made
// through vtable slot 0x98 (index 19).
struct ForwardTarget {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void forward();
};

struct ForwardHolder {
    void* unused0;
    void* unused8;
    ForwardTarget* target;
};

void Scaleform_DelegatedFile_Close(ForwardHolder* holder)
{
    holder->target->forward();
}
}   // namespace f4m_14235ea20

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

// @f4 0x14235eab0
// Scaleform::UnopenedFile::Close   sf_sysfile.cpp:61
namespace f4m_14235eac0 {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_Close()
{
    return false;
}
}   // namespace f4m_14235eac0

// @f4 0x14235eac0
// Scaleform::UnopenedFile::CloseCancel   sf_sysfile.cpp:62
namespace f4m_14235ead0 {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_CloseCancel()
{
    return false;
}
}   // namespace f4m_14235ead0

// @f4 0x14235ead0
// Scaleform::DelegatedFile::CopyFromStream   sf_file.h:329
namespace f4m_14235eae0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void target();
};
struct Obj {
    char m_pad[0x10];
    Base* m_obj;
};

void Scaleform_DelegatedFile_CopyFromStream(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14235eae0

// @f4 0x14235eae0
// Scaleform::UnopenedFile::CopyFromStream   sf_sysfile.cpp:60
namespace f4m_14235eaf0 {
int Scaleform_UnopenedFile_CopyFromStream()
{
    return -1;
}
}   // namespace f4m_14235eaf0

// @f4 0x14235eaf0
// Scaleform::DelegatedFile::Flush   sf_file.h:321
namespace f4m_14235eb00 {
// Scaleform_DelegatedFile_Flush: calls virtual function 13 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235eb00 {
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
    virtual void Unk0D();  // 68
};

struct Object_14235eb00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235eb00* inner;  // 10

    void Scaleform_DelegatedFile_Flush();
};

void Object_14235eb00::Scaleform_DelegatedFile_Flush()
{
    inner->Unk0D();
}
}   // namespace f4m_14235eb00

// @f4 0x14235eb00
// Scaleform::UnopenedFile::Flush   sf_sysfile.cpp:55
namespace f4m_14235eb10 {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_Flush()
{
    return false;
}
}   // namespace f4m_14235eb10

// @f4 0x14235eb10
// Scaleform::DelegatedFile::GetErrorCode   sf_file.h:311
namespace f4m_14235eb20 {
// Scaleform_DelegatedFile_GetErrorCode: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235eb20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_14235eb20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235eb20* inner;  // 10

    void Scaleform_DelegatedFile_GetErrorCode();
};

void Object_14235eb20::Scaleform_DelegatedFile_GetErrorCode()
{
    inner->Unk08();
}
}   // namespace f4m_14235eb20

// @f4 0x14235eb20
// Scaleform::SysFile::GetErrorCode   sf_sysfile.cpp:131
namespace f4m_14235eb30 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual uint32_t unknown040();
};

struct Container
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

uint32_t Scaleform_SysFile_GetErrorCode(Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        return object->unknown040();
    return 0x1001;
}
}   // namespace f4m_14235eb30

// @f4 0x14235eb40
// Scaleform::UnopenedFile::GetErrorCode   sf_sysfile.cpp:48
namespace f4m_14235eb50 {
// Returns the fixed value 0x1001; what the value means is not known yet.
int Scaleform_UnopenedFile_GetErrorCode()
{
    return 0x1001;
}
}   // namespace f4m_14235eb50

// @f4 0x14235eb50
// Scaleform::DelegatedFile::GetFilePath   sf_file.h:296
namespace f4m_14235eb60 {
// Scaleform_DelegatedFile_GetFilePath: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235eb60 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_14235eb60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235eb60* inner;  // 10

    void Scaleform_DelegatedFile_GetFilePath();
};

void Object_14235eb60::Scaleform_DelegatedFile_GetFilePath()
{
    inner->Unk01();
}
}   // namespace f4m_14235eb60

// @f4 0x14235eb60
// Scaleform::UnopenedFile::GetFilePath   sf_sysfile.cpp:35
namespace f4m_14235eb70 {
// Returns zero.
int Scaleform_UnopenedFile_GetFilePath() { return 0; }
}   // namespace f4m_14235eb70

// @f4 0x14235eb70
// Scaleform::UnopenedFile::GetLength   sf_sysfile.cpp:44
namespace f4m_14235eb80 {
// Returns zero.
int Scaleform_UnopenedFile_GetLength() { return 0; }
}   // namespace f4m_14235eb80

// @f4 0x14235eb80
// Scaleform::DelegatedFile::IsValid   sf_file.h:299
namespace f4m_14235eb90 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool Scaleform_DelegatedFile_IsValid() const;
};

// True when there is a part and it says yes.
bool Owner::Scaleform_DelegatedFile_IsValid() const
{
    return part && part->Check();
}
}   // namespace f4m_14235eb90

// @f4 0x14235ebb0
// Scaleform::SysFile::IsValid   sf_sysfile.cpp:138
namespace f4m_14235ebc0 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool Scaleform_SysFile_IsValid() const;
};

// True when there is a part and it says yes.
bool Owner::Scaleform_SysFile_IsValid() const
{
    return part && part->Check();
}
}   // namespace f4m_14235ebc0

// @f4 0x14235ebe0
// Scaleform::UnopenedFile::IsValid   sf_sysfile.cpp:38
namespace f4m_14235ebf0 {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_IsValid()
{
    return false;
}
}   // namespace f4m_14235ebf0

// @f4 0x14235ebf0
// Scaleform::DelegatedFile::IsWritable   sf_file.h:300
namespace f4m_14235ec00 {
// Scaleform_DelegatedFile_IsWritable: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235ec00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_14235ec00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235ec00* inner;  // 10

    void Scaleform_DelegatedFile_IsWritable();
};

void Object_14235ec00::Scaleform_DelegatedFile_IsWritable()
{
    inner->Unk03();
}
}   // namespace f4m_14235ec00

// @f4 0x14235ec00
// Scaleform::UnopenedFile::IsWritable   sf_sysfile.cpp:39
namespace f4m_14235ec10 {
// Always false (a trivial override).
bool Scaleform_UnopenedFile_IsWritable()
{
    return false;
}
}   // namespace f4m_14235ec10

// @f4 0x14235ec10
// Scaleform::UnopenedFile::LGetLength   sf_sysfile.cpp:45
namespace f4m_14235ec20 {
// Returns zero.
int Scaleform_UnopenedFile_LGetLength() { return 0; }
}   // namespace f4m_14235ec20

// @f4 0x14235ec20
// Scaleform::DelegatedFile::LSeek   sf_file.h:325
namespace f4m_14235ec30 {
// Scaleform_DelegatedFile_LSeek: calls virtual function 15 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235ec30 {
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
    virtual void Unk0F();  // 78
};

struct Object_14235ec30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235ec30* inner;  // 10

    void Scaleform_DelegatedFile_LSeek();
};

void Object_14235ec30::Scaleform_DelegatedFile_LSeek()
{
    inner->Unk0F();
}
}   // namespace f4m_14235ec30

// @f4 0x14235ec30
// Scaleform::UnopenedFile::LSeek   sf_sysfile.cpp:57
namespace f4m_14235ec40 {
// Returns the not-found marker used by the lookups of this file.
int64_t Scaleform_UnopenedFile_LSeek(void)
{
    return -1;
}
}   // namespace f4m_14235ec40

// @f4 0x14235ec40
// Scaleform::DelegatedFile::LTell   sf_file.h:304
namespace f4m_14235ec50 {
// Scaleform_DelegatedFile_LTell: calls virtual function 5 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235ec50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_14235ec50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235ec50* inner;  // 10

    void Scaleform_DelegatedFile_LTell();
};

void Object_14235ec50::Scaleform_DelegatedFile_LTell()
{
    inner->Unk05();
}
}   // namespace f4m_14235ec50

// @f4 0x14235ec50
// Scaleform::UnopenedFile::LTell   sf_sysfile.cpp:43
namespace f4m_14235ec60 {
// Returns zero.
int Scaleform_UnopenedFile_LTell() { return 0; }
}   // namespace f4m_14235ec60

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

// @f4 0x14235ed70
// Scaleform::UnopenedFile::Read   sf_sysfile.cpp:52
namespace f4m_14235ed80 {
int Scaleform_UnopenedFile_Read()
{
    return -1;
}
}   // namespace f4m_14235ed80

// @f4 0x14235ed80
// Scaleform::DelegatedFile::Seek   sf_file.h:324
namespace f4m_14235ed90 {
// Scaleform_DelegatedFile_Seek: calls virtual function 14 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235ed90 {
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
    virtual void Unk0E();  // 70
};

struct Object_14235ed90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235ed90* inner;  // 10

    void Scaleform_DelegatedFile_Seek();
};

void Object_14235ed90::Scaleform_DelegatedFile_Seek()
{
    inner->Unk0E();
}
}   // namespace f4m_14235ed90

// @f4 0x14235ed90
// Scaleform::UnopenedFile::Seek   sf_sysfile.cpp:56
namespace f4m_14235eda0 {
// Always returns -1.
int32_t Scaleform_UnopenedFile_Seek()
{
    return -1;
}
}   // namespace f4m_14235eda0

// @f4 0x14235eda0
// Scaleform::DelegatedFile::SkipBytes   sf_file.h:317
namespace f4m_14235edb0 {
// Scaleform_DelegatedFile_SkipBytes: calls virtual function 11 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235edb0 {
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
    virtual void Unk0B();  // 58
};

struct Object_14235edb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235edb0* inner;  // 10

    void Scaleform_DelegatedFile_SkipBytes();
};

void Object_14235edb0::Scaleform_DelegatedFile_SkipBytes()
{
    inner->Unk0B();
}
}   // namespace f4m_14235edb0

// @f4 0x14235edb0
// Scaleform::UnopenedFile::SkipBytes   sf_sysfile.cpp:53
namespace f4m_14235edc0 {
// Returns zero.
int Scaleform_UnopenedFile_SkipBytes() { return 0; }
}   // namespace f4m_14235edc0

// @f4 0x14235edc0
// Scaleform::DelegatedFile::Tell   sf_file.h:303
namespace f4m_14235edd0 {
// Scaleform_DelegatedFile_Tell: calls virtual function 4 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235edd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_14235edd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235edd0* inner;  // 10

    void Scaleform_DelegatedFile_Tell();
};

void Object_14235edd0::Scaleform_DelegatedFile_Tell()
{
    inner->Unk04();
}
}   // namespace f4m_14235edd0

// @f4 0x14235edd0
// Scaleform::UnopenedFile::Tell   sf_sysfile.cpp:42
namespace f4m_14235ede0 {
// Returns zero.
int Scaleform_UnopenedFile_Tell() { return 0; }
}   // namespace f4m_14235ede0

// @f4 0x14235ede0
// Scaleform::UnopenedFile::Write   sf_sysfile.cpp:51
namespace f4m_14235edf0 {
int Scaleform_UnopenedFile_Write()
{
    return -1;
}
}   // namespace f4m_14235edf0
