#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1412d4f10
// GameScript::FragmentSystem::GetQuestFragment   bgsgamescriptfragmentsystem.cpp:49
namespace f4m_1412d4f20 {
struct BSFixedString_1412d4f20 {
    const char* pData;
};

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern BSFixedString_1412d4f20 DAT_1458d4170;
    extern uint32_t DAT_1458d4178;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSFixedString_ctor(BSFixedString_1412d4f20* dst, const char* str);
    BSFixedString_1412d4f20& BSFixedString_op_assign(BSFixedString_1412d4f20* dst, const BSFixedString_1412d4f20* src);
    void QEmptyString_2_destroy_empty();
    int atexit(void (*func)(void));
    void BSTScatterTableKernel_NoOpFunctor(const uint32_t& k, const void* v);
    void BSTScatterTableKernel_NoOpFunctor_2(const uint32_t& k, const void* v);
    void BSTScatterTableBase_KillTable(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void BSTScatterTableBase_KillTable_2(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void BSFixedString_dtor(void* str);
}

struct InnerObj_1412d4f20 {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString_1412d4f20 scriptName;
    BSFixedString_1412d4f20 funcName;

    __forceinline void Destroy() {
        BSFixedString_dtor(&funcName);
        BSFixedString_dtor(&scriptName);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

template <class T>
struct SmartPtrXAdd_1412d4f20 {
    T* ptr;
    __forceinline SmartPtrXAdd_1412d4f20() : ptr(0) {}
    __forceinline ~SmartPtrXAdd_1412d4f20() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec_1412d4f20 {
    T* ptr;
    __forceinline SmartPtrDec_1412d4f20() : ptr(0) {}
    __forceinline ~SmartPtrDec_1412d4f20() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry_1412d4f20 {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry_1412d4f20* next;
};

template <class V, class SP>
struct FragMap_1412d4f20 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry_1412d4f20<V>* sentinel;
    uint64_t pad20;
    MapEntry_1412d4f20<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        const MapEntry_1412d4f20<V>* buckets = entries;
        const MapEntry_1412d4f20<V>* found = 0;
        if (buckets) {
            const MapEntry_1412d4f20<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct MidObj_1412d4f20 {
    volatile long refCount;
    uint32_t pad04;
    FragMap_1412d4f20<InnerObj_1412d4f20, SmartPtrXAdd_1412d4f20<InnerObj_1412d4f20> > subMap;

    __forceinline void Destroy() {
        BSTScatterTableBase_KillTable_2(reinterpret_cast<uint8_t*>(this) + 0x10, BSTScatterTableKernel_NoOpFunctor, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

struct OuterObj_1412d4f20 {
    volatile long refCount;
    uint32_t pad04;
    FragMap_1412d4f20<MidObj_1412d4f20, SmartPtrXAdd_1412d4f20<MidObj_1412d4f20> > subMap;

    __forceinline void Destroy() {
        BSTScatterTableBase_KillTable(reinterpret_cast<uint8_t*>(this) + 0x10, BSTScatterTableKernel_NoOpFunctor_2, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

static __forceinline const BSFixedString_1412d4f20& GetEmptyString_1412d4f20() {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

struct FragmentSystem_1412d4f20 {
    FragMap_1412d4f20<OuterObj_1412d4f20, SmartPtrDec_1412d4f20<OuterObj_1412d4f20> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d4f20
    bool GetQuestFragment(uint32_t formId, uint32_t stageId, uint32_t itemId, BSFixedString_1412d4f20& outScriptName, BSFixedString_1412d4f20& outFuncName) const;
};

bool FragmentSystem_1412d4f20::GetQuestFragment(uint32_t formId, uint32_t stageId, uint32_t itemId, BSFixedString_1412d4f20& outScriptName, BSFixedString_1412d4f20& outFuncName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec_1412d4f20<OuterObj_1412d4f20> outer;
    bool hasOuter = fragMap.Find(formId, outer) && outer.ptr;
    SmartPtrXAdd_1412d4f20<MidObj_1412d4f20> mid;
    bool hasMid = hasOuter && outer.ptr->subMap.Find(stageId, mid) && mid.ptr;
    SmartPtrXAdd_1412d4f20<InnerObj_1412d4f20> inner;
    bool ok = hasMid && mid.ptr->subMap.Find(itemId, inner) && inner.ptr;
    BSFixedString_op_assign(&outScriptName, ok ? &inner.ptr->scriptName : &GetEmptyString_1412d4f20());
    BSFixedString_op_assign(&outFuncName, ok ? &inner.ptr->funcName : &GetEmptyString_1412d4f20());
    return ok;
}
}   // namespace f4m_1412d4f20

// @f4 0x1412d6810
// GameScript::FragmentSystem::GetSceneActionFragment   bgsgamescriptfragmentsystem.cpp:251
namespace f4m_1412d6820 {
struct BSFixedString_1412d6820 {
    const char* pData;
};

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern BSFixedString_1412d6820 DAT_1458d4170;
    extern uint32_t DAT_1458d4178;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSFixedString_ctor(BSFixedString_1412d6820* dst, const char* str);
    BSFixedString_1412d6820& BSFixedString_op_assign(BSFixedString_1412d6820* dst, const BSFixedString_1412d6820* src);
    void QEmptyString_2_destroy_empty();
    int atexit(void (*func)(void));
    void FragmentSystem_SceneFragments_dtor(void* obj);
    void BSFixedString_dtor(void* str);
}

struct InnerObj_1412d6820 {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString_1412d6820 scriptName;
    BSFixedString_1412d6820 funcName;

    __forceinline void Destroy() {
        BSFixedString_dtor(&funcName);
        BSFixedString_dtor(&scriptName);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

template <class T>
struct SmartPtrXAdd_1412d6820 {
    T* ptr;
    __forceinline SmartPtrXAdd_1412d6820() : ptr(0) {}
    __forceinline ~SmartPtrXAdd_1412d6820() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec_1412d6820 {
    T* ptr;
    __forceinline SmartPtrDec_1412d6820() : ptr(0) {}
    __forceinline ~SmartPtrDec_1412d6820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry_1412d6820 {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry_1412d6820* next;
};

template <class V, class SP>
struct FragMap_1412d6820 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry_1412d6820<V>* sentinel;
    uint64_t pad20;
    MapEntry_1412d6820<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        const MapEntry_1412d6820<V>* buckets = entries;
        const MapEntry_1412d6820<V>* found = 0;
        if (buckets) {
            const MapEntry_1412d6820<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct OuterObj_1412d6820 {
    volatile long refCount;
    uint32_t pad04;
    uint8_t padSub[0x10];
    FragMap_1412d6820<InnerObj_1412d6820, SmartPtrXAdd_1412d6820<InnerObj_1412d6820> > subMap;

    __forceinline void Destroy() {
        FragmentSystem_SceneFragments_dtor(this);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

static __forceinline const BSFixedString_1412d6820& GetEmptyString_1412d6820() {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

struct FragmentSystem_1412d6820 {
    uint8_t pad00[0x70];
    FragMap_1412d6820<OuterObj_1412d6820, SmartPtrDec_1412d6820<OuterObj_1412d6820> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d6820
    bool GetSceneActionFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d6820& outScriptName, BSFixedString_1412d6820& outFuncName) const;
};

bool FragmentSystem_1412d6820::GetSceneActionFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d6820& outScriptName, BSFixedString_1412d6820& outFuncName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec_1412d6820<OuterObj_1412d6820> outer;
    bool hasOuter = fragMap.Find(formId, outer) && outer.ptr;
    SmartPtrXAdd_1412d6820<InnerObj_1412d6820> inner;
    bool ok = hasOuter && outer.ptr->subMap.Find(subId, inner) && inner.ptr;
    BSFixedString_op_assign(&outScriptName, ok ? &inner.ptr->scriptName : &GetEmptyString_1412d6820());
    BSFixedString_op_assign(&outFuncName, ok ? &inner.ptr->funcName : &GetEmptyString_1412d6820());
    return ok;
}
}   // namespace f4m_1412d6820

// @f4 0x1412d7c10
// GameScript::FragmentSystem::GetPerkEntryFragment   bgsgamescriptfragmentsystem.cpp:421
namespace f4m_1412d7c20 {
struct BSFixedString_1412d7c20 {
    const char* pData;
};

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern BSFixedString_1412d7c20 DAT_1458d4170;
    extern uint32_t DAT_1458d4178;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSFixedString_ctor(BSFixedString_1412d7c20* dst, const char* str);
    BSFixedString_1412d7c20& BSFixedString_op_assign(BSFixedString_1412d7c20* dst, const BSFixedString_1412d7c20* src);
    void QEmptyString_2_destroy_empty();
    int atexit(void (*func)(void));
    void BSTScatterTableKernel_NoOpFunctor(const uint32_t& k, const void* v);
    void BSTScatterTableBase_KillTable_2(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void BSFixedString_dtor(void* str);
}

struct InnerObj_1412d7c20 {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString_1412d7c20 scriptName;
    BSFixedString_1412d7c20 funcName;

    __forceinline void Destroy() {
        BSFixedString_dtor(&funcName);
        BSFixedString_dtor(&scriptName);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

template <class T>
struct SmartPtrXAdd_1412d7c20 {
    T* ptr;
    __forceinline SmartPtrXAdd_1412d7c20() : ptr(0) {}
    __forceinline ~SmartPtrXAdd_1412d7c20() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec_1412d7c20 {
    T* ptr;
    __forceinline SmartPtrDec_1412d7c20() : ptr(0) {}
    __forceinline ~SmartPtrDec_1412d7c20() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry_1412d7c20 {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry_1412d7c20* next;
};

template <class V, class SP>
struct FragMap_1412d7c20 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry_1412d7c20<V>* sentinel;
    uint64_t pad20;
    MapEntry_1412d7c20<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        const MapEntry_1412d7c20<V>* buckets = entries;
        const MapEntry_1412d7c20<V>* found = 0;
        if (buckets) {
            const MapEntry_1412d7c20<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct OuterObj_1412d7c20 {
    volatile long refCount;
    uint32_t pad04;
    FragMap_1412d7c20<InnerObj_1412d7c20, SmartPtrXAdd_1412d7c20<InnerObj_1412d7c20> > subMap;

    __forceinline void Destroy() {
        BSTScatterTableBase_KillTable_2(reinterpret_cast<uint8_t*>(this) + 0x10, BSTScatterTableKernel_NoOpFunctor, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

static __forceinline const BSFixedString_1412d7c20& GetEmptyString_1412d7c20() {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

struct FragmentSystem_1412d7c20 {
    uint8_t pad00[0xe0];
    FragMap_1412d7c20<OuterObj_1412d7c20, SmartPtrDec_1412d7c20<OuterObj_1412d7c20> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d7c20
    bool GetPerkEntryFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d7c20& outScriptName, BSFixedString_1412d7c20& outFuncName) const;
};

bool FragmentSystem_1412d7c20::GetPerkEntryFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d7c20& outScriptName, BSFixedString_1412d7c20& outFuncName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec_1412d7c20<OuterObj_1412d7c20> outer;
    bool hasOuter = fragMap.Find(formId, outer) && outer.ptr;
    SmartPtrXAdd_1412d7c20<InnerObj_1412d7c20> inner;
    bool ok = hasOuter && outer.ptr->subMap.Find(subId, inner) && inner.ptr;
    BSFixedString_op_assign(&outScriptName, ok ? &inner.ptr->scriptName : &GetEmptyString_1412d7c20());
    BSFixedString_op_assign(&outFuncName, ok ? &inner.ptr->funcName : &GetEmptyString_1412d7c20());
    return ok;
}
}   // namespace f4m_1412d7c20

// @f4 0x1412d8110
// GameScript::FragmentSystem::GetTerminalMenuItemFragment   bgsgamescriptfragmentsystem.cpp:457
namespace f4m_1412d8120 {
struct BSFixedString_1412d8120 {
    const char* pData;
};

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern BSFixedString_1412d8120 DAT_1458d4170;
    extern uint32_t DAT_1458d4178;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
    void BSFixedString_ctor(BSFixedString_1412d8120* dst, const char* str);
    BSFixedString_1412d8120& BSFixedString_op_assign(BSFixedString_1412d8120* dst, const BSFixedString_1412d8120* src);
    void QEmptyString_2_destroy_empty();
    int atexit(void (*func)(void));
    void BSTScatterTableKernel_NoOpFunctor(const uint32_t& k, const void* v);
    void BSTScatterTableBase_KillTable_2(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void BSFixedString_dtor(void* str);
}

struct InnerObj_1412d8120 {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString_1412d8120 scriptName;
    BSFixedString_1412d8120 funcName;

    __forceinline void Destroy() {
        BSFixedString_dtor(&funcName);
        BSFixedString_dtor(&scriptName);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

template <class T>
struct SmartPtrXAdd_1412d8120 {
    T* ptr;
    __forceinline SmartPtrXAdd_1412d8120() : ptr(0) {}
    __forceinline ~SmartPtrXAdd_1412d8120() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec_1412d8120 {
    T* ptr;
    __forceinline SmartPtrDec_1412d8120() : ptr(0) {}
    __forceinline ~SmartPtrDec_1412d8120() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry_1412d8120 {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry_1412d8120* next;
};

template <class V, class SP>
struct FragMap_1412d8120 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry_1412d8120<V>* sentinel;
    uint64_t pad20;
    MapEntry_1412d8120<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        const MapEntry_1412d8120<V>* buckets = entries;
        const MapEntry_1412d8120<V>* found = 0;
        if (buckets) {
            const MapEntry_1412d8120<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct OuterObj_1412d8120 {
    volatile long refCount;
    uint32_t pad04;
    FragMap_1412d8120<InnerObj_1412d8120, SmartPtrXAdd_1412d8120<InnerObj_1412d8120> > subMap;

    __forceinline void Destroy() {
        BSTScatterTableBase_KillTable_2(reinterpret_cast<uint8_t*>(this) + 0x10, BSTScatterTableKernel_NoOpFunctor, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

static __forceinline const BSFixedString_1412d8120& GetEmptyString_1412d8120() {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

struct FragmentSystem_1412d8120 {
    uint8_t pad00[0x118];
    FragMap_1412d8120<OuterObj_1412d8120, SmartPtrDec_1412d8120<OuterObj_1412d8120> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d8120
    bool GetTerminalMenuItemFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d8120& outScriptName, BSFixedString_1412d8120& outFuncName) const;
};

bool FragmentSystem_1412d8120::GetTerminalMenuItemFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d8120& outScriptName, BSFixedString_1412d8120& outFuncName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec_1412d8120<OuterObj_1412d8120> outer;
    bool hasOuter = fragMap.Find(formId, outer) && outer.ptr;
    SmartPtrXAdd_1412d8120<InnerObj_1412d8120> inner;
    bool ok = hasOuter && outer.ptr->subMap.Find(subId, inner) && inner.ptr;
    BSFixedString_op_assign(&outScriptName, ok ? &inner.ptr->scriptName : &GetEmptyString_1412d8120());
    BSFixedString_op_assign(&outFuncName, ok ? &inner.ptr->funcName : &GetEmptyString_1412d8120());
    return ok;
}
}   // namespace f4m_1412d8120

// @f4 0x1412d84c0
// GameScript::FragmentSystem::GetFragmentBoundInfo   bgsgamescriptfragmentsystem.cpp:487
namespace f4m_1412d84d0 {
class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct ScriptRecord {
    volatile long references;
    unsigned char alignment[4];
    BSFixedString name;
};

void BSScript_BoundScript_ClearProperties(ScriptRecord*) throw();

struct BSAutoLock_1412d84d0
{
    explicit BSAutoLock_1412d84d0(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1412d84d0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct ScriptTable {};

bool BSTScatterTableBase_GetAtImpl(ScriptTable* table, uint32_t* id, ScriptRecord** out) throw();

struct Holder_1412d84d0
{
    bool GameScript_FragmentSystem_GetFragmentBoundInfo(uint32_t id, ScriptRecord** out);

    char pad00[0x158];
    ScriptTable table;              // 0x158
    char pad159[0x180 - 0x159];
    BSSpinLock lock;                // 0x180
};

bool Holder_1412d84d0::GameScript_FragmentSystem_GetFragmentBoundInfo(uint32_t id, ScriptRecord** out)
{
    BSAutoLock_1412d84d0 guard(&lock);
    bool result;
    if (BSTScatterTableBase_GetAtImpl(&table, &id, out) && *out != 0) {
        result = true;
    } else {
        result = false;
        ScriptRecord* entry = *out;
        if (entry) {
            *out = 0;
            if (_InterlockedDecrement(&entry->references) == 0) {
                BSScript_BoundScript_ClearProperties(entry);
                entry->name.~BSFixedString();
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(entry, false);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412d84d0

// @f4 0x1412d85b0
// GameScript::FragmentSystem::ClearFragments   bgsgamescriptfragmentsystem.cpp:498
namespace f4m_1412d85c0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer();
    T* pPtr;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const Key& a, const Key& b) { return a == b; }
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const Key& GetKey() const { return Storage::GetKey(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* e) { next = e; }
    void Destroy() { first.~Key(); second.~Value(); next = 0; }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    Key first;
    Value second;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* entries;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef Hash Hasher;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Key, class Value>
class BSTDefaultScatterTable;

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::Entry Entry;

    struct AlwaysMatchFunctor {
        bool operator()(const typename Traits::ValueType&) const { return true; }
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    template <class Predicate>
    bool ConditionalRemoveAt(Entry* entries, unsigned int hash, const Key& key, Predicate& predicate);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412d95f0
// @f4-second-body 0x1412d9230
// @f4-second-body 0x1412d96e0
// @f4-second-body 0x1412d9410
// @f4-second-body 0x1412d9500
// @f4-second-body 0x1412d97d0
template <class Traits>
template <class Predicate>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* entries, unsigned int hash, const Key& key, Predicate& predicate)
{
    if (!entries)
        return false;
    Entry* entry = GetEntry(entries, hash);
    if (entry->IsEmpty())
        return false;
    Entry* prev = 0;
    Entry* curr = entry;
    do {
        if (Traits::Hasher::Equal(curr->GetKey(), key)) {
            if (!predicate(curr->second))
                return false;
            if (prev) {
                prev->SetNext(curr->GetNext());
                curr->Destroy();
            } else if (curr->GetNext() == sentinel) {
                curr->Destroy();
            } else {
                Entry* next = curr->GetNext();
                curr->Destroy();
                curr->Relocate(*next);
                next->SetNext(0);
            }
            ++freeCount;
            return true;
        }
        prev = curr;
        curr = curr->GetNext();
    } while (curr != sentinel);
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor predicate;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, predicate);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    bool Remove(const Key& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class BoundScript;
}

namespace GameScript {
class FragmentSystem {
public:
    void ClearFragments(unsigned int auiFormID);

private:
    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;
    class PackageFragments;
    class PerkFragments;
    class TerminalFragments;

    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments> > kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments> > kTopicInfoFragments;
    BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments> > kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments> > kPackageFragments;
    BSSpinLock kPackageFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments> > kPerkFragments;
    BSSpinLock kPerkFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments> > kTerminalFragments;
    BSSpinLock kTerminalFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript> > kBoundScripts;
    BSSpinLock kBindInfoSpinLock;
};

// src: PC_PDB_2019 0x1412d85c0
void FragmentSystem::ClearFragments(unsigned int auiFormID)
{
    kQuestFragmentSpinLock.Lock();
    kQuestFragments.Remove(auiFormID);
    kQuestFragmentSpinLock.Unlock();

    kTopicInfoFragmentSpinLock.Lock();
    kTopicInfoFragments.Remove(auiFormID);
    kTopicInfoFragmentSpinLock.Unlock();

    kSceneFragmentSpinLock.Lock();
    kSceneFragments.Remove(auiFormID);
    kSceneFragmentSpinLock.Unlock();

    kPackageFragmentSpinLock.Lock();
    kPackageFragments.Remove(auiFormID);
    kPackageFragmentSpinLock.Unlock();

    kPerkFragmentSpinLock.Lock();
    kPerkFragments.Remove(auiFormID);
    kPerkFragmentSpinLock.Unlock();

    kTerminalFragmentSpinLock.Lock();
    kTerminalFragments.Remove(auiFormID);
    kTerminalFragmentSpinLock.Unlock();
}
}
}   // namespace f4m_1412d85c0

// @f4 0x1412d89d0
// GameScript::FragmentSystem::GetOrCreateTopicInfoFragments   bgsgamescriptfragmentsystem.cpp:541
namespace f4m_1412d89e0 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    bool BSTScatterTableBase_GetAtImpl_2(void* map, uint32_t* key, void* outPtr);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void BSTScatterTableBase_Rehash(void* map);
    void FragmentSystem_BeginEndFragments_dtor(void* obj);
}

struct MemoryContextTracker_1412d89e0 {
    uint32_t prev;
    MemoryContextTracker_1412d89e0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_1412d89e0() {
        etMemContextS = prev;
    }
};

struct FragObj_1412d89e0 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t f08;
    uint64_t f10;

    __forceinline void Destroy() {
        FragmentSystem_BeginEndFragments_dtor(this);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

struct SmartPtr_1412d89e0 {
    FragObj_1412d89e0* ptr;
    __forceinline SmartPtr_1412d89e0(FragObj_1412d89e0* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr_1412d89e0() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr_1412d89e0& other) {
        if (ptr != other.ptr) {
            FragObj_1412d89e0* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap_1412d89e0 {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr_1412d89e0& val, bool* inserted) {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        uint32_t h = hash;
        while (!BSTScatterTableKernel_SetAt(this, entries, h, &key, &val, inserted)) {
            BSTScatterTableBase_Rehash(this);
        }
        return true;
    }
};

struct FragmentSystem_1412d89e0 {
    uint8_t pad00[0x40];
    FragMap_1412d89e0 fragMap;

    void GetOrCreateTopicInfoFragments(uint32_t formId, SmartPtr_1412d89e0& out);
};

// Looks up or allocates and inserts script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d89e0
void FragmentSystem_1412d89e0::GetOrCreateTopicInfoFragments(uint32_t formId, SmartPtr_1412d89e0& out) {
    FragMap_1412d89e0* map = &fragMap;
    if (!BSTScatterTableBase_GetAtImpl_2(map, &formId, &out) || !out.ptr) {
        MemoryContextTracker_1412d89e0 tracker(0x16);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
        FragObj_1412d89e0* p;
        if (mem) {
            p = static_cast<FragObj_1412d89e0*>(mem);
            p->refCount = 0;
            p->f08 = 0;
            p->f10 = 0;
        } else {
            p = 0;
        }
        {
            SmartPtr_1412d89e0 tmp(p);
            out.Swap(tmp);
        }
        bool inserted;
        map->Insert(formId, out, &inserted);
    }
}
}   // namespace f4m_1412d89e0

// @f4 0x1412d8b60
// GameScript::FragmentSystem::GetOrCreateSceneFragments   bgsgamescriptfragmentsystem.cpp:554
namespace f4m_1412d8b70 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_14380b258[];
    extern uint8_t DAT_14380b260[];
    bool BSTScatterTableBase_GetAtImpl_3(void* map, uint32_t* key, void* outPtr);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_2(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void BSTScatterTableBase_Rehash_2(void* map);
    void FragmentSystem_SceneFragments_dtor(void* obj);
}

struct MemoryContextTracker_1412d8b70 {
    uint32_t prev;
    MemoryContextTracker_1412d8b70(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_1412d8b70() {
        etMemContextS = prev;
    }
};

struct SubTable_1412d8b70 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t pad20;
    void* entries;
    __forceinline SubTable_1412d8b70(void* s) : size(0), freeCount(0), freeOffset(0), sentinel(s), entries(0) {}
};

struct SceneFragments_1412d8b70 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t f08;
    uint64_t f10;
    SubTable_1412d8b70 t1;
    SubTable_1412d8b70 t2;

    __forceinline SceneFragments_1412d8b70() : refCount(0), f08(0), f10(0), t1(DAT_14380b258), t2(DAT_14380b260) {}

    __forceinline void Destroy() {
        FragmentSystem_SceneFragments_dtor(this);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

struct SmartPtr_1412d8b70 {
    SceneFragments_1412d8b70* ptr;
    __forceinline SmartPtr_1412d8b70(SceneFragments_1412d8b70* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr_1412d8b70() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr_1412d8b70& other) {
        if (ptr != other.ptr) {
            SceneFragments_1412d8b70* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap_1412d8b70 {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr_1412d8b70& val, bool* inserted) {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        uint32_t h = hash;
        while (!BSTScatterTableKernel_SetAt_2(this, entries, h, &key, &val, inserted)) {
            BSTScatterTableBase_Rehash_2(this);
        }
        return true;
    }
};

struct FragmentSystem_1412d8b70 {
    uint8_t pad00[0x78];
    FragMap_1412d8b70 fragMap;

    void GetOrCreateSceneFragments(uint32_t formId, SmartPtr_1412d8b70& out);
};

// Looks up or allocates and inserts scene script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d8b70
void FragmentSystem_1412d8b70::GetOrCreateSceneFragments(uint32_t formId, SmartPtr_1412d8b70& out) {
    FragMap_1412d8b70* map = &fragMap;
    if (!BSTScatterTableBase_GetAtImpl_3(map, &formId, &out) || !out.ptr) {
        MemoryContextTracker_1412d8b70 tracker(0x16);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x78, 0, false);
        SceneFragments_1412d8b70* p;
        if (mem) {
            p = new (mem) SceneFragments_1412d8b70();
        } else {
            p = 0;
        }
        {
            SmartPtr_1412d8b70 tmp(p);
            out.Swap(tmp);
        }
        bool inserted;
        map->Insert(formId, out, &inserted);
    }
}
}   // namespace f4m_1412d8b70

// @f4 0x1412d8d20
// GameScript::FragmentSystem::GetOrCreatePackageFragments   bgsgamescriptfragmentsystem.cpp:567
namespace f4m_1412d8d30 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    bool BSTScatterTableBase_GetAtImpl_4(void* map, uint32_t* key, void* outPtr);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
    void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_3(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void BSTScatterTableBase_Rehash_3(void* map);
    void FragmentSystem_PackageFragments_dtor(void* obj);
}

struct MemoryContextTracker_1412d8d30 {
    uint32_t prev;
    MemoryContextTracker_1412d8d30(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_1412d8d30() {
        etMemContextS = prev;
    }
};

struct FragObj_1412d8d30 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;

    __forceinline void Destroy() {
        FragmentSystem_PackageFragments_dtor(this);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
};

struct SmartPtr_1412d8d30 {
    FragObj_1412d8d30* ptr;
    __forceinline SmartPtr_1412d8d30(FragObj_1412d8d30* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr_1412d8d30() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr_1412d8d30& other) {
        if (ptr != other.ptr) {
            FragObj_1412d8d30* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap_1412d8d30 {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr_1412d8d30& val, bool* inserted) {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        uint32_t h = hash;
        while (!BSTScatterTableKernel_SetAt_3(this, entries, h, &key, &val, inserted)) {
            BSTScatterTableBase_Rehash_3(this);
        }
        return true;
    }
};

struct FragmentSystem_1412d8d30 {
    uint8_t pad00[0xb0];
    FragMap_1412d8d30 fragMap;

    void GetOrCreatePackageFragments(uint32_t formId, SmartPtr_1412d8d30& out);
};

// Looks up or allocates and inserts script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d8d30
void FragmentSystem_1412d8d30::GetOrCreatePackageFragments(uint32_t formId, SmartPtr_1412d8d30& out) {
    FragMap_1412d8d30* map = &fragMap;
    if (!BSTScatterTableBase_GetAtImpl_4(map, &formId, &out) || !out.ptr) {
        MemoryContextTracker_1412d8d30 tracker(0x16);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
        FragObj_1412d8d30* p;
        if (mem) {
            p = static_cast<FragObj_1412d8d30*>(mem);
            p->refCount = 0;
            p->f08 = 0;
            p->f10 = 0;
            p->f18 = 0;
        } else {
            p = 0;
        }
        {
            SmartPtr_1412d8d30 tmp(p);
            out.Swap(tmp);
        }
        bool inserted;
        map->Insert(formId, out, &inserted);
    }
}
}   // namespace f4m_1412d8d30

// @f4 0x1412d9220
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:606
namespace f4m_1412d9230 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_destructor(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_1412d9230(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412d9230

// @f4 0x1412d9310
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:606
namespace f4m_1412d9320 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry_1412d9320(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor(entry);
                    } else {
                        BSTScatterTableEntry_dtor(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412d9320

// @f4 0x1412d9400
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:606
namespace f4m_1412d9410 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_destructor_2(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_destructor_2(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_destructor_2(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412d9410

// @f4 0x1412d94f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:606
namespace f4m_1412d9500 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_2(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry_1412d9500(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_2(entry);
                    } else {
                        BSTScatterTableEntry_dtor_2(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412d9500

// @f4 0x1412d95e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:606
namespace f4m_1412d95f0 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_3(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry_1412d95f0(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_3(entry);
                    } else {
                        BSTScatterTableEntry_dtor_3(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412d95f0

// @f4 0x1412d96d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:606
namespace f4m_1412d96e0 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_destructor_3(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_1412d96e0(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_destructor_3(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_destructor_3(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412d96e0

// @f4 0x1412d97c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:606
namespace f4m_1412d97d0 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_4(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_4(entry);
                    } else {
                        BSTScatterTableEntry_dtor_4(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412d97d0

// @f4 0x1412d98b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:342
namespace f4m_1412d98c0 {
extern "C" void BSTSmartPointer_op_assign(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_1412d98c0

// @f4 0x1412d9920
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:342
namespace f4m_1412d9930 {
extern "C" void BSTSmartPointer_op_assign_2(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_2(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_2(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_1412d9930

// @f4 0x1412d9990
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:342
namespace f4m_1412d99a0 {
extern "C" void BSTSmartPointer_op_assign_3(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_3(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_3(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_1412d99a0

// @f4 0x1412d9a00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:342
namespace f4m_1412d9a10 {
extern "C" void BSTSmartPointer_op_assign_4(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_4(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_4(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_1412d9a10

// @f4 0x1412d9a70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:342
namespace f4m_1412d9a80 {
struct SharedRecord;

struct RecordReference
{
    SharedRecord* record;
};

struct FormEntry
{
    uint32_t formId;
    RecordReference value;
    FormEntry* next;
};

struct FormTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    FormEntry* chainEnd;

    const FormEntry* Find(const FormEntry* entries, uint32_t hash, const uint32_t& formId) const
    {
        const FormEntry* found = 0;
        const FormEntry* entry = entries ? entries + (static_cast<size_t>(hash) & (capacity - 1)) : 0;
        if (entry && entry->next)
        {
            do
            {
                if (entry->formId == formId)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_5(const FormEntry* entries, uint32_t hash, const uint32_t& formId,
                      RecordReference& value) const;
};

RecordReference* BSTSmartPointer_op_assign_5(RecordReference* output, const RecordReference* source);

bool FormTable::BSTScatterTableKernel_GetAt_5(const FormEntry* entries, uint32_t hash, const uint32_t& formId,
                             RecordReference& value) const
{
    const FormEntry* entry = Find(entries, hash, formId);
    const bool found = entry ? true : false;
    if (found)
    {
        BSTSmartPointer_op_assign_5(&value, &entry->value);
    }
    return found;
}
}   // namespace f4m_1412d9a80

// @f4 0x1412d9ae0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:342
namespace f4m_1412d9af0 {
extern "C" void BSTSmartPointer_op_assign_6(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_6(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_6(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_1412d9af0

// @f4 0x1412d9b50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:342
namespace f4m_1412d9b60 {
extern "C" void BSTSmartPointer_op_assign_7(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_7(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_7(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_1412d9b60

// @f4 0x1412d9bc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:342
namespace f4m_1412d9bd0 {
extern "C" void BSTSmartPointer_op_assign_8(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_8(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_8(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_1412d9bd0

// @f4 0x1412d9c30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:342
namespace f4m_1412d9c40 {
extern "C" void BSTSmartPointer_op_assign_9(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_9(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_9(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_1412d9c40

// @f4 0x1412d9ca0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:962
namespace f4m_1412d9cb0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void FragmentSystem_BeginEndFragments_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_3(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        FragmentSystem_BeginEndFragments_dtor(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_1412d9cb0

// @f4 0x1412d9db0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:962
namespace f4m_1412d9dc0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1412d9dc0 {
    volatile long refCount;
};

struct Cls_1412d9dc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_1412d9dc0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_2(Cls_1412d9dc0* self, void (*fn)(void*, void*), uint8_t flag)
{
    Entry_1412d9dc0* entry = static_cast<Entry_1412d9dc0*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted_1412d9dc0*>(rbx)->refCount) == 0) {
                            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x10);
                            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (DAT_1438cce00 != 2) {
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry_1412d9dc0*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* rbx = self->unk20;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_1412d9dc0

// @f4 0x1412d9ed0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:962
namespace f4m_1412d9ee0 {
extern char BSTScatterTableKernel_NoOpFunctor_3;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableBase_KillTable_2(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_2(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_3, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412d9ee0

// @f4 0x1412d9ff0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:438
namespace f4m_1412da000 {
struct RefCounted_1412da000 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void FragmentSystem_BeginEndFragments_dtor(RefCounted_1412da000* obj);
}

struct SmartPtr_1412da000 {
    RefCounted_1412da000* ptr;

    __forceinline SmartPtr_1412da000& operator=(const SmartPtr_1412da000& other) {
        RefCounted_1412da000* old = ptr;
        RefCounted_1412da000* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FragmentSystem_BeginEndFragments_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412da000(const SmartPtr_1412da000& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da000 value;
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da000& newValue, UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da000* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da000* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da000

// @f4 0x1412da1d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:438
namespace f4m_1412da1e0 {
struct RefCounted_1412da1e0 {
    volatile long refCount;
};

struct SmartPtr_1412da1e0 {
    RefCounted_1412da1e0* ptr;

    SmartPtr_1412da1e0(const SmartPtr_1412da1e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da1e0 value;
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da1e0& newValue, UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(SmartPtr_1412da1e0* dst, const SmartPtr_1412da1e0* src);

struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da1e0* value);
};

bool UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da1e0* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da1e0

// @f4 0x1412da360
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:438
namespace f4m_1412da370 {
struct RefCounted_1412da370 {
    volatile long refCount;
};

struct SmartPtr_1412da370 {
    RefCounted_1412da370* ptr;

    SmartPtr_1412da370(const SmartPtr_1412da370& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da370 value;
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da370& newValue, UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_3(SmartPtr_1412da370* dst, const SmartPtr_1412da370* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da370* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da370* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_3(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da370

// @f4 0x1412da4f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:438
namespace f4m_1412da500 {
struct RefCounted_1412da500 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void FragmentSystem_PackageFragments_dtor(RefCounted_1412da500* obj);
}

struct SmartPtr_1412da500 {
    RefCounted_1412da500* ptr;

    __forceinline SmartPtr_1412da500& operator=(const SmartPtr_1412da500& other) {
        RefCounted_1412da500* old = ptr;
        RefCounted_1412da500* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FragmentSystem_PackageFragments_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412da500(const SmartPtr_1412da500& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da500 value;
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da500& newValue, UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da500* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da500* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da500

// @f4 0x1412da6d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:438
namespace f4m_1412da6e0 {
struct RefCounted_1412da6e0 {
    volatile long refCount;
};

struct SmartPtr_1412da6e0 {
    RefCounted_1412da6e0* ptr;

    SmartPtr_1412da6e0(const SmartPtr_1412da6e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da6e0 value;
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da6e0& newValue, UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_5(SmartPtr_1412da6e0* dst, const SmartPtr_1412da6e0* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da6e0* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da6e0* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_5(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da6e0

// @f4 0x1412da860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:438
namespace f4m_1412da870 {
struct RefCounted_1412da870 {
    volatile long refCount;
};

struct SmartPtr_1412da870 {
    RefCounted_1412da870* ptr;

    SmartPtr_1412da870(const SmartPtr_1412da870& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412da870 value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412da870& newValue, UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_6(SmartPtr_1412da870* dst, const SmartPtr_1412da870* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da870* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412da870* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_6(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412da870

// @f4 0x1412da9f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:438
namespace f4m_1412daa00 {
struct RefCounted_1412daa00 {
    volatile long refCount;
};

struct SmartPtr_1412daa00 {
    RefCounted_1412daa00* ptr;

    SmartPtr_1412daa00(const SmartPtr_1412daa00& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412daa00 value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412daa00& newValue, UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_7(SmartPtr_1412daa00* dst, const SmartPtr_1412daa00* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412daa00* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412daa00* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_7(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412daa00

// @f4 0x1412dab80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:438
namespace f4m_1412dab90 {
struct RefCounted_1412dab90 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void FragmentSystem_SceneFragments_dtor(RefCounted_1412dab90* obj);
}

struct SmartPtr_1412dab90 {
    RefCounted_1412dab90* ptr;

    __forceinline SmartPtr_1412dab90& operator=(const SmartPtr_1412dab90& other) {
        RefCounted_1412dab90* old = ptr;
        RefCounted_1412dab90* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FragmentSystem_SceneFragments_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412dab90(const SmartPtr_1412dab90& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412dab90 value;
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412dab90& newValue, UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412dab90* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412dab90* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412dab90

// @f4 0x1412dad60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:438
namespace f4m_1412dad70 {
struct RefCounted_1412dad70 {
    volatile long refCount;
};

struct SmartPtr_1412dad70 {
    RefCounted_1412dad70* ptr;

    SmartPtr_1412dad70(const SmartPtr_1412dad70& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_1412dad70 value;
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_1412dad70& newValue, UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_9(SmartPtr_1412dad70* dst, const SmartPtr_1412dad70* src);

struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412dad70* value);
};

bool UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1412dad70* value) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_9(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412dad70

// @f4 0x1412daef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1058
namespace f4m_1412daf00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1412daf00

// @f4 0x1412daf80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:1058
namespace f4m_1412daf90 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_4(object);
}
}   // namespace f4m_1412daf90

// @f4 0x1412db010
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:1058
namespace f4m_1412db020 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_5(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_5(object);
}
}   // namespace f4m_1412db020

// @f4 0x1412db0a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:1058
namespace f4m_1412db0b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_1412db0b0

// @f4 0x1412db130
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaul   bstscattertable.h:1058
namespace f4m_1412db140 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_6(object);
}
}   // namespace f4m_1412db140

// @f4 0x1412db1c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1058
namespace f4m_1412db1d0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_7(object);
}
}   // namespace f4m_1412db1d0

// @f4 0x1412db250
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1058
namespace f4m_1412db260 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_8(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_8(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_7(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_8(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_8(object);
}
}   // namespace f4m_1412db260

// @f4 0x1412db2e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1058
namespace f4m_1412db2f0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_1412db2f0

// @f4 0x1412db370
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1058
namespace f4m_1412db380 {
struct Table_1412db380
{
    char pad00[0x20];
    void* entries;              // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_9(Table_1412db380* table, void* entries, uint32_t hash, const uint32_t* key, void* value, void* extra);
void BSTScatterTableBase_Rehash_9(Table_1412db380* table);

static inline uint32_t Hash_1412db380(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// Inserts the key, growing the table with BSTScatterTableBase_Rehash_9 until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_9(Table_1412db380* table, const uint32_t* key, void* value, void* extra)
{
    uint32_t hash = Hash_1412db380(*key);
    while (!BSTScatterTableKernel_SetAt_9(table, table->entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash_9(table);
}
}   // namespace f4m_1412db380

// @f4 0x1412dbaf0
// GameScript::FragmentSystem::Fragment::Fragment   bgsgamescriptfragmentsystem.h:116
namespace f4m_1412dbb00 {
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct Cls_1412dbb00 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Cls_1412dbb00* FragmentSystem_Fragment_ctor(Cls_1412dbb00* self, void* src, void* src2)
{
    self->unk00 = 0;
    BSFixedString_ctor_2(&self->unk08, src);
    BSFixedString_ctor_2(&self->unk10, src2);
    return self;
}
}   // namespace f4m_1412dbb00

// @f4 0x1412dbd60
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPo
namespace f4m_1412dbd70 {
struct MemoryManager;

// Reference-counted shared block; the count is its first field.
struct SharedBlock
{
    long refCount;
};

// Holder of one shared block reference.
struct SharedBlockHolder
{
    void* vtable;
    SharedBlock* block;  // 0x08
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FragmentSystem_BeginEndFragments_dtor(SharedBlock* block);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Drops the holder's reference; the last one destroys the block and returns its memory to the heap.
void BSTScatterTableDefaultKVStorage_dtor(SharedBlockHolder* holder)
{
    SharedBlock* block = holder->block;
    if (block && _InterlockedDecrement(&block->refCount) == 0)
    {
        FragmentSystem_BeginEndFragments_dtor(block);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
}
}   // namespace f4m_1412dbd70

// @f4 0x1412dbdc0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<BSScript::BoundScr
namespace f4m_1412dbdd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSScript_BoundScript_ClearProperties(char*);
void BSFixedString_dtor(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSScript_BoundScript_ClearProperties(value1);
            BSFixedString_dtor((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_1412dbdd0

// @f4 0x1412dbe20
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<Gam
namespace f4m_1412dbe30 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14023ab60 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder_14023ab60 {
    uint64_t unk00;
    RefCounted_14023ab60* ptr;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_3(Holder_14023ab60* self)
{
    RefCounted_14023ab60* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x8);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1412dbe30

// @f4 0x1412dbe80
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPoi
namespace f4m_1412dbe90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FragmentSystem_PackageFragments_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_4(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FragmentSystem_PackageFragments_dtor(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_1412dbe90

// @f4 0x1412dbee0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointe
namespace f4m_1412dbef0 {
// Stand-in for the reference-counted control block held by the smart pointer.
// src: reasoned from the release path and the neighbouring scatter-table helpers.
struct RefCountedObject {
    long refCount;      // +0x00 interlocked decrement target
    uint32_t unk04;     // +0x04
    uint32_t unk08;     // +0x08
    uint32_t unk0C;     // +0x0c
    char table;         // +0x10 managed scatter table passed to BSTScatterTableBase_KillTable_2
};

// Stand-in for the holder: the object pointer lives at offset 8.
// src: reasoned from the release path.
struct SmartPtr {
    void* unk00;              // +0x00
    RefCountedObject* object; // +0x08
};

extern "C" char BSTScatterTableKernel_NoOpFunctor_3;
extern "C" char DAT_1438cc980;
extern "C" long DAT_1438cce00;

extern "C" void BSTScatterTableBase_KillTable_2(void* table, const void* dispose, bool freeEntries);
extern "C" void MemoryManager_UpdateInitState(void* allocator, long* initFlag);
extern "C" void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

extern "C" void BSTScatterTableDefaultKVStorage_dtor_5(SmartPtr* self)
{
    RefCountedObject* object = self->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_2(&object->table, &BSTScatterTableKernel_NoOpFunctor_3, true);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
}
}   // namespace f4m_1412dbef0

// @f4 0x1412dbf40
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPoint
namespace f4m_1412dbf50 {
// Releases a reference to a shared, ref-counted hash map block and frees it on the last release.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap {
    uint32_t data;
};

struct SharedMapEntry;
void BSTScatterTableKernel_NoOpFunctor_2(SharedMapEntry* entry, void* value);
typedef void (*SharedMapVisitor)(SharedMapEntry* entry, void* value);
void BSTScatterTableBase_KillTable(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
};

void BSTScatterTableDefaultKVStorage_dtor_6(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable(&block->map, BSTScatterTableKernel_NoOpFunctor_2, true);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_1412dbf50

// @f4 0x1412dbfa0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmart
namespace f4m_1412dbfb0 {
struct MemoryManager;
struct FixedString;
struct NameIndexEntry;
struct NameRecord;
struct Registry;

struct NameIndex
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const NameIndexEntry* chainEnd;
    Registry* owner;
    NameIndexEntry* entries;
};

struct SharedNameIndex
{
    long referenceCount;
    Registry* owner;
    NameIndex index;
};

struct NameIndexReference
{
    Registry* registry;
    SharedNameIndex* sharedIndex;

    void BSTScatterTableDefaultKVStorage_dtor_7();
};

typedef void (*UnlinkNameRecord)(FixedString* key, NameRecord** record);
void BSTScatterTableKernel_NoOpFunctor_3(FixedString* key, NameRecord** record);
void BSTScatterTableBase_KillTable_2(NameIndex* index, UnlinkNameRecord unlink, bool releaseEntries);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

void NameIndexReference::BSTScatterTableDefaultKVStorage_dtor_7()
{
    SharedNameIndex* held = sharedIndex;
    if (held && !_InterlockedDecrement(&held->referenceCount))
    {
        BSTScatterTableBase_KillTable_2(&held->index, BSTScatterTableKernel_NoOpFunctor_3, true);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, held, false);
    }
}
}   // namespace f4m_1412dbfb0

// @f4 0x1412dc000
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPoint
namespace f4m_1412dc010 {
struct SharedState
{
    volatile long referenceCount;
};

struct SharedReference
{
    void* dispatch;
    SharedState* state;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FragmentSystem_SceneFragments_dtor(SharedState* state);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableDefaultKVStorage_dtor_8(SharedReference* reference)
{
    SharedState* state = reference->state;
    if (state && !_InterlockedDecrement(&state->referenceCount))
    {
        FragmentSystem_SceneFragments_dtor(state);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, state, false);
    }
}
}   // namespace f4m_1412dc010

// @f4 0x1412dc060
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPo
namespace f4m_1412dc070 {
extern "C" void BSTScatterTableBase_KillTable_2(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_3;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1412dc070 {
    uint8_t unk00[8];
    void* ref;
};

struct Ref_1412dc070 {
    volatile long refCount;
    uint8_t unk04[12];
    uint8_t body[1];
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_9(Cls_1412dc070* self)
{
    Ref_1412dc070* ref = static_cast<Ref_1412dc070*>(self->ref);
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    BSTScatterTableBase_KillTable_2(ref->body, &BSTScatterTableKernel_NoOpFunctor_3, true);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ref, false);
}
}   // namespace f4m_1412dc070

// @f4 0x1412dc0c0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,B   bstscattertable.h:73
namespace f4m_1412dc0d0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void FragmentSystem_BeginEndFragments_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_5(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FragmentSystem_BeginEndFragments_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1412dc0d0

// @f4 0x1412dc120
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSScript:   bstscattertable.h:73
namespace f4m_1412dc130 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSScript_BoundScript_ClearProperties(char*);
void BSFixedString_dtor(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSScript_BoundScript_ClearProperties(value1);
            BSFixedString_dtor((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_1412dc130

// @f4 0x1412dc190
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,BSTSmartPo   bstscattertable.h:73
namespace f4m_1412dc1a0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1412dc1a0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder_1412dc1a0 {
    uint64_t unk00;
    RefCounted_1412dc1a0* ptr;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_6(Holder_1412dc1a0* self)
{
    RefCounted_1412dc1a0* p = self->ptr;
    self->unk10 = 0;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(p) + 0x10);
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(p) + 0x8);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
    }
}
}   // namespace f4m_1412dc1a0

// @f4 0x1412dc200
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,BS   bstscattertable.h:73
namespace f4m_1412dc210 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void FragmentSystem_PackageFragments_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_7(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FragmentSystem_PackageFragments_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1412dc210

// @f4 0x1412dc260
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,BSTSm   bstscattertable.h:73
namespace f4m_1412dc270 {
struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_3[];
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_2(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_2(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            BSTScatterTableBase_KillTable_2(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_3, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1412dc270

// @f4 0x1412dc2d0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,BSTS   bstscattertable.h:73
namespace f4m_1412dc2e0 {
extern "C" void BSTScatterTableBase_KillTable(void* self, const void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_4;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412dc2e0_RefCounted
{
    volatile long refCount;
};

struct FUN_1412dc2e0_Struct
{
    uint64_t unk00;
    FUN_1412dc2e0_RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_3(FUN_1412dc2e0_Struct* self)
{
    FUN_1412dc2e0_RefCounted* ptr = self->ptr08;
    self->unk10 = 0;
    if (ptr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ptr->refCount) != 0) {
        return;
    }
    BSTScatterTableBase_KillTable(reinterpret_cast<uint8_t*>(ptr) + 0x10, &BSTScatterTableKernel_NoOpFunctor_4, 1);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1412dc2e0

// @f4 0x1412dc340
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int   bstscattertable.h:73
namespace f4m_1412dc350 {
extern "C" void BSTScatterTableBase_KillTable_2(void* self, const void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor_3;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412dc2e0_RefCounted
{
    volatile long refCount;
};

struct FUN_1412dc2e0_Struct
{
    uint64_t unk00;
    FUN_1412dc2e0_RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_8(FUN_1412dc2e0_Struct* self)
{
    FUN_1412dc2e0_RefCounted* ptr = self->ptr08;
    self->unk10 = 0;
    if (ptr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ptr->refCount) != 0) {
        return;
    }
    BSTScatterTableBase_KillTable_2(reinterpret_cast<uint8_t*>(ptr) + 0x10, &BSTScatterTableKernel_NoOpFunctor_3, 1);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1412dc350

// @f4 0x1412dc3b0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,BSTS   bstscattertable.h:73
namespace f4m_1412dc3c0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the shared object; its destructor is FragmentSystem_SceneFragments_dtor.
class Shared_FUN_1412dca40
{
public:
    ~Shared_FUN_1412dca40() throw();

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    long refCount;     // 0x00
};

class Holder_1412dc3c0
{
public:
    void BSTScatterTableEntry_dtor_9();

    void* unknown00;
    Shared_FUN_1412dca40* shared;   // 0x08
    uint64_t value;                 // 0x10
};

void Holder_1412dc3c0::BSTScatterTableEntry_dtor_9()
{
    Shared_FUN_1412dca40* p = shared;
    value = 0;
    if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
        delete p;
}
}   // namespace f4m_1412dc3c0

// @f4 0x1412dc410
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int,B   bstscattertable.h:73
namespace f4m_1412dc420 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char BSTScatterTableKernel_NoOpFunctor_3;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTScatterTableBase_KillTable_2(void* p, void* arg, bool flag);

struct SharedBlock_FUN_1412dc420
{
    volatile long refCount;
    long pad;
    char payload[1];
};

struct Holder_FUN_1412dc420
{
    void* pad0;
    SharedBlock_FUN_1412dc420* block;
    void* second;

    void BSTScatterTableEntry_dtor_4();
};

void Holder_FUN_1412dc420::BSTScatterTableEntry_dtor_4()
{
    SharedBlock_FUN_1412dc420* b = block;
    second = 0;
    if (b && _InterlockedDecrement(&b->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_2(b->payload + 8, &BSTScatterTableKernel_NoOpFunctor_3, true);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, b, false);
    }
}
}   // namespace f4m_1412dc420

// @f4 0x1412dc4e0
// BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412dc4f0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FragmentSystem_BeginEndFragments_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FragmentSystem_BeginEndFragments_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1412dc4f0

// @f4 0x1412dc540
// BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412dc550 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401b2210_Struct
{
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTSmartPointer_dtor_2(FUN_1401b2210_Struct** self)
{
    FUN_1401b2210_Struct* obj = *self;
    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            BSFixedString_dtor((uint8_t*)obj + 0x10);
            BSFixedString_dtor((uint8_t*)obj + 0x8);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1412dc550

// @f4 0x1412dc5a0
// BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412dc5b0 {
// Lock-ceremony globals (claim 115/133 family).
extern int DAT_1438cce00;
extern char DAT_1438cc980;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void FragmentSystem_PackageFragments_dtor(void*);
extern void MemoryManager_Deallocate(void*, void*, int);

// Holder: refcounted object pointer at +0x00.
struct P1_196 {
    void* f00;              // +0x00
};

void BSTSmartPointer_dtor_3(P1_196* p1)
{
    void* obj = p1->f00;
    if (obj && _InterlockedDecrement((long*)obj) == 0) {
        FragmentSystem_PackageFragments_dtor(obj);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, 0);
    }
}
}   // namespace f4m_1412dc5b0

// @f4 0x1412dc600
// BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412dc610 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_3[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_2(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_4(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_2(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412dc610

// @f4 0x1412dc660
// BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412dc670 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_4[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_5(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_4, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412dc670

// @f4 0x1412dc6c0
// BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412dc6d0 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_3[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_2(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_6(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_2(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412dc6d0

// @f4 0x1412dc720
// BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412dc730 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct RefCountedBuffer
{
    long referenceCount;
};

void FragmentSystem_SceneFragments_dtor(RefCountedBuffer* buffer);

void BSTSmartPointer_dtor_7(RefCountedBuffer* const* reference)
{
    RefCountedBuffer* buffer = *reference;
    if (buffer && _InterlockedDecrement(&buffer->referenceCount) == 0)
    {
        FragmentSystem_SceneFragments_dtor(buffer);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, buffer, false);
    }
}
}   // namespace f4m_1412dc730

// @f4 0x1412dc780
// BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412dc790 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_3[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_2(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_8(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_2(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_1412dc790

// @f4 0x1412dc7e0
// GameScript::FragmentSystem::BeginEndFragments::~BeginEndFragments
namespace f4m_1412dc7f0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14023a760 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

struct Ref_14023a760 {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[8];
    uint8_t unk10[8];
};

static inline void Release_14023a760(Ref_14023a760* ref)
{
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    BSFixedString_dtor(&ref->unk10);
    BSFixedString_dtor(&ref->unk08);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ref, false);
}

extern "C" void FragmentSystem_BeginEndFragments_dtor(Cls_14023a760* self)
{
    Release_14023a760(static_cast<Ref_14023a760*>(self->ptr10));
    Release_14023a760(static_cast<Ref_14023a760*>(self->ptr08));
}
}   // namespace f4m_1412dc7f0

// @f4 0x1412dc8a0
// GameScript::FragmentSystem::Fragment::~Fragment
namespace f4m_1412dc8b0 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};
void BSFixedString_dtor(void**);

// Releases both held references, the second one in tail position.
void FragmentSystem_Fragment_dtor(RefSlotHolder* self)
{
    BSFixedString_dtor((void**)&self->second);
    return BSFixedString_dtor((void**)&self->first);
}
}   // namespace f4m_1412dc8b0

// @f4 0x1412dc8c0
// GameScript::FragmentSystem::PackageFragments::~PackageFragments
namespace f4m_1412dc8d0 {
struct Object;
struct Type1_18;
struct Type2_10;
struct Type3_8;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Object
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	Type1_18* p18;
};

struct Type1_18
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

struct Type2_10
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

struct Type3_8
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void FragmentSystem_PackageFragments_dtor(Object* apThis)
{
	Type1_18* v0 = apThis->p18;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	v0->k10.~BSFixedString();
	v0->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	Type2_10* v1 = apThis->p10;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u0))
	{
	v1->k10.~BSFixedString();
	v1->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
	Type3_8* v2 = apThis->p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u0))
	{
	v2->k10.~BSFixedString();
	v2->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v2, false);
	}
	}
}
}   // namespace f4m_1412dc8d0

// @f4 0x1412dca30
// GameScript::FragmentSystem::SceneFragments::~SceneFragments
namespace f4m_1412dca40 {
struct Object;
struct Type1_10;
struct Type2_8;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member20_Object
{
	char data[0x30];
};

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Type2_8* p8;
	Type1_10* p10;
	char pad18[0x8];
	Member20_Object k20;
	Member50_Object k50;
};

struct Type1_10
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

struct Type2_8
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char BSTScatterTableKernel_NoOpFunctor_5[];
extern char BSTScatterTableKernel_NoOpFunctor_3[];
void BSTScatterTableBase_KillTable_3(void*, void*, unsigned char);
void BSTScatterTableBase_KillTable_2(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void FragmentSystem_SceneFragments_dtor(Object* apThis)
{
	BSTScatterTableBase_KillTable_3(&apThis->k50, BSTScatterTableKernel_NoOpFunctor_5, 1);
	BSTScatterTableBase_KillTable_2(&apThis->k20, BSTScatterTableKernel_NoOpFunctor_3, 1);
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	v0->k10.~BSFixedString();
	v0->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	Type2_8* v1 = apThis->p8;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u0))
	{
	v1->k10.~BSFixedString();
	v1->k8.~BSFixedString();
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
}
}   // namespace f4m_1412dca40

// @f4 0x1412dcb60
// BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dcb70 {
struct Ref {
    volatile long ref;
};
extern "C" void FragmentSystem_BeginEndFragments_dtor(Ref*);
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager*, int*);
Ref** BSTSmartPointer_op_assign(Ref** dst, Ref** src) {
    Ref* val = *src;
    Ref* old = *dst;
    if (val != old) {
        if (val) _InterlockedIncrement(&val->ref);
        *dst = val;
        if (old && _InterlockedDecrement(&old->ref) == 0) {
            FragmentSystem_BeginEndFragments_dtor(old);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return dst;
}
}   // namespace f4m_1412dcb70

// @f4 0x1412dcc00
// BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dcc10 {
extern "C" void BSScript_BoundScript_ClearProperties(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1412dcc10 {
    volatile long refCount;
};

struct Cls_1412dcc10 {
    void* ptr;
};

extern "C" Cls_1412dcc10* BSTSmartPointer_op_assign_2(Cls_1412dcc10* self, void** src)
{
    void* rax = *src;
    void* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted_1412dcc10*>(rax)->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&static_cast<RefCounted_1412dcc10*>(rdi)->refCount) == 0) {
                BSScript_BoundScript_ClearProperties(rdi);
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(rdi) + 8);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412dcc10

// @f4 0x1412dcc80
// BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dcc90 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1412dcc90 {
    volatile long refCount;
};

struct Cls_1412dcc90 {
    RefCounted_1412dcc90* ptr;
};

extern "C" Cls_1412dcc90* BSTSmartPointer_op_assign_3(Cls_1412dcc90* self, Cls_1412dcc90* other)
{
    RefCounted_1412dcc90* rax = other->ptr;
    RefCounted_1412dcc90* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(rdi) + 0x10);
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(rdi) + 8);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412dcc90

// @f4 0x1412dcd00
// BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412dcd10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_10(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(old);
            BSFixedString_dtor(p + 16);
            BSFixedString_dtor(p + 8);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1412dcd10

// @f4 0x1412dcda0
// BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dcdb0 {
struct Ref {
    volatile long ref;
};
extern "C" void FragmentSystem_PackageFragments_dtor(Ref*);
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager*, int*);
Ref** BSTSmartPointer_op_assign_4(Ref** dst, Ref** src) {
    Ref* val = *src;
    Ref* old = *dst;
    if (val != old) {
        if (val) _InterlockedIncrement(&val->ref);
        *dst = val;
        if (old && _InterlockedDecrement(&old->ref) == 0) {
            FragmentSystem_PackageFragments_dtor(old);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return dst;
}
}   // namespace f4m_1412dcdb0

// @f4 0x1412dce40
// BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dce50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_3;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_2(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_5(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_2(previous->payload, &BSTScatterTableKernel_NoOpFunctor_3, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412dce50

// @f4 0x1412dcee0
// BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dcef0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_4;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_6(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable(previous->payload, &BSTScatterTableKernel_NoOpFunctor_4, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412dcef0

// @f4 0x1412dcf80
// BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dcf90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_3;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_2(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_7(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_2(previous->payload, &BSTScatterTableKernel_NoOpFunctor_3, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412dcf90

// @f4 0x1412dd020
// BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dd030 {
// Intrusive smart pointer assignment: takes a reference on the new object, then drops the old one; the last
// reference destroys the old object and returns its memory to the pool.

struct RefPool1412dd030
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern RefPool1412dd030 DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefCounted1412dd030
{
	void FragmentSystem_SceneFragments_dtor();

	long refCount;  // 00
};

struct RefPointer1412dd030
{
	RefPointer1412dd030& operator=(const RefPointer1412dd030& a_rhs);

	RefCounted1412dd030* ptr;  // 00
};

// src: reasoned name (smart pointer copy assignment)
RefPointer1412dd030& RefPointer1412dd030::operator=(const RefPointer1412dd030& a_rhs)
{
	RefCounted1412dd030* incoming = a_rhs.ptr;
	RefCounted1412dd030* old = ptr;
	if (incoming != old) {
		if (incoming)
			_InterlockedIncrement(&incoming->refCount);
		ptr = incoming;
		if (old && _InterlockedDecrement(&old->refCount) == 0) {
			old->FragmentSystem_SceneFragments_dtor();
			if (DAT_1438cce00 != 2)
				DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
			DAT_1438cc980.MemoryManager_Deallocate(old, 0);
		}
	}
	return *this;
}
}   // namespace f4m_1412dd030

// @f4 0x1412dd0c0
// BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412dd0d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_3;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_2(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_op_assign_9(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_2(previous->payload, &BSTScatterTableKernel_NoOpFunctor_3, true);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412dd0d0

// @f4 0x1412dd460
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd470 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Shared state with an intrusive count in its first field; torn down by FragmentSystem_BeginEndFragments_dtor.
struct SharedState
{
    volatile long refCount;
};

void FragmentSystem_BeginEndFragments_dtor(SharedState* state);

// Handle onto a shared state plus a cached pointer into it.
struct StateHandle
{
    uint64_t unk00;
    SharedState* state;  // 0x08
    void* cached;        // 0x10

    ~StateHandle()
    {
        SharedState* shared = state;
        cached = 0;
        if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        {
            FragmentSystem_BeginEndFragments_dtor(shared);
            GameHeapFree(shared);
        }
    }

    StateHandle* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: releases the shared state and frees the handle when asked to.
StateHandle* StateHandle::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    this->~StateHandle();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1412dd470

// @f4 0x1412dd510
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412dd520

// @f4 0x1412dd570
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd580 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor_6(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_6(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412dd580

// @f4 0x1412dd5d0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd5e0 {
class MemoryManager;

struct SharedScriptStorage1412dd5e0 {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner1412dd5e0 {
    void* unknown00;
    SharedScriptStorage1412dd5e0* storage;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FragmentSystem_PackageFragments_dtor(SharedScriptStorage1412dd5e0* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner1412dd5e0* DestroySharedScriptStorageOwner_1412dd5e0(SharedScriptStorageOwner1412dd5e0* owner, uint32_t flags)
{
    SharedScriptStorage1412dd5e0* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        FragmentSystem_PackageFragments_dtor(storage);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_1412dd5e0

// @f4 0x1412dd680
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412dd690

// @f4 0x1412dd6e0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd6f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_3(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412dd6f0

// @f4 0x1412dd740
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor_8(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_8(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_8(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412dd750

// @f4 0x1412dd7a0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd7b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);

namespace GameScript {
namespace FragmentSystem {
struct SceneFragments {
    volatile long m_uiRefCount;
};
} // namespace FragmentSystem
} // namespace GameScript

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : TStorage<TKey, TValue> {
    BSTScatterTableEntry* pNext;
};

typedef BSTSmartPointer<GameScript::FragmentSystem::SceneFragments> SceneFragmentsPtr;
typedef BSTScatterTableDefaultKVStorage<unsigned int, SceneFragmentsPtr> SceneFragmentsStorage;
typedef BSTScatterTableEntry<unsigned int, SceneFragmentsPtr, BSTScatterTableDefaultKVStorage> SceneFragmentsEntry;

void FragmentSystem_SceneFragments_dtor(GameScript::FragmentSystem::SceneFragments* pPtr);

// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
SceneFragmentsEntry* BSTScatterTableEntry_scalar_deleting_destructor_3(SceneFragmentsEntry* entry, int flags)
{
    GameScript::FragmentSystem::SceneFragments* pPtr = entry->Value.pPtr;
    entry->pNext = nullptr;

    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->m_uiRefCount) == 0)
    {
        FragmentSystem_SceneFragments_dtor(pPtr);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pPtr, false);
    }

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, entry, false);
    }

    return entry;
}
}   // namespace f4m_1412dd7b0

// @f4 0x1412dd850
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412dd860 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Object1412dd860;

void BSTScatterTableEntry_dtor_4(Object1412dd860* object);

// Deleting destructor: destroys the object and frees it when asked to.
Object1412dd860* BSTScatterTableEntry_scalar_deleting_destructor_9(Object1412dd860* object, uint32_t flags)
{
    BSTScatterTableEntry_dtor_4(object);
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), object, false);
    return object;
}
}   // namespace f4m_1412dd860

// @f4 0x1412dd8b0
// GameScript::FragmentSystem::BeginEndFragments::`scalar deleting destructor'
namespace f4m_1412dd8c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FragmentSystem_BeginEndFragments_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FragmentSystem_BeginEndFragments_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FragmentSystem_BeginEndFragments_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412dd8c0

// @f4 0x1412dd910
// GameScript::FragmentSystem::Fragment::`scalar deleting destructor'
namespace f4m_1412dd920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* FragmentSystem_Fragment_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    BSFixedString_dtor((char*)apArg1 + 8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412dd920

// @f4 0x1412dd980
// GameScript::FragmentSystem::PackageFragments::`scalar deleting destructor'
namespace f4m_1412dd990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FragmentSystem_PackageFragments_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FragmentSystem_PackageFragments_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FragmentSystem_PackageFragments_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412dd990

// @f4 0x1412dd9e0
// GameScript::FragmentSystem::PerkFragments::`scalar deleting destructor'
namespace f4m_1412dd9f0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_3(void* member);
void BSTScatterTableBase_KillTable_2(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* FragmentSystem_PerkFragments_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_2(object->members, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412dd9f0

// @f4 0x1412dda50
// GameScript::FragmentSystem::QuestFragments::`scalar deleting destructor'
namespace f4m_1412dda60 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_4(void* member);
void BSTScatterTableBase_KillTable(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* FragmentSystem_QuestFragments_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable(object->members, BSTScatterTableKernel_NoOpFunctor_4, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412dda60

// @f4 0x1412ddac0
// GameScript::FragmentSystem::QuestStageFragments::`scalar deleting destructor'
namespace f4m_1412ddad0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_3(void* member);
void BSTScatterTableBase_KillTable_2(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* FragmentSystem_QuestStageFragments_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_2(object->members, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412ddad0

// @f4 0x1412ddb30
// GameScript::FragmentSystem::SceneFragments::`scalar deleting destructor'
namespace f4m_1412ddb40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FragmentSystem_SceneFragments_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FragmentSystem_SceneFragments_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FragmentSystem_SceneFragments_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412ddb40

// @f4 0x1412ddb90
// GameScript::FragmentSystem::TerminalFragments::`scalar deleting destructor'
namespace f4m_1412ddba0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableKernel_NoOpFunctor_3(void* member);
void BSTScatterTableBase_KillTable_2(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* FragmentSystem_TerminalFragments_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_2(object->members, BSTScatterTableKernel_NoOpFunctor_3, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412ddba0

// @f4 0x1412ddc90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Alloc   bstscattertable.h:1665
namespace f4m_1412ddca0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddca0

// @f4 0x1412ddce0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412ddcf0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddcf0

// @f4 0x1412ddd30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412ddd40 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddd40

// @f4 0x1412ddd80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Alloca   bstscattertable.h:1665
namespace f4m_1412ddd90 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddd90

// @f4 0x1412dddd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412ddde0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddde0

// @f4 0x1412dde20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412dde30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412dde30

// @f4 0x1412dde70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::All   bstscattertable.h:1665
namespace f4m_1412dde80 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412dde80

// @f4 0x1412ddec0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412dded0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_8(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412dded0

// @f4 0x1412ddf10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Alloc   bstscattertable.h:1665
namespace f4m_1412ddf20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_9(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddf20

// @f4 0x1412de110
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deall   bstscattertable.h:1666
namespace f4m_1412de120 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de120

// @f4 0x1412de150
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1412de160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de160

// @f4 0x1412de190
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1412de1a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de1a0

// @f4 0x1412de1d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallo   bstscattertable.h:1666
namespace f4m_1412de1e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de1e0

// @f4 0x1412de210
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocat   bstscattertable.h:1666
namespace f4m_1412de220 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de220

// @f4 0x1412de250
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Dealloca   bstscattertable.h:1666
namespace f4m_1412de260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de260

// @f4 0x1412de290
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Dea   bstscattertable.h:1666
namespace f4m_1412de2a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de2a0

// @f4 0x1412de2d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Dealloca   bstscattertable.h:1666
namespace f4m_1412de2e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de2e0

// @f4 0x1412de310
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deall   bstscattertable.h:1666
namespace f4m_1412de320 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_9(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412de320

// @f4 0x1412de470
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:301
namespace f4m_1412de480 {
// One entry of the hash map: key, value, chain link.
struct Entry1412de480 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1412de480* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1412de480 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1412de480* sentinel;   // 10 (end of chain)

    Entry1412de480* BSTScatterTableKernel_GetAt_10(Entry1412de480* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1412de480* ScatterTable1412de480::BSTScatterTableKernel_GetAt_10(Entry1412de480* entries, uint32_t hash, const uint32_t& key)
{
    Entry1412de480* result = NULL;
    if (entries != NULL)
    {
        Entry1412de480* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1412de480

// @f4 0x1412de4d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:301
namespace f4m_1412de4e0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_11(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_11(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412de4e0

// @f4 0x1412de530
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:301
namespace f4m_1412de540 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_12(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_12(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412de540

// @f4 0x1412de590
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:301
namespace f4m_1412de5a0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_13(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_13(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412de5a0

// @f4 0x1412de5f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:301
namespace f4m_1412de600 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_14(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_14(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412de600

// @f4 0x1412de650
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:301
namespace f4m_1412de660 {
// One entry of the hash map: key, value, chain link.
struct Entry1412de660 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1412de660* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1412de660 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1412de660* sentinel;   // 10 (end of chain)

    Entry1412de660* BSTScatterTableKernel_GetAt_15(Entry1412de660* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1412de660* ScatterTable1412de660::BSTScatterTableKernel_GetAt_15(Entry1412de660* entries, uint32_t hash, const uint32_t& key)
{
    Entry1412de660* result = NULL;
    if (entries != NULL)
    {
        Entry1412de660* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1412de660

// @f4 0x1412de6b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:301
namespace f4m_1412de6c0 {
// One entry of the hash map: key, value, chain link.
struct Entry1412de6c0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1412de6c0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1412de6c0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1412de6c0* sentinel;   // 10 (end of chain)

    Entry1412de6c0* BSTScatterTableKernel_GetAt_16(Entry1412de6c0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1412de6c0* ScatterTable1412de6c0::BSTScatterTableKernel_GetAt_16(Entry1412de6c0* entries, uint32_t hash, const uint32_t& key)
{
    Entry1412de6c0* result = NULL;
    if (entries != NULL)
    {
        Entry1412de6c0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1412de6c0

// @f4 0x1412de710
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:301
namespace f4m_1412de720 {
// One entry of the hash map: key, value, chain link.
struct Entry1412de720 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1412de720* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1412de720 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1412de720* sentinel;   // 10 (end of chain)

    Entry1412de720* BSTScatterTableKernel_GetAt_17(Entry1412de720* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1412de720* ScatterTable1412de720::BSTScatterTableKernel_GetAt_17(Entry1412de720* entries, uint32_t hash, const uint32_t& key)
{
    Entry1412de720* result = NULL;
    if (entries != NULL)
    {
        Entry1412de720* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1412de720

// @f4 0x1412de770
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:301
namespace f4m_1412de780 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_18(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_18(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412de780

// @f4 0x1412de7d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1133
namespace f4m_1412de7e0 {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1412de7e0

// @f4 0x1412de870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:1133
namespace f4m_1412de880 {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_2(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1412de880

// @f4 0x1412de910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:1133
namespace f4m_1412de920 {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_3(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_5(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_3(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1412de920

// @f4 0x1412de9b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:1133
namespace f4m_1412de9c0 {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_4(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_4(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_4(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1412de9c0

// @f4 0x1412dea50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaul   bstscattertable.h:1133
namespace f4m_1412dea60 {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_5(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_6(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_5(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1412dea60

// @f4 0x1412deaf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1133
namespace f4m_1412deb00 {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_6(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_7(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_6(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1412deb00

// @f4 0x1412deb90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1133
namespace f4m_1412deba0 {
// A chain node in the hash table: key at offset 0, reference-counted payload
// at offset 8, next node in the chain at offset 0x10.
struct Node {
    uint32_t key;
    uint32_t unk04;
    void* value;
    Node* next;
};

// The table's control block.
struct Table {
    uint32_t unk00;
    uint32_t numBuckets;
    uint32_t unk08;
    uint32_t unk0c;
    Node* end;
    uint32_t unk18;
    uint32_t unk1c;
    Node* buckets;
};

struct Key {
    uint32_t value;
};

extern "C" {
void BSCRC32_GenerateCRC(uint32_t* hashOut, uint32_t key, uint32_t seed);
void BSTSmartPointer_op_assign_7(void** dst, void** src);
}

// Look up a key in the table and, when found, assign its payload into *out.
bool BSTScatterTableBase_GetAtImpl_8(Table* table, Key* key, void** out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key->value, 0);

    Node* found = nullptr;
    Node* buckets = table->buckets;
    if (buckets != nullptr) {
        Node* bucket = &buckets[(table->numBuckets - 1) & hash];
        if (bucket != nullptr && bucket->next != nullptr) {
            Node* cur = bucket;
            do {
                if (cur->key == key->value) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur != nullptr && cur != table->end);
        }
    }

    bool result = (found != nullptr);
    if (result) {
        BSTSmartPointer_op_assign_7(out, &found->value);
    }
    return result;
}
}   // namespace f4m_1412deba0

// @f4 0x1412dec30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1133
namespace f4m_1412dec40 {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_8(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_3(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_8(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1412dec40

// @f4 0x1412decd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1133
namespace f4m_1412dece0 {

struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_9(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_9(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_9(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1412dece0

// @f4 0x1412ded70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:236
namespace f4m_1412ded80 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_FragmentSystem_BeginEndFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412ded80

// @f4 0x1412dedd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:236
namespace f4m_1412dede0 {
// BSTScatterTableEntry<uint, BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412dede0

// @f4 0x1412dee30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:236
namespace f4m_1412dee40 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_FragmentSystem_FragmentBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412dee40

// @f4 0x1412dee90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:236
namespace f4m_1412deea0 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_FragmentSystem_PackageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412deea0

// @f4 0x1412deef0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:236
namespace f4m_1412def00 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_FragmentSystem_PerkFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412def00

// @f4 0x1412def50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:236
namespace f4m_1412def60 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_FragmentSystem_QuestFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412def60

// @f4 0x1412defb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:236
namespace f4m_1412defc0 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_FragmentSystem_QuestStageFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412defc0

// @f4 0x1412df010
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:236
namespace f4m_1412df020 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_FragmentSystem_SceneFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412df020

// @f4 0x1412df070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:236
namespace f4m_1412df080 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_FragmentSystem_TerminalFragmentsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412df080

// @f4 0x1412df4c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:148
namespace f4m_1412df4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_1412df4d0

// @f4 0x1412df4d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:148
namespace f4m_1412df4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1412df4e0

// @f4 0x1412df4e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:148
namespace f4m_1412df4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1412df4f0

// @f4 0x1412df780
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:916
namespace f4m_1412df790 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_10(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_10(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412df790

// @f4 0x1412df890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:916
namespace f4m_1412df8a0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_11(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_4();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_4() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_11(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412df8a0

// @f4 0x1412df9a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:916
namespace f4m_1412df9b0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_12(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_5();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_5() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_12(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412df9b0

// @f4 0x1412dfab0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:916
namespace f4m_1412dfac0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_13(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412dfac0

// @f4 0x1412dfbc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaul   bstscattertable.h:916
namespace f4m_1412dfbd0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_14(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_6() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_14(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412dfbd0

// @f4 0x1412dfcd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:916
namespace f4m_1412dfce0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_15(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_7();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_7() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412dfce0

// @f4 0x1412dfde0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:916
namespace f4m_1412dfdf0 {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct UInt32ScatterEntry24 {
    uint32_t key;
    uint64_t value;
    UInt32ScatterEntry24* next;
};

struct UInt32Entry24ScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_16(
    UInt32Entry24ScatterTable* table,
    UInt32ScatterEntry24* entries,
    uint32_t hash,
    UInt32ScatterEntry24* sourceEntry);

// UInt32Entry24ScatterTable::Grow  // src: reasoned
struct UInt32Entry24ScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const UInt32ScatterEntry24* sentinel;
    uint64_t allocatorTag;
    UInt32ScatterEntry24* entries;

    void Grow();
};

void UInt32Entry24ScatterTable::Grow() {
    uint32_t oldCapacity = capacity;
    UInt32ScatterEntry24* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    UInt32ScatterEntry24* newEntries = static_cast<UInt32ScatterEntry24*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(UInt32ScatterEntry24),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        UInt32ScatterEntry24* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        UInt32ScatterEntry24* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_16(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412dfdf0

// @f4 0x1412dfef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:916
namespace f4m_1412dff00 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_17(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_17(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412dff00

// @f4 0x1412e0000
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:916
namespace f4m_1412e0010 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1412e0010
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_1412e0010* next;
};

struct Table_FUN_1412e0010
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1412e0010* entries;
};

void BSTScatterTableKernel_SetAt_18(Table_FUN_1412e0010* table, Entry_FUN_1412e0010* entries, unsigned int hash, Entry_FUN_1412e0010* source);

void BSTScatterTableBase_Rehash_9(Table_FUN_1412e0010* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1412e0010* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1412e0010* entries = (Entry_FUN_1412e0010*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1412e0010), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1412e0010* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_18(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1412e0010

// @f4 0x1412e0110
// BSTSmartPointerIntrusiveRefCount<GameScript::FragmentSystem::BeginEndFragments>::Release   bstsmartpointer.h:428
namespace f4m_1412e0120 {
class MemoryManager;

struct ReferencedResourceStorage1412e0120 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FragmentSystem_BeginEndFragments_dtor(ReferencedResourceStorage1412e0120* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1412e0120(ReferencedResourceStorage1412e0120* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FragmentSystem_BeginEndFragments_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1412e0120

// @f4 0x1412e01c0
// BSTSmartPointerIntrusiveRefCount<GameScript::FragmentSystem::PackageFragments>::Release   bstsmartpointer.h:428
namespace f4m_1412e01d0 {
class MemoryManager;

struct ReferencedResourceStorag1412e01d0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FragmentSystem_PackageFragments_dtor(ReferencedResourceStorag1412e01d0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1412e01d0(ReferencedResourceStorag1412e01d0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FragmentSystem_PackageFragments_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1412e01d0

// @f4 0x1412e0210
// BSTSmartPointerIntrusiveRefCount<GameScript::FragmentSystem::PerkFragments>::Release   bstsmartpointer.h:428
namespace f4m_1412e0220 {
struct VMValue;
struct MemoryManager;

struct ValueStorage
{
    long references;
    uint32_t capacity;
    uint64_t type;
    VMValue* values;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTScatterTableKernel_NoOpFunctor_3(VMValue* value);
void BSTScatterTableBase_KillTable_2(VMValue** values, void (*destroy)(VMValue* value), bool releaseStorage);

inline void ReleaseStorage(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}

void BSTSmartPointerIntrusiveRefCount_Release(ValueStorage* storage)
{
    if (storage && !_InterlockedDecrement(&storage->references))
    {
        BSTScatterTableBase_KillTable_2(&storage->values, BSTScatterTableKernel_NoOpFunctor_3, true);
        ReleaseStorage(storage);
    }
}
}   // namespace f4m_1412e0220

// @f4 0x1412e0270
// BSTSmartPointerIntrusiveRefCount<GameScript::FragmentSystem::QuestFragments>::Release   bstsmartpointer.h:428
namespace f4m_1412e0280 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_4(void* item);

// A BSIntrusiveRefCounted container.
struct Shared1412e0280 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_2(Shared1412e0280* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable(shared->contents, BSTScatterTableKernel_NoOpFunctor_4, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_1412e0280

// @f4 0x1412e02d0
// BSTSmartPointerIntrusiveRefCount<GameScript::FragmentSystem::QuestStageFragments>::Release   bstsmartpointer.h:428
namespace f4m_1412e02e0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_2(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_3(void* item);

// A BSIntrusiveRefCounted container.
struct Shared1412e02e0 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_3(Shared1412e02e0* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_2(shared->contents, BSTScatterTableKernel_NoOpFunctor_3, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_1412e02e0

// @f4 0x1412e0330
// BSTSmartPointerIntrusiveRefCount<GameScript::FragmentSystem::SceneFragments>::Release   bstsmartpointer.h:428
namespace f4m_1412e0340 {
class MemoryManager;

struct ReferencedResourceStorag1412e0340 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FragmentSystem_SceneFragments_dtor(ReferencedResourceStorag1412e0340* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1412e0340(ReferencedResourceStorag1412e0340* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FragmentSystem_SceneFragments_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1412e0340

// @f4 0x1412e0380
// BSTSmartPointerIntrusiveRefCount<GameScript::FragmentSystem::TerminalFragments>::Release   bstsmartpointer.h:428
namespace f4m_1412e0390 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_2(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_3(void* item);

// A BSIntrusiveRefCounted container.
struct Shared1412e0390 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_4(Shared1412e0390* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        BSTScatterTableBase_KillTable_2(shared->contents, BSTScatterTableKernel_NoOpFunctor_3, true);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_1412e0390

// @f4 0x1412e03e0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScr   bsthashmap.h:238
namespace f4m_1412e03f0 {
struct UnkMap_1412e03f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e03f0
{
    uint64_t unk00;
    UnkMap_1412e03f0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1412e03f0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_1412e03f0* a_this, const uint32_t* a_key)
{
    UnkMap_1412e03f0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e03f0

// @f4 0x1412e0430
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartP   bsthashmap.h:238
namespace f4m_1412e0440 {
struct UnkMap_1412e0440
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e0440
{
    uint64_t unk00;
    UnkMap_1412e0440 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_1412e0440* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_1412e0440* a_this, const uint32_t* a_key)
{
    UnkMap_1412e0440* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e0440

// @f4 0x1412e0480
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScri   bsthashmap.h:238
namespace f4m_1412e0490 {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_3(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool BSTHashMapBase_Remove_3(Holder* holder, uint32_t* id)
{
    Object* obj = &holder->inner;
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(obj, data, value, id, &result);
}
}   // namespace f4m_1412e0490

// @f4 0x1412e04d0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScript:   bsthashmap.h:238
namespace f4m_1412e04e0 {
struct UnkMap_1412e04e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e04e0
{
    uint64_t unk00;
    UnkMap_1412e04e0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_1412e04e0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_4(UnkOwner_1412e04e0* a_this, const uint32_t* a_key)
{
    UnkMap_1412e04e0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e04e0

// @f4 0x1412e0520
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScript   bsthashmap.h:238
namespace f4m_1412e0530 {
struct UnkMap_1412e0530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e0530
{
    uint64_t unk00;
    UnkMap_1412e0530 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_5(UnkMap_1412e0530* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_5(UnkOwner_1412e0530* a_this, const uint32_t* a_key)
{
    UnkMap_1412e0530* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_5(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e0530

// @f4 0x1412e0570
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScript   bsthashmap.h:238
namespace f4m_1412e0580 {
struct UnkMap_1412e0580
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e0580
{
    uint64_t unk00;
    UnkMap_1412e0580 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_6(UnkMap_1412e0580* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_6(UnkOwner_1412e0580* a_this, const uint32_t* a_key)
{
    UnkMap_1412e0580* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_6(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e0580

// @f4 0x1412e05c0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScr   bsthashmap.h:238
namespace f4m_1412e05d0 {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_7(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool BSTHashMapBase_Remove_7(Holder* holder, uint32_t* id)
{
    Object* obj = &holder->inner;
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_7(obj, data, value, id, &result);
}
}   // namespace f4m_1412e05d0

// @f4 0x1412e0610
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:691
namespace f4m_1412e0620 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e0620

// @f4 0x1412e0630
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:691
namespace f4m_1412e0640 {
void* BSTScatterTableKernel_ConditionalRemoveAt_2(void* object, void* first, void* second, void* third, void** outExtra);

// src: reasoned name (overload that discards the extra out-value)
void* BSTScatterTableKernel_Remove_2(void* object, void* first, void* second, void* third)
{
    void* extra;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(object, first, second, third, &extra);
}
}   // namespace f4m_1412e0640

// @f4 0x1412e0650
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:691
namespace f4m_1412e0660 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e0660

// @f4 0x1412e0670
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:691
namespace f4m_1412e0680 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e0680

// @f4 0x1412e0690
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:691
namespace f4m_1412e06a0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_5(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e06a0

// @f4 0x1412e06b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:691
namespace f4m_1412e06c0 {
void* BSTScatterTableKernel_ConditionalRemoveAt_6(void* owner, void* key, void* data, void* context, void** outEntry);

// src: reasoned name (the lookup with the out entry discarded)
void* FindEntryIgnoringResult(void* owner, void* key, void* data, void* context)
{
    void* entry;
    return BSTScatterTableKernel_ConditionalRemoveAt_6(owner, key, data, context, &entry);
}
}   // namespace f4m_1412e06c0

// @f4 0x1412e06d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:691
namespace f4m_1412e06e0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_7(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_6(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_7(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e06e0

// @f4 0x1412e06f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1159
namespace f4m_1412e0700 {
struct UnkMap_1412e0700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1412e0700* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_1412e0700* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e0700

// @f4 0x1412e0740
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:1159
namespace f4m_1412e0750 {
struct UnkMap_1412e0750
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_1412e0750* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_2(UnkMap_1412e0750* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e0750

// @f4 0x1412e0790
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:1159
namespace f4m_1412e07a0 {
// The hash of a key: the low word is the value used for the lookup.
// src: reasoned name
struct Hash
{
    unsigned int value;    // 0x00
    unsigned int m_pad04;  // 0x04
};

// The iterator the removal fills in.  src: reasoned name
struct Iter
{
    unsigned int m_index;   // 0x00
};

// The map holder.  src: reasoned name
struct Self
{
    char pad000[0x20];
    void* m_p20;   // 0x20
};

// Computes the hash of the key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(Hash* aOut, unsigned int aKey, unsigned int aSeed);

// Removes the entry for the key, reporting the position through aIter.
// src: reasoned name
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_3(void* aMap, void* aEntry, unsigned int aHash, const unsigned int* aKey, Iter* aIter);

// Removes the entry for the key.
// src: reasoned name
bool BSTScatterTableBase_RemoveImpl_3(Self* self, const unsigned int* a2)
{
    Hash h;
    BSCRC32_GenerateCRC(&h, *a2, 0);
    Iter it;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, self->m_p20, h.value, a2, &it);
}
}   // namespace f4m_1412e07a0

// @f4 0x1412e07e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaul   bstscattertable.h:1159
namespace f4m_1412e07f0 {
struct UnkMap_1412e07f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_1412e07f0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_4(UnkMap_1412e07f0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e07f0

// @f4 0x1412e0830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1159
namespace f4m_1412e0840 {
struct UnkMap_1412e0840
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_5(UnkMap_1412e0840* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_5(UnkMap_1412e0840* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_5(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e0840

// @f4 0x1412e0880
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1159
namespace f4m_1412e0890 {
struct UnkMap_1412e0890
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_6(UnkMap_1412e0890* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_6(UnkMap_1412e0890* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_6(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e0890

// @f4 0x1412e08d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1159
namespace f4m_1412e08e0 {
struct Entry;
struct FormTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t sizePolicy;
    Entry* chainEnd;
    void* allocator;
    Entry* buckets;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t formId, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_7(FormTable* table, Entry* buckets, uint32_t hash,
    const uint32_t* formId, bool* relocated);

bool BSTScatterTableBase_RemoveImpl_7(FormTable* table, const uint32_t* formId)
{
    uint32_t hash;
    bool relocated;
    BSCRC32_GenerateCRC(&hash, *formId, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_7(table, table->buckets, hash, formId, &relocated);
}
}   // namespace f4m_1412e08e0

// @f4 0x1412e09b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:370
namespace f4m_1412e09c0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e09c0

// @f4 0x1412e0b00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsign   bstscattertable.h:370
namespace f4m_1412e0b10 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e0b10

// @f4 0x1412e0c50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:370
namespace f4m_1412e0c60 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e0c60

// @f4 0x1412e0da0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableD   bstscattertable.h:370
namespace f4m_1412e0db0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_13(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e0db0

// @f4 0x1412e0ef0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:370
namespace f4m_1412e0f00 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_14(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e0f00

// @f4 0x1412e1040
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:370
namespace f4m_1412e1050 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e1050

// @f4 0x1412e1190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTab   bstscattertable.h:370
namespace f4m_1412e11a0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_16(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_7(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e11a0

// @f4 0x1412e12e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:370
namespace f4m_1412e12f0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_8(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_17(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_8(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e12f0

// @f4 0x1412e1430
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:370
namespace f4m_1412e1440 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_9(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_18(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_9(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412e1440

// @f4 0x1412e1580
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1077
namespace f4m_1412e1590 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1412e1590* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1412e1590* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_10(HashMap_1412e1590* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1412e1590

// @f4 0x1412e1610
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:1077
namespace f4m_1412e1620 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_1412e1620* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_1412e1620* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_11(HashMap_1412e1620* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_1412e1620

// @f4 0x1412e16a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::Fragment,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHash   bstscattertable.h:1077
namespace f4m_1412e16b0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e16b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_1412e16b0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_1412e16b0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_12(HashMap_1412e16b0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_1412e16b0

// @f4 0x1412e1730
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PackageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDef   bstscattertable.h:1077
namespace f4m_1412e1740 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1740
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1412e1740* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_1412e1740* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_13(HashMap_1412e1740* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_1412e1740

// @f4 0x1412e17c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::PerkFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaul   bstscattertable.h:1077
namespace f4m_1412e17d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e17d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_1412e17d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_6(HashMap_1412e17d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_14(HashMap_1412e17d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_6(map);
    }
}
}   // namespace f4m_1412e17d0

// @f4 0x1412e1850
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1077
namespace f4m_1412e1860 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_7(HashMap_1412e1860* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_7(HashMap_1412e1860* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_15(HashMap_1412e1860* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_7(map);
    }
}
}   // namespace f4m_1412e1860

// @f4 0x1412e18e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTable   bstscattertable.h:1077
namespace f4m_1412e18f0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e18f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_8(HashMap_1412e18f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_8(HashMap_1412e18f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_16(HashMap_1412e18f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_8(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_8(map);
    }
}
}   // namespace f4m_1412e18f0

// @f4 0x1412e1970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:1077
namespace f4m_1412e1980 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1412e1980* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_1412e1980* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_17(HashMap_1412e1980* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_1412e1980

// @f4 0x1412e1a00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDe   bstscattertable.h:1077
namespace f4m_1412e1a10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1a10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_9(HashMap_1412e1a10* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_9(HashMap_1412e1a10* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_18(HashMap_1412e1a10* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_9(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_9(map);
    }
}
}   // namespace f4m_1412e1a10

// @f4 0x142ad25c0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad25d0 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad25d0

// @f4 0x142ad25f0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad2600 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad2600

// @f4 0x142ad2620
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad2630 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad2630

// @f4 0x142ad2650
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad2660 {
extern BSFixedString sStateVarNameC_f;
extern char BSScript_Constants_destroy_sStateVarNameC;
void BSFixedString_ctor(BSFixedString *string, const char *text);
void atexit_f(void *callback);

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(&BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad2660

// @f4 0x142ad2680
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad2690 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad2690

// @f4 0x142bf6ed0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf6ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf6ee0

// @f4 0x142bf6ee0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf6ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf6ef0

// @f4 0x142bf6ef0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf6f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf6f00

// @f4 0x142bf6f00
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf6f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC_2() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf6f10

// @f4 0x142bf6f10
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf6f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf6f20
