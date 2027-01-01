#include "f4_common.h"


// @f4 0x1401f30e0
// Workshop::DumpPowerGrids   workshop.cpp:15460
namespace f4m_1401f30f0 {
// Always false (a trivial override).
bool Workshop_DumpPowerGrids()
{
    return false;
}
}   // namespace f4m_1401f30f0

// @f4 0x1401f3b40
// Workshop::UnstackItem   workshop.cpp:5277
namespace f4m_1401f3b50 {
extern "C" {
    extern void* DAT_1458df790;
    extern void TESObjectREFR_SetLinkedRef(void* rcx, uint32_t rdx, void* r8);
}

extern "C" void Workshop_UnstackItem(void* rcx, uint32_t rdx, void* r8)
{
    void* ptr = DAT_1458df790;

    if (ptr != nullptr)
    {
        TESObjectREFR_SetLinkedRef(rcx, 0, ptr);
    }
}
}   // namespace f4m_1401f3b50

// @f4 0x1401f3bd0
// Workshop::GetWorkshopPickRef   workshop.cpp:5641
namespace f4m_1401f3be0 {
extern uint32_t Workshop_hPlacementItem; // the default value

struct Object_1401f3be0
{
    Object_1401f3be0* Workshop_GetWorkshopPickRef();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object_1401f3be0* Object_1401f3be0::Workshop_GetWorkshopPickRef()
{
    value = Workshop_hPlacementItem;
    return this;
}
}   // namespace f4m_1401f3be0

// @f4 0x1401f3dc0
// Workshop::RegisterForItemPlaced   workshop.cpp:16682
namespace f4m_1401f3dd0 {
struct Object;
struct Owner;
Owner* Workshop_QSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemPlaced(Object* object)
{
    BSTEventSource_RegisterSink(Workshop_QSource(object), object);
}
}   // namespace f4m_1401f3dd0

// @f4 0x1401f3df0
// Workshop::UnregisterForItemPlaced   workshop.cpp:16689
namespace f4m_1401f3e00 {
struct Object;
struct Owner;
Owner* Workshop_QSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemPlaced(Object* object)
{
    BSTEventSource_UnregisterSink(Workshop_QSource(object), object);
}
}   // namespace f4m_1401f3e00

// @f4 0x1401f3e20
// Workshop::RegisterForItemRepaired   workshop.cpp:16696
namespace f4m_1401f3e30 {
struct Object;
struct Owner;
Owner* Workshop_QSource_2(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemRepaired(Object* object)
{
    BSTEventSource_RegisterSink_2(Workshop_QSource_2(object), object);
}
}   // namespace f4m_1401f3e30

// @f4 0x1401f3e50
// Workshop::UnregisterForItemRepaired   workshop.cpp:16703
namespace f4m_1401f3e60 {
struct Object;
struct Owner;
Owner* Workshop_QSource_2(Object* object);
void BSTEventSource_UnregisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemRepaired(Object* object)
{
    BSTEventSource_UnregisterSink_2(Workshop_QSource_2(object), object);
}
}   // namespace f4m_1401f3e60

// @f4 0x1401f3e80
// Workshop::RegisterForItemDestroyed   workshop.cpp:16724
namespace f4m_1401f3e90 {
struct Object;
struct Owner;
Owner* Workshop_QSource_3(Object* object);
void BSTEventSource_RegisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemDestroyed(Object* object)
{
    BSTEventSource_RegisterSink_3(Workshop_QSource_3(object), object);
}
}   // namespace f4m_1401f3e90

// @f4 0x1401f3eb0
// Workshop::UnregisterForItemDestroyed   workshop.cpp:16731
namespace f4m_1401f3ec0 {
struct Object;
struct Owner;
Owner* Workshop_QSource_3(Object* object);
void BSTEventSource_UnregisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemDestroyed(Object* object)
{
    BSTEventSource_UnregisterSink_3(Workshop_QSource_3(object), object);
}
}   // namespace f4m_1401f3ec0

// @f4 0x1401f3ee0
// Workshop::RegisterForItemMoved   workshop.cpp:16710
namespace f4m_1401f3ef0 {
struct Object;
struct Owner;
Owner* Workshop_QSource_4(Object* object);
void BSTEventSource_RegisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemMoved(Object* object)
{
    BSTEventSource_RegisterSink_4(Workshop_QSource_4(object), object);
}
}   // namespace f4m_1401f3ef0

// @f4 0x1401f3f10
// Workshop::UnregisterForItemMoved   workshop.cpp:16717
namespace f4m_1401f3f20 {
struct Object;
struct Owner;
Owner* Workshop_QSource_4(Object* object);
void BSTEventSource_UnregisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemMoved(Object* object)
{
    BSTEventSource_UnregisterSink_4(Workshop_QSource_4(object), object);
}
}   // namespace f4m_1401f3f20

// @f4 0x1401f3f40
// Workshop::RegisterForItemGrabbed   workshop.cpp:16738
namespace f4m_1401f3f50 {
struct Object;
struct Owner;
Owner* Workshop_QSource_5(Object* object);
void BSTEventSource_RegisterSink_5(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemGrabbed(Object* object)
{
    BSTEventSource_RegisterSink_5(Workshop_QSource_5(object), object);
}
}   // namespace f4m_1401f3f50

// @f4 0x1401f3f70
// Workshop::UnregisterForItemGrabbed   workshop.cpp:16745
namespace f4m_1401f3f80 {
struct Object;
struct Owner;
Owner* Workshop_QSource_5(Object* object);
void BSTEventSource_UnregisterSink_5(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemGrabbed(Object* object)
{
    BSTEventSource_UnregisterSink_5(Workshop_QSource_5(object), object);
}
}   // namespace f4m_1401f3f80

// @f4 0x1401f3fa0
// Workshop::RegisterForPowerOn   workshop.cpp:16752
namespace f4m_1401f3fb0 {
struct Object;
struct Owner;
Owner* Workshop_QSource_6(Object* object);
void BSTEventSource_RegisterSink_6(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPowerOn(Object* object)
{
    BSTEventSource_RegisterSink_6(Workshop_QSource_6(object), object);
}
}   // namespace f4m_1401f3fb0

// @f4 0x1401f3fd0
// Workshop::UnregisterForPowerOn   workshop.cpp:16759
namespace f4m_1401f3fe0 {
struct Object;
struct Owner;
Owner* Workshop_QSource_6(Object* object);
void BSTEventSource_UnregisterSink_6(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPowerOn(Object* object)
{
    BSTEventSource_UnregisterSink_6(Workshop_QSource_6(object), object);
}
}   // namespace f4m_1401f3fe0

// @f4 0x140207a10
// Workshop::SetPowerConnectionItem   workshop.cpp:9675
namespace f4m_140207a20 {
extern uint32_t Workshop_hCurrentPowerConnection;

// Stores the value globally.
void Workshop_SetPowerConnectionItem(const uint32_t* value)
{
    Workshop_hCurrentPowerConnection = *value;
}
}   // namespace f4m_140207a20

// @f4 0x140207a20
// Workshop::DeleteWorkshopItem   workshop.cpp:14291
namespace f4m_140207a30 {
extern void* DAT_1458e0ae8;
extern void* TaskQueueInterface_pInstance;

struct Tmp_140207a30
{
    void* value;
};

class TESObjectREFR
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v20();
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
    virtual void FUN_Wants(bool flag);   // 0x140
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void FUN_Final();            // 0x580

    char pad08[0x12];
    uint8_t formType;       // 0x1a
};

void DynamicNavmesh_RemoveNavmeshesForObject(void* manager, TESObjectREFR* ref);
void TaskQueueInterface_QueueSet3DNull(void* manager, TESObjectREFR* ref);
bool TESForm_IsCreated(TESObjectREFR* ref);
void SoundUtils_DestroyAcousticSpaceForRef(TESObjectREFR* ref);
void SetReferenceWantsDelete(TESObjectREFR* ref, bool value);
bool TESObjectREFR_GetRefPersists(TESObjectREFR* ref);
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, Tmp_140207a30* out);
void DeferredDeleter_Add(void* value);

void Workshop_DeleteWorkshopItem(TESObjectREFR* ref)
{
    if (ref)
    {
        TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
        if (!actor)
            DynamicNavmesh_RemoveNavmeshesForObject(DAT_1458e0ae8, ref);
        TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, ref);
        if (TESForm_IsCreated(ref))
        {
            SoundUtils_DestroyAcousticSpaceForRef(ref);
            SetReferenceWantsDelete(ref, true);
            actor = ref->formType == 0x41 ? ref : 0;
            if (actor)
                ref->FUN_Wants(true);
            if (TESObjectREFR_GetRefPersists(ref))
            {
                ref->FUN_Final();
            }
            else
            {
                Tmp_140207a30 tmp;
                DeferredDeleter_Add(TESObjectREFR_GetHandle(ref, &tmp));
            }
        }
        else
            ref->FUN_Wants(true);
    }
}
}   // namespace f4m_140207a30

// @f4 0x140208c10
// Workshop::HighlightAssignedReferences   workshop.cpp:9982
namespace f4m_140208c20 {
struct BSReadWriteLock_140208c20
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140208c20
{
    explicit BSAutoWriteLock_140208c20(BSReadWriteLock_140208c20* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140208c20() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140208c20* lock;
};

struct Table_140208c20
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock_140208c20 lock;     // 0x20
};

struct Target_140208c20
{
    char pad00[0x100];
    Table_140208c20* table;     // 0x100
};

struct Player_140208c20
{
    char pad00[0xb1c];
    uint32_t state;             // 0xb1c
};

struct Found_140208c20
{
    char pad00[0x18];
    char member[8];             // 0x18
};

extern Player_140208c20* pPlayer;
extern uint32_t BSUntypedPointerHandle_hNull;
extern void* DAT_1458dff40;

struct Owner_140208c20
{
    char pad00[0x100];
    void* reference;            // 0x100

    void Workshop_HighlightAssignedReferences();
};

Target_140208c20* ExtraDataList_GetLinkedRef(void* reference, void* type, bool flag) throw();
Found_140208c20* BaseExtraList_GetExtraData(void* entries, uint8_t kind) throw();
void BSTArray_ForEach(void* member, Owner_140208c20** owner) throw();

void Owner_140208c20::Workshop_HighlightAssignedReferences()
{
    if (pPlayer->state == BSUntypedPointerHandle_hNull)
    {
        Target_140208c20* target = ExtraDataList_GetLinkedRef(reference, DAT_1458dff40, true);
        if (target)
        {
            Table_140208c20* t = target->table;
            Found_140208c20* found;
            {
                BSAutoWriteLock_140208c20 guard(&t->lock);
                found = BaseExtraList_GetExtraData(t->entries, 0x51);
            }
            if (found)
            {
                Owner_140208c20* self = this;
                BSTArray_ForEach(found->member, &self);
            }
        }
    }
}
}   // namespace f4m_140208c20

// @f4 0x140209510
// Workshop::ChangeVATSShaderBasedOnNewSelection   workshop.cpp:11804
namespace f4m_140209520 {
struct SelectionOwner {
    char state[0x60];
    void *target;
};
struct SelectionEntry {
    char state[0x28];
    SelectionOwner *owner;
};
struct WorkshopState {
    char state[0xb1c];
    unsigned contextID;
};
struct WorkshopHighlightController;
extern unsigned short Workshop_uiCurrentRow;
extern void *pSplineEndpointMarker;
extern WorkshopState *pPlayer;
extern unsigned BSUntypedPointerHandle_hNull;
extern bool DAT_1436dbca8, DAT_1436dbc90;
extern float DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78;
extern float DAT_1436dbcd8, DAT_1436dbcc0, ImageSpaceEffectVatsTarget_fBurstAmount;
extern SelectionEntry *Workshop_GetSelectedWorkshopMenuNode(unsigned short, unsigned *);
extern void ImageSpaceEffectVatsTarget_SetOverrideColor(float, float, float);
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor();
extern void VatsEffectControl_Disable(bool);
extern void Workshop_HighlightPowerConnections(WorkshopHighlightController *);

enum HighlightMode { Default, Alternate, Wire, Blue, DimmedWire, Yellow };

static inline void setBurstAmount(bool alternate) {
    ImageSpaceEffectVatsTarget_fBurstAmount = alternate ? DAT_1436dbcc0 : DAT_1436dbcd8;
}
static inline void setDefaultColor() {
    if (DAT_1436dbc90)
        ImageSpaceEffectVatsTarget_SetOverrideColor(.49f, .99f, .42f);
    else
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
}

void Workshop_ChangeVATSShaderBasedOnNewSelection(WorkshopHighlightController *controller) {
    void *target;
    {
        unsigned index = 0;
        SelectionEntry *entry = Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, &index);
        target = entry && entry->owner ? entry->owner->target : 0;
    }
    if (target == pSplineEndpointMarker) {
        HighlightMode mode = Wire;
        if (pPlayer->contextID != BSUntypedPointerHandle_hNull)
            mode = Alternate;
        setBurstAmount(DAT_1436dbca8);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = DAT_1436dbca8 ? DAT_1436dbcd8 : DAT_1436dbcc0;
            // Fall through to the default color after reversing the outline setting.
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_1436dbc48 - .1f, DAT_1436dbc60 - .1f, DAT_1436dbc78 - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
        Workshop_HighlightPowerConnections(controller);
    } else {
        VatsEffectControl_Disable(true);
        HighlightMode mode = Default;
        if (pPlayer->contextID != BSUntypedPointerHandle_hNull)
            mode = Alternate;
        setBurstAmount(DAT_1436dbca8);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = DAT_1436dbca8 ? DAT_1436dbcd8 : DAT_1436dbcc0;
            // Fall through to the default color after reversing the outline setting.
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(DAT_1436dbc48 - .1f, DAT_1436dbc60 - .1f, DAT_1436dbc78 - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
    }
}
}   // namespace f4m_140209520

// @f4 0x140215200
// Workshop::GetNavcutCollisionLayer   workshop.cpp:10145
namespace f4m_140215210 {
// The engine string used as the lookup key.  src: reasoned name (BSFixedString)
struct BSFixedString
{
    void* data;   // 0x00

    BSFixedString(const char* text);
    ~BSFixedString();
};

// The cached lookup result and the manager that resolves the key.
extern "C" int layer;
extern "C" void* DAT_1458e0ad8;

// Looks the key up and stores the resolved value in the cache.
extern "C" bool bhkCollisionFilter_FindLayerByName(void* manager, BSFixedString* key, int* result);

// Returns the cached "L_NAVCUT" value, resolving it on first use.
extern "C" bool Workshop_GetNavcutCollisionLayer(int* result)
{
    if (layer == 0)
    {
        void* manager = DAT_1458e0ad8;
        bool found = bhkCollisionFilter_FindLayerByName(manager, &BSFixedString("L_NAVCUT"), &layer);
        if (found)
            *result = layer;
    }
    else
    {
        *result = layer;
    }
    return layer != 0;
}
}   // namespace f4m_140215210

// @f4 0x140216b00
// <lambda_e42b014be64921146269aa24eec1172c>::operator()   workshop.cpp:10502
namespace f4m_140216b10 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint64_t bhkNPCollisionObject_GetBody(uint64_t);

uint64_t lambda_e42b014b_op_call(uint64_t *argument1,int64_t argument2)
{
  int64_t value1;

  if (((argument2 == 0) || (value1 = bhkNPCollisionObject_GetBody((uint64_t)(argument2)), !value1)) ||
     (value1 = bhkNPCollisionObject_GetBody((uint64_t)(argument2)), ((*(uint32_t *)(value1 + 0x44) & 0x7f) - 2) != 0)) {
    ++*(int *)*argument1;
    return 0;
  }
  return 0;
}
}   // namespace f4m_140216b10

// @f4 0x140216e80
// Workshop::GetDefaultWaterMaterialID   workshop.cpp:10922
namespace f4m_140216e90 {
extern uint32_t uicrc;
extern uint32_t DAT_1458e0ac8;

uint32_t BSCRC32_GenerateCRC(void*, const char*, uint32_t, int);

uint32_t Workshop_GetDefaultWaterMaterialID()
{
    if ((DAT_1458e0ac8 & 1) == 0) {
        DAT_1458e0ac8 |= 1;
        uicrc = BSCRC32_GenerateCRC(&uicrc, "Water", 1, 0);
    }
    return uicrc;
}
}   // namespace f4m_140216e90

// @f4 0x140218200
// Workshop::UpdateItemZRot   workshop.cpp:12379
namespace f4m_140218210 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hSnappedReference;
extern unsigned int Workshop_SnapCandidateCount;
extern int Workshop_CurrentSnapCandidate;
extern bool Workshop_bRotateOutsideUpdate;
extern bool Workshop_bSnapMode;
extern float DAT_1436dbea0;
extern float DEG_TO_RAD;
extern float Workshop_fItemZRotation;
extern float Workshop_fItemZRotDelta;
extern float DEG_360;

float fmodf(float value, float divisor);

// Steps the selection index when a list is active, otherwise rotates the angle by the
// scaled input amount and wraps it into [0, DEG_360).
void Workshop_UpdateItemZRot(bool positive, float amount, bool stepped)
{
    if (Workshop_hSnappedReference != BSUntypedPointerHandle_hNull) {
        unsigned int count = Workshop_SnapCandidateCount;
        if (count > 1) {
            if (stepped) {
                int index = Workshop_CurrentSnapCandidate + (positive ? 1 : -1);
                if (index < 0) {
                    Workshop_bRotateOutsideUpdate = false;
                    Workshop_CurrentSnapCandidate = count - 1;
                    return;
                }
                Workshop_CurrentSnapCandidate = index < (int)count ? index : 0;
            }
            Workshop_bRotateOutsideUpdate = false;
            return;
        }
    }

    if (amount > 1.0f) {
        amount = 1.0f;
    } else if (!(amount >= 0.0f)) {
        amount = 0.0f;
    }
    if (Workshop_bSnapMode) {
        amount = 1.0f;
    }

    float speed = DEG_TO_RAD * DAT_1436dbea0;
    if (!positive) {
        speed = -speed;
    }
    float delta = speed * amount;
    Workshop_fItemZRotDelta = delta;

    float angle = fmodf(Workshop_fItemZRotation + delta, DEG_360);
    if (!(angle >= 0.0f)) {
        angle += DEG_360;
    }
    Workshop_fItemZRotation = angle;
    Workshop_bRotateOutsideUpdate = true;
}
}   // namespace f4m_140218210

// @f4 0x1402186c0
// <lambda_de8d0b3865768fee91b4c3947348a755>::operator()   workshop.cpp:12424
namespace f4m_1402186d0 {
extern "C" {
    void PowerUtils_PowerGrid_GatherCurrentlyPowered(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t lambda_de8d0b38_op_call(TargetObject* self, void* value) {
    if (value != nullptr) {
        PowerUtils_PowerGrid_GatherCurrentlyPowered(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_1402186d0

// @f4 0x140218700
// <lambda_fe03292a3be02f215083241fb3fdc48e>::operator()   workshop.cpp:12459
namespace f4m_140218710 {
extern "C" {
    void PowerUtils_PowerGrid_GatherAndCachePowered(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t lambda_fe03292a_op_call(TargetObject* self, void* value) {
    if (value != nullptr) {
        PowerUtils_PowerGrid_GatherAndCachePowered(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_140218710

// @f4 0x140218fc0
// <lambda_9ba8b5ee62c71c4c00f6cc9b65e8b910>::operator()   workshop.cpp:12649
namespace f4m_140218fd0 {
struct CommandContext;
struct Form
{
    typedef const char* (*GetNameMethod)(Form* form);

    const char* GetName()
    {
        return reinterpret_cast<GetNameMethod>(methods[58])(this);
    }

    const void* const* methods;
};

struct FormCommand
{
    Form* form;
    uint32_t value;
};

extern bool DAT_1436dc1e8;
extern const char* DAT_1436dc0e0;

int BSsprintf(char* buffer, size_t capacity, const char* format, ...);
void SendHUDMessage_ShowHUDMessage(const char* command, void* target, bool silent, bool immediate);
void Workshop_RemoveItemFromWorkshopContainers(Form* form, uint32_t value);

int lambda_9ba8b5ee_op_call(CommandContext* context, FormCommand* request)
{
    if (DAT_1436dc1e8)
    {
        const char* commandName = DAT_1436dc0e0;
        if (commandName && commandName[0])
        {
            char command[260];
            BSsprintf(command, sizeof(command), "%s %s %u",
                          commandName, request->form->GetName(), request->value);
            SendHUDMessage_ShowHUDMessage(command, 0, true, true);
        }
    }
    Workshop_RemoveItemFromWorkshopContainers(request->form, request->value);
    return 1;
}
}   // namespace f4m_140218fd0

// @f4 0x1429ba000
// Workshop::`dynamic initializer for 'WorkshopItemPlaceFailSound''   workshop.cpp:5055
namespace f4m_1429ba010 {
extern unsigned char Workshop_WorkshopItemPlaceFailSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopItemPlaceFailSound();

void Workshop_init_WorkshopItemPlaceFailSound()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemPlaceFailSound, "WorkshopItemPlaceFailSound", 0x84, "Default sound played when an item can not be placed.");
    atexit_f(Workshop_destroy_WorkshopItemPlaceFailSound);
}
}   // namespace f4m_1429ba010

// @f4 0x1429ba040
// Workshop::`dynamic initializer for 'WorkshopKeyword''   workshop.cpp:4996
namespace f4m_1429ba050 {
extern unsigned char Workshop_WorkshopKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopKeyword();

void Workshop_init_WorkshopKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopKeyword, "Workshop", 4, "Keyword to signify workshop activator.");
    atexit_f(Workshop_destroy_WorkshopKeyword);
}
}   // namespace f4m_1429ba050

// @f4 0x1429ba080
// Workshop::`dynamic initializer for 'WorkshopLinkedBuildAreaEdgeKeyword''   workshop.cpp:11890
namespace f4m_1429ba090 {
extern unsigned char Workshop_WorkshopLinkedBuildAreaEdgeKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopLinkedBuildAreaEdgeKeyword();

void Workshop_init_WorkshopLinkedBuildAreaEdgeKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLinkedBuildAreaEdgeKeyword, "WorkshopLinkedBuildAreaEdgeKeyword", 4, "Buildable area edge references are linked to a workshop using this keyword.");
    atexit_f(Workshop_destroy_WorkshopLinkedBuildAreaEdgeKeyword);
}
}   // namespace f4m_1429ba090

// @f4 0x1429ba0c0
// Workshop::`dynamic initializer for 'WorkshopLinkedPrimitiveKeyword''   workshop.cpp:5030
namespace f4m_1429ba0d0 {
extern unsigned char Workshop_WorkshopLinkedPrimitiveKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopLinkedPrimitiveKeyword();

void Workshop_init_WorkshopLinkedPrimitiveKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLinkedPrimitiveKeyword, "WorkshopLinkedPrimitiveKeyword", 4, "Link one or more Primitive references to a workshop reference using this keyword to define the extents of the workshop.");
    atexit_f(Workshop_destroy_WorkshopLinkedPrimitiveKeyword);
}
}   // namespace f4m_1429ba0d0

// @f4 0x1429ba100
// Workshop::`dynamic initializer for 'WorkshopLocationLinkKeyword''   workshop.cpp:5005
namespace f4m_1429ba110 {
extern unsigned char Workshop_WorkshopLocationLinkKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopLocationLinkKeyword();

void Workshop_init_WorkshopLocationLinkKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLocationLinkKeyword, "WorkshopLocationLink", 4, "Keyword to link a location with a workshop.");
    atexit_f(Workshop_destroy_WorkshopLocationLinkKeyword);
}
}   // namespace f4m_1429ba110

// @f4 0x1429ba140
// Workshop::`dynamic initializer for 'WorkshopLocationShareResourcesKeyword''   workshop.cpp:5028
namespace f4m_1429ba150 {
extern unsigned char Workshop_WorkshopLocationShareResourcesKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopLocationShareResourcesKeyword();

void Workshop_init_WorkshopLocationShareResourcesKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLocationShareResourcesKeyword, "WorkshopLocationShareResourcesKeyword", 4, "Keyword to link a location to another one so that their workshop containers share resources.");
    atexit_f(Workshop_destroy_WorkshopLocationShareResourcesKeyword);
}
}   // namespace f4m_1429ba150

// @f4 0x1429ba180
// Workshop::`dynamic initializer for 'WorkshopMenuRootFormList''   workshop.cpp:7030
namespace f4m_1429ba190 {
extern unsigned char Workshop_WorkshopMenuRootFormList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopMenuRootFormList();

void Workshop_init_WorkshopMenuRootFormList()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMenuRootFormList, "WorkshopMenuRootFormList_DO", 0x5e, "Formatted form list of keywords and other lists used to build the workshop menu keyword hierarchy.");
    atexit_f(Workshop_destroy_WorkshopMenuRootFormList);
}
}   // namespace f4m_1429ba190

// @f4 0x1429ba1c0
// Workshop::`dynamic initializer for 'WorkshopMissingFoodAVObject''   workshop.cpp:5061
namespace f4m_1429ba1d0 {
extern unsigned char Workshop_WorkshopMissingFoodAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopMissingFoodAVObject();

void Workshop_init_WorkshopMissingFoodAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingFoodAVObject, "WorkshopMissingFoodAVObject", 0x62, "Actor Value used to indicate a Workshop has missing food resources.");
    atexit_f(Workshop_destroy_WorkshopMissingFoodAVObject);
}
}   // namespace f4m_1429ba1d0

// @f4 0x1429ba200
// Workshop::`dynamic initializer for 'WorkshopMissingSafetyAVObject''   workshop.cpp:5063
namespace f4m_1429ba210 {
extern unsigned char Workshop_WorkshopMissingSafetyAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopMissingSafetyAVObject();

void Workshop_init_WorkshopMissingSafetyAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingSafetyAVObject, "WorkshopMissingSafetyAVObject", 0x62, "Actor Value used to indicate a Workshop has missing safety resources.");
    atexit_f(Workshop_destroy_WorkshopMissingSafetyAVObject);
}
}   // namespace f4m_1429ba210

// @f4 0x1429ba240
// Workshop::`dynamic initializer for 'WorkshopMissingWaterAVObject''   workshop.cpp:5062
namespace f4m_1429ba250 {
extern unsigned char Workshop_WorkshopMissingWaterAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopMissingWaterAVObject();

void Workshop_init_WorkshopMissingWaterAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingWaterAVObject, "WorkshopMissingWaterAVObject", 0x62, "Actor Value used to indicate a Workshop has missing water resources.");
    atexit_f(Workshop_destroy_WorkshopMissingWaterAVObject);
}
}   // namespace f4m_1429ba250

// @f4 0x1429ba280
// `dynamic initializer for 'WorkshopNewDLC05List''   workshop.cpp:1884
namespace f4m_1429ba290 {
extern unsigned char WorkshopNewDLC05List_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopNewDLC05List();

void init_WorkshopNewDLC05List()
{
    BGSDefaultObject_ctor(WorkshopNewDLC05List_f, "WorkshopNewDLC05_DO", 0x5e, "Workshop category keywords that we want to indicate are new in DLC05, even if they originate in Fallout4.esm");
    atexit_f(destroy_WorkshopNewDLC05List);
}
}   // namespace f4m_1429ba290

// @f4 0x1429ba2c0
// `dynamic initializer for 'WorkshopNoRepairKeyword_DO''   workshop.cpp:4450
namespace f4m_1429ba2d0 {
extern unsigned char WorkshopNoRepairKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopNoRepairKeyword_DO();

void init_WorkshopNoRepairKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopNoRepairKeyword_DO_f, "WorkshopNoRepairKeyword_DO", 4, "Keyword indicating that this reference cannot be repaired.");
    atexit_f(destroy_WorkshopNoRepairKeyword_DO);
}
}   // namespace f4m_1429ba2d0

// @f4 0x1429ba300
// `dynamic initializer for 'WorkshopNoScrapKeyword_DO''   workshop.cpp:4451
namespace f4m_1429ba310 {
extern unsigned char WorkshopNoScrapKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopNoScrapKeyword_DO();

void init_WorkshopNoScrapKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopNoScrapKeyword_DO_f, "WorkshopNoScrapKeyword_DO", 4, "Keyword indicating that this reference cannot be scrapped.");
    atexit_f(destroy_WorkshopNoScrapKeyword_DO);
}
}   // namespace f4m_1429ba310

// @f4 0x1429ba340
// `dynamic initializer for 'WorkshopOverrideXBoundMaxAV''   workshop.cpp:4455
namespace f4m_1429ba350 {
extern unsigned char WorkshopOverrideXBoundMaxAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopOverrideXBoundMaxAV();

void init_WorkshopOverrideXBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXBoundMaxAV_f, "WorkshopOverrideXBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum X bound of an item being snapped, for use in the intersection test.");
    atexit_f(destroy_WorkshopOverrideXBoundMaxAV);
}
}   // namespace f4m_1429ba350

// @f4 0x1429ba380
// `dynamic initializer for 'WorkshopOverrideXBoundMinAV''   workshop.cpp:4454
namespace f4m_1429ba390 {
extern unsigned char WorkshopOverrideXBoundMinAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopOverrideXBoundMinAV();

void init_WorkshopOverrideXBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXBoundMinAV_f, "WorkshopOverrideXBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum X bound of an item being snapped, for use in the intersection test.");
    atexit_f(destroy_WorkshopOverrideXBoundMinAV);
}
}   // namespace f4m_1429ba390

// @f4 0x1429ba3c0
// `dynamic initializer for 'WorkshopOverrideXYBoundAV''   workshop.cpp:4453
namespace f4m_1429ba3d0 {
extern unsigned char WorkshopOverrideXYBoundAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopOverrideXYBoundAV();

void init_WorkshopOverrideXYBoundAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXYBoundAV_f, "WorkshopOverrideXYBoundAV", 0x62, "Actor Value used to override BOTH the XY bound of an item being snapped, for use in the intersection test.");
    atexit_f(destroy_WorkshopOverrideXYBoundAV);
}
}   // namespace f4m_1429ba3d0

// @f4 0x1429ba400
// `dynamic initializer for 'WorkshopOverrideYBoundMaxAV''   workshop.cpp:4457
namespace f4m_1429ba410 {
extern unsigned char WorkshopOverrideYBoundMaxAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopOverrideYBoundMaxAV();

void init_WorkshopOverrideYBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideYBoundMaxAV_f, "WorkshopOverrideYBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum Y bound of an item being snapped, for use in the intersection test.");
    atexit_f(destroy_WorkshopOverrideYBoundMaxAV);
}
}   // namespace f4m_1429ba410

// @f4 0x1429ba440
// `dynamic initializer for 'WorkshopOverrideYBoundMinAV''   workshop.cpp:4456
namespace f4m_1429ba450 {
extern unsigned char WorkshopOverrideYBoundMinAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopOverrideYBoundMinAV();

void init_WorkshopOverrideYBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideYBoundMinAV_f, "WorkshopOverrideYBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum Y bound of an item being snapped, for use in the intersection test.");
    atexit_f(destroy_WorkshopOverrideYBoundMinAV);
}
}   // namespace f4m_1429ba450

// @f4 0x1429ba480
// `dynamic initializer for 'WorkshopOverrideZBoundMaxAV''   workshop.cpp:4459
namespace f4m_1429ba490 {
extern unsigned char WorkshopOverrideZBoundMaxAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopOverrideZBoundMaxAV();

void init_WorkshopOverrideZBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideZBoundMaxAV_f, "WorkshopOverrideZBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum Z bound of an item being snapped, for use in the intersection test.");
    atexit_f(destroy_WorkshopOverrideZBoundMaxAV);
}
}   // namespace f4m_1429ba490

// @f4 0x1429ba4c0
// `dynamic initializer for 'WorkshopOverrideZBoundMinAV''   workshop.cpp:4458
namespace f4m_1429ba4d0 {
extern unsigned char WorkshopOverrideZBoundMinAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopOverrideZBoundMinAV();

void init_WorkshopOverrideZBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideZBoundMinAV_f, "WorkshopOverrideZBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum Z bound of an item being snapped, for use in the intersection test.");
    atexit_f(destroy_WorkshopOverrideZBoundMinAV);
}
}   // namespace f4m_1429ba4d0

// @f4 0x1429ba500
// Workshop::`dynamic initializer for 'WorkshopPenetrationMaterialTypes''   workshop.cpp:5024
namespace f4m_1429ba510 {
extern unsigned char Workshop_WorkshopPenetrationMaterialTypes[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopPenetrationMaterialTypes();

void Workshop_init_WorkshopPenetrationMaterialTypes()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPenetrationMaterialTypes, "WorkshopPenetrationMaterialTypes", 0x5e, "List of material types that workshop items with a Sink Depth can sink into.");
    atexit_f(Workshop_destroy_WorkshopPenetrationMaterialTypes);
}
}   // namespace f4m_1429ba510

// @f4 0x1429ba540
// Workshop::`dynamic initializer for 'WorkshopPlacementWaterAllowedAV''   workshop.cpp:5019
namespace f4m_1429ba550 {
extern unsigned char Workshop_WorkshopPlacementWaterAllowedAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopPlacementWaterAllowedAV();

void Workshop_init_WorkshopPlacementWaterAllowedAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPlacementWaterAllowedAV, "WorkshopPlacementWaterAllowedAV", 0x62, "Actor Value to indicate a workshop item may be placed in water. Absence of this or WorkshopPlacementWaterOnly means it may not be placed in water.");
    atexit_f(Workshop_destroy_WorkshopPlacementWaterAllowedAV);
}
}   // namespace f4m_1429ba550

// @f4 0x1429ba580
// Workshop::`dynamic initializer for 'WorkshopPlacementWaterOnlyAV''   workshop.cpp:5018
namespace f4m_1429ba590 {
extern unsigned char Workshop_WorkshopPlacementWaterOnlyAV[]; // src: PDB 1.10.155 (WorkshopPlacementWaterOnlyAV)
extern const char DAT_142c64cb8[];    // "WorkshopPlacementWaterOnlyAV"
extern const char DAT_142c64c70[];    // "Actor Value to indicate a workshop item can only be placed in water."

void BGSDefaultObject_ctor(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 atexit_f(__int64 func); // src: PDB 1.10.155 (atexit)
void Workshop_destroy_WorkshopPlacementWaterOnlyAV(void); // src: PDB 1.10.155 (dynamic atexit destructor for 'WorkshopPlacementWaterOnlyAV')

// dynamic initializer for 'WorkshopPlacementWaterOnlyAV'  // src: PDB 1.10.155
__int64 Workshop_init_WorkshopPlacementWaterOnlyAV()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopPlacementWaterOnlyAV, DAT_142c64cb8, 0x62, DAT_142c64c70);
    return atexit_f((__int64)Workshop_destroy_WorkshopPlacementWaterOnlyAV);
}
}   // namespace f4m_1429ba590

// @f4 0x1429ba5c0
// Workshop::`dynamic initializer for 'WorkshopPlacementWaterOnlyTerrainAV''   workshop.cpp:5022
namespace f4m_1429ba5d0 {
extern unsigned char Workshop_WorkshopPlacementWaterOnlyTerrainAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopPlacementWaterOnlyTerrainAV();

void Workshop_init_WorkshopPlacementWaterOnlyTerrainAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPlacementWaterOnlyTerrainAV, "WorkshopPlacementTerrainOnlyAV", 0x62, "Actor Value to indicate a workshop item can only be placed on terrain.");
    atexit_f(Workshop_destroy_WorkshopPlacementWaterOnlyTerrainAV);
}
}   // namespace f4m_1429ba5d0

// @f4 0x1429ba600
// Workshop::`dynamic initializer for 'WorkshopRatingBeds''   workshop.cpp:5045
namespace f4m_1429ba610 {
extern unsigned char Workshop_WorkshopRatingBeds[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopRatingBeds();

void Workshop_init_WorkshopRatingBeds()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingBeds, "WorkshopRatingBedsKey", 4, "Keyword to link workshop beds rating with a location.");
    atexit_f(Workshop_destroy_WorkshopRatingBeds);
}
}   // namespace f4m_1429ba610

// @f4 0x1429ba640
// Workshop::`dynamic initializer for 'WorkshopRatingFood''   workshop.cpp:5033
namespace f4m_1429ba650 {
extern unsigned char Workshop_WorkshopRatingFood[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopRatingFood();

void Workshop_init_WorkshopRatingFood()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingFood, "WorkshopRatingFoodKey", 4, "Keyword to link workshop food rating with a location.");
    atexit_f(Workshop_destroy_WorkshopRatingFood);
}
}   // namespace f4m_1429ba650

// @f4 0x1429ba680
// Workshop::`dynamic initializer for 'WorkshopRatingHappiness''   workshop.cpp:5035
namespace f4m_1429ba690 {
struct WorkshopRatingKey;
struct WorkshopRatingDefault;

extern WorkshopRatingKey Workshop_WorkshopRatingHappiness;
extern const WorkshopRatingDefault DAT_142c650e0;

typedef void (*CleanupCallback)();
void Workshop_destroy_WorkshopRatingHappiness();
void BGSDefaultObject_ctor(WorkshopRatingKey* setting, const char* name, uint8_t type,
                  const WorkshopRatingDefault* initialValue);
int atexit_f(CleanupCallback callback);

int Workshop_init_WorkshopRatingHappiness()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopRatingHappiness, "WorkshopRatingHappinessKey", 4, &DAT_142c650e0);
    return atexit_f(Workshop_destroy_WorkshopRatingHappiness);
}
}   // namespace f4m_1429ba690

// @f4 0x1429ba6c0
// Workshop::`dynamic initializer for 'WorkshopRatingPopulation''   workshop.cpp:5037
namespace f4m_1429ba6d0 {
extern unsigned char Workshop_WorkshopRatingPopulation[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopRatingPopulation();

void Workshop_init_WorkshopRatingPopulation()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingPopulation, "WorkshopRatingPopulationKey", 4, "Keyword to link workshop population rating with a location.");
    atexit_f(Workshop_destroy_WorkshopRatingPopulation);
}
}   // namespace f4m_1429ba6d0

// @f4 0x1429ba700
// Workshop::`dynamic initializer for 'WorkshopRatingPower''   workshop.cpp:5043
namespace f4m_1429ba710 {
extern unsigned char Workshop_WorkshopRatingPower[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopRatingPower();

void Workshop_init_WorkshopRatingPower()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingPower, "WorkshopRatingPowerKey", 4, "Keyword to link workshop power rating with a location.");
    atexit_f(Workshop_destroy_WorkshopRatingPower);
}
}   // namespace f4m_1429ba710

// @f4 0x1429ba740
// Workshop::`dynamic initializer for 'WorkshopRatingSafety''   workshop.cpp:5039
namespace f4m_1429ba750 {
extern unsigned char Workshop_WorkshopRatingSafety[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopRatingSafety();

void Workshop_init_WorkshopRatingSafety()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingSafety, "WorkshopRatingSafetyKey", 4, "Keyword to link workshop safety rating with a location.");
    atexit_f(Workshop_destroy_WorkshopRatingSafety);
}
}   // namespace f4m_1429ba750

// @f4 0x1429ba780
// Workshop::`dynamic initializer for 'WorkshopRatingWater''   workshop.cpp:5041
namespace f4m_1429ba790 {
extern unsigned char Workshop_WorkshopRatingWater[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopRatingWater();

void Workshop_init_WorkshopRatingWater()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingWater, "WorkshopRatingWaterKey", 4, "Keyword to link workshop water rating with a location.");
    atexit_f(Workshop_destroy_WorkshopRatingWater);
}
}   // namespace f4m_1429ba790

// @f4 0x1429ba7c0
// Workshop::`dynamic initializer for 'WorkshopResourceObjectAV''   workshop.cpp:5015
namespace f4m_1429ba7d0 {
extern unsigned char Workshop_WorkshopResourceObjectAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopResourceObjectAV();

void Workshop_init_WorkshopResourceObjectAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceObjectAV, "WorkshopResourceObjectAV", 0x62, "Actor Value used to indicate an item is a Workshop Resource Object.");
    atexit_f(Workshop_destroy_WorkshopResourceObjectAV);
}
}   // namespace f4m_1429ba7d0

// @f4 0x1429ba800
// Workshop::`dynamic initializer for 'WorkshopResourceProvisionerAVObject''   workshop.cpp:5066
namespace f4m_1429ba810 {
extern unsigned char Workshop_WorkshopResourceProvisionerAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopResourceProvisionerAVObject();

void Workshop_init_WorkshopResourceProvisionerAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceProvisionerAVObject, "WorkshopResourceProvisionerAVObject", 0x62, "Actor Value used for a provisioner in Workshop.");
    atexit_f(Workshop_destroy_WorkshopResourceProvisionerAVObject);
}
}   // namespace f4m_1429ba810

// @f4 0x1429ba840
// Workshop::`dynamic initializer for 'WorkshopResourceScavengerAVObject''   workshop.cpp:5067
namespace f4m_1429ba850 {
extern unsigned char Workshop_WorkshopResourceScavengerAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopResourceScavengerAVObject();

void Workshop_init_WorkshopResourceScavengerAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceScavengerAVObject, "WorkshopResourceScavengerAVObject", 0x62, "Actor Value used for a scavenger in Workshop.");
    atexit_f(Workshop_destroy_WorkshopResourceScavengerAVObject);
}
}   // namespace f4m_1429ba850

// @f4 0x1429ba880
// Workshop::`dynamic initializer for 'WorkshopResourceVendorArmorAVObject''   workshop.cpp:5071
namespace f4m_1429ba890 {
extern unsigned char Workshop_WorkshopResourceVendorArmorAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopResourceVendorArmorAVObject();

void Workshop_init_WorkshopResourceVendorArmorAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorArmorAVObject, "WorkshopResourceVendorArmorAVObject", 0x62, "Actor Value used for an armor vendor in Workshop.");
    atexit_f(Workshop_destroy_WorkshopResourceVendorArmorAVObject);
}
}   // namespace f4m_1429ba890

// @f4 0x1429ba8c0
// Workshop::`dynamic initializer for 'WorkshopResourceVendorBarAVObject''   workshop.cpp:5073
namespace f4m_1429ba8d0 {
struct ActorValue;
extern ActorValue Workshop_WorkshopResourceVendorBarAVObject;
extern void Workshop_destroy_WorkshopResourceVendorBarAVObject();
void BGSDefaultObject_ctor(ActorValue*, const char*, uint8_t, const char*);
int atexit_f(void (*)());

int Workshop_init_WorkshopResourceVendorBarAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorBarAVObject, "WorkshopResourceVendorBarAVObject", 0x62,
                  "Actor Value used for a bar vendor in Workshop.");
    return atexit_f(Workshop_destroy_WorkshopResourceVendorBarAVObject);
}
}   // namespace f4m_1429ba8d0

// @f4 0x1429ba900
// Workshop::`dynamic initializer for 'WorkshopResourceVendorClinicAVObject''   workshop.cpp:5069
namespace f4m_1429ba910 {
struct NamedStatic_1458e0620;
struct NamedStaticInfo;
extern NamedStatic_1458e0620 Workshop_WorkshopResourceVendorClinicAVObject;
extern const NamedStaticInfo DAT_142c65908;

void BGSDefaultObject_ctor(NamedStatic_1458e0620* object, const char* name, uint8_t kind, const NamedStaticInfo* info);
void Workshop_destroy_WorkshopResourceVendorClinicAVObject();                   // its exit-time destructor
int  atexit_f(void (*function)()); // atexit

// Start-up initialiser: constructs the static object named "WorkshopResourceVendorClinicAVObject" and registers
// its destructor to run at exit.
void Workshop_init_WorkshopResourceVendorClinicAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorClinicAVObject, "WorkshopResourceVendorClinicAVObject", 0x62, &DAT_142c65908);
    atexit_f(Workshop_destroy_WorkshopResourceVendorClinicAVObject);
}
}   // namespace f4m_1429ba910

// @f4 0x1429ba940
// Workshop::`dynamic initializer for 'WorkshopResourceVendorClothingAVObject''   workshop.cpp:5070
namespace f4m_1429ba950 {
extern unsigned char Workshop_WorkshopResourceVendorClothingAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopResourceVendorClothingAVObject();

void Workshop_init_WorkshopResourceVendorClothingAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorClothingAVObject, "WorkshopResourceVendorClothingAVObject", 0x62, "Actor Value used for a clothing vendor in Workshop.");
    atexit_f(Workshop_destroy_WorkshopResourceVendorClothingAVObject);
}
}   // namespace f4m_1429ba950

// @f4 0x1429ba980
// Workshop::`dynamic initializer for 'WorkshopResourceVendorGeneralAVObject''   workshop.cpp:5068
namespace f4m_1429ba990 {
extern unsigned char Workshop_WorkshopResourceVendorGeneralAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopResourceVendorGeneralAVObject();

void Workshop_init_WorkshopResourceVendorGeneralAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorGeneralAVObject, "WorkshopResourceVendorGeneralAVObject", 0x62, "Actor Value used for a general vendor in Workshop.");
    atexit_f(Workshop_destroy_WorkshopResourceVendorGeneralAVObject);
}
}   // namespace f4m_1429ba990

// @f4 0x1429ba9c0
// Workshop::`dynamic initializer for 'WorkshopResourceVendorWeaponsAVObject''   workshop.cpp:5072
namespace f4m_1429ba9d0 {
struct ActorValue;
extern ActorValue Workshop_WorkshopResourceVendorWeaponsAVObject;

void BGSDefaultObject_ctor(ActorValue* value, const char* name, uint8_t formType, const char* description);
int atexit_f(void (*cleanup)());
void Workshop_destroy_WorkshopResourceVendorWeaponsAVObject();

int Workshop_init_WorkshopResourceVendorWeaponsAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorWeaponsAVObject, "WorkshopResourceVendorWeaponsAVObject", 0x62,
                  "Actor Value used for a weapons vendor in Workshop.");
    return atexit_f(Workshop_destroy_WorkshopResourceVendorWeaponsAVObject);
}
}   // namespace f4m_1429ba9d0

// @f4 0x1429baa00
// `dynamic initializer for 'WorkshopScrappableKeyword''   workshop.cpp:4447
namespace f4m_1429baa10 {
extern unsigned char WorkshopScrappableKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopScrappableKeyword();

void init_WorkshopScrappableKeyword()
{
    BGSDefaultObject_ctor(WorkshopScrappableKeyword_f, "WorkshopScrappableKeyword", 4, "Keyword indicating a constructible object represents a scrap list.");
    atexit_f(destroy_WorkshopScrappableKeyword);
}
}   // namespace f4m_1429baa10

// @f4 0x1429baa40
// Workshop::`dynamic initializer for 'WorkshopSplineObject''   workshop.cpp:5059
namespace f4m_1429baa50 {
extern unsigned char Workshop_WorkshopSplineObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopSplineObject();

void Workshop_init_WorkshopSplineObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopSplineObject, "WorkshopSplineObject", 0x35, "The Bendable Spline used as wire for Workshop.");
    atexit_f(Workshop_destroy_WorkshopSplineObject);
}
}   // namespace f4m_1429baa50

// @f4 0x1429baa80
// `dynamic initializer for 'WorkshopStackedItemParentObject''   workshop.cpp:448
namespace f4m_1429baa90 {
extern unsigned char WorkshopStackedItemParentObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopStackedItemParentObject();

void init_WorkshopStackedItemParentObject()
{
    BGSDefaultObject_ctor(WorkshopStackedItemParentObject_f, "WorkshopStackedItemParentObject", 4, "Items that are stacked on other items are linked with this keyword.");
    atexit_f(destroy_WorkshopStackedItemParentObject);
}
}   // namespace f4m_1429baa90

// @f4 0x1429baac0
// `dynamic initializer for 'WorkshopStacksWhenSnappedAV''   workshop.cpp:4462
namespace f4m_1429baad0 {
extern unsigned char WorkshopStacksWhenSnappedAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopStacksWhenSnappedAV();

void init_WorkshopStacksWhenSnappedAV()
{
    BGSDefaultObject_ctor(WorkshopStacksWhenSnappedAV_f, "WorkshopStacksWhenSnappedAV", 0x62, "If nonzero, a workshop item with this actor value stacks onto the reference it snaps to.");
    atexit_f(destroy_WorkshopStacksWhenSnappedAV);
}
}   // namespace f4m_1429baad0

// @f4 0x1429bab00
// PowerUtils::`dynamic initializer for 'WorkshopStartPoweredOffObject''   workshop.cpp:1907
namespace f4m_1429bab10 {
extern unsigned char PowerUtils_WorkshopStartPoweredOffObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerUtils_destroy_WorkshopStartPoweredOffObject();

void PowerUtils_init_WorkshopStartPoweredOffObject()
{
    BGSDefaultObject_ctor(PowerUtils_WorkshopStartPoweredOffObject, "WorkshopStartPoweredOffObject", 4, "Items with this keyword on them will start in a Powered Off state when placed.");
    atexit_f(PowerUtils_destroy_WorkshopStartPoweredOffObject);
}
}   // namespace f4m_1429bab10

// @f4 0x1429bab40
// PowerUtils::`dynamic initializer for 'WorkshopStartPoweredOnObject''   workshop.cpp:1906
namespace f4m_1429bab50 {
extern unsigned char PowerUtils_WorkshopStartPoweredOnObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerUtils_destroy_WorkshopStartPoweredOnObject();

void PowerUtils_init_WorkshopStartPoweredOnObject()
{
    BGSDefaultObject_ctor(PowerUtils_WorkshopStartPoweredOnObject, "WorkshopStartPoweredOnObject", 4, "Items with this keyword on them will start in a Powered On state when placed.");
    atexit_f(PowerUtils_destroy_WorkshopStartPoweredOnObject);
}
}   // namespace f4m_1429bab50

// @f4 0x1429bab80
// Workshop::`dynamic initializer for 'WorkshopUseMinimumBuildRadiusKW''   workshop.cpp:5014
namespace f4m_1429bab90 {
extern unsigned char Workshop_WorkshopUseMinimumBuildRadiusKW[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopUseMinimumBuildRadiusKW();

void Workshop_init_WorkshopUseMinimumBuildRadiusKW()
{
    BGSDefaultObject_ctor(Workshop_WorkshopUseMinimumBuildRadiusKW, "WorkshopUseMinimumBuildRadiusKW", 4, "Items having this keyword cannot be built within a minimum distance other radius-restricted items.");
    atexit_f(Workshop_destroy_WorkshopUseMinimumBuildRadiusKW);
}
}   // namespace f4m_1429bab90

// @f4 0x1429babc0
// Workshop::`dynamic initializer for 'WorkshopWallMaterialTypes''   workshop.cpp:5025
namespace f4m_1429babd0 {
extern unsigned char Workshop_WorkshopWallMaterialTypes[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopWallMaterialTypes();

void Workshop_init_WorkshopWallMaterialTypes()
{
    BGSDefaultObject_ctor(Workshop_WorkshopWallMaterialTypes, "WorkshopWallMaterialTypes", 0x5e, "FormList of materials that are associated with walls, posts, or other vertical elements.");
    atexit_f(Workshop_destroy_WorkshopWallMaterialTypes);
}
}   // namespace f4m_1429babd0

// @f4 0x1429baf00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429baf10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429baf10

// @f4 0x1429bb1c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429bb1d0 {
extern float DEG_15;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15;
}
}   // namespace f4m_1429bb1d0

// @f4 0x1429bb1e0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429bb1f0 {
extern float DEG_15;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15;
}
}   // namespace f4m_1429bb1f0

// @f4 0x1429bb430
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429bb440 {
extern float DEG_1;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1;
}
}   // namespace f4m_1429bb440

// @f4 0x1429bb450
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429bb460 {
extern float DEG_1;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1;
}
}   // namespace f4m_1429bb460

// @f4 0x1429bd0e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bd0f0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e0a14;
extern "C" float DAT_1458e0a18;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e0a14 = v;
    DAT_1458e0a18 = v;
}
}   // namespace f4m_1429bd0f0

// @f4 0x1429bd110
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bd120 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e0a04;
extern "C" float DAT_1458e0a08;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e0a04 = v;
    DAT_1458e0a08 = v;
}
}   // namespace f4m_1429bd120

// @f4 0x142b5eff0
// Workshop::`dynamic atexit destructor for 'WorkshopContainerLinkKeyword''
namespace f4m_142b5f000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopContainerLinkKeyword;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopContainerLinkKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopContainerLinkKeyword); }
}   // namespace f4m_142b5f000

// @f4 0x142b5f000
// `dynamic atexit destructor for 'WorkshopEditorPowerGridKeywordObject''
namespace f4m_142b5f010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopEditorPowerGridKeywordObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopEditorPowerGridKeywordObject() { BGSDefaultObject_dtor(&WorkshopEditorPowerGridKeywordObject_f); }
}   // namespace f4m_142b5f010

// @f4 0x142b5f010
// Workshop::`dynamic atexit destructor for 'WorkshopHideHappinessBarAVObject''
namespace f4m_142b5f020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopHideHappinessBarAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopHideHappinessBarAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopHideHappinessBarAVObject); }
}   // namespace f4m_142b5f020

// @f4 0x142b5f020
// `dynamic atexit destructor for 'WorkshopIconWire''
namespace f4m_142b5f030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopIconWire_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopIconWire() { BGSDefaultObject_dtor(&WorkshopIconWire_f); }
}   // namespace f4m_142b5f030

// @f4 0x142b5f030
// `dynamic atexit destructor for 'WorkshopIgnoreNonRefOccupiedSnapPoint''
namespace f4m_142b5f040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopIgnoreNonRefOccupiedSnapPoint_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopIgnoreNonRefOccupiedSnapPoint() { BGSDefaultObject_dtor(&WorkshopIgnoreNonRefOccupiedSnapPoint_f); }
}   // namespace f4m_142b5f040

// @f4 0x142b5f040
// Workshop::`dynamic atexit destructor for 'WorkshopItemDeleteOnlyList''
namespace f4m_142b5f050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopItemDeleteOnlyList;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopItemDeleteOnlyList() { BGSDefaultObject_dtor(&Workshop_WorkshopItemDeleteOnlyList); }
}   // namespace f4m_142b5f050

// @f4 0x142b5f050
// Workshop::`dynamic atexit destructor for 'WorkshopItemKeyword''
namespace f4m_142b5f060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopItemKeyword;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopItemKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopItemKeyword); }
}   // namespace f4m_142b5f060

// @f4 0x142b5f060
// Workshop::`dynamic atexit destructor for 'WorkshopItemPlaceFailSound''
namespace f4m_142b5f070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopItemPlaceFailSound;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopItemPlaceFailSound() { BGSDefaultObject_dtor(&Workshop_WorkshopItemPlaceFailSound); }
}   // namespace f4m_142b5f070

// @f4 0x142b5f070
// Workshop::`dynamic atexit destructor for 'WorkshopKeyword''
namespace f4m_142b5f080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopKeyword;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopKeyword); }
}   // namespace f4m_142b5f080

// @f4 0x142b5f080
// Workshop::`dynamic atexit destructor for 'WorkshopLinkedBuildAreaEdgeKeyword''
namespace f4m_142b5f090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopLinkedBuildAreaEdgeKeyword;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopLinkedBuildAreaEdgeKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopLinkedBuildAreaEdgeKeyword); }
}   // namespace f4m_142b5f090

// @f4 0x142b5f090
// Workshop::`dynamic atexit destructor for 'WorkshopLinkedPrimitiveKeyword''
namespace f4m_142b5f0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopLinkedPrimitiveKeyword;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopLinkedPrimitiveKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopLinkedPrimitiveKeyword); }
}   // namespace f4m_142b5f0a0

// @f4 0x142b5f0a0
// Workshop::`dynamic atexit destructor for 'WorkshopLocationLinkKeyword''
namespace f4m_142b5f0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopLocationLinkKeyword;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopLocationLinkKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopLocationLinkKeyword); }
}   // namespace f4m_142b5f0b0

// @f4 0x142b5f0b0
// Workshop::`dynamic atexit destructor for 'WorkshopLocationShareResourcesKeyword''
namespace f4m_142b5f0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopLocationShareResourcesKeyword;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopLocationShareResourcesKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopLocationShareResourcesKeyword); }
}   // namespace f4m_142b5f0c0

// @f4 0x142b5f0c0
// Workshop::`dynamic atexit destructor for 'WorkshopMenuRootFormList''
namespace f4m_142b5f0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopMenuRootFormList;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopMenuRootFormList() { BGSDefaultObject_dtor(&Workshop_WorkshopMenuRootFormList); }
}   // namespace f4m_142b5f0d0

// @f4 0x142b5f0d0
// Workshop::`dynamic atexit destructor for 'WorkshopMissingFoodAVObject''
namespace f4m_142b5f0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopMissingFoodAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopMissingFoodAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopMissingFoodAVObject); }
}   // namespace f4m_142b5f0e0

// @f4 0x142b5f0e0
// Workshop::`dynamic atexit destructor for 'WorkshopMissingSafetyAVObject''
namespace f4m_142b5f0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopMissingSafetyAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopMissingSafetyAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopMissingSafetyAVObject); }
}   // namespace f4m_142b5f0f0

// @f4 0x142b5f0f0
// Workshop::`dynamic atexit destructor for 'WorkshopMissingWaterAVObject''
namespace f4m_142b5f100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopMissingWaterAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopMissingWaterAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopMissingWaterAVObject); }
}   // namespace f4m_142b5f100

// @f4 0x142b5f100
// `dynamic atexit destructor for 'WorkshopNewDLC05List''
namespace f4m_142b5f110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopNewDLC05List_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopNewDLC05List() { BGSDefaultObject_dtor(&WorkshopNewDLC05List_f); }
}   // namespace f4m_142b5f110

// @f4 0x142b5f110
// `dynamic atexit destructor for 'WorkshopNoRepairKeyword_DO''
namespace f4m_142b5f120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopNoRepairKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopNoRepairKeyword_DO() { BGSDefaultObject_dtor(&WorkshopNoRepairKeyword_DO_f); }
}   // namespace f4m_142b5f120

// @f4 0x142b5f120
// `dynamic atexit destructor for 'WorkshopNoScrapKeyword_DO''
namespace f4m_142b5f130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopNoScrapKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopNoScrapKeyword_DO() { BGSDefaultObject_dtor(&WorkshopNoScrapKeyword_DO_f); }
}   // namespace f4m_142b5f130

// @f4 0x142b5f130
// `dynamic atexit destructor for 'WorkshopOverrideXBoundMaxAV''
namespace f4m_142b5f140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideXBoundMaxAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopOverrideXBoundMaxAV() { BGSDefaultObject_dtor(&WorkshopOverrideXBoundMaxAV_f); }
}   // namespace f4m_142b5f140

// @f4 0x142b5f140
// `dynamic atexit destructor for 'WorkshopOverrideXBoundMinAV''
namespace f4m_142b5f150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideXBoundMinAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopOverrideXBoundMinAV() { BGSDefaultObject_dtor(&WorkshopOverrideXBoundMinAV_f); }
}   // namespace f4m_142b5f150

// @f4 0x142b5f150
// `dynamic atexit destructor for 'WorkshopOverrideXYBoundAV''
namespace f4m_142b5f160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideXYBoundAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopOverrideXYBoundAV() { BGSDefaultObject_dtor(&WorkshopOverrideXYBoundAV_f); }
}   // namespace f4m_142b5f160

// @f4 0x142b5f160
// `dynamic atexit destructor for 'WorkshopOverrideYBoundMaxAV''
namespace f4m_142b5f170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideYBoundMaxAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopOverrideYBoundMaxAV() { BGSDefaultObject_dtor(&WorkshopOverrideYBoundMaxAV_f); }
}   // namespace f4m_142b5f170

// @f4 0x142b5f170
// `dynamic atexit destructor for 'WorkshopOverrideYBoundMinAV''
namespace f4m_142b5f180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideYBoundMinAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopOverrideYBoundMinAV() { BGSDefaultObject_dtor(&WorkshopOverrideYBoundMinAV_f); }
}   // namespace f4m_142b5f180

// @f4 0x142b5f180
// `dynamic atexit destructor for 'WorkshopOverrideZBoundMaxAV''
namespace f4m_142b5f190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideZBoundMaxAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopOverrideZBoundMaxAV() { BGSDefaultObject_dtor(&WorkshopOverrideZBoundMaxAV_f); }
}   // namespace f4m_142b5f190

// @f4 0x142b5f190
// `dynamic atexit destructor for 'WorkshopOverrideZBoundMinAV''
namespace f4m_142b5f1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideZBoundMinAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopOverrideZBoundMinAV() { BGSDefaultObject_dtor(&WorkshopOverrideZBoundMinAV_f); }
}   // namespace f4m_142b5f1a0

// @f4 0x142b5f1a0
// Workshop::`dynamic atexit destructor for 'WorkshopPenetrationMaterialTypes''
namespace f4m_142b5f1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopPenetrationMaterialTypes;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopPenetrationMaterialTypes() { BGSDefaultObject_dtor(&Workshop_WorkshopPenetrationMaterialTypes); }
}   // namespace f4m_142b5f1b0

// @f4 0x142b5f1b0
// Workshop::`dynamic atexit destructor for 'WorkshopPlacementWaterAllowedAV''
namespace f4m_142b5f1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopPlacementWaterAllowedAV;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopPlacementWaterAllowedAV() { BGSDefaultObject_dtor(&Workshop_WorkshopPlacementWaterAllowedAV); }
}   // namespace f4m_142b5f1c0

// @f4 0x142b5f1c0
// Workshop::`dynamic atexit destructor for 'WorkshopPlacementWaterOnlyAV''
namespace f4m_142b5f1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopPlacementWaterOnlyAV;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopPlacementWaterOnlyAV() { BGSDefaultObject_dtor(&Workshop_WorkshopPlacementWaterOnlyAV); }
}   // namespace f4m_142b5f1d0

// @f4 0x142b5f1d0
// Workshop::`dynamic atexit destructor for 'WorkshopPlacementWaterOnlyTerrainAV''
namespace f4m_142b5f1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopPlacementWaterOnlyTerrainAV;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopPlacementWaterOnlyTerrainAV() { BGSDefaultObject_dtor(&Workshop_WorkshopPlacementWaterOnlyTerrainAV); }
}   // namespace f4m_142b5f1e0

// @f4 0x142b5f1e0
// Workshop::`dynamic atexit destructor for 'WorkshopRatingBeds''
namespace f4m_142b5f1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingBeds;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopRatingBeds() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingBeds); }
}   // namespace f4m_142b5f1f0

// @f4 0x142b5f1f0
// Workshop::`dynamic atexit destructor for 'WorkshopRatingFood''
namespace f4m_142b5f200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingFood;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopRatingFood() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingFood); }
}   // namespace f4m_142b5f200

// @f4 0x142b5f200
// Workshop::`dynamic atexit destructor for 'WorkshopRatingHappiness''
namespace f4m_142b5f210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingHappiness;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopRatingHappiness_2() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingHappiness); }
}   // namespace f4m_142b5f210

// @f4 0x142b5f210
// Workshop::`dynamic atexit destructor for 'WorkshopRatingPopulation''
namespace f4m_142b5f220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingPopulation;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopRatingPopulation() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingPopulation); }
}   // namespace f4m_142b5f220

// @f4 0x142b5f220
// Workshop::`dynamic atexit destructor for 'WorkshopRatingPower''
namespace f4m_142b5f230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingPower;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopRatingPower() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingPower); }
}   // namespace f4m_142b5f230

// @f4 0x142b5f230
// Workshop::`dynamic atexit destructor for 'WorkshopRatingSafety''
namespace f4m_142b5f240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingSafety;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopRatingSafety() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingSafety); }
}   // namespace f4m_142b5f240

// @f4 0x142b5f240
// Workshop::`dynamic atexit destructor for 'WorkshopRatingWater''
namespace f4m_142b5f250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingWater;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopRatingWater() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingWater); }
}   // namespace f4m_142b5f250

// @f4 0x142b5f250
// Workshop::`dynamic atexit destructor for 'WorkshopResourceObjectAV''
namespace f4m_142b5f260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceObjectAV;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceObjectAV() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceObjectAV); }
}   // namespace f4m_142b5f260

// @f4 0x142b5f260
// Workshop::`dynamic atexit destructor for 'WorkshopResourceProvisionerAVObject''
namespace f4m_142b5f270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceProvisionerAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceProvisionerAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceProvisionerAVObject); }
}   // namespace f4m_142b5f270

// @f4 0x142b5f270
// Workshop::`dynamic atexit destructor for 'WorkshopResourceScavengerAVObject''
namespace f4m_142b5f280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceScavengerAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceScavengerAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceScavengerAVObject); }
}   // namespace f4m_142b5f280

// @f4 0x142b5f280
// Workshop::`dynamic atexit destructor for 'WorkshopResourceVendorArmorAVObject''
namespace f4m_142b5f290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorArmorAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceVendorArmorAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorArmorAVObject); }
}   // namespace f4m_142b5f290

// @f4 0x142b5f290
// Workshop::`dynamic atexit destructor for 'WorkshopResourceVendorBarAVObject''
namespace f4m_142b5f2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorBarAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceVendorBarAVObject_2() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorBarAVObject); }
}   // namespace f4m_142b5f2a0

// @f4 0x142b5f2a0
// Workshop::`dynamic atexit destructor for 'WorkshopResourceVendorClinicAVObject''
namespace f4m_142b5f2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorClinicAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceVendorClinicAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorClinicAVObject); }
}   // namespace f4m_142b5f2b0

// @f4 0x142b5f2b0
// Workshop::`dynamic atexit destructor for 'WorkshopResourceVendorClothingAVObject''
namespace f4m_142b5f2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorClothingAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceVendorClothingAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorClothingAVObject); }
}   // namespace f4m_142b5f2c0

// @f4 0x142b5f2c0
// Workshop::`dynamic atexit destructor for 'WorkshopResourceVendorGeneralAVObject''
namespace f4m_142b5f2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorGeneralAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceVendorGeneralAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorGeneralAVObject); }
}   // namespace f4m_142b5f2d0

// @f4 0x142b5f2d0
// Workshop::`dynamic atexit destructor for 'WorkshopResourceVendorWeaponsAVObject''
namespace f4m_142b5f2e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorWeaponsAVObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopResourceVendorWeaponsAVObject_2() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorWeaponsAVObject); }
}   // namespace f4m_142b5f2e0

// @f4 0x142b5f2e0
// `dynamic atexit destructor for 'WorkshopScrappableKeyword''
namespace f4m_142b5f2f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopScrappableKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopScrappableKeyword() { BGSDefaultObject_dtor(&WorkshopScrappableKeyword_f); }
}   // namespace f4m_142b5f2f0

// @f4 0x142b5f2f0
// Workshop::`dynamic atexit destructor for 'WorkshopSplineObject''
namespace f4m_142b5f300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopSplineObject;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopSplineObject() { BGSDefaultObject_dtor(&Workshop_WorkshopSplineObject); }
}   // namespace f4m_142b5f300

// @f4 0x142b5f300
// `dynamic atexit destructor for 'WorkshopStackedItemParentObject''
namespace f4m_142b5f310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopStackedItemParentObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopStackedItemParentObject() { BGSDefaultObject_dtor(&WorkshopStackedItemParentObject_f); }
}   // namespace f4m_142b5f310

// @f4 0x142b5f310
// `dynamic atexit destructor for 'WorkshopStacksWhenSnappedAV''
namespace f4m_142b5f320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopStacksWhenSnappedAV_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopStacksWhenSnappedAV() { BGSDefaultObject_dtor(&WorkshopStacksWhenSnappedAV_f); }
}   // namespace f4m_142b5f320

// @f4 0x142b5f320
// PowerUtils::`dynamic atexit destructor for 'WorkshopStartPoweredOffObject''
namespace f4m_142b5f330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_WorkshopStartPoweredOffObject;
void BGSDefaultObject_dtor(void *object);

void PowerUtils_destroy_WorkshopStartPoweredOffObject() { BGSDefaultObject_dtor(&PowerUtils_WorkshopStartPoweredOffObject); }
}   // namespace f4m_142b5f330

// @f4 0x142b5f330
// PowerUtils::`dynamic atexit destructor for 'WorkshopStartPoweredOnObject''
namespace f4m_142b5f340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_WorkshopStartPoweredOnObject;
void BGSDefaultObject_dtor(void *object);

void PowerUtils_destroy_WorkshopStartPoweredOnObject() { BGSDefaultObject_dtor(&PowerUtils_WorkshopStartPoweredOnObject); }
}   // namespace f4m_142b5f340

// @f4 0x142b5f340
// Workshop::`dynamic atexit destructor for 'WorkshopUseMinimumBuildRadiusKW''
namespace f4m_142b5f350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopUseMinimumBuildRadiusKW;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopUseMinimumBuildRadiusKW() { BGSDefaultObject_dtor(&Workshop_WorkshopUseMinimumBuildRadiusKW); }
}   // namespace f4m_142b5f350

// @f4 0x142b5f350
// Workshop::`dynamic atexit destructor for 'WorkshopWallMaterialTypes''
namespace f4m_142b5f360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopWallMaterialTypes;
void BGSDefaultObject_dtor(void *object);

void Workshop_destroy_WorkshopWallMaterialTypes() { BGSDefaultObject_dtor(&Workshop_WorkshopWallMaterialTypes); }
}   // namespace f4m_142b5f360

// @f4 0x142b5f560
// `Workshop::QSource<Workshop::BuildableAreaEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0dc0;
void BSTEventSource_dtor(void *object);

void QSource_2_destroy_eventSource() { BSTEventSource_dtor(&DAT_1458e0dc0); }
}   // namespace f4m_142b5f570

// @f4 0x142b5f570
// `Workshop::QSource<Workshop::ItemDestroyedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0c80;
void BSTEventSource_dtor_2(void *object);

void QSource_2_destroy_eventSource_2() { BSTEventSource_dtor_2(&DAT_1458e0c80); }
}   // namespace f4m_142b5f580

// @f4 0x142b5f580
// `Workshop::QSource<Workshop::ItemGrabbedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0ee0;
void BSTEventSource_dtor_3(void *object);

void QSource_2_destroy_eventSource_3() { BSTEventSource_dtor_3(&DAT_1458e0ee0); }
}   // namespace f4m_142b5f590

// @f4 0x142b5f590
// `Workshop::QSource<Workshop::ItemMovedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0c20;
void BSTEventSource_dtor_4(void *object);

void QSource_2_destroy_eventSource_4() { BSTEventSource_dtor_4(&DAT_1458e0c20); }
}   // namespace f4m_142b5f5a0

// @f4 0x142b5f5a0
// `Workshop::QSource<Workshop::ItemPlacedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0e80;
void BSTEventSource_dtor_5(void *object);

void QSource_2_destroy_eventSource_5() { BSTEventSource_dtor_5(&DAT_1458e0e80); }
}   // namespace f4m_142b5f5b0

// @f4 0x142b5f5b0
// `Workshop::QSource<Workshop::ItemRepairedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0d40;
void BSTEventSource_dtor_6(void *object);

void QSource_2_destroy_eventSource_6() { BSTEventSource_dtor_6(&DAT_1458e0d40); }
}   // namespace f4m_142b5f5c0

// @f4 0x142b5f5c0
// `Workshop::QSource<Workshop::ItemScrappedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0fd0;
void BSTEventSource_dtor_7(void *object);

void QSource_2_destroy_eventSource_7() { BSTEventSource_dtor_7(&DAT_1458e0fd0); }
}   // namespace f4m_142b5f5d0

// @f4 0x142b5f5d0
// `Workshop::QSource<PickRefUpdateEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0ce0;
void BSTEventSource_dtor_8(void *object);

void QSource_2_destroy_eventSource_8() { BSTEventSource_dtor_8(&DAT_1458e0ce0); }
}   // namespace f4m_142b5f5e0

// @f4 0x142b5f5e0
// `Workshop::QSource<Workshop::PlacementStatusEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0f70;
void BSTEventSource_dtor_9(void *object);

void QSource_2_destroy_eventSource_9() { BSTEventSource_dtor_9(&DAT_1458e0f70); }
}   // namespace f4m_142b5f5f0

// @f4 0x142b5f5f0
// `Workshop::QSource<Workshop::PowerOffEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b50;
void BSTEventSource_dtor_10(void *object);

void QSource_2_destroy_eventSource_10() { BSTEventSource_dtor_10(&DAT_1458e0b50); }
}   // namespace f4m_142b5f600

// @f4 0x142b5f600
// `Workshop::QSource<Workshop::PowerOnEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0bb0;
void BSTEventSource_dtor_11(void *object);

void QSource_2_destroy_eventSource_11() { BSTEventSource_dtor_11(&DAT_1458e0bb0); }
}   // namespace f4m_142b5f610

// @f4 0x142b5f610
// `Workshop::QSource<Workshop::WorkshopModeEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b5f620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0e20;
void BSTEventSource_dtor_12(void *object);

void QSource_2_destroy_eventSource_12() { BSTEventSource_dtor_12(&DAT_1458e0e20); }
}   // namespace f4m_142b5f620
