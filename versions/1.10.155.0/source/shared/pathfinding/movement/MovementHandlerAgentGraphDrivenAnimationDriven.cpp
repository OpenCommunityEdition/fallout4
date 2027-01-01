#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140282b00
// MovementHandlerAgentGraphDrivenAnimationDriven::MovementHandlerAgentGraphDrivenAnimationDriven   movementhandleragentgraphdrivenanimationdriven.cpp:32
namespace f4m_140282b10 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* DAT_142c69118[];
void MovementHandlerAgent_ctor(Object* apThis);
extern void* DAT_142c69190[];

Object* MovementHandlerAgentGraphDrivenAnimationDriven_ctor(Object* apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis->pVtable = DAT_142c69118;
	apThis->pVtable18 = DAT_142c69190;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_140282b10

// @f4 0x140282b70
// MovementHandlerAgentGraphDrivenAnimationDriven::Activate   movementhandleragentgraphdrivenanimationdriven.cpp:43
namespace f4m_140282b80 {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : handle(o.handle) {}
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& o) : Handle(o) {}
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

class TESForm {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual TESObjectREFR* AsReference();

    static TESForm* GetFormByNumericID(uint32_t id);
};

class SubObj {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void Reset(uint32_t arg);
};

class Container {
public:
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual SubObj* Find(void* key);
};

class IdProvider {
public:
    virtual void V0();
    virtual uint32_t GetFormID();
};

extern "C" char IMovementMotionDrivenControl_TypeString[];
extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

struct Target {
    uint8_t pad00[0x10];
    IdProvider* provider;
    uint8_t pad18[8];
    uint32_t state20;
    uint32_t pad24;
    Container* container28;
    BSUntypedPointerHandle<21, 5> handle30;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_Activate(Target* self) {
    self->state20 = 0;
    if (self->container28) {
        SubObj* sub = self->container28->Find(IMovementMotionDrivenControl_TypeString);
        if (sub) {
            sub->Reset(0);
            self->state20 = 1;
        }
    }
    uint32_t formId = self->provider->GetFormID();
    TESForm* form = TESForm::GetFormByNumericID(formId);
    TESObjectREFR* refr = nullptr;
    self->handle30 = (form && (refr = form->AsReference()) != nullptr)
                         ? static_cast<BSUntypedPointerHandle<21, 5>>(refr->GetHandle())
                         : BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140282b80

// @f4 0x140282c20
// MovementHandlerAgentGraphDrivenAnimationDriven::Deactivate   movementhandleragentgraphdrivenanimationdriven.cpp:63
namespace f4m_140282c30 {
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
    MovementAnimationGraph* graph;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_Deactivate(AnimationMovementHandler* handler)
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
}   // namespace f4m_140282c30

// @f4 0x140282c80
// MovementHandlerAgentGraphDrivenAnimationDriven::RegisterWithController   movementhandleragentgraphdrivenanimationdriven.cpp:76
namespace f4m_140282c90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_RegisterWithController(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_140282c90

// @f4 0x140282c90
// MovementHandlerAgentGraphDrivenAnimationDriven::UnregisterWithController   movementhandleragentgraphdrivenanimationdriven.cpp:83
namespace f4m_140282ca0 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_UnregisterWithController(Obj* self) { self->m_value = 0; }
}   // namespace f4m_140282ca0

// @f4 0x140282ca0
// MovementHandlerAgentGraphDrivenAnimationDriven::GetAgentType   movementhandleragentgraphdrivenanimationdriven.cpp:90
namespace f4m_140282cb0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_1458e1af0;
extern FixedString typeString_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QClassAgentType_2_destroy_typeString();

// The handler agent name, built on first use and released at exit.
const FixedString* MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentType()
{
    if (!(DAT_1458e1af0 & 1))
    {
        DAT_1458e1af0 |= 1;
        BSFixedString_ctor(&typeString_f, "Graph Driven Animation Driven Handler Agent");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return &typeString_f;
}
}   // namespace f4m_140282cb0

// @f4 0x140282d00
// MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType   movementhandleragentgraphdrivenanimationdriven.cpp:97
namespace f4m_140282d10 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

extern FixedString typeString_f;
extern uint32_t DAT_1458e1af0;

void BSFixedString_ctor(FixedString* name, const char* text);
int atexit_f(void (*cleanup)());
void QClassAgentType_2_destroy_typeString();

FixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType()
{
    if (!(DAT_1458e1af0 & 1))
    {
        DAT_1458e1af0 |= 1;
        BSFixedString_ctor(&typeString_f, "Graph Driven Animation Driven Handler Agent");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return &typeString_f;
}
}   // namespace f4m_140282d10

// @f4 0x140282d60
// MovementHandlerAgentGraphDrivenAnimationDriven::GetAgentSaveType   movementhandleragentgraphdrivenanimationdriven.cpp:105
namespace f4m_140282d70 {
// Graph-driven, animation-driven movement agent handler (RTTI).
class MovementHandlerAgentGraphDrivenAnimationDriven
{
public:
    virtual unsigned char MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentSaveType();
};

// Movement agent type code reported by this handler.
unsigned char MovementHandlerAgentGraphDrivenAnimationDriven::MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentSaveType()
{
    return 0x83;
}
}   // namespace f4m_140282d70

// @f4 0x140282d70
// MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentSaveType   movementhandleragentgraphdrivenanimationdriven.cpp:112
namespace f4m_140282d80 {
// Returns a fixed byte value.
unsigned char MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentSaveType() { return 0x83; }
}   // namespace f4m_140282d80

// @f4 0x140282e90
// MovementHandlerAgentGraphDrivenAnimationDriven::UpdateLargeDelta   movementhandleragentgraphdrivenanimationdriven.cpp:146
namespace f4m_140282ea0 {
// Does nothing (an empty override or callback).
void MovementHandlerAgentGraphDrivenAnimationDriven_UpdateLargeDelta()
{
}
}   // namespace f4m_140282ea0

// @f4 0x140282ea0
// MovementHandlerAgentGraphDrivenAnimationDriven::SaveGame   movementhandleragentgraphdrivenanimationdriven.cpp:153
namespace f4m_140282eb0 {
struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct TargetObject
{
    void** vtable;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_SaveGame(SourceObject* source, TargetObject* target)
{
    ((void (*)(TargetObject*, uint32_t))target->vtable[4])(target, source->unk20);
}
}   // namespace f4m_140282eb0

// @f4 0x140282ec0
// MovementHandlerAgentGraphDrivenAnimationDriven::LoadGame   movementhandleragentgraphdrivenanimationdriven.cpp:160
namespace f4m_140282ed0 {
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
class Unknown140282ed0InterfaceID;
extern const Unknown140282ed0InterfaceID IMovementMotionDrivenControl_TypeString;

// A movement interface that can be turned on and off.
class Unknown140282ed0Interface {
public:
    virtual ~Unknown140282ed0Interface();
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
    virtual Unknown140282ed0Interface* QueryInterface(const Unknown140282ed0InterfaceID& arID);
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

// A movement handler driven by the animation graph.  src: PC_PDB_2019 MovementHandlerAgentGraphDrivenAnimationDriven
class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent {
public:
    // src: PC_PDB_2019 MovementHandlerAgentGraphDrivenAnimationDriven::StateData
    struct StateData {
        enum TRANSITION_STATE {
        };

        void Read(BSPathingStreamRead& arStream)
        {
            uint32_t uiState;
            arStream.ReadUInt32(uiState);
            eTransitionState = static_cast<TRANSITION_STATE>(uiState);
        }

        TRANSITION_STATE eTransitionState;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSPointerHandle<TESObjectREFR> hRefr;
};

// Reads the transition state; outside state 1 the switched interface is turned on again.  src: PC_PDB_2019 0x140282ed0
void MovementHandlerAgentGraphDrivenAnimationDriven::LoadGame(BSPathingStreamRead& arStream)
{
    State.Read(arStream);
    if (State.eTransitionState != 1 && pRegisterInterface) {
        Unknown140282ed0Interface* pInterface = pRegisterInterface->QueryInterface(IMovementMotionDrivenControl_TypeString);
        if (pInterface) {
            pInterface->SetEnabled(true);
        }
    }
}
}   // namespace f4m_140282ed0

// @f4 0x140282f30
// <lambda_d759a5145b682542b82263feb4482798>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140282f40 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d759a514_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140282f40

// @f4 0x140282fb0
// <lambda_a654efd8e84e1d9f169b618ba925bd8a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140282fc0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a654efd8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140282fc0

// @f4 0x140283040
// <lambda_f54a845fcf3ce46f8520e1d741ec5abf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140283050 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f54a845f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140283050

// @f4 0x140283090
// <lambda_f54a845fcf3ce46f8520e1d741ec5abf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402830a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f54a845f(ManagedObject* const& object)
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
}   // namespace f4m_1402830a0

// @f4 0x140283110
// <lambda_5edcf983596c17ab456fa01843a41c99>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140283120 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_5edcf983_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140283120

// @f4 0x140283130
// <lambda_5edcf983596c17ab456fa01843a41c99>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140283140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5edcf983(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140283140

// @f4 0x140283160
// BSPathingStreamRead::ReadEnum<enum MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE>   bspathingstream.h:142
namespace f4m_140283170 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140283170 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source140283170* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140283170

// @f4 0x140283190
// AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven,BSTCrea   bstcreatefactory.h:124
namespace f4m_1402831a0 {
class BSFixedString;
class MovementAgent;
class MovementHandlerAgentGraphDrivenAnimationDriven;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor(const BSFixedString& key);
};

typedef AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > GraphDrivenMovementCreator;

template <>
GraphDrivenMovementCreator* GraphDrivenMovementCreator::AutoRegisterCreator_ctor(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1402831a0

// @f4 0x1402831e0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<Mov   bstfactory.h:205
namespace f4m_1402831f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c691d8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentGraphDrivenAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c691d8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1402831f0

// @f4 0x140283230
// AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>::AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>   movementagent.h:166
namespace f4m_140283240 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString,MovementAgent,64> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven> // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterCreator specializations.
extern char DAT_142c691d8[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char DAT_142c69218[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance();                                   // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void MovementAgent_RegisterSaveType(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<...>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
Creator* AutoRegisterMovementAgentCreator_ctor(Creator* thisObj, const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    Creator* registeredCreator = thisObj;
    thisObj->vftable = &DAT_142c691d8;

    FactoryManager* instance = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = &DAT_142c69218;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return thisObj;
}
}   // namespace f4m_140283240

// @f4 0x140283310
// AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140283320 {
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
//   AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentGraphDrivenAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_140283320

// @f4 0x140283360
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140283370 {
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

// src: RTTI (AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>> vtable slot 0,
// the scalar deleting destructor)
IBSTCreator<MovementAgent>* MovementHandlerAgentGraphDrivenAnimationDrivenCreator_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_140283370

// @f4 0x1402833b0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>::`scalar deleting destructor'
namespace f4m_1402833c0 {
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
}   // namespace f4m_1402833c0

// @f4 0x140283400
// BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven,MovementAgent>::`scalar deleting destructor'
namespace f4m_140283410 {
class MovementAgent;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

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

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_destructor(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementAgent>;
}   // namespace f4m_140283410

// @f4 0x140283450
// MovementHandlerAgentGraphDrivenAnimationDriven::`scalar deleting destructor'
namespace f4m_140283460 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	char pad20[0x8];
	unsigned __int64 u28;
};
extern void* DAT_142c69118[];
extern void* DAT_142c69190[];
void MovementHandlerAgent_dtor(Object* apThis);

Object* MovementHandlerAgentGraphDrivenAnimationDriven_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c69118;
	apThis->u28 = 0;
	apThis->pVtable18 = DAT_142c69190;
	MovementHandlerAgent_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140283460

// @f4 0x1402834d0
// BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1402834e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentGraphDrivenAnimationDriven@@6B@
extern const void* const DAT_142c69118[];
// src: RTTI vtable ??_7MovementHandlerAgentGraphDrivenAnimationDriven@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142c69190[];

// MovementHandlerAgentGraphDrivenAnimationDriven (src: RTTI), 0x38 bytes
struct MovementHandlerAgentGraphDrivenAnimationDriven {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    uint32_t field20;
    char unknown24[0x04];
    uint64_t field28;
    uint32_t field30;
    char unknown34[0x04];
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentGraphDrivenAnimationDriven* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentGraphDrivenAnimationDriven)
MovementHandlerAgentGraphDrivenAnimationDriven* CreateMovementHandlerAgentGraphDrivenAnimationDriven()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentGraphDrivenAnimationDriven* object = static_cast<MovementHandlerAgentGraphDrivenAnimationDriven*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentGraphDrivenAnimationDriven), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_142c69118;
        object->vtableIMovementHandlerAgent = DAT_142c69190;
        object->field20 = 0;
        object->field28 = 0;
        object->field30 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1402834e0

// @f4 0x140283550
// BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_140283560 {
class MovementHandlerAgentGraphDrivenAnimationDriven
{
public:
    virtual ~MovementHandlerAgentGraphDrivenAnimationDriven();
};

class MovementHandlerAgentGraphDrivenAnimationDrivenCreator
{
public:
    void BSTDerivedCreator_Destroy(MovementHandlerAgentGraphDrivenAnimationDriven* agent);
};

void MovementHandlerAgentGraphDrivenAnimationDrivenCreator::BSTDerivedCreator_Destroy(MovementHandlerAgentGraphDrivenAnimationDriven* agent)
{
    delete agent;
}
}   // namespace f4m_140283560

// @f4 0x140283570
// IMovementState::GetMovementRotation   imovementstate.h:99
namespace f4m_140283580 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void IMovementState_GetMovementRotation(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_140283580

// @f4 0x140283580
// IMovementState::GetRotationSpeed   imovementstate.h:98
namespace f4m_140283590 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void IMovementState_GetRotationSpeed(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_140283590

// @f4 0x1429be970
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429be980 {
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
}   // namespace f4m_1429be980

// @f4 0x1429be9a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429be9b0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429be9b0

// @f4 0x1429be9b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429be9c0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429be9c0

// @f4 0x1429be9c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429be9d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429be9d0

// @f4 0x1429be9e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429be9f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429be9f0

// @f4 0x1429bea00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bea10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bea10

// @f4 0x1429beb30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429beb40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429beb40

// @f4 0x1429beb50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429beb60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429beb60

// @f4 0x1429beb70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429beb80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429beb80

// @f4 0x142b61800
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b61810 {
class BSHandleRefObject142b61810 {
public:
    virtual ~BSHandleRefObject142b61810();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61810 {
    BSHandleRefObject142b61810* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61810 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61810()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61810* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61810* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61810

// @f4 0x142b61860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b61870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b61870

// @f4 0x142b61870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b61880

// @f4 0x142b61880
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven''
namespace f4m_142b61890 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1458e1ae0;

void destroy_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven()
{
    DAT_1458e1ae0 = &DAT_142c69048;
}
}   // namespace f4m_142b61890

// @f4 0x142b61890
// `MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142b618a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142b618a0
