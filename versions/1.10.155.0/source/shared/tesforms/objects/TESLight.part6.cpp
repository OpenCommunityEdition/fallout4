#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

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
