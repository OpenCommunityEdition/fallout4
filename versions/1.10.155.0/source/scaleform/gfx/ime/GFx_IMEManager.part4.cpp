#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1422e2870
// Scaleform::GFx::IMEManagerBase::~IMEManagerBase   gfx_imemanager.cpp:19
namespace f4m_1422e2880 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* p);
};

// The global heap.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountNTSImpl {
public:
    void Release() const;
};

// Thread-safe virtual reference count (Release out of line).
class RefCountVImpl {
public:
    void Scaleform_RefCountImpl_Release();
};

// Destructor of the state's reference-count base.
void Scaleform_RefCountImplCore_dtor(void* apObject);

namespace GFx {

class ASIMEManager : public RefCountVImpl {
};

class TextField : public RefCountNTSImpl {
};

class Movie;
class Loader;
class Log;

struct StringData {
    uint64_t Size;
    long RefCount;
};

// Movie to IME manager hash (its destructor is out of line).
struct MovieIMEManagerHash {
    void* pTable;

    void Scaleform_HashSetBase_dtor();
};

// Vtables of IMEManagerBase and State.
extern const void* DAT_142ee7fe0[];
extern const void* DAT_142eb8ff8[];

class IMEManagerBase {
public:
    const void* const* vtable;
    uint8_t unk08[0x10];
    ASIMEManager* pASIMEManager;          // 18
    Movie* pMovie;                        // 20
    Loader* pLoader;                      // 28
    TextField* pTextField;                // 30
    int64_t CursorPosition;               // 38
    uintptr_t CandidateSwfPath;           // 40
    bool IMEDisabled;                     // 48
    MovieIMEManagerHash MovieASIMEManagerHash;  // 50
    bool bCheckIMEExists;                 // 58
    Log* pLog;                            // 60

    void GFx_IMEManagerBase_dtor();
};

// Destructor: drops the active IME manager, destroys the members, then runs the State destructor.
void IMEManagerBase::GFx_IMEManagerBase_dtor()
{
    vtable = DAT_142ee7fe0;
    if (pASIMEManager)
        pASIMEManager->Scaleform_RefCountImpl_Release();
    pASIMEManager = 0;

    MovieASIMEManagerHash.Scaleform_HashSetBase_dtor();

    StringData* data = reinterpret_cast<StringData*>(CandidateSwfPath & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(&data->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(data);

    if (pTextField)
        pTextField->Release();
    if (pASIMEManager)
        pASIMEManager->Scaleform_RefCountImpl_Release();

    vtable = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(this);
}

}
}
}   // namespace f4m_1422e2880

// @f4 0x1422e2c60
// Scaleform::GFx::ASIMEManager::IMEFuncHandler::`scalar deleting destructor'
namespace f4m_1422e2c70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142d274e0[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* ASIMEManager_IMEFuncHandler_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d274e0;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e2c70

// @f4 0x1422e2f80
// Scaleform::GFx::IMEManagerBase::ClearActiveMovie   gfx_imemanager.cpp:239
namespace f4m_1422e2f90 {
struct ResourceHolder1422e2f90_1422e2f90
{
    void** vtable;              
    uint64_t unk08;
    uint64_t unk10;
    void* callbackObject;       
    void* pendingList;          
    uint64_t unk28;
    void* allocatedObject;      
};

void Scaleform_HashSetBase_RemoveAlt(void* owner, void* list);
void Scaleform_RefCountNTSImpl_Release(void* object);

void GFx_IMEManagerBase_ClearActiveMovie(ResourceHolder1422e2f90_1422e2f90* holder)
{
    if (holder->pendingList != 0)
    {
        Scaleform_HashSetBase_RemoveAlt((uint8_t*)holder + 0x50, &holder->pendingList);

        void* callback = holder->callbackObject;
        if (callback != 0)
        {
            void** vtable = *(void***)callback;
            ((void (*)(void*))vtable[1])(callback);
        }

        void* allocated = holder->allocatedObject;
        if (allocated != 0)
            Scaleform_RefCountNTSImpl_Release(allocated);

        holder->allocatedObject = 0;
        holder->pendingList = 0;
        void** vtable = holder->vtable;
        ((void (*)(ResourceHolder1422e2f90_1422e2f90*))vtable[0x17])(holder);
    }
}
}   // namespace f4m_1422e2f90

// @f4 0x1422e3000
// Scaleform::GFx::IMEManagerBase::DoFinalize   gfx_imemanager.cpp:329
namespace f4m_1422e3010 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

void Scaleform_RefCountNTSImpl_Release(void*);

void GFx_IMEManagerBase_DoFinalize(Object* apArg1)
{
    apArg1->vf24();
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m30);
    }
    apArg1->m30 = 0;
}
}   // namespace f4m_1422e3010

// @f4 0x1422e3090
// Scaleform::GFx::IMEManagerBase::FinalizeComposition   gfx_imemanager.cpp:64
namespace f4m_1422e30a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object3
{
    Object4* m0;
    uint8_t pad8[0x58];
};

struct Object2
{
    uint8_t pad0[0x2978];
    Object3 m2978[1];
    uint8_t pad29d8[0x57c];
    uint8_t m2f54;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    Object5* m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf7();
    virtual void vf6();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual int vf81();
    int m8;
};

struct Object6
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

extern "C" Object6* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);
void GFx_TextField_CommitCompositionString(void*, const wchar_t*, uint64_t);
uint64_t GFx_TextField_GetBeginIndex(void*);
uint64_t GFx_TextField_GetEndIndex(void*);
void GFx_TextField_ReplaceTextA(void*, const wchar_t*, uint64_t, uint64_t, uint64_t);

struct IMEManagerBase
{
    uint8_t pad0[0x20];
    Object2* pMovie;
    uint8_t pad28[0x8];
    void* pTextField;

    void GFx_IMEManagerBase_FinalizeComposition(const wchar_t* pstr, uint64_t len);
};

void IMEManagerBase::GFx_IMEManagerBase_FinalizeComposition(const wchar_t* pstr, uint64_t len)
{
    if (pTextField != 0)
    {
        GFx_TextField_CommitCompositionString(pTextField, pstr, len);
        return;
    }
    Object2* movie = pMovie;
    if (movie != 0)
    {
        Object3* sub = &movie->m2978[movie->m2f54];
        Object4* hoist0 = sub->m0;
        if (hoist0 != 0)
        {
            if (hoist0->m8 != 0)
            {
                if (hoist0->m8->m8 == 0)
                {
                    return;
                }
                Object5* value3 = hoist0->m8;
                hoist0->m8->m8 = hoist0->m8->m8 + 1;
                ++value3->m8;
                Scaleform_RefCountNTSImpl_Release(value3);
                if (value3->vf81() == 4)
                {
                    uint64_t endIdx = GFx_TextField_GetEndIndex(value3);
                    uint64_t beginIdx = GFx_TextField_GetBeginIndex(value3);
                    GFx_TextField_ReplaceTextA(value3, pstr, beginIdx, endIdx, len);
                }
                Scaleform_RefCountNTSImpl_Release(value3);
            }
            else
            {
                if (--hoist0->m0 == 0)
                {
                    Scaleform_Memory_pGlobalHeap->vf12(hoist0);
                }
                sub->m0 = 0;
            }
        }
    }
}
}   // namespace f4m_1422e30a0

// @f4 0x1422e3290
// Scaleform::GFx::IMEManagerBase::GetCompositionString   gfx_imemanager.cpp:24
namespace f4m_1422e32a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x2f54];
    unsigned char m2f54; // +0x2f54
};

struct Object3
{
    uint8_t pad0[0x2978];
    Object4* m2978; // +0x2978
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    Object5* m8; // +0x8
};

struct Object5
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual int vf81();
    int m8; // +0x8
};

struct Object6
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
    virtual void* vf12(void*);
};

extern Object6* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountNTSImpl_Release(void*);
void* GFx_TextField_GetCompositionString(void*);

void* GFx_IMEManagerBase_GetCompositionString(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m20 + ((((unsigned __int64)(unsigned int)apArg1->m20->m2f54) * 3) << 5));
        if (sub->m2978 != 0)
        {
            if (sub->m2978->m8 != 0)
            {
                if (sub->m2978->m8->m8 == 0)
                {
                    return 0;
                }
                Object5* value3 = sub->m2978->m8;
                sub->m2978->m8->m8 = sub->m2978->m8->m8 + 1;
                ++value3->m8;
                Scaleform_RefCountNTSImpl_Release(value3);
                int result2 = value3->vf81();
                if (result2 == 4)
                {
                    ++value3->m8;
                    void* result3 = GFx_TextField_GetCompositionString(value3);
                    Scaleform_RefCountNTSImpl_Release(value3);
                    Scaleform_RefCountNTSImpl_Release(value3);
                    return result3;
                }
                Scaleform_RefCountNTSImpl_Release(value3);
                return 0;
            }
            void* value11 = sub->m2978;
            if (--sub->m2978->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value11);
            }
            sub->m2978 = 0;
        }
    }
    return 0;
}
}   // namespace f4m_1422e32a0

// @f4 0x1422e3780
// Scaleform::GFx::IMEManagerBase::OnMouseDown   gfx_imemanager.cpp:268
namespace f4m_1422e3790 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual unsigned char vf30(void*, void*, void*);
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

void Scaleform_RefCountNTSImpl_Release(void*);

void GFx_IMEManagerBase_OnMouseDown(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if ((apArg1->vf30(apArg2, apArg3, apArg4)) != 0)
    {
        if (apArg1->m30 != 0)
        {
            if (apArg4 == apArg1->m30)
            {
                apArg1->vf24();
                if (apArg1->m30 != 0)
                {
                    Scaleform_RefCountNTSImpl_Release(apArg1->m30);
                }
                apArg1->m30 = 0;
            }
        }
    }
}
}   // namespace f4m_1422e3790

// @f4 0x1422e38a0
// Scaleform::GFx::IMEManagerBase::SetActiveMovie   gfx_imemanager.cpp:199
namespace f4m_1422e38b0 {
namespace Scaleform
{
class Log;

// src: PC_PDB_2019, reference count implementation symbols
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

private:
    int RefCount;
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef() throw();
    void Release() throw();
};

class RefCountNTSImpl : public RefCountImplCore
{
public:
    void Release() const;
};

// src: PC_PDB_2019, reference-counted pointer instantiations
template <class T>
class Ptr
{
public:
    T* pObject;

    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr& operator=(const Ptr& other) throw()
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

};

// src: reasoned names for the tagged string descriptor and its character data
class String
{
public:
    const char* ToCStr() const
    {
        return reinterpret_cast<const DataDesc*>(Descriptor & ~uintptr_t(3))->Data;
    }

private:
    struct DataDesc
    {
        size_t Size;
        int RefCount;
        char Data[1];
    };

    uintptr_t Descriptor;
};

// src: reasoned reconstruction of the global heap's allocation interface
class MemoryHeap
{
public:
    virtual void HeapSlot00() = 0;
    virtual void HeapSlot01() = 0;
    virtual void HeapSlot02() = 0;
    virtual void HeapSlot03() = 0;
    virtual void HeapSlot04() = 0;
    virtual void HeapSlot05() = 0;
    virtual void HeapSlot06() = 0;
    virtual void HeapSlot07() = 0;
    virtual void HeapSlot08() = 0;
    virtual void HeapSlot09() = 0;
    virtual void* Alloc(size_t size, const void* info) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const uintptr_t DAT_142d274a0;
extern const uintptr_t DAT_142ee7fc8;

namespace GFx
{

class ASIMEManager;
class IMEManagerBase;
class Loader;
class Movie;
class TextField;

// src: PC_PDB_2019, CreateASIMEManager and ASMovieRootBase symbols
class ASSupport
{
public:
    virtual ~ASSupport();
    virtual void SupportSlot01() = 0;
    virtual Ptr<ASIMEManager> CreateASIMEManager() = 0;
};

class ASMovieRootBase : public RefCountVImpl
{
public:
    // src: reasoned names for the movie root's movie and script support
    Movie* pMovie;
    ASSupport* pASSupport;
};

class StateBag
{
public:
    virtual ~StateBag();
};

// src: PC_PDB_2019, Movie and State layouts
class Movie : public RefCountVImpl, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};

class State : public RefCountVImpl
{
private:
    unsigned StateType;
};

class TextField : public RefCountNTSImpl
{
};

// src: reasoned placement of the virtual hooks and callback ownership slots
class ASIMEManager : public RefCountVImpl
{
public:
    struct IMEFuncHandler
    {
        const uintptr_t* VTable;
        mutable volatile int RefCount;
        IMEManagerBase* pManager;

        explicit IMEFuncHandler(IMEManagerBase* manager)
        {
            VTable = &DAT_142d274a0;
            pManager = manager;
            RefCount = 1;
            VTable = &DAT_142ee7fc8;
        }

        static void* operator new(size_t size) throw()
        {
            return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
        }

        void Release() { reinterpret_cast<RefCountVImpl*>(this)->Release(); }
    };

    virtual void ScriptSlot01() = 0;
    virtual void ScriptSlot02() = 0;
    virtual void ScriptSlot03() = 0;
    virtual void ScriptSlot04() = 0;
    virtual void ScriptSlot05() = 0;
    virtual void ScriptSlot06() = 0;
    virtual void ScriptSlot07() = 0;
    virtual void ScriptSlot08() = 0;
    virtual void ScriptSlot09() = 0;
    virtual void ScriptSlot10() = 0;
    virtual void ScriptSlot11() = 0;
    virtual void ScriptSlot12() = 0;
    virtual void ScriptSlot13() = 0;
    virtual void ScriptSlot14() = 0;
    virtual void ScriptSlot15() = 0;
    virtual void ScriptSlot16() = 0;
    virtual void ScriptSlot17() = 0;
    virtual void ScriptSlot18() = 0;
    virtual void SetCandidateListPath(const char* path) = 0;
    virtual void SetActiveMovie(Movie* movie) = 0;
    virtual void SetIMEManager(IMEManagerBase* manager) = 0;

private:
    uintptr_t ScriptState00;
    uintptr_t ScriptState01;
    uintptr_t ScriptState02;
    uintptr_t ScriptState03;
    uintptr_t ScriptState04;
    uintptr_t ScriptState05;
    uintptr_t ScriptState06;
    uintptr_t ScriptState07;
    uintptr_t ScriptState08;
    uintptr_t ScriptState09;
    uintptr_t ScriptState10;
    uintptr_t ScriptState11;
    uintptr_t ScriptState12;
    uintptr_t ScriptState13;
    uintptr_t ScriptState14;

public:
    Ptr<IMEFuncHandler> CandidateListFuncHandler;
    Ptr<IMEFuncHandler> LanguageBarFuncHandler;
};

// src: reasoned reconstruction of the movie-to-manager hash and its node reference
struct MovieManagerHash
{
    struct Entry
    {
        intptr_t NextInChain;
        size_t HashValue;
        Movie* Key;
        Ptr<ASIMEManager> Value;
    };

    struct Table
    {
        size_t EntryCount;
        intptr_t SizeMask;
        Entry Entries[1];
    };

    struct NodeRef
    {
        Movie* const& Key;
        const Ptr<ASIMEManager>& Value;
    };

    Table* pTable;
};

intptr_t Scaleform_HashSetBase_findIndexAlt(const MovieManagerHash* hash, Movie* const& key);
void Scaleform_HashSetBase_add(MovieManagerHash* hash, void* allocator, const MovieManagerHash::NodeRef& node, size_t hashValue);

// src: PC_PDB_2019 0x1422e38b0, with reasoned names for unresolved virtual hooks
class __declspec(novtable) IMEManagerBase : public State
{
public:
    virtual void IMESlot01() = 0;
    virtual void IMESlot02() = 0;
    virtual void IMESlot03() = 0;
    virtual void IMESlot04() = 0;
    virtual void ResetMovieState() = 0;
    virtual void IMESlot06() = 0;
    virtual void IMESlot07() = 0;
    virtual void IMESlot08() = 0;
    virtual void IMESlot09() = 0;
    virtual void IMESlot10() = 0;
    virtual void IMESlot11() = 0;
    virtual void IMESlot12() = 0;
    virtual void IMESlot13() = 0;
    virtual void IMESlot14() = 0;
    virtual void IMESlot15() = 0;
    virtual void IMESlot16() = 0;
    virtual void IMESlot17() = 0;
    virtual void IMESlot18() = 0;
    virtual void IMESlot19() = 0;
    virtual void IMESlot20() = 0;
    virtual void IMESlot21() = 0;
    virtual void IMESlot22() = 0;
    virtual void IMESlot23() = 0;
    virtual void OnFinalize() = 0;
    virtual void IMESlot25() = 0;
    virtual void IMESlot26() = 0;
    virtual void IMESlot27() = 0;
    virtual void IMESlot28() = 0;
    virtual void IMESlot29() = 0;
    virtual void IMESlot30() = 0;
    virtual void IMESlot31() = 0;
    virtual void OnSetActiveMovie(Movie* movie) = 0;
    virtual void SetActiveMovie(Movie* pmovie);

private:
    Ptr<ASIMEManager> pASIMEManager;
    Movie* pMovie;
    Loader* pLoader;
    Ptr<TextField> pTextField;
    int64_t CursorPosition;
    String CandidateSwfPath;
    bool IMEDisabled;
    MovieManagerHash MovieASIMEManagerHash;
    bool bCheckIMEExists;
    Log* pLog;
};

// src: PC_PDB_2019 0x1422e38b0
void IMEManagerBase::SetActiveMovie(Movie* pmovie)
{
    if (pmovie == pMovie)
        return;

    OnSetActiveMovie(pmovie);
    OnFinalize();
    if (pTextField.pObject)
        pTextField.pObject->Release();
    pTextField.pObject = 0;
    if (pmovie)
    {
        MovieManagerHash* managers = &MovieASIMEManagerHash;
        intptr_t index = Scaleform_HashSetBase_findIndexAlt(managers, pmovie);
        if (index >= 0 && managers && managers->pTable && index <= managers->pTable->SizeMask)
        {
            const MovieManagerHash::Entry& entry = managers->pTable->Entries[index];
            if (entry.Value.pObject)
                entry.Value.pObject->AddRef();
            if (pASIMEManager.pObject)
                pASIMEManager.pObject->Release();
            pASIMEManager.pObject = entry.Value.pObject;
        }
        else
        {
            ResetMovieState();
            ASSupport* support = pmovie->pASMovieRoot->pASSupport;
            if (support)
            {
                pASIMEManager = support->CreateASIMEManager();
                if (pASIMEManager.GetPtr())
                {
                    pASIMEManager->SetIMEManager(this);
                    pASIMEManager->SetCandidateListPath(CandidateSwfPath.ToCStr());

                    ASIMEManager::IMEFuncHandler* candidateHandler = new ASIMEManager::IMEFuncHandler(this);
                    ASIMEManager::IMEFuncHandler*& candidateSlot = pASIMEManager->CandidateListFuncHandler.pObject;
                    if (candidateSlot)
                        candidateSlot->Release();
                    candidateSlot = candidateHandler;

                    ASIMEManager::IMEFuncHandler* languageHandler = new ASIMEManager::IMEFuncHandler(this);
                    ASIMEManager::IMEFuncHandler*& languageSlot = pASIMEManager->LanguageBarFuncHandler.pObject;
                    if (languageSlot)
                        languageSlot->Release();
                    languageSlot = languageHandler;

                    pASIMEManager->SetActiveMovie(pmovie);
                    MovieManagerHash::NodeRef node = {pmovie, pASIMEManager};
                    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&pmovie);
                    size_t hash = 5381;
                    size_t remaining = sizeof(pmovie);
                    do
                    {
                        hash = hash * 65599 + bytes[--remaining];
                    } while (remaining);
                    Scaleform_HashSetBase_add(managers, managers, node, hash);
                }
            }
        }
    }
    if (pTextField.pObject)
        pTextField.pObject->Release();
    pTextField.pObject = 0;
    pMovie = pmovie;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422e38b0

// @f4 0x142b241f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b24200 {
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
}   // namespace f4m_142b24200
