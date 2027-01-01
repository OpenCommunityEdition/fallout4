#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x141184b10
// IsEquippingItem   combatbehaviormovementtree.cpp:95
namespace f4m_141184b20 {
struct AIProcess;
struct Actor;
bool AIProcess_IsItemQueued(AIProcess *);
bool AIProcess_CurrentlyLoadingWeaponSet(AIProcess *);
bool Actor_CanDrawWeapon(Actor *);

// src: CommonLibF4 Actor::currentProcess and ActorState::weaponState.
struct EquipActorView {
  uint8_t referenceAndActorInterfaces[0x128];
  const void *stateVtable;
  uint32_t movementFlags;
  uint32_t equipmentFlags;
  uint8_t eventInterfacesAndActorData[0x300 - 0x138];
  AIProcess *currentProcess;
  bool WantsToDraw() const { return (equipmentFlags & 0x0eu) == 2; }
};
static_assert(offsetof(EquipActorView, currentProcess) == 0x300,
              "Actor process");

// src: callback negated by the combat movement tree's Wait for Equip node.
bool ShouldWaitForEquip(Actor *actor) {
  const EquipActorView *state = reinterpret_cast<const EquipActorView *>(actor);
  return AIProcess_IsItemQueued(state->currentProcess) ||
         AIProcess_CurrentlyLoadingWeaponSet(state->currentProcess) ||
         (state->WantsToDraw() && Actor_CanDrawWeapon(actor));
}
}   // namespace f4m_141184b20

// @f4 0x141185c90
// <lambda_3f0b0e5ccca44f0ad3518dc1bdeeda1e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141185ca0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3f0b0e5c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141185ca0

// @f4 0x141185da0
// <lambda_b7713add7231389e1d59c6f32359527d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141185db0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b7713add_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141185db0

// @f4 0x141185dc0
// <lambda_b7713add7231389e1d59c6f32359527d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141185dd0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_b7713add(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141185dd0

// @f4 0x141187630
// CombatBehaviorTreeMovement::CombatBehaviorTreeMovement   combatbehaviormovementtree.cpp:104
namespace f4m_141187640 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMovement (src: RTTI)
extern const void* const DAT_142d73920[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Movement": constructor of CombatBehaviorTreeMovement
CombatBehaviorTreeMovement* ConstructCombatBehaviorTreeMovement(CombatBehaviorTreeMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "Movement");
    tree->vtable = DAT_142d73920;
    return tree;
}
}   // namespace f4m_141187640

// @f4 0x141187d40
// CombatBehaviorTreeNodeObject1<CombatBehaviorIdle,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >::Enter   combatbehaviortreenode.inl:107
namespace f4m_141187d50 {
// Appends the value produced by a node's expression to that node's value array.
// src: RTTI (CombatBehaviorTreeNodeObject1<CombatBehaviorIdle,
//   CombatBehaviorExpression<CombatBehaviorFunc1<SettingT<GameSettingCollection>*(void)>>>),
//   virtual slot 2
struct CombatBehaviorNode {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float (*const evaluate)(void* context); // 0x28
    void* const context;                    // 0x30
};

struct ValueArray {
    void* data;        // 0x00
    uint32_t capacity; // 0x08
    uint32_t size;     // 0x0c
};

extern "C" {
void CombatBehaviorStack_CheckBuffer(ValueArray* array, uint32_t needed);
void CombatBehaviorIdle_ctor(void* slot, float value);
}

void AppendEvaluatedValue(CombatBehaviorNode* self, ValueArray* array)
{
    uint32_t newSize = array->size + 8;
    CombatBehaviorStack_CheckBuffer(array, newSize);
    uint32_t index = array->size;
    array->size = newSize;
    void* slot = (char*)array->data + index;
    if (slot) {
        float value = self->evaluate(self->context);
        CombatBehaviorIdle_ctor(slot, value);
    }
}
}   // namespace f4m_141187d50

// @f4 0x141187ee0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode   combatbehaviorflowcontrol.inl:277
namespace f4m_141187ef0 {
class CombatBehaviorTreeNode;
class ConditionalChildSelector;
template <class T> class CombatBehaviorDynamicSelector {
public:
    static const CombatBehaviorTreeNode* GetSelectedNode();
};
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
struct NodeArray {
    void* first;
    void* second;
    unsigned int flags;
    CombatBehaviorTreeNode** nodes;
};
// src: PC_PDB_2019 0x141187ef0
template <> const CombatBehaviorTreeNode* CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode()
{
    char* context = static_cast<char*>(CombatBehaviorController_pCurrentThread);
    if (*reinterpret_cast<int*>(context + 0x190)) {
        NodeArray* array = *(*reinterpret_cast<unsigned*>(context + 0x168) & 0x80000000 ? reinterpret_cast<NodeArray**>(context + 0x170) : *reinterpret_cast<NodeArray***>(context + 0x170));
        return *(array->flags & 0x80000000 ? reinterpret_cast<CombatBehaviorTreeNode**>(&array->nodes) : array->nodes);
    }
    return 0;
}
}   // namespace f4m_141187ef0

// @f4 0x142abec20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abec30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abec30

// @f4 0x142abec30
// `dynamic initializer for 'CombatMovementResource''   combatbehaviormovementtree.cpp:29
namespace f4m_142abec40 {
class BSFixedString;

extern BSFixedString CombatMovementResource_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CombatMovementResource();

// src: The initializer's string literal supplies the name.
void InitializeMovementFixedString()
{
    BSFixedString_ctor(&CombatMovementResource_f, "Movement");
    atexit_f(destroy_CombatMovementResource);
}
}   // namespace f4m_142abec40

// @f4 0x142abec60
// `dynamic initializer for 'CombatOffNavmeshTimeStampKey''   combatbehaviormovementtree.cpp:31
namespace f4m_142abec70 {
extern char DAT_142d738d8;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatOffNavmeshTimeStampKey_f;
extern char DAT_142d0ce28;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatOffNavmeshTimeStampKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatOffNavmeshTimeStampKey() {
    CombatBlackboardMemberBase_ctor(&CombatOffNavmeshTimeStampKey_f, &DAT_142d738d8);
    CombatOffNavmeshTimeStampKey_f.vtable = &DAT_142d0ce28;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatOffNavmeshTimeStampKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CombatOffNavmeshTimeStampKey);
}
}   // namespace f4m_142abec70

// @f4 0x142abed30
// `dynamic initializer for 'MovementTree''   combatbehaviormovementtree.cpp:143
namespace f4m_142abed40 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMovement MovementTree_f;
// vtable of CombatBehaviorTreeMovement (src: RTTI)
extern const void* const DAT_142d73920[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_MovementTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Movement": dynamic initializer of the global CombatBehaviorTreeMovement
void InitCombatBehaviorTreeMovement()
{
    CombatBehaviorTree_ctor(&MovementTree_f, "Movement");
    MovementTree_f.vtable = DAT_142d73920;
    atexit_f(destroy_MovementTree);
}
}   // namespace f4m_142abed40

// @f4 0x142abed70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abed80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abed80

// @f4 0x142abedb0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142abedc0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142abedc0

// @f4 0x142abee10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abee20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9cf4;
extern float DAT_145ad9cf8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9cf4 = fBS2HkScaleSC_f;
	DAT_145ad9cf8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abee20

// @f4 0x142abee40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abee50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9ce4;
extern float DAT_145ad9ce8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9ce4 = fHk2BSScaleSC;
	DAT_145ad9ce8 = fHk2BSScaleSC;
}
}   // namespace f4m_142abee50

// @f4 0x142becdc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142becdd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142becdd0

// @f4 0x142becdd0
// `dynamic atexit destructor for 'CombatMovementResource''
namespace f4m_142becde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatMovementResource_f;
void BSFixedString_dtor(void *object);

void destroy_CombatMovementResource() { BSFixedString_dtor(&CombatMovementResource_f); }
}   // namespace f4m_142becde0

// @f4 0x142becde0
// `dynamic atexit destructor for 'CombatOffNavmeshTimeStampKey''
namespace f4m_142becdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatOffNavmeshTimeStampKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatOffNavmeshTimeStampKey() { CombatBlackboardMemberBase_dtor(&CombatOffNavmeshTimeStampKey_f); }
}   // namespace f4m_142becdf0

// @f4 0x142becdf0
// `dynamic atexit destructor for 'MovementTree''
namespace f4m_142bece00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_MovementTree_2() { CombatBehaviorTree_dtor(&MovementTree_f); }
}   // namespace f4m_142bece00

// @f4 0x142bece00
// `HasInvalidLocation'::`7'::`dynamic atexit destructor for 'findValidLocationLinkName''
namespace f4m_142bece10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char findValidLocationLinkName_f;
void BSFixedString_dtor(void *object);

void HasInvalidLocation_7_destroy_findValidLocationLinkName() { BSFixedString_dtor(&findValidLocationLinkName_f); }
}   // namespace f4m_142bece10

// @f4 0x142bece10
// `CheckShouldSearch'::`5'::`dynamic atexit destructor for 'searchLinkName''
namespace f4m_142bece20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char searchLinkName_f;
void BSFixedString_dtor(void *object);

void CheckShouldSearch_5_destroy_searchLinkName() { BSFixedString_dtor(&searchLinkName_f); }
}   // namespace f4m_142bece20
