#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <type_traits>
#include <atomic>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

// @f4 0x140a14ae0
// BSTCachedCalculation<<lambda_ba15a9ef8b732efa56b580080b2ad0c3> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14af0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_ba15a9ef_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_19(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_ba15a9ef_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14af0

// @f4 0x140a14be0
// BSTCachedCalculation<<lambda_e2dcf18fb68f1d629dcc12ee96553cee> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14bf0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_e2dcf18f_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_23(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_e2dcf18f_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14bf0

// @f4 0x142a78490
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a784a0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a784a0

// @f4 0x142a784c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a784d0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a784d0

// @f4 0x142a784d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a784e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a784e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a784e0

// @f4 0x142bc8020
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8030 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc8030() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc8030
