#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdarg.h>

// @f4 0x142129a40
// Scaleform::MsgFormat::FormatD1<float>   sf_msgformat.h:1041
namespace f4m_142129a50 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x1a8];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class DoubleFormatter : public Formatter {
public:
    DoubleFormatter(MsgFormat& f, double v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1_142129a50(const float& v);
};

void MsgFormat::FormatD1_142129a50(const float& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) DoubleFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace f4m_142129a50

// @f4 0x142129b50
// Scaleform::Ptr<Scaleform::Log>::Ptr<Scaleform::Log>   sf_refcount.h:397
namespace f4m_142129b60 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142129b60

// @f4 0x142129ba0
// Scaleform::GFx::LogState::LogState   gfx_log.h:229
namespace f4m_142129bb0 {
// src: PC_PDB_2019 0x142129bb0

extern "C" char DAT_142d274a0[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char DAT_142eb9e18[];
extern "C" char DAT_142eb9e28[];
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);

namespace Scaleform {
class Log;
namespace GFx {

class LogState {
public:
    void* vptr_State;         // 0x00
    volatile int RefCount;    // 0x08
    int pad0C;                // 0x0c
    int SType;                // 0x10
    int pad14;                // 0x14
    void* vptr_LogBase;       // 0x18
    Log* pLog;                // 0x20

    LogState(Log* log);
};

LogState::LogState(Log* log)
{
    vptr_State = DAT_142d274a0;
    RefCount = 1;
    vptr_State = DAT_142eb9e18;
    SType = 2;
    vptr_LogBase = DAT_142eb9e28;
    if (log)
        Scaleform_RefCountImpl_AddRef(log);
    pLog = log;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142129bb0

// @f4 0x142129c20
// Scaleform::GFx::LogState::~LogState   gfx_log.h:230
namespace f4m_142129c30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142eb9e08[];
extern unsigned char DAT_142eb9e18[];
extern unsigned char DAT_142eb9e28[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void GFx_LogState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eb9e18;
    apArg1->m18 = DAT_142eb9e28;
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m18 = DAT_142eb9e08;
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_142129c30

// @f4 0x142129c80
// Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::`scalar deleting destructor'
namespace f4m_142129c90 {
void op_delete(void *object);

extern void *DAT_142eb9e08;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *GFx_LogBase_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eb9e08;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_142129c90

// @f4 0x142129cb0
// Scaleform::GFx::LogState::`scalar deleting destructor'
namespace f4m_142129cc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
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
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142eb9e08[];
extern unsigned char DAT_142eb9e18[];
extern unsigned char DAT_142eb9e28[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* GFx_LogState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb9e18;
    apArg1->m18 = DAT_142eb9e28;
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20, apArg2);
    }
    apArg1->m18 = DAT_142eb9e08;
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142129cc0

// @f4 0x142129f20
// Scaleform::GFx::Format   gfx_log.cpp:80
namespace f4m_142129f30 {
namespace Scaleform {

namespace MsgFormat
{
    class Sink
    {
    public:
        int Kind;
        char* pBuffer;
        uint64_t BufferSize;
    };
}

template <class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
uint64_t Format(const MsgFormat::Sink& sink, const char* fmt, const A0& a0, const A1& a1, const A2& a2, const A3& a3,
                const A4& a4, const A5& a5, const A6& a6, const A7& a7);

namespace Render
{
    class Cxform
    {
    public:
        float M[2][4];
    };
}

namespace GFx {

extern const char DAT_142eb9e80[];

// src: PC_PDB_2019 0x142129f30
char* Format(char* buf, uint64_t bufSize, const Render::Cxform& cxform)
{
    MsgFormat::Sink sink;
    sink.Kind = 2;
    sink.pBuffer = buf;
    sink.BufferSize = bufSize;
    Scaleform::Format(sink, DAT_142eb9e80, cxform.M[0][0], cxform.M[1][0], cxform.M[0][1], cxform.M[1][1],
                      cxform.M[0][2], cxform.M[1][2], cxform.M[0][3], cxform.M[1][3]);
    return buf;
}

}
}
}   // namespace f4m_142129f30

// @f4 0x142129fb0
// Scaleform::GFx::StateBag::GetLog   gfx_log.cpp:62
namespace f4m_142129fc0 {
namespace Scaleform {
class RefCountVImpl;
}
uint8_t * GFx_StateBag_GetLog(uint8_t *self,uint8_t *a1);
namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};
}

int64_t Scaleform_Log_GetGlobalLog();

uint8_t * GFx_StateBag_GetLog(uint8_t *self,uint8_t *a1)
{
    struct { int64_t v; } w_v1;
    int64_t v2;

    w_v1.v = (*(int64_t (**)(uint8_t *, uint64_t))(*(int64_t *)self + 0x18))(self,2);
    v2 = *(int64_t *)(w_v1.v + 0x20);
    if (v2 == 0) {
        v2 = Scaleform_Log_GetGlobalLog();
        if (v2 == 0) goto LAB_142129ffe;
    }
    ((Scaleform::RefCountVImpl *)(v2))->AddRef();
LAB_142129ffe:
    *(int64_t *)a1 = v2;
    ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    return a1;
}
}   // namespace f4m_142129fc0

// @f4 0x14212a010
// Scaleform::GFx::StateBag::GetLogState   gfx_log.cpp:52
namespace f4m_14212a020 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* GFx_StateBag_GetLogState(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(2);
    return apArg2;
}
}   // namespace f4m_14212a020

// @f4 0x14212a030
// Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::IsVerboseActionErrors   gfx_log.h:183
namespace f4m_14212a040 {
// Constant affirmative answer for the interior-cell world location query.
bool GFx_LogBase_IsVerboseActionErrors()
{
    return true;
}
}   // namespace f4m_14212a040

// @f4 0x14212a040
// Scaleform::GFx::LogState::LogMessageByType   gfx_log.cpp:40
namespace f4m_14212a050 {
// src: PC_PDB_2019 0x14212a050

namespace Scaleform {

class LogMessageId {
public:
    LogMessageId(int id) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

    int Id;
};

namespace GFx {

class LogState {
public:
    void LogMessageByType(LogMessageId messageType, const char* pfmt, ...);

private:
    virtual void v00();
    virtual void v01(LogMessageId& messageType, const char* pfmt, va_list args);

    void* reserved[4];
};

void LogState::LogMessageByType(LogMessageId messageType, const char* pfmt, ...)
{
    va_list args;
    va_start(args, pfmt);

    LogMessageId copy = messageType;
    v01(copy, pfmt, args);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14212a050

// @f4 0x14212a070
// Scaleform::GFx::LogState::LogMessageVarg   gfx_log.cpp:31
namespace f4m_14212a080 {
struct CommandTarget_14212a080
{
    virtual void unk00();
    virtual void unk08(uint32_t* value, void* arg3, void* arg4);
};

struct DispatchSource_14212a080
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    CommandTarget_14212a080* target;     
};

extern "C" CommandTarget_14212a080* Scaleform_Log_GetGlobalLog(CommandTarget_14212a080* current);

void GFx_LogState_LogMessageVarg(DispatchSource_14212a080* source, const uint32_t& value, void* arg3, void* arg4)
{
    CommandTarget_14212a080* target = source->target;
    if (target == 0)
    {
        CommandTarget_14212a080* result = Scaleform_Log_GetGlobalLog(target);
        target = result;
        if (result == 0)
            return;
    }

    uint32_t localValue = value;
    target->unk08(&localValue, arg3, arg4);
}
}   // namespace f4m_14212a080

// @f4 0x14212a0d0
// Scaleform::GFx::StateBag::SetLog   gfx_log.cpp:57
namespace f4m_14212a0e0 {
// src: PC_PDB_2019 0x14212a0e0
// Scaleform::GFx::StateBag::SetLog(Scaleform::Log* log)
// Scaleform/GFx/GFx_Log.cpp

namespace Scaleform {
class Log;
namespace GFx {
class LogState;
class StateBag
{
public:
    void SetLog(Log* log);
};
} // namespace GFx
} // namespace Scaleform

extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(void* p);
extern "C" Scaleform::GFx::LogState* GFx_LogState_ctor(Scaleform::GFx::LogState* self, Scaleform::Log* log);

void Scaleform::GFx::StateBag::SetLog(Scaleform::Log* log)
{
    void* memory = ((void* (__fastcall*)(void*, unsigned __int64, unsigned))(*(void***)Scaleform_Memory_pGlobalHeap)[10])(Scaleform_Memory_pGlobalHeap, 0x28, 0);
    LogState* state;
    if (memory)
        state = GFx_LogState_ctor((LogState*)memory, log);
    else
        state = 0;
    ((void (__fastcall*)(void*, int, LogState*))(*(void***)this)[2])(this, 2, state);
    if (state)
        Scaleform_RefCountImpl_Release(state);
}
}   // namespace f4m_14212a0e0
