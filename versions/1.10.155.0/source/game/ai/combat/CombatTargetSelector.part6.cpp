#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "NiPoint3.h"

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
