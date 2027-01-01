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
