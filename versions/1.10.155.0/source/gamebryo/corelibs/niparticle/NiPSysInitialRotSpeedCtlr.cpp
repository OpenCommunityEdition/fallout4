#include "f4_common.h"


// @f4 0x141c74690
// NiPSysInitialRotSpeedCtlr::CreateClone   nipsysinitialrotspeedctlr.cpp:61
namespace f4m_141c746a0 {
// NiPSysInitialRotSpeedCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2b688;  // NiPSysInitialRotSpeedCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c746a0
{
	explicit ContextSave_FUN_141c746a0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysInitialRotSpeedCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysInitialRotSpeedCtlr_CreateClone(NiPSysInitialRotSpeedCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c746a0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysInitialRotSpeedCtlr), 0, false);
	NiPSysInitialRotSpeedCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysInitialRotSpeedCtlr*)memory;
		clone->vtbl = &DAT_142e2b688;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c746a0

// @f4 0x141c74770
// NiPSysInitialRotSpeedCtlr::LoadBinary   nipsysinitialrotspeedctlr.cpp:76
namespace f4m_141c74780 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysInitialRotSpeedCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c74780

// @f4 0x141c74780
// NiPSysInitialRotSpeedCtlr::LinkObject   nipsysinitialrotspeedctlr.cpp:81
namespace f4m_141c74790 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysInitialRotSpeedCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c74790

// @f4 0x141c74790
// NiPSysInitialRotSpeedCtlr::RegisterStreamables   nipsysinitialrotspeedctlr.cpp:86
namespace f4m_141c747a0 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysInitialRotSpeedCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c747a0

// @f4 0x141c747a0
// NiPSysInitialRotSpeedCtlr::SaveBinary   nipsysinitialrotspeedctlr.cpp:91
namespace f4m_141c747b0 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysInitialRotSpeedCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c747b0

// @f4 0x141c747b0
// NiPSysInitialRotSpeedCtlr::IsEqual   nipsysinitialrotspeedctlr.cpp:96
namespace f4m_141c747c0 {
// src: PC_PDB_2019 0x141c747c0
class NiObject;

class NiPSysInitialRotSpeedCtlr
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: reasoned from the inherited equality check
extern "C" bool NiPSysModifierFloatCtlr_IsEqual(NiPSysInitialRotSpeedCtlr* controller, NiObject* pkObject);

// src: PC_PDB_2019 0x141c747c0
bool NiPSysInitialRotSpeedCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr_IsEqual(this, pkObject);
}
}   // namespace f4m_141c747c0

// @f4 0x141c747c0
// NiPSysInitialRotSpeedCtlr::CreateObject   nipsysinitialrotspeedctlr.cpp:73
namespace f4m_141c747d0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct NiPSysInitialRotSpeedCtlr;

void NiPSysModifierFloatCtlr_ctor(NiPSysInitialRotSpeedCtlr* controller) throw(); // base class constructor

// src: RTTI
struct NiPSysInitialRotSpeedCtlr
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysInitialRotSpeedCtlr() {}
    virtual void unk00();

    uint8_t unk08[0x58];
};

// Creates a controller in memory context 0x3E.
NiPSysInitialRotSpeedCtlr* NiPSysInitialRotSpeedCtlr_CreateObject()
{
    MemoryContextScope scope(0x3E);
    NiPSysInitialRotSpeedCtlr* controller =
        static_cast<NiPSysInitialRotSpeedCtlr*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(NiPSysInitialRotSpeedCtlr), 0, false));
    if (controller)
    {
        NiPSysModifierFloatCtlr_ctor(controller);
        controller->NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr();
        return controller;
    }
    return NULL;
}
}   // namespace f4m_141c747d0

// @f4 0x141c74870
// NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr   nipsysinitialrotspeedctlr.cpp:25
namespace f4m_141c74880 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2b688[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysInitialRotSpeedCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysInitialRotSpeedCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor_2(this);
    vftable = DAT_142e2b688;
    return this;
}
}   // namespace f4m_141c74880

// @f4 0x141c748a0
// NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr   nipsysinitialrotspeedctlr.cpp:29
namespace f4m_141c748b0 {
struct DispatchObject141c748b0 { const void* dispatch; };
extern const char DAT_142e2b688[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c748b0* self);

DispatchObject141c748b0* NiPSysInitialRotSpeedCtlr_ctor_2(DispatchObject141c748b0* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e2b688;
    return self;
}
}   // namespace f4m_141c748b0

// @f4 0x141c748d0
// NiPSysInitialRotSpeedCtlr::InterpTargetIsCorrectType   nipsysinitialrotspeedctlr.cpp:34
namespace f4m_141c748e0 {
extern "C" extern const void* NiPSysRotationModifier_ms_RTTI[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool NiPSysModifierCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2);

bool NiPSysInitialRotSpeedCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysRotationModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c748e0

// @f4 0x141c74970
// NiPSysInitialRotSpeedCtlr::GetTargetFloatValue   nipsysinitialrotspeedctlr.cpp:48
namespace f4m_141c74980 {
struct Inner_141c74980
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

struct Object_141c74980
{
    void NiPSysInitialRotSpeedCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c74980* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c74980::NiPSysInitialRotSpeedCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c74980

// @f4 0x141c74980
// NiPSysInitialRotSpeedCtlr::SetTargetFloatValue   nipsysinitialrotspeedctlr.cpp:53
namespace f4m_141c74990 {
// NiPSysInitialRotSpeedCtlr_SetTargetFloatValue: sets the float at +0x30 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c74990 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    float    value;  // 30
};

struct Object_141c74990 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_141c74990* inner;  // 58

    void NiPSysInitialRotSpeedCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c74990::NiPSysInitialRotSpeedCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c74990

// @f4 0x141c74990
// CreateNS_NiPSysInitialRotSpeedCtlr::Create   nipsysinitialrotspeedctlr.cpp:73
namespace f4m_141c749a0 {
void NiPSysInitialRotSpeedCtlr_CreateObject();

void CreateNS_NiPSysInitialRotSpeedCtlr_Create(void)
{
    NiPSysInitialRotSpeedCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c749a0

// @f4 0x141c749a0
// NiPSysInitialRotSpeedCtlr::~NiPSysInitialRotSpeedCtlr
namespace f4m_141c749b0 {
void NiPSysModifierCtlr_dtor();

void NiPSysInitialRotSpeedCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c749b0

// @f4 0x141c749b0
// NiPSysInitialRotSpeedCtlr::`scalar deleting destructor'
namespace f4m_141c749c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysInitialRotSpeedCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifierCtlr_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c749c0

// @f4 0x141c74a20
// NiPSysInitialRotSpeedCtlr::GetRTTI   nipsysinitialrotspeedctlr.h:24
namespace f4m_141c74a30 {
struct NiRTTI;
extern const NiRTTI NiPSysInitialRotSpeedCtlr_ms_RTTI;

class NiPSysInitialRotSpeedCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotSpeedCtlr::GetRTTI() const
{
    return &NiPSysInitialRotSpeedCtlr_ms_RTTI;
}
}   // namespace f4m_141c74a30

// @f4 0x141c74a30
// NiPSysRotationModifier::SetInitialRotSpeed   nipsysrotationmodifier.inl:21
namespace f4m_141c74a40 {
// movss dword ptr [rcx + 0x30], xmm1. // src: reasoned name

void NiPSysRotationModifier_SetInitialRotSpeed(void* self, float a1)
{
    *(float*)((char*)self + 0x30) = a1;
}
}   // namespace f4m_141c74a40

// @f4 0x142af3930
// `dynamic initializer for 'NiPSysInitialRotSpeedCtlr::ms_RTTI''   nipsysinitialrotspeedctlr.cpp:20
namespace f4m_142af3940 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotSpeedCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotSpeedCtlr type by name.  src: STRING "NiPSysInitialRotSpeedCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotSpeedCtlr_ms_RTTI, "NiPSysInitialRotSpeedCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3940
