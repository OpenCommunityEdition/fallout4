#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1414b24f0
// hknpThreadSafetyCheck::acquireReadAccess   hknpthreadsafetycheck.cpp:33
namespace f4m_1414b2500 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    unsigned int m_state;
    unsigned char pad04[0x4];
    CRITICAL_SECTION m_criticalSection;
    unsigned char m_enabled;
    unsigned char pad31[0x7];
};

extern char DAT_142dba240[];
extern char DAT_142dba280[];
extern char DAT_142dba2c8[];
extern void* imp_EnterCriticalSection;
unsigned int hkThread_getMyThreadId();
void hkErrStream_ctor(void* context, void* buffer, unsigned int size);
void hkOstream_op_shift_left(void* context, const char* message);
int hkError_messageError(unsigned int code, void* buffer, const void* tag, unsigned int line);
void hkErrStream_dtor(void* context);

// src: PC_PDB_2019 0x1414b2500
void hknpThreadSafetyCheck::acquireReadAccess()
{
    unsigned char buffer2[0x200];
    unsigned char buffer1[0x200];
    unsigned char context1[0x18];
    unsigned char context2[0x18];

    if (m_enabled == 0)
        return;
    EnterCriticalSection(&m_criticalSection);

    struct StateVal { unsigned int v; } oldState = { m_state };
    unsigned int shifted = oldState.v >> 8;
    if (shifted != 0xffffff && shifted != (hkThread_getMyThreadId() & 0xffffff))
    {
        hkErrStream_ctor(context1, buffer1, 0x200);
        hkOstream_op_shift_left(context1, DAT_142dba280);
        if (hkError_messageError(0x7dfc5de7, buffer1, DAT_142dba240, 0x2e) != 0)
            __debugbreak();
        hkErrStream_dtor(context1);
    }

    m_state = (m_state & ~0x1fu) | ((m_state + 1) & 0x1fu);
    if ((m_state & 0x1fu) <= (oldState.v & 0x1fu))
    {
        hkErrStream_ctor(context2, buffer2, 0x200);
        hkOstream_op_shift_left(context2, DAT_142dba2c8);
        if (hkError_messageError(0x5aa5c7a4, buffer2, DAT_142dba240, 0x34) != 0)
            __debugbreak();
        hkErrStream_dtor(context2);
    }

    LeaveCriticalSection(&m_criticalSection);
}
}   // namespace f4m_1414b2500

// @f4 0x1414b26f0
// hknpThreadSafetyCheck::acquireWriteAccess   hknpthreadsafetycheck.cpp:83
namespace f4m_1414b2700 {
// src: PC_PDB_2019 0x1414b2700
class hknpThreadSafetyCheck
{
public:
    class State
    {
    public:
        State() {}
        explicit State(unsigned int v) : m_all(v) {}
        operator unsigned int() const { return m_all; }
        unsigned int getNumReaders() const { return m_numReaders; }
        unsigned int getNumWriters() const { return m_numWriters; }
        unsigned int getWriterThreadId() const { return m_writerThreadId; }
        void incNumWriters() { ++m_numWriters; }
    private:
        union
        {
            unsigned int m_all;
            struct
            {
                unsigned int m_numReaders : 5;
                unsigned int m_numWriters : 3;
                unsigned int m_writerThreadId : 24;
            };
        };
    };

    void acquireWriteAccess();

private:
    State m_state;                    // 00
    __declspec(align(8)) unsigned char m_criticalSection[40];   // 08: hkCriticalSection
    hkBool m_enabled;                 // 30
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern char DAT_142dba348[];
extern char DAT_142dba240[];
extern char DAT_142dba390[];

extern "C" void hkErrStream_ctor(hkErrStream*, void*, int);
extern "C" void hkErrStream_dtor(hkErrStream*);
extern "C" hkErrStream& hkOstream_op_shift_left(hkErrStream&, const char*);
extern "C" uint64_t hkThread_getMyThreadId(void);
extern "C" int hkError_messageError(int, const char*, const char*, int);

void hknpThreadSafetyCheck::acquireWriteAccess()
{
    if (!m_enabled)
        return;

    EnterCriticalSection(m_criticalSection);

    char b1[0x200];
    char b2[0x200];
    char b3[0x200];
    unsigned char os1[0x18];
    unsigned char os2[0x18];
    unsigned char os3[0x18];

    State state = m_state;
    if (state.getNumReaders() != 0)
    {
        hkErrStream* ostr = (hkErrStream*)os3;
        hkErrStream_ctor(ostr, b1, 0x200);
        hkOstream_op_shift_left(*ostr, DAT_142dba348);
        if (hkError_messageError(0x34bea5d5, b1, DAT_142dba240, 0x60))
            __debugbreak();
        hkErrStream_dtor(ostr);
    }

    unsigned int writer = state.getWriterThreadId();
    if (writer != 0xffffff)
    {
        if (writer != ((unsigned int)hkThread_getMyThreadId() & 0xffffff))
        {
            hkErrStream* ostr = (hkErrStream*)os2;
            hkErrStream_ctor(ostr, b2, 0x200);
            hkOstream_op_shift_left(*ostr, DAT_142dba390);
            if (hkError_messageError(0x1ef3f6c, b2, DAT_142dba240, 0x64))
                __debugbreak();
            hkErrStream_dtor(ostr);
        }
    }

    unsigned int oldNumWriters = state.getNumWriters();
    m_state.incNumWriters();
    if (!(m_state.getNumWriters() > oldNumWriters))
    {
        hkErrStream* ostr = (hkErrStream*)os1;
        hkErrStream_ctor(ostr, b3, 0x200);
        hkOstream_op_shift_left(*ostr, "Writer overflow. Too many recursive writes?");
        if (hkError_messageError(0x189408ef, b3, DAT_142dba240, 0x6a))
            __debugbreak();
        hkErrStream_dtor(ostr);
    }

    unsigned int threadId = (unsigned int)hkThread_getMyThreadId();
    m_state = State((threadId << 8) | (unsigned char)m_state);
    LeaveCriticalSection(m_criticalSection);
}
}   // namespace f4m_1414b2700

// @f4 0x1414b28b0
// hknpThreadSafetyCheck::releaseWriteAccess   hknpthreadsafetycheck.cpp:115
namespace f4m_1414b28c0 {
extern const char DAT_142dba240[];
extern const char DAT_142dba410[];
extern const char DAT_142dba460[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

uint64_t hkThread_getMyThreadId();
extern "C" void hkErrStream_ctor(void*, void*, int);
void hkOstream_op_shift_left(void*, const char*);
extern "C" int hkError_messageError(int, void*, const char*, int);
extern "C" void hkErrStream_dtor(void*);

struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uintptr_t spinCount;
};

class hknpThreadSafetyCheck
{
public:
    void hknpThreadSafetyCheck_releaseWriteAccess();

private:
    struct State
    {
        uint32_t readers : 5;
        uint32_t writers : 3;
        uint32_t threadId : 24;
    };

    State m_state;
    CriticalSection m_criticalSection;
    uint8_t m_enabled;
};

void hknpThreadSafetyCheck::hknpThreadSafetyCheck_releaseWriteAccess()
{
    unsigned char assertBuf[512];
    unsigned char ostr[24];
    unsigned char countAssertBuf[512];
    unsigned char countOstr[24];

    if (m_enabled != 0)
    {
        EnterCriticalSection(&m_criticalSection);
        const State oldState = m_state;
        const uint32_t threadId = static_cast<uint32_t>(hkThread_getMyThreadId()) & 0xffffffu;
        if (oldState.threadId != threadId)
        {
            hkErrStream_ctor(ostr, assertBuf, 0x200);
            hkOstream_op_shift_left(ostr, DAT_142dba410);
            if (hkError_messageError(0x4d7aa6c0, assertBuf, DAT_142dba240, 0x80) != 0)
                __debugbreak();
            hkErrStream_dtor(ostr);
        }

        --m_state.writers;
        if (m_state.writers >= oldState.writers)
        {
            hkErrStream_ctor(countOstr, countAssertBuf, 0x200);
            hkOstream_op_shift_left(countOstr, DAT_142dba460);
            if (hkError_messageError(0x263a518c, countAssertBuf, DAT_142dba240, 0x86) != 0)
                __debugbreak();
            hkErrStream_dtor(countOstr);
        }

        if (m_state.writers == 0)
            m_state.threadId = 0xffffffu;
        LeaveCriticalSection(&m_criticalSection);
    }
}
}   // namespace f4m_1414b28c0

// @f4 0x1414b2a00
// hknpThreadSafetyCheck::setEnabled   hknpthreadsafetycheck.cpp:146
namespace f4m_1414b2a10 {
// src: PC_PDB_2019 0x1414b2a10  hknpThreadSafetyCheck::setEnabled
struct hknpThreadSafetyCheck
{
    uint8_t pad0[0x30];      // 0x00
    uint8_t enabled;          // 0x30
    void setEnabled(bool enabled);
};

void hknpThreadSafetyCheck::setEnabled(bool enabled)
{
    this->enabled = enabled;
}
}   // namespace f4m_1414b2a10

// @f4 0x1414b2a10
// hkCriticalSection::~hkCriticalSection   hkwin32criticalsection.inl:17
namespace f4m_1414b2a20 {
extern void (*imp_DeleteCriticalSection)(void);

void hkCriticalSection_dtor(void)
{
    imp_DeleteCriticalSection();
    return;
}
}   // namespace f4m_1414b2a20

// @f4 0x1414b2a20
// hknpThreadSafetyCheck::State::operator=   hknpthreadsafetycheck.h:91
namespace f4m_1414b2a30 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* hknpThreadSafetyCheck_State_op_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1414b2a30

// @f4 0x1414b2a30
// BSHavokErrorStuff::BSHavokErrorIsTrue   hkbasedefs.h:303
namespace f4m_1414b2a40 {
namespace BSHavokErrorStuff {
bool BSHavokErrorIsTrue();

// src: PC_PDB_2019 0x1414b2a40
bool BSHavokErrorIsTrue()
{
    return true;
}
}
}   // namespace f4m_1414b2a40

// @f4 0x1414b2a40
// hkCriticalSection::enter   hkwin32criticalsection.inl:36
namespace f4m_1414b2a50 {
extern void (*imp_EnterCriticalSection)(void);

void hkCriticalSection_enter(void)
{
    imp_EnterCriticalSection();
    return;
}
}   // namespace f4m_1414b2a50

// @f4 0x1414b2a50
// hknpThreadSafetyCheck::getThreadId   hknpthreadsafetycheck.h:79
namespace f4m_1414b2a60 {
extern uint64_t hkThread_getMyThreadId(void);

uint32_t hknpThreadSafetyCheck_getThreadId(void)
{
  uint32_t value1;

  value1 = (uint32_t)hkThread_getMyThreadId();
  return value1 & 0xffffff;
}
}   // namespace f4m_1414b2a60
