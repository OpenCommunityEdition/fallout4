#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x1410a29d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410a29e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410a29e0

// @f4 0x1410a2a20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410a2a30 {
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
}   // namespace f4m_1410a2a30

// @f4 0x1410a2a70
// CombatTargetSelector::CombatTargetSelector   combattargetselector.cpp:117
namespace f4m_1410a2a80 {
// CombatTargetSelector constructor: an NiRefObject base construction followed by the derived setup.
// src: RTTI (vtable symbols ??_7NiRefObject@@6B@ and ??_7CombatTargetSelector@@6B@)

extern "C" void CombatController_AddTargetSelector(void* owner, void* value);
extern "C" long NiRefObject_ms_uiObjects;
extern "C" char DAT_142c4cc38;
extern "C" char DAT_142d64f18;

// Install a vtable pointer for an object and keep its address for the registration that follows.
inline void SetVTable(void* volatile* slot, void* vt, void* self) {
    *slot = vt;
    (void)self;
}

struct CombatTargetSelector {
    void* volatile vtable;
    long refCount;
    void* volatile field10;
    volatile int field18;
    volatile int field1C;
    volatile int field20;

    CombatTargetSelector(void* arg, int value);
};

CombatTargetSelector::CombatTargetSelector(void* arg, int value) {
    vtable = (void*)&DAT_142c4cc38;
    refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    field10 = arg;
    SetVTable(&vtable, (void*)&DAT_142d64f18, this);
    field18 = 0;
    field1C = value;
    field20 = 1;
    CombatController_AddTargetSelector(field10, this);
}
}   // namespace f4m_1410a2a80

// @f4 0x1410a2ad0
// CombatTargetSelector::~CombatTargetSelector   combattargetselector.cpp:124
namespace f4m_1410a2ae0 {
extern unsigned char DAT_142d64f18[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

struct SelectorData
{
    void* unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
};

void CombatTargetSelector_dtor(SelectorData* object)
{
    object->unknown000 = DAT_142d64f18;
    void* source = object->unknown010;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace f4m_1410a2ae0

// @f4 0x1410a2b10
// CombatTargetSelector::Update   combattargetselector.cpp:105
namespace f4m_1410a2b20 {
// Does nothing (an empty override or callback).
void CombatTargetSelector_Update()
{
}
}   // namespace f4m_1410a2b20

// @f4 0x1410a2b20
// CombatTargetSelector::IsValidTarget   combattargetselector.cpp:133
namespace f4m_1410a2b30 {
// Stand-in types for the objects this check walks.  Field offsets mirror their use in the game.
struct SourceInner {
    char pad00[0x40];
    void* unk40;
};

struct Source {
    char pad00[0x2d0];
    uint32_t flags2d0;
    char pad_d4[0x328 - 0x2d4];
    SourceInner* unk328;
};

struct TargetVTable {
    char pad00[0x3f0];
    bool (*canMatch)(struct Target*);
};

struct Target {
    TargetVTable* vtable;
};

extern bool DAT_1437cbf98;

bool CombatGroup_CheckTargetValid(void* p);
void* TESObjectREFR_GetSpace(void* p);
void* TESObjectREFR_GetLocationEncounterZone(Target* p);
bool CombatUtilities_CheckEncounterZoneBoundary(Source* s, void* p);

bool CombatTargetSelector_IsValidTarget(Source* src, Target* target)
{
    if (target) {
        SourceInner* inner = src->unk328;
        void* arg = inner->unk40;
        if (CombatGroup_CheckTargetValid(arg)) {
            if (DAT_1437cbf98) {
                void* left = TESObjectREFR_GetSpace(src);
                void* right = TESObjectREFR_GetSpace(target);
                if (left != right && !CombatUtilities_CheckEncounterZoneBoundary(src, TESObjectREFR_GetLocationEncounterZone(target)))
                    return false;
            }
            unsigned char bit = (unsigned char)(src->flags2d0 >> 26);
            if ((bit & 1) && target->vtable->canMatch(target))
                return false;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410a2b30

// @f4 0x1410a2bd0
// CombatTargetSelector::SaveGame   combattargetselector.cpp:148
namespace f4m_1410a2be0 {
// src: PC_PDB_2019 0x1410a2be0

class Actor;
class TESForm;
class HandleManager;
class CombatController;
class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

class NiRefObject {
public:
    virtual void ReleaseRef() throw();
    virtual void DecRef() throw();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiUnk) throw();
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiFlags) throw();
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class CombatFlagsT {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatTargetSelector : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    char m_pad00[8];
    CombatController* pCombatController;
    ActorPtrHandle hTarget;
    enum PRIORITY { PRIORITY_None = 0 } ePriority;
    CombatFlagsT<int> Flags;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1410a2be0
void CombatTargetSelector::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);

    {
        ActorPtrHandle hc = hTarget;
        NiPointer<Actor> sp;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, sp);
        struct ActorRef { Actor* p; };
        ActorRef ar = { sp };
        apSaveGameBuffer->SaveFormID((const TESForm*)ar.p, 0);
        if (ar.p)
            releaseRefr(ar.p);
    }

    apSaveGameBuffer->SaveDataEndian(&ePriority, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1410a2be0

// @f4 0x1410a2c80
// CombatTargetSelector::LoadGame   combattargetselector.cpp:159
namespace f4m_1410a2c90 {
class BGSLoadFormBuffer;

struct SavedTargetData {
    uint8_t unknown00[0x10];
    void* cachedTarget;
    uint32_t targetFormID;
    uint32_t value1C;
    uint8_t value20[8];
};

void CombatObjectT_LoadGame(SavedTargetData* data, BGSLoadFormBuffer* buffer);
void BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t* formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void CombatFlagsT_LoadGame(void* field, BGSLoadFormBuffer* buffer);

// src: reasoned name (loads the saved fields after the base data: clears the cached target, reads its form id, a
// 32-bit value and the trailing member)
void CombatTargetSelector_LoadGame(SavedTargetData* data, BGSLoadFormBuffer* buffer)
{
    CombatObjectT_LoadGame(data, buffer);
    data->cachedTarget = nullptr;
    BGSLoadGameBuffer_LoadFormID(buffer, &data->targetFormID);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &data->value1C, 4, 4);
    CombatFlagsT_LoadGame(data->value20, buffer);
}
}   // namespace f4m_1410a2c90

// @f4 0x1410a2ce0
// CombatTargetSelector::FinishLoadGame   combattargetselector.cpp:172
namespace f4m_1410a2cf0 {
// Does nothing (an empty override or callback).
void CombatTargetSelector_FinishLoadGame()
{
}
}   // namespace f4m_1410a2cf0

// @f4 0x1410a2cf0
// CombatTargetSelector::GetObjectType   combattargetselector.cpp:106
namespace f4m_1410a2d00 {
extern uint32_t DAT_145ad8714, DAT_145ad8710;
extern const char DAT_142d64f60[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelector; caches the registered type ID.
uint32_t CombatTargetSelector_GetObjectType() {
    if (!(DAT_145ad8714 & 1)) {
        DAT_145ad8714 |= 1;
        return DAT_145ad8710 = CombatObjectBase_GenerateClassType(DAT_142d64f60);
    }
    return DAT_145ad8710;
}
}   // namespace f4m_1410a2d00

// @f4 0x1410a2d30
// CombatTargetSelectorStandard::CombatTargetSelectorStandard   combattargetselector.cpp:234
namespace f4m_1410a2d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    uint8_t pad24[0x4];
    unsigned int m28; // +0x28
    unsigned int m2c; // +0x2c
};

struct StackObj20
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


extern int CombatEventT_uiEventID;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d64f18[];
extern unsigned char DAT_142d64f88[];
void CombatEventSource_Register(void*, int, void*);
void CombatController_AddTargetSelector(void*, void*, int);
void CombatPtr_ctor(void*, void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction();

void* CombatTargetSelectorStandard_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m10 = apArg2;
    (&apArg1->m0)[0] = DAT_142d64f18;
    apArg1->m18 = 0;
    apArg1->m1c = apArg3;
    apArg1->m20 = 1;
    CombatController_AddTargetSelector((&apArg1->m10)[0], apArg1, apArg3);
    (&apArg1->m0)[0] = DAT_142d64f88;
    apArg1->m28 = 0xff7fffff;
    apArg1->m2c = 0xff7fffff;
    CombatPtr_ctor(&tmp, apArg1);
    void* value = apArg1->m10;
    tmp.m10 = (void*)CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction;
    CombatEventSource_Register(value, CombatEventT_uiEventID, &tmp);
    return apArg1;
}
}   // namespace f4m_1410a2d40

// @f4 0x1410a2dd0
// CombatTargetSelectorStandard::~CombatTargetSelectorStandard   combattargetselector.cpp:242
namespace f4m_1410a2de0 {
extern "C" void* DAT_142d64f88;
extern "C" void* DAT_142d64f18;
extern "C" int CombatEventT_uiEventID;
extern "C" void CombatPtr_ctor(void* self, void* obj);
extern "C" void CombatEventSource_Unregister(void* self, int a, void* b);
extern "C" void CombatController_RemoveTargetSelector(void* self, void* obj);
extern "C" void CombatObjectBase_dtor(void* self);

struct CombatTargetSelectorStandard_1410a2de0 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void CombatTargetSelectorStandard_dtor(CombatTargetSelectorStandard_1410a2de0* self)
{
    self->vtable = &DAT_142d64f88;
    if (self->unk10 != nullptr) {
        uint8_t local[16];
        CombatPtr_ctor(local, self);
        CombatEventSource_Unregister(self->unk10, CombatEventT_uiEventID, local);
    }
    void* p = self->unk10;
    self->vtable = &DAT_142d64f18;
    if (p != nullptr) {
        CombatController_RemoveTargetSelector(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_1410a2de0

// @f4 0x1410a2fb0
// CombatTargetSelectorStandard::ClearCombatController   combattargetselector.cpp:271
namespace f4m_1410a2fc0 {
struct Object;
struct Localm18;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm18
{
	char pad00[0x10];
};

extern unsigned int CombatEventT_uiEventID;
void CombatPtr_ctor(void*, Object*);
void CombatEventSource_Unregister(unsigned __int64, unsigned int, void*);

void CombatTargetSelectorStandard_ClearCombatController(Object* apThis)
{
	Localm18 kLocalm18;
	if (apThis->u10)
	{
	CombatPtr_ctor(&kLocalm18, apThis);
	CombatEventSource_Unregister(apThis->u10, CombatEventT_uiEventID, &kLocalm18);
	apThis->u10 = 0;
	return;
	}
	apThis->u10 = 0;
}
}   // namespace f4m_1410a2fc0

// @f4 0x1410a3010
// CombatTargetSelectorStandard::SaveGame   combattargetselector.cpp:501
namespace f4m_1410a3020 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Member member;

    void CombatTargetSelectorStandard_SaveGame(Arg* arg);
};

void CombatTargetSelector_SaveGame(Owner* owner, Arg* arg);
void AITimer_SaveGame(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::CombatTargetSelectorStandard_SaveGame(Arg* arg)
{
    CombatTargetSelector_SaveGame(this, arg);
    AITimer_SaveGame(&member, arg);
}
}   // namespace f4m_1410a3020

// @f4 0x1410a3050
// CombatTargetSelectorStandard::LoadGame   combattargetselector.cpp:510
namespace f4m_1410a3060 {
struct Object;

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x4];
};

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	Member18_Object k18;
	Member1c_Object k1c;
	Member20_Object k20;
	Member28_Object k28;
};

void CombatObjectT_LoadGame();
void BGSLoadGameBuffer_LoadFormID(unsigned __int64, void*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatFlagsT_LoadGame(void*, unsigned __int64);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatTargetSelectorStandard_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_LoadGame();
	apThis->u10 = 0;
	BGSLoadGameBuffer_LoadFormID(auiArg1, &apThis->k18);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k1c, 4, 4);
	CombatFlagsT_LoadGame(&apThis->k20, auiArg1);
	AITimer_LoadGame(&apThis->k28, auiArg1);
}
}   // namespace f4m_1410a3060

// @f4 0x1410a30c0
// CombatTargetSelectorStandard::FinishLoadGame   combattargetselector.cpp:519
namespace f4m_1410a30d0 {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm28
{
	char pad00[0x10];
	void (*pfn10)();
	char pad18[0x8];
};

extern unsigned int CombatEventT_uiEventID;
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction();
void CombatPtr_ctor(void*, Object*);
void CombatEventSource_Register(unsigned __int64, unsigned int, void*);

void CombatTargetSelectorStandard_FinishLoadGame(Object* apThis)
{
	Localm28 kLocalm28;
	if (apThis->u10)
	{
	CombatPtr_ctor(&kLocalm28, apThis);
	unsigned int v0 = CombatEventT_uiEventID;
	unsigned __int64 v1 = apThis->u10;
	kLocalm28.pfn10 = CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction;
	CombatEventSource_Register(v1, v0, &kLocalm28);
	}
}
}   // namespace f4m_1410a30d0

// @f4 0x1410a3110
// CombatTargetSelectorStandard::GetObjectType   combattargetselector.cpp:107
namespace f4m_1410a3120 {
extern uint32_t DAT_145ad871c, DAT_145ad8718;
extern const char DAT_142d64fd8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorStandard; caches the registered type ID.
uint32_t CombatTargetSelectorStandard_GetObjectType() {
    if (!(DAT_145ad871c & 1)) {
        DAT_145ad871c |= 1;
        return DAT_145ad8718 = CombatObjectBase_GenerateClassType(DAT_142d64fd8);
    }
    return DAT_145ad8718;
}
}   // namespace f4m_1410a3120

// @f4 0x1410a3d60
// CombatTargetSelectorStandard::ProcessEvent   combattargetselector.cpp:492
namespace f4m_1410a3d70 {
struct Local8;
struct Arg1;
struct Object;
struct Result0;

struct Local8
{
	char pad00[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x10];
	unsigned int u2c;
};

struct Result0
{
	unsigned int u0;
};

Result0* Actor_GetActorHandle(unsigned __int64, void*);

Result0* CombatTargetSelectorStandard_ProcessEvent(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Result0* r0 = Actor_GetActorHandle(apArg1->u8, &kLocal8);
	if (r0->u0 == apThis->u18)
	{
	apThis->u2c = 0xbf800000;
	}
	return r0;
}
}   // namespace f4m_1410a3d70

// @f4 0x1410a3da0
// CombatTargetSelectorPreferred::CombatTargetSelectorPreferred   combattargetselector.cpp:572
namespace f4m_1410a3db0 {
struct TargetHandle
{
    TargetHandle() : handle(0) {}
    TargetHandle(const TargetHandle& other) : handle(other.handle) {}
    TargetHandle& operator=(const TargetHandle& other) { handle = other.handle; return *this; }

    uint32_t handle;
};

class TargetSource
{
public:
    TargetHandle Actor_GetActorHandle() throw();
};

class CombatTargetSelectorBase_FUN_1410a2d40
{
public:
    CombatTargetSelectorBase_FUN_1410a2d40(void* owner, uint32_t flags) throw();
    virtual ~CombatTargetSelectorBase_FUN_1410a2d40() throw();

    char pad08[0x30 - 0x8];
};

class CombatTargetSelectorPreferred : public CombatTargetSelectorBase_FUN_1410a2d40
{
public:
    CombatTargetSelectorPreferred(void* owner, TargetSource* source, uint32_t flags);
    virtual ~CombatTargetSelectorPreferred() throw();

    TargetHandle target;    // 0x30
};

CombatTargetSelectorPreferred::CombatTargetSelectorPreferred(void* owner, TargetSource* source, uint32_t flags)
    : CombatTargetSelectorBase_FUN_1410a2d40(owner, flags)
{
    target = source->Actor_GetActorHandle();
}
}   // namespace f4m_1410a3db0

// @f4 0x1410a3df0
// CombatTargetSelectorPreferred::SaveGame   combattargetselector.cpp:593
namespace f4m_1410a3e00 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class PreferredHandleRefObject {
public:
    virtual ~PreferredHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct PreferrededReference {
    uint8_t unk00[0x20];
    PreferredHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct PreferrededReferencePointer {
    PreferrededReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct PreferredRefHandle {
    uint32_t value;

    PreferredRefHandle(const PreferredRefHandle& other) : value(other.value) {}
};

class PreferredSaveBuffer;
bool BSPointerHandleManagerInterface_GetSmartPointer(const PreferredRefHandle& handle, PreferrededReferencePointer& reference) throw();  // looks the handle up
void BGSSaveGameBuffer_SaveFormID(PreferredSaveBuffer* buffer, PreferrededReference* reference, int unk) throw();      // writes a reference
void AITimer_SaveGame(void* value, PreferredSaveBuffer* buffer);  // saves the member at +0x28
// src: RTTI (.?AVCombatTargetSelectorPreferred@@, a CombatTargetSelector); fields from this function
struct PreferredSaveView {
    uint8_t unk00[0x28];
    uint8_t unk28[8];             // 28
    PreferredRefHandle preferred; // 30
};

void CombatTargetSelector_SaveGame(PreferredSaveView* selector, PreferredSaveBuffer* buffer);  // the base selector's save

// src: RTTI (slot 3 of CombatTargetSelectorPreferred's vtable); the function's name is not known. Saves the base
// selector, the member at +0x28, then the preferred target (looked up from its handle).
void CombatTargetSelectorPreferred_SaveGame(PreferredSaveView* object, PreferredSaveBuffer* buffer)
{
    CombatTargetSelector_SaveGame(object, buffer);
    AITimer_SaveGame(object->unk28, buffer);
    PreferrededReferencePointer target;
    target.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(PreferredRefHandle(object->preferred), target);
    PreferrededReference* reference = target.object;
    BGSSaveGameBuffer_SaveFormID(buffer, reference, 0);
    // the NiPointer's release
    if (reference) {
        PreferredHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace f4m_1410a3e00

// @f4 0x1410a3e80
// CombatTargetSelectorPreferred::LoadGame   combattargetselector.cpp:602
namespace f4m_1410a3e90 {
class SelectorLoadBuffer;
void BGSLoadGameBuffer_LoadFormID(SelectorLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(SelectorLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void CombatFlagsT_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x20
void AITimer_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x28

// src: RTTI (.?AVCombatTargetSelectorPreferred@@, a CombatTargetSelector); fields from this function
struct TargetSelectorPreferredLoadView {
    void* vtable;
    void* unk08;
    void* unk10;          // 10 (cleared before loading)
    uint32_t unk18;       // 18 (a form ID)
    uint32_t unk1C;       // 1C
    uint8_t unk20[8];     // 20
    uint8_t unk28[8];     // 28
    uint32_t unk30;       // 30 (a form ID)
};

void CombatObjectT_LoadGame(TargetSelectorPreferredLoadView* selector, SelectorLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatTargetSelectorPreferred's vtable); the function's name is not known. Loads the base object,
// clears +0x10, then reads the form ID at +0x18, the value at +0x1C, the members at +0x20 and +0x28 and the form ID
// at +0x30.
void CombatTargetSelectorPreferred_LoadGame(TargetSelectorPreferredLoadView* selector, SelectorLoadBuffer* buffer)
{
    CombatObjectT_LoadGame(selector, buffer);
    selector->unk10 = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &selector->unk18);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &selector->unk1C, 4, 4);
    CombatFlagsT_LoadGame(selector->unk20, buffer);
    AITimer_LoadGame(selector->unk28, buffer);
    BGSLoadGameBuffer_LoadFormID(buffer, &selector->unk30);
}
}   // namespace f4m_1410a3e90

// @f4 0x1410a3f00
// CombatTargetSelectorPreferred::GetObjectType   combattargetselector.cpp:108
namespace f4m_1410a3f10 {
extern uint32_t DAT_145ad8724, DAT_145ad8720;
extern const char DAT_142d65058[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorPreferred; caches the registered type ID.
uint32_t CombatTargetSelectorPreferred_GetObjectType() {
    if (!(DAT_145ad8724 & 1)) {
        DAT_145ad8724 |= 1;
        return DAT_145ad8720 = CombatObjectBase_GenerateClassType(DAT_142d65058);
    }
    return DAT_145ad8720;
}
}   // namespace f4m_1410a3f10

// @f4 0x1410a3f40
// CombatTargetSelectorPreferred::CalculateTargetScore   combattargetselector.cpp:581
namespace f4m_1410a3f50 {
extern const float DAT_142c4b1f4;
extern const float DAT_143725430;

struct Object_1410a3f50;
float CombatTargetSelectorStandard_CalculateTargetScore(Object_1410a3f50* object, void* a, const uint32_t* id);

struct Object_1410a3f50
{
    float CombatTargetSelectorPreferred_CalculateTargetScore(void* a, const uint32_t* id);

    uint8_t  unk00[0x30];
    uint32_t id; // 0x30
};

// The base value, with a bonus when it is positive enough and the id is this object's.
float Object_1410a3f50::CombatTargetSelectorPreferred_CalculateTargetScore(void* a, const uint32_t* other)
{
    float value = CombatTargetSelectorStandard_CalculateTargetScore(this, a, other);
    if (value > DAT_142c4b1f4 && *other == id)
    {
        value += DAT_143725430;
    }
    return value;
}
}   // namespace f4m_1410a3f50

// @f4 0x1410a3f80
// CombatTargetSelectorFixed::CombatTargetSelectorFixed   combattargetselector.cpp:626
namespace f4m_1410a3f90 {
// src: RTTI (global reference-count tally and class vtables in the executable)
extern volatile long NiRefObject_ms_uiObjects;
extern char DAT_142c4cc38[];   // NiRefObject
extern char DAT_142d64f18[];   // CombatTargetSelector
extern char DAT_142d65088[];   // CombatTargetSelectorFixed

void CombatController_AddTargetSelector(void* container, void* item);
int* Actor_GetActorHandle(void* arg, int* out);

// CombatTargetSelectorFixed: only the fields touched by construction are modelled.  src: RTTI
struct CombatTargetSelectorFixed {
    void* vftable;             // 0x00
    volatile long refCount;    // 0x08
    void* volatile owner;      // 0x10
    volatile int value;        // 0x18
    volatile int fixedIndex;   // 0x1c
    volatile int field20;      // 0x20

    CombatTargetSelectorFixed(void* o, void* arg3, int idx);
};

CombatTargetSelectorFixed::CombatTargetSelectorFixed(void* o, void* arg3, int idx)
{
    int zero = 0;
    void** vt = &this->vftable;
    *vt = DAT_142c4cc38;
    this->refCount = zero;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    this->owner = o;
    vt = &this->vftable;
    *vt = DAT_142d64f18;
    this->value = zero;
    this->fixedIndex = idx;
    this->field20 = 1;
    CombatController_AddTargetSelector(this->owner, this);
    int initialValue;
    this->vftable = DAT_142d65088;
    int* result = Actor_GetActorHandle(arg3, &initialValue);
    this->value = *result;
}
}   // namespace f4m_1410a3f90

// @f4 0x1410a4000
// CombatTargetSelectorFixed::Update   combattargetselector.cpp:632
namespace f4m_1410a4010 {
class Actor;
class CombatGroup;
class CombatTargetSelectorFixed;
class CombatGroup {
public:
    bool CheckTargetValid(Actor *) const;
};
class CombatTargetSelectorFixed {
public:
    virtual void Update();
};

bool BSPointerHandleManagerInterface_GetSmartPointer(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

inline uint8_t * acc_0x40_0(uint8_t *r) { return *(uint8_t * *)(r + 0x40); }

// src: PC_PDB_2019 0x1410a4010
void CombatTargetSelectorFixed::Update()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    bool v4;
    uint32_t home_8;
    uint8_t *s18 [2];

    home_8 = *(uint32_t *)(self + 0x18);
    s18[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_GetSmartPointer((uint8_t *)&home_8, (uint8_t *)s18);
    v3 = s18[0];
    v4 = ((CombatGroup *)(acc_0x40_0((uint8_t *)(*(int64_t *)(self + 0x10)))))->CheckTargetValid((Actor *)(s18[0]));
    if (!v4) {
        *(uint32_t *)(self + 0x20) = *(uint32_t *)(self + 0x20) | 2;
    }
    if (v3 != (uint8_t *)0x0) {
        DecRefCount(v3 + 0x20);
    }
    return;
}
}   // namespace f4m_1410a4010

// @f4 0x1410a4080
// CombatTargetSelectorFixed::SelectTarget   combattargetselector.cpp:109
namespace f4m_1410a4090 {
struct Out1410a4090 { int value; };

Out1410a4090* CombatTargetSelectorFixed_SelectTarget(void* self, Out1410a4090* out)
{
    out->value = *(int*)((char*)self + 0x18);
    return out;
}
}   // namespace f4m_1410a4090

// @f4 0x1410a4090
// CombatTargetSelectorFixed::GetObjectType   combattargetselector.cpp:110
namespace f4m_1410a40a0 {
extern uint32_t DAT_145ad872c, DAT_145ad8728;
extern const char DAT_142d650d0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorFixed; caches the registered type ID.
uint32_t CombatTargetSelectorFixed_GetObjectType() {
    if (!(DAT_145ad872c & 1)) {
        DAT_145ad872c |= 1;
        return DAT_145ad8728 = CombatObjectBase_GenerateClassType(DAT_142d650d0);
    }
    return DAT_145ad8728;
}
}   // namespace f4m_1410a40a0

// @f4 0x1410a4320
// CombatTargetSelectorRandom::SaveGame   combattargetselector.cpp:715
namespace f4m_1410a4330 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct TargetSelectorSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(TargetSelectorSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void TargetSelectorWrite(TargetSelectorSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVCombatTargetSelectorRandom@@, a CombatTargetSelector); fields from this function
struct TargetSelectorRandomSaveView {
    uint8_t unk00[0x30];
    float unk30;  // 30
    float unk34;  // 34
};

void CombatTargetSelector_SaveGame(TargetSelectorRandomSaveView* selector, TargetSelectorSaveBuffer* buffer);  // the base selector's save

// src: RTTI (slot 3 of CombatTargetSelectorRandom's vtable); the function's name is not known. Saves the base
// selector, then its two floats at +0x30 and +0x34.
void CombatTargetSelectorRandom_SaveGame(TargetSelectorRandomSaveView* selector, TargetSelectorSaveBuffer* buffer)
{
    CombatTargetSelector_SaveGame(selector, buffer);
    TargetSelectorWrite(buffer, selector->unk30);
    TargetSelectorWrite(buffer, selector->unk34);
}
}   // namespace f4m_1410a4330

// @f4 0x1410a43b0
// CombatTargetSelectorRandom::LoadGame   combattargetselector.cpp:724
namespace f4m_1410a43c0 {
class SelectorLoadBuffer;
void BGSLoadGameBuffer_LoadFormID(SelectorLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(SelectorLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void CombatFlagsT_LoadGame(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x20

// src: RTTI (.?AVCombatTargetSelectorRandom@@, a CombatTargetSelector); fields from this function
struct TargetSelectorRandomLoadView {
    void* vtable;
    void* unk08;
    void* unk10;          // 10 (cleared before loading)
    uint32_t unk18;       // 18 (a form ID)
    uint32_t unk1C;       // 1C
    uint8_t unk20[0x10];  // 20
    float unk30;          // 30
    float unk34;          // 34
};

void CombatObjectT_LoadGame(TargetSelectorRandomLoadView* selector, SelectorLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatTargetSelectorRandom's vtable); the function's name is not known. Loads the base object,
// clears +0x10, then reads the form ID at +0x18, the value at +0x1C, the member at +0x20 and the floats at +0x30/+0x34.
void CombatTargetSelectorRandom_LoadGame(TargetSelectorRandomLoadView* selector, SelectorLoadBuffer* buffer)
{
    CombatObjectT_LoadGame(selector, buffer);
    selector->unk10 = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &selector->unk18);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &selector->unk1C, 4, 4);
    CombatFlagsT_LoadGame(selector->unk20, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &selector->unk30, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &selector->unk34, 4, 4);
}
}   // namespace f4m_1410a43c0

// @f4 0x1410a4440
// CombatTargetSelectorRandom::GetObjectType   combattargetselector.cpp:111
namespace f4m_1410a4450 {
extern uint32_t DAT_145ad8734, DAT_145ad8730;
extern const char DAT_142d65140[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorRandom; caches the registered type ID.
uint32_t CombatTargetSelectorRandom_GetObjectType() {
    if (!(DAT_145ad8734 & 1)) {
        DAT_145ad8734 |= 1;
        return DAT_145ad8730 = CombatObjectBase_GenerateClassType(DAT_142d65140);
    }
    return DAT_145ad8730;
}
}   // namespace f4m_1410a4450

// @f4 0x1410a4670
// <lambda_58af1f00d00385fea39eeb1903347e3e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410a4680 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_58af1f00_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410a4680

// @f4 0x1410a46f0
// <lambda_27d590f8ea7da54398196df63b095aca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410a4700 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_27d590f8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410a4700

// @f4 0x1410a4780
// <lambda_92b5e9631c2fa43f5aad29da368d56f7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410a4790 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_92b5e963_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410a4790

// @f4 0x1410a47a0
// <lambda_92b5e9631c2fa43f5aad29da368d56f7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410a47b0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_92b5e963(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410a47b0

// @f4 0x1410a47f0
// <lambda_7c97d870c13b4c315e854c07fd8fbc6a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410a4800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7c97d870_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410a4800

// @f4 0x1410a4840
// <lambda_7c97d870c13b4c315e854c07fd8fbc6a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410a4850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7c97d870(ManagedObject* const& object)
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
}   // namespace f4m_1410a4850

// @f4 0x1410a48b0
// CombatDelegateUtilities::CombatDelegateFactory1<CombatTargetSelectorStandard,void,CombatUnreachableTargetAddedEvent const &>::CreateDelegate<&CombatTargetSelectorStandard::ProcessEvent>   combatdelegate.h:88
namespace f4m_1410a48c0 {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction;
    return apArg1;
}
}   // namespace f4m_1410a48c0

// @f4 0x1410a48e0
// CombatDelegateUtilities::CombatDelegateFactory1<CombatTargetSelectorStandard,void,CombatUnreachableTargetAddedEvent const &>::EvaluateFunction<&CombatTargetSelectorStandard::ProcessEvent>   combatdelegate.h:88
namespace f4m_1410a48f0 {
struct Target_1410a48f0 {
    char pad0[0x18];
    uint32_t id;
    char pad1[0x2c - 0x1c];
    float value;
};

struct Arg_1410a48f0 {
    char pad[8];
    void* key;
};

Target_1410a48f0* CombatPtr_GetObjectA(void* self);
uint32_t* Actor_GetActorHandle(void* key, uint32_t* out);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(void* self, Arg_1410a48f0* arg)
{
    Target_1410a48f0* t = CombatPtr_GetObjectA(self);
    uint32_t tmp;
    if (*Actor_GetActorHandle(arg->key, &tmp) == t->id)
        t->value = -1.0f;
}
}   // namespace f4m_1410a48f0

// @f4 0x1410a4950
// AutoRegisterCombatObject<CombatTargetSelectorFixed>::AutoRegisterCombatObject<CombatTargetSelectorFixed>   combatobject.h:106
namespace f4m_1410a4960 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d652b0;
extern char DAT_142d652f0;
extern unsigned int DAT_145ad8728;
extern unsigned int DAT_145ad872c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ad872c & 1) == 0) {
        DAT_145ad872c |= 1;
        DAT_145ad8728 = CombatObjectBase_GenerateClassType("CombatTargetSelectorFixed");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8728;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d652b0;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d652f0;
    return object;
}
}   // namespace f4m_1410a4960

// @f4 0x1410a4a40
// AutoRegisterCombatObject<CombatTargetSelectorPreferred>::AutoRegisterCombatObject<CombatTargetSelectorPreferred>   combatobject.h:106
namespace f4m_1410a4a50 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d65230;
extern char DAT_142d65270;
extern unsigned int DAT_145ad8720;
extern unsigned int DAT_145ad8724;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_2(Registrant* object)
{
    if ((DAT_145ad8724 & 1) == 0) {
        DAT_145ad8724 |= 1;
        DAT_145ad8720 = CombatObjectBase_GenerateClassType("CombatTargetSelectorPreferred");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8720;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d65230;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d65270;
    return object;
}
}   // namespace f4m_1410a4a50

// @f4 0x1410a4b30
// AutoRegisterCombatObject<CombatTargetSelectorRandom>::AutoRegisterCombatObject<CombatTargetSelectorRandom>   combatobject.h:106
namespace f4m_1410a4b40 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d65330;
extern char DAT_142d65370;
extern unsigned int DAT_145ad8730;
extern unsigned int DAT_145ad8734;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_3(Registrant* object)
{
    if ((DAT_145ad8734 & 1) == 0) {
        DAT_145ad8734 |= 1;
        DAT_145ad8730 = CombatObjectBase_GenerateClassType("CombatTargetSelectorRandom");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8730;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d65330;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d65370;
    return object;
}
}   // namespace f4m_1410a4b40

// @f4 0x1410a4c20
// AutoRegisterCombatObject<CombatTargetSelectorStandard>::AutoRegisterCombatObject<CombatTargetSelectorStandard>   combatobject.h:106
namespace f4m_1410a4c30 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d651b0;
extern char DAT_142d651f0;
extern unsigned int DAT_145ad8718;
extern unsigned int DAT_145ad871c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_4(Registrant* object)
{
    if ((DAT_145ad871c & 1) == 0) {
        DAT_145ad871c |= 1;
        DAT_145ad8718 = CombatObjectBase_GenerateClassType("CombatTargetSelectorStandard");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8718;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d651b0;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d651f0;
    return object;
}
}   // namespace f4m_1410a4c30

// @f4 0x1410a4d10
// AutoRegisterCreator<CombatTargetSelectorFixed,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatTargetSelectorFixed,BSTCreateFactoryManager<unsigned int,CombatObj   bstcreatefactory.h:124
namespace f4m_1410a4d20 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorFixed;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410a4d20

// @f4 0x1410a4d60
// AutoRegisterCreator<CombatTargetSelectorPreferred,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatTargetSelectorPreferred,BSTCreateFactoryManager<unsigned int,C   bstcreatefactory.h:124
namespace f4m_1410a4d70 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d65230[];
extern const void* const DAT_142d65250[];

struct FixedString1410a4d70 {
    const char* data;
};

struct FactoryManager1410a4d70 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1410a4d70* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString1410a4d70& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410a4d70 {
    const void* const* vftable;

    AutoRegisterCreator1410a4d70* AutoRegisterCreator_ctor(const FixedString1410a4d70& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410a4d70* AutoRegisterCreator1410a4d70::AutoRegisterCreator_ctor(const FixedString1410a4d70& name)
{
    vftable = DAT_142d65230;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d65250;
    return this;
}
}   // namespace f4m_1410a4d70

// @f4 0x1410a4db0
// AutoRegisterCreator<CombatTargetSelectorRandom,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatTargetSelectorRandom,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_1410a4dc0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorRandom;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410a4dc0

// @f4 0x1410a4e00
// AutoRegisterCreator<CombatTargetSelectorStandard,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatTargetSelectorStandard,BSTCreateFactoryManager<unsigned int,Com   bstcreatefactory.h:124
namespace f4m_1410a4e10 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d651b0[];
extern const void* const DAT_142d651d0[];

struct FixedString1410a4e10 {
    const char* data;
};

struct FactoryManager1410a4e10 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1410a4e10* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString1410a4e10& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410a4e10 {
    const void* const* vftable;

    AutoRegisterCreator1410a4e10* AutoRegisterCreator_ctor_2(const FixedString1410a4e10& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410a4e10* AutoRegisterCreator1410a4e10::AutoRegisterCreator_ctor_2(const FixedString1410a4e10& name)
{
    vftable = DAT_142d651b0;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d651d0;
    return this;
}
}   // namespace f4m_1410a4e10

// @f4 0x1410a4e50
// AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelect   bstfactory.h:205
namespace f4m_1410a4e60 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorFixed;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1410a4e60

// @f4 0x1410a4ea0
// AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatTargetSe   bstfactory.h:205
namespace f4m_1410a4eb0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>,
// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const DAT_142d65230;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, ...>
// (constructor): registers the factory under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatTargetSelectorPreferred(const void** factory, const unsigned int& key)
{
    *factory = &DAT_142d65230;
    const void* self = factory;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return factory;
}
}   // namespace f4m_1410a4eb0

// @f4 0x1410a4ef0
// AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelec   bstfactory.h:205
namespace f4m_1410a4f00 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d65330[];

struct Key1410a4f00 {
    const void* data;
};

struct FactoryManager1410a4f00 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1410a4f00* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl(void* factories, const Key1410a4f00& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1410a4f00 {
    const void* const* vftable;

    AutoRegisterFactory1410a4f00* AutoRegisterFactory_ctor(const Key1410a4f00& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1410a4f00* AutoRegisterFactory1410a4f00::AutoRegisterFactory_ctor(const Key1410a4f00& key)
{
    vftable = DAT_142d65330;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_1410a4f00

// @f4 0x1410a4f40
// AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatTargetSel   bstfactory.h:205
namespace f4m_1410a4f50 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1410a4f50

// @f4 0x1410a4fd0
// CombatDelegate<void __cdecl(CombatUnreachableTargetAddedEvent const &)>::CombatDelegate<void __cdecl(CombatUnreachableTargetAddedEvent const &)>   combatdelegate.h:87
namespace f4m_1410a4fe0 {
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace f4m_1410a4fe0

// @f4 0x1410a5470
// CombatTargetSelectorFixed::~CombatTargetSelectorFixed
namespace f4m_1410a5480 {
extern unsigned char DAT_142d64f18[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

struct SelectorData
{
    void* unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
};

void CombatTargetSelectorFixed_dtor(SelectorData* object)
{
    object->unknown000 = DAT_142d64f18;
    void* source = object->unknown010;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace f4m_1410a5480

// @f4 0x1410a54b0
// CombatTargetSelectorPreferred::~CombatTargetSelectorPreferred
namespace f4m_1410a54c0 {
extern "C" void* DAT_142d64f88;
extern "C" void* DAT_142d64f18;
extern "C" int CombatEventT_uiEventID;
extern "C" void CombatPtr_ctor(void* self, void* obj);
extern "C" void CombatEventSource_Unregister(void* self, int a, void* b);
extern "C" void CombatController_RemoveTargetSelector(void* self, void* obj);
extern "C" void CombatObjectBase_dtor(void* self);

struct CombatTargetSelectorStandard_1410a2de0 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void CombatTargetSelectorPreferred_dtor(CombatTargetSelectorStandard_1410a2de0* self)
{
    self->vtable = &DAT_142d64f88;
    if (self->unk10 != nullptr) {
        uint8_t local[16];
        CombatPtr_ctor(local, self);
        CombatEventSource_Unregister(self->unk10, CombatEventT_uiEventID, local);
    }
    void* p = self->unk10;
    self->vtable = &DAT_142d64f18;
    if (p != nullptr) {
        CombatController_RemoveTargetSelector(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_1410a54c0

// @f4 0x1410a5520
// CombatTargetSelectorRandom::~CombatTargetSelectorRandom
namespace f4m_1410a5530 {
extern unsigned char DAT_142d64f18[];

void CombatController_RemoveTargetSelector(void* object, void* selector);
void CombatObjectBase_dtor(void* object);

struct SelectorData
{
    void* unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
};

void CombatTargetSelectorRandom_dtor(SelectorData* object)
{
    object->unknown000 = DAT_142d64f18;
    void* source = object->unknown010;
    if (source != NULL)
        CombatController_RemoveTargetSelector(source, object);
    CombatObjectBase_dtor(object);
}
}   // namespace f4m_1410a5530

// @f4 0x1410a5560
// AutoRegisterCombatObject<CombatTargetSelectorFixed>::`scalar deleting destructor'
namespace f4m_1410a5570 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorFixed@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorFixed@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorFixed> : public AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorFixed>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorFixed>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorFixed>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5570

// @f4 0x1410a55b0
// AutoRegisterCombatObject<CombatTargetSelectorPreferred>::`scalar deleting destructor'
namespace f4m_1410a55c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorPreferred@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorPreferred@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorPreferred> : public AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorPreferred>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorPreferred>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorPreferred>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a55c0

// @f4 0x1410a5600
// AutoRegisterCombatObject<CombatTargetSelectorRandom>::`scalar deleting destructor'
namespace f4m_1410a5610 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorRandom@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorRandom@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorRandom> : public AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorRandom>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorRandom>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorRandom>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5610

// @f4 0x1410a5650
// AutoRegisterCombatObject<CombatTargetSelectorStandard>::`scalar deleting destructor'
namespace f4m_1410a5660 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetSelectorStandard@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetSelectorStandard> : public AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetSelectorStandard>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetSelectorStandard>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetSelectorStandard>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5660

// @f4 0x1410a56a0
// AutoRegisterCreator<CombatTargetSelectorFixed,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410a56b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorFixed@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a56b0

// @f4 0x1410a56f0
// AutoRegisterCreator<CombatTargetSelectorPreferred,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410a5700 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorPreferred@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5700

// @f4 0x1410a5740
// AutoRegisterCreator<CombatTargetSelectorRandom,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410a5750 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Creator base for CombatObjectBase factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace f4m_1410a5750

// @f4 0x1410a5790
// AutoRegisterCreator<CombatTargetSelectorStandard,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410a57a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetSelectorStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a57a0

// @f4 0x1410a57e0
// AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410a57f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a57f0

// @f4 0x1410a5830
// AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410a5840 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5840

// @f4 0x1410a5880
// AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410a5890 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5890

// @f4 0x1410a58d0
// AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410a58e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a58e0

// @f4 0x1410a5920
// BSTDerivedCreator<CombatTargetSelectorFixed,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410a5930 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorFixed@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5930

// @f4 0x1410a5970
// BSTDerivedCreator<CombatTargetSelectorPreferred,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410a5980 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorPreferred;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorPreferred@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5980

// @f4 0x1410a59c0
// BSTDerivedCreator<CombatTargetSelectorRandom,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410a59d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorRandom;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorRandom@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a59d0

// @f4 0x1410a5a10
// BSTDerivedCreator<CombatTargetSelectorStandard,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410a5a20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetSelectorStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetSelectorStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410a5a20

// @f4 0x1410a5a60
// CombatTargetSelector::`scalar deleting destructor'
namespace f4m_1410a5a70 {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelector_scalar_deleting_destructor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, selector, 0);
    }
    return selector;
}
}   // namespace f4m_1410a5a70

// @f4 0x1410a5ae0
// CombatTargetSelectorFixed::`scalar deleting destructor'
namespace f4m_1410a5af0 {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelectorFixed_scalar_deleting_destructor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, selector, 0);
    }
    return selector;
}
}   // namespace f4m_1410a5af0

// @f4 0x1410a5b60
// CombatTargetSelectorPreferred::`scalar deleting destructor'
namespace f4m_1410a5b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern int CombatEventT_uiEventID;
extern unsigned char DAT_142d64f18[];
extern unsigned char DAT_142d64f88[];
extern unsigned char DAT_1438cc980[];
void* CombatEventSource_Unregister(void*, int, void*);
void* CombatController_RemoveTargetSelector(void*, Object*);
void* CombatPtr_ctor(void*, Object*);
void* CombatObjectBase_dtor(Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* CombatTargetSelectorPreferred_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    unsigned char tmp[16];
    apArg1->m0 = DAT_142d64f88;
    if (apArg1->m10 != 0)
    {
        CombatPtr_ctor(tmp, apArg1);
        CombatEventSource_Unregister(apArg1->m10, CombatEventT_uiEventID, tmp);
    }
    void* value3 = apArg1->m10;
    apArg1->m0 = DAT_142d64f18;
    if (value3 != 0)
    {
        CombatController_RemoveTargetSelector(value3, apArg1);
    }
    CombatObjectBase_dtor(apArg1);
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
}   // namespace f4m_1410a5b70

// @f4 0x1410a5c10
// CombatTargetSelectorRandom::`scalar deleting destructor'
namespace f4m_1410a5c20 {
class CombatTargetSelector;
struct CombatTargetSelectorOwner;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();
void CombatController_RemoveTargetSelector(CombatTargetSelectorOwner* owner, CombatTargetSelector* selector) throw();  // detaches the selector
void CombatObjectBase_dtor(CombatTargetSelector* selector) throw();                                   // base destructor

// src: RTTI
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector()
    {
        if (owner) {
            CombatController_RemoveTargetSelector(owner, this);
        }
        CombatObjectBase_dtor(this);
    }

    void* unk08;
    CombatTargetSelectorOwner* owner;
};

// src: RTTI (CombatTargetSelector, virtual function slot 0: scalar deleting destructor)
CombatTargetSelector* CombatTargetSelectorRandom_scalar_deleting_destructor(CombatTargetSelector* selector, uint32_t flags)
{
    selector->CombatTargetSelector::~CombatTargetSelector();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, selector, 0);
    }
    return selector;
}
}   // namespace f4m_1410a5c20

// @f4 0x1410a5c90
// CombatTargetSelectorStandard::`scalar deleting destructor'
namespace f4m_1410a5ca0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t CombatEventT_uiEventID;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Handle_1410a5ca0
{
    void* data[2];
};

void CombatPtr_ctor(Handle_1410a5ca0* out, void* owner) throw();
void CombatEventSource_Unregister(void* target, uint32_t id, Handle_1410a5ca0* handle) throw();
void CombatController_RemoveTargetSelector(void* target, void* owner) throw();

class CombatTargetSelectorBase_FUN_14108a530
{
public:
    virtual ~CombatTargetSelectorBase_FUN_14108a530() throw();
};

class CombatTargetSelector : public CombatTargetSelectorBase_FUN_14108a530
{
public:
    virtual ~CombatTargetSelector() throw()
    {
        if (target)
            CombatController_RemoveTargetSelector(target, this);
    }

    char pad08[8];
    void* target;       // 0x10
};

class CombatTargetSelectorStandard : public CombatTargetSelector
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    virtual ~CombatTargetSelectorStandard() throw()
    {
        if (target)
        {
            Handle_1410a5ca0 handle;
            CombatPtr_ctor(&handle, this);
            CombatEventSource_Unregister(target, CombatEventT_uiEventID, &handle);
        }
    }

    void* CombatTargetSelectorStandard_scalar_deleting_destructor(uint32_t flags);
};

void* CombatTargetSelectorStandard::CombatTargetSelectorStandard_scalar_deleting_destructor(uint32_t flags)
{
    this->CombatTargetSelectorStandard::~CombatTargetSelectorStandard();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1410a5ca0

// @f4 0x1410a5d40
// CombatTargetSelector::ClearCombatController   combattargetselector.h:65
namespace f4m_1410a5d50 {
struct Self1410a5d50 {
    void* f0;
    void* f1;
    void* value;
};

void CombatTargetSelector_ClearCombatController(Self1410a5d50* self)
{
    self->value = nullptr;
}
}   // namespace f4m_1410a5d50

// @f4 0x1410a5d50
// BSTDerivedCreator<CombatTargetSelectorFixed,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410a5d60 {
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a3, bool a4);
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_142c4cc38[];
extern "C" uint8_t DAT_142d65088[];
extern "C" long NiRefObject_ms_uiObjects;

// src: reasoned name — a reference-counted combat object.
struct Obj
{
    void* m_pVtable;       // 0x00
    uint32_t m_uRefCount;  // 0x08
    uint8_t m_auGap0c[0xc];
    uint32_t m_uField18;   // 0x18
    uint8_t m_auGap1c[4];
    uint32_t m_uField20;   // 0x20
};

// src: reasoned name — creates a combat target selector.
Obj* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    Obj* object = (Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, false);
    if (object)
    {
        object->m_pVtable = DAT_142c4cc38;
        object->m_uRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->m_uField18 = 0;
        object->m_uField20 = 0;
        object->m_pVtable = DAT_142d65088;
    }
    else
    {
        object = NULL;
    }
    return object;
}
}   // namespace f4m_1410a5d60

// @f4 0x1410a5dc0
// BSTDerivedCreator<CombatTargetSelectorPreferred,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410a5dd0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

class AITimer {
    float startTime, targetTime;
public:
    AITimer() : startTime(-FLT_MAX), targetTime(-FLT_MAX) {}
};

class CombatController;
class ActorHandle {
    unsigned handle;
public:
    ActorHandle() : handle(0) {}
};

class CombatTargetSelector : public CombatObject {
    CombatController* controller;
    ActorHandle targetHandle;
    float targetScore;
    unsigned flags;
public:
    CombatTargetSelector() : flags(0) {}
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
    AITimer timer;
};

class CombatTargetSelectorPreferred : public CombatTargetSelectorStandard {
    ActorHandle preferredTargetHandle;
public:
    virtual ~CombatTargetSelectorPreferred();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1410a5dd0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::Create() const;
}   // namespace f4m_1410a5dd0

// @f4 0x1410a5e40
// BSTDerivedCreator<CombatTargetSelectorRandom,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410a5e50 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject {
public:
    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    volatile long refCount;
};

class __declspec(novtable) CombatTargetSelector : public NiRefObject {
public:
    CombatTargetSelector() : unk18(0), unk20(0) {}

    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct SelectorTimes {
    SelectorTimes() : lastTime(-FLT_MAX), nextTime(-FLT_MAX) {}

    float lastTime;
    float nextTime;
};

// src: RTTI
class CombatTargetSelectorRandom : public CombatTargetSelector {
public:
    CombatTargetSelectorRandom() : minInterval(0.1f), chance(0.5f) {}
    virtual ~CombatTargetSelectorRandom();

    SelectorTimes times;
    float minInterval;
    float chance;
};

// Creates a random target selector.
CombatTargetSelector* BSTDerivedCreator_Create_2() {
    return new CombatTargetSelectorRandom();
}
}   // namespace f4m_1410a5e50

// @f4 0x1410a5ed0
// BSTDerivedCreator<CombatTargetSelectorStandard,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410a5ee0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

extern volatile long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    __forceinline NiRefObject() : refCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t refCount;
};

struct FloatRange {
    __forceinline FloatRange() : minimum(-3.402823466e+38f), maximum(-3.402823466e+38f) {}

    float minimum;
    float maximum;
};

class __declspec(novtable) CombatTargetSelector : public NiRefObject {
public:
    __forceinline CombatTargetSelector() : unk18(0), unk20(0) {}

    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
public:
    __forceinline CombatTargetSelectorStandard() {}
    virtual ~CombatTargetSelectorStandard();

    FloatRange range;
};

// Allocates a new CombatTargetSelectorStandard.
CombatTargetSelectorStandard* BSTDerivedCreator_Create_3() {
    return new CombatTargetSelectorStandard();
}
}   // namespace f4m_1410a5ee0

// @f4 0x1410a5f50
// BSTDerivedCreator<CombatTargetSelectorFixed,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410a5f60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410a5f60
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5f70
// BSTDerivedCreator<CombatTargetSelectorPreferred,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410a5f80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410a5f80
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5f90
// BSTDerivedCreator<CombatTargetSelectorRandom,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410a5fa0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410a5fa0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5fb0
// BSTDerivedCreator<CombatTargetSelectorStandard,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410a5fc0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_4(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410a5fc0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410a5fd0
// CombatTargetSelector::Disable   combattargetselector.h:61
namespace f4m_1410a5fe0 {
// Object whose flag word lives at offset 0x20; earlier fields are not known yet.
struct Unk1410a5fe0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t flags;  // 20
};

// Sets bit 1 of the object's flag word.
void CombatTargetSelector_Disable(Unk1410a5fe0* obj) {
    obj->flags |= 2;
}
}   // namespace f4m_1410a5fe0

// @f4 0x1410a5fe0
// CombatTargetSelector::GetClassType   combattargetselector.h:79
namespace f4m_1410a5ff0 {
extern uint32_t DAT_145ad8714, DAT_145ad8710;
extern const char DAT_142d64f60[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelector; caches the registered type ID.
uint32_t CombatTargetSelector_GetClassType() {
    if (!(DAT_145ad8714 & 1)) {
        DAT_145ad8714 |= 1;
        return DAT_145ad8710 = CombatObjectBase_GenerateClassType(DAT_142d64f60);
    }
    return DAT_145ad8710;
}
}   // namespace f4m_1410a5ff0

// @f4 0x1410a6020
// CombatTargetSelectorFixed::GetClassType   combattargetselector.h:159
namespace f4m_1410a6030 {
extern uint32_t DAT_145ad872c, DAT_145ad8728;
extern const char DAT_142d650d0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorFixed; caches the registered type ID.
uint32_t CombatTargetSelectorFixed_GetClassType() {
    if (!(DAT_145ad872c & 1)) {
        DAT_145ad872c |= 1;
        return DAT_145ad8728 = CombatObjectBase_GenerateClassType(DAT_142d650d0);
    }
    return DAT_145ad8728;
}
}   // namespace f4m_1410a6030

// @f4 0x1410a6060
// CombatTargetSelectorPreferred::GetClassType   combattargetselector.h:137
namespace f4m_1410a6070 {
extern uint32_t DAT_145ad8724, DAT_145ad8720;
extern const char DAT_142d65058[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorPreferred; caches the registered type ID.
uint32_t CombatTargetSelectorPreferred_GetClassType() {
    if (!(DAT_145ad8724 & 1)) {
        DAT_145ad8724 |= 1;
        return DAT_145ad8720 = CombatObjectBase_GenerateClassType(DAT_142d65058);
    }
    return DAT_145ad8720;
}
}   // namespace f4m_1410a6070

// @f4 0x1410a60a0
// CombatTargetSelectorRandom::GetClassType   combattargetselector.h:181
namespace f4m_1410a60b0 {
extern uint32_t DAT_145ad8734, DAT_145ad8730;
extern const char DAT_142d65140[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorRandom; caches the registered type ID.
uint32_t CombatTargetSelectorRandom_GetClassType() {
    if (!(DAT_145ad8734 & 1)) {
        DAT_145ad8734 |= 1;
        return DAT_145ad8730 = CombatObjectBase_GenerateClassType(DAT_142d65140);
    }
    return DAT_145ad8730;
}
}   // namespace f4m_1410a60b0

// @f4 0x1410a60e0
// CombatTargetSelectorStandard::GetClassType   combattargetselector.h:111
namespace f4m_1410a60f0 {
extern uint32_t DAT_145ad871c, DAT_145ad8718;
extern const char DAT_142d64fd8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetSelectorStandard; caches the registered type ID.
uint32_t CombatTargetSelectorStandard_GetClassType() {
    if (!(DAT_145ad871c & 1)) {
        DAT_145ad871c |= 1;
        return DAT_145ad8718 = CombatObjectBase_GenerateClassType(DAT_142d64fd8);
    }
    return DAT_145ad8718;
}
}   // namespace f4m_1410a60f0

// @f4 0x1410a6120
// CombatGroup::GetMemberTotalHealth   combatgroup.h:466
namespace f4m_1410a6130 {
struct Object;

struct Object
{
	char pad00[0x80];
	float f80;
};

void CombatGroup_UpdateCombatStrength();

float CombatGroup_GetMemberTotalHealth(Object* apThis)
{
	CombatGroup_UpdateCombatStrength();
	return apThis->f80;
}
}   // namespace f4m_1410a6130

// @f4 0x1410a6140
// CombatGroup::GetTargetWeightedDPS   combatgroup.h:470
namespace f4m_1410a6150 {
struct Object;

struct Object
{
	char pad00[0x90];
	float f90;
};

void CombatGroup_UpdateCombatStrength();

float CombatGroup_GetTargetWeightedDPS(Object* apThis)
{
	CombatGroup_UpdateCombatStrength();
	return apThis->f90;
}
}   // namespace f4m_1410a6150

// @f4 0x142abad10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abad20 {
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
}   // namespace f4m_142abad20

// @f4 0x142abad40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abad50 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abad50

// @f4 0x142abad50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abad60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abad60

// @f4 0x142abad60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abad70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abad70

// @f4 0x142abad70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abad80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abad80

// @f4 0x142abad80
// `dynamic initializer for 'CombatEventT<CombatUnreachableTargetAddedEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142abad90 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t CombatEventT_uiEventID;

extern "C" uint32_t init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abad90

// @f4 0x142abada0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abadb0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abadb0

// @f4 0x142abadc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abadd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abadd0

// @f4 0x142abade0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142abadf0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142abadf0

// @f4 0x142abae00
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142abae10 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142abae10

// @f4 0x142abae20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abae30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abae30

// @f4 0x142abae90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abaea0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abaea0

// @f4 0x142abaeb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abaec0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abaec0

// @f4 0x142abaed0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abaee0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abaee0

// @f4 0x142abaef0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abaf00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abaf00

// @f4 0x142abaf10
// `anonymous namespace'::`dynamic initializer for 'registerCombatTargetSelectorFixed''   combattargetselector.cpp:95
namespace f4m_142abaf20 {
struct GlobalObject;
extern GlobalObject DAT_145ad86d0;
void AutoRegisterCombatObject_ctor(GlobalObject* object);
void destroy_registerCombatTargetSelectorFixed();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorFixed()
{
    AutoRegisterCombatObject_ctor(&DAT_145ad86d0);
    return atexit_f(destroy_registerCombatTargetSelectorFixed);
}
}   // namespace f4m_142abaf20

// @f4 0x142abaf30
// `anonymous namespace'::`dynamic initializer for 'registerCombatTargetSelectorPreferred''   combattargetselector.cpp:94
namespace f4m_142abaf40 {
struct GlobalObject;
extern GlobalObject DAT_145ad86c8;
void AutoRegisterCombatObject_ctor_2(GlobalObject* object);
void destroy_registerCombatTargetSelectorPreferred();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorPreferred()
{
    AutoRegisterCombatObject_ctor_2(&DAT_145ad86c8);
    return atexit_f(destroy_registerCombatTargetSelectorPreferred);
}
}   // namespace f4m_142abaf40

// @f4 0x142abaf50
// `anonymous namespace'::`dynamic initializer for 'registerCombatTargetSelectorRandom''   combattargetselector.cpp:96
namespace f4m_142abaf60 {
struct GlobalObject;
extern GlobalObject DAT_145ad86d8;
void AutoRegisterCombatObject_ctor_3(GlobalObject* object);
void destroy_registerCombatTargetSelectorRandom();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorRandom()
{
    AutoRegisterCombatObject_ctor_3(&DAT_145ad86d8);
    return atexit_f(destroy_registerCombatTargetSelectorRandom);
}
}   // namespace f4m_142abaf60

// @f4 0x142abaf70
// `anonymous namespace'::`dynamic initializer for 'registerCombatTargetSelectorStandard''   combattargetselector.cpp:93
namespace f4m_142abaf80 {
struct GlobalObject;
extern GlobalObject DAT_145ad86c0;
void AutoRegisterCombatObject_ctor_4(GlobalObject* object);
void destroy_registerCombatTargetSelectorStandard();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetSelectorStandard()
{
    AutoRegisterCombatObject_ctor_4(&DAT_145ad86c0);
    return atexit_f(destroy_registerCombatTargetSelectorStandard);
}
}   // namespace f4m_142abaf80

// @f4 0x142abaf90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abafa0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8704;
extern float DAT_145ad8708;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8704 = fBS2HkScaleSC_f;
	DAT_145ad8708 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abafa0

// @f4 0x142abafc0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abafd0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad86f4;
extern float DAT_145ad86f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad86f4 = fHk2BSScaleSC;
	DAT_145ad86f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142abafd0

// @f4 0x142beade0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beadf0 {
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
void DestroyNiPtrArray_142beadf0() {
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
}   // namespace f4m_142beadf0

// @f4 0x142beae40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beae50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beae50

// @f4 0x142beae50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beae60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beae60

// @f4 0x142beae60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beae70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beae70

// @f4 0x142beaeb0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatTargetSelectorFixed''
namespace f4m_142beaec0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad86d0;

void destroy_registerCombatTargetSelectorFixed()
{
    DAT_145ad86d0 = &DAT_142d096b8;
}
}   // namespace f4m_142beaec0

// @f4 0x142beaec0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatTargetSelectorPreferred''
namespace f4m_142beaed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad86c8;

void destroy_registerCombatTargetSelectorPreferred()
{
    DAT_145ad86c8 = &DAT_142d096b8;
}
}   // namespace f4m_142beaed0

// @f4 0x142beaed0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatTargetSelectorRandom''
namespace f4m_142beaee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad86d8;

void destroy_registerCombatTargetSelectorRandom()
{
    DAT_145ad86d8 = &DAT_142d096b8;
}
}   // namespace f4m_142beaee0

// @f4 0x142beaee0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatTargetSelectorStandard''
namespace f4m_142beaef0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad86c0;

void destroy_registerCombatTargetSelectorStandard()
{
    DAT_145ad86c0 = &DAT_142d096b8;
}
}   // namespace f4m_142beaef0
