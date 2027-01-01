#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <atomic>
#include <type_traits>

// @f4 0x1409bbcd0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1409bbce0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1409bbce0

// @f4 0x1409bbcf0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1409bbd00 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1409bbd00

// @f4 0x1409bbd30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1409bbd40 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1409bbd40

// @f4 0x1409bbd40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409bbd50 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409bbd50

// @f4 0x1409bbd90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409bbda0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409bbda0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409bbda0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409bbda0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409bbda0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1409bbda0** item)
{
    EntryManager1409bbda0* manager = DAT_1458cd0a0;
    Entry1409bbda0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409bbda0

// @f4 0x1409bbde0
// CombatViewController::CombatViewController   combatviewcontroller.cpp:62
namespace f4m_1409bbdf0 {
void CombatController_AddViewController(void* target, void* controller);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual void Slot0();

    uint32_t refCount;
};

struct CombatZero {
    CombatZero()
    {
        value = 0;
    }

    int value;
};

class CombatViewController : public NiRefObject {
public:
    CombatViewController(void* target, int mode);

    virtual void Slot1();

    char unknown10[0x10];
    void* target;
    int mode;
    CombatZero unknown2C;
};

// src: RTTI
CombatViewController::CombatViewController(void* target, int mode) : target(target), mode(mode)
{
    CombatController_AddViewController(this->target, this);
}
}   // namespace f4m_1409bbdf0

// @f4 0x1409bbe30
// CombatViewController::~CombatViewController   combatviewcontroller.cpp:68
namespace f4m_1409bbe40 {
extern "C" void* DAT_142d10448;
extern "C" void CombatController_RemoveViewController(void* self, void* owner);
extern "C" void CombatObjectBase_dtor(void* self);

struct CombatViewController_1409bbe40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void CombatViewController_dtor(CombatViewController_1409bbe40* self)
{
    self->vtable = &DAT_142d10448;
    void* p = self->unk20;
    if (p != nullptr) {
        CombatController_RemoveViewController(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_1409bbe40

// @f4 0x1409bbe70
// CombatViewController::Update   combatviewcontroller.cpp:52
namespace f4m_1409bbe80 {
// Does nothing (an empty override or callback).
void CombatViewController_Update()
{
}
}   // namespace f4m_1409bbe80

// @f4 0x1409bbe80
// CombatViewController::SetView   combatviewcontroller.cpp:76
namespace f4m_1409bbe90 {
struct PlacedObject
{
    uint64_t unk00;
    uint64_t unk08;
    NiPoint3 position;    // 0x10
    uint64_t unk1c;
    uint32_t unk24;
    uint32_t dirtyFlags;  // 0x2c
};

// Copies the new position into the object and marks it changed.
void CombatViewController_SetView(PlacedObject* object, const NiPoint3* newPosition)
{
    NiPoint3* destination = &object->position;
    *destination = *newPosition;
    object->dirtyFlags |= 1;
}
}   // namespace f4m_1409bbe90

// @f4 0x1409bbea0
// CombatViewController::ClearView   combatviewcontroller.cpp:84
namespace f4m_1409bbeb0 {
// ClearLowBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void ClearLowBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::ClearLowBit()
{
    m_flags &= 0xfffffffe;
}
}   // namespace f4m_1409bbeb0

// @f4 0x1409bbeb0
// CombatViewController::SaveGame   combatviewcontroller.cpp:91
namespace f4m_1409bbec0 {
extern "C" void CombatObjectT_SaveGame();
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* self, void* src, uint32_t a, uint32_t b, uint32_t c);
extern "C" void CombatFlagsT_SaveGame(void* self, void* writer);

struct Cls_1409bbec0 {
    uint8_t unk00[0x10];
    float unk10;
    float unk14;
    float unk18;
    uint8_t unk1c[0xc];
    uint8_t unk28[4];
    uint8_t unk2c[4];
};

struct Writer_1409bbec0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatViewController_SaveGame(Cls_1409bbec0* self, Writer_1409bbec0* writer)
{
    CombatObjectT_SaveGame();
    uint32_t newSize = writer->size + 0xc;
    float f0 = self->unk10;
    float f1 = self->unk14;
    float f2 = self->unk18;
    if (newSize > writer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    uint8_t* dst = writer->data + writer->size;
    *reinterpret_cast<float*>(dst) = f0;
    *reinterpret_cast<float*>(dst + 4) = f1;
    *reinterpret_cast<float*>(dst + 8) = f2;
    writer->size = newSize;
    BGSSaveGameBuffer_SaveDataEndian(writer, self->unk28, 4, 4, 0);
    CombatFlagsT_SaveGame(self->unk2c, writer);
}
}   // namespace f4m_1409bbec0

// @f4 0x1409bbf70
// CombatViewController::LoadGame   combatviewcontroller.cpp:102
namespace f4m_1409bbf80 {
extern "C" void CombatObjectT_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* dest, uint32_t count, uint32_t itemSize);
extern "C" void CombatFlagsT_LoadGame(void* self, void* src);

struct Cls_1409bbf80 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    void* ptr20;
    uint8_t unk28[4];
    uint8_t unk2c[4];
};

extern "C" void CombatViewController_LoadGame(Cls_1409bbf80* self, void* src)
{
    CombatObjectT_LoadGame(self);
    self->ptr20 = nullptr;
    BGSLoadGameBuffer_LoadDataEndian(src, self->unk10, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(src, self->unk28, 4, 4);
    CombatFlagsT_LoadGame(self->unk2c, src);
}
}   // namespace f4m_1409bbf80

// @f4 0x1409bbfe0
// CombatViewController::FinishLoadGame   combatviewcontroller.cpp:115
namespace f4m_1409bbff0 {
// Does nothing (an empty override or callback).
void CombatViewController_FinishLoadGame()
{
}
}   // namespace f4m_1409bbff0

// @f4 0x1409bbff0
// CombatViewController::GetObjectType   combatviewcontroller.cpp:53
namespace f4m_1409bc000 {
extern uint32_t DAT_145a5d1f4;
extern const char DAT_142d10488[];
extern uint32_t DAT_145a5d1f0;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewController_GetObjectType()
{
    if ((DAT_145a5d1f4 & 1) == 0) {
        DAT_145a5d1f4 |= 1;
        DAT_145a5d1f0 = CombatObjectBase_GenerateClassType(DAT_142d10488);
    }
    return DAT_145a5d1f0;
}
}   // namespace f4m_1409bc000

// @f4 0x1409bc030
// CombatViewControllerStandard::CombatViewControllerStandard   combatviewcontroller.cpp:160
namespace f4m_1409bc040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d10448[];
extern unsigned char DAT_142d104a8[];
void CombatController_AddViewController(void*, void*, int);

void* CombatViewControllerStandard_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m20 = apArg2;
    apArg1->m28 = apArg3;
    (&apArg1->m0)[0] = DAT_142d10448;
    apArg1->m2c = 0;
    CombatController_AddViewController(apArg1->m20, apArg1, apArg3);
    apArg1->m0 = DAT_142d104a8;
    return apArg1;
}
}   // namespace f4m_1409bc040

// @f4 0x1409bc370
// CombatViewControllerStandard::GetObjectType   combatviewcontroller.cpp:54
namespace f4m_1409bc380 {
extern uint32_t DAT_145a5d1fc;
extern const char DAT_142d104e8[];
extern uint32_t DAT_145a5d1f8;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerStandard_GetObjectType()
{
    if ((DAT_145a5d1fc & 1) == 0) {
        DAT_145a5d1fc |= 1;
        DAT_145a5d1f8 = CombatObjectBase_GenerateClassType(DAT_142d104e8);
    }
    return DAT_145a5d1f8;
}
}   // namespace f4m_1409bc380

// @f4 0x1409bc3b0
// CombatViewControllerGlance::CombatViewControllerGlance   combatviewcontroller.cpp:213
namespace f4m_1409bc3c0 {
void CombatController_AddViewController(void* target, void* controller);
float BSRandom_Float(float first, float second);

extern long NiRefObject_ms_uiObjects;
extern float DAT_1437226a0;
extern float DAT_1437226b8;
extern float AITimer_fTimer;

struct CombatVector {
    float x;
    float y;
    float z;
};

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual void Slot0();

    uint32_t refCount;
};

struct CombatZero {
    CombatZero()
    {
        value = 0;
    }

    int value;
};

class CombatViewController : public NiRefObject {
public:
    CombatViewController(void* target, int mode) : target(target), mode(mode)
    {
        CombatController_AddViewController(this->target, this);
    }

    virtual void Slot1();

    CombatVector position;
    char unknown1C[4];
    void* target;
    int mode;
    CombatZero unknown2C;
};

struct CombatGlanceState {
    CombatGlanceState()
    {
        unknown30 = 0;
        unknown34 = -3.402823466e+38f;
        unknown38 = -3.402823466e+38f;
    }

    int unknown30;
    float unknown34;
    float unknown38;
};

class CombatViewControllerGlance : public CombatViewController {
public:
    CombatViewControllerGlance(void* target, int mode, const CombatVector* start, float offset, float length);

    virtual void Slot2();

    CombatGlanceState state;
};

// src: RTTI
CombatViewControllerGlance::CombatViewControllerGlance(void* target, int mode, const CombatVector* start, float offset, float length)
    : CombatViewController(target, mode)
{
    position = *start;
    if (!(length > 0.0f)) {
        length = BSRandom_Float(DAT_1437226a0, DAT_1437226b8);
    }
    state.unknown34 = AITimer_fTimer + offset - length;
    state.unknown38 = length;
}
}   // namespace f4m_1409bc3c0

// @f4 0x1409bc550
// CombatViewControllerGlance::Update   combatviewcontroller.cpp:233
namespace f4m_1409bc560 {
// src: PC_PDB_2019 0x1409bc560  CombatViewControllerGlance::Update
extern "C" float AITimer_fTimer;

struct CombatViewControllerGlance
{
    char pad00[0x20];           // 0x00
    void* owner;                // 0x20  pCombatController
    char pad28[4];              // 0x28
    uint32_t flags;             // 0x2c  Flags.Flags
    char pad30[4];              // 0x30
    float started;              // 0x34  Timer.fStartTime
    float duration;             // 0x38  Timer.fTargetTime

    void Update();  // src: PC_PDB_2019 0x1409bc560
};

extern "C" void CombatController_RemoveCombatObject(void* pCombatController, void* pCombatObject);
extern "C" void CombatViewControllerGlance_UpdateViewLocation(CombatViewControllerGlance* glance);

void CombatViewControllerGlance::Update()
{
    float elapsed = AITimer_fTimer - started;
    if ((static_cast<uint8_t>(flags) & 1) != 0)
    {
        if (elapsed >= duration)
        {
            flags |= 2;
            CombatController_RemoveCombatObject(owner, this);
        }
        else
        {
            CombatViewControllerGlance_UpdateViewLocation(this);
        }
    }
    else if (elapsed >= duration)
    {
        CombatViewControllerGlance_UpdateViewLocation(this);
        flags |= 1;
        float d = duration;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        float now = AITimer_fTimer;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        duration = d;
        started = now;
    }
}
}   // namespace f4m_1409bc560

// @f4 0x1409bc660
// CombatViewControllerGlance::LoadGame   combatviewcontroller.cpp:295
namespace f4m_1409bc670 {
void CombatObjectT_LoadGame(void* object, void* arg);
void BGSLoadGameBuffer_LoadDataEndian(void* arg, void* dest, uint32_t first, uint32_t second);
void CombatFlagsT_LoadGame(void* dest, void* arg);
void BGSLoadGameBuffer_LoadFormID(void* arg, void* dest);
void AITimer_LoadGame(void* dest, void* arg);

struct GlanceViewState {
    char before[0x10];
    char array10[0x10];
    void* pointer20;
    uint32_t field28;
    uint32_t field2c;
    uint32_t field30;
    uint32_t field34;
};

void CombatViewControllerGlance_LoadGame(GlanceViewState* self, void* arg) {
    const uint32_t count = 4;
    CombatObjectT_LoadGame(self, arg);
    self->pointer20 = 0;
    BGSLoadGameBuffer_LoadDataEndian(arg, &self->array10, count + 8, count);
    BGSLoadGameBuffer_LoadDataEndian(arg, &self->field28, count, count);
    CombatFlagsT_LoadGame(&self->field2c, arg);
    BGSLoadGameBuffer_LoadFormID(arg, &self->field30);
    AITimer_LoadGame(&self->field34, arg);
}
}   // namespace f4m_1409bc670

// @f4 0x1409bc6e0
// CombatViewControllerGlance::GetObjectType   combatviewcontroller.cpp:55
namespace f4m_1409bc6f0 {
extern uint32_t DAT_145a5d204;
extern const char DAT_142d10558[];
extern uint32_t DAT_145a5d200;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerGlance_GetObjectType()
{
    if ((DAT_145a5d204 & 1) == 0) {
        DAT_145a5d204 |= 1;
        DAT_145a5d200 = CombatObjectBase_GenerateClassType(DAT_142d10558);
    }
    return DAT_145a5d200;
}
}   // namespace f4m_1409bc6f0

// @f4 0x1409bc7a0
// CombatViewControllerPath::CombatViewControllerPath   combatviewcontroller.cpp:306
namespace f4m_1409bc7b0 {
struct CombatViewControllerPath;

struct CombatViewControllerPath
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    unsigned int m30; // +0x30
    unsigned int m34; // +0x34
};

struct StackObj20
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


extern int CombatEventT_uiEventID;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d10448[];
extern unsigned char DAT_142d10588[];
void CombatEventSource_Register(void*, int, void*);
void CombatController_AddViewController(void*, void*, int);
void CombatPtr_ctor(void*, void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction();

void* CombatViewControllerPath_ctor(CombatViewControllerPath* apThis, void* apCombatController, int aePriority)
{
    StackObj20 tmp;
    apThis->m0 = DAT_142c4cc38;
    apThis->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apThis->m20 = apCombatController;
    apThis->m28 = aePriority;
    apThis->m0 = DAT_142d10448;
    (&apThis->m2c)[0] = 0;
    CombatController_AddViewController(apThis->m20, apThis, aePriority);
    (&apThis->m0)[0] = DAT_142d10588;
    apThis->m30 = 0xff7fffff;
    apThis->m34 = 0xff7fffff;
    CombatPtr_ctor(&tmp, apThis);
    tmp.m10 = (void*)CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction;
    CombatEventSource_Register(apCombatController, CombatEventT_uiEventID, &tmp);
    apThis->m2c |= 2;
    return apThis;
}
}   // namespace f4m_1409bc7b0

// @f4 0x1409bc850
// CombatViewControllerPath::~CombatViewControllerPath   combatviewcontroller.cpp:314
namespace f4m_1409bc860 {
extern uint32_t CombatEventT_uiEventID;

struct EventHandle_1409bc860
{
    void* data;
    void* extra;
};

class CombatViewControllerPath;

void CombatPtr_ctor(EventHandle_1409bc860* result, CombatViewControllerPath* path);
void CombatEventSource_Unregister(void* owner, uint32_t eventID, EventHandle_1409bc860* handle);
void CombatController_RemoveViewController(void* owner, void* controller);

class NiRefObject_FUN_14108a530
{
public:
    virtual ~NiRefObject_FUN_14108a530() throw();

    long refCount;
};

class CombatViewController : public NiRefObject_FUN_14108a530
{
public:
    virtual ~CombatViewController() throw()
    {
        if (owner)
            CombatController_RemoveViewController(owner, this);
    }

    char pad10[0x10];
    void* owner;              // 0x20
    uint32_t type;
    uint32_t state;
};

class CombatViewControllerPath : public CombatViewController
{
public:
    virtual ~CombatViewControllerPath() throw()
    {
        if (owner)
        {
            EventHandle_1409bc860 handle;
            CombatPtr_ctor(&handle, this);
            CombatEventSource_Unregister(owner, CombatEventT_uiEventID, &handle);
        }
    }

    void CombatViewControllerPath_dtor();
};

void CombatViewControllerPath::CombatViewControllerPath_dtor()
{
    this->CombatViewControllerPath::~CombatViewControllerPath();
}
}   // namespace f4m_1409bc860

// @f4 0x1409bca60
// CombatViewControllerPath::ClearCombatController   combatviewcontroller.cpp:345
namespace f4m_1409bca70 {
extern "C" void CombatPtr_ctor(void* out, void* self);
extern "C" void CombatEventSource_Unregister(void* a, uint32_t b, void* c);
extern "C" uint32_t CombatEventT_uiEventID;

struct Cls_1409bca70 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern "C" void CombatViewControllerPath_ClearCombatController(Cls_1409bca70* self)
{
    if (self->ptr20 != nullptr) {
        uint8_t local[0x10];
        CombatPtr_ctor(local, self);
        CombatEventSource_Unregister(self->ptr20, CombatEventT_uiEventID, local);
    }
    self->ptr20 = nullptr;
}
}   // namespace f4m_1409bca70

// @f4 0x1409bcb00
// CombatViewControllerPath::SaveGame   combatviewcontroller.cpp:382
namespace f4m_1409bcb10 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x30.  src: reasoned name
struct Owner {
    char unknown000[0x30];
    Member member;

    void CombatViewControllerPath_SaveGame(Arg* arg);
};

void CombatViewController_SaveGame(Owner* owner, Arg* arg);
void AITimer_SaveGame(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::CombatViewControllerPath_SaveGame(Arg* arg)
{
    CombatViewController_SaveGame(this, arg);
    AITimer_SaveGame(&member, arg);
}
}   // namespace f4m_1409bcb10

// @f4 0x1409bcb40
// CombatViewControllerPath::LoadGame   combatviewcontroller.cpp:391
namespace f4m_1409bcb50 {
struct LoadBuffer;

// A position.
struct Point3
{
    float x;
    float y;
    float z;
};

struct SavedHandle
{
    uint32_t value;
};

struct SavedPath
{
    uint64_t data;
};

// Combat view controller that follows a path.  src: RTTI (CombatViewControllerPath)
struct CombatViewControllerPath
{
    uint8_t unk00[0x10];
    Point3 position;     // 0x10
    uint8_t unk1c[0x4];
    void* cachedPath;    // 0x20
    float progress;      // 0x28
    SavedHandle target;  // 0x2c
    SavedPath path;      // 0x30

    void CombatViewControllerPath_LoadGame(LoadBuffer* buffer);
};

void CombatObjectT_LoadGame(CombatViewControllerPath* controller, LoadBuffer* buffer);
void BGSLoadGameBuffer_LoadDataEndian(LoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void CombatFlagsT_LoadGame(SavedHandle* handle, LoadBuffer* buffer);
void AITimer_LoadGame(SavedPath* path, LoadBuffer* buffer);

// Loads the controller from a save: base data, position, progress, target and path.
void CombatViewControllerPath::CombatViewControllerPath_LoadGame(LoadBuffer* buffer)
{
    CombatObjectT_LoadGame(this, buffer);
    cachedPath = 0;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &position, sizeof(Point3), 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &progress, 4, 4);
    CombatFlagsT_LoadGame(&target, buffer);
    AITimer_LoadGame(&path, buffer);
}
}   // namespace f4m_1409bcb50

// @f4 0x1409bcbb0
// CombatViewControllerPath::FinishLoadGame   combatviewcontroller.cpp:400
namespace f4m_1409bcbc0 {
extern "C" void CombatPtr_ctor(void* out, void* self);
extern "C" void CombatEventSource_Register(void* self, uint32_t id, void* out);
extern "C" void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction();
extern "C" uint32_t CombatEventT_uiEventID;

struct FUN_1409bcbc0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void CombatViewControllerPath_FinishLoadGame(FUN_1409bcbc0_Struct* self)
{
    if (self->unk20 != nullptr) {
        uint8_t buffer[0x20];
        CombatPtr_ctor(buffer, self);
        uint32_t id = CombatEventT_uiEventID;
        void* target = self->unk20;
        *reinterpret_cast<void**>(buffer + 0x10) = reinterpret_cast<void*>(&CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction);
        CombatEventSource_Register(target, id, buffer);
    }
}
}   // namespace f4m_1409bcbc0

// @f4 0x1409bcc00
// CombatViewControllerPath::GetObjectType   combatviewcontroller.cpp:56
namespace f4m_1409bcc10 {
extern uint32_t DAT_145a5d20c;
extern const char DAT_142d105c8[];
extern uint32_t DAT_145a5d208;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerPath_GetObjectType()
{
    if ((DAT_145a5d20c & 1) == 0) {
        DAT_145a5d20c |= 1;
        DAT_145a5d208 = CombatObjectBase_GenerateClassType(DAT_142d105c8);
    }
    return DAT_145a5d208;
}
}   // namespace f4m_1409bcc10

// @f4 0x1409bcc50
// <lambda_ec5838b6406d2917892574c3d9c3f70a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409bcc60 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_ec5838b6_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409bcc60

// @f4 0x1409bccd0
// <lambda_342c3b41f3c61dc5f415242038d5dc93>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409bcce0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_342c3b41_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409bcce0

// @f4 0x1409bcd60
// <lambda_a28ae833ec4764eaf979721357bc2a72>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409bcd70 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a28ae833_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409bcd70

// @f4 0x1409bcd80
// <lambda_a28ae833ec4764eaf979721357bc2a72>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409bcd90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_a28ae833(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409bcd90

// @f4 0x1409bcdd0
// <lambda_ea34f255b8893797df658b788fd087e2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409bcde0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ea34f255_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409bcde0

// @f4 0x1409bce20
// <lambda_ea34f255b8893797df658b788fd087e2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409bce30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ea34f255(ManagedObject* const& object)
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
}   // namespace f4m_1409bce30

// @f4 0x1409bce90
// CombatDelegateUtilities::CombatDelegateFactory1<CombatViewControllerPath,void,CombatPathStateChangeEvent const &>::CreateDelegate<&CombatViewControllerPath::ProcessEvent>   combatdelegate.h:88
namespace f4m_1409bcea0 {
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
}   // namespace f4m_1409bcea0

// @f4 0x1409bcec0
// CombatDelegateUtilities::CombatDelegateFactory1<CombatViewControllerPath,void,CombatPathStateChangeEvent const &>::EvaluateFunction<&CombatViewControllerPath::ProcessEvent>   combatdelegate.h:88
namespace f4m_1409bced0 {
struct StateHandle;

struct TransitionState
{
    uint32_t transitionState[11];
    uint32_t flags;
    float lowerLimit;
    float upperLimit;
};

struct StateChange
{
    uintptr_t eventState[2];
    uint32_t kind;
    uint32_t phase;
};

TransitionState* CombatPtr_GetObjectA(const StateHandle* handle);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(const StateHandle* handle, const StateChange& change)
{
    TransitionState* state = CombatPtr_GetObjectA(handle);
    const uint32_t phase = change.phase;
    const uint32_t kHasLimits = 2;
    if (phase == 2)
    {
        state->flags &= ~kHasLimits;
    }
    else if (change.kind - 1 <= 3 && phase >= 5)
    {
        float& lowerLimit = state->lowerLimit;
        float& upperLimit = state->upperLimit;
        lowerLimit = -FLT_MAX;
        upperLimit = -FLT_MAX;
        state->flags |= kHasLimits;
    }
}
}   // namespace f4m_1409bced0

// @f4 0x1409bcf20
// AutoRegisterCombatObject<CombatViewControllerGlance>::AutoRegisterCombatObject<CombatViewControllerGlance>   combatobject.h:106
namespace f4m_1409bcf30 {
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

extern char DAT_142d10690;
extern char DAT_142d106d0;
extern unsigned int DAT_145a5d200;
extern unsigned int DAT_145a5d204;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145a5d204 & 1) == 0) {
        DAT_145a5d204 |= 1;
        DAT_145a5d200 = CombatObjectBase_GenerateClassType("CombatViewControllerGlance");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d200;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d10690;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d106d0;
    return object;
}
}   // namespace f4m_1409bcf30

// @f4 0x1409bd010
// AutoRegisterCombatObject<CombatViewControllerPath>::AutoRegisterCombatObject<CombatViewControllerPath>   combatobject.h:106
namespace f4m_1409bd020 {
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

extern char DAT_142d10710;
extern char DAT_142d10750;
extern unsigned int DAT_145a5d208;
extern unsigned int DAT_145a5d20c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_2(Registrant* object)
{
    if ((DAT_145a5d20c & 1) == 0) {
        DAT_145a5d20c |= 1;
        DAT_145a5d208 = CombatObjectBase_GenerateClassType("CombatViewControllerPath");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d208;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d10710;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d10750;
    return object;
}
}   // namespace f4m_1409bd020

// @f4 0x1409bd100
// AutoRegisterCombatObject<CombatViewControllerStandard>::AutoRegisterCombatObject<CombatViewControllerStandard>   combatobject.h:106
namespace f4m_1409bd110 {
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

extern char DAT_142d10610;
extern char DAT_142d10650;
extern unsigned int DAT_145a5d1f8;
extern unsigned int DAT_145a5d1fc;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_3(Registrant* object)
{
    if ((DAT_145a5d1fc & 1) == 0) {
        DAT_145a5d1fc |= 1;
        DAT_145a5d1f8 = CombatObjectBase_GenerateClassType("CombatViewControllerStandard");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d1f8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d10610;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d10650;
    return object;
}
}   // namespace f4m_1409bd110

// @f4 0x1409bd1f0
// AutoRegisterCreator<CombatViewControllerGlance,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatViewControllerGlance,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_1409bd200 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerGlance;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase > {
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
class AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1409bd200

// @f4 0x1409bd240
// AutoRegisterCreator<CombatViewControllerPath,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatViewControllerPath,BSTCreateFactoryManager<unsigned int,CombatObjec   bstcreatefactory.h:124
namespace f4m_1409bd250 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerPath;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase > {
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
class AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1409bd250

// @f4 0x1409bd290
// AutoRegisterCreator<CombatViewControllerStandard,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatViewControllerStandard,BSTCreateFactoryManager<unsigned int,Com   bstcreatefactory.h:124
namespace f4m_1409bd2a0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerStandard;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase > {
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
class AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1409bd2a0

// @f4 0x1409bd2e0
// AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatViewControl   bstfactory.h:205
namespace f4m_1409bd2f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerGlance;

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
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1409bd2f0

// @f4 0x1409bd330
// AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatViewControlle   bstfactory.h:205
namespace f4m_1409bd340 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerPath;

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
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1409bd340

// @f4 0x1409bd380
// AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatViewContr   bstfactory.h:205
namespace f4m_1409bd390 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerStandard;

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
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1409bd390

// @f4 0x1409bd5a0
// CombatViewControllerGlance::~CombatViewControllerGlance
namespace f4m_1409bd5b0 {
extern const unsigned char DAT_142d10448[];
void CombatController_RemoveViewController(void* controller, void* viewController);
void CombatObjectBase_dtor(void* object);

// src: PDB 1.10.155
struct CombatViewControllerGlance
{
    const void* vftable;      // 0x00
    char pad[0x18];           // 0x08
    void* pCombatController;  // 0x20
};

// CombatViewControllerGlance::~CombatViewControllerGlance  // src: PDB 1.10.155
void CombatViewControllerGlance_dtor(CombatViewControllerGlance* pThis)
{
    pThis->vftable = DAT_142d10448;
    void* pController = pThis->pCombatController;
    if (pController != nullptr)
        CombatController_RemoveViewController(pController, pThis);
    CombatObjectBase_dtor(pThis);
}
}   // namespace f4m_1409bd5b0

// @f4 0x1409bd5e0
// CombatViewControllerStandard::~CombatViewControllerStandard
namespace f4m_1409bd5f0 {
extern "C" void* DAT_142d10448;
extern "C" void CombatController_RemoveViewController(void* self, void* owner);
extern "C" void CombatObjectBase_dtor(void* self);

struct CombatViewController_1409bbe40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void CombatViewControllerStandard_dtor(CombatViewController_1409bbe40* self)
{
    self->vtable = &DAT_142d10448;
    void* p = self->unk20;
    if (p != nullptr) {
        CombatController_RemoveViewController(p, self);
    }
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_1409bd5f0

// @f4 0x1409bd630
// AutoRegisterCombatObject<CombatViewControllerGlance>::`scalar deleting destructor'
namespace f4m_1409bd640 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd640

// @f4 0x1409bd680
// AutoRegisterCombatObject<CombatViewControllerPath>::`scalar deleting destructor'
namespace f4m_1409bd690 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd690

// @f4 0x1409bd6d0
// AutoRegisterCombatObject<CombatViewControllerStandard>::`scalar deleting destructor'
namespace f4m_1409bd6e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd6e0

// @f4 0x1409bd720
// AutoRegisterCreator<CombatViewControllerGlance,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bd730 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatViewControllerGlance_BSTCreateFactoryManager_unsignedint_CombatObjectBase_512_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1409bd730

// @f4 0x1409bd770
// AutoRegisterCreator<CombatViewControllerPath,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bd780 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatViewControllerPath_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409bd780

// @f4 0x1409bd7c0
// AutoRegisterCreator<CombatViewControllerStandard,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bd7d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd7d0

// @f4 0x1409bd810
// AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bd820 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd820

// @f4 0x1409bd860
// AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bd870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd870

// @f4 0x1409bd8b0
// AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bd8c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd8c0

// @f4 0x1409bd900
// BSTDerivedCreator<CombatViewControllerGlance,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1409bd910 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatViewControllerGlance_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409bd910

// @f4 0x1409bd950
// BSTDerivedCreator<CombatViewControllerPath,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1409bd960 {
// BSTDerivedCreator_scalar_deleting_destructor: deleting destructor of a creator for CombatObjectBase
// objects. Unwinds to IBSTCreator<CombatObjectBase>, then returns the object to its pool when
// bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatObjectBase;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class CombatObjectBaseDerivedCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatObjectBaseDerivedCreator* BSTDerivedCreator_scalar_deleting_destructor(unsigned int a_flags);
};

CombatObjectBaseDerivedCreator* CombatObjectBaseDerivedCreator::BSTDerivedCreator_scalar_deleting_destructor(unsigned int a_flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1409bd960

// @f4 0x1409bd9a0
// BSTDerivedCreator<CombatViewControllerStandard,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1409bd9b0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatViewControllerStandard_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409bd9b0

// @f4 0x1409bd9f0
// CombatViewController::`scalar deleting destructor'
namespace f4m_1409bda00 {
struct CombatViewManager;
struct MemoryManager;

struct CombatViewController
{
    const void* vtable;
    void* camera;
    void* target;
    void* view;
    CombatViewManager* manager;
};

extern const void* DAT_142d10448[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatController_RemoveViewController(CombatViewManager* manager, CombatViewController* controller);
void CombatObjectBase_dtor(CombatViewController* controller);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

CombatViewController* CombatViewController_scalar_deleting_destructor(CombatViewController* controller, uint32_t flags)
{
    controller->vtable = DAT_142d10448;
    if (controller->manager)
        CombatController_RemoveViewController(controller->manager, controller);

    CombatObjectBase_dtor(controller);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, controller, false);
    }
    return controller;
}
}   // namespace f4m_1409bda00

// @f4 0x1409bda70
// CombatViewControllerGlance::`scalar deleting destructor'
namespace f4m_1409bda80 {
// A combat view controller: a vtabled object holding a child at 0x20.
struct CombatViewController {
    void** vfptr;      // 0x00
    char pad0[0x18];
    void* child;       // 0x20
};

extern void* DAT_142d10448;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void CombatController_RemoveViewController(void* child, void* self);
void CombatObjectBase_dtor(void* self);
void MemoryManager_UpdateInitState(void* lock, int* state);
void MemoryManager_Deallocate(void* heap, void* block, unsigned int alignment);

// Deleting destructor: restores the vtable, releases the child and the base part, then frees the object.
// src: RTTI CombatViewController, vtable at the address stored here
void* CombatViewController_DeleteThis(CombatViewController* self, unsigned int flags)
{
    self->vfptr = &DAT_142d10448;
    if (self->child != 0)
        CombatController_RemoveViewController(self->child, self);
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1409bda80

// @f4 0x1409bdaf0
// CombatViewControllerPath::`scalar deleting destructor'
namespace f4m_1409bdb00 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t CombatEventT_uiEventID;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct EventHandle_1409bdb00
{
    void* data;
    void* extra;
};

class CombatViewControllerPath;

void CombatPtr_ctor(EventHandle_1409bdb00* result, CombatViewControllerPath* path);
void CombatEventSource_Unregister(void* owner, uint32_t eventID, EventHandle_1409bdb00* handle);
void CombatController_RemoveViewController(void* owner, void* controller);

class NiRefObject_FUN_14108a530
{
public:
    virtual ~NiRefObject_FUN_14108a530() throw();

    long refCount;
};

class CombatViewController : public NiRefObject_FUN_14108a530
{
public:
    virtual ~CombatViewController() throw()
    {
        if (owner)
            CombatController_RemoveViewController(owner, this);
    }

    char pad10[0x10];
    void* owner;              // 0x20
    uint32_t type;
    uint32_t state;
};

class CombatViewControllerPath : public CombatViewController
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    virtual ~CombatViewControllerPath() throw()
    {
        if (owner)
        {
            EventHandle_1409bdb00 handle;
            CombatPtr_ctor(&handle, this);
            CombatEventSource_Unregister(owner, CombatEventT_uiEventID, &handle);
        }
    }

    void* CombatViewControllerPath_scalar_deleting_destructor(uint32_t flags);
};

void* CombatViewControllerPath::CombatViewControllerPath_scalar_deleting_destructor(uint32_t flags)
{
    this->CombatViewControllerPath::~CombatViewControllerPath();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1409bdb00

// @f4 0x1409bdba0
// CombatViewControllerStandard::`scalar deleting destructor'
namespace f4m_1409bdbb0 {
extern "C" void* DAT_142d10448;
extern "C" void CombatController_RemoveViewController(void* self, void* obj);
extern "C" void CombatObjectBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct CombatViewController_1409bdbb0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" CombatViewController_1409bdbb0* CombatViewControllerStandard_scalar_deleting_destructor(CombatViewController_1409bdbb0* self, int flags)
{
    self->vtable = &DAT_142d10448;
    if (self->unk20 != nullptr) {
        CombatController_RemoveViewController(self->unk20, self);
    }
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1409bdbb0

// @f4 0x1409bdc20
// CombatViewController::ClearCombatController   combatviewcontroller.h:66
namespace f4m_1409bdc30 {
void CombatViewController_ClearCombatController(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x20) = 0;
}
}   // namespace f4m_1409bdc30

// @f4 0x1409bdc30
// BSTDerivedCreator<CombatViewControllerGlance,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1409bdc40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Live NiRefObject count.
extern long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();

    uint32_t refCount;  // +0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject {
public:
    CombatObjectBase() {}
};

class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: RTTI
template <class T, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    CombatObjectT() {}
};

// src: RTTI
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    CombatObject() {}
};

// src: RTTI
class CombatViewController : public CombatObject {
public:
    CombatViewController() : unk2c(0) {}

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
};

// src: RTTI
class CombatViewControllerGlance : public CombatViewController {
public:
    struct Timer {
        Timer() : start(-FLT_MAX), end(-FLT_MAX) {}
        float start;
        float end;
    };

    CombatViewControllerGlance() : unk30(0) {}

    uint32_t unk30;
    Timer timer;
};

// src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual T* Create() = 0;
};

// src: RTTI
template <class T, class Base>
struct BSTDerivedCreator : public IBSTCreator<Base> {
    virtual T* Create();
};

// src: RTTI (BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase> vtable, slot 1)
template <>
CombatViewControllerGlance* BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::Create() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(CombatViewControllerGlance), 0, false);
    return memory ? new (memory) CombatViewControllerGlance() : 0;
}
}   // namespace f4m_1409bdc40

// @f4 0x1409bdcb0
// BSTDerivedCreator<CombatViewControllerPath,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1409bdcc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    NiRefObject() throw() : referenceCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

private:
    long referenceCount;
};

class CombatViewController : public NiRefObject
{
protected:
    CombatViewController() throw() : pathFlags(0) {}

private:
    std::aligned_storage<0x1c, 4>::type controllerState;
    uint32_t pathFlags;
};

struct PathBounds
{
    float minimumDistance;
    float maximumDistance;

    PathBounds() throw() : minimumDistance(-FLT_MAX), maximumDistance(-FLT_MAX) {}
};

class CombatViewControllerPath : public CombatViewController
{
public:
    CombatViewControllerPath() throw() {}

private:
    PathBounds bounds;
};

CombatViewControllerPath* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(CombatViewControllerPath), 0, false);
    return memory ? new (memory) CombatViewControllerPath() : 0;
}
}   // namespace f4m_1409bdcc0

// @f4 0x1409bdd30
// BSTDerivedCreator<CombatViewControllerStandard,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1409bdd40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// Turns a combat actor to look at things.  src: RTTI (vtable name); layout src: reasoned
class CombatViewControllerStandard : public CombatObjectBase {
public:
    CombatViewControllerStandard() : flags(0)
    {
    }
    ~CombatViewControllerStandard();

    uint8_t unknown10[0x1c];
    uint32_t flags;
};

// Allocates and constructs a new CombatViewControllerStandard.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(CombatViewControllerStandard)
    return memory ? new (memory) CombatViewControllerStandard : 0;
}
}   // namespace f4m_1409bdd40

// @f4 0x1409bdda0
// BSTDerivedCreator<CombatViewControllerGlance,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1409bddb0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409bddb0

// @f4 0x1409bddc0
// BSTDerivedCreator<CombatViewControllerPath,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1409bddd0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_2(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_2(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409bddd0

// @f4 0x1409bdde0
// BSTDerivedCreator<CombatViewControllerStandard,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1409bddf0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_3(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_3(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409bddf0

// @f4 0x1409bde00
// CombatViewController::Disable   combatviewcontroller.h:62
namespace f4m_1409bde10 {
// SetSecondBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void SetSecondBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::SetSecondBit()
{
    m_flags |= 2;
}
}   // namespace f4m_1409bde10

// @f4 0x1409bde10
// CombatViewController::Enable   combatviewcontroller.h:61
namespace f4m_1409bde20 {
// ClearSecondBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void ClearSecondBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::ClearSecondBit()
{
    m_flags &= 0xfffffffd;
}
}   // namespace f4m_1409bde20

// @f4 0x1409bde20
// CombatViewController::GetClassType   combatviewcontroller.h:79
namespace f4m_1409bde30 {
extern uint32_t DAT_145a5d1f4;
extern const char DAT_142d10488[];
extern uint32_t DAT_145a5d1f0;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewController_GetClassType()
{
    if ((DAT_145a5d1f4 & 1) == 0) {
        DAT_145a5d1f4 |= 1;
        DAT_145a5d1f0 = CombatObjectBase_GenerateClassType(DAT_142d10488);
    }
    return DAT_145a5d1f0;
}
}   // namespace f4m_1409bde30

// @f4 0x1409bde60
// CombatViewControllerGlance::GetClassType   combatviewcontroller.h:124
namespace f4m_1409bde70 {
extern uint32_t DAT_145a5d204;
extern const char DAT_142d10558[];
extern uint32_t DAT_145a5d200;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerGlance_GetClassType()
{
    if ((DAT_145a5d204 & 1) == 0) {
        DAT_145a5d204 |= 1;
        DAT_145a5d200 = CombatObjectBase_GenerateClassType(DAT_142d10558);
    }
    return DAT_145a5d200;
}
}   // namespace f4m_1409bde70

// @f4 0x1409bdea0
// CombatViewControllerPath::GetClassType   combatviewcontroller.h:155
namespace f4m_1409bdeb0 {
extern uint32_t DAT_145a5d20c;
extern const char DAT_142d105c8[];
extern uint32_t DAT_145a5d208;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerPath_GetClassType()
{
    if ((DAT_145a5d20c & 1) == 0) {
        DAT_145a5d20c |= 1;
        DAT_145a5d208 = CombatObjectBase_GenerateClassType(DAT_142d105c8);
    }
    return DAT_145a5d208;
}
}   // namespace f4m_1409bdeb0

// @f4 0x1409bdee0
// CombatViewControllerStandard::GetClassType   combatviewcontroller.h:103
namespace f4m_1409bdef0 {
extern uint32_t DAT_145a5d1fc;
extern const char DAT_142d104e8[];
extern uint32_t DAT_145a5d1f8;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatViewControllerStandard_GetClassType()
{
    if ((DAT_145a5d1fc & 1) == 0) {
        DAT_145a5d1fc |= 1;
        DAT_145a5d1f8 = CombatObjectBase_GenerateClassType(DAT_142d104e8);
    }
    return DAT_145a5d1f8;
}
}   // namespace f4m_1409bdef0

// @f4 0x142a737a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a737b0 {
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
}   // namespace f4m_142a737b0

// @f4 0x142a737d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a737e0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a737e0

// @f4 0x142a737e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a737f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a737f0

// @f4 0x142a737f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a73800 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a73800

// @f4 0x142a73800
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a73810 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a73810

// @f4 0x142a73810
// `dynamic initializer for 'CombatEventT<CombatPathStateChangeEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a73820 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a73820

// @f4 0x142a73830
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a73840 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a73840

// @f4 0x142a73850
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a73860 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a73860

// @f4 0x142a73870
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a73880 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a73880

// @f4 0x142a73880
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a73890 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a73890

// @f4 0x142a738a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a738b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a738b0

// @f4 0x142a738c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a738d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a738d0

// @f4 0x142a738e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a738f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a738f0

// @f4 0x142a73900
// `anonymous namespace'::`dynamic initializer for 'registerCombatViewControllerGlance''   combatviewcontroller.cpp:42
namespace f4m_142a73910 {
extern unsigned char DAT_145a5d1b8[];
void AutoRegisterCombatObject_ctor(void*);
void atexit_f(void (*)());
void destroy_registerCombatViewControllerGlance();

void init_registerCombatViewControllerGlance()
{
    AutoRegisterCombatObject_ctor(DAT_145a5d1b8);
    atexit_f(destroy_registerCombatViewControllerGlance);
}
}   // namespace f4m_142a73910

// @f4 0x142a73920
// `anonymous namespace'::`dynamic initializer for 'registerCombatViewControllerPath''   combatviewcontroller.cpp:43
namespace f4m_142a73930 {
extern unsigned char DAT_145a5d1c0[];
void AutoRegisterCombatObject_ctor_2(void*);
void atexit_f(void (*)());
void destroy_registerCombatViewControllerPath();

void init_registerCombatViewControllerPath()
{
    AutoRegisterCombatObject_ctor_2(DAT_145a5d1c0);
    atexit_f(destroy_registerCombatViewControllerPath);
}
}   // namespace f4m_142a73930

// @f4 0x142a73940
// `anonymous namespace'::`dynamic initializer for 'registerCombatViewControllerStandard''   combatviewcontroller.cpp:41
namespace f4m_142a73950 {
extern unsigned char DAT_145a5d1b0[];
void AutoRegisterCombatObject_ctor_3(void*);
void atexit_f(void (*)());
void destroy_registerCombatViewControllerStandard();

void init_registerCombatViewControllerStandard()
{
    AutoRegisterCombatObject_ctor_3(DAT_145a5d1b0);
    atexit_f(destroy_registerCombatViewControllerStandard);
}
}   // namespace f4m_142a73950

// @f4 0x142a73960
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a73970 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5d1e4;
extern float DAT_145a5d1e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5d1e4 = fBS2HkScaleSC_f;
	DAT_145a5d1e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a73970

// @f4 0x142a73990
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a739a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5d1d4;
extern float DAT_145a5d1d8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5d1d4 = fHk2BSScaleSC;
	DAT_145a5d1d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a739a0

// @f4 0x142bc5f10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5f20 {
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
void DestroyNiPtrArray_142bc5f20() {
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
}   // namespace f4m_142bc5f20

// @f4 0x142bc5f70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc5f80

// @f4 0x142bc5f80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc5f90

// @f4 0x142bc5f90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5fa0

// @f4 0x142bc5fa0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatViewControllerGlance''
namespace f4m_142bc5fb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d1b8;

void destroy_registerCombatViewControllerGlance()
{
    DAT_145a5d1b8 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5fb0

// @f4 0x142bc5fb0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatViewControllerPath''
namespace f4m_142bc5fc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d1c0;

void destroy_registerCombatViewControllerPath()
{
    DAT_145a5d1c0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5fc0

// @f4 0x142bc5fc0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatViewControllerStandard''
namespace f4m_142bc5fd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d1b0;

void destroy_registerCombatViewControllerStandard()
{
    DAT_145a5d1b0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5fd0
