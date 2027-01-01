#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x140e21670
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e21680 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e21680

// @f4 0x140e216c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e216d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e216d0

// @f4 0x140e21710
// ActorPackage::ActorPackage   actorpackage.cpp:42
namespace f4m_140e21720 {
// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

class TESPackage;

// The package an actor runs, and its state.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ActorPackage {
public:
    ActorPackage();

    BSReadWriteLock lock;
    TESPackage* package;
    void* target;
    uint32_t state;
    int32_t index;
    float startTime;
    uint32_t flags;
    uint32_t unknown28;
};

// src: modding community (Buffout 4 PDB)
ActorPackage::ActorPackage() : package(0), target(0), state(0), index(-1), startTime(-1.0f), flags(0), unknown28(0)
{
}
}   // namespace f4m_140e21720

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

// @f4 0x140e21ba0
// ActorPackage::StealInstanceData   actorpackage.cpp:142
namespace f4m_140e21bb0 {
struct Self140e21bb0 {
    void* f000; void* f008;
    void* value;
};

// src: reasoned - field accessor at offset 0x10
void ActorPackage_StealInstanceData(Self140e21bb0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_140e21bb0

// @f4 0x140e21bb0
// ActorPackage::GetProcedureExecState   actorpackage.cpp:147
namespace f4m_140e21bc0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* ActorPackage_GetProcedureExecState();
};

// The part's value, or null when there is no part.
void* Owner::ActorPackage_GetProcedureExecState()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_140e21bc0

// @f4 0x140e21bd0
// ActorPackage::SetProcedureExecState   actorpackage.cpp:152
namespace f4m_140e21be0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void ActorPackage_SetProcedureExecState(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::ActorPackage_SetProcedureExecState(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140e21be0

// @f4 0x140e21bf0
// ActorPackage::ClearProcedureExecState   actorpackage.cpp:158
namespace f4m_140e21c00 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x20
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void ActorPackage_ClearProcedureExecState(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::ActorPackage_ClearProcedureExecState(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140e21c00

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

// @f4 0x140e223a0
// ActorPackage::Revert   actorpackage.cpp:438
namespace f4m_140e223b0 {
void ActorPackage_NullOut();

void ActorPackage_Revert(void)
{
    ActorPackage_NullOut();
    return;
}
}   // namespace f4m_140e223b0

// @f4 0x140e223b0
// ActorPackage::ResetFlagsFromBasePackage   actorpackage.cpp:194
namespace f4m_140e223c0 {
uint64_t TESPackage_QMaxSpeed(uint64_t);

uint64_t ActorPackage_ResetFlagsFromBasePackage(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value2;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(value1 + 0x28);
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = static_cast<uint16_t>(static_cast<uint32_t>(value4));
    const uint64_t callResult1 = TESPackage_QMaxSpeed(value1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2b) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_140e223c0

// @f4 0x140e223e0
// ActorPackage::ApplyFlagOverrides   actorpackage.cpp:204
namespace f4m_140e223f0 {
struct FlagSource_140e223f0
{
    uint32_t flags;      
    uint32_t mask;       
    uint16_t flags16;    
    uint16_t unk0a;      
    uint8_t value;       
};

struct FlagTarget_140e223f0
{
    uint8_t unk00[0x24];
    uint32_t flags;      
    uint16_t flags16;    
    uint8_t unk2a;
    uint8_t value;       
};

void ActorPackage_ApplyFlagOverrides(FlagTarget_140e223f0* target, FlagSource_140e223f0* source)
{
    if (source == 0)
        return;

    target->flags &= ~source->mask;
    target->flags16 &= (uint16_t)~source->unk0a;
    target->flags |= source->flags;
    target->flags16 |= source->flags16;

    if (source->flags & 0x2000)
        target->value = source->value;
}
}   // namespace f4m_140e223f0

// @f4 0x140e22420
// ActorPackage::SetPackage   actorpackage.cpp:447
namespace f4m_140e22430 {
extern "C" void ActorPackage_ClearPackage(void* self);

struct FUN_140e22430_Struct {
    uint64_t unk00;
    void* unk08;
};

struct FUN_140e22430_Ref {
    uint8_t unk00[0xC4];
    volatile long refCount;
};

extern "C" void ActorPackage_SetPackage(FUN_140e22430_Struct* self, void* rdx, void* r8, void* r9)
{
    FUN_140e22430_Ref* obj = static_cast<FUN_140e22430_Ref*>(r9);
    if (obj != self->unk08) {
        ActorPackage_ClearPackage(self);
        _InterlockedIncrement(&obj->refCount);
        self->unk08 = obj;
    }
}
}   // namespace f4m_140e22430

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

// @f4 0x140e225a0
// <lambda_9bfaca6e2e7819dc678046875702e712>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e225b0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9bfaca6e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e225b0

// @f4 0x140e22620
// <lambda_e07cc13371d391382d2eb89399a1203b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e22630 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e07cc133_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e22630

// @f4 0x140e226b0
// <lambda_97dfe37c605f62c625413cbcbb3a3b48>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e226c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_97dfe37c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e226c0

// @f4 0x140e226d0
// <lambda_97dfe37c605f62c625413cbcbb3a3b48>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e226e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_97dfe37c(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e226e0

// @f4 0x140e22720
// <lambda_78c3d3c0588a7f4b789bcfc602c7d837>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e22730 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_78c3d3c0_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e22730

// @f4 0x140e22770
// <lambda_78c3d3c0588a7f4b789bcfc602c7d837>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e22780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_78c3d3c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e22780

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

// @f4 0x142aa76e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa76f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa76f0

// @f4 0x142aa76f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa7700 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa7700

// @f4 0x142aa7700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa7710 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa7710

// @f4 0x142aa7710
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142aa7720 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142aa7720

// @f4 0x142aa7730
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa7740 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142aa7740

// @f4 0x142aa7750
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa7760 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa7760

// @f4 0x142aa7770
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa7780 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa7780

// @f4 0x142aa7790
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa77a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa77a0

// @f4 0x142aa77a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa77b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa77b0

// @f4 0x142aa77c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa77d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa77d0

// @f4 0x142aa77e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa77f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa77f0

// @f4 0x142aa7800
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa7810 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa7810

// @f4 0x142aa7820
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa7830 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac7334;
extern float DAT_145ac7338;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac7334 = fBS2HkScaleSC_f;
	DAT_145ac7338 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa7830

// @f4 0x142aa7850
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa7860 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac7324;
extern float DAT_145ac7328;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac7324 = fHk2BSScaleSC;
	DAT_145ac7328 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa7860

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

// @f4 0x142bdf180
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdf190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdf190

// @f4 0x142bdf190
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdf1a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdf1a0

// @f4 0x142bdf1a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdf1b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdf1b0

// @f4 0x142bdf1b0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bdf1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bdf1c0

// @f4 0x142bdf1c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bdf1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bdf1d0
