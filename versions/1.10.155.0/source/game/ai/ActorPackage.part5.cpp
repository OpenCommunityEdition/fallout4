#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x140e217c0
// ActorPackage::Clear   actorpackage.cpp:115
namespace f4m_140e217d0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

struct Worker {
    virtual ~Worker();
    virtual void Slot1();
    virtual void* Acquire();
    virtual void Slot3();
    virtual void Finish();
};

struct Pair {
    uint32_t a;
    uint32_t b;
    Pair() : a(0), b(0) {}
};

struct Holder {
    BSSpinLock lock;
    uint64_t reserved08;
    Worker* worker;
    uint32_t state;
    int32_t index;
    float weight;
    Pair extra;

    void ActorPackage_Clear(void* arg);
};

struct Context {
    void* arg;
    Holder* holder;
};

void ActorPackage_ClearPackage(Holder* holder, void* item, Context* ctx);

static void Unlock(BSSpinLock* lock)
{
    lock->Unlock();
}

void Holder::ActorPackage_Clear(void* arg)
{
    BSSpinLock_Lock(&lock, 0);
    Context ctx;
    ctx.arg = arg;
    ctx.holder = this;
    void* item = worker ? worker->Acquire() : 0;
    ActorPackage_ClearPackage(this, item, &ctx);
    if (worker)
        worker->Finish();
    BSSpinLock_Lock(&lock, 0);
    Worker* w = worker;
    if (w) {
        worker = 0;
        delete w;
    }
    Unlock(&lock);
    weight = -1.0f;
    index = -1;
    extra.a = 0;
    extra.b = 0;
    state = 0;
    Unlock(&lock);
}
}   // namespace f4m_140e217d0

// @f4 0x140e218a0
// ActorPackage::NullOut   actorpackage.cpp:74
namespace f4m_140e218b0 {
// src: PC_PDB_2019 0x140e218b0 (declaration types; members are read and written at byte offsets)

extern uint64_t pPlayer;
bool TESPackage_GetIsCreated(uint8_t*);
void BSSpinLock_Lock(uint8_t*, uint8_t*);

void ActorPackage_NullOut(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    bool r4;
    uint64_t t5;
    uint32_t t6;
    BSSpinLock_Lock(self, 0);
    if ((*(uint64_t*)(self + 0x8) != (uint64_t)0)) {
        t0 = pPlayer;
        if ((t0 != (uint64_t)0)) {
            if ((*(uint64_t*)(self + 0x8) == *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x9f8))) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x9f8) = (uint64_t)0;
            }
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        t1 = *(uint64_t*)(self + 0x8);
        r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0xc4));
        if ((r2 == 0)) {
            t3 = *(uint64_t*)(self + 0x8);
            r4 = TESPackage_GetIsCreated((uint8_t*)t3);
            if (((uint8_t)r4 != (uint8_t)0x0)) {
                t5 = *(uint64_t*)(self + 0x8);
                *(uint64_t*)(self + 0x8) = (uint64_t)0;
                if ((t5 != (uint64_t)0)) {
                    ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
                }
            } else {
                *(uint64_t*)(self + 0x8) = (uint64_t)0;
            }
        } else {
            *(uint64_t*)(self + 0x8) = (uint64_t)0;
        }
    }
    if ((*(uint64_t*)(self + 0x10) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10))))(*(uint64_t*)(self + 0x10), 1);
    }
    ((uint64_t*)(self + 0x10))[0] = (uint64_t)0;
    *(uint32_t*)(self + 0x20) = 0xbf800000u;
    *(uint32_t*)(self + 0x1c) = 0xffffffffu;
    *(uint64_t*)(self + 0x24) = (uint64_t)0;
    *(uint32_t*)(self + 0x18) = 0;
    if ((((uint64_t*)(self + 0x10))[0] != (uint64_t)0)) {
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10)) + 0x20))(*(uint64_t*)(self + 0x10));
    }
    t6 = *(uint32_t*)(self + 0x4);
    if (((t6 + 0xffffffffu) == 0)) {
        *(uint32_t*)(self) = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)(self + 0x4), 0, (int32_t)t6);
        return;
    } else {
        _InterlockedDecrement((long*)(self + 0x4));
        return;
    }
}
}   // namespace f4m_140e218b0

// @f4 0x140e21b30
// ActorPackage::ReplaceInstanceData   actorpackage.cpp:224
namespace f4m_140e21b40 {
struct VirtObj_140e21b40 {
    virtual ~VirtObj_140e21b40();
};

struct Obj_140e21b40 {
    BSSpinLock lock;
    uint8_t unk08[0x8];
    VirtObj_140e21b40* ptr10;
};

void ActorPackage_ReplaceInstanceData(Obj_140e21b40* self, VirtObj_140e21b40* next) {
    self->lock.Lock();
    VirtObj_140e21b40* prev = self->ptr10;
    if (next != prev) {
        self->ptr10 = next;
        delete prev;
    }
    self->lock.Unlock();
}
}   // namespace f4m_140e21b40

// @f4 0x140e21e80
// ActorPackage::LoadGame   actorpackage.cpp:283
namespace f4m_140e21e90 {
struct Buffer {bool BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID_2(void*);};
struct Form;struct LoadContext{void* a;void* b;};
void ActorPackageLoadFormBuffer_ctor(LoadContext*,Buffer*,Form*);
struct Payload{virtual void Delete(unsigned);virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void Load(LoadContext*);};
struct Form{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void Load(Buffer*);unsigned p8,pc,flags,id;unsigned short s18;unsigned char type;char fields1b[0xa9];long refs;void TESPackage_SetPackType(int);Payload* ActorPackageData_CreateActorPackageData();};
struct Manager{bool TESDataHandler_IsFormIDCreated(unsigned);};extern Manager* DAT_1458cf080;
struct Registry{void BGSSaveLoadGame_AddChangedFormID(unsigned,unsigned);};extern Registry* pSaveLoadGame;
Form* TESPackage_CreatePackage(int);Form* TESForm_GetFormByNumericID(unsigned);Payload* ActorPackageData_CreateActorPackageDataFromType(int);
void BSSpinLock_Lock(BSSpinLock*,unsigned);
struct Object{BSSpinLock lock;Form* form;Payload* payload;unsigned f18,f1c,f20,f24;unsigned short f28;unsigned char f2a,f2b;
void ActorPackage_NullOut();void ActorPackage_SetPackageData(Payload*);void ActorPackage_LoadGame(Buffer*);
void ClearPayload(){BSSpinLock_Lock(&lock,0);Payload* p=payload;if(p){payload=0;p->Delete(1);}lock.Unlock();}
};
inline bool HasId(unsigned id){return id!=0;}
void Object::ActorPackage_LoadGame(Buffer* buffer){
 ActorPackage_NullOut();unsigned id=0;bool error=buffer->BGSLoadGameBuffer_LoadFormID(&id);
 if(HasId(id)||error){bool unresolved=false;
 if(DAT_1458cf080->TESDataHandler_IsFormIDCreated(id)){
 signed char kind=0;buffer->BGSLoadGameBuffer_LoadDataEndian(&kind,1,1);
 if(kind!=-1){form=TESPackage_CreatePackage(kind);pSaveLoadGame->BGSSaveLoadGame_AddChangedFormID(id,form->id);form->Load(buffer);_InterlockedIncrement(&form->refs);}
 else{unresolved=true;form=(Form*)(size_t)id;}
 }else{Form* p=TESForm_GetFormByNumericID(id);if(!p||p->type!=0x52)p=0;form=p;if(p)_InterlockedIncrement(&p->refs);}
 signed char kind=-1;buffer->BGSLoadGameBuffer_LoadDataEndian(&kind,1,1);
 if(kind!=-1){{BSSpinLock_Lock(&lock,0);Payload* p=payload;if(p){payload=0;p->Delete(1);}lock.Unlock();}if(form){form->TESPackage_SetPackType(kind);Payload* p=form->ActorPackageData_CreateActorPackageData();ActorPackage_SetPackageData(p);if(p){LoadContext context;ActorPackageLoadFormBuffer_ctor(&context,buffer,form);p->Load(&context);}}
 else{Payload* p=ActorPackageData_CreateActorPackageDataFromType(kind);ActorPackage_SetPackageData(p);if(p){LoadContext context;ActorPackageLoadFormBuffer_ctor(&context,buffer,form);p->Load(&context);}ActorPackage_SetPackageData(0);}}
 else {BSSpinLock_Lock(&lock,0);Payload* p=payload;if(p){payload=0;p->Delete(1);}lock.Unlock();}
 buffer->BGSLoadGameBuffer_LoadDataEndian(&f1c,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&f20,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&f24,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&f28,2,2);buffer->BGSLoadGameBuffer_LoadDataEndian(&f2a,1,1);buffer->BGSLoadGameBuffer_LoadDataEndian(&f2b,1,1);buffer->BGSLoadGameBuffer_LoadFormID_2(&f18);
 if(unresolved)f2a|=1;if(error)ActorPackage_NullOut();
 }
}
}   // namespace f4m_140e21e90

// @f4 0x140e22170
// ActorPackage::InitLoadGame   actorpackage.cpp:378
namespace f4m_140e22180 {
extern "C" {
extern unsigned __int64 DAT_1458cf080;
extern unsigned __int64 pSaveLoadGame;
}

struct BGSLoadFormBuffer;
struct TESPackage;
struct ActorPackageData;

extern "C" {
uint32_t BGSSaveLoadGame_GetChangedFormID(unsigned __int64 saveLoadGame, uint32_t formId);
void* TESForm_GetFormByNumericID(uint32_t formId);
bool TESDataHandler_IsFormIDCreated(unsigned __int64 dataHandler, uint32_t formId);
void TESPackage_CalculateProcedureType(TESPackage* package, void* context);
int Procedure_GetProcedureCount(int procedureType);
void ActorPackageLoadFormBuffer_ctor(void* buffer, BGSLoadFormBuffer* loadBuffer, TESPackage* package);
}

struct TESForm {
    char pad0[0x1a];
    uint8_t cFormType;                // 0x1a
    char pad1[0xc4 - 0x1b];
    volatile long uiRefCount;         // 0xc4
};

struct TESPackage {
    void** vtable;                    // 0x00
    char pad0[0x14 - 0x08];
    uint32_t iFormID;                 // 0x14
    char pad1[0xc0 - 0x18];
    int32_t ePROCEDURE_TYPE;          // 0xc0
};

struct ActorPackageData {
    void** vtable;
};

struct ActorPackageLoadFormBuffer {
    char storage[0x10];
};

struct ActorPackage {
    BSSpinLock PackageLock;           // 0x00
    TESPackage* pPackage;             // 0x08
    ActorPackageData* pData;          // 0x10
    uint32_t hTarget;                 // 0x18
    int32_t iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;          // 0x20
    uint32_t iModifiedPackageFlag;    // 0x24
    uint16_t iModifiedInterruptFlag;  // 0x28
    uint8_t ucActorPackageFlags;      // 0x2a
    uint8_t ucPreferredSpeed;         // 0x2b
};

// ActorPackage::InitLoadGame  // src: PDB 1.10.155
void ActorPackage_InitLoadGame(ActorPackage* thisPtr, BGSLoadFormBuffer* loadBuffer)
{
    thisPtr->PackageLock.Lock();

    if ((thisPtr->ucActorPackageFlags & 1) != 0) {
        uint32_t changedId = BGSSaveLoadGame_GetChangedFormID(pSaveLoadGame, (uint32_t)thisPtr->pPackage);
        TESForm* form = (TESForm*)TESForm_GetFormByNumericID(changedId);
        if (form != nullptr && form->cFormType == 0x52) {
            thisPtr->pPackage = (TESPackage*)form;
            _InterlockedIncrement(&form->uiRefCount);
        } else {
            thisPtr->pPackage = nullptr;
        }
    } else {
        TESPackage* package = thisPtr->pPackage;
        if (package != nullptr && TESDataHandler_IsFormIDCreated(DAT_1458cf080, package->iFormID)) {
            ((void (**)(TESPackage*, BGSLoadFormBuffer*))thisPtr->pPackage->vtable)[0x13](thisPtr->pPackage, loadBuffer);
        }
    }

    TESPackage* package = thisPtr->pPackage;
    if (package != nullptr) {
        if (package->ePROCEDURE_TYPE == -1)
            TESPackage_CalculateProcedureType(package, nullptr);
        int procedureCount = Procedure_GetProcedureCount(thisPtr->pPackage->ePROCEDURE_TYPE);
        if (thisPtr->iCurrentProcedureIndex >= procedureCount)
            thisPtr->iCurrentProcedureIndex = procedureCount - 1;
    }

    if (thisPtr->pData != nullptr) {
        ActorPackageLoadFormBuffer loadGameBuffer;
        ActorPackageLoadFormBuffer_ctor(&loadGameBuffer, loadBuffer, thisPtr->pPackage);
        ((void (**)(ActorPackageData*, ActorPackageLoadFormBuffer*))thisPtr->pData->vtable)[7](thisPtr->pData, &loadGameBuffer);
    }

    thisPtr->PackageLock.Unlock();
}
}   // namespace f4m_140e22180

// @f4 0x140e22290
// ActorPackage::FinishLoadGame   actorpackage.cpp:420
namespace f4m_140e222a0 {
// addr: 0x140e222a0
// src: public PDB 2019 name ActorPackage::FinishLoadGame at 0x140e222a0
class TESDataHandler_140e222a0;
extern TESDataHandler_140e222a0* DAT_1458cf080;
bool TESDataHandler_IsFormIDCreated(TESDataHandler_140e222a0* h, uint32_t id);
class BGSLoadFormBuffer_140e222a0;
class ActorPackageData_140e222a0 { public: virtual void v0(); virtual int GetType(); };
class TESPackage_140e222a0 {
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
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void LoadGame(BGSLoadFormBuffer_140e222a0* buf);
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual const char* GetEditorID();
  char pad0[0x14 - 8]; uint32_t formID; char pad1[0x24 - 0x18]; char type;
  uint32_t GetFormID() const { return formID; }
  char GetPackType() const { return type; }
};
extern const char* PackageTypeNames[];
extern char DAT_142d41b50[];
void SaveGameWarning(const char* fmt, ...);
class ActorPackage_140e222a0;
ActorPackageData_140e222a0* ActorPackageData_CreateActorPackageData(TESPackage_140e222a0* p);
void ActorPackage_SetPackageData(ActorPackage_140e222a0* self, ActorPackageData_140e222a0* d);
class ActorPackage_140e222a0 {
public:
  char PackageLock[8]; TESPackage_140e222a0* pPackage; ActorPackageData_140e222a0* pData; char pad[0x2a - 0x18]; unsigned char ucActorPackageFlags;
  void ActorPackage_FinishLoadGame(BGSLoadFormBuffer_140e222a0* apLoadGameBuffer);
};
void ActorPackage_140e222a0::ActorPackage_FinishLoadGame(BGSLoadFormBuffer_140e222a0* apLoadGameBuffer)
{
  if (ucActorPackageFlags & 1) {
    ucActorPackageFlags &= 0xfe;
  } else if (pPackage && TESDataHandler_IsFormIDCreated(DAT_1458cf080, pPackage->formID)) {
    pPackage->LoadGame(apLoadGameBuffer);
  }
  if (pData && pPackage && pPackage->GetPackType() != pData->GetType()) {
    SaveGameWarning(DAT_142d41b50, pPackage->GetEditorID(), pPackage->GetFormID(), PackageTypeNames[pData->GetType()], PackageTypeNames[pPackage->GetPackType()]);
    ActorPackage_SetPackageData(this, ActorPackageData_CreateActorPackageData(pPackage));
  }
}
}   // namespace f4m_140e222a0

// @f4 0x140e22460
// ActorPackage::ClearPackage   actorpackage.cpp:460
namespace f4m_140e22470 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Process_140e22470 {
    char pad[0x9f8];
    void* pCurrentPackage;
};
extern Process_140e22470* pPlayer;

struct PackageOwner_140e22470 {
    virtual void dummy0();
    virtual void Notify(void* arg);
};

struct TESPackage {
    virtual ~TESPackage();
    char pad[0xbc];
    volatile long refCount;
    bool GetIsCreated();
    long DecRefCount() { long count = AtomicDecrement(&refCount); return count; }
};

struct ActorPackage_140e22470 {
    BSSpinLock lock;
    TESPackage* pPackage;

    void ActorPackage_ClearPackage(PackageOwner_140e22470* owner, void* arg);
};

void ActorPackage_140e22470::ActorPackage_ClearPackage(PackageOwner_140e22470* owner, void* arg)
{
    if (owner)
        owner->Notify(arg);
    lock.Lock();
    if (pPackage) {
        if (pPlayer && pPackage == pPlayer->pCurrentPackage)
            pPlayer->pCurrentPackage = 0;
        if (pPackage->DecRefCount() == 0 && pPackage->GetIsCreated()) {
            TESPackage* p = pPackage;
            pPackage = 0;
            if (p)
                delete p;
        }
    }
    pPackage = 0;
    lock.Unlock();
}
}   // namespace f4m_140e22470

// @f4 0x140e22520
// ActorPackage::SetPackageData   actorpackage.cpp:48
namespace f4m_140e22530 {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t flag);

struct Cls_140e22530 {
    uint32_t unk00;
    volatile long refCount;
    uint8_t unk08[8];
    void* unk10;
};

extern "C" void ActorPackage_SetPackageData(Cls_140e22530* self, void* ptr)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(self);
    BSSpinLock_Lock(lock, 0);
    void* old = self->unk10;
    if (ptr != old) {
        self->unk10 = ptr;
        if (old != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(old, 1);
        }
    }
    long count = self->refCount;
    long next = count - 1;
    if (next == 0) {
        self->unk00 = static_cast<uint32_t>(next);
        _mm_mfence();
        _InterlockedCompareExchange(&self->refCount, next, count);
    } else {
        _InterlockedDecrement(&self->refCount);
    }
}
}   // namespace f4m_140e22530

// @f4 0x142aa76a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa76b0 {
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
}   // namespace f4m_142aa76b0

// @f4 0x142aa76d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa76e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa76e0

// @f4 0x142bdf120
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdf130 {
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
void DestroyNiPtrArray_142bdf130() {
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
}   // namespace f4m_142bdf130
