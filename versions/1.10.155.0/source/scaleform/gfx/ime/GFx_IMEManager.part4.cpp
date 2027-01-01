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

// @f4 0x1422e2d40
// Scaleform::GFx::IMEManagerBase::BroadcastDisplayStatusWindow   gfx_imemanager.h:368
namespace f4m_1422e2d50 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142c4bb83[];

void GFx_IMEManagerBase_BroadcastDisplayStatusWindow(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0x18);
  if (value1 == (int64_t *)0x0) {
    return;
  }
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x60)))((uint64_t)(value1), (uint64_t)(DAT_142c4bb83));
  return;
}
}   // namespace f4m_1422e2d50

// @f4 0x1422e2d60
// Scaleform::GFx::IMEManagerBase::BroadcastIMEConversion   gfx_imemanager.h:287
namespace f4m_1422e2d70 {
// src: PC_PDB_2019 0x1422e2d70

namespace Scaleform
{
namespace GFx
{
// The platform IME manager the base class forwards to. Its full virtual order is
// not described by the shared headers; only the slot this forwarder reaches is
// named.
class IMEManagerImpl
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();

    virtual void BroadcastIMEConversion(const wchar_t* pString);
};

class IMEManagerBase
{
public:
    virtual void BroadcastIMEConversion(const wchar_t* pString);

private:
    unsigned char m_state[0x10];
    IMEManagerImpl* m_impl;
};
}
}

void Scaleform::GFx::IMEManagerBase::BroadcastIMEConversion(const wchar_t* pString)
{
    if (m_impl)
    {
        m_impl->BroadcastIMEConversion(pString);
    }
}
}   // namespace f4m_1422e2d70

// @f4 0x1422e2d80
// Scaleform::GFx::IMEManagerBase::BroadcastRemoveStatusWindow   gfx_imemanager.h:358
namespace f4m_1422e2d90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142c4bb83[];

void GFx_IMEManagerBase_BroadcastRemoveStatusWindow(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0x18);
  if (value1 == (int64_t *)0x0) {
    return;
  }
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(DAT_142c4bb83));
  return;
}
}   // namespace f4m_1422e2d90

// @f4 0x1422e2da0
// Scaleform::GFx::IMEManagerBase::BroadcastSetConversionStatus   gfx_imemanager.h:348
namespace f4m_1422e2db0 {
namespace Scaleform {
namespace GFx {

class ASIMEManager {
public:
    virtual void BroadcastIMEComposition() {}
    virtual void OnCandidateListLoaded(char const* pString) {}
    virtual void SetActiveMovie(void* pMovie) {}
    virtual void ClearActiveMovie() {}
    virtual void StartComposition() {}
    virtual void FinalizeComposition() {}
    virtual void OnEnableIME(bool bEnable) {}
    virtual void SetConversionMode(unsigned int mode) {}
    virtual void SetWideCursor(bool bWide) {}
    virtual void OnShutdown() {}
    virtual void SetCurrentInputLanguage(char const* pString) {}
};

class IMEManagerBase {
public:
    virtual void BroadcastSetCurrentInputLanguage(char const* pString); // src: PC_PDB_2019 0x1422e2db0

    __int64 unk08;
    __int64 unk10;
    ASIMEManager* pASIMEManager;
};

void IMEManagerBase::BroadcastSetCurrentInputLanguage(char const* pString)
{
    if (pASIMEManager)
        pASIMEManager->SetCurrentInputLanguage(pString);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e2db0

// @f4 0x1422e2dc0
// Scaleform::GFx::IMEManagerBase::BroadcastSetCurrentInputLanguage   gfx_imemanager.h:328
namespace f4m_1422e2dd0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class ASIMEManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040(const char* pString);
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

void GFx_IMEManagerBase_BroadcastSetCurrentInputLanguage(IMEManagerBase* object, const char* pString)
{
    ASIMEManager* manager = object->pASIMEManager;
    if (manager != nullptr)
        manager->unknown040(pString);
}
}   // namespace f4m_1422e2dd0

// @f4 0x1422e2de0
// Scaleform::GFx::IMEManagerBase::BroadcastSetIMEName   gfx_imemanager.h:338
namespace f4m_1422e2df0 {
namespace Scaleform { namespace GFx {
class Movie {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void SetSupportedIMEs(const char* pString);   // 48
};
class IMEManagerBase {
public:
    virtual ~IMEManagerBase();
    virtual void BroadcastSetSupportedIMEs(const char* pString);
    uint64_t unk08, unk10;
    Movie* pMovie;   // 18
};
}}

// src: PC_PDB_2019 0x1422e2df0
void Scaleform::GFx::IMEManagerBase::BroadcastSetSupportedIMEs(const char* pString) {
    if (pMovie)
        pMovie->SetSupportedIMEs(pString);
}
}   // namespace f4m_1422e2df0

// @f4 0x1422e2e00
// Scaleform::GFx::IMEManagerBase::BroadcastSetSupportedIMEs   gfx_imemanager.h:317
namespace f4m_1422e2e10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ASIMEManager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(const char* pString);
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

void GFx_IMEManagerBase_BroadcastSetSupportedIMEs(IMEManagerBase* object, const char* pString)
{
    ASIMEManager* manager = object->pASIMEManager;
    if (manager != NULL)
        manager->unknown038(pString);
}
}   // namespace f4m_1422e2e10

// @f4 0x1422e2e20
// Scaleform::GFx::IMEManagerBase::BroadcastSetSupportedLanguages   gfx_imemanager.h:307
namespace f4m_1422e2e30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

class ASIMEManager
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030(const char* pString) = 0;
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

}
}

void GFx_IMEManagerBase_BroadcastSetSupportedLanguages(Scaleform::GFx::IMEManagerBase* object, const char* pString)
{
    Scaleform::GFx::ASIMEManager* manager = object->pASIMEManager;
    if (manager != nullptr)
        manager->unknown030(pString);
}
}   // namespace f4m_1422e2e30

// @f4 0x1422e2e40
// Scaleform::GFx::IMEManagerBase::BroadcastSwitchLanguage   gfx_imemanager.h:297
namespace f4m_1422e2e50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

struct IMEState
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    IMEState* pASIMEManager;
};

}
}

void GFx_IMEManagerBase_BroadcastSwitchLanguage(Scaleform::GFx::IMEManagerBase* const object, const char* pString)
{
    Scaleform::GFx::IMEState* imeManager = object->pASIMEManager;
    if (imeManager != NULL)
        imeManager->unknown028();
}
}   // namespace f4m_1422e2e50

// @f4 0x1422e2e60
// Scaleform::GFx::ASIMEManager::IMEFuncHandler::Call   gfx_imemanager.cpp:347
namespace f4m_1422e2e70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void ASIMEManager_IMEFuncHandler_Call(Object* apArg1)
{
    apArg1->m10->vf3();
}
}   // namespace f4m_1422e2e70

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

// @f4 0x1422e2ff0
// Scaleform::GFx::IMEManagerBase::ClearComposition   gfx_imemanager.cpp:92
namespace f4m_1422e3000 {
struct Object_1422e3000 {
    char pad00[0x30];
    void* pTarget;
};

void GFx_TextField_ClearCompositionString(void* target);

void GFx_IMEManagerBase_ClearComposition(Object_1422e3000* object)
{
    void* target = object->pTarget;
    if (target != 0)
        GFx_TextField_ClearCompositionString(target);
}
}   // namespace f4m_1422e3000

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

// @f4 0x1422e3050
// Scaleform::GFx::IMEManagerBase::EnableIME   gfx_imemanager.cpp:338
namespace f4m_1422e3060 {
typedef void (*Callback0V)(void);

void GFx_IMEManagerBase_EnableIME(int64_t *argument1,char argument2)
{
  if ((char)argument1[9] == argument2) {
    *(bool *)(argument1 + 9) = (char)argument1[9] == '\0';
                     ((Callback0V)(*(uint64_t *)(*argument1 + 0xe0)))();
    return;
  }
  return;
}
}   // namespace f4m_1422e3060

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

// @f4 0x1422e3210
// Scaleform::GFx::IMEManagerBase::GetActiveMovie   gfx_imemanager.cpp:259
namespace f4m_1422e3220 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * GFx_IMEManagerBase_GetActiveMovie();
};

// GFx_IMEManagerBase_GetActiveMovie: returns the pointer stored at offset 0x20 of the object.
void * Object20::GFx_IMEManagerBase_GetActiveMovie()
{
    return this->unk20;
}
}   // namespace f4m_1422e3220

// @f4 0x1422e3230
// Scaleform::GFx::IMEManagerBase::GetCandidateListErrorMsg   gfx_imemanager.cpp:322
namespace f4m_1422e3240 {
extern void Scaleform_String_op_assign(uint64_t, uint64_t);
extern uint64_t Scaleform_String_GetLength(uint64_t);

bool GFx_IMEManagerBase_GetCandidateListErrorMsg(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  if (argument2 != 0) {
    Scaleform_String_op_assign((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x18) + 0x18));
  }
  value1 = Scaleform_String_GetLength((uint64_t)(*(int64_t *)(argument1 + 0x18) + 0x18));
  return value1 != 0;
}
}   // namespace f4m_1422e3240

// @f4 0x1422e3270
// Scaleform::GFx::IMEManagerBase::GetCandidateListStyle   gfx_imemanager.cpp:310
namespace f4m_1422e3280 {
struct Holder_1422e3280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;   
};

void GFx_MovieImpl_GetIMECandidateListStyle(void* object);

bool GFx_IMEManagerBase_GetCandidateListStyle(Holder_1422e3280* holder)
{
    void* object = holder->unk20;
    if (object != 0)
    {
        GFx_MovieImpl_GetIMECandidateListStyle(object);
        return true;
    }
    return false;
}
}   // namespace f4m_1422e3280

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

// @f4 0x1422e33f0
// Scaleform::GFx::IMEManagerBase::GetInputLanguage   gfx_imemanager.h:283
namespace f4m_1422e3400 {
void Scaleform_String_ctor(void*, const char*);

void* GFx_IMEManagerBase_GetInputLanguage(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor(apArg2, "UNKNOWN");
    return apArg2;
}
}   // namespace f4m_1422e3400

// @f4 0x1422e35b0
// Scaleform::GFx::IMEManagerBase::GetWindowsVersion   gfx_imemanager.h:453
namespace f4m_1422e35c0 {
void Scaleform_String_ctor(void*, const char*);

void* GFx_IMEManagerBase_GetWindowsVersion(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor(apArg2, "Unknown");
    return apArg2;
}
}   // namespace f4m_1422e35c0

// @f4 0x1422e35e0
// Scaleform::GFx::IMEManagerBase::HandleIMEEvent   gfx_imemanager.cpp:284
namespace f4m_1422e35f0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_IMEManagerBase_HandleIMEEvent();
};

int BGSActionData::GFx_IMEManagerBase_HandleIMEEvent() {
    return 0;
}
}   // namespace f4m_1422e35f0

// @f4 0x1422e35f0
// Scaleform::GFx::IMEManagerBase::HighlightText   gfx_imemanager.cpp:171
namespace f4m_1422e3600 {
// src: PC_PDB_2019 0x1422e3600
namespace Scaleform { namespace GFx {

namespace Text { class IMEStyle { public: enum Category { V0, V1, V2, V3, V4 }; }; }

class TextField
{
public:
    void HighlightCompositionStringText(unsigned __int64 pos, unsigned __int64 len, Text::IMEStyle::Category hcategory);
};

class IMEManagerBase
{
public:
    enum TextHighlightStyle { V0, V1, V2, V3, V4 };
    void HighlightText(unsigned __int64 pos, unsigned __int64 len, TextHighlightStyle style, bool clause);
    char pad[0x30];
    TextField* pTextField;
};

void IMEManagerBase::HighlightText(unsigned __int64 pos, unsigned __int64 len, TextHighlightStyle style, bool clause)
{
    if (pTextField)
    {
        Text::IMEStyle::Category cat;
        switch (style)
        {
        case V0: cat = Text::IMEStyle::V0; break;
        case V1: cat = Text::IMEStyle::V1; break;
        case V2: cat = Text::IMEStyle::V2; break;
        case V3: cat = Text::IMEStyle::V3; break;
        case V4: cat = Text::IMEStyle::V4; break;
        default: cat = Text::IMEStyle::V0; break;
        }
        pTextField->HighlightCompositionStringText(pos, len, cat);
    }
}

} }
}   // namespace f4m_1422e3600

// @f4 0x1422e3660
// Scaleform::GFx::IMEManagerBase::Init   gfx_imemanager.h:177
namespace f4m_1422e3670 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
class Log;

namespace GFx {
class FileOpenerBase;

class IMEManagerBase
{
public:
    virtual void unknown000();
    virtual unsigned long Init(Log* plog, FileOpenerBase* fileOpener, const char* xmlFileName, bool bcheckIMEExists);
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();

    uint8_t unknown008[0x50];
    bool bCheckIMEExists;
    uint8_t unknown059[0x7];
    Log* pLog;
};

}
}

unsigned long GFx_IMEManagerBase_Init(Scaleform::GFx::IMEManagerBase* object, Scaleform::Log* plog, Scaleform::GFx::FileOpenerBase* fileOpener, const char* xmlFileName, bool bcheckIMEExists)
{
    object->bCheckIMEExists = bcheckIMEExists;
    return 1;
}
}   // namespace f4m_1422e3670

// @f4 0x1422e3670
// Scaleform::GFx::IMEManagerBase::IsCandidateListLoaded   gfx_imemanager.h:429
namespace f4m_1422e3680 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CandidateList
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual bool unknown068();
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    CandidateList* candidateList;
};

bool GFx_IMEManagerBase_IsCandidateListLoaded(IMEManagerBase* object)
{
    CandidateList* candidateList = object->candidateList;
    if (candidateList != nullptr)
        return candidateList->unknown068();
    return false;
}
}   // namespace f4m_1422e3680

// @f4 0x1422e36e0
// Scaleform::GFx::TextField::IsIMEEnabled   gfx_textfield.h:648
namespace f4m_1422e36f0 {
namespace Scaleform { namespace GFx {
class TextField {
public:
    bool IsIMEEnabled() const;
    bool IsReadOnly() const;
    bool IsIMEDisabledFlag() const { return ((Flags >> 11) & 1) != 0; }
    bool IsPassword() const { return ((Flags >> 2) & 1) != 0; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint32_t unkf8;
    uint32_t Flags;   // fc
};
}}

// src: PC_PDB_2019 0x1422e36f0
bool Scaleform::GFx::TextField::IsIMEEnabled() const {
    return !IsIMEDisabledFlag() && !IsReadOnly() && !IsPassword();
}
}   // namespace f4m_1422e36f0

// @f4 0x1422e3720
// Scaleform::GFx::IMEManagerBase::IsMovieActive   gfx_imemanager.cpp:254
namespace f4m_1422e3730 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


bool GFx_IMEManagerBase_IsMovieActive(Object* apArg1, void* apArg2)
{
    return (apArg1->m20 == apArg2);
}
}   // namespace f4m_1422e3730

// @f4 0x1422e3750
// Scaleform::GFx::IMEManagerBase::OnCandidateListStyleRequest   gfx_imemanager.cpp:290
namespace f4m_1422e3760 {
struct Object_1422e3760 {
    char pad00[0x20];
    void* pTarget;
};

void GFx_MovieImpl_GetIMECandidateListStyle(void* target);

void GFx_IMEManagerBase_OnCandidateListStyleRequest(Object_1422e3760* object)
{
    void* target = object->pTarget;
    if (target != 0)
        GFx_MovieImpl_GetIMECandidateListStyle(target);
}
}   // namespace f4m_1422e3760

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

// @f4 0x1422e37e0
// Scaleform::GFx::IMEManagerBase::OnMouseUp   gfx_imemanager.cpp:279
namespace f4m_1422e37f0 {
// Empty stub: returns immediately without touching any state.
void GFx_IMEManagerBase_OnMouseUp() {
}
}   // namespace f4m_1422e37f0

// @f4 0x1422e3810
// Scaleform::GFx::IMEManagerBase::ReleaseComposition   gfx_imemanager.cpp:101
namespace f4m_1422e3820 {
struct Object_1422e3820 {
    char pad00[0x30];
    void* pTarget;
};

void GFx_TextField_ReleaseCompositionString(void* target);

void GFx_IMEManagerBase_ReleaseComposition(Object_1422e3820* object)
{
    void* target = object->pTarget;
    if (target != 0)
        GFx_TextField_ReleaseCompositionString(target);
}
}   // namespace f4m_1422e3820

// @f4 0x1422e3830
// Scaleform::GFx::IMEManagerBase::Reset   gfx_imemanager.h:387
namespace f4m_1422e3840 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

void Scaleform_RefCountNTSImpl_Release(void*);

int GFx_IMEManagerBase_Reset(Object* apArg1)
{
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m30);
    }
    apArg1->m30 = 0;
    apArg1->m20 = 0;
    return 0;
}
}   // namespace f4m_1422e3840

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

// @f4 0x1422e3b50
// Scaleform::GFx::IMEManagerBase::SetCandidateListStyle   gfx_imemanager.cpp:298
namespace f4m_1422e3b60 {
// Scaleform GFx IME support. The shared headers do not declare these GFx classes yet, so the
// members and the virtual-function slots this function uses are declared here.

namespace Scaleform {
namespace GFx {

// The colours, font sizes and flags a movie applies to its IME candidate list.
class IMECandidateListStyle;

// The reference-counted pointer the engine keeps its managers in.
template <class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;                     // 0x00
};

// The movie side of the IME: the style is pushed into the movie's own IME state.
class MovieImpl
{
public:
    void SetIMECandidateListStyle(const IMECandidateListStyle& style);
};

// The platform side of the IME. Only the last virtual below is called by this function; the ones
// before it are declared for their slots, which the class's vtable fixes (the shared map names
// some of them, the rest are unnamed code).
class ASIMEManager
{
public:
    virtual ~ASIMEManager();                        // 0x00
    virtual void GFx_ASIMEManager_ShutDown();                   // 0x08
    virtual void GFx_ASIMEManager_ASRootMovieCreated();                   // 0x10
    virtual void GFx_ASIMEManager_IMECommand();                   // 0x18
    virtual void GFx_ASIMEManager_BroadcastIMEConversion();                   // 0x20
    virtual void GFx_ASIMEManager_BroadcastSwitchLanguage();                   // 0x28
    virtual void GFx_ASIMEManager_BroadcastSetSupportedLanguages();                   // 0x30
    virtual void GFx_ASIMEManager_BroadcastSetSupportedIMEs();                   // 0x38
    virtual void GFx_ASIMEManager_BroadcastSetCurrentInputLanguage();                   // 0x40
    virtual void GFx_ASIMEManager_BroadcastSetIMEName();                   // 0x48
    virtual void GFx_ASIMEManager_BroadcastSetConversionStatus();                   // 0x50
    virtual void GFx_ASIMEManager_BroadcastRemoveStatusWindow();                   // 0x58
    virtual void GFx_ASIMEManager_BroadcastDisplayStatusWindow();                   // 0x60
    virtual bool IsCandidateListReady();            // 0x68 false until a platform manager overrides it
};

// The base of every engine state; its only virtual is the destructor.
class State
{
public:
    virtual ~State();

private:
    uint8_t StateStorage[0x10];     // 0x08 engine bookkeeping, not touched here
};

// The movie-independent base of the IME manager: it owns the platform manager and the movie, and
// hands the candidate list style to both.
class IMEManagerBase : public State
{
public:
    bool SetCandidateListStyle(const IMECandidateListStyle& style);

    virtual ~IMEManagerBase();                      // 0x00
    virtual void GFx_IMEManagerBase_Init();                   // 0x08 Init
    virtual void GFx_IMEManagerBase_IMECommand();                   // 0x10 IMECommand
    virtual void GFx_IMEManagerBase_ProcessIMEMessage();                   // 0x18
    virtual void GFx_IMEManagerBase_HandleIMEEvent();                   // 0x20 HandleIMEEvent
    virtual void GFx_IMEManagerBase_ClearCandidateListPath();                   // 0x28 ClearCandidateListPath
    virtual void GFx_IMEManagerBase_SetConversionMode();                   // 0x30
    virtual void GFx_IMEManagerBase_GetConversionMode();                   // 0x38 GetConversionMode
    virtual void GFx_IMEManagerBase_SetEnabled();                   // 0x40
    virtual void GFx_IMEManagerBase_GetEnabled();                   // 0x48 GetEnabled
    virtual void GFx_IMEManagerBase_GetInputLanguage();                   // 0x50 GetInputLanguage
    virtual void GFx_IMEManagerBase_BroadcastIMEConversion();                   // 0x58 BroadcastIMEConversion
    virtual void GFx_IMEManagerBase_BroadcastSwitchLanguage();                   // 0x60
    virtual void GFx_IMEManagerBase_BroadcastSetSupportedLanguages();                   // 0x68
    virtual void GFx_IMEManagerBase_BroadcastSetSupportedIMEs();                   // 0x70
    virtual void GFx_IMEManagerBase_BroadcastSetCurrentInputLanguage();                   // 0x78
    virtual void GFx_IMEManagerBase_BroadcastSetIMEName();                   // 0x80
    virtual void GFx_IMEManagerBase_BroadcastSetConversionStatus();                   // 0x88
    virtual void GFx_IMEManagerBase_BroadcastRemoveStatusWindow();                   // 0x90
    virtual void GFx_IMEManagerBase_BroadcastDisplayStatusWindow();                   // 0x98
    virtual void GFx_IMEManagerBase_SendLangBarMessage();                   // 0xa0 SendLangBarMessage
    virtual void GFx_IMEManagerBase_SetCompositionString();                   // 0xa8 SetConversionMode
    virtual void GFx_IMEManagerBase_GetCompositionString();                   // 0xb0 GetCompositionString
    virtual void GFx_IMEManagerBase_OnShutdown();                   // 0xb8 OnShutdown
    virtual void GFx_IMEManagerBase_OnFinalize();                   // 0xc0
    virtual void OnCandidateListStyleRequest(const IMECandidateListStyle& style);   // 0xc8

private:
    Ptr<ASIMEManager> pASIMEManager;    // 0x18
    MovieImpl* pMovie;                  // 0x20
};

} // namespace GFx
} // namespace Scaleform

// Pushes the candidate list style to the movie and to the platform IME manager; false when there is
// no platform manager that can show a candidate list.
// src: PC_PDB_2019 0x1422e3b60
bool Scaleform::GFx::IMEManagerBase::SetCandidateListStyle(const Scaleform::GFx::IMECandidateListStyle& style)
{
    if (pMovie)
        pMovie->SetIMECandidateListStyle(style);

    if (pASIMEManager && pASIMEManager->IsCandidateListReady())
    {
        OnCandidateListStyleRequest(style);
        return true;
    }

    return false;
}
}   // namespace f4m_1422e3b60

// @f4 0x1422e3bb0
// Scaleform::GFx::IMEManagerBase::SetCompositionPosition   gfx_imemanager.cpp:118
namespace f4m_1422e3bc0 {
// src: PC_PDB_2019 0x1422e3bc0

namespace Scaleform {
namespace GFx {

class TextField
{
public:
    __int64 GetCaretIndex() const;
    void SetCompositionStringPosition(unsigned __int64 pos);
};

class State
{
public:
    virtual ~State();

private:
    void* m_unk08;
    void* m_unk10;
};

class IMEManagerBase : public State
{
public:
    void SetCompositionPosition();

private:
    void* pASIMEManager; // 0x18
    void* pMovie;        // 0x20
    void* pLoader;       // 0x28
    TextField* pTextField; // 0x30
};

void IMEManagerBase::SetCompositionPosition()
{
    if (pTextField)
        pTextField->SetCompositionStringPosition(pTextField->GetCaretIndex());
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e3bc0

// @f4 0x1422e3bf0
// Scaleform::GFx::IMEManagerBase::SetCompositionText   gfx_imemanager.cpp:110
namespace f4m_1422e3c00 {
// src: PC_PDB_2019 0x1422e3c00

class TextField;

extern void GFx_TextField_SetCompositionStringText(void* pTextField, wchar_t const* pstr, unsigned __int64 len);

namespace Scaleform { namespace GFx {

class IMEManagerBase
{
public:
    char pad0[0x30];
    TextField* pTextField;

    void SetCompositionText(wchar_t const* pstr, unsigned __int64 len);
};

void IMEManagerBase::SetCompositionText(wchar_t const* pstr, unsigned __int64 len)
{
    if (pTextField)
        GFx_TextField_SetCompositionStringText(pTextField, pstr, len);
}

}}
}   // namespace f4m_1422e3c00

// @f4 0x1422e3c00
// Scaleform::GFx::IMEManagerBase::SetConversionMode   gfx_imemanager.h:271
namespace f4m_1422e3c10 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_IMEManagerBase_SetConversionMode()
{
    return false;
}
}   // namespace f4m_1422e3c10

// @f4 0x1422e3c10
// Scaleform::GFx::IMEManagerBase::SetCursorInComposition   gfx_imemanager.cpp:127
namespace f4m_1422e3c20 {
struct Object_1422e3c20 {
    char pad00[0x30];
    void* pTarget;
};

void GFx_TextField_SetCursorInCompositionString(void* target);

void GFx_IMEManagerBase_SetCursorInComposition(Object_1422e3c20* object)
{
    void* target = object->pTarget;
    if (target != 0)
        GFx_TextField_SetCursorInCompositionString(target);
}
}   // namespace f4m_1422e3c20

// @f4 0x1422e3c40
// Scaleform::GFx::IMEManagerBase::SetWideCursor   gfx_imemanager.cpp:135
namespace f4m_1422e3c50 {
struct Object_1422e3c50 {
    char pad00[0x30];
    void* pTarget;
};

void GFx_TextField_SetWideCursor(void* target);

void GFx_IMEManagerBase_SetWideCursor(Object_1422e3c50* object)
{
    void* target = object->pTarget;
    if (target != 0)
        GFx_TextField_SetWideCursor(target);
}
}   // namespace f4m_1422e3c50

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
