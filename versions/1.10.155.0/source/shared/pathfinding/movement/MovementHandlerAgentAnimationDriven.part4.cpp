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

// @f4 0x142b617f0
// `MovementHandlerAgentAnimationDriven::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142b61800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142b61800
