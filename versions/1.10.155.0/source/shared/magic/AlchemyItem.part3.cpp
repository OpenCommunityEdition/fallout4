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
