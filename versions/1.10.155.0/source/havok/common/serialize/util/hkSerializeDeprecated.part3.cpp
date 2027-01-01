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
