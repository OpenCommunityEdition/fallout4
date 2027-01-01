#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <math.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x140280b70
// MovementHandlerAgentAnimationDriven::MovementHandlerAgentAnimationDriven   movementhandleragentanimationdriven.cpp:39
namespace f4m_140280b80 {
struct Member20
{
	char data[0x38];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	Member20 k20;
	unsigned __int64 u58;
	unsigned int u60;
};
void MovementHandlerAgent_ctor(Object* apThis);
extern void* DAT_142c68fa8[];
extern void* DAT_142c69020[];
void MovementHandlerAgentAnimationDriven_StateData_ctor(void* apThis);

Object* MovementHandlerAgentAnimationDriven_ctor(Object* apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis->pVtable = DAT_142c68fa8;
	apThis->pVtable18 = DAT_142c69020;
	MovementHandlerAgentAnimationDriven_StateData_ctor(&apThis->k20);
	apThis->u58 = 0;
	apThis->u60 = 0;
	return apThis;
}
}   // namespace f4m_140280b80

// @f4 0x140280bf0
// MovementHandlerAgentAnimationDriven::Activate   movementhandleragentanimationdriven.cpp:54
namespace f4m_140280c00 {
// addr: 0x140280c00
// src: reasoned (form lookup by id, reference handle with invalid-handle fallback)

struct Handle_140280c00
{
    uint32_t value;
};

struct RefHandle_140280c00 : Handle_140280c00
{
    RefHandle_140280c00();
};

struct Form_140280c00;

struct Ref_140280c00
{
    RefHandle_140280c00 TESObjectREFR_GetHandle();
};

struct Form_140280c00
{
    virtual void V00();
    virtual void V08();
    virtual void V10();
    virtual Form_140280c00* QueryInterface(void* type);
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void Notify(int flags);
    virtual void V48(); virtual void V50(); virtual void V58(); virtual void V60();
    virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void V88(); virtual void V90(); virtual void V98(); virtual void VA0();
    virtual void VA8(); virtual void VB0(); virtual void VB8(); virtual void VC0();
    virtual void VC8(); virtual void VD0(); virtual void VD8(); virtual void VE0();
    virtual void VE8(); virtual void VF0(); virtual void VF8(); virtual void V100();
    virtual void V108(); virtual void V110(); virtual void V118(); virtual void V120();
    virtual void V128(); virtual void V130(); virtual void V138(); virtual void V140();
    virtual void V148(); virtual void V150(); virtual void V158(); virtual void V160();
    virtual void V168(); virtual void V170(); virtual void V178(); virtual void V180();
    virtual void V188(); virtual void V190();
    virtual Ref_140280c00* AsReference();
};

struct Source_140280c00
{
    virtual void V00();
    virtual uint32_t GetFormID();
};

struct Holder_140280c00
{
    char pad00[0x10];
    Source_140280c00* source;       // 0x10
    char pad18[0x08];
    uint32_t state;                 // 0x20
    char pad24[0x34];
    Form_140280c00* provider;       // 0x58
    Handle_140280c00 handle;        // 0x60
};

extern char IMovementMotionDrivenControl_TypeString;
extern Handle_140280c00 BSUntypedPointerHandle_hNull;

Form_140280c00* TESForm_GetFormByNumericID(uint32_t id);

void MovementHandlerAgentAnimationDriven_Activate(Holder_140280c00* holder)
{
    holder->state = 0;
    if (holder->provider)
    {
        Form_140280c00* found = holder->provider->QueryInterface(&IMovementMotionDrivenControl_TypeString);
        if (found)
        {
            found->Notify(0);
            holder->state = 1;
        }
    }
    Form_140280c00* form = TESForm_GetFormByNumericID(holder->source->GetFormID());
    Ref_140280c00* ref = form ? form->AsReference() : 0;
    holder->handle = ref ? ref->TESObjectREFR_GetHandle() : BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140280c00

// @f4 0x140280ca0
// MovementHandlerAgentAnimationDriven::Deactivate   movementhandleragentanimationdriven.cpp:78
namespace f4m_140280cb0 {
struct AnimationEventName;
extern AnimationEventName IMovementMotionDrivenControl_TypeString;

class MovementAnimationControl {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void SetActive(bool active);
};

class MovementAnimationGraph {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual MovementAnimationControl* FindControl(const AnimationEventName* name);
};

struct AnimationMovementHandler {
    char base[0x20];
    unsigned int mode;
    char reserved[0x34];
    MovementAnimationGraph* graph;
};

void MovementHandlerAgentAnimationDriven_Deactivate(AnimationMovementHandler* handler)
{
    if (handler->mode == 1) {
        if (handler->graph) {
            MovementAnimationControl* control = handler->graph->FindControl(&IMovementMotionDrivenControl_TypeString);
            if (control)
                control->SetActive(true);
        }
    }
    handler->mode = 0;
}
}   // namespace f4m_140280cb0

// @f4 0x140280d00
// MovementHandlerAgentAnimationDriven::RegisterWithController   movementhandleragentanimationdriven.cpp:100
namespace f4m_140280d10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void MovementHandlerAgentAnimationDriven_RegisterWithController(UnkObject* self, void* value) {
    self->unk58 = value;
}
}   // namespace f4m_140280d10

// @f4 0x140280d10
// MovementHandlerAgentAnimationDriven::UnregisterWithController   movementhandleragentanimationdriven.cpp:108
namespace f4m_140280d20 {
struct Obj {
    char m_pad_0x0[0x58];
    void* m_value;
};

void MovementHandlerAgentAnimationDriven_UnregisterWithController(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_140280d20

// @f4 0x140280d30
// MovementHandlerAgentAnimationDriven::GetAgentType   movementhandleragentanimationdriven.cpp:120
namespace f4m_140280d40 {
extern int DAT_1458e1488;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentAnimationDriven_GetAgentType()
{
    if ((DAT_1458e1488 & 1) == 0)
    {
        DAT_1458e1488 = DAT_1458e1488 | 1;
        BSFixedString_ctor(typeString_f, "Animation Driven Handler Agent");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140280d40

// @f4 0x140280d90
// MovementHandlerAgentAnimationDriven::QClassAgentType   movementhandleragentanimationdriven.cpp:128
namespace f4m_140280da0 {
extern int DAT_1458e1488;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentAnimationDriven_QClassAgentType()
{
    if ((DAT_1458e1488 & 1) == 0)
    {
        DAT_1458e1488 = DAT_1458e1488 | 1;
        BSFixedString_ctor(typeString_f, "Animation Driven Handler Agent");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140280da0

// @f4 0x140280df0
// MovementHandlerAgentAnimationDriven::GetAgentSaveType   movementhandleragentanimationdriven.cpp:137
namespace f4m_140280e00 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAnimationDriven_GetAgentSaveType() { return 0x82; }
}   // namespace f4m_140280e00

// @f4 0x140280e00
// MovementHandlerAgentAnimationDriven::QClassAgentSaveType   movementhandleragentanimationdriven.cpp:145
namespace f4m_140280e10 {
// Returns a fixed flag byte.
unsigned char MovementHandlerAgentAnimationDriven_QClassAgentSaveType()
{
    return 0x82;
}
}   // namespace f4m_140280e10

// @f4 0x140281210
// MovementHandlerAgentAnimationDriven::UpdateLargeDelta   movementhandleragentanimationdriven.cpp:225
namespace f4m_140281220 {
// Does nothing (an empty override or callback).
void MovementHandlerAgentAnimationDriven_UpdateLargeDelta()
{
}
}   // namespace f4m_140281220

// @f4 0x140281220
// MovementHandlerAgentAnimationDriven::SaveGame   movementhandleragentanimationdriven.cpp:233
namespace f4m_140281230 {
class DispatchInterface140281230_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140281230_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_5f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_77 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t MovementHandlerAgentAnimationDriven_SaveGame(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    reinterpret_cast<DispatchInterface140281230_19*>(arg2)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x3c);
    reinterpret_cast<DispatchInterface140281230_27*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface140281230_35*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0x44);
    reinterpret_cast<DispatchInterface140281230_43*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x48);
    reinterpret_cast<DispatchInterface140281230_51*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x4c);
    reinterpret_cast<DispatchInterface140281230_5f*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x50);
    return reinterpret_cast<DispatchInterface140281230_77*>(arg2)->Invoke(value20);
}
}   // namespace f4m_140281230

// @f4 0x1402812b0
// MovementHandlerAgentAnimationDriven::LoadGame   movementhandleragentanimationdriven.cpp:243
namespace f4m_1402812c0 {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
};

// The key of the movement interface the handler switches.
class Unknown1402812c0InterfaceID;
extern const Unknown1402812c0InterfaceID IMovementMotionDrivenControl_TypeString;

// A movement interface that can be turned on and off.
class Unknown1402812c0Interface {
public:
    virtual ~Unknown1402812c0Interface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void SetEnabled(bool abEnabled);
};

// Where a movement agent registers with its controller.  src: RTTI (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual Unknown1402812c0Interface* QueryInterface(const Unknown1402812c0InterfaceID& arID);
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IMovementState;
class TESObjectREFR;

// A part of a movement controller.  src: PC_PDB_2019 MovementAgent
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// The interface of a movement handler.  src: RTTI (IMovementHandlerAgent)
class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};

// A movement agent that handles movement.  src: PC_PDB_2019 MovementHandlerAgent
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A movement handler driven by animation.  src: PC_PDB_2019 MovementHandlerAgentAnimationDriven
class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent {
public:
    // src: PC_PDB_2019 MovementHandlerAgentAnimationDriven::StateData
    struct StateData {
        enum TRANSITION_STATE {
        };

        TRANSITION_STATE eTransitionState;
        NiPoint3 vLastDelta;
        NiPoint3 vLastRotationDelta;
        NiPoint3 vThisDelta;
        NiPoint3 vThisRotationDelta;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSPointerHandle<TESObjectREFR> hRefr;
};

// Reads the transition state and this frame's deltas; outside state 1 the switched interface is turned on again.
// src: PC_PDB_2019 0x1402812c0
void MovementHandlerAgentAnimationDriven::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t uiState;
    arStream.ReadUInt32(uiState);
    State.eTransitionState = static_cast<StateData::TRANSITION_STATE>(uiState);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.vThisDelta);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.vThisRotationDelta);
    if (State.eTransitionState != 1 && pRegisterInterface) {
        Unknown1402812c0Interface* pInterface = pRegisterInterface->QueryInterface(IMovementMotionDrivenControl_TypeString);
        if (pInterface) {
            pInterface->SetEnabled(true);
        }
    }
}
}   // namespace f4m_1402812c0

// @f4 0x140281380
// <lambda_f683f703df81029a8778fbc5bbb28c15>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140281390 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f683f703_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140281390

// @f4 0x140281400
// <lambda_029f7e6b5bf8b4428d9c998c3ddded06>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140281410 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_029f7e6b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140281410

// @f4 0x140281490
// <lambda_cc6e57e2a6f06ce4b367948519cef671>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402814a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc6e57e2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402814a0

// @f4 0x1402814e0
// <lambda_cc6e57e2a6f06ce4b367948519cef671>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402814f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc6e57e2(ManagedObject* const& object)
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
}   // namespace f4m_1402814f0

// @f4 0x140281560
// <lambda_8103899690b1a0e2d3ed59ea4030cef4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140281570 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_81038996_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140281570

// @f4 0x140281580
// <lambda_8103899690b1a0e2d3ed59ea4030cef4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140281590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_81038996(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140281590

// @f4 0x1402815c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedS   bstscattertable.h:962
namespace f4m_1402815d0 {
// src: PC_PDB_2019 0x1402815d0
struct BSFixedString { void* data; ~BSFixedString(); };
struct Entry { BSFixedString key; void* value; void* extra; };
struct Table {
    uint8_t pad0[4];
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    uint8_t pad1[0x608];
    Entry* table;
};
void BSTScatterTableBase_KillTable(Table* self, void(__cdecl* cb)(BSFixedString const&, void* const&), bool freeMem) {
    Table* s = self;
    Entry* p = s->table;
    if (p) {
        uint32_t n = s->count;
        if (n) {
            do {
                --n;
                if (p->extra) { cb(p->key, p->value); p->extra = nullptr; p->key.~BSFixedString(); }
                p = (Entry*)((uint8_t*)p + 0x18);
            } while (n);
        }
        if (freeMem) { s->count = 0; s->table = nullptr; }
    } else { s->count = 0; }
    uint32_t c = s->count; s->f8 = c; s->fc = c;
}
}   // namespace f4m_1402815d0

// @f4 0x140281670
// BSPathingStreamRead::Read<NiPoint3>   bspathingstream.h:122
namespace f4m_140281680 {
struct VTable_140281680 {
    void* unk00;
    void (*func08)(void* self, void* out);
};

struct Object_140281680 {
    VTable_140281680* vtable;
};

extern "C" bool BSPathingStreamRead_Read(Object_140281680* self, uint8_t* out)
{
    self->vtable->func08(self, out);
    self->vtable->func08(self, out + 4);
    self->vtable->func08(self, out + 8);
    return true;
}
}   // namespace f4m_140281680

// @f4 0x1402816b0
// BSPathingStreamRead::ReadEnum<enum MovementHandlerAgentAnimationDriven::StateData::TRANSITION_STATE>   bspathingstream.h:142
namespace f4m_1402816c0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source1402816c0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source1402816c0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_1402816c0

// @f4 0x1402816d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixe   bstscattertable.h:438
namespace f4m_1402816e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1402816e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1402816e0* m_next;     // 10

	ScatterEntry_1402816e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1402816e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1402816e0* a_entry, ScatterEntry_1402816e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1402816e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1402816e0* m_eolPtr;   // 10

	ScatterEntry_1402816e0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1402816e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1402816e0* Find(ScatterEntry_1402816e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1402816e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1402816e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1402816e0::BSTScatterTableKernel_SetAt(ScatterEntry_1402816e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1402816e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1402816e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1402816e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1402816e0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1402816e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1402816e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1402816e0), entry, sizeof(ScatterEntry_1402816e0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1402816e0

// @f4 0x140281840
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedS   bstscattertable.h:1058
namespace f4m_140281850 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outIndex, void* key, unsigned int flags);
unsigned char BSTScatterTableKernel_SetAt(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash(void* self);
}

struct EntryOwner_140281850
{
    char pad_0[0x618];
    void* entryList_618;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_140281850(EntryOwner_140281850* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt(self, self->entryList_618, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->entryList_618, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_140281850

// @f4 0x1402818f0
// BSPathingStreamWrite::Write<NiPoint3>   bspathingstream.h:215
namespace f4m_140281900 {
struct FUN_140281900_Struct
{
    void** vtable;
};

typedef void (*FUN_140281900_VFunc)(void*, float);

extern "C" bool BSPathingStreamWrite_Write(FUN_140281900_Struct* self, float* values)
{
    FUN_140281900_VFunc fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[0]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[1]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[2]);
    return true;
}
}   // namespace f4m_140281900

// @f4 0x140281950
// AutoRegisterCreator<MovementHandlerAgentAnimationDriven,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentAnimationDriven,BSTCreateFactoryManager<BSFix   bstcreatefactory.h:124
namespace f4m_140281960 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c69088;
// vtable of AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c690a8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the MovementAgent
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_MovementHandlerAgentAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c69088;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c690a8;
    return creator;
}
}   // namespace f4m_140281960

// @f4 0x1402819a0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHandle   bstfactory.h:205
namespace f4m_1402819b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c69088;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c69088;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1402819b0

// @f4 0x1402819f0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnimationDriven>::AutoRegisterMovementAgentCreator<MovementHandlerAgentAnimationDriven>   movementagent.h:166
namespace f4m_140281a00 {
// Vtables stored into the object during construction.
extern void* DAT_142c69088;
extern void* DAT_142c690c8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142c69088;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_142c690c8;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_140281a00

// @f4 0x140281b10
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<MovementAgent> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<MovementAgent> const *>   bstscattertable.h:1611
namespace f4m_140281b20 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140281b20

// @f4 0x140281b40
// BSTScatterTableEntry<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVSt   bstscattertable.h:70
namespace f4m_140281b50 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_140281b50

// @f4 0x140281c00
// MovementVector::MovementVector   movementtypes.h:70
namespace f4m_140281c10 {
// addr: 0x140281c10
// src: reasoned name

struct V3_140281c10
{
    float x;
    float y;
    float z;
};

struct S140281c10
{
    float ex;
    float ey;
    float ez;
    char pad0[4];
    float speed;
};

S140281c10* MovementVector_ctor(S140281c10* self, int type, const V3_140281c10* v, float speed)
{
    self->speed = speed;
    switch (type)
    {
    case 0:
        self->ex = v->x;
        self->ey = v->y;
        self->ez = v->z;
        break;
    case 1:
        {
            __m128 vy = _mm_load_ss(&v->y);
            __m128 vx = _mm_load_ss(&v->x);
            __m128 q = _mm_sqrt_ps(_mm_add_ss(_mm_mul_ss(vx, vx), _mm_mul_ss(vy, vy)));
            self->ex = -atan2f(v->z, q.m128_f32[0]);
            self->ey = 0.0f;
            self->ez = atan2f(_mm_cvtss_f32(vx), _mm_cvtss_f32(vy));
        }
        break;
    }
    return self;
}
}   // namespace f4m_140281c10

// @f4 0x140281ca0
// MovementHandlerAgentAnimationDriven::StateData::StateData   movementhandleragentanimationdriven.h:90
namespace f4m_140281cb0 {
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	float f30;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* MovementHandlerAgentAnimationDriven_StateData_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->f4 = NiPoint3_ZERO;
	apThis->f8 = DAT_145c08da4;
	apThis->fc = DAT_145c08da8;
	apThis->f10 = NiPoint3_ZERO;
	apThis->f14 = DAT_145c08da4;
	apThis->f18 = DAT_145c08da8;
	apThis->f1c = NiPoint3_ZERO;
	apThis->f20 = DAT_145c08da4;
	apThis->f24 = DAT_145c08da8;
	apThis->f28 = NiPoint3_ZERO;
	float v0 = DAT_145c08da4;
	apThis->f2c = v0;
	apThis->f30 = DAT_145c08da8;
	return apThis;
}
}   // namespace f4m_140281cb0

// @f4 0x140281d50
// AutoRegisterCreator<MovementHandlerAgentAnimationDriven,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::~AutoRegisterCreator<MovementHandlerAgentAnimationDriven,BSTCreateFactoryManager<BSFi
namespace f4m_140281d60 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const DAT_142c69048[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent_140281d60(IBSTCreator_MovementAgent* object)
{
    object->vtable = DAT_142c69048;
}
}   // namespace f4m_140281d60

// @f4 0x140281d60
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::~AutoRegisterFactory<BSTDerivedCreator<MovementHandl
namespace f4m_140281d70 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const DAT_142c69048[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent_140281d70(IBSTCreator_MovementAgent* object)
{
    object->vtable = DAT_142c69048;
}
}   // namespace f4m_140281d70

// @f4 0x140281d70
// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnimationDriven>::~AutoRegisterMovementAgentCreator<MovementHandlerAgentAnimationDriven>
namespace f4m_140281d80 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const DAT_142c69048[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent_140281d80(IBSTCreator_MovementAgent* object)
{
    object->vtable = DAT_142c69048;
}
}   // namespace f4m_140281d80

// @f4 0x140281d80
// BSTDerivedCreator<MovementHandlerAgentAnimationDriven,MovementAgent>::~BSTDerivedCreator<MovementHandlerAgentAnimationDriven,MovementAgent>
namespace f4m_140281d90 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const DAT_142c69048[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent_140281d90(IBSTCreator_MovementAgent* object)
{
    object->vtable = DAT_142c69048;
}
}   // namespace f4m_140281d90

// @f4 0x140281d90
// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit>::~BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit>
namespace f4m_140281da0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTFactoryManager_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140281da0

// @f4 0x140281da0
// BSTHashMap<BSFixedString,IBSTCreator<MovementAgent> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<MovementAgent> const *,64,BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap<B   bsthashmap.h:460
namespace f4m_140281db0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTHashMap_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140281db0

// @f4 0x140281db0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<MovementAgent> const *,64,BSTScatterTableDefaultHashPolicy>::ScatterTabl   bsthashmap.h:163
namespace f4m_140281dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTHashMapBase_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140281dc0

// @f4 0x140281dc0
// BSTScatterTable<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTStaticHashMapBase<BSFixedString,IBSTCreator<MovementAgent> const *,
namespace f4m_140281dd0 {
void BSTScatterTableBase_dtor();

void BSTScatterTable_dtor(void)
{
    BSTScatterTableBase_dtor();
    return;
}
}   // namespace f4m_140281dd0

// @f4 0x140281dd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedS   bstscattertable.h:1024
namespace f4m_140281de0 {
struct BSFixedString {
    ~BSFixedString();
};

struct ScatterEntry140281de0 {
    BSFixedString key;
    uint64_t val;
    ScatterEntry140281de0* next;
};

void BSTScatterTableKernel_NoOpFunctor(ScatterEntry140281de0* a_entry, uint64_t* a_val);

struct Pad64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct Pad512 {
    Pad64 b0, b1, b2, b3, b4, b5, b6, b7;
};

struct ScatterTable140281de0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0c;
    Pad512 p10;
    Pad512 p210;
    Pad512 p410;
    uint64_t p610;
    ScatterEntry140281de0* entries;

    void BSTScatterTableBase_dtor();
};

void ScatterTable140281de0::BSTScatterTableBase_dtor() {
    ScatterEntry140281de0* cur = entries;
    if (cur != nullptr) {
        uint32_t n = capacity;
        while (n != 0) {
            --n;
            if (cur->next != nullptr) {
                BSTScatterTableKernel_NoOpFunctor(cur, &cur->val);
                cur->next = nullptr;
                cur->key.~BSFixedString();
            }
            ++cur;
        }
        capacity = 0;
        freeCount = 0;
        entries = nullptr;
        unk0c = 0;
    } else {
        capacity = 0;
        freeCount = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_140281de0

// @f4 0x140281f20
// AutoRegisterCreator<MovementHandlerAgentAnimationDriven,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140281f30 {
class MovementAgent;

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
//   AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140281f30

// @f4 0x140281f70
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140281f80 {
class MovementAgent;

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
//   AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterFactory_BSTDerivedCreator_MovementHandlerAgentAnimationDriven_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140281f80

// @f4 0x140281fc0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnimationDriven>::`scalar deleting destructor'
namespace f4m_140281fd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69048;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69048;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140281fd0

// @f4 0x140282010
// BSTDerivedCreator<MovementHandlerAgentAnimationDriven,MovementAgent>::`scalar deleting destructor'
namespace f4m_140282020 {
class MovementAgent;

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

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140282020

// @f4 0x140282060
// BSTScatterTableEntry<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140282070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140282070

// @f4 0x1402820c0
// IBSTCreator<MovementAgent>::`scalar deleting destructor'
namespace f4m_1402820d0 {
class MovementAgent;

// Interface of a factory that creates products of one type.
template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Deleting destructor of the movement-agent creator interface.
IBSTCreator<MovementAgent>* IBSTCreator_scalar_deleting_destructor(IBSTCreator<MovementAgent>* creator, unsigned int flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1402820d0

// @f4 0x140282110
// MovementHandlerAgentAnimationDriven::`scalar deleting destructor'
namespace f4m_140282120 {
extern "C" void MovementHandlerAgent_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" char DAT_142c68fa8[];
extern "C" char DAT_142c69020[];
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

struct MovementHandlerAgentAnimationDriven_140282120 {
    void* vtable0;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

extern "C" MovementHandlerAgentAnimationDriven_140282120* MovementHandlerAgentAnimationDriven_scalar_deleting_destructor(MovementHandlerAgentAnimationDriven_140282120* self, uint32_t flags)
{
    void* vt0 = DAT_142c68fa8;
    uint32_t f = flags;
    void* vt18 = DAT_142c69020;
    MovementHandlerAgentAnimationDriven_140282120* obj = self;
    self->vtable0 = vt0;
    self->vtable18 = vt18;
    if (self->unk58 != nullptr) {
        self->unk58 = nullptr;
    }
    MovementHandlerAgent_dtor(self);
    if (f & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00 ? (void*)&DAT_1438cce00 : (void*)&DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_140282120

// @f4 0x1402821b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixe   bstscattertable.h:209
namespace f4m_1402821c0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1402821c0

// @f4 0x1402822a0
// BSTDerivedCreator<MovementHandlerAgentAnimationDriven,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_1402822b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_1402822b0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1402822c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixe   bstscattertable.h:211
namespace f4m_1402822d0 {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace f4m_1402822d0

// @f4 0x1402822d0
// MovementVector::GetDirection   movementtypes.h:106
namespace f4m_1402822e0 {
void MovementUtils_ComputeDirectionFromEulerAngles();

void MovementVector_GetDirection(void)
{
    MovementUtils_ComputeDirectionFromEulerAngles();
    return;
}
}   // namespace f4m_1402822e0

// @f4 0x1402822e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixe   bstscattertable.h:236
namespace f4m_1402822f0 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorMovementAgentEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorMovementAgentEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<MovementAgent>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorMovementAgentEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorMovementAgentEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorMovementAgentEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorMovementAgentEntry* BSFixedStringIBSTCreatorMovementAgentEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorMovementAgentEntry* entries)
{
    BSFixedStringIBSTCreatorMovementAgentEntry* entry = nullptr;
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
}   // namespace f4m_1402822f0

// @f4 0x1402823a0
// MovementVector::MakeVector   movementtypes.h:192
namespace f4m_1402823b0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void MovementUtils_ComputeDirectionFromEulerAngles();

struct Vector3_1402823b0 {
    float x;
    float y;
    float z;
};

struct Scaler_1402823b0 {
    char unk00[0x10];
    float scale;
};

void MovementVector_MakeVector(Scaler_1402823b0* scaler, Vector3_1402823b0* vector)
{
    if (!(0.0f >= scaler->scale))
    {
        MovementUtils_ComputeDirectionFromEulerAngles();
        float s = scaler->scale;
        vector->x *= s;
        vector->y *= s;
        vector->z *= s;
    }
    else
    {
        vector->x = NiPoint3_ZERO;
        vector->y = DAT_145c08da4;
        vector->z = DAT_145c08da8;
    }
}
}   // namespace f4m_1402823b0

// @f4 0x140282430
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixe   bstscattertable.h:148
namespace f4m_140282440 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140282440

// @f4 0x140282440
// IMovementMotionDrivenControl::QClassType   imovementmotiondrivencontrol.h:41
namespace f4m_140282450 {
// src: reasoned name

extern unsigned char IMovementMotionDrivenControl_TypeString[];

void* IMovementMotionDrivenControl_QClassType()
{
    return IMovementMotionDrivenControl_TypeString;
}
}   // namespace f4m_140282450

// @f4 0x140282450
// MovementVector::QEulerAngles   movementtypes.h:114
namespace f4m_140282460 {
// Returns the object itself.
void* MovementVector_QEulerAngles(void* self) { return self; }
}   // namespace f4m_140282460

// @f4 0x140282460
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140282470 {
// src: PC_PDB_2019 0x140282470
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MovementAgent;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436de5ec;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436de5ec), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<MovementAgent>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e148c;
extern uint32_t DAT_1458e1ab8;
extern FactoryInstance DAT_1458e1490;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e148c;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e148c, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e148c;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e1ab8 & 1))
    {
        DAT_1458e1ab8 |= 1;
        new (&DAT_1458e1490) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e148c = 2;
    }
    return DAT_1458e1490;
}
}   // namespace f4m_140282470

// @f4 0x1402825c0
// BSPathingStream::Trait<NiPoint3>::Read   bspathingstreamhelper.h:321
namespace f4m_1402825d0 {
struct VTable_140281680 {
    void* unk00;
    void (*func08)(void* self, void* out);
};

struct Object_140281680 {
    VTable_140281680* vtable;
};

extern "C" bool BSPathingStream_Trait_Read(Object_140281680* self, uint8_t* out)
{
    self->vtable->func08(self, out);
    self->vtable->func08(self, out + 4);
    self->vtable->func08(self, out + 8);
    return true;
}
}   // namespace f4m_1402825d0

// @f4 0x140282600
// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_140282610 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl(&member, first, &second);
    return true;
}
}   // namespace f4m_140282610

// @f4 0x140282620
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedS   bstscattertable.h:916
namespace f4m_140282630 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_140282630

// @f4 0x1402826e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixe   bstscattertable.h:370
namespace f4m_1402826f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402826f0

// @f4 0x140282830
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementAgent> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedS   bstscattertable.h:1077
namespace f4m_140282840 {
struct MovementAgent;
struct BSFixedString;
struct IBSTCreator;
struct NoOpPreviousValueFunctor
{
    uint8_t unused;
};

struct BSTScatterTableBase_282840
{
    uint8_t pad0[0x618];
    void* entries;
};

extern "C" void BSCRC32_GenerateCRC(unsigned int* hash, const void* key, unsigned int seed);
extern "C" bool BSTScatterTableKernel_SetAt(void* table, void* entries, unsigned int hash, const void* key,
                              const void* value, NoOpPreviousValueFunctor* functor);
extern "C" void BSTScatterTableBase_Rehash(void* table);

// src: PC_PDB_2019 0x140282840
void BSTScatterTableBase_282840_SetAtImpl(BSTScatterTableBase_282840* table, const BSFixedString* key,
                                          IBSTCreator const* const* value)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, *(const void**)key, 0);
    unsigned int hash = hashOut;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, &functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, &functor));
    }
}
}   // namespace f4m_140282840

// @f4 0x1402828c0
// MovementVector::SetDirection   movementtypes.h:148
namespace f4m_1402828d0 {
// src: PC_PDB_2019 layout of MovementVector
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 0x1402828d0
class MovementVector
{
public:
    void SetDirection(const NiPoint3& arDirection);

private:
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x1402828d0
void MovementVector::SetDirection(const NiPoint3& arDirection)
{
    // Q14: Save the horizontal components in this order before computing the angles.
    const __m128 y = _mm_load_ss(&arDirection.y);
    const __m128 x = _mm_load_ss(&arDirection.x);
    const __m128 xSquared = _mm_mul_ss(x, x);
    const __m128 ySquared = _mm_mul_ss(y, y);
    const float horizontalLength = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(xSquared, ySquared)));
    const float pitch = -atan2f(arDirection.z, horizontalLength);
    EulerAngles.y = 0.0f;
    EulerAngles.x = pitch;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
}
}   // namespace f4m_1402828d0

// @f4 0x140282930
// MovementVector::SetDirectionAndSpeed   movementtypes.h:185
namespace f4m_140282940 {
extern "C" float atan2f(float, float);

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class MovementVector {
public:
    void SetDirectionAndSpeed(const NiPoint3& arDirectionAndSpeed);
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x140282940
void MovementVector::SetDirectionAndSpeed(const NiPoint3& arDirectionAndSpeed) {
    const __m128 vx = _mm_load_ss(&arDirectionAndSpeed.x);
    const __m128 vy = _mm_load_ss(&arDirectionAndSpeed.y);
    const __m128 vz = _mm_load_ss(&arDirectionAndSpeed.z);
    const __m128 planarSquared = _mm_add_ss(_mm_mul_ss(vx, vx), _mm_mul_ss(vy, vy));
    fSpeed = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(planarSquared, _mm_mul_ss(vz, vz))));

    // Q14: Read y before x and keep the horizontal length in a scalar temporary.
    const __m128 y = _mm_load_ss(&arDirectionAndSpeed.y);
    const __m128 x = _mm_load_ss(&arDirectionAndSpeed.x);
    const float z = arDirectionAndSpeed.z;
    const __m128 horizontalSquared = _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y));
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ps(horizontalSquared));
    EulerAngles.x = -atan2f(z, horizontal);
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
}
}   // namespace f4m_140282940

// @f4 0x140282a40
// BSPathingStream::Trait<NiPoint3>::Write   bspathingstreamhelper.h:314
namespace f4m_140282a50 {
struct Vector3
{
    float x;
    float y;
    float z;
};

class FloatWriter
{
public:
    virtual ~FloatWriter();
    virtual void WriteFloat(float value);
};

bool BSPathingStream_Trait_Write(FloatWriter* writer, const Vector3& vector)
{
    writer->WriteFloat(vector.x);
    writer->WriteFloat(vector.y);
    writer->WriteFloat(vector.z);
    return true;
}
}   // namespace f4m_140282a50

// @f4 0x1429be750
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429be760 {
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
}   // namespace f4m_1429be760

// @f4 0x1429be780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429be790 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429be790

// @f4 0x1429be790
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429be7a0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429be7a0

// @f4 0x1429be7a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429be7b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429be7b0

// @f4 0x1429be7c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429be7d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429be7d0

// @f4 0x1429be7e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429be7f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429be7f0

// @f4 0x1429be910
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429be920 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429be920

// @f4 0x1429be930
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429be940 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429be940

// @f4 0x1429be950
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429be960 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429be960

// @f4 0x142b61750
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b61760 {
class BSHandleRefObject142b61760 {
public:
    virtual ~BSHandleRefObject142b61760();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61760 {
    BSHandleRefObject142b61760* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61760 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61760()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61760* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61760* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61760

// @f4 0x142b617b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b617c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b617c0

// @f4 0x142b617c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b617d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b617d0

// @f4 0x142b617d0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentAnimationDriven''
namespace f4m_142b617e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1458e1478;

void destroy_autoRegisterMovementHandlerAgentAnimationDriven()
{
    DAT_1458e1478 = &DAT_142c69048;
}
}   // namespace f4m_142b617e0

// @f4 0x142b617e0
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b617f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1498;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_1458e1498); }
}   // namespace f4m_142b617f0

// @f4 0x142b617f0
// `MovementHandlerAgentAnimationDriven::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142b61800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142b61800
