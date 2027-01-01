#include "f4_common.h"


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
