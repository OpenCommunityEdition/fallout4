#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14031f9c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14031f9d0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031f9d0

// @f4 0x14031fa10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14031fa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14031fa20

// @f4 0x14031fc90
// TESObjectLIGH::~TESObjectLIGH   teslight.cpp:541
namespace f4m_14031fca0 {
struct Base{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;void TESBoundAnimObject_dtor();};
struct Model{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;void BGSModelMaterialSwap_dtor();};
struct Texture{void** vtable;unsigned long long unk08;void TESTexture_dtor();};
struct Message{void** vtable;unsigned long long unk08;unsigned long long unk10;void BGSMessageIcon_dtor();};
struct Weight{void** vtable;unsigned long long unk08;void TESWeightForm_dtor();};
struct Value{void** vtable;unsigned long long unk08;void TESValueForm_dtor();};
struct Destructible{void** vtable;unsigned long long unk08;void BGSDestructibleObjectForm_dtor();};
struct Equip{void** vtable;unsigned long long unk08;};
struct Property{void** vtable;unsigned long long unk08;void BGSPropertySheet_dtor();};
struct OpenClose{void** vtable;};
struct Keyword{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;void BGSKeywordForm_dtor();};
extern void* DAT_142c790f8[];
extern void* DAT_142c79438[];
extern void* DAT_142c79498[];
extern void* DAT_142c794f8[];
extern void* DAT_142c79538[];
extern void* DAT_142c79578[];
extern void* DAT_142c795b8[];
extern void* DAT_142c795f8[];
extern void* DAT_142c79648[];
extern void* DAT_142c79688[];
extern void* DAT_142c796b8[];
extern void* DAT_142c79700[];
extern void* DAT_142c790c8[];
extern void* DAT_142c4bf38[];
struct Object{Base p0;Model p68;Texture pa8;Message pb8;Weight pd0;Value pe0;Destructible pf0;Equip p100;Property p110;OpenClose p120;Keyword p128;unsigned long long unk148;unsigned long long unk150;unsigned long long unk158;unsigned long long unk160;unsigned long long unk168;unsigned long long unk170;unsigned long long unk178;unsigned long long unk180;unsigned long long unk188;Texture gobo;void TESObjectLIGH_dtor();};
// src: PC_PDB_2019 0x14031fca0
void Object::TESObjectLIGH_dtor(){
p0.vtable=DAT_142c790f8;
p68.vtable=DAT_142c79438;
pa8.vtable=DAT_142c79498;
pb8.vtable=DAT_142c794f8;
pd0.vtable=DAT_142c79538;
pe0.vtable=DAT_142c79578;
pf0.vtable=DAT_142c795b8;
p100.vtable=DAT_142c795f8;
p110.vtable=DAT_142c79648;
p120.vtable=DAT_142c79688;
p128.vtable=DAT_142c796b8;
*reinterpret_cast<void***>(&p128.unk08)=DAT_142c79700;gobo.TESTexture_dtor();p128.BGSKeywordForm_dtor();p120.vtable=DAT_142c790c8;p110.BGSPropertySheet_dtor();p100.vtable=DAT_142c4bf38;pf0.BGSDestructibleObjectForm_dtor();pe0.TESValueForm_dtor();pd0.TESWeightForm_dtor();pb8.BGSMessageIcon_dtor();pa8.TESTexture_dtor();p68.BGSModelMaterialSwap_dtor();p0.TESBoundAnimObject_dtor();}
}   // namespace f4m_14031fca0

// @f4 0x14031fe10
// TESObjectLIGH::InitializeData   teslight.cpp:260
namespace f4m_14031fe20 {
struct Object_14031fe20
{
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
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    uint64_t unkc0;    
    uint64_t unkc8;    
    uint64_t unkd0;    
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    uint64_t unk128;   
    uint64_t unk130;   
    uint64_t unk138;   
    uint64_t unk140;   
    uint64_t unk148;   
    uint64_t unk150;   
    uint32_t unk158;   
    float unk15c;      
    float unk160;      
    uint64_t unk168;   
    uint32_t unk170;   
    float unk174;      
    float unk178;      
    float unk17c;      
    float unk180;      
    uint64_t unk188;   
    uint64_t unk190;   
    uint64_t unk198;   
    uint64_t unk1a0;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint64_t unk1b8;   
};

void TESObjectLIGH_InitializeData(Object_14031fe20* object)
{
    object->unk188 = 0;
    memset(&object->unk148, 0, 0x38);
    object->unk160 = 0.001f;
    object->unk180 = 1.0f;
    object->unk15c = 90.0f;
    object->unk170 = 0;
    object->unk174 = 1.0f;
    object->unk178 = 2.0f;
    object->unk17c = 10.0f;
    object->unk1b0 = 0;
    object->unk1b8 = 0;
}
}   // namespace f4m_14031fe20

// @f4 0x140320460
// TESObjectLIGH::InitItemImpl   teslight.cpp:282
namespace f4m_140320470 {
// src: PC_PDB_2019 0x140320470
// TESObjectLIGH::InitItemImpl

class TESFile {};

class TESForm {
public:
    virtual ~TESForm() {}
    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& id, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int id);
    void SetInitialized(bool b);

    char pad0[0x10 - 0x8];
    unsigned int flags;
    unsigned int pad1;
};

class BGSSoundDescriptorForm {};
namespace BGSAudio {
BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int id);
}

class BGSLensFlare : public TESForm {
public:
    virtual ~BGSLensFlare() {}
};

class BGSGodRays : public TESForm {
public:
    virtual ~BGSGodRays() {}
};

class TESObjectLIGH : public TESForm {
public:
    virtual void InitItemImpl();

    char pad2[0x188 - 0x18];
    BGSSoundDescriptorForm* pSound;
    char pad3[0x1b0 - 0x190];
    BGSLensFlare* pLensFlare;
    BGSGodRays* pGodRays;
};

void TESObjectLIGH::InitItemImpl()
{
    if ((bool)((flags >> 3) & 1))
        return;

    unsigned int tempint = (unsigned int)pSound;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pSound = BGSAudio::GetSoundDescriptor(tempint);
    }

    tempint = (unsigned int)pLensFlare;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pLensFlare = dynamic_cast<BGSLensFlare*>(TESForm::GetFormByNumericID(tempint));
    }

    tempint = (unsigned int)pGodRays;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pGodRays = dynamic_cast<BGSGodRays*>(TESForm::GetFormByNumericID(tempint));
    }

    SetInitialized(true);
}
}   // namespace f4m_140320470

// @f4 0x140320960
// TESObjectLIGH::SwitchLight   teslight.cpp:873
namespace f4m_140320970 {
struct Form_140320970
{
    uint8_t unk00[0x1a];          
    uint8_t formType;             
};

struct Object_140320970
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();

    uint8_t unk08Data[0xd8];      
    Form_140320970* form;         
};

extern "C" void* TaskQueueInterface_pInstance;

bool BGSOpenCloseForm_SetOpenState(void* object, bool flag, int zero);
bool TESObjectREFR_HasLight(void* object);
void TaskQueueInterface_QueueAddOrRemoveLight(void* manager, void* object, bool mode, int zero);

void TESObjectLIGH_SwitchLight(Object_140320970* object, bool flag)
{
    if (object->form->formType != 0x22)
        return;

    if (BGSOpenCloseForm_SetOpenState(object, flag, 0))
        return;

    if (flag && TESObjectREFR_HasLight(object))
    {
        TaskQueueInterface_QueueAddOrRemoveLight(TaskQueueInterface_pInstance, object, false, 0);
        return;
    }

    if (object->unk460() == 0)
        return;
    if (TESObjectREFR_HasLight(object))
        return;

    TaskQueueInterface_QueueAddOrRemoveLight(TaskQueueInterface_pInstance, object, true, 0);
}
}   // namespace f4m_140320970

// @f4 0x1403209f0
// TESObjectLIGH::HandleOpenStart   teslight.cpp:906
namespace f4m_140320a00 {
void TESObjectREFR_RemoveLight(void* object, void* argument);

void TESObjectLIGH_HandleOpenStart(void* unused, void* object)
{
    if (object != NULL)
    {
        TESObjectREFR_RemoveLight(object, NULL);
    }
}
}   // namespace f4m_140320a00

// @f4 0x140320a10
// TESObjectLIGH::HandleCloseStart   teslight.cpp:917
namespace f4m_140320a20 {
extern "C" void TESObjectREFR_AddLight(void* object);

// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
typedef void* (*VFunc)(void* self);

// src: reasoned name
void TESObjectLIGH_HandleCloseStart(void* self, Object* object)
{
    if (!object)
        return;

    if (((VFunc*)*(void***)object)[140](object))
        TESObjectREFR_AddLight(object);
}
}   // namespace f4m_140320a20

// @f4 0x140321500
// TESObjectLIGH::GetLightAttachNode   teslight.cpp:851
namespace f4m_140321510 {
struct SceneNode;
struct FixedString
{
    const char* text;
};

struct SceneOwner
{
    virtual ~SceneOwner();
    virtual void Update();
    virtual void Attach();
    virtual void Detach();
    virtual SceneNode* GetRoot();

    SceneNode* TESObjectLIGH_GetLightAttachNode();
};

struct FindNode
{
    SceneNode*& found;
    const FixedString& name;
    SceneOwner*& owner;
};

extern FixedString FixedStrings_strAttachLightOverride;
extern FixedString FixedStrings_strAttachLight;

void BSVisit_TraverseScenegraphNodes(SceneOwner* owner, const FindNode& visitor);

inline SceneNode* FindNamedNode(SceneOwner* owner, const FixedString& name)
{
    SceneNode* found = 0;
    FindNode visitor = { found, name, owner };
    BSVisit_TraverseScenegraphNodes(owner, visitor);
    return found;
}

SceneNode* SceneOwner::TESObjectLIGH_GetLightAttachNode()
{
    SceneNode* found = FindNamedNode(this, FixedStrings_strAttachLightOverride);
    if (!found)
        found = FindNamedNode(this, FixedStrings_strAttachLight);
    if (!found)
        return GetRoot();
    return found;
}
}   // namespace f4m_140321510

// @f4 0x1403215b0
// TESObjectLIGH::StopParticlesRecursive   teslight.cpp:771
namespace f4m_1403215c0 {
struct NiRTTI;
struct NiNode;
struct Geometry;

struct NiObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* AsObjectGroup();
    virtual NiNode* AsNode();
    virtual void* AsSwitchNode();
    virtual void* AsFadeNode();
    virtual void* AsMultiBoundNode();
    virtual Geometry* AsGeometry();
};

struct Color
{
    float red;
    float green;
    float blue;
};

struct ShaderProperty : NiObject
{
    uint8_t propertyState[0xb0];
    Color* color;
};

struct NiAVObject : NiObject
{
    uint8_t sceneObjectState[0x120];
};

struct NiNode : NiAVObject
{
    struct ChildPointer
    {
        NiAVObject* object;
        NiAVObject* Get() const { return object; }
    };

    ChildPointer* children;
    uint16_t childCapacity;
    uint16_t childLimit;
    uint16_t childCount;
    uint16_t growthIncrement;
};

struct Geometry : NiAVObject
{
    void* vertexData;
    void* effectProperty;
    ShaderProperty* shaderProperty;
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;
extern Color NiColor_BLACK;

void TESObjectLIGH_StopParticlesRecursive(NiNode* node)
{
    for (uint32_t index = 0; index < node->childLimit; ++index)
    {
        NiAVObject* child = node->children[index].Get();
        if (child)
        {
            if (child->AsNode())
            {
                TESObjectLIGH_StopParticlesRecursive(static_cast<NiNode*>(child));
            }
            else if (child->AsGeometry())
            {
                ShaderProperty* property = static_cast<Geometry*>(child)->shaderProperty;
                if (property && property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
                {
                    *property->color = NiColor_BLACK;
                }
            }
        }
    }
}
}   // namespace f4m_1403215c0

// @f4 0x140321680
// TESObjectLIGH::FixGravity   teslight.cpp:751
namespace f4m_140321690 {
// Does nothing (an empty override or callback).
void TESObjectLIGH_FixGravity()
{
}
}   // namespace f4m_140321690

// @f4 0x140321690
// TESObjectLIGH::Update   teslight.cpp:1199
namespace f4m_1403216a0 {
void TESObjectLIGH_Update();

void TESObjectLIGH_Update_2(void)
{
    TESObjectLIGH_Update();
    return;
}
}   // namespace f4m_1403216a0

// @f4 0x140321b60
// TESObjectLIGH::Activate   teslight.cpp:1305
namespace f4m_140321b70 {
struct Actor;
struct Target;
struct Context;

void BGSOpenCloseForm_HandleActivate(Actor* actor, Target* target);

struct CombatController {
    bool TESObjectLIGH_Activate(Actor* actor, Target* target, Context* context, uint32_t flags);
    bool TESBoundObject_Activate(Actor* actor, Target* target, Context* context, uint32_t flags);

    uint8_t unk000[0x154];
    bool IsEnabled() const { return (flags >> 1) & 1; }

    uint32_t flags;
};

// Prepares the target and evaluates it when enabled.
bool CombatController::TESObjectLIGH_Activate(Actor* actor, Target* target, Context* context, uint32_t flags) {
    BGSOpenCloseForm_HandleActivate(actor, target);
    if (!IsEnabled()) {
        return false;
    }
    return TESBoundObject_Activate(actor, target, context, flags);
}
}   // namespace f4m_140321b70

// @f4 0x140321d40
// TESObjectLIGH::SaveGame   teslight.cpp:1340
namespace f4m_140321d50 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

void TESForm_SaveGame();
void TESValueForm_SaveGame(void*, unsigned __int64);

void TESObjectLIGH_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	TESForm_SaveGame();
	TESValueForm_SaveGame(&apThis->ke0, auiArg1);
}
}   // namespace f4m_140321d50

// @f4 0x140321d80
// TESObjectLIGH::LoadGame   teslight.cpp:1348
namespace f4m_140321d90 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

void TESForm_LoadGame();
void TESValueForm_LoadGame(void*, unsigned __int64);

void TESObjectLIGH_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	TESForm_LoadGame();
	TESValueForm_LoadGame(&apThis->ke0, auiArg1);
}
}   // namespace f4m_140321d90

// @f4 0x140321dc0
// TESObjectLIGH::GetEquipSlot   teslight.cpp:1357
namespace f4m_140321dd0 {
extern void* DAT_1458e37c0;

void* TESObjectLIGH_GetEquipSlot()
{
    return DAT_1458e37c0;
}
}   // namespace f4m_140321dd0

// @f4 0x140321dd0
// TESObjectLIGH::SetEquipSlot   teslight.cpp:1364
namespace f4m_140321de0 {
// Does nothing (an empty override or callback).
void TESObjectLIGH_SetEquipSlot()
{
}
}   // namespace f4m_140321de0

// @f4 0x140321de0
// TESObjectLIGH::GetDesirability   teslight.cpp:1371
namespace f4m_140321df0 {
float TESObjectLIGH_GetDesirability()
{
    return 1e+02f;
}
}   // namespace f4m_140321df0

// @f4 0x140321df0
// TESObjectLIGH::FixGravityRecursive   teslight.cpp:761
namespace f4m_140321e00 {
// Does nothing (an empty override or callback).
void TESObjectLIGH_FixGravityRecursive()
{
}
}   // namespace f4m_140321e00

// @f4 0x140322270
// GetComponentsTESObjectLIGH   teslight.cpp:495
namespace f4m_140322280 {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class TESWeightForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESValueForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSOpenCloseForm
{
public:
    virtual ~BGSOpenCloseForm();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

// The first part of the class: up to the components this function returns.
class TESObjectLIGH :
    public TESBoundObject,
    public BGSModelMaterialSwap,
    public TESIcon,
    public BGSMessageIcon,
    public TESWeightForm,
    public TESValueForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPropertySheet,
    public BGSOpenCloseForm,
    public BGSKeywordForm
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CMMS = 0x534d4d43,   // the model
    COMPONENT_ID_CDOF = 0x464f4443,   // the destruction data
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
    COMPONENT_ID_CPRS = 0x53525043,   // the property sheet
    COMPONENT_ID_CWGT = 0x54475743,   // the weight
    COMPONENT_ID_CVAL = 0x4c415643,   // the value
    COMPONENT_ID_CEQT = 0x54514543,   // the equip type
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a light, or null.
BaseFormComponent* GetComponentsLIGH(TESForm* form, unsigned int componentID)
{
    TESObjectLIGH* const item = static_cast<TESObjectLIGH*>(form);
    BaseFormComponent* component = 0;
    if (componentID == COMPONENT_ID_CMMS)
        component = static_cast<BGSModelMaterialSwap*>(item);
    else if (componentID == COMPONENT_ID_CDOF)
        component = static_cast<BGSDestructibleObjectForm*>(item);
    else if (componentID == COMPONENT_ID_CKWD)
        component = static_cast<BGSKeywordForm*>(item);
    else if (componentID == COMPONENT_ID_CPRS)
        component = static_cast<BGSPropertySheet*>(item);
    else if (componentID == COMPONENT_ID_CWGT)
        component = static_cast<TESWeightForm*>(item);
    else if (componentID == COMPONENT_ID_CVAL)
        component = static_cast<TESValueForm*>(item);
    else if (componentID == COMPONENT_ID_CEQT)
        component = static_cast<BGSEquipType*>(item);
    return component;
}
}   // namespace f4m_140322280

// @f4 0x1403223f0
// `anonymous namespace'::FindOrCreateNodeByName   teslight.cpp:826
namespace f4m_140322400 {
// Runs the operation with the context.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphNodes(void* aSelf, void** aContext);

// Runs the operation with a context holding the self pointer.
// src: reasoned name
void* FindOrCreateNodeByName_f(void* self, void* a2)
{
    void* result = NULL;
    void* context[3];
    context[0] = &result;
    context[1] = a2;
    context[2] = &self;
    BSVisit_TraverseScenegraphNodes(self, context);
    return result;
}
}   // namespace f4m_140322400

// @f4 0x140322450
// <lambda_94a5d1d568350b67de3b257c5c1ceacb>::operator()   teslight.cpp:830
namespace f4m_140322460 {
struct SceneObject;
struct LoadedNode;
struct ResourceName;
struct LoadContext;

struct ContextProvider;
struct ContextDispatch
{
    void* precedingMethods[4];
    LoadContext* (*getContext)(ContextProvider*);
};

struct ContextProvider
{
    const ContextDispatch* dispatch;
};

struct NodeVisitor
{
    LoadedNode** output;
    ResourceName* name;
    ContextProvider* const* provider;
};

LoadedNode* BSConnectPoint_FindOrCreateNode(SceneObject*, ResourceName*, const char*, LoadContext*, void*);

uint32_t lambda_94a5d1d5_op_call(NodeVisitor* visitor, SceneObject* object)
{
    uint32_t result = 0;
    if (object)
    {
        ContextProvider* provider = *visitor->provider;
        LoadContext* context = provider ? provider->dispatch->getContext(provider) : 0;
        *visitor->output = BSConnectPoint_FindOrCreateNode(object, visitor->name, 0, context, 0);
        if (*visitor->output)
            result = 1;
    }
    return result;
}
}   // namespace f4m_140322460

// @f4 0x1403224e0
// <lambda_53d87973cac5dbf189b7416cc29e1412>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403224f0 {
struct Resource;
struct ResourceRegistry;

struct ResourceManager
{
    uint8_t managerState[0x200];
    uint8_t registryStorage;
};

struct ResourceVisitor
{
    uint32_t category;
};

extern ResourceManager* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(ResourceRegistry* registry, Resource* resource, uint32_t category);

bool lambda_53d87973_op_call(const ResourceVisitor* visitor, Resource* const* entry)
{
    Resource* resource = *entry;
    if (resource)
    {
        ResourceRegistry* registry = reinterpret_cast<ResourceRegistry*>(&DAT_1438ccfd0->registryStorage);
        BSResource_Streamer_RescheduleEntry_2(registry, resource, visitor->category);
    }
    return false;
}
}   // namespace f4m_1403224f0

// @f4 0x140322560
// <lambda_415731f3816184821c2743be0c963f21>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140322570 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_415731f3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140322570

// @f4 0x1403225e0
// <lambda_34742e90ffa260633924de39732e58c0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403225f0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_34742e90_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403225f0

// @f4 0x1403226b0
// <lambda_8fc70e002b1034f9f6928bd43440d23c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403226c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8fc70e00_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403226c0

// @f4 0x140322700
// <lambda_8fc70e002b1034f9f6928bd43440d23c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140322710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8fc70e00(ManagedObject* const& object)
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
}   // namespace f4m_140322710

// @f4 0x140322780
// <lambda_b668765978668584d692f532256595ff>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140322790 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b6687659_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140322790

// @f4 0x1403227a0
// <lambda_b668765978668584d692f532256595ff>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403227b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b6687659(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403227b0

// @f4 0x1403227f0
// <lambda_36399d6bf0662686e70f6323dd5d9de2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140322800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36399d6b_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140322800

// @f4 0x140322840
// <lambda_36399d6bf0662686e70f6323dd5d9de2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140322850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36399d6b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140322850

// @f4 0x140322930
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_fb7ea5622fa1ec45112c3c1e693ce4eb> >   bstarray.h:712
namespace f4m_140322940 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140322940

// @f4 0x1403229b0
// BGSEquipSlot::ForEachBaseSlot<<lambda_e4f676e7e584d927c5954a567ea61d95>,<lambda_63e4732932c93c538799cacd5b24fb45> >   bgsequipslot.h:126
namespace f4m_1403229c0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1403229c0

// @f4 0x140322a90
// TESForm::InitItemTT<BGSLensFlare,TESForm::DefaultFormIDResolver<BGSLensFlare> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLensFlare_DEFINED")
namespace f4m_140322aa0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLensFlare_DEFINED
#define F4_FORM_REFERENCE_BGSLensFlare_DEFINED
class BGSLensFlare : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSLensFlare>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSLensFlare*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140322aa0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLensFlare_DEFINED")

// @f4 0x140322b10
// BSVisit::TraverseScenegraphNodes<<lambda_94a5d1d568350b67de3b257c5c1ceacb> >   bsnodevisitation.h:92
namespace f4m_140322b20 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_94a5d1d5_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_94a5d1d5_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_94a5d1d5_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140322b20

// @f4 0x140322bd0
// ConcreteFormFactory<TESObjectLIGH,34>::ConcreteFormFactory<TESObjectLIGH,34>   tesform.h:206
namespace f4m_140322be0 {
class TESForm;
class TESObjectLIGH;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLIGH, 34>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(34, this);
}
}   // namespace f4m_140322be0

// @f4 0x140322ce0
// ConcreteFormFactory<TESObjectLIGH,34>::~ConcreteFormFactory<TESObjectLIGH,34>   tesform.h:207
namespace f4m_140322cf0 {
class TESForm;
class TESObjectLIGH;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(34);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140322cf0

// @f4 0x140322d50
// NiPointer<BSLight>::operator=   nismartpointer.h:155
namespace f4m_140322d60 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140322d60

// @f4 0x140322d90
// SettingT<INISettingCollection>::operator=   setting.h:1052
namespace f4m_140322da0 {
void SettingHandlerMap_SettingUpdated(void*, int);

void* SettingT_op_assign(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    SettingHandlerMap_SettingUpdated(apArg1, aArg2);
    return apArg1;
}
}   // namespace f4m_140322da0

// @f4 0x140322db0
// SettingT<INISettingCollection>::operator=   setting.h:1058
namespace f4m_140322dc0 {
struct FloatHolder_140322dc0 {
    void* unk00;   
    float value;   
};

void SettingHandlerMap_SettingUpdated(FloatHolder_140322dc0* self);

FloatHolder_140322dc0* SettingT_op_assign_2(FloatHolder_140322dc0* self, float value)
{
    self->value = value;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace f4m_140322dc0

// @f4 0x140322dd0
// Setting::operator=   setting.h:204
namespace f4m_140322de0 {
void SettingHandlerMap_SettingUpdated(void*, int);

void* Setting_op_assign(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    SettingHandlerMap_SettingUpdated(apArg1, aArg2);
    return apArg1;
}
}   // namespace f4m_140322de0

// @f4 0x140322e60
// TESForm::DefaultFormIDResolver<BGSLensFlare>::operator()   tesform.h:1147
namespace f4m_140322e70 {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e1bc0[];
extern unsigned char DAT_1436cb140[];

uint64_t TESForm_DefaultFormIDResolver_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e1bc0), 0);
    return callResult2;
}
}   // namespace f4m_140322e70

// @f4 0x140322f20
// ConcreteFormFactory<TESObjectLIGH,34>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140322f30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectLIGH;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectLIGH, 34>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectLIGH, 34>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140322f30
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140322f90
// ConcreteObjectFormFactory<TESObjectLIGH,34,6,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140322fa0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectLIGH;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectLIGH, 34>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectLIGH, 34>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140322fa0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140323000
// BGSOpenCloseForm::`scalar deleting destructor'
namespace f4m_140323010 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c790c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSOpenCloseForm_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c790c8;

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
}   // namespace f4m_140323010

// @f4 0x140323050
// TESObjectLIGH::`scalar deleting destructor'
namespace f4m_140323060 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct TESObjectLIGH;  // src: PDB 1.10.155

void TESObjectLIGH_dtor(TESObjectLIGH* self);                      // TESObjectLIGH::~TESObjectLIGH  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool shouldFree); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);           // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// TESObjectLIGH::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
TESObjectLIGH* TESObjectLIGH_scalar_deleting_destructor(TESObjectLIGH* self, int flags)
{
    TESObjectLIGH_dtor(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140323060

// @f4 0x1403230b0
// ConcreteFormFactory<TESObjectLIGH,34>::Create   tesform.h:210
namespace f4m_1403230c0 {
class MemoryManager;
class TESObjectLIGH;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectLIGH* TESObjectLIGH_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectLIGH, static_cast<ENUM_FORM_ID>(34)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectLIGH* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectLIGH* ConcreteFormFactory<TESObjectLIGH, static_cast<ENUM_FORM_ID>(34)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1c0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectLIGH_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403230c0

// @f4 0x1403231d0
// ConcreteFormFactory<TESObjectLIGH,34>::GetFormID   tesform.h:219
namespace f4m_1403231e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectLIGH factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectLIGHFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x22);
}
}   // namespace f4m_1403231e0

// @f4 0x1403231e0
// ConcreteFormFactory<TESObjectLIGH,34>::GetFormName   tesform.h:215
namespace f4m_1403231f0 {
class TESObjectLIGHFactory
{
public:
    virtual ~TESObjectLIGHFactory();
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* formName;
};

const char* TESObjectLIGHFactory::ConcreteFormFactory_GetFormName() const
{
    return formName;
}
}   // namespace f4m_1403231f0

// @f4 0x1403231f0
// TESObjectLIGH::GetHemiShadow   teslight.h:285
namespace f4m_140323200 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetHemiShadow(Obj* self) { return (self->m_value >> 11) & 1; }
}   // namespace f4m_140323200

// @f4 0x140323200
// TESObjectLIGH::GetIgnoreRim   teslight.h:309
namespace f4m_140323210 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetIgnoreRim(Obj* self) { return (self->m_value >> 19) & 1; }
}   // namespace f4m_140323210

// @f4 0x140323210
// TESObjectLIGH::GetIgnoreRoughness   teslight.h:306
namespace f4m_140323220 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetIgnoreRoughness(Obj* self) { return (self->m_value >> 18) & 1; }
}   // namespace f4m_140323220

// @f4 0x140323220
// TESObjectLIGH::GetLensFlare   teslight.h:320
namespace f4m_140323230 {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

void* TESObjectLIGH_GetLensFlare(Obj* self) { return self->m_value; }
}   // namespace f4m_140323230

// @f4 0x140323230
// TESObjectLIGH::GetNearDistance   teslight.h:219
namespace f4m_140323240 {
struct Obj {
    char m_pad_0x0[0x160];
    float m_value;
};

float TESObjectLIGH_GetNearDistance(Obj* self) { return self->m_value; }
}   // namespace f4m_140323240

// @f4 0x140323240
// TESObjectREFR::GetNoLandLighting   tesobjectrefr.h:557
namespace f4m_140323250 {
struct Record_140323250
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectREFR_GetNoLandLighting(const Record_140323250* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 17);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140323250

// @f4 0x140323250
// TESObjectREFR::GetNoWaterLighting   tesobjectrefr.h:558
namespace f4m_140323260 {
struct Record_140323260
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectREFR_GetNoWaterLighting(const Record_140323260* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140323260

// @f4 0x140323260
// ConcreteObjectFormFactory<TESObjectLIGH,34,6,3>::GetObjectCategory   tesform.h:235
namespace f4m_140323270 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectLIGH factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectLIGHFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140323270

// @f4 0x140323270
// ConcreteObjectFormFactory<TESObjectLIGH,34,6,3>::GetObjectName   tesform.h:233
namespace f4m_140323280 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140323280

// @f4 0x140323280
// ConcreteObjectFormFactory<TESObjectLIGH,34,6,3>::GetObjectType   tesform.h:234
namespace f4m_140323290 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectLIGH factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(6);
}
}   // namespace f4m_140323290

// @f4 0x140323290
// TESObjectLIGH::GetOmniShadow   teslight.h:288
namespace f4m_1403232a0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetOmniShadow(Obj* self) { return (self->m_value >> 12) & 1; }
}   // namespace f4m_1403232a0

// @f4 0x1403232a0
// TESObjectLIGH::GetPortalStrict   teslight.h:291
namespace f4m_1403232b0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetPortalStrict(Obj* self) { return (self->m_value >> 13) & 1; }
}   // namespace f4m_1403232b0

// @f4 0x1403232b0
// TESObjectLIGH::GetPulse   teslight.h:276
namespace f4m_1403232c0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetPulse(Obj* self) { return (self->m_value >> 7) & 1; }
}   // namespace f4m_1403232c0

// @f4 0x1403232c0
// TESObjectLIGH::GetPulseSlow   teslight.h:279
namespace f4m_1403232d0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetPulseSlow(Obj* self) { return (self->m_value >> 8) & 1; }
}   // namespace f4m_1403232d0

// @f4 0x1403232d0
// TESObjectLIGH::GetSpecular   teslight.h:300
namespace f4m_1403232e0 {
struct Object;

struct Object
{
	char pad00[0x154];
	unsigned int u154;
};



unsigned int TESObjectLIGH_GetSpecular(Object* apThis)
{

	return ~(apThis->u154 >> 0xf) & 1;
}
}   // namespace f4m_1403232e0

// @f4 0x1403232e0
// TESObjectLIGH::GetSpotNonShadow   teslight.h:294
namespace f4m_1403232f0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetSpotNonShadow(Obj* self) { return (self->m_value >> 14) & 1; }
}   // namespace f4m_1403232f0

// @f4 0x1403232f0
// TESObjectLIGH::GetSpotShadow   teslight.h:282
namespace f4m_140323300 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetSpotShadow(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace f4m_140323300

// @f4 0x140323300
// NiSinCosQ   nimath.h:106
namespace f4m_140323310 {
struct ImageLayout
{
    uint8_t unknown000[0x5c09030];
    uint32_t unknown5c09030[0x200];
    uint32_t unknown5c09830[0x200];
};

extern float DAT_142c4b1dc;
extern float NI_TWO_PI;
extern ImageLayout DAT_140000000;

void NiSinCosQ_f(float value, uint32_t* firstResult, uint32_t* secondResult)
{
    int32_t index = (int32_t)(DAT_142c4b1dc / NI_TWO_PI * value) & 0x1ff;
    *firstResult = DAT_140000000.unknown5c09030[index];
    *secondResult = DAT_140000000.unknown5c09830[index];
}
}   // namespace f4m_140323310

// @f4 0x140323340
// NiSinQ   nimath.h:90
namespace f4m_140323350 {
extern float DAT_142c4b1dc;
extern float NI_TWO_PI;
extern float s_fSinTableA[];

float NiSinQ(float value)
{
    return s_fSinTableA[(int)(DAT_142c4b1dc / NI_TWO_PI * value) & 0x1ff];
}
}   // namespace f4m_140323350

// @f4 0x140323370
// FixedStrings::QAttachLightOverride   globalfunc.h:552
namespace f4m_140323380 {
// src: reasoned name

extern unsigned char FixedStrings_strAttachLightOverride[];

void* FixedStrings_QAttachLightOverride()
{
    return FixedStrings_strAttachLightOverride;
}
}   // namespace f4m_140323380

// @f4 0x140323380
// TESObjectLIGH::QGodRayNearClipDistance   teslight.h:315
namespace f4m_140323390 {
struct Obj {
    char m_pad_0x0[0x17c];
    float m_value;
};

float TESObjectLIGH_QGodRayNearClipDistance(Obj* self) { return self->m_value; }
}   // namespace f4m_140323390

// @f4 0x140323390
// TESObjectLIGH::QGodRays   teslight.h:324
namespace f4m_1403233a0 {
struct Obj {
    char m_pad_0x0[0x1b8];
    void* m_value;
};

void* TESObjectLIGH_QGodRays(Obj* self) { return self->m_value; }
}   // namespace f4m_1403233a0

// @f4 0x1403233a0
// BGSGodRays::QIntensity   bgsgodrays.h:41
namespace f4m_1403233b0 {
// BGSGodRays_QIntensity: float getter at offset 0x44.
// src: reasoned â€” movss getter shape.
struct Self1403233b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    int pad40;
    float value;
};
float BGSGodRays_QIntensity(Self1403233b0* self) { return self->value; }
}   // namespace f4m_1403233b0

// @f4 0x1403233b0
// FixedStrings::QTorchFire   globalfunc.h:564
namespace f4m_1403233c0 {
// src: reasoned name

extern unsigned char FixedStrings_strTorchFire[];

void* FixedStrings_QTorchFire()
{
    return FixedStrings_strTorchFire;
}
}   // namespace f4m_1403233c0

// @f4 0x1403233c0
// NiLight::SetAmbientColor   nilight.inl:27
namespace f4m_1403233d0 {
// NiLight_SetAmbientColor: copies the given three floats (a point) into +0x120.
// src: reasoned (name unknown)
struct Point3_1403233d0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1403233d0 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    Point3_1403233d0 point;  // 120

    void NiLight_SetAmbientColor(const Point3_1403233d0& a_point);
};

void Object_1403233d0::NiLight_SetAmbientColor(const Point3_1403233d0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1403233d0

// @f4 0x1403233e0
// NiPointLight::SetAnimOffsets   nipointlight.h:51
namespace f4m_1403233f0 {
struct Object;

struct Object
{
	char pad00[0x17c];
	float f17c;
	float f180;
	float f184;
};



void NiPointLight_SetAnimOffsets(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	apThis->f17c = afArg1;
	apThis->f180 = afArg2;
	apThis->f184 = afArg3;
}
}   // namespace f4m_1403233f0

// @f4 0x140323400
// NiPointLight::SetConstantAttenuation   nipointlight.inl:18
namespace f4m_140323410 {
struct Object_140323410
{
    char pad00[0x170];
    float value;                // 0x170

    void NiPointLight_SetConstantAttenuation(float v);
};

void Object_140323410::NiPointLight_SetConstantAttenuation(float v)
{
    value = v;
}
}   // namespace f4m_140323410

// @f4 0x140323410
// NiLight::SetDiffuseColor   nilight.inl:37
namespace f4m_140323420 {
// NiLight_SetDiffuseColor: copies the given three floats (a point) into +0x12C.
// src: reasoned (name unknown)
struct Point3_140323420 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_140323420 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint32_t unk128;  // 128
    Point3_140323420 point;  // 12C

    void NiLight_SetDiffuseColor(const Point3_140323420& a_point);
};

void Object_140323420::NiLight_SetDiffuseColor(const Point3_140323420& a_point)
{
    point = a_point;
}
}   // namespace f4m_140323420

// @f4 0x140323430
// NiLight::SetDimmer   nilight.inl:17
namespace f4m_140323440 {
// NiLight_SetDimmer: sets the float at +0x144.
// src: reasoned (name unknown)
struct Object_140323440 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t unk140;  // 140
    float    value;  // 144

    void NiLight_SetDimmer(float a_value);
};

void Object_140323440::NiLight_SetDimmer(float a_value)
{
    value = a_value;
}
}   // namespace f4m_140323440

// @f4 0x140323440
// TESObjectLIGH::SetDynamic   teslight.h:253
namespace f4m_140323450 {
// TESObjectLIGH_SetDynamic: sets or clears flag 0x1 of the flags at +0x154.
// src: reasoned (name unknown)
struct Object_140323450 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint32_t unk150;  // 150
    uint32_t flags;  // 154

    void TESObjectLIGH_SetDynamic(bool a_set);
};

void Object_140323450::TESObjectLIGH_SetDynamic(bool a_set)
{
    if (a_set) {
        flags |= 0x1;
    } else {
        flags &= ~0x1u;
    }
}
}   // namespace f4m_140323450

// @f4 0x140323460
// NiTexture::SetFlag   nitexture.h:118
namespace f4m_140323470 {
struct FlagHolder_140323470
{
    char pad00[0x18];
    uint32_t flags;     // 0x18

    void NiTexture_SetFlag(uint32_t mask, bool set);
};

// Sets or clears the given flag bits.
void FlagHolder_140323470::NiTexture_SetFlag(uint32_t mask, bool set)
{
    if (set)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140323470

// @f4 0x140323470
// NiPointLight::SetLinearAttenuation   nipointlight.inl:28
namespace f4m_140323480 {
// NiPointLight_SetLinearAttenuation: sets the float at +0x174.
// src: reasoned (name unknown)
struct Object_140323480 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint32_t unk170;  // 170
    float    value;  // 174

    void NiPointLight_SetLinearAttenuation(float a_value);
};

void Object_140323480::NiPointLight_SetLinearAttenuation(float a_value)
{
    value = a_value;
}
}   // namespace f4m_140323480

// @f4 0x140323480
// TESObjectLIGH::SetSound   teslight.h:197
namespace f4m_140323490 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void TESObjectLIGH_SetSound(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140323490

// @f4 0x140323490
// NiLight::SetSpecularColor   nilight.inl:47
namespace f4m_1403234a0 {
// NiLight_SetSpecularColor: copies the given three floats (a point) into +0x138.
// src: reasoned (name unknown)
struct Point3_1403234a0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1403234a0 {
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
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    Point3_1403234a0 point;  // 138

    void NiLight_SetSpecularColor(const Point3_1403234a0& a_point);
};

void Object_1403234a0::NiLight_SetSpecularColor(const Point3_1403234a0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1403234a0

// @f4 0x1403234b0
// NiPointer<NiLight>::getPtr   nismartpointer.h:191
namespace f4m_1403234c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403234c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_getPtr(Owner_1403234c0* p) { return p->value; }
}   // namespace f4m_1403234c0

// @f4 0x1429c4220
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c4230 {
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
}   // namespace f4m_1429c4230

// @f4 0x1429c4250
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c4260 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c4260

// @f4 0x1429c4260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c4270 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c4270

// @f4 0x1429c4270
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429c4280 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c4280

// @f4 0x1429c4280
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c4290 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c4290

// @f4 0x1429c4290
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c42a0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c42a0

// @f4 0x1429c42a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429c42b0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429c42b0

// @f4 0x1429c42b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c42c0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429c42c0

// @f4 0x1429c42c0
// `dynamic initializer for 'ATTENUATION_SETTINGS::bOutQuadInLin''   teslight.cpp:139
namespace f4m_1429c42d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting ATTENUATION_SETTINGS_bOutQuadInLin;   // INISetting "bOutQuadInLin:bLightAttenuation"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bOutQuadInLin();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bOutQuadInLin:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "bOutQuadInLin:bLightAttenuation" (the key of the setting at ATTENUATION_SETTINGS_bOutQuadInLin)
void InitINISetting_bOutQuadInLin_bLightAttenuation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&ATTENUATION_SETTINGS_bOutQuadInLin);
    etMemContextS = uiSaved;
    atexit_f(destroy_bOutQuadInLin);
}
}   // namespace f4m_1429c42d0

// @f4 0x1429c4320
// `dynamic initializer for 'ATTENUATION_SETTINGS::eLinearMethod''   teslight.cpp:134
namespace f4m_1429c4330 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting ATTENUATION_SETTINGS_eLinearMethod;   // INISetting "uLinearMethod:bLightAttenuation"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_eLinearMethod();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uLinearMethod:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "uLinearMethod:bLightAttenuation" (the key of the setting at ATTENUATION_SETTINGS_eLinearMethod)
void InitINISetting_uLinearMethod_bLightAttenuation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&ATTENUATION_SETTINGS_eLinearMethod);
    etMemContextS = uiSaved;
    atexit_f(destroy_eLinearMethod);
}
}   // namespace f4m_1429c4330

// @f4 0x1429c4380
// `dynamic initializer for 'ATTENUATION_SETTINGS::eQuadraticMethod''   teslight.cpp:135
namespace f4m_1429c4390 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting ATTENUATION_SETTINGS_eQuadraticMethod;   // INISetting "uQuadraticMethod:bLightAttenuation"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_eQuadraticMethod();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uQuadraticMethod:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "uQuadraticMethod:bLightAttenuation" (the key of the setting at ATTENUATION_SETTINGS_eQuadraticMethod)
void InitINISetting_uQuadraticMethod_bLightAttenuation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&ATTENUATION_SETTINGS_eQuadraticMethod);
    etMemContextS = uiSaved;
    atexit_f(destroy_eQuadraticMethod);
}
}   // namespace f4m_1429c4390

// @f4 0x1429c43e0
// `dynamic initializer for 'ATTENUATION_SETTINGS::fConstantValue''   teslight.cpp:138
namespace f4m_1429c43f0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fConstantValue;
void DestroyINISetting_fConstantValue_bLightAttenuation();
int atexit_f(void (*apFunc)());

// src: STRING "fConstantValue:bLightAttenuation"
void InitINISetting_fConstantValue_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fConstantValue, 0.0f);
    atexit_f(DestroyINISetting_fConstantValue_bLightAttenuation);
}
}   // namespace f4m_1429c43f0

// @f4 0x1429c4450
// `dynamic initializer for 'ATTENUATION_SETTINGS::fLinearRadiusMult''   teslight.cpp:140
namespace f4m_1429c4460 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fLinearRadiusMult;
void DestroyINISetting_fLinearRadiusMult_bLightAttenuation();
int atexit_f(void (*apFunc)());

// src: STRING "fLinearRadiusMult:bLightAttenuation"
void InitINISetting_fLinearRadiusMult_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fLinearRadiusMult, 1.0f);
    atexit_f(DestroyINISetting_fLinearRadiusMult_bLightAttenuation);
}
}   // namespace f4m_1429c4460

// @f4 0x1429c44c0
// `dynamic initializer for 'ATTENUATION_SETTINGS::fLinearValue''   teslight.cpp:136
namespace f4m_1429c44d0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fLinearValue;
void DestroyINISetting_fLinearValue_bLightAttenuation();
int atexit_f(void (*apFunc)());

// src: STRING "fLinearValue:bLightAttenuation"
void InitINISetting_fLinearValue_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fLinearValue, 3.0f);
    atexit_f(DestroyINISetting_fLinearValue_bLightAttenuation);
}
}   // namespace f4m_1429c44d0

// @f4 0x1429c4530
// `dynamic initializer for 'ATTENUATION_SETTINGS::fQuadraticRadiusMult''   teslight.cpp:141
namespace f4m_1429c4540 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fQuadraticRadiusMult;
void DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation();
int atexit_f(void (*apFunc)());

// src: STRING "fQuadraticRadiusMult:bLightAttenuation"
void InitINISetting_fQuadraticRadiusMult_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fQuadraticRadiusMult, 1.0f);
    atexit_f(DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation);
}
}   // namespace f4m_1429c4540

// @f4 0x1429c45a0
// `dynamic initializer for 'ATTENUATION_SETTINGS::fQuadraticValue''   teslight.cpp:137
namespace f4m_1429c45b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fQuadraticValue;
void DestroyINISetting_fQuadraticValue_bLightAttenuation();
int atexit_f(void (*apFunc)());

// src: STRING "fQuadraticValue:bLightAttenuation"
void InitINISetting_fQuadraticValue_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fQuadraticValue, 16.0f);
    atexit_f(DestroyINISetting_fQuadraticValue_bLightAttenuation);
}
}   // namespace f4m_1429c45b0

// @f4 0x1429c4610
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c4620 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c4620

// @f4 0x1429c4630
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c4640 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c4640

// @f4 0x1429c4650
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c4660 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c4660

// @f4 0x1429c4660
// `dynamic initializer for 'LightBoxLink_DO''   teslight.cpp:143
namespace f4m_1429c4670 {
extern unsigned char LightBoxLink_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_LightBoxLink_DO();

void init_LightBoxLink_DO()
{
    BGSDefaultObject_ctor(LightBoxLink_DO_f, "LightBoxLink_DO", 4, "Keyword for linking a light to a light box");
    atexit_f(destroy_LightBoxLink_DO);
}
}   // namespace f4m_1429c4670

// @f4 0x1429c46a0
// `dynamic initializer for 'LightEquipSlot''   teslight.cpp:146
namespace f4m_1429c46b0 {
extern unsigned char LightEquipSlot_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_LightEquipSlot();

void init_LightEquipSlot()
{
    BGSDefaultObject_ctor(LightEquipSlot_f, "Light Equip Slot", 0x7c, "Default Equip Slot for lights");
    atexit_f(destroy_LightEquipSlot);
}
}   // namespace f4m_1429c46b0

// @f4 0x1429c46e0
// `anonymous namespace'::`dynamic initializer for 'TESObjectLIGHregister''   teslight.cpp:524
namespace f4m_1429c46f0 {
extern unsigned char DAT_1458e3742[];

typedef void (*GetComponentsFunc)(void*, unsigned int);

void __fastcall RegisterComponentAccessFunction_ctor(void* a1, unsigned char a2, GetComponentsFunc a3);
void GetComponentsTESObjectLIGH_f(void);

void __fastcall init_TESObjectLIGHregister(void)
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3742, 0x22u, (GetComponentsFunc)GetComponentsTESObjectLIGH_f);
}
}   // namespace f4m_1429c46f0

// @f4 0x1429c4700
// `dynamic initializer for 'bAttenuationInitialized''   teslight.cpp:193
namespace f4m_1429c4710 {
extern unsigned char bAttenuationInitialized_f;
unsigned char GetAttenuationSettings();

void init_bAttenuationInitialized()
{
    bAttenuationInitialized_f = GetAttenuationSettings();
}
}   // namespace f4m_1429c4710

// @f4 0x1429c4840
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c4850 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c4850

// @f4 0x1429c4860
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c4870 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c4870

// @f4 0x1429c4880
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c4890 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c4890

// @f4 0x1429c48a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c48b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c48b0

// @f4 0x1429c48c0
// `anonymous namespace'::`dynamic initializer for 'sLightFactory''   teslight.cpp:523
namespace f4m_1429c48d0 {
extern void* sLightFactory_f;
extern void* DAT_142c79978[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLightFactory();
int atexit_f(void (*apFunc)());

void init_sLightFactory()
{
	IFormFactory_RegisterFormFactory(0x22, &sLightFactory_f);
	sLightFactory_f = DAT_142c79978;
	atexit_f(destroy_sLightFactory);
}
}   // namespace f4m_1429c48d0

// @f4 0x1429c48f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c4900 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e37f4;
extern "C" float DAT_1458e37f8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e37f4 = v;
    DAT_1458e37f8 = v;
}
}   // namespace f4m_1429c4900

// @f4 0x1429c4920
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c4930 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e37e4;
extern "C" float DAT_1458e37e8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e37e4 = v;
    DAT_1458e37e8 = v;
}
}   // namespace f4m_1429c4930

// @f4 0x142b64300
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b64310 {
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
void DestroyNiPtrArray_142b64310() {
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
}   // namespace f4m_142b64310

// @f4 0x142b64360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b64370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b64370

// @f4 0x142b64370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b64380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b64380

// @f4 0x142b64380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b64390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b64390

// @f4 0x142b64390
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b643a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b643a0

// @f4 0x142b643a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b643b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b643b0

// @f4 0x142b643b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b643c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b643c0

// @f4 0x142b643c0
// `dynamic atexit destructor for 'ATTENUATION_SETTINGS::bOutQuadInLin''
namespace f4m_142b643d0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bOutQuadInLin:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_bOutQuadInLin;

// Exit-time destructor of the INI setting "bOutQuadInLin:bLightAttenuation".  src: STRING "bOutQuadInLin:bLightAttenuation" (the setting's key)
void DestroyINISetting_bOutQuadInLin_bLightAttenuation()
{
    ATTENUATION_SETTINGS_bOutQuadInLin.~SettingT();
}
}   // namespace f4m_142b643d0

// @f4 0x142b64400
// `dynamic atexit destructor for 'ATTENUATION_SETTINGS::eLinearMethod''
namespace f4m_142b64410 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uLinearMethod:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_eLinearMethod;

// Exit-time destructor of the INI setting "uLinearMethod:bLightAttenuation".  src: STRING "uLinearMethod:bLightAttenuation" (the setting's key)
void DestroyINISetting_uLinearMethod_bLightAttenuation()
{
    ATTENUATION_SETTINGS_eLinearMethod.~SettingT();
}
}   // namespace f4m_142b64410

// @f4 0x142b64440
// `dynamic atexit destructor for 'ATTENUATION_SETTINGS::eQuadraticMethod''
namespace f4m_142b64450 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uQuadraticMethod:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_eQuadraticMethod;

// Exit-time destructor of the INI setting "uQuadraticMethod:bLightAttenuation".  src: STRING "uQuadraticMethod:bLightAttenuation" (the setting's key)
void DestroyINISetting_uQuadraticMethod_bLightAttenuation()
{
    ATTENUATION_SETTINGS_eQuadraticMethod.~SettingT();
}
}   // namespace f4m_142b64450

// @f4 0x142b64480
// `dynamic atexit destructor for 'ATTENUATION_SETTINGS::fConstantValue''
namespace f4m_142b64490 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fConstantValue:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fConstantValue;

// Exit-time destructor of the INI setting "fConstantValue:bLightAttenuation".  src: STRING "fConstantValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fConstantValue_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fConstantValue.~SettingT();
}
}   // namespace f4m_142b64490

// @f4 0x142b644c0
// `dynamic atexit destructor for 'ATTENUATION_SETTINGS::fLinearRadiusMult''
namespace f4m_142b644d0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLinearRadiusMult:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fLinearRadiusMult;

// Exit-time destructor of the INI setting "fLinearRadiusMult:bLightAttenuation".  src: STRING "fLinearRadiusMult:bLightAttenuation" (the setting's key)
void DestroyINISetting_fLinearRadiusMult_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fLinearRadiusMult.~SettingT();
}
}   // namespace f4m_142b644d0

// @f4 0x142b64500
// `dynamic atexit destructor for 'ATTENUATION_SETTINGS::fLinearValue''
namespace f4m_142b64510 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLinearValue:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fLinearValue;

// Exit-time destructor of the INI setting "fLinearValue:bLightAttenuation".  src: STRING "fLinearValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fLinearValue_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fLinearValue.~SettingT();
}
}   // namespace f4m_142b64510

// @f4 0x142b64540
// `dynamic atexit destructor for 'ATTENUATION_SETTINGS::fQuadraticRadiusMult''
namespace f4m_142b64550 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fQuadraticRadiusMult:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fQuadraticRadiusMult;

// Exit-time destructor of the INI setting "fQuadraticRadiusMult:bLightAttenuation".  src: STRING "fQuadraticRadiusMult:bLightAttenuation" (the setting's key)
void DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fQuadraticRadiusMult.~SettingT();
}
}   // namespace f4m_142b64550

// @f4 0x142b64580
// `dynamic atexit destructor for 'ATTENUATION_SETTINGS::fQuadraticValue''
namespace f4m_142b64590 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fQuadraticValue:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fQuadraticValue;

// Exit-time destructor of the INI setting "fQuadraticValue:bLightAttenuation".  src: STRING "fQuadraticValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fQuadraticValue_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fQuadraticValue.~SettingT();
}
}   // namespace f4m_142b64590

// @f4 0x142b645c0
// `dynamic atexit destructor for 'LightBoxLink_DO''
namespace f4m_142b645d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LightBoxLink_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_LightBoxLink_DO() { BGSDefaultObject_dtor(&LightBoxLink_DO_f); }
}   // namespace f4m_142b645d0

// @f4 0x142b645d0
// `dynamic atexit destructor for 'LightEquipSlot''
namespace f4m_142b645e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LightEquipSlot_f;
void BGSDefaultObject_dtor(void *object);

void destroy_LightEquipSlot() { BGSDefaultObject_dtor(&LightEquipSlot_f); }
}   // namespace f4m_142b645e0
