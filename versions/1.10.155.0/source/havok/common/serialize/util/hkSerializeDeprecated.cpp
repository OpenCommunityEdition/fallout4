#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1417fad40
// hkSerializeDeprecated::isEnabled   hkserializedeprecated.cpp:77
namespace f4m_1417fad50 {
// src: PC_PDB_2019 (hkSerializeDeprecated), 16 bytes
class hkSerializeDeprecated {
public:
    virtual bool isEnabled() const;
};

// Deprecated serialization is off.
// src: PC_PDB_2019 0x1417fad50
bool hkSerializeDeprecated::isEnabled() const
{
    return false;
}
}   // namespace f4m_1417fad50

// @f4 0x1417fad50
// hkSerializeDeprecated::saveXmlPackfile   hkserializedeprecated.cpp:22
namespace f4m_1417fad60 {
extern uint8_t DAT_142dca660;

void hkStringPtr_op_assign(void* context, uint8_t* data);

struct State_1417fad60
{
    uint32_t status;      
    uint32_t unk04;       
};

uint32_t* hkSerializeDeprecated_saveXmlPackfile(void* unused1, uint32_t* result, void* unused3,
                        void* unused4, void* unused5, void* unused6,
                        void* unused7, State_1417fad60* state)
{
    if (state != 0 && state->status == 0)
    {
        state->status = 7;
        hkStringPtr_op_assign(state + 1, &DAT_142dca660);
        *result = 1;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace f4m_1417fad60

// @f4 0x1417fadb0
// hkSerializeDeprecated::isLoadable   hkserializedeprecated.cpp:31
namespace f4m_1417fadc0 {
namespace hkSerializeUtil {
struct FormatDetails {
    uint8_t m_data[40];
};
}

// src: PC_PDB_2019 (hkSerializeDeprecated), 16 bytes
class hkSerializeDeprecated {
public:
    virtual unsigned int isLoadable(const hkSerializeUtil::FormatDetails& details);
};

// Nothing in the deprecated format is loadable.
// src: PC_PDB_2019 0x1417fadc0
unsigned int hkSerializeDeprecated::isLoadable(const hkSerializeUtil::FormatDetails& details)
{
    return 0;
}
}   // namespace f4m_1417fadc0

// @f4 0x1417fadc0
// hkSerializeDeprecated::loadOldPackfile   hkserializedeprecated.cpp:36
namespace f4m_1417fadd0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern unsigned char missingFeatureError[];
void hkStringPtr_op_assign(void*, void*, void*, Object*);

int hkSerializeDeprecated_loadOldPackfile(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    if (apArg4 != 0)
    {
        if (apArg4->m0 == 0)
        {
            apArg4->m0 = 7;
            hkStringPtr_op_assign(&apArg4->m8, missingFeatureError, apArg3, apArg4);
        }
    }
    return 0;
}
}   // namespace f4m_1417fadd0

// @f4 0x1417fae00
// hkSerializeDeprecated::loadOldPackfileOnHeap   hkserializedeprecated.cpp:45
namespace f4m_1417fae10 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern unsigned char missingFeatureError[];
void hkStringPtr_op_assign(void*, void*, void*, Object*);

int hkSerializeDeprecated_loadOldPackfileOnHeap(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    if (apArg4 != 0)
    {
        if (apArg4->m0 == 0)
        {
            apArg4->m0 = 7;
            hkStringPtr_op_assign(&apArg4->m8, missingFeatureError, apArg3, apArg4);
        }
    }
    return 0;
}
}   // namespace f4m_1417fae10

// @f4 0x1417faf70
// createInstance   hkserializedeprecated.cpp:82
namespace f4m_1417faf80 {
// src: PC_PDB_2019 0x1417faf80

// The deprecated-serializer singleton is not part of the shared headers, so the pieces this
// accessor needs are declared here.

// The serializer interface. Its use counter and the flag that says the counter is maintained
// atomically share one word at 0x08: the count in the low half, the flag in the high half.
class hkSerializeDeprecated
{
public:
    hkSerializeDeprecated()
        : m_refCountAndFlags(0xffff0001)
    {
    }

    virtual ~hkSerializeDeprecated();
    virtual void unused();

    union
    {
        long m_refCountAndFlags;              // 0x08
        struct
        {
            unsigned short m_refCount;
            unsigned short m_flags;
        };
    };
};

// The singleton object, the guard that says it has been constructed, and its destructor.
extern hkSerializeDeprecated s_instance_f;
extern unsigned int DAT_145b070a0;
void createInstance_2_destroy_s_instance();

// Hands out the one serializer object, constructing it on first use and counting the use.
hkSerializeDeprecated* createInstance()
{
    if (!(DAT_145b070a0 & 1))
    {
        DAT_145b070a0 |= 1;
        new (&s_instance_f) hkSerializeDeprecated;
        atexit(createInstance_2_destroy_s_instance);
    }
    if (s_instance_f.m_flags)
    {
        long old;
        do
        {
            old = s_instance_f.m_refCountAndFlags;
        } while (_InterlockedCompareExchange(&s_instance_f.m_refCountAndFlags,
                                              (((old + 1) ^ old) & 0xffff) ^ old, old) != old);
    }
    return &s_instance_f;
}
}   // namespace f4m_1417faf80

// @f4 0x1417fb030
// hkSerializeDeprecated::operator delete   hkserializedeprecated.h:31
namespace f4m_1417fb040 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkSerializeDeprecated_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417fb040

// @f4 0x1417fb080
// hkSerializeDeprecated::`scalar deleting destructor'
namespace f4m_1417fb090 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1417fb090(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417fb090

// @f4 0x142ae1e70
// `dynamic initializer for 'hkSingletonRegisterhkSerializeDeprecated''   hkserializedeprecated.cpp:88
namespace f4m_142ae1e80 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_143830c10;
    extern float hkSingletonRegisterhkSerializeDeprecated_f;
}

void init_hkSingletonRegisterhkSerializeDeprecated() {
    void* temp = hkSingletonInitList_f;
    DAT_143830c10 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkSerializeDeprecated_f;
}
}   // namespace f4m_142ae1e80

// @f4 0x142bfca90
// `createInstance'::`2'::`dynamic atexit destructor for 's_instance''
namespace f4m_142bfcaa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* s_instance_f;

void createInstance_2_destroy_s_instance()
{
    s_instance_f = &DAT_142c4a7c0;
}
}   // namespace f4m_142bfcaa0
