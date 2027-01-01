#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>
#include "NiObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141607a40
// BSAnimationGraphManager::BSAnimationGraphManager   bsanimationgraphmanager.cpp:60
namespace f4m_141607a50 {
struct Pair
{
    union
    {
        struct
        {
            volatile uint32_t a;
            volatile uint32_t b;
        };
        volatile uint64_t both;
    };
};

struct Object
{
    void* m0;
    volatile int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    unsigned char m20;
    uint8_t pad21[0x7];
    unsigned char m28;
    uint8_t pad29[0xf];
    unsigned char m38;
    uint8_t pad39[0x7];
    unsigned int m40;
    uint8_t pad44[0xc];
    unsigned char m50;
    uint8_t pad51[0x7];
    unsigned char m58;
    uint8_t pad59[0xf];
    unsigned char m68;
    uint8_t pad69[0x7];
    unsigned char m70;
    uint8_t pad71[0xf];
    unsigned char m80;
    uint8_t pad81[0x7];
    unsigned char m88;
    uint8_t pad89[0x3f];
    Pair mc8;
    Pair md0;
    void* md8;
};

extern unsigned char DAT_142dbe950[];
void BSAnimationGraphVariableCache_ctor(void*, void*, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSAnimationGraphManager_ctor(Object* apArg1)
{
    int zero = 0;
    apArg1->m8 = zero;
    apArg1->m0 = (void*)DAT_142dbe950;
    BSTArrayHeapAllocator_ctor((uint8_t*)apArg1 + 0x10);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x20);
    BSTArrayHeapAllocator_ctor((uint8_t*)apArg1 + 0x28);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x38);
    apArg1->m40 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x50);
    BSTArrayHeapAllocator_ctor((uint8_t*)apArg1 + 0x58);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x68);
    BSTArrayHeapAllocator_ctor((uint8_t*)apArg1 + 0x70);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x80);
    BSAnimationGraphVariableCache_ctor((uint8_t*)apArg1 + 0x88, (uint8_t*)apArg1 + 0xc8, zero);
    apArg1->mc8.a = zero;
    apArg1->mc8.b = zero;
    (void)apArg1->mc8.both;
    apArg1->md0.a = zero;
    apArg1->md0.b = zero;
    (void)apArg1->md0.both;
    apArg1->md8 = 0;
    return apArg1;
}
}   // namespace f4m_141607a50

// @f4 0x141607b20
// BSAnimationGraphManager::BSAnimationGraphManager   bsanimationgraphmanager.cpp:67
namespace f4m_141607b30 {
extern unsigned char DAT_142dbe950[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTEventSource_RegisterSink(void*, void*);
void BSAnimationGraphVariableCache_ctor(void*, void*, int);
void BSAnimationGraphVariableCache_SetAnimationGraph(void*, void*);
void BSTObjectArena_CopyTo(void*, void*);

struct BSAnimationGraphManager {
    void* vtbl;
    uint32_t refCount;
    uint32_t pad0c;
    uint8_t spBoundChannelA[0x18];
    uint8_t spBumpedChannelA[0x18];
    uint32_t spGraphAFlag;
    void* spGraphAData;
    uint32_t spGraphASize;
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];
    uint8_t EventQueueA[0x18];
    uint8_t VariableCache[0x40];
    union {
        BSSpinLock slUpdateLock;
        volatile uint64_t slUpdateLockBits;
    };
    union {
        BSSpinLock slDependentManagerLock;
        volatile uint64_t slDependentManagerLockBits;
    };
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

BSAnimationGraphManager* BSAnimationGraphManager_ctor_2(BSAnimationGraphManager* p, void* aspAnimGraphA, int aiVariableCacheSize)
{
    p->refCount = 0;
    (&p->vtbl)[0] = (void*)DAT_142dbe950;
    BSTArrayHeapAllocator_ctor((uint8_t*)p + 0x10);
    BSTArrayBase_ctor((uint8_t*)p + 0x20);
    BSTArrayHeapAllocator_ctor((uint8_t*)p + 0x28);
    BSTArrayBase_ctor((uint8_t*)p + 0x38);
    p->spGraphAFlag = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)p + 0x50);
    BSTArrayHeapAllocator_ctor((uint8_t*)p + 0x58);
    BSTArrayBase_ctor((uint8_t*)p + 0x68);
    BSTArrayHeapAllocator_ctor((uint8_t*)p + 0x70);
    BSTArrayBase_ctor((uint8_t*)p + 0x80);
    BSAnimationGraphVariableCache_ctor((uint8_t*)p + 0x88, &p->slUpdateLock, aiVariableCacheSize);
    p->slUpdateLock.owningThread = 0;
    p->slUpdateLock.lockCount = 0;
    p->slUpdateLockBits;
    p->slDependentManagerLock.owningThread = 0;
    p->slDependentManagerLock.lockCount = 0;
    p->slDependentManagerLockBits;
    *(uint64_t*)((uint8_t*)p + 0xd8) = 0;
    BSTObjectArena_CopyTo(aspAnimGraphA, (uint8_t*)p + 0x40);
    void** slot = (void**)((uint8_t*)p + 0x48);
    void* arr = (void*)slot;
    if ((p->spGraphAFlag & 0x80000000) == 0)
        arr = *slot;
    uint32_t idx = p->uiActiveGraph;
    void* graph = *(void**)((uint8_t*)arr + (uint64_t)idx * 8);
    BSTEventSource_RegisterSink((uint8_t*)graph + 0x68, p);
    void* elem = (void*)slot;
    if ((p->spGraphAFlag & 0x80000000) == 0)
        elem = *slot;
    BSAnimationGraphVariableCache_SetAnimationGraph((uint8_t*)p + 0x88, (uint8_t*)elem + (uint64_t)p->uiActiveGraph * 8);
    return p;
}
}   // namespace f4m_141607b30

// @f4 0x141607e30
// BSAnimationGraphManager::Activate   bsanimationgraphmanager.cpp:94
namespace f4m_141607e40 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_1607e40 {
    uint8_t unk00[0x40];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t size;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;
    uint8_t unkD0[8];
    uint32_t idx;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" uint8_t __fastcall BShkbAnimationGraph_ActivateImpl(void* item);

uint8_t __fastcall target_141607e40(Obj_1607e40* self) {
    LockGuard guard(&self->lock);
    uint8_t ok = 1;
    if (self->size != 0) {
        if (self->at(self->idx) && BShkbAnimationGraph_ActivateImpl(self->at(self->idx))) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}
}   // namespace f4m_141607e40

// @f4 0x141607ed0
// BSAnimationGraphManager::Deactivate   bsanimationgraphmanager.cpp:107
namespace f4m_141607ee0 {
// src: PC_PDB_2019 0x141607ee0 BSAnimationGraphManager::Deactivate (layout from disasm)
struct BShkbAnimationGraph;
bool BShkbAnimationGraph_DeactivateImpl(BShkbAnimationGraph* g, void* arg);
struct BSAnimationGraphManager {
  char pad0[0x40]; uint32_t smallCap; char pad1[4]; BShkbAnimationGraph** heapData; // 0x40 cap/flags, 0x48 data ptr (inline when flag set)
  uint32_t graphCount; char pad2[0xc8 - 0x54]; BSSpinLock lock; char pad4[0x8]; uint32_t activeIdx;
  bool Deactivate();
};
static inline BShkbAnimationGraph** SmallData(uint32_t cap, BShkbAnimationGraph** const* p) {
  if ((cap >> 31) != 0) return (BShkbAnimationGraph**)p;
  return *p;
}
bool BSAnimationGraphManager::Deactivate()
{
  BSSpinLock* l = &lock;
  l->Lock(0);
  bool result = true;
  if (graphCount != 0) {
    if (SmallData(smallCap, &heapData)[activeIdx] != 0) result = BShkbAnimationGraph_DeactivateImpl(SmallData(smallCap, &heapData)[activeIdx], 0);
  }
  if (l) l->Unlock();
  return result;
}
}   // namespace f4m_141607ee0

// @f4 0x1416080c0
// BSAnimationGraphManager::Update   bsanimationgraphmanager.cpp:658
namespace f4m_1416080d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Unk10_16080d0 {
    virtual void v0();
    virtual void v8();
};

struct Arg_16080d0 {
    uint8_t unk00[0x10];
    Unk10_16080d0* unk10;
};

struct Obj_16080d0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t size;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;
    uint8_t unkD0[8];
    uint32_t idx;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" void __fastcall BSAnimationGraphManager_UpdateChannels(Obj_16080d0* self);
extern "C" void __fastcall BShkbAnimationGraph_ReceiveChannelsImpl(void* item, void* unk10);
extern "C" void __fastcall BShkbAnimationGraph_UpdateImpl(void* item, Arg_16080d0* arg);
extern "C" void __fastcall BSAnimationGraphManager_Generate(Obj_16080d0* self);

void __fastcall target_1416080d0(Obj_16080d0* self, Arg_16080d0* arg) {
    {
        LockGuard guard(&self->lock);
        BSAnimationGraphManager_UpdateChannels(self);
        BShkbAnimationGraph_ReceiveChannelsImpl(self->at(self->idx), self->unk10);
    }
    if (arg->unk10) {
        arg->unk10->v8();
    }
    {
        LockGuard guard(&self->lock);
        if (self->idx < self->size && self->at(self->idx)) {
            BShkbAnimationGraph_UpdateImpl(self->at(self->idx), arg);
        }
    }
    BSAnimationGraphManager_Generate(self);
}
}   // namespace f4m_1416080d0

// @f4 0x141608540
// BSAnimationGraphManager::RegisterChannels   bsanimationgraphmanager.cpp:257
namespace f4m_141608550 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

struct SpinLockScope
{
    BSSpinLock* lock;

    void Unlock()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

struct Listener
{
    virtual ~Listener();
    virtual void Unk01();
    virtual void Unk02();
};

struct ListenerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Listener** begin() { return size == 0 ? 0 : static_cast<Listener**>(data); }
    Listener** end() { return size == 0 ? 0 : static_cast<Listener**>(data) + size; }
};

struct Notifier
{
    uint8_t unk00[0x10];
    ListenerArray listeners;
    uint8_t unk28[0xa0];
    BSSpinLock lock;

    bool BSAnimationGraphManager_RegisterChannelsHelper(void* item, bool force);
    bool BSAnimationGraphManager_RegisterChannels(void* item);
};

bool Notifier::BSAnimationGraphManager_RegisterChannels(void* item)
{
    BSSpinLock* spinLock = &lock;
    SpinLockScope scope = { spinLock };
    BSSpinLock_Lock(spinLock, 0);
    bool result = BSAnimationGraphManager_RegisterChannelsHelper(item, false);
    for (Listener* listener : listeners)
        listener->Unk02();
    scope.Unlock();
    return result;
}
}   // namespace f4m_141608550

// @f4 0x141608600
// BSAnimationGraphManager::IsChannelRegistered   bsanimationgraphmanager.cpp:275
namespace f4m_141608610 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141608610
{
    explicit BSAutoLock_141608610(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141608610() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Map_141608610
{
    int Find_f(void* key, uint32_t a, void (*fn)()) throw();
};

void ChannelFindFunctor_f() throw();

struct Container_141608610
{
    bool BSAnimationGraphManager_IsChannelRegistered(void* key);

    char pad00[0x10];
    Map_141608610 map;          // 0x10
    char pad11[0xc8 - 0x11];
    BSSpinLock lock;            // 0xc8
};

bool Container_141608610::BSAnimationGraphManager_IsChannelRegistered(void* key)
{
    BSAutoLock_141608610 guard(&lock);
    return map.Find_f(key, 0, ChannelFindFunctor_f) != -1;
}
}   // namespace f4m_141608610

// @f4 0x141608a70
// BSAnimationGraphManager::AddDependentManager   bsanimationgraphmanager.cpp:347
namespace f4m_141608a80 {
struct Record_141608a80
{
    unsigned __int64 field00, field08;
    unsigned __int64 member;
};
extern bool BSAnimationGraphManager_AddDependentManagerHelper(Record_141608a80* context, void* const* object, bool enabled, void* member);

bool BSAnimationGraphManager_AddDependentManager(Record_141608a80* context, void* const* object, bool enabled)
{
    return BSAnimationGraphManager_AddDependentManagerHelper(context, object, enabled, &context->member);
}
}   // namespace f4m_141608a80

// @f4 0x141608c70
// BSAnimationGraphManager::IsAlreadyDependentManager   bsanimationgraphmanager.cpp:516
namespace f4m_141608c80 {
// src: REASONED searches for the key after clearing the tag bit on each stored value.
bool ContainsUntaggedKeyAt58(const uintptr_t* fields, const uintptr_t* key) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < static_cast<uint32_t>(fields[13]) && result == UINT32_MAX; ++i) {
        const uintptr_t* data = reinterpret_cast<const uintptr_t*>(fields[11]);
        if (*key == (data[static_cast<size_t>(i)] & ~uintptr_t(1))) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_141608c80

// @f4 0x141608cd0
// BSAnimationGraphManager::RemoveDependentManager   bsanimationgraphmanager.cpp:366
namespace f4m_141608ce0 {
struct Record_141608ce0
{
    unsigned __int64 field00, field08;
    unsigned __int64 member;
};
extern bool BSAnimationGraphManager_RemoveDependentManagerHelper(Record_141608ce0* context, void* const* object, void* member);

bool BSAnimationGraphManager_RemoveDependentManager(Record_141608ce0* context, void* const* object)
{
    return BSAnimationGraphManager_RemoveDependentManagerHelper(context, object, &context->member);
}
}   // namespace f4m_141608ce0

// @f4 0x141609260
// BSAnimationGraphManager::ProcessEvent   bsanimationgraphmanager.cpp:469
namespace f4m_141609270 {
struct BSAnimationGraphManager;

void BSAnimationGraphManager_SendEventToSubManagers(BSAnimationGraphManager* self, void* data);

int BSAnimationGraphManager_ProcessEvent(BSAnimationGraphManager* self, char* data)
{
    BSAnimationGraphManager_SendEventToSubManagers(self, data + 8);
    return false;
}
}   // namespace f4m_141609270

// @f4 0x141609280
// BSAnimationGraphManager::SendEventToSubManagers   bsanimationgraphmanager.cpp:477
namespace f4m_141609290 {
struct vc0 {
    virtual ~vc0() throw();
};

void BSSpinLock_Lock(__int64, int) throw();
unsigned int BSAnimationGraphManager_ProcessGraphEvent(__int64, __int64) throw();
void BSTEventSource_Notify(__int64, __int64) throw();

extern __declspec(thread) int etMemContextS; struct Smc_DAT_146a8c9c0 { int saved; Smc_DAT_146a8c9c0(int c) throw() : saved(etMemContextS) { etMemContextS = c; } ~Smc_DAT_146a8c9c0() throw() { etMemContextS = saved; } }; inline void* operator new(unsigned __int64, void* p) throw() { return p; } struct Rf104Sp { void* p; Rf104Sp(void* q) throw() : p(q) { if (q) _InterlockedIncrement((long*)((char*)q + 8)); } ~Rf104Sp() throw() { void* q = p; if (q) { if (_InterlockedDecrement((long*)((char*)q + 8)) == 0) delete (vc0*)(q); } } }; struct Rf104El { unsigned __int64 s; Rf104El(const Rf104El& r) throw() { new (&s) Rf104Sp((void*)(r.s & ~(unsigned __int64)1)); s = r.s; } ~Rf104El() throw() { s &= ~(unsigned __int64)1; reinterpret_cast<Rf104Sp*>(&s)->~Rf104Sp(); } }; struct Rf104It { Rf104El* p; Rf104It(Rf104El* q) throw() : p(q) {} Rf104El& operator*() const throw() { return *p; } Rf104It& operator++() throw() { Rf104El** pp = &p; ++*pp; return *this; } bool operator!=(const Rf104It& o) const throw() { return p != o.p; } }; struct Rf104Arr { Rf104El* data; unsigned cap; unsigned pad; unsigned size; Rf104It begin() throw() { Rf104El* p = 0; if (size) p = data; return Rf104It(p); } Rf104It end() throw() { return Rf104It(size == 0 ? 0 : data + size); } }; struct U_v1061_141609290 { __int64 v; U_v1061_141609290() {} }; bool BSAnimationGraphManager_SendEventToSubManagers(__int64 a0, __int64 a1)
{ bool r_ret1;
    struct { __int64 rz_v; } v1009;

    __int64 v1011;
    __int64 v1012;
    unsigned __int64 v1013;
    __int64 v_l72;
    ;
    __int64 v1028;
    bool v1029;





    unsigned int v1034;
    unsigned int v1035;

    __int64 v1037;



    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int v1049;
    __int64 v1060;
    __int64 v1062;
    __int64 v1063;

    U_v1061_141609290 v1061;
    struct { __int64 rz_v; } v1065;
    unsigned int v1066;
    ;
    __int64 v1068;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned int v1100;
    unsigned int v1101;





    unsigned int v1126;
    unsigned int v1127;
    unsigned int v1128;
    unsigned int v1131;
    



    int t18;
    __int64 t24;
    int v_w_rax;
    __int64 t28;
    int t30;


    __int64 t41;
    __int64 t45;
    int t47;
    v1009.rz_v = (__int64)((__int64)(a0) + (__int64)208);

    v1013 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a0));
    v1012 = (__int64)(v1009.rz_v);
    v_l72 = (__int64)(v1009.rz_v);
    BSSpinLock_Lock((__int64)(v1012), (int)((int)(v1013)));
    
    v1028 = (unsigned int)((unsigned int)0);
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
        v1034 = (unsigned int)((int)2496);
        v1035 = (unsigned int)((unsigned int)0);
        v1029 = false; for (Rf104El rf_e104 : *(Rf104Arr*)((char*)(v1011) + 88)) {
    
            v1037 = (__int64)(rf_e104.s);
    
    
    
    
    
    
    
            v1040 = (__int64)(rf_e104.s);
            v1041 = (__int64)(v1040);
    
            v1042 = (__int64)(v1041 & (__int64)(-2));
            if (v1042 != (__int64)0) {
                v1043 = (__int64)(((__int64)((__int64)(a1))));
                v1044 = (__int64)(v1042);
                v1049 = (int)BSAnimationGraphManager_ProcessGraphEvent((__int64)(v1044), (__int64)(v1043));
                if (v1049 != (unsigned int)0) {
                    v1060 = (__int64)(rf_e104.s);
                    v1062 = (unsigned int)(v1034);
                    v1063 = (__int64)(v1060 & (__int64)(-2));
                    Smc_DAT_146a8c9c0 smc_v1064(115);
                    v1065.rz_v = (__int64)(v1063 + (__int64)200);
                    v1066 = (unsigned int)((unsigned int)0);
                    
                    v1068 = (__int64)(v1065.rz_v);
                    
                    v1029 = true;
                    BSSpinLock_Lock((__int64)(v1068), (int)((int)(v1066)));
                    v1082 = (unsigned int)(*(int*)((char*)(v1063) + 216));
                    if ((unsigned int)(v1082) < (unsigned int)*(int*)((char*)(v1063) + 80)) {
                        t18 = (int)((int)*(int*)((char*)(v1063) + 64) & (int)((-2147483647 - 1)));
                        v1083 = (t18 != (int)0) ? (__int64)(v1063 + (__int64)72) : (__int64)(*(__int64*)((char*)(v1063) + 72));
                        
                        
                        
                        v1084 = (__int64)(*(__int64*)((char*)(v1083) + (v1082)*8));
                        struct { } v_lh0; v1085 = (__int64)((__int64)&v_lh0);
                        v1086 = (__int64)(v1084 + (__int64)16);
                        BSTEventSource_Notify((__int64)(v1086), (__int64)(v1085));
                    }
                    if (v1065.rz_v != (__int64)0) {
                        v1100 = (unsigned int)(*(int*)((char*)(v1065.rz_v) + 4));
                        v1101 = (unsigned int)(v1100 + (unsigned int)(-1));
                        if (v1101 == (unsigned int)0) {
                            *(int*)((char*)(v1065.rz_v)) = (int)(v1035);
                            _mm_mfence();
                            t24 = (__int64)((__int64)&*(int*)((char*)(v1065.rz_v) + 4));
                            v_w_rax = (int)_InterlockedCompareExchange((long*)(t24), (long)((int)(v1035)), (long)((int)(v1100)));
                            goto L1416093f0;
                        }
                        t28 = (__int64)((__int64)&*(int*)((char*)(v1065.rz_v) + 4));
                        t30 = (int)_InterlockedDecrement((long*)(t28));
                    }
                    L1416093f0:;
                    
                    std::atomic_signal_fence(std::memory_order_seq_cst); v1034 = (unsigned int)((int)2496);
                }
                v1040 = (__int64)(rf_e104.s);
            }
    
    
    
    
    
    
    
    
    
    
    

    
    
        }
        v1009.rz_v = (__int64)(v_l72);
        v1028 = (unsigned int)((unsigned int)0);
    
    if (v1009.rz_v != (__int64)0) {
        v1126 = (unsigned int)(*(int*)((char*)(v1009.rz_v) + 4));
        v1127 = (unsigned int)(v1126 + (unsigned int)(-1));
        if (v1127 == (unsigned int)0) {
            *(int*)((char*)(v1009.rz_v)) = (int)((unsigned int)(v1028));
            _mm_mfence();
            t41 = (__int64)((__int64)&*(int*)((char*)(v1009.rz_v) + 4));
            v_w_rax = (int)_InterlockedCompareExchange((long*)(t41), (long)((int)(v1028)), (long)((int)(v1126)));
            v1128 = (unsigned int)(v1029);
            { r_ret1 = v1029; goto L_ret1; }
        }
        t45 = (__int64)((__int64)&*(int*)((char*)(v1009.rz_v) + 4));
        t47 = (int)_InterlockedDecrement((long*)(t45));
    }
    v1131 = (unsigned int)(v1029);
    r_ret1 = v1029; L_ret1:; return r_ret1;
}
}   // namespace f4m_141609290

// @f4 0x141609490
// BSAnimationGraphManager::QueryAnimations   bsanimationgraphmanager.cpp:503
namespace f4m_1416094a0 {
// Private stand-ins for types the shared headers do not define yet.
struct BSTObjectArenaScrapAlloc {
};
namespace AnimationGraphData {
struct WeightedClipData;
}
template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

struct BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BShkbAnimationGraph {
    friend class BSAnimationGraphManager;
    bool QueryAnimationsImpl(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA) const;
};

struct BSGraphSmallArray {
    uint32_t capacity;
    uint32_t pad;
    union {
        BShkbAnimationGraph* local[1];
        BShkbAnimationGraph** heap;
    } data;
    uint32_t size;

};

class BSAnimationGraphManager {
public:
    bool QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA, int aiGraphIndexToCheck) const;

    char sinkBase[16];
    char arrays0[48];
    BSGraphSmallArray spGraphA;
    char rest[112];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x1416094a0
bool BSAnimationGraphManager::QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA, int aiGraphIndexToCheck) const
{
    BSSpinLock* lock = const_cast<BSSpinLock*>(&slUpdateLock);
    lock->Lock();
    uint32_t index = aiGraphIndexToCheck;
    if (aiGraphIndexToCheck < 0)
        index = uiActiveGraph;
    bool result = false;
    if (index < spGraphA.size) {
        BShkbAnimationGraph* const* graphs;
        if (spGraphA.capacity & 0x80000000)
            graphs = spGraphA.data.local;
        else
            graphs = spGraphA.data.heap;
        BShkbAnimationGraph* graph = graphs[index];
        result = graph->QueryAnimationsImpl(afDeltaTime, arAnimationsA);
    }
    if (lock)
        lock->Unlock();
    return result;
}
}   // namespace f4m_1416094a0

// @f4 0x141609540
// BSAnimationGraphManager::UpdateChannels   bsanimationgraphmanager.cpp:316
namespace f4m_141609550 {
 // src: PDB 1.10.155

struct BSIntrusiveRefCounted {
    long uiRefCount;
}; // src: PDB 1.10.155

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }
    template <class T> static void Release(T* ptr)
    {
        if (ptr && !_InterlockedDecrement(&ptr->uiRefCount))
            delete ptr;
    }
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        Policy::Acquire(rhs.pPtr);
    }
    ~BSTSmartPointer()
    {
        Policy::Release(pPtr);
    }
}; // src: PDB 1.10.155

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(const bool update);

    const BSFixedString ChannelName;
    unsigned int iValue;
}; // src: PDB 1.10.155

typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> AnimationChannelPointer;

// src: PC_PDB_2019 0x141609690, ChannelFindFunctor
extern "C" bool ChannelFindFunctor_f(AnimationChannelPointer channel, const BSFixedString& name);

template <class T>
struct BSTArrayConstIterator {
    const T* pCurrent;
    BSTArrayConstIterator(const T* ptr) : pCurrent(ptr) {}
}; // src: PDB 1.10.155

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T> {
    BSTArrayIterator(T* ptr) : BSTArrayConstIterator<T>(ptr) {}
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    const T& operator*() const { return *pCurrent; }
    bool operator!=(const BSTArrayIterator& rhs) const { return pCurrent != rhs.pCurrent; }
}; // src: PDB 1.10.155

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    BSTArrayIterator<T> begin() { return size == 0 ? nullptr : static_cast<T*>(data); }
    BSTArrayIterator<T> end() { return size == 0 ? nullptr : static_cast<T*>(data) + size; }

    template <class Key, class Predicate>
    int Find(const Key& key, Predicate predicate) const
    {
        int found = -1;
        for (unsigned int i = 0, n = size; i < n && found == -1; ++i) {
            if (predicate(static_cast<const T*>(data)[i], key))
                found = i;
        }
        return found;
    }
}; // src: PDB 1.10.155

struct BSAnimationGraphEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const T* event, void* source);
}; // src: PDB 1.10.155

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
    BSTArray<AnimationChannelPointer, BSTArrayHeapAllocator> spBoundChannelA;
    BSTArray<AnimationChannelPointer, BSTArrayHeapAllocator> spBumpedChannelA;

    void UpdateChannels();
}; // src: PDB 1.10.155

// src: PC_PDB_2019 0x141609550
void BSAnimationGraphManager::UpdateChannels()
{
    auto it = spBoundChannelA.begin();
    const auto end = spBoundChannelA.end();
    // Q14: Capture the iterator by reference so the update uses its current entry.
    for (; it != end; ++it) {
        [&]() {
            const BSAnimationGraphChannel* channel = (*it).pPtr;
            int found = spBumpedChannelA.Find(channel->ChannelName, ChannelFindFunctor_f);
            (*it).pPtr->PollChannelUpdateImpl(found == -1);
        }();
    }
}
}   // namespace f4m_141609550

// @f4 0x141609660
// IPostAnimationChannelUpdateFunctor::~IPostAnimationChannelUpdateFunctor   bsanimationgraphmanager.cpp:687
namespace f4m_141609670 {
// src: RTTI
class IPostAnimationChannelUpdateFunctor
{
public:
    IPostAnimationChannelUpdateFunctor() {}
    virtual ~IPostAnimationChannelUpdateFunctor();

    void IPostAnimationChannelUpdateFunctor_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IPostAnimationChannelUpdateFunctor::IPostAnimationChannelUpdateFunctor_dtor()
{
    this->IPostAnimationChannelUpdateFunctor::IPostAnimationChannelUpdateFunctor();
}
}   // namespace f4m_141609670

// @f4 0x141609680
// `anonymous namespace'::ChannelFindFunctor   bsanimationgraphmanager.cpp:249
namespace f4m_141609690 {
// A reference-counted object whose first eight bytes after the count are an
// identity value.  src: reasoned name
struct RefObject
{
    virtual void DeleteThis(uint32_t uiFlags);  // slot 0
    volatile long m_iRefCount;                  // +0x08
    uint32_t m_uiPad0c;
    uint64_t m_uiIdentity;                      // +0x10
};

// Compares the held object's identity with the given value and drops the
// temporary reference.  src: reasoned name
bool ChannelFindFunctor_f(RefObject** ppObject, const uint64_t* puiIdentity)
{
    RefObject* pObject = *ppObject;
    bool bMatch = pObject != 0 && pObject->m_uiIdentity == *puiIdentity;

    if (pObject != 0)
    {
        if (_InterlockedDecrement(&pObject->m_iRefCount) == 0)
            pObject->DeleteThis(1);
    }

    return bMatch;
}
}   // namespace f4m_141609690

// @f4 0x1416096d0
// `anonymous namespace'::ScrapLoadDataForType   bsanimationgraphmanager.cpp:402
namespace f4m_1416096e0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* BSTFactoryManager_GetFactory(void* self, void* key);

extern "C" void ScrapLoadDataForType_f(void* self, void* arg)
{
    void* obj = BSTSingletonImplicit_QInstance();
    void* found = BSTFactoryManager_GetFactory(obj, self);
    if (found != nullptr) {
        void** vtable = *reinterpret_cast<void***>(found);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[1]);
        fn(found, arg);
    }
}
}   // namespace f4m_1416096e0

// @f4 0x141609720
// <lambda_ef7c0a6e42a89a0011c8b92be30c7811>::operator()   bsanimationgraphmanager.cpp:485
namespace f4m_141609730 {
// src: reasoned layout: the visited object keeps the target list at +0x10
struct Holder_141609730 {
    void* unk00;   // 00
    void* unk08;   // 08
    char list[8];  // 10
};

void BSTEventSource_Notify(void* list, void** result);

// src: reasoned; runs BSTEventSource_Notify on the list of the object the second argument points to; always returns 1. Name unknown.
int lambda_ef7c0a6e_op_call(void* unused, Holder_141609730** item)
{
    void* result;
    BSTEventSource_Notify((*item)->list, &result);
    return 1;
}
}   // namespace f4m_141609730

// @f4 0x141609750
// <lambda_ef7c0a6e42a89a0011c8b92be30c7811>::<helper_func_cdecl>   bsanimationgraphmanager.cpp:485
namespace f4m_141609760 {
// src: reasoned layout: the visited object keeps the target list at +0x10
struct Holder_141609760 {
    void* unk00;   // 00
    void* unk08;   // 08
    char list[8];  // 10
};

void BSTEventSource_Notify(void* list, void** result);

// src: reasoned; runs BSTEventSource_Notify on the list of the object the first argument points to; always returns 1. Name unknown.
int lambda_ef7c0a6e(Holder_141609760** item)
{
    void* result;
    BSTEventSource_Notify((*item)->list, &result);
    return 1;
}
}   // namespace f4m_141609760

// @f4 0x1416097a0
// <lambda_16009b74f22a7bc3e4e67d6f59b6b9e4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416097b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_16009b74_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416097b0

// @f4 0x141609830
// <lambda_ed61ce553b81ec82d7603027ce934bcf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141609840 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141609840 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141609840 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141609840* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141609840* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ed61ce55_op_call(void* context, Entry141609840** item)
{
    EntryManager141609840* manager = DAT_1438ccfd0;
    Entry141609840* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141609840

// @f4 0x141609880
// <lambda_ed61ce553b81ec82d7603027ce934bcf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141609890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed61ce55(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141609890

// @f4 0x141609fc0
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTSmallArrayHeapAllocator<8> >   bstobjectarena.h:259
namespace f4m_141609fd0 {
// src: PDB 1.10.155 (class, IncRef and DecRef, uiRefCount at +0)
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// src: PDB 1.10.155 (class, the virtual destructor slot; the reference count sits at +8, behind the vptr)
class BShkbAnimationGraph : public BSIntrusiveRefCounted
{
public:
    virtual ~BShkbAnimationGraph();
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template: the constructors, the destructor, the assignment, the
// dereference, GetPtr and pPtr)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    const T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

class ScrapHeap;

// src: PDB 1.10.155 (base, the size, 0x8, and pScrapHeap)
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
};

// src: PDB 1.10.155 (members, Initialize, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union over the core, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template: QSize, operator[], Add, SetSize, InitialReserve and QAllocSize
// over the shared array base; Add and SetSize are the game's out-of-line copies)
template <class T, class TArrayAlloc>
class BSTArray : protected TArrayAlloc, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int Add(const T& arItem);
    bool SetSize(unsigned int auiSize);

    bool InitialReserve(unsigned int auiCount)
    {
        const unsigned int uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TArrayAlloc>(this), uiCapacity, auiCount, sizeof(T));
    }
};

// The page-list storage and iteration of an object arena: pages of N items chained at
// pNext. Written as a base subobject (the allocator base sits at +0 of the arena, these
// fields at +8); the recorded arena layout has the same fields at the same offsets.
template <class T, unsigned int PageItemCount>
class BSTObjectArenaBase
{
public:
    struct Page
    {
        T aItems[PageItemCount];
        Page* pNext;
    };

    class Iterator
    {
    public:
        Iterator(const T* apCurrPos, const Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->aItems + PageItemCount)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrPos; }
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }

        const T* pCurrPos;
        const Page* pCurrPage;
    };

    Iterator end() const
    {
        const T* pCurrPos = pCurrAddPos;
        if (pCurr && pCurrPos >= pCurr->aItems + PageItemCount && pCurr->pNext)
            pCurrPos = pCurr->pNext->aItems;
        return Iterator(pCurrPos, 0);
    }
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;        // +08
    Page** ppTail;      // +10
    Page* pCurr;        // +18
    Page* pAvail;       // +20
    T* pCurrAddPos;     // +28
    T* pCurrHeadPos;    // +30
    unsigned int Size;  // +38
};

template <class T, class TArenaAlloc, unsigned int PageItemCount>
class BSTObjectArena : protected TArenaAlloc, public BSTObjectArenaBase<T, PageItemCount>
{
public:
    template <class TDestAlloc>
    bool CopyTo(BSTArray<T, TDestAlloc>& arDestArray) const;
};

// src: PDB 1.10.155 0x141609fd0 (function and parameter names). Written as the explicit
// specialization; the primary member template above stays declared only.
template <>
template <>
bool BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph>, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<BSTSmartPointer<BShkbAnimationGraph>, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false; // Q14: holds the result across both paths, kept for the bytes (665 B with it, 665 B without it using early returns, but then the allocator-functor construction at the grow call differs; the PDB lists no such local)
    if (arDestArray.QSize() >= Size)
    {
        unsigned int uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.InitialReserve(Size))
    {
        unsigned int uiIndex = 0;
        const unsigned int uiDestSize = arDestArray.QSize();
        for (auto& rItem : *this)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = rItem;
            else
                arDestArray.Add(rItem);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141609fd0

// @f4 0x14160a5a0
// `anonymous namespace'::MoveTo<BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>,BSScrapArray<BSTTuple<BSFixedString,BSFixedString> > >   bsanimationgraphmanager.cpp:48
namespace f4m_14160a5b0 {
// src: PC_PDB_2019 0x14160a5b0
// BSAnimation/BSAnimationGraphManager.cpp

// src: PC_PDB_2019
class BSFixedString
{
public:
    ~BSFixedString() throw();

    void* pData;
};

// src: PC_PDB_2019
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase::SetAllocSize  src: PC_PDB_2019
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize) throw();

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced to what MoveTo uses)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T* iterator;

    iterator begin() { return size == 0 ? 0 : (T*)this->data; }
    iterator end() { return size == 0 ? 0 : (T*)this->data + size; }

    void Reserve(uint32_t auiCount)
    {
        if (auiCount > this->capacity)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            BSTArrayBase_SetAllocSize(this, functor, this->capacity, auiCount, sizeof(T));
        }
    }

    void Clear()
    {
        T* pItems = (T*)this->data;
        if (pItems)
        {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem) throw();
};

// src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace
{
    template <class SOURCE, class DEST>
    void MoveTo(SOURCE& arSource, DEST& arDest)
    {
        arDest.Reserve(arSource.size + arDest.size);
        for (typename SOURCE::iterator it = arSource.begin(), itEnd = arSource.end(); it != itEnd; ++it)
            arDest.Add(*it);
        arSource.Clear();
    }

    template void MoveTo<BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > >(
        BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>& arSource,
        BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arDest);
}
}   // namespace f4m_14160a5b0

// @f4 0x14160b4d0
// BSAnimationGraphManager::ResetChannelArray<BSScrapArrayAllocator>   bsanimationgraphmanager.cpp:334
namespace f4m_14160b4e0 {
// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }
};

// A pointer that holds a reference to its object.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }

    T* ptr;
};

// A value the animation graphs read from the game.  src: RTTI
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool ignoreDelta) = 0;  // src: modding community (CommonLibSSE, the Skyrim class)
    virtual void ResetImpl() = 0;                              // src: modding community (CommonLibSSE, the Skyrim class)
};

// Runs the animation graphs of an object.  src: RTTI
class BSAnimationGraphManager {
public:
    // BSAnimationGraphManager::ResetChannelArray  // src: modding community (Buffout 4 PDB)
    template <class Allocator>
    void ResetChannelArray(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, Allocator>& channels);
};

// Resets every channel of the array.
template <>
void BSAnimationGraphManager::ResetChannelArray<BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSScrapArrayAllocator>& channels)
{
    for (BSTSmartPointer<BSAnimationGraphChannel>& channel : channels) {
        channel->ResetImpl();
    }
}
}   // namespace f4m_14160b4e0

// @f4 0x14160b520
// BSAnimationGraphManager::ResetChannelArray<BSTArrayHeapAllocator>   bsanimationgraphmanager.cpp:334
namespace f4m_14160b530 {
// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }
};

// A pointer that holds a reference to its object.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }

    T* ptr;
};

// A value the animation graphs read from the game.  src: RTTI
class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool ignoreDelta) = 0;  // src: modding community (CommonLibSSE, the Skyrim class)
    virtual void ResetImpl() = 0;                              // src: modding community (CommonLibSSE, the Skyrim class)
};

// Runs the animation graphs of an object.  src: RTTI
class BSAnimationGraphManager {
public:
    // BSAnimationGraphManager::ResetChannelArray  // src: modding community (Buffout 4 PDB)
    template <class Allocator>
    void ResetChannelArray(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, Allocator>& channels);
};

// Resets every channel of the array.
template <>
void BSAnimationGraphManager::ResetChannelArray<BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator>& channels)
{
    for (BSTSmartPointer<BSAnimationGraphChannel>& channel : channels) {
        channel->ResetImpl();
    }
}
}   // namespace f4m_14160b530

// @f4 0x14160bd80
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallA   bstarray.inl:43
namespace f4m_14160bd90 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14160bd90

// @f4 0x14160bf00
// BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,1>::BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,1>   bstsmallarray.inl:129
namespace f4m_14160bf10 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14160bf10

// @f4 0x14160c040
// BSScrapArray<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> >::~BSScrapArray<BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32> >
namespace f4m_14160c050 {
extern void BSTObjectArena_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSTObjectArena_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_14160c050

// @f4 0x14160c170
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::~BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmall   bstarray.inl:155
namespace f4m_14160c180 {
class RefCounted {
public:
    virtual void DeleteThis(int32_t flags);  // vtable slot 0

    long m_count;  // +0x08
};
struct SmallArray {
    uint32_t m_flags;   // +0x00
    uint32_t m_pad04;
    union {
        void* m_pData;     // +0x08 (heap block when not inline)
        void* m_inline[1]; // +0x08 (inline element)
    };
    uint32_t m_size;    // +0x10

    // Returns the element block, inline or heap.  src: reasoned name
    inline void** GetData()
    {
        return (m_flags >> 31) != 0 ? (void**)&m_pData : (void**)m_pData;
    }
};
// Releases the array's backing storage.  src: reasoned name
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);
// The shared array base teardown.  src: reasoned name
extern "C" void BSTArrayBase_dtor(void* base);

// Drops the elements' references and tears down the array.  src: reasoned name
void DestroySmallArray(SmallArray* self)
{
    void** data = self->GetData();
    if (data != NULL) {
        uint32_t count = self->m_size;
        void** element = self->GetData();
        if (count != 0) {
            size_t remaining = count;
            do {
                RefCounted* ref = (RefCounted*)*element;
                if (ref != NULL && _InterlockedDecrement(&ref->m_count) == 0)
                    ref->DeleteThis(1);
                ++element;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->m_size = 0;
    }
    BSTArrayBase_dtor(&self->m_size);
}
}   // namespace f4m_14160c180

// @f4 0x14160c410
// BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14160c420 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14160c420 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14160c420 {
    RefCounted14160c420* object;

    SmartPointer14160c420* BSTSmartPointer_op_assign(const SmartPointer14160c420& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14160c420* SmartPointer14160c420::BSTSmartPointer_op_assign(const SmartPointer14160c420& other)
{
    RefCounted14160c420* newObject = other.object;
    RefCounted14160c420* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14160c420

// @f4 0x14160c6c0
// BSAnimationGraphManager::`scalar deleting destructor'
namespace f4m_14160c6d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSAnimationGraphManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSAnimationGraphManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSAnimationGraphManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_14160c6d0

// @f4 0x14160c9f0
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::Add   bstarray.inl:584
namespace f4m_14160ca00 {
// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineData[N];
    } data;
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A small array of smart pointers (8 bytes inside the object).
struct EntryPointerSmallArray_14160ca00 : BSTSmallArrayHeapAllocator<8> {
    BSTArrayBase base;

    uint32_t BSTArray_Add_4(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or -1 when the array could not grow.
uint32_t EntryPointerSmallArray_14160ca00::BSTArray_Add_4(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF) {
        EntryPointer8* items = local ? reinterpret_cast<EntryPointer8*>(data.inlineData) : static_cast<EntryPointer8*>(data.heap);
        new (&items[index]) EntryPointer8(a_item);
    }
    return index;
}
}   // namespace f4m_14160ca00

// @f4 0x14160cab0
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::AddUninitialized   bstarray.inl:731
namespace f4m_14160cac0 {
// Small inline storage for seven pointers followed by the growable array.  // src: RTTI
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    void* data[N - 1];
    uint32_t capacity;
};

struct SmallPtrArray {
    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSTArrayBase items;
};

// Appends one uninitialized slot to the small array.  // src: RTTI
uint32_t BSTArray_AddUninitialized_2(SmallPtrArray* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > alloc(
        reinterpret_cast<BSTSmallArrayHeapAllocator<8>*>(self));
    return self->items.AddUninitialized(alloc, self->count & ~(1u << 31), 8);
}
}   // namespace f4m_14160cac0

// @f4 0x14160cb30
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14160cb40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_14160cb40

// @f4 0x14160ccd0
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::Clear   bstarray.inl:1188
namespace f4m_14160cce0 {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer whose release deletes the object.
struct RefPtr {
    ~RefPtr() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

struct RefPtrArray;
void BSTSmallArrayHeapAllocatorCore_Deallocate(RefPtrArray* array);

// A BSTSmallArray<RefPtr, 1>.  src: modding community (BSTSmallArray)
struct RefPtrArray {
    RefPtr* GetData() { return (capacity >> 31) ? reinterpret_cast<RefPtr*>(&local) : static_cast<RefPtr*>(heap); }

    void BSTArray_Clear_3(bool freeMemory);

    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        NiRefObject* local;
    };
    uint32_t size;
};

// Releases every pointer, optionally frees the block, and empties the array.
void RefPtrArray::BSTArray_Clear_3(bool freeMemory) {
    if (GetData()) {
        uint32_t count = size;
        RefPtr* entry = GetData();
        if (count) {
            size_t remaining = count;
            do {
                entry->~RefPtr();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_14160cce0

// @f4 0x14160ce50
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14160ce60 {
extern "C" void BSTArray_ConstructDefaultItems(void* self, uint32_t index, uint32_t count)
{
    uint8_t* base;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t* elem = reinterpret_cast<uint64_t*>(base + static_cast<uint64_t>(index) * 8);
    if (count != 0) {
        uint64_t n = count;
        do {
            if (elem != nullptr) {
                *elem = 0;
            }
            ++elem;
        } while (--n);
    }
}
}   // namespace f4m_14160ce60

// @f4 0x14160ce90
// BShkbAnimationGraph::Deactivate   bsanimationgraphpublicfunctions.inl:71
namespace f4m_14160cea0 {
void BShkbAnimationGraph_DeactivateImpl();

void BShkbAnimationGraph_Deactivate(void)
{
    BShkbAnimationGraph_DeactivateImpl();
    return;
}
}   // namespace f4m_14160cea0

// @f4 0x14160cf50
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::DestructItems   bstarray.inl:1452
namespace f4m_14160cf60 {
struct RefObj_140aaeec0 {
    virtual ~RefObj_140aaeec0();
    volatile long refCount;
};

struct SmartPtr_140aaeec0 {
    RefObj_140aaeec0* ptr;
    ~SmartPtr_140aaeec0() {
        RefObj_140aaeec0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct InlineArr_140aaeec0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        SmartPtr_140aaeec0* ptr;
        uint8_t inlineBuf[8];
    };
};

void target_140aaeec0(InlineArr_140aaeec0* self, uint32_t startIdx, uint32_t count) {
    SmartPtr_140aaeec0* base = (self->flags & 0x80000000u) ? (SmartPtr_140aaeec0*)self->inlineBuf : self->ptr;
    SmartPtr_140aaeec0* it = base + startIdx;
    if (count) {
        uint64_t n = count;
        do {
            it->~SmartPtr_140aaeec0();
            ++it;
        } while (--n);
    }
}
}   // namespace f4m_14160cf60

// @f4 0x14160d3b0
// BSTEventSource<BSActiveGraphIfInactiveEvent>::Notify   bstevent.h:207
namespace f4m_14160d3c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14160d3c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14160d3c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14160d3c0;
class Unknown14160d3c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14160d3c0 {
public:
    virtual ~UnknownSink14160d3c0();
    virtual int ProcessEvent(const UnknownEvent14160d3c0* event, Unknown14160d3c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14160d3c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14160d3c0*> sinks;
    BSTArray<UnknownSink14160d3c0*> pendingRegisters;
    BSTArray<UnknownSink14160d3c0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent14160d3c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14160d3c0::BSTEventSource_Notify(const UnknownEvent14160d3c0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14160d3c0

// @f4 0x14160dc00
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::SetAllocSize   bstarray.inl:451
namespace f4m_14160dc10 {
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14160dc10

// @f4 0x14160dc70
// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<8> >::SetSize   bstarray.inl:380
namespace f4m_14160dc80 {
class RefObject {
public:
    virtual ~RefObject();

    uint32_t refCount;
};

// An array of reference-counted pointers whose storage is either inline or on the heap.
struct RefObjectArray {
    uint32_t capacity;
    union {
        RefObject** heapItems;
        RefObject* inlineItems[1];
    };
    uint32_t size;

    bool IsInline() const { return (capacity >> 31) != 0; }
    RefObject** GetItems() { return IsInline() ? inlineItems : heapItems; }
};

bool BSTSmallArrayHeapAllocatorCore_Allocate(RefObjectArray* array, uint32_t count, uint32_t itemSize, uint32_t alignment);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(RefObjectArray* array, uint32_t count, uint32_t oldSize, uint32_t shift, uint32_t back, uint32_t itemSize, uint32_t alignment);
void BSTArray_ConstructDefaultItems(RefObjectArray* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_4(RefObjectArray* array, uint32_t first, uint32_t count);

bool BSTArray_SetSize(RefObjectArray* array, uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        RefObject** items = array->GetItems();
        if (items) {
            uint32_t count = array->size;
            items = array->GetItems();
            if (count != 0) {
                for (uint64_t i = count; i != 0; --i) {
                    RefObject* object = *items;
                    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                        delete object;
                    }
                    ++items;
                }
            }
            array->size = 0;
        }
    } else if (newSize == array->size) {
        result = true;
    } else {
        uint32_t capacity = array->capacity & 0x7FFFFFFF;
        if (newSize > capacity) {
            if (capacity == 0) {
                result = BSTSmallArrayHeapAllocatorCore_Allocate(array, newSize, 8, 8);
            } else {
                result = BSTSmallArrayHeapAllocatorCore_Reallocate(array, newSize, array->size, 0, 0, 8, 8);
            }
            if (result) {
                BSTArray_ConstructDefaultItems(array, array->size, newSize - array->size);
            }
        } else if (newSize < array->size) {
            BSTArray_DestructItems_4(array, newSize, array->size - newSize);
        } else {
            BSTArray_ConstructDefaultItems(array, array->size, newSize - array->size);
        }
    }
    if (result) {
        array->size = newSize;
    }
    return result;
}
}   // namespace f4m_14160dc80

// @f4 0x14160de60
// BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_14160de70 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_14160de70

// @f4 0x142adfee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142adfef0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142adfef0

// @f4 0x142adfef0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adff00 {
extern char EmptyIdentifierSC_f;
void SubgraphIdentifier_ctor(void *object, int value);

void SubgraphDataUtils_init_EmptyIdentifierSC() { SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, 0); }
}   // namespace f4m_142adff00

// @f4 0x142bfc080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfc090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfc090
