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
