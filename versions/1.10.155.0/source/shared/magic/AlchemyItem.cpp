#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <cstdint>
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <string.h>

// @f4 0x140069b10
// AlchemyItem::~AlchemyItem   alchemyitem.cpp:72
namespace f4m_140069b10 {
// AlchemyItem::~AlchemyItem // src: PDB 1.10.155
// Restores the AlchemyItem subobject vftables, releases owned data, then destroys each base in reverse order.

extern void MagicItem_RemoveAllEffects(void* self);   // MagicItem::RemoveAllEffects
extern void TESForm_ClearData(void* self);   // TESForm::ClearData
extern void TESTexture_dtor(void* self);   // TESTexture::~TESTexture
extern void BSFixedStringCS_dtor(void* self);   // BSFixedStringCS::~BSFixedStringCS
extern void BGSCraftingUseSound_dtor(void* self);   // BGSCraftingUseSound::~BGSCraftingUseSound
extern void BGSPickupPutdownSounds_dtor(void* self);   // BGSPickupPutdownSounds::~BGSPickupPutdownSounds
extern void BGSDestructibleObjectForm_dtor(void* self);   // BGSDestructibleObjectForm::~BGSDestructibleObjectForm
extern void TESWeightForm_dtor(void* self);   // TESWeightForm::~TESWeightForm
extern void BGSMessageIcon_dtor(void* self);   // BGSMessageIcon::~BGSMessageIcon
extern void BGSModelMaterialSwap_dtor(void* self);   // BGSModelMaterialSwap::~BGSModelMaterialSwap
extern void MagicItem_dtor(void* self);   // MagicItem::~MagicItem

extern const unsigned char DAT_142c4bf38[];  // BaseFormComponent vftable
extern const unsigned char DAT_142c4d068[];
extern const unsigned char DAT_142c4d498[];
extern const unsigned char DAT_142c4d4e8[];
extern const unsigned char DAT_142c4d530[];
extern const unsigned char DAT_142c4d558[];
extern const unsigned char DAT_142c4d5b8[];
extern const unsigned char DAT_142c4d618[];
extern const unsigned char DAT_142c4d658[];
extern const unsigned char DAT_142c4d698[];
extern const unsigned char DAT_142c4d6e8[];
extern const unsigned char DAT_142c4d728[];
extern const unsigned char DAT_142c4d768[];
extern const unsigned char DAT_142c4d7a8[];

struct VftHolder {
    void* vftable;
};

struct BSFixedStringData {
    void* data;
};

struct TESTextureSub {
    void* vftable;
};

struct AlchemyItem {
    VftHolder magicItem;              // 0x000
    char pad008[0x60];                // 0x008
    VftHolder fullName;               // 0x068
    char pad070[0x8];                 // 0x070
    VftHolder keywordForm;            // 0x078
    VftHolder keywordBase;            // 0x080
    char pad088[0x48];                // 0x088
    VftHolder materialSwap;           // 0x0d0
    char pad0d8[0x38];                // 0x0d8
    VftHolder icon;                   // 0x110
    char pad118[0x8];                 // 0x118
    VftHolder messageIconForm;        // 0x120
    char pad128[0x10];                // 0x128
    VftHolder weightForm;             // 0x138
    char pad140[0x8];                 // 0x140
    VftHolder equipType;              // 0x148
    char pad150[0x8];                 // 0x150
    VftHolder destructible;           // 0x158
    char pad160[0x8];                 // 0x160
    VftHolder pickupPutdown;          // 0x168
    char pad170[0x10];                // 0x170
    VftHolder craftingUseSound;       // 0x180
    char pad188[0x8];                 // 0x188
    VftHolder description;            // 0x190
    char pad198[0x30];                // 0x198
    BSFixedStringData strAddictionNameStringData; // 0x1c8
    TESTextureSub messageIcon;        // 0x1d0
};

void AlchemyItem_dtor(AlchemyItem* self)
{
    self->magicItem.vftable = (void*)DAT_142c4d068;
    self->fullName.vftable = (void*)DAT_142c4d498;
    self->keywordForm.vftable = (void*)DAT_142c4d4e8;
    self->keywordBase.vftable = (void*)DAT_142c4d530;
    self->materialSwap.vftable = (void*)DAT_142c4d558;
    self->icon.vftable = (void*)DAT_142c4d5b8;
    self->messageIconForm.vftable = (void*)DAT_142c4d618;
    self->weightForm.vftable = (void*)DAT_142c4d658;
    self->equipType.vftable = (void*)DAT_142c4d698;
    self->destructible.vftable = (void*)DAT_142c4d6e8;
    self->pickupPutdown.vftable = (void*)DAT_142c4d728;
    self->craftingUseSound.vftable = (void*)DAT_142c4d768;
    self->description.vftable = (void*)DAT_142c4d7a8;

    MagicItem_RemoveAllEffects(self);
    TESForm_ClearData(self);
    TESTexture_dtor(&self->messageIcon);
    BSFixedStringCS_dtor(&self->strAddictionNameStringData);

    self->description.vftable = (void*)DAT_142c4bf38;
    BGSCraftingUseSound_dtor(&self->craftingUseSound);
    BGSPickupPutdownSounds_dtor(&self->pickupPutdown);
    BGSDestructibleObjectForm_dtor(&self->destructible);

    self->equipType.vftable = (void*)DAT_142c4bf38;
    TESWeightForm_dtor(&self->weightForm);
    BGSMessageIcon_dtor(&self->messageIconForm);
    TESTexture_dtor(&self->icon);
    BGSModelMaterialSwap_dtor(&self->materialSwap);

    return MagicItem_dtor(self);
}
}   // namespace f4m_140069b10

// @f4 0x140069ca0
// AlchemyItem::InitializeData   alchemyitem.cpp:78
namespace f4m_140069ca0 {
extern "C" void MagicItem_InitializeData(void*);

struct S {
    char unk00[0x1a8];
    int unk1a8;
    int unk1ac;
    uint64_t unk1b0;
    int unk1b8;
    char unk1bc[4];
    uint64_t unk1c0;
};

void AlchemyItem_InitializeData(S* self)
{
    self->unk1a8 = -1;
    self->unk1ac = 0;
    self->unk1b0 = 0;
    self->unk1b8 = 0;
    self->unk1c0 = 0;
    MagicItem_InitializeData(self);
}
}   // namespace f4m_140069ca0

// @f4 0x140069ce0
// AlchemyItem::ClearData   alchemyitem.cpp:89
namespace f4m_140069ce0 {
void MagicItem_RemoveAllEffects(void* object);
void TESForm_ClearData(void* object);

void AlchemyItem_ClearData(void* object)
{
    MagicItem_RemoveAllEffects(object);
    TESForm_ClearData(object);
}
}   // namespace f4m_140069ce0

// @f4 0x140069d10
// AlchemyItem::InitItemImpl   alchemyitem.cpp:99
namespace f4m_140069d10 {
class TESFile;

// The base of every game form.  src: modding community (layout), shared symbol map (member names)
class TESForm {
public:
    virtual void Unknown0();

    // Whether the form has already been through its post-load step.
    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class SpellItem : public TESForm {
};

class BGSSoundDescriptorForm;

// An ingestible item.  src: RTTI (the class owning this virtual function)
class AlchemyItem : public TESForm {
public:
    void InitItemImpl();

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    SpellItem* addiction;
    uint64_t unk1B8;
    BGSSoundDescriptorForm* consumptionSound;
};

void MagicItem_InitItemImpl(AlchemyItem* item);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor(uint32_t formID);

// Finishes loading the item: after the base class's step, the addiction spell and the consumption sound, which the
// record holds as form ids, are replaced by the forms they name.
// src: modding community (TESForm virtual function 0x16, InitItemImpl)
void AlchemyItem::InitItemImpl()
{
    if (IsInitialized()) {
        return;
    }
    MagicItem_InitItemImpl(this);

    uint32_t formID;

    SpellItem* spell = addiction;
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(spell));
    if (formID) {
        AddCompileIndex(formID, GetFile(-1));
        spell = dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(formID));
    }
    addiction = spell;

    BGSSoundDescriptorForm* sound = consumptionSound;
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sound));
    if (formID) {
        AddCompileIndex(formID, GetFile(-1));
        sound = BGSAudio_GetSoundDescriptor(formID);
    }
    consumptionSound = sound;
}
}   // namespace f4m_140069d10

// @f4 0x140069dd0
// AlchemyItem::GetDefaultKeyword   alchemyitem.cpp:191
namespace f4m_140069dd0 {
class AlchemyItem : public TESForm {
public:
    bool TESForm_QHasCurrents() const;
    const void* AlchemyItem_GetDefaultKeyword() const;
};

struct AlchemySharedDefaults;
extern AlchemySharedDefaults* BSTSingletonImplicit_QInstance();

// src: RTTI for AlchemyItem, virtual slot 7.
const void* AlchemyItem::AlchemyItem_GetDefaultKeyword() const
{
    AlchemySharedDefaults* defaults = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(defaults) + 0x790);
}
}   // namespace f4m_140069dd0

// @f4 0x140069df0
// AlchemyItem::GetAssociatedSkill   alchemyitem.cpp:205
namespace f4m_140069df0 {
class AlchemyItem : public TESForm {
public:
    void* AlchemyItem_GetAssociatedSkill() const;
};
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance_2();

// src: RTTI for AlchemyItem, virtual slot 122.
void* AlchemyItem::AlchemyItem_GetAssociatedSkill() const
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance_2();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x28);
}
}   // namespace f4m_140069df0

// @f4 0x140069e10
// AlchemyItem::InitFromChunk   alchemyitem.cpp:198
namespace f4m_140069e10 {
extern "C" void TESFile_GetChunkDataStructStream(void*, void*);

struct S {
    char unk00[0x1a8];
    int field;
};

void AlchemyItem_InitFromChunk(S* a, void* b)
{
    TESFile_GetChunkDataStructStream(b, &a->field);
}
}   // namespace f4m_140069e10

// @f4 0x140069e30
// AlchemyItem::LoadMagicItemChunk   alchemyitem.cpp:123
namespace f4m_140069e30 {
enum CHUNK_ID {
  DATA = 'ATAD',
  MODC = 'CDOM',
  DAMC = 'CMAD',
  DESC = 'CSED',
  MODD = 'DDOM',
  MOSD = 'DSOM',
  CUSD = 'DSUC',
  DSTD = 'DTSD',
  MODL = 'LDOM',
  DNAM = 'MAND',
  YNAM = 'MANY',
  ZNAM = 'MANZ',
  ICON = 'NOCI',
  MICO = 'OCIM',
  ETYP = 'PYTE',
  MODS = 'SDOM',
  MODT = 'TDOM',
  DEST = 'TSED'
};
class TESFile {
public:
  bool GetChunkData(void *, unsigned);
};
class TESForm {
public:
  virtual ~TESForm();
  void LoadData(TESFile *, void *, unsigned short);
};
class MagicItem : public TESForm {
  char formState[200];
};
class TESModel {
public:
  static void LoadModelChunk(TESModel *, TESFile *);
  void *methods;
  const char *cModel;
  void *pTexturesA;
  void *pMaterialsA;
  unsigned *pAddonsA;
  unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials,
      cFlags;
};
class BGSModelMaterialSwap : public TESModel {
public:
  class BGSMaterialSwap *pSwapForm;
  float fColorRemappingIndex;
};
class TESTexture {
public:
  void *methods;
  const char *texture;
  static void LoadTextureChunk(TESTexture *, TESFile *);
};
class TESIcon : public TESTexture {};
class BGSMessageIcon {
public:
  void *methods;
  TESIcon icon;
  static void LoadMessageIcon(BGSMessageIcon *, TESFile *);
};
class TESWeightForm {
  void *methods;
  float weight;
};
class BGSEquipType {
public:
  struct Methods {
    void *slots[8];
    void (*SetEquipSlot)(BGSEquipType *, size_t);
  } *methods;
  void *equipSlot;
  void setEquipSlot(size_t value) { methods->SetEquipSlot(this, value); }
};
class BGSDestructibleObjectForm {
  void *methods;
  void *destructibleData;

public:
  static void LoadChunk(BGSDestructibleObjectForm *, TESFile *);
};
class BGSPickupPutdownSounds {
public:
  void *methods;
  class BGSSoundDescriptorForm *pPickupSound, *pPutdownSound;
};
class BGSCraftingUseSound {
public:
  void *methods;
  size_t craftingUseSound;
};
class TESDescription {
  void *methods;
  unsigned uiFileOffset, uiChunkOffset;
  void *DescriptionText;

public:
  static void LoadDescriptionData(TESDescription *, TESFile *);
};
class BGSLocalizedString {
  void *text;

public:
  void LoadChunk(TESFile &);
};
extern bool ReadWidenedUnsignedValue(void *, unsigned __int64 *);
class AlchemyItem : public MagicItem,
                    public BGSModelMaterialSwap,
                    public TESIcon,
                    public BGSMessageIcon,
                    public TESWeightForm,
                    public BGSEquipType,
                    public BGSDestructibleObjectForm,
                    public BGSPickupPutdownSounds,
                    public BGSCraftingUseSound,
                    public TESDescription {
  struct Data {
    unsigned value, flags;
    class SpellItem *pAddictionItem;
    float fAddictionChance;
    BGSSoundDescriptorForm *pConsumptionSound;
    BGSLocalizedString strAddictionName;
  } data;
  TESIcon MessageIcon;

protected:
  virtual void LoadMagicItemChunk(TESFile *, CHUNK_ID);
};

// src: PC_PDB_2019 0x140069e30
void AlchemyItem::LoadMagicItemChunk(TESFile *apFile, CHUNK_ID apChunkID) {
  switch (apChunkID) {
  case DATA:
    LoadData(apFile, 0, 0);
    break;
  case MODC: {
    float fval = 0;
    apFile->GetChunkData(&fval, sizeof(fval));
    static_cast<BGSModelMaterialSwap *>(this)->fColorRemappingIndex = fval;
    break;
  }
  case MODD:
  case MOSD:
  case MODL:
  case MODT:
    TESModel::LoadModelChunk(this, apFile);
    break;
  case MODS: {
    unsigned uiid = 0;
    apFile->GetChunkData(&uiid, sizeof(uiid));
    static_cast<BGSModelMaterialSwap *>(this)->pSwapForm =
        reinterpret_cast<BGSMaterialSwap *>(size_t(uiid));
    break;
  }
  case ICON:
    TESTexture::LoadTextureChunk(static_cast<TESIcon *>(this), apFile);
    break;
  case MICO:
    BGSMessageIcon::LoadMessageIcon(this, apFile);
    break;
  case DAMC:
  case DSTD:
  case DEST:
    BGSDestructibleObjectForm::LoadChunk(this, apFile);
    break;
  case DESC:
    TESDescription::LoadDescriptionData(this, apFile);
    break;
  case DNAM:
    data.strAddictionName.LoadChunk(*apFile);
    break;
  case CUSD:
    ReadWidenedUnsignedValue(apFile, &craftingUseSound);
    break;
  case YNAM: {
    unsigned uipickupTemp = 0;
    apFile->GetChunkData(&uipickupTemp, sizeof(uipickupTemp));
    pPickupSound =
        reinterpret_cast<BGSSoundDescriptorForm *>(size_t(uipickupTemp));
    break;
  }
  case ZNAM: {
    unsigned uiputdownTemp = 0;
    apFile->GetChunkData(&uiputdownTemp, sizeof(uiputdownTemp));
    pPutdownSound =
        reinterpret_cast<BGSSoundDescriptorForm *>(size_t(uiputdownTemp));
    break;
  }
  case ETYP: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, sizeof(uitempint));
    setEquipSlot(uitempint);
    break;
  }
  }
}
}   // namespace f4m_140069e30

// @f4 0x14006a180
// AlchemyItem::CopyMagicItemData   alchemyitem.cpp:155
namespace f4m_14006a180 {
// AlchemyItem_CopyMagicItemData: AlchemyItem, virtual function slot 125. Copies the potion data and the name
// string from another form of the same type.

struct NameString
{
    void* data;
};

void BSFixedStringCS_op_assign(NameString* a_dst, NameString* a_src);

struct AlchemyItemData
{
    unsigned int value;
    unsigned int flags;
    void* addiction;
    unsigned int addictionChance;
    void* consumeSound;
};

class AlchemyItem
{
public:
    virtual void Unk_00();

    void AlchemyItem_CopyMagicItemData(AlchemyItem* a_other);

    unsigned char pad008[0x12];
    unsigned char formType;
    unsigned char pad01b[0x18d];
    AlchemyItemData data;
    NameString name;
};

void AlchemyItem::AlchemyItem_CopyMagicItemData(AlchemyItem* a_other)
{
    if (a_other && a_other->formType == formType) {
        data.value = a_other->data.value;
        data.flags = a_other->data.flags;
        data.addiction = a_other->data.addiction;
        data.addictionChance = a_other->data.addictionChance;
        data.consumeSound = a_other->data.consumeSound;
        BSFixedStringCS_op_assign(&name, &a_other->name);
    }
}
}   // namespace f4m_14006a180

// @f4 0x14006a1d0
// AlchemyItem::Data::LoadFrom   alchemyitem.cpp:212
namespace f4m_14006a1d0 {
// src: PC_PDB_2019 0x14006a1d0
// src: PC_PDB_2019 0x14006a1d0

struct LoadBuf_14006a1d0 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* m_ptr;

    void Read(void* dst, uint32_t size) {
        for (uint32_t i = 0; i < size; ++i) {
            ((uint8_t*)dst)[i] = *m_ptr++;
        }
    }
};

struct AlchemyData_14006a1d0 {
    int32_t costOverride;
    uint32_t flags;
    uint64_t pAddictionItem;
    float fAddictionChance;
    uint32_t f14;
    uint64_t pConsumptionSound;

    void LoadFrom(LoadBuf_14006a1d0* buf);
};

void AlchemyData_14006a1d0::LoadFrom(LoadBuf_14006a1d0* buf) {
    uint32_t f1 = 0;
    uint32_t f2 = 0;
    uint32_t f3 = 0;
    uint32_t f4 = 0;
    buf->Read(&f1, 4);
    buf->Read(&f2, 4);
    buf->Read(&f3, 4);
    buf->Read(&fAddictionChance, 4);
    buf->Read(&f4, 4);
    costOverride = (int32_t)f1;
    flags = f2;
    pAddictionItem = f3;
    pConsumptionSound = f4;
}
}   // namespace f4m_14006a1d0

// @f4 0x14006a330
// GetComponentsALCH   alchemyitem.cpp:47
namespace f4m_14006a330 {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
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

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSCraftingUseSound : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class MagicItem :
    public TESBoundObject,
    public TESFullName,
    public BGSKeywordForm
{
public:
    uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;
};

// The first part of the class: up to the component this function returns.
class AlchemyItem :
    public MagicItem,
    public BGSModelMaterialSwap,
    public TESIcon,
    public BGSMessageIcon,
    public TESWeightForm,
    public BGSEquipType,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public BGSCraftingUseSound
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CCUS = 0x53554343   // the sound of using it for crafting
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of an ingestible, or null.
BaseFormComponent* GetComponentsALCH(TESForm* form, unsigned int componentID)
{
    AlchemyItem* const item = static_cast<AlchemyItem*>(form);
    if (componentID == COMPONENT_ID_CCUS)
        return static_cast<BGSCraftingUseSound*>(item);
    return 0;
}
}   // namespace f4m_14006a330

// @f4 0x14006a360
// <lambda_501d91a8968e39f340b271ca89481dfc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006a360 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_501d91a8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006a360

// @f4 0x14006a3e0
// <lambda_6c94efec9ba8212f84616c93381de6e0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006a3e0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6c94efec_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006a3e0

// @f4 0x14006a470
// <lambda_93f128c3b7f64e85729d5ffc6f8883c6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006a470 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_93f128c3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14006a470

// @f4 0x14006a490
// <lambda_93f128c3b7f64e85729d5ffc6f8883c6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14006a490 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_93f128c3(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14006a490

// @f4 0x14006a4c0
// <lambda_b0dcce42e4660beeb92b1fa59d182f3c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006a4c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b0dcce42_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14006a4c0

// @f4 0x14006a510
// <lambda_b0dcce42e4660beeb92b1fa59d182f3c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14006a510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b0dcce42(ManagedObject* const& object)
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
}   // namespace f4m_14006a510

// @f4 0x14006a690
// TESFile::GetChunkFormID<BGSSoundDescriptorForm>   tesfile.h:600
namespace f4m_14006a690 {
extern bool TESFile_GetChunkData(void* stream, void* destination, uint32_t bytes);

// src: reasoned name; reads a 32-bit value and widens it when the stream read succeeds.
bool ReadWidenedUnsignedValue(void* stream, uint64_t* output)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData(stream, &value, sizeof(value));
    if (result)
        *output = value;
    return result;
}
}   // namespace f4m_14006a690

// @f4 0x14006a700
// TESForm::InitItemTT<SpellItem,TESForm::DefaultFormIDResolver<SpellItem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_SpellItem_DEFINED")
namespace f4m_14006a700 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_SpellItem_DEFINED
#define F4_FORM_REFERENCE_SpellItem_DEFINED
class SpellItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<SpellItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<SpellItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006a700
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_SpellItem_DEFINED")

// @f4 0x14006a780
// ConcreteFormFactory<AlchemyItem,48>::ConcreteFormFactory<AlchemyItem,48>   tesform.h:206
namespace f4m_14006a780 {
class AlchemyItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<AlchemyItem, 48>; registers the named form factory.
template <>
ConcreteFormFactory<AlchemyItem, 48>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(48, this);
}
}   // namespace f4m_14006a780

// @f4 0x14006a7b0
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::ConcreteObjectFormFactory<AlchemyItem,48,17,2>   tesform.h:231
namespace f4m_14006a7b0 {
class AlchemyItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the alchemy-item object factory specialization.
template <>
ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<AlchemyItem, 48>(name)
{}
}   // namespace f4m_14006a7b0

// @f4 0x14006a7f0
// AlchemyItem::Data::Data   alchemyitem.h:200
namespace f4m_14006a7f0 {
void BGSLocalizedString_ctor(void*);
struct Obj {
    uint32_t f0;
    uint32_t f4;
    uint64_t f8;
    uint32_t f10;
    char pad14[4];
    uint64_t f18;
};
Obj* AlchemyItem_Data_ctor(Obj* self)
{
    uint32_t z = 0;
    self->f0 = 0xffffffff;
    self->f4 = z;
    BGSLocalizedString_ctor((char*)self + 0x20);
    self->f0 = 0xffffffff;
    self->f4 = z;
    self->f8 = z;
    self->f10 = z;
    self->f18 = z;
    return self;
}
}   // namespace f4m_14006a7f0

// @f4 0x14006a870
// ConcreteFormFactory<AlchemyItem,48>::~ConcreteFormFactory<AlchemyItem,48>   tesform.h:207
namespace f4m_14006a870 {
class AlchemyItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<AlchemyItem, 48>; unregisters the form factory.
template <>
ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(48);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14006a870

// @f4 0x14006a8a0
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::~ConcreteObjectFormFactory<AlchemyItem,48,17,2>
namespace f4m_14006a8a0 {
class AlchemyItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the alchemy-item object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_14006a8a0

// @f4 0x14006a910
// BGSLocalizedString::operator=
namespace f4m_14006a910 {
struct InternedStringStorage;
extern void BSFixedStringCS_op_assign(InternedStringStorage* target, const InternedStringStorage* source);

InternedStringStorage* BGSLocalizedString_op_assign(InternedStringStorage* target, const InternedStringStorage* source)
{
    BSFixedStringCS_op_assign(target, source);
    return target;
}
}   // namespace f4m_14006a910

// @f4 0x14006a930
// AlchemyItem::Data::operator=   alchemyitem.h:239
namespace f4m_14006a930 {
struct InternedStringStorage {
    const char* text;
};
struct FormRecord {
    uint32_t type;
    uint32_t flags;
    void* primaryObject;
    uint32_t count;
    void* secondaryObject;
    InternedStringStorage name;
};
extern void BSFixedStringCS_op_assign(InternedStringStorage* target, const InternedStringStorage* source);

FormRecord* AlchemyItem_Data_op_assign(FormRecord* target, const FormRecord* source)
{
    target->type = source->type;
    target->flags = source->flags;
    target->primaryObject = source->primaryObject;
    target->count = source->count;
    target->secondaryObject = source->secondaryObject;
    BSFixedStringCS_op_assign(&target->name, &source->name);
    return target;
}
}   // namespace f4m_14006a930

// @f4 0x14006a980
// TESForm::DefaultFormIDResolver<SpellItem>::operator()   tesform.h:1147
namespace f4m_14006a980 {
class SpellItem : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and SpellItem; looks up a form and checks the requested type.
SpellItem* LookupSpellItem(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14006a980

// @f4 0x14006aa40
// ConcreteFormFactory<AlchemyItem,48>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14006aa40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class AlchemyItem;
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

ConcreteFormFactory<AlchemyItem, 48>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<AlchemyItem, 48>* object, unsigned int flags)
{
    object->ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14006aa40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14006aab0
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14006aab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class AlchemyItem;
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

ConcreteFormFactory<AlchemyItem, 48>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<AlchemyItem, 48>* object, unsigned int flags)
{
    object->ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14006aab0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14006ab20
// AlchemyItem::`scalar deleting destructor'
namespace f4m_14006ab20 {
class AlchemyItem {
public:
    void* AlchemyItem_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void AlchemyItem_dtor(void* object);

void* AlchemyItem::AlchemyItem_scalar_deleting_destructor(unsigned int flags)
{
    AlchemyItem_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14006ab20

// @f4 0x14006ab80
// IFormFactory::`scalar deleting destructor'
namespace f4m_14006ab80 {
class IFormFactory {
public:
    void* IFormFactory_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_dtor(void* object);

void* IFormFactory::IFormFactory_scalar_deleting_destructor(unsigned int flags)
{
    IFormFactory_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14006ab80

// @f4 0x14006abe0
// ConcreteFormFactory<AlchemyItem,48>::Create   tesform.h:210
namespace f4m_14006abe0 {
class MemoryManager;
class AlchemyItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern AlchemyItem* AlchemyItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<AlchemyItem, static_cast<ENUM_FORM_ID>(48)> {
public:
    virtual AlchemyItem* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
AlchemyItem* ConcreteFormFactory<AlchemyItem, static_cast<ENUM_FORM_ID>(48)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1e0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return AlchemyItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14006abe0

// @f4 0x14006ac30
// TESBoundObject::CreateInstanceData   tesobject.h:218
namespace f4m_14006ac30 {
// Returns zero.
int TESBoundObject_CreateInstanceData()
{
    return 0;
}
}   // namespace f4m_14006ac30

// @f4 0x14006ac40
// TESObject::DecRef   tesobject.h:118
namespace f4m_14006ac40 {
// Reports failure: the call always yields zero.
int TESObject_DecRef()
{
    return 0;
}
}   // namespace f4m_14006ac40

// @f4 0x14006ac50
// TESBoundObject::GetBaseInstanceData   tesobject.h:219
namespace f4m_14006ac50 {
// Returns zero.
int TESBoundObject_GetBaseInstanceData()
{
    return 0;
}
}   // namespace f4m_14006ac50

// @f4 0x14006ac60
// AlchemyItem::GetCastingType   alchemyitem.h:112
namespace f4m_14006ac60 {
class AlchemyItem;

unsigned int AlchemyItem_GetCastingType(const AlchemyItem*)
{
    return 0x1u;
}
}   // namespace f4m_14006ac60

// @f4 0x14006ac70
// MagicItem::GetChargeTime   magicitem.h:334
namespace f4m_14006ac70 {
// Returns a zero-valued option or vector component.
float MagicItem_GetChargeTime()
{
    return 0.0f;
}
}   // namespace f4m_14006ac70

// @f4 0x14006ac80
// AlchemyItem::GetChunkID   alchemyitem.h:161
namespace f4m_14006ac80 {
class AlchemyItem;

unsigned int AlchemyItem_GetChunkID(const AlchemyItem*)
{
    return 0x54494e45u;
}
}   // namespace f4m_14006ac80

// @f4 0x14006ac90
// TESForm::GetDangerous   tesform.h:514
namespace f4m_14006ac90 {
// Tells whether the form is dangerous: form flag bit 17.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetDangerous (src: CommonLibF4 TESForms.h, slot 20).
class TESForm
{
public:
    bool TESForm_GetDangerous() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::TESForm_GetDangerous() const
{
    return ((formFlags >> 17) & 1) ? true : false;
}
}   // namespace f4m_14006ac90

// @f4 0x14006aca0
// AlchemyItem::GetData   alchemyitem.h:165
namespace f4m_14006aca0 {
// An object with an embedded member at offset 0x1A8.
struct Object14006aca0 {
    uint8_t unk000[0x1A8];
    uint8_t unk1A8[8];

    void* AlchemyItem_GetData();
};

// Returns the address of the embedded member at 0x1A8.
void* Object14006aca0::AlchemyItem_GetData()
{
    return unk1A8;
}
}   // namespace f4m_14006aca0

// @f4 0x14006acb0
// AlchemyItem::GetData   alchemyitem.h:166
namespace f4m_14006acb0 {
struct Obj { char m_pad[1]; };
Obj* AlchemyItem_GetData_2(Obj* self) { return (Obj*)((char*)self + 0x1a8); }
}   // namespace f4m_14006acb0

// @f4 0x14006acc0
// AlchemyItem::GetDataSize   alchemyitem.h:170
namespace f4m_14006acc0 {
class AlchemyItem;

unsigned int AlchemyItem_GetDataSize(const AlchemyItem*)
{
    return 0x28u;
}
}   // namespace f4m_14006acc0

// @f4 0x14006acd0
// BGSDefaultObjectManager::GetDefaultObject   bgsdefaultobjectmanager.h:547
namespace f4m_14006acd0 {
extern void* BSTSingletonImplicit_QInstance();
// src: reasoned — retrieves a signed-index entry from the registry's pointer table.
void* GetIndexedRegistryEntry(int32_t index)
{
    void* registry = BSTSingletonImplicit_QInstance();
    return reinterpret_cast<void**>(static_cast<uint8_t*>(registry) + 0x20)[index];
}
}   // namespace f4m_14006acd0

// @f4 0x14006acf0
// AlchemyItem::GetDelivery   alchemyitem.h:115
namespace f4m_14006acf0 {
// Returns zero.
int AlchemyItem_GetDelivery()
{
    return 0;
}
}   // namespace f4m_14006acf0

// @f4 0x14006ad00
// TESForm::GetDescriptionOwnerFile   tesform.h:455
namespace f4m_14006ad00 {
// src: RTTI (vtable of AlchemyItem); this slot forwards to the base-class implementation with index -1.
class TESFile;

class TESForm {
public:
    TESFile* GetFile(int fileIndex);
};

class AlchemyItem : public TESForm {
public:
    TESFile* GetFile(int fileIndex);
};

TESFile* AlchemyItem::GetFile(int) {
    return TESForm::GetFile(-1);
}
}   // namespace f4m_14006ad00

// @f4 0x14006ad10
// BGSEquipType::GetEquipSlot   bgsequiptype.h:71
namespace f4m_14006ad10 {
struct Object_14006ad10
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t BGSEquipType_GetEquipSlot(const Object_14006ad10* object)
{
    return object->value;
}
}   // namespace f4m_14006ad10

// @f4 0x14006ad20
// TESForm::GetFormEditorID   tesform.h:714
namespace f4m_14006ad20 {
// src: reasoned name

extern unsigned char DAT_142c4bb83[];

void* TESForm_GetFormEditorID()
{
    return DAT_142c4bb83;
}
}   // namespace f4m_14006ad20

// @f4 0x14006ad30
// TESForm::GetFormEditorIDLength   tesform.h:702
namespace f4m_14006ad30 {
extern bool DAT_1458cf1d0;

class FormWithName {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void UnusedSlot32();
    virtual void UnusedSlot33();
    virtual void UnusedSlot34();
    virtual void UnusedSlot35();
    virtual void UnusedSlot36();
    virtual void UnusedSlot37();
    virtual void UnusedSlot38();
    virtual void UnusedSlot39();
    virtual void UnusedSlot40();
    virtual void UnusedSlot41();
    virtual void UnusedSlot42();
    virtual void UnusedSlot43();
    virtual void UnusedSlot44();
    virtual void UnusedSlot45();
    virtual void UnusedSlot46();
    virtual void UnusedSlot47();
    virtual void UnusedSlot48();
    virtual void UnusedSlot49();
    virtual void UnusedSlot50();
    virtual void UnusedSlot51();
    virtual void UnusedSlot52();
    virtual void UnusedSlot53();
    virtual void UnusedSlot54();
    virtual void UnusedSlot55();
    virtual void UnusedSlot56();
    virtual void UnusedSlot57();
    virtual const char* GetName() const;
};

size_t TESForm_GetFormEditorIDLength(const FormWithName* form) {
    if (!DAT_1458cf1d0) {
        DAT_1458cf1d0 = true;
        const char* name = form->GetName();
        DAT_1458cf1d0 = false;
        if (name) {
            return strlen(name);
        }
    }
    return 0;
}
}   // namespace f4m_14006ad30

// @f4 0x14006ad80
// ConcreteFormFactory<AlchemyItem,48>::GetFormID   tesform.h:219
namespace f4m_14006ad80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetAlchemyItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x30);
}
}   // namespace f4m_14006ad80

// @f4 0x14006ad90
// ConcreteFormFactory<AlchemyItem,48>::GetFormName   tesform.h:215
namespace f4m_14006ad90 {
struct Object_14006ad90
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_GetFormName(const Object_14006ad90* object)
{
    return object->value;
}
}   // namespace f4m_14006ad90

// @f4 0x14006ada0
// TESForm::GetIgnoredBySandbox   tesform.h:546
namespace f4m_14006ada0 {
// Always false (a trivial override).
bool TESForm_GetIgnoredBySandbox()
{
    return false;
}
}   // namespace f4m_14006ada0

// @f4 0x14006adb0
// TESForm::GetKnown   tesform.h:491
namespace f4m_14006adb0 {
// Tells whether the form is known: form flag bit 6.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetKnown (src: CommonLibF4 TESForms.h, slot 1B).
class TESForm
{
public:
    bool TESForm_GetKnown() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::TESForm_GetKnown() const
{
    return ((formFlags >> 6) & 1) ? true : false;
}
}   // namespace f4m_14006adb0

// @f4 0x14006adc0
// TESTexture::GetMaxAllowedSize   testexture.h:57
namespace f4m_14006adc0 {
// Returns zero.
int TESTexture_GetMaxAllowedSize()
{
    return 0;
}
}   // namespace f4m_14006adc0

// @f4 0x14006add0
// MagicItem::GetMaxEffectCount   magicitem.h:340
namespace f4m_14006add0 {
// Returns zero.
int MagicItem_GetMaxEffectCount()
{
    return 0;
}
}   // namespace f4m_14006add0

// @f4 0x14006ade0
// TESForm::GetMustUpdate   tesform.h:533
namespace f4m_14006ade0 {
// Tells whether the form must update: form flag bit 8.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetMustUpdate (src: CommonLibF4 TESForms.h, slot 25).
class TESForm
{
public:
    bool TESForm_GetMustUpdate() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::TESForm_GetMustUpdate() const
{
    return ((formFlags >> 8) & 1) ? true : false;
}
}   // namespace f4m_14006ade0

// @f4 0x14006adf0
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::GetObjectCategory   tesform.h:235
namespace f4m_14006adf0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetAlchemyItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_14006adf0

// @f4 0x14006ae00
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::GetObjectName   tesform.h:233
namespace f4m_14006ae00 {
struct Object_14006ae00
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_GetObjectName(const Object_14006ae00* object)
{
    return object->value;
}
}   // namespace f4m_14006ae00

// @f4 0x14006ae10
// TESBoundObject::GetObjectTemplate   tesobject.h:270
namespace f4m_14006ae10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* TESBoundObject_GetObjectTemplate(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14006ae10

// @f4 0x14006ae20
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::GetObjectType   tesform.h:234
namespace f4m_14006ae20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetAlchemyItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x11);
}
}   // namespace f4m_14006ae20

// @f4 0x14006ae30
// TESForm::GetObjectTypeName   tesform.h:910
namespace f4m_14006ae30 {
// src: reasoned name

extern unsigned char DAT_142c4bb83[];

void* TESForm_GetObjectTypeName()
{
    return DAT_142c4bb83;
}
}   // namespace f4m_14006ae30

// @f4 0x14006ae40
// TESBoundObject::GetObjectVoiceType   tesobject.h:268
namespace f4m_14006ae40 {
// Returns zero.
int TESBoundObject_GetObjectVoiceType()
{
    return 0;
}
}   // namespace f4m_14006ae40

// @f4 0x14006ae50
// TESForm::GetObstacle   tesform.h:518
namespace f4m_14006ae50 {
// Tells whether the form is an obstacle: form flag bit 25.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetObstacle (src: CommonLibF4 TESForms.h, slot 22).
class TESForm
{
public:
    bool TESForm_GetObstacle() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::TESForm_GetObstacle() const
{
    return ((formFlags >> 25) & 1) ? true : false;
}
}   // namespace f4m_14006ae50

// @f4 0x14006ae60
// TESForm::GetOnLocalMap   tesform.h:530
namespace f4m_14006ae60 {
// Tells whether the form shows on the local map: form flag bit 9 clear.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetOnLocalMap (src: CommonLibF4 TESForms.h, slot 24).
class TESForm
{
public:
    bool TESForm_GetOnLocalMap() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::TESForm_GetOnLocalMap() const
{
    return ((formFlags >> 9) & 1) ? false : true;
}
}   // namespace f4m_14006ae60

// @f4 0x14006ae70
// TESForm::GetPlayable   tesform.h:496
namespace f4m_14006ae70 {
// Tells whether the form is playable: form flag bit 2 clear.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TBO_InstanceData;

// src: RTTI (TESForm); the target is its GetPlayable (src: CommonLibF4 TESForms.h, slot 1D).
class TESForm
{
public:
    bool TESForm_GetPlayable(const TBO_InstanceData* data) const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::TESForm_GetPlayable(const TBO_InstanceData* data) const
{
    return ((formFlags >> 2) & 1) ? false : true;
}
}   // namespace f4m_14006ae70

// @f4 0x14006ae80
// TESBoundObject::GetPreviewTransform   tesobject.h:271
namespace f4m_14006ae80 {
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
    uint8_t unk50;
};

void* TESBoundObject_GetPreviewTransform(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_14006ae80

// @f4 0x14006ae90
// TESForm::GetRandomAnim   tesform.h:494
namespace f4m_14006ae90 {
struct Self14006ae90 {
    void* f000; void* f008; short f010;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x12
bool TESForm_GetRandomAnim(Self14006ae90* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_14006ae90

// @f4 0x14006aea0
// TESObject::GetRefCount   tesobject.h:89
namespace f4m_14006aea0 {
// Returns zero.
int TESObject_GetRefCount()
{
    return 0;
}
}   // namespace f4m_14006aea0

// @f4 0x14006aeb0
// TESForm::GetSavedFormType   tesform.h:475
namespace f4m_14006aeb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t unk1A;
};

unsigned int TESForm_GetSavedFormType(UnkObject* self) {
    return self->unk1A;
}
}   // namespace f4m_14006aeb0

// @f4 0x14006aec0
// AlchemyItem::GetSpellType   alchemyitem.h:109
namespace f4m_14006aec0 {
class AlchemyItem;

unsigned int AlchemyItem_GetSpellType(const AlchemyItem*)
{
    return 0x7u;
}
}   // namespace f4m_14006aec0

// @f4 0x14006aed0
// TESObject::GetWaterType   tesobject.h:98
namespace f4m_14006aed0 {
// Returns zero.
int TESObject_GetWaterType()
{
    return 0;
}
}   // namespace f4m_14006aed0

// @f4 0x14006aee0
// TESBoundObject::HandleRemoveItemFromContainer   tesobject.h:308
namespace f4m_14006aee0 {
// Does nothing (an empty override or callback).
void TESBoundObject_HandleRemoveItemFromContainer()
{
}
}   // namespace f4m_14006aee0

// @f4 0x14006aef0
// TESObject::IncRef   tesobject.h:117
namespace f4m_14006aef0 {
// Returns zero.
int TESObject_IncRef()
{
    return 0;
}
}   // namespace f4m_14006aef0

// @f4 0x14006af00
// AlchemyItem::Data::Initialize   alchemyitem.h:205
namespace f4m_14006af00 {
struct HandleSlot14006af00 {
    int32_t index;
    uint32_t count;
    void* data;
    uint32_t flags;
    void* next;

    void Reset();
};

// src: reasoned name (returns the slot to its empty state)
void HandleSlot14006af00::Reset()
{
    index = -1;
    count = 0;
    data = 0;
    flags = 0;
    next = 0;
}
}   // namespace f4m_14006af00

// @f4 0x14006af20
// MagicItem::Data::Initialize   magicitem.h:87
namespace f4m_14006af20 {
struct Object
{
	unsigned int u0;
	unsigned int u4;
};


void MagicItem_Data_Initialize(Object* apThis)
{
	apThis->u0 = 0xffffffff;
	apThis->u4 = 0;
}
}   // namespace f4m_14006af20

// @f4 0x14006af30
// MagicItem::IsAutoCalc   magicitem.h:195
namespace f4m_14006af30 {
// src: PC_PDB_2019 0x14006af30 (declaration types; members are read and written at byte offsets)

struct Data14006af30
{
    int32_t costOverride;
    uint32_t flags;
    bool IsFlagSet(uint32_t bit) const { return bit < 32 && (flags & (1u << bit)) != 0; }
};

bool MagicItem_IsAutoCalc(uint8_t* self)
{
    uint64_t t0;
    Data14006af30* data;
    t0 = *(uint64_t*)(self);
    data = ((Data14006af30* (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x400))(self);
    return !data->IsFlagSet(0);
}
}   // namespace f4m_14006af30

// @f4 0x14006af50
// TESObject::IsBoundAnimObject   tesobject.h:97
namespace f4m_14006af50 {
// Always false (a trivial override).
bool TESObject_IsBoundAnimObject()
{
    return false;
}
}   // namespace f4m_14006af50

// @f4 0x14006af60
// TESBoundObject::IsBoundObject   tesobject.h:213
namespace f4m_14006af60 {
// Always true (a trivial override).
bool TESBoundObject_IsBoundObject()
{
    return true;
}
}   // namespace f4m_14006af60

// @f4 0x14006af70
// MagicItem::Data::IsFlagSet   magicitem.h:127
namespace f4m_14006af70 {
struct S {
    char unk00[4];
    uint32_t flags;
};

bool MagicItem_Data_IsFlagSet(S* self, uint32_t bit)
{
    if (bit >= 32)
        goto fail;
    if ((self->flags & (1u << bit)) == 0)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_14006af70

// @f4 0x14006af90
// MagicItem::IsFlagSet   magicitem.h:172
namespace f4m_14006af90 {
// src: reasoned bounds-checked lookup of one of 32 virtual property flags.
bool HasIndexedVirtualFlag(void *object, uint32_t index) {
  typedef const uint8_t *(*Query)(void *);
  const uint8_t *property = reinterpret_cast<Query>(
      (*static_cast<void ***>(object))[128])(object);
  if (index < 32 &&
      (*reinterpret_cast<const uint32_t *>(property + 4) & (1u << index)))
    return true;
  return false;
}
}   // namespace f4m_14006af90

// @f4 0x14006afc0
// AlchemyItem::IsFood   alchemyitem.h:98
namespace f4m_14006afc0 {
struct S { void* vtbl; };

bool AlchemyItem_IsFood(S* self)
{
    void** vt = *(void***)self;
    void* r = ((void*(*)(void*))vt[0x400/8])(self);
    if (!(*(uint8_t*)((char*)r + 4) & 2)) goto fail;
    void** vt2 = *(void***)self;
    if (((bool(*)(void*))vt2[0x3a8/8])(self)) goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_14006afc0

// @f4 0x14006b000
// TESForm::IsFormTypeChild   tesform.h:722
namespace f4m_14006b000 {
// Always false (a trivial override).
bool TESForm_IsFormTypeChild()
{
    return false;
}
}   // namespace f4m_14006b000

// @f4 0x14006b010
// TESForm::IsHeadingMarker   tesform.h:499
namespace f4m_14006b010 {
// Always false (a trivial override).
bool TESForm_IsHeadingMarker()
{
    return false;
}
}   // namespace f4m_14006b010

// @f4 0x14006b020
// TESForm::IsHeadtrackMarker   tesform.h:500
namespace f4m_14006b020 {
// Always false (a trivial override).
bool TESForm_IsHeadtrackMarker()
{
    return false;
}
}   // namespace f4m_14006b020

// @f4 0x14006b030
// MagicItem::IsMagicItem   magicitem.h:250
namespace f4m_14006b030 {
// Always true (a trivial override).
bool MagicItem_IsMagicItem()
{
    return true;
}
}   // namespace f4m_14006b030

// @f4 0x14006b040
// AlchemyItem::IsMedicine   alchemyitem.h:104
namespace f4m_14006b040 {
// addr: 0x14006b040
// src: reasoned name

struct Result14006b040 { uint32_t field0; volatile uint32_t flags; };

struct Vtable14006b040 {
    char pad[0x400];
    Result14006b040* (*getResult)(void*);
};

struct Self14006b040 {
    Vtable14006b040* vtable;
};

uint32_t AlchemyItem_IsMedicine(Self14006b040* self)
{
    Result14006b040* result = self->vtable->getResult(self);
    return (result->flags >> 16) & 1u;
}
}   // namespace f4m_14006b040

// @f4 0x14006b060
// TESObject::IsObject   tesobject.h:96
namespace f4m_14006b060 {
// Always true (a trivial override).
bool TESObject_IsObject()
{
    return true;
}
}   // namespace f4m_14006b060

// @f4 0x14006b070
// AlchemyItem::IsPoison   alchemyitem.h:118
namespace f4m_14006b070 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t AlchemyItem_IsPoison(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 0x11) & 1;
}
}   // namespace f4m_14006b070

// @f4 0x14006b090
// TESForm::IsReference   tesform.h:661
namespace f4m_14006b090 {
// Returns zero.
int TESForm_IsReference()
{
    return 0;
}
}   // namespace f4m_14006b090

// @f4 0x14006b0a0
// TESForm::IsReference   tesform.h:662
namespace f4m_14006b0a0 {
// Returns zero.
int TESForm_IsReference_2()
{
    return 0;
}
}   // namespace f4m_14006b0a0

// @f4 0x14006b0b0
// TESForm::IsWater   tesform.h:660
namespace f4m_14006b0b0 {
// Always false (a trivial override).
bool TESForm_IsWater()
{
    return false;
}
}   // namespace f4m_14006b0b0

// @f4 0x14006b0c0
// AlchemyItem::Data::LoadAddictionName   alchemyitem.h:262
namespace f4m_14006b0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void BGSLocalizedString_LoadChunk(void*);

void AlchemyItem_Data_LoadAddictionName(Object* apArg1)
{
    BGSLocalizedString_LoadChunk(&apArg1->m20);
}
}   // namespace f4m_14006b0c0

// @f4 0x14006b0d0
// TESForm::LoadEdit   tesform.h:298
namespace f4m_14006b0d0 {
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


void TESForm_LoadEdit(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_14006b0d0

// @f4 0x14006b0e0
// TESForm::LoadPartial   tesform.h:290
namespace f4m_14006b0e0 {
// Always true (a trivial override).
bool TESForm_LoadPartial()
{
    return true;
}
}   // namespace f4m_14006b0e0

// @f4 0x14006b0f0
// TESForm::LoopingActivate   tesform.h:890
namespace f4m_14006b0f0 {
// TESForm_LoopingActivate: 29 bytes, AlchemyItem, virtual function slot 63.
// Forwards its arguments to virtual slot 64 with the last two arguments set to 0 and 1.
// AlchemyItem is not in include/ yet, so it is declared here by name only (Q5).

struct AlchemyItem;

typedef void* (*AlchemyItemSlot64)(AlchemyItem* self, void* a, void* b, uint32_t c, uint32_t d);

void* TESForm_LoopingActivate(AlchemyItem* self, void* a, void* b)
{
    void** vtable = *reinterpret_cast<void***>(self);
    return reinterpret_cast<AlchemyItemSlot64>(vtable[64])(self, a, b, 0, 1);
}
}   // namespace f4m_14006b0f0

// @f4 0x14006b120
// TESBoundObject::OnCheckModels   tesobject.h:314
namespace f4m_14006b120 {
// Does nothing (an empty override or callback).
void TESBoundObject_OnCheckModels()
{
}
}   // namespace f4m_14006b120

// @f4 0x14006b130
// TESBoundObject::OnCopyReference   tesobject.h:317
namespace f4m_14006b130 {
// Does nothing (an empty override or callback).
void TESBoundObject_OnCopyReference()
{
}
}   // namespace f4m_14006b130

// @f4 0x14006b140
// TESBoundObject::OnFinishScale   tesobject.h:320
namespace f4m_14006b140 {
// Does nothing (an empty override or callback).
void TESBoundObject_OnFinishScale()
{
}
}   // namespace f4m_14006b140

// @f4 0x14006b150
// TESBoundObject::OnRemove3D   tesobject.h:311
namespace f4m_14006b150 {
// Does nothing (an empty override or callback).
void TESBoundObject_OnRemove3D()
{
}
}   // namespace f4m_14006b150

// @f4 0x14006b160
// ActorValue::QALCHEMY   actorvalue.h:196
namespace f4m_14006b160 {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_QInstance_2();

void* ActorValue_QALCHEMY()
{
    SharedEffectResources* resources = BSTSingletonImplicit_QInstance_2();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x28);
}
}   // namespace f4m_14006b160

// @f4 0x14006b1a0
// TESForm::QAvailableInGame   tesform.h:911
namespace f4m_14006b1a0 {
// Always true (a trivial override).
bool TESForm_QAvailableInGame()
{
    return true;
}
}   // namespace f4m_14006b1a0

// @f4 0x14006b1b0
// AlchemyItem::QConsumptionSound   alchemyitem.h:135
namespace f4m_14006b1b0 {
struct SharedEffectResources;

void* AlchemyItem_QConsumptionSound(const SharedEffectResources* resources)
{
    return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(resources) + 0x1c0);
}
}   // namespace f4m_14006b1b0

// @f4 0x14006b1c0
// AlchemyItem::Data::QConsumptionSound   alchemyitem.h:253
namespace f4m_14006b1c0 {
struct Object_14006b1c0
{
    uint8_t unk00[0x18];
    uint64_t value; // 0x18
};

// Returns the 64-bit field at offset 0x18.
uint64_t AlchemyItem_Data_QConsumptionSound(const Object_14006b1c0* object)
{
    return object->value;
}
}   // namespace f4m_14006b1c0

// @f4 0x14006b1d0
// BGSDefaultObjectManager::QDefaultObject   bgsdefaultobjectmanager.h:546
namespace f4m_14006b1d0 {
struct SharedEffectResources;

// src: reasoned name; selects a resource from the indexed pointer table.
void* GetEffectResourceByIndex(const SharedEffectResources* resources, int32_t index)
{
    void* const* entries = reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(resources) + 0x20);
    return entries[index];
}
}   // namespace f4m_14006b1d0

// @f4 0x14006b1e0
// TESForm::QHasCurrents   tesform.h:515
namespace f4m_14006b1e0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;      // 0x08
    unsigned int formFlags; // 0x10
    unsigned int formID;    // 0x14
};

class AlchemyItem : public TESForm {
public:
    bool IsFlagged() const;
};

// src: RTTI â€” AlchemyItem, virtual function slot 33: tests formFlags bit 19.
bool AlchemyItem::IsFlagged() const
{
    if (formFlags & 0x80000)
        return true;
    return false;
}
}   // namespace f4m_14006b1e0

// @f4 0x14006b1f0
// BSTSingletonImplicit<ActorValue>::QInstance   bstsingleton.h:412
namespace f4m_14006b1f0 {
struct LS { volatile long v; };
extern LS DAT_1458cffe4;
extern "C" {
    extern int DAT_1458d0468;
    extern char DAT_1458cfff0;
    extern char QInstance_10_destroy_instance;
    void ActorValue_ctor(void*);
    void atexit_f(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_QInstance_2();
};

void* Factory::BSTSingletonImplicit_QInstance_2()
{
    long state = DAT_1458cffe4.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_1458cffe4.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_1458cffe4.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_1458d0468;
    void* obj = &DAT_1458cfff0;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_1458d0468 = flags;
        ActorValue_ctor(obj);
        atexit_f(&QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_1458cffe4.v = 2;
    }
    return obj;
}
}   // namespace f4m_14006b1f0

// @f4 0x14006b2a0
// BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance   bstsingleton.h:412
namespace f4m_14006b2a0 {
// The default-object manager singleton; only its address and constructor matter here.
// src: PDB 1.10.155 BGSDefaultObjectManager
struct BGSDefaultObjectManager {
    unsigned char storage[0x10];
};

extern "C" {
    // src: PDB 1.10.155 BGSDefaultObjectManager::BGSDefaultObjectManager
    void __fastcall BGSDefaultObjectManager_ctor(BGSDefaultObjectManager* instance);
    // Register a cleanup callback to run at process exit.
    int __cdecl atexit_f(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl QInstance_10_destroy_instance_2();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long DAT_1458cf1d4;                // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int DAT_1458cffe0;                          // local static guard
extern "C" BGSDefaultObjectManager DAT_1458cf1e0;      // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance
extern "C" BGSDefaultObjectManager* BSTSingletonImplicit_QInstance()
{
    long state = DAT_1458cf1d4;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_1458cf1d4, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = DAT_1458cf1d4;
            } while (state == 1);
        }
    }

    int guard = DAT_1458cffe0;
    if ((guard & 1) == 0)
    {
        DAT_1458cffe0 = guard | 1;
        BGSDefaultObjectManager_ctor(&DAT_1458cf1e0);
        atexit_f(QInstance_10_destroy_instance_2);
    }

    BGSDefaultObjectManager* instance = &DAT_1458cf1e0;
    if (state == 0)
    {
        _mm_mfence();
        DAT_1458cf1d4 = 2;
    }
    return instance;
}
}   // namespace f4m_14006b2a0

// @f4 0x14006b350
// TESForm::QIsLODLandObject   tesform.h:520
namespace f4m_14006b350 {
// Always false (a trivial override).
bool TESForm_QIsLODLandObject()
{
    return false;
}
}   // namespace f4m_14006b350

// @f4 0x14006b360
// TESBoundObject::QSupportsCountPerInstance   tesobject.h:258
namespace f4m_14006b360 {
// Always false (a trivial override).
bool TESBoundObject_QSupportsCountPerInstance()
{
    return false;
}
}   // namespace f4m_14006b360

// @f4 0x14006b370
// TESForm::SaveObjectBound   tesform.h:648
namespace f4m_14006b370 {
// Does nothing (an empty override or callback).
void TESForm_SaveObjectBound()
{
}
}   // namespace f4m_14006b370

// @f4 0x14006b380
// TESForm::SavePreviewTransform   tesform.h:650
namespace f4m_14006b380 {
// Does nothing (an empty override or callback).
void TESForm_SavePreviewTransform()
{
}
}   // namespace f4m_14006b380

// @f4 0x14006b390
// AlchemyItem::SetAddictionItem   alchemyitem.h:122
namespace f4m_14006b390 {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

void AlchemyItem_SetAddictionItem(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14006b390

// @f4 0x14006b3a0
// AlchemyItem::Data::SetAddictionItem   alchemyitem.h:256
namespace f4m_14006b3a0 {
struct Object
{
    uint64_t unk00;
    void*    unk08;
};

void AlchemyItem_Data_SetAddictionItem(Object* self, void* value)
{
    self->unk08 = value;
}
}   // namespace f4m_14006b3a0

// @f4 0x14006b3b0
// TESObject::SetAutoCalc   tesobject.h:101
namespace f4m_14006b3b0 {
class TESObject;

// src: RTTI and CommonLibF4, TESObject::SetAutoCalc, slot 0x4D.
extern "C" void TESObject_SetAutoCalc(TESObject*, bool)
{
}
}   // namespace f4m_14006b3b0

// @f4 0x14006b3c0
// BGSModelMaterialSwap::SetColorRemappingIndex   bgsmodelmaterialswap.h:64
namespace f4m_14006b3c0 {
// BGSModelMaterialSwap_SetColorRemappingIndex: float setter at offset 0x38.
// src: reasoned â€” movss setter shape.
struct Self14006b3c0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    float value;
};
void BGSModelMaterialSwap_SetColorRemappingIndex(Self14006b3c0* self, float v) { self->value = v; }
}   // namespace f4m_14006b3c0

// @f4 0x14006b3d0
// AlchemyItem::SetConsumptionSound   alchemyitem.h:138
namespace f4m_14006b3d0 {
struct Obj {
    char m_pad_0x0[0x1c0];
    void* m_value;
};

void AlchemyItem_SetConsumptionSound(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14006b3d0

// @f4 0x14006b3e0
// AlchemyItem::Data::SetConsumptionSound   alchemyitem.h:259
namespace f4m_14006b3e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void AlchemyItem_Data_SetConsumptionSound(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_14006b3e0

// @f4 0x14006b3f0
// MagicItem::Data::SetCostOverride   magicitem.h:148
namespace f4m_14006b3f0 {
// Writes a 32-bit value through the given pointer.
void MagicItem_Data_SetCostOverride(int* target, int value)
{
    *target = value;
}
}   // namespace f4m_14006b3f0

// @f4 0x14006b400
// BGSEquipType::SetEquipSlot   bgsequiptype.h:74
namespace f4m_14006b400 {
struct ObjectB
{
    uint64_t unk00;
    void*    unk08;
};

void BGSEquipType_SetEquipSlot(ObjectB* self, void* value)
{
    self->unk08 = value;
}
}   // namespace f4m_14006b400

// @f4 0x14006b410
// MagicItem::Data::SetFlags   magicitem.h:137
namespace f4m_14006b410 {
// Stores a 32-bit value in the field after the first one in the object.
void MagicItem_Data_SetFlags(int* object, int value)
{
    object[1] = value;
}
}   // namespace f4m_14006b410

// @f4 0x14006b420
// TESForm::SetFormEditorID   tesform.h:716
namespace f4m_14006b420 {
// Always true (a trivial override).
bool TESForm_SetFormEditorID()
{
    return true;
}
}   // namespace f4m_14006b420

// @f4 0x14006b430
// TESForm::SetFormType   tesform.h:474
namespace f4m_14006b430 {
// Stores a byte flag in the object's field at offset 0x1A.
void TESForm_SetFormType(uint8_t* object, uint8_t value)
{
    object[0x1A] = value;
}
}   // namespace f4m_14006b430

// @f4 0x14006b440
// BGSModelMaterialSwap::SetMaterialSwapForm   bgsmodelmaterialswap.h:61
namespace f4m_14006b440 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void BGSModelMaterialSwap_SetMaterialSwapForm(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_14006b440

// @f4 0x14006b450
// TESBoundObject::SetObjectVoiceType   tesobject.h:267
namespace f4m_14006b450 {
// Does nothing (an empty override or callback).
void TESBoundObject_SetObjectVoiceType()
{
}
}   // namespace f4m_14006b450

// @f4 0x14006b460
// BGSPickupPutdownSounds::SetPickupSound   bgspickupputdownsounds.h:59
namespace f4m_14006b460 {
struct ObjectC
{
    void* unk00;
    void* unk08;
};

void BGSPickupPutdownSounds_SetPickupSound(ObjectC* self, void* value)
{
    self->unk08 = value;
}
}   // namespace f4m_14006b460

// @f4 0x14006b470
// BGSPickupPutdownSounds::SetPutdownSound   bgspickupputdownsounds.h:60
namespace f4m_14006b470 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void BGSPickupPutdownSounds_SetPutdownSound(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_14006b470

// @f4 0x1429a2f80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a2f90 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a2f90

// @f4 0x1429a2f90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a2fa0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a2fa0

// @f4 0x1429a2fa0
// `anonymous namespace'::`dynamic initializer for 'ALCHregister''   alchemyitem.cpp:58
namespace f4m_1429a2fb0 {
extern char GetComponentsALCH_f;
extern char DAT_1458cf1d1;
void RegisterComponentAccessFunction_ctor(void *text, uint8_t value, void *data);

void init_ALCHregister() { RegisterComponentAccessFunction_ctor(&DAT_1458cf1d1, 0x30, &GetComponentsALCH_f); }
}   // namespace f4m_1429a2fb0

// @f4 0x1429a2fc0
// `anonymous namespace'::`dynamic initializer for 'sAlchemyFactory''   alchemyitem.cpp:57
namespace f4m_1429a2fd0 {
extern void* sAlchemyFactory_f;
extern void* DAT_142c4d838[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sAlchemyFactory();
int atexit_f(void (*apFunc)());

void init_sAlchemyFactory()
{
	IFormFactory_RegisterFormFactory(0x30, &sAlchemyFactory_f);
	sAlchemyFactory_f = DAT_142c4d838;
	atexit_f(destroy_sAlchemyFactory);
}
}   // namespace f4m_1429a2fd0

// @f4 0x142b52a50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b52a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b52a60

// @f4 0x142b52a60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b52a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b52a70

// @f4 0x142b52a70
// `BSTSingletonImplicit<ActorValue>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b52a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cfff0;
void ActorValue_dtor(void *object);

void QInstance_10_destroy_instance_3() { ActorValue_dtor(&DAT_1458cfff0); }
}   // namespace f4m_142b52a80

// @f4 0x142b52a80
// `BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b52a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cf1e0;
void BGSDefaultObjectManager_dtor(void *object);

void QInstance_10_destroy_instance_2() { BGSDefaultObjectManager_dtor(&DAT_1458cf1e0); }
}   // namespace f4m_142b52a90
