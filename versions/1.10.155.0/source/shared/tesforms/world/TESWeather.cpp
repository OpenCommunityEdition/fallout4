#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <algorithm>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x14048bd60
// WeatherUtils::AverageColors   tesweather.cpp:412
namespace f4m_14048bd70 {
uint32_t WeatherUtils_AverageColors(uint32_t first, uint32_t second)
{
    uint32_t result = 0;
    uint32_t shift = 24;
    uint32_t mask;

    for (mask = 0xff000000; mask != 0; mask >>= 8)
    {
        uint32_t firstChannel = (first & mask) >> shift;
        uint32_t secondChannel = (second & mask) >> shift;
        uint32_t averaged = (firstChannel + secondChannel) >> 1;

        result = (result << 8) | averaged;
        shift -= 8;
    }

    return result;
}
}   // namespace f4m_14048bd70

// @f4 0x14048be70
// TESWeather::WeatherSoundList::FlushList   tesweather.cpp:1142
namespace f4m_14048be80 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class TESWeather
{
public:
    struct WeatherSound;
    class WeatherSoundList : public BSSimpleList<WeatherSound*>
    {
    public:
        void FlushList();
    };
};

void BSSimpleList_RemoveAll(BSSimpleList<TESWeather::WeatherSound*>* list, void (*fn)(void*, void*), void* context);

// src: PC_PDB_2019 0x14048be80
void TESWeather::WeatherSoundList::FlushList()
{
    BSSimpleList<WeatherSound*>* it = this;
    while (it && it->m_item)
    {
        WeatherSound* sound = it->m_item;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(sound, false);
        it = it->m_pkNext;
    }
    while (m_pkNext)
    {
        BSSimpleList<WeatherSound*>* next = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        BSSimpleList<WeatherSound*>* node = m_pkNext;
        if (node)
        {
            BSSimpleList_RemoveAll(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(node, false);
        }
        m_pkNext = next;
    }
    m_item = 0;
}
}   // namespace f4m_14048be80

// @f4 0x14048bf60
// TESWeather::SpellData::LoadFrom   tesweather.cpp:1290
namespace f4m_14048bf70 {
struct RecordReader
{
    const uint8_t* buffer;
    size_t bufferSize;
    const uint8_t* cursor;
    uint16_t version;

    void ReadByte(uint8_t& value)
    {
        value = *cursor++;
    }

    void ReadProperties(uint8_t (&properties)[4])
    {
        ReadByte(properties[0]);
        ReadByte(properties[1]);
        ReadByte(properties[2]);
        ReadByte(properties[3]);
    }

    void ReadId(uint32_t& id)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&id);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct RecordData
{
    uint64_t id;
    uint8_t properties[4];
};

void TESWeather_SpellData_LoadFrom(RecordData* record, RecordReader* reader)
{
    uint32_t id = 0;
    if (reader->version >= 130)
    {
        reader->ReadId(id);
        reader->ReadProperties(record->properties);
    }
    else
    {
        reader->ReadId(id);
        reader->cursor += 4;
        reader->ReadProperties(record->properties);
    }
    record->id = id;
}
}   // namespace f4m_14048bf70

// @f4 0x14048c050
// TESWeather::CheckApplySpell   tesweather.cpp:1197
namespace f4m_14048c060 {
uint64_t TESWeather_CheckApplySpell(uint64_t arg1, uint64_t arg2, float arg3)
{
    uint64_t result;
    if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) >= static_cast<int32_t>(2))) {
        const float value181 = *reinterpret_cast<const float*>(arg1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + 0xdb + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + 0xdb) * 8));
        if (!(!(arg3 >= value181))) {
            const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))))) * 8) + 0xda8);
            result = value271;
        } else {
            result = static_cast<uint64_t>(0);
        }
    } else {
        result = static_cast<uint64_t>(0);
    }
    return result;
}
}   // namespace f4m_14048c060

// @f4 0x14048c080
// TESWeather::TESWeather   tesweather.cpp:109
namespace f4m_14048c090 {
extern void* const DAT_142c8a428[];
extern void* const DAT_142c8a3c8[];

struct WeatherTexture
{
    void* const* vtable;
    const char* path;
};

struct WeatherArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct WeatherArrayCount
{
    uint32_t count;
};

struct AmbientColorSet
{
    uint32_t directionalColors[6];
    uint32_t ambientColor;
    float ambientScale;
};

struct WeatherModel
{
    void* const* vtable;
    const char* path;
};

struct WeatherForm
{
    void* const* vtable;
    void* file;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    void* formData;
    WeatherTexture cloudTextures[32];
    uint8_t cloudSpeeds[2][32];
    uint32_t cloudColors[32][8];
    float cloudAlphas[32][8];
    uint32_t disabledCloudLayers;
    float fogSettings[23];
    uint32_t weatherColors[16][8];
    uint32_t imageSpaceColors[3][8];
    float cloudScales[32];
    WeatherArrayStorage firstArray;
    WeatherArrayStorage secondArray;
    void* imageSpace;
    void* precipitation;
    WeatherArrayStorage effects;
    WeatherArrayCount effectCount;
    uint32_t effectFlags;
    uint32_t dayPhaseCount;
    void* colorModifiers[16];
    AmbientColorSet ambientColors[8];
    WeatherModel model;

    WeatherForm* TESWeather_ctor();
};

void TESForm_ctor(WeatherForm* form);
void TESTexture_ctor(WeatherTexture* texture);
void BSTArrayHeapAllocator_ctor(WeatherArrayStorage* storage);
void BSTArrayBase_ctor(WeatherArrayCount* size);
void BGSDirectionalAmbientLightingColors_ctor(AmbientColorSet* colors);
void TESModel_ctor(WeatherModel* model);
void TESWeather_InitializeData(WeatherForm* weather);

WeatherForm* WeatherForm::TESWeather_ctor()
{
    TESForm_ctor(this);
    this->vtable = DAT_142c8a428;
    char* component = reinterpret_cast<char*>(cloudTextures);
    int remaining = 31;
    do
    {
        WeatherTexture* texture = reinterpret_cast<WeatherTexture*>(component);
        TESTexture_ctor(texture);
        texture->vtable = DAT_142c8a3c8;
        component += sizeof(WeatherTexture);
    } while (--remaining >= 0);
    this->firstArray.entries = 0;
    this->firstArray.capacity = 0;
    this->secondArray.entries = 0;
    this->secondArray.capacity = 0;
    this->imageSpace = 0;
    this->precipitation = 0;
    BSTArrayHeapAllocator_ctor(&this->effects);
    BSTArrayBase_ctor(&this->effectCount);
    component = reinterpret_cast<char*>(ambientColors);
    remaining = 7;
    do
    {
        BGSDirectionalAmbientLightingColors_ctor(reinterpret_cast<AmbientColorSet*>(component));
        component += sizeof(AmbientColorSet);
    } while (--remaining >= 0);
    TESModel_ctor(&this->model);
    this->formType = 0x39;
    TESWeather_InitializeData(this);
    return this;
}
}   // namespace f4m_14048c090

// @f4 0x14048c160
// TESWeather::~TESWeather   tesweather.cpp:126
namespace f4m_14048c170 {
// External helpers used to initialise and tear down this form's subobjects.
void TESWeather_ClearData(void* obj);
void TESModel_dtor(void* obj);
void BSSimpleList_dtor(void* obj);
void TESTexture_dtor(void* obj);
void TESForm_dtor(void* obj);
void BSTArrayBase_dtor(void* obj);
void BSTArrayHeapAllocator_dtor(void* obj);

// One element of the fixed sky-static table held by a weather form.
struct SkyStaticEntry {
    char storage[0x10];
};

// The small array bookkeeping block that follows the heap allocator.
struct WeatherArrayBase {
    uint32_t size;
};

class TESWeather {
public:
    virtual ~TESWeather();

    virtual void unimplementedVirtual();  // src: RTTI (TESWeather vtable)

    char beforeSkyStatics[0x20];                    // 0x008
    SkyStaticEntry skyStatics[32];                  // 0x028
    char beforeSubobjects[0xdc8 - 0x228];           // 0x228
    char subobjectdc8[0x10];                        // 0xdc8
    BSTArrayHeapAllocator allocator;                // 0xdd8
    WeatherArrayBase arrayBase;                     // 0xde8
    char beforeFieldF78[0xf78 - 0xdec];             // 0xdec
    char fieldF78[0x10];                            // 0xf78
};

TESWeather::~TESWeather() {
    TESWeather_ClearData(this);
    TESModel_dtor(&this->fieldF78);

    if (this->allocator.data != 0) {
        this->allocator.Deallocate();
        this->arrayBase.size = 0;
    }

    BSTArrayBase_dtor(&this->arrayBase);
    BSTArrayHeapAllocator_dtor(&this->allocator);
    BSSimpleList_dtor(&this->subobjectdc8);

    char* entry = &this->skyStatics[0].storage[0] + 0x200;
    for (int i = 31; i >= 0; --i) {
        entry -= 0x10;
        TESTexture_dtor(entry);
    }

    TESForm_dtor(this);
}
}   // namespace f4m_14048c170

// @f4 0x14048c210
// TESWeather::GetCloudColor   tesweather.cpp:1153
namespace f4m_14048c220 {
class FUN_14048c220_Class
{
public:
    uint32_t TESWeather_GetCloudColor(uint32_t index, int32_t kind) const;

    uint8_t unknown000[0x268];
    uint32_t values[0x2E2];
    uint32_t count;
};

uint32_t FUN_14048c220_Class::TESWeather_GetCloudColor(uint32_t index, int32_t kind) const
{
    uint32_t result;
    if (kind == 1)
        result = 0x9b9b9b;
    else if (kind == 3)
        result = 0x1c140f;
    else
        result = kind == 0 ? 0x5b4b46 : 0x6c5953;

    uint32_t total = count;
    if (total != 0)
    {
        if (index >= total)
            index = 0;
        result = values[(int64_t)kind + (uint64_t)index * 8];
    }
    return result;
}
}   // namespace f4m_14048c220

// @f4 0x14048c270
// TESWeather::SetCloudColor   tesweather.cpp:1173
namespace f4m_14048c280 {
// Reasoned: a table of 32-bit values with 8 columns at 0x268 (row count at 0xdf0); sets one in range.
struct FUN_14048c280_Table
{
    void TESWeather_SetCloudColor(uint32_t row, int32_t column, uint32_t value);

    uint8_t  unk000[0x268];
    uint32_t values[1][8]; // 0x268
    uint8_t  pad[0xdf0 - 0x268 - 0x20];
    uint32_t rows;         // 0xdf0
};

void FUN_14048c280_Table::TESWeather_SetCloudColor(uint32_t row, int32_t column, uint32_t value)
{
    if (row < rows)
        values[row][column] = value;
}
}   // namespace f4m_14048c280

// @f4 0x14048c2a0
// TESWeather::GetCloudAlpha   tesweather.cpp:1181
namespace f4m_14048c2b0 {
struct Object
{
    uint8_t unknown000[0x668];
    float values[1];
    uint8_t unknown66c[0x784];
    uint32_t count;
};

extern float DAT_142c48d60;

float TESWeather_GetCloudAlpha(Object* object, uint32_t index, int32_t offset)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        if (index >= count)
            index = 0;
        uint64_t position = (uint64_t)offset + (uint64_t)index * 8;
        return object->values[position];
    }
    return DAT_142c48d60;
}
}   // namespace f4m_14048c2b0

// @f4 0x14048d320
// TESWeather::InitItemImpl   tesweather.cpp:875
namespace f4m_14048d330 {
class TESFile;
class TESForm {
public:
  virtual ~TESForm();
  TESFile *GetFile(int);
  static void AddCompileIndex(unsigned &, TESFile *);
  const void *sourceFiles;
  unsigned flags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((flags >> 3) & 1) != 0; }
  void reportMissing() const {
    struct Methods {
      void *operations[0x39];
      unsigned (*editorIDLength)(const TESForm *);
    };
    (*reinterpret_cast<const Methods *const *>(this))->editorIDLength(this);
  }
};
class TESImageSpace : public TESForm {};
class BGSGodRays : public TESForm {};
class BGSReferenceEffect : public TESForm {};
class BGSLensFlare : public TESForm {};
class BGSSoundDescriptorForm : public TESForm {};
class MagicItem : public TESForm {};
class BGSShaderParticleGeometryData : public TESForm {};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void TESForm_SetInitialized(TESForm *, bool);
struct WeatherEffect {
  MagicItem *effect;
  void *conditions;
};
struct WeatherSound {
  BGSSoundDescriptorForm *sound;
  unsigned kind;
};
struct SoundList {
  WeatherSound *entry;
  SoundList *next;
};
struct WeatherFormArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESForm **entries() const { return static_cast<TESForm **>(data); }
  bool empty() const { return size == 0; }
  TESForm **begin() const { return empty() ? 0 : entries(); }
  TESForm **limit(unsigned n) const {
    if (n == 0)
      return 0;
    return entries() + n;
  }
  TESForm **erase(TESForm **pos, unsigned &count) {
    unsigned index = static_cast<unsigned>(pos - entries());
    if (count == 1 && data) {
      size = 0;
      count = 0;
      return 0;
    }
    if (count != 1) {
      MoveItems(data, index, index + 1, count - index - 1, sizeof(TESForm *));
      --size;
    }
    count = size;
    if (!count)
      return 0;
    return entries() + index;
  }
};
class TESWeather : public TESForm {
public:
  virtual void InitItemImpl();
  char weatherData[0xda8 - sizeof(TESForm)];
  WeatherEffect statusEffects[2];
  SoundList sounds;
  WeatherFormArray skyStatics;
  void *weatherSounds;
  TESImageSpace *imageSpace[8];
  BGSGodRays *godRays[8];
  char skyData[0xfa8 - 0xe78];
  BGSLensFlare *lensFlare;
  void *model;
  BGSShaderParticleGeometryData *precipitation;
  BGSReferenceEffect *referenceEffect;
};
struct FormVisitor {
  TESWeather *owner;
  FormVisitor(TESWeather *w) : owner(w) {}
};
extern void BSTArray_ForEach(WeatherFormArray *, const FormVisitor &);
template <class T> unsigned storedID(T *ptr) {
  return static_cast<unsigned>(reinterpret_cast<size_t>(ptr));
}
template <class T>
void link(T *&ptr, TESWeather *weather, unsigned &id, bool report,
          bool storeFirst) {
  id = storedID(ptr);
  if (id) {
    TESForm::AddCompileIndex(id, weather->GetFile(-1));
    T *value = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
    if (storeFirst)
      ptr = value;
    if (report && !value)
      weather->reportMissing();
    if (!storeFirst)
      ptr = value;
  }
}
// src: RTTI TESWeather and the public TESForm virtual interface
void TESWeather::InitItemImpl() {
  if (this->initialized())
    return;
  for (unsigned i = 0; i < 8; ++i) {
    unsigned id;
    link(this->imageSpace[i], this, id, true, false);
    link(this->godRays[i], this, id, true, true);
  }
  unsigned id = storedID(this->precipitation);
  if (id) {
    TESForm::AddCompileIndex(id, this->GetFile(-1));
    TESForm *base = TESForm_GetFormByNumericID(id);
    BGSShaderParticleGeometryData *data =
        base && base->formType == 0x3b
            ? static_cast<BGSShaderParticleGeometryData *>(TESForm_GetFormByNumericID(id))
            : 0;
    if (!data)
      this->reportMissing();
    this->precipitation = data;
  }
  link(this->referenceEffect, this, id, true, true);
  BSTArray_ForEach(&this->skyStatics, FormVisitor(this));
  WeatherFormArray &arr = this->skyStatics;
  unsigned count = arr.size;
  TESForm **p = arr.begin();
  while (p != arr.limit(count)) {
    if (!*p)
      p = arr.erase(p, count);
    else
      ++p;
  }
  link(this->lensFlare, this, id, true, true);
  for (SoundList *p = &this->sounds; p && p->entry; p = p->next)
    link(p->entry->sound, this, id, false, true);
  for (unsigned i = 0; i < 2; ++i)
    link(this->statusEffects[i].effect, this, id, false, true);
  TESForm_SetInitialized(this, true);
}
}   // namespace f4m_14048d330

// @f4 0x14048d6f0
// TESWeather::InitializeData   tesweather.cpp:992
namespace f4m_14048d700 {
struct TESImageSpace;
struct BGSGodRays;
struct BGSLensFlare;
struct BGSShaderParticleGeometryData;
struct BGSReferenceEffect;

struct WeatherFog {
    float dayNear, dayFar, nightNear, nightFar;
    float dayPower, nightPower, dayMax, nightMax;
    float dayHeightMid, dayHeightRange, nightHeightMid, nightHeightRange;
    float dayDensityScale, nightDensityScale;
    float dayFarHeightMid, dayFarHeightRange, nightFarHeightMid, nightFarHeightRange;
};

struct TESForm;
struct BaseFormComponent {
    virtual ~BaseFormComponent();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

struct TESForm : BaseFormComponent {
    virtual void InitializeData();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

enum WeatherColor { waterMultiplier = 14, sunGlare, moonGlare };

struct TESWeather : TESForm {
    unsigned spellContext;
    struct CloudTexture { void* type; const char* path; };
    CloudTexture cloudTexture[32];
    signed char cloudLayerSpeedY[32], cloudLayerSpeedX[32];
    unsigned cloudColorData[32][8];
    float cloudAlpha[32][8];
    unsigned cloudLayerDisabledBits;
    unsigned char weatherData[20];
    WeatherFog fog;
    unsigned colorData[19][8];
    float fogColorScales[4][8];
    unsigned char weatherSpellData[0x20], soundList[0x10], skyStatics[0x18];
    unsigned numCloudLayers;
    TESImageSpace* imageSpace[8];
    BGSGodRays* godRays[8];
    unsigned char directionalAmbientLightingColors[8][0x20];
    unsigned char auroraModel[0x30];
    BGSLensFlare* sunGlareLensFlare;
    float volatilityMult, visibilityMult;
    BGSShaderParticleGeometryData* precipitationData;
    BGSReferenceEffect* referenceEffect;

    void InitializeData() override;
};

// src: RTTI TESWeather and the modding community TESForm virtual layout
void TESWeather::InitializeData() {
    numCloudLayers = 3;
    memset(colorData, 0, sizeof(colorData));
    memset(weatherData, 0, sizeof(weatherData));
    std::fill_n(reinterpret_cast<unsigned char*>(&fog), sizeof(fog), static_cast<unsigned char>(0));
    fog.dayPower = 1.0f;
    fog.nightPower = 1.0f;
    fog.dayMax = 1.0f;
    fog.nightMax = 1.0f;
    fog.dayHeightRange = 10000.0f;
    fog.nightHeightRange = 10000.0f;
    fog.dayDensityScale = 1.0f;
    fog.nightDensityScale = 1.0f;
    memset(cloudLayerSpeedY, 127, sizeof(cloudLayerSpeedY));
    memset(cloudLayerSpeedX, 127, sizeof(cloudLayerSpeedX));
    memset(cloudColorData, 0, sizeof(cloudColorData));
    for (unsigned layer = 0; layer < 32; ++layer)
        for (unsigned time = 0; time < 8; ++time)
            cloudAlpha[layer][time] = 1.0f;
    memset(imageSpace, 0, sizeof(imageSpace));
    memset(godRays, 0, sizeof(godRays));
    precipitationData = 0;
    referenceEffect = 0;
    cloudLayerDisabledBits = 0;
    for (unsigned time = 0; time < 8; ++time) {
        colorData[waterMultiplier][time] = 0x00ffffff;
        colorData[moonGlare][time] = 0x00ffffff;
        colorData[sunGlare][time] = 0x00ffffff;
    }
    for (unsigned channel = 0; channel < 4; ++channel)
        for (unsigned time = 0; time < 8; ++time)
            fogColorScales[channel][time] = 1.0f;
    sunGlareLensFlare = 0;
    volatilityMult = 1.0f;
    visibilityMult = 1.0f;
}
}   // namespace f4m_14048d700

// @f4 0x14048d950
// TESWeather::ClearData   tesweather.cpp:1042
namespace f4m_14048d960 {
// A form component: only the slot this function calls is named.
class Component_14048d960 {
public:
    virtual ~Component_14048d960();
    virtual void Slot1();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

// A texture component, 16 bytes.
class Texture_14048d960 : public Component_14048d960 {
public:
    void* textureName;
};

// The sky statics array: heap block followed by the element count.
class StaticArray_14048d960 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 0x140152220
class TESForm {
public:
    virtual ~TESForm();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void ClearData();  // src: PC_PDB_2019 0x140152220

    uint8_t formData[0x18];
};

// src: RTTI
class TESWeather : public TESForm {
public:
    // The weather's sound list.
    class WeatherSoundList {
    public:
        void FlushList();

        void* entries[2];
    };

    virtual void ClearData();

    uint32_t eContext;
    Texture_14048d960 cloudTexture[32];
    uint8_t unk228[0xdc8 - 0x228];
    WeatherSoundList soundList;
    StaticArray_14048d960 skyStatics;
    uint8_t unkDF0[0xf78 - 0xdf0];
    Component_14048d960 aurora;
};

// src: PC_PDB_2019 0x14048d960
void TESWeather::ClearData()
{
    TESForm::ClearData();
    soundList.FlushList();
    skyStatics.Clear();
    aurora.ClearDataComponent();
    for (int i = 0; i < 32; i++) {
        cloudTexture[i].ClearDataComponent();
    }
}
}   // namespace f4m_14048d960

// @f4 0x14048d9e0
// TESWeather::MakeDefault   tesweather.cpp:1053
namespace f4m_14048d9f0 {
struct FormHeader {
    void* vtable;
    void* sourceFiles;
    unsigned flags;
    unsigned formID;
    unsigned short changeFlags;
    unsigned char type;
};

struct FixedString { const char* value; };
struct CloudTexture { void* vtable; FixedString name; };
struct WeatherSpell { void* spell; float threshold; };
struct WeatherSoundList { void* sound; void* next; };
struct StaticStorage { void** data; unsigned capacity; };
struct SkyStatics { StaticStorage storage; unsigned size; };
struct AmbientLighting { unsigned directionalColors[6]; unsigned specular; float fresnel; };
struct WeatherModel {
    void* vtable;
    FixedString model;
    void* textures;
    void* materials;
    unsigned* addons;
    unsigned char numTextures, numTexturesSRGB, numAddons, numMaterials, flags;
};

enum TimeOfDay { sunrise, day, sunset, night, earlySunrise, lateSunrise, earlySunset, lateSunset };
enum WeatherProperty {
    windSpeed, cloudSpeedY, cloudSpeedX, transition, sunGlare, sunDamage, beginPrecip, endPrecip,
    beginThunder, endThunder, thunderFrequency, weatherFlags, lightningR, lightningG, lightningB,
    beginEffect, endEffect, windDirection, windRange, windTurbulence
};
struct TESWeather {
    FormHeader form;
    unsigned spellContext;
    CloudTexture cloudTexture[32];
    unsigned char cloudLayerSpeedY[32];
    unsigned char cloudLayerSpeedX[32];
    unsigned cloudColor[32][8];
    float cloudAlpha[32][8];
    unsigned disabledClouds;
    unsigned char weatherData[20];
    float fog[18];
    unsigned color[19][8];
    float fogColorScales[4][8];
    WeatherSpell weatherSpells[2];
    WeatherSoundList sounds;
    SkyStatics skyStatics;
    unsigned numCloudLayers;
    void* imageSpace[8];
    void* godRays[8];
    AmbientLighting ambient[8];
    WeatherModel aurora;
    void* lensFlare;
    float volatility;
    float visibility;
};

extern __declspec(thread) unsigned etMemContextS;
extern FixedString& BSFixedString_op_shift_left(FixedString* name, const char* value);

void TESWeather_MakeDefault(TESWeather* weather)
{
    weather->numCloudLayers = 3;
    unsigned previousContext = etMemContextS;
    etMemContextS = 0x62;
    BSFixedString_op_shift_left(&weather->cloudTexture[0].name, "Sky\\WastelandCloudCloudyUpper01.dds");
    etMemContextS = 0x62;
    BSFixedString_op_shift_left(&weather->cloudTexture[1].name, "Sky\\WastelandCloudHorizon01.dds");
    etMemContextS = 0x62;
    BSFixedString_op_shift_left(&weather->cloudTexture[2].name, "Sky\\WastelandCloudCloudyLower01.dds");
    etMemContextS = previousContext;

    weather->cloudLayerSpeedY[0] = 51;
    weather->cloudLayerSpeedX[0] = 51;
    weather->cloudColor[0][sunrise] = 0x5B4B46;
    weather->cloudColor[0][day] = 0x9B9B9B;
    weather->cloudColor[0][sunset] = 0x6C5953;
    weather->cloudColor[0][night] = 0x1C140F;
    weather->cloudColor[0][earlySunrise] = 0x3B2F2A;
    weather->cloudColor[0][lateSunrise] = 0x7B7370;
    weather->cloudColor[0][earlySunset] = 0x837A77;
    weather->cloudColor[0][lateSunset] = 0x443631;
    weather->weatherData[windSpeed] = 51;
    weather->weatherData[transition] = 255;
    weather->weatherData[sunGlare] = 255;
    weather->weatherData[sunDamage] = 255;
    weather->weatherData[beginPrecip] = 0;
    weather->weatherData[endPrecip] = 255;
    weather->weatherData[beginThunder] = 0;
    weather->weatherData[endThunder] = 255;
    weather->weatherData[thunderFrequency] = 50;
    weather->weatherData[weatherFlags] = 0;
    weather->weatherData[windDirection] = 0;
    weather->weatherData[windRange] = 0;
    weather->weatherData[windTurbulence] = 51;

    weather->fog[0] = weather->fog[2] = 27852.8f;
    weather->fog[1] = weather->fog[3] = 163840.0f;
    weather->fog[8] = weather->fog[10] = 0.0f;
    weather->fog[9] = weather->fog[11] = 10000.0f;
    weather->fog[14] = weather->fog[16] = 0.0f;
    weather->fog[15] = weather->fog[17] = 10000.0f;
    weather->fog[4] = weather->fog[5] = 1.0f;
    weather->fog[6] = weather->fog[7] = 1.0f;
    weather->fog[12] = weather->fog[13] = 1.0f;

    weather->color[7][sunrise] = 0x846C66;
    weather->color[0][sunrise] = 0x846C66;
    weather->color[7][day] = 0x71533E;
    weather->color[0][day] = 0x71533E;
    weather->color[7][sunset] = 0x846D66;
    weather->color[0][sunset] = 0x846D66;
    weather->color[7][night] = 0x100A05;
    weather->color[0][night] = 0x100A05;
    weather->color[8][sunrise] = 0x5F6DB6;
    weather->color[1][sunrise] = 0x5F6DB6;
    weather->color[12][sunrise] = 0x5F6DB6;
    weather->color[17][sunrise] = 0x5F6DB6;
    weather->color[18][sunrise] = 0x5F6DB6;
    weather->color[8][day] = 0xD19A83;
    weather->color[1][day] = 0xD19A83;
    weather->color[12][day] = 0xD19A83;
    weather->color[17][day] = 0xD19A83;
    weather->color[18][day] = 0xD19A83;
    weather->color[8][sunset] = 0x5782A8;
    weather->color[1][sunset] = 0x5782A8;
    weather->color[12][sunset] = 0x5782A8;
    weather->color[17][sunset] = 0x5782A8;
    weather->color[18][sunset] = 0x5782A8;
    weather->color[8][night] = 0x261B0F;
    weather->color[1][night] = 0x261B0F;
    weather->color[12][night] = 0x261B0F;
    weather->color[17][night] = 0x261B0F;
    weather->color[18][night] = 0x261B0F;
    weather->color[3][sunrise] = 0x252212;
    weather->color[3][day] = 0x857065;
    weather->color[3][sunset] = 0x35221A;
    weather->color[3][night] = 0x281C15;
    weather->color[4][sunrise] = 0x79A5FF;
    weather->color[4][day] = 0xCAEDFF;
    weather->color[4][sunset] = 0x499AE2;
    weather->color[4][night] = 0x764D34;
    weather->color[5][sunrise] = 0x779FF2;
    weather->color[5][day] = 0xBED9DE;
    weather->color[5][sunset] = 0x9DBDFF;
    weather->color[5][night] = 0x000000;
    weather->color[14][sunrise] = 0xFFFFFF;
    weather->color[14][day] = 0xFFFFFF;
    weather->color[14][sunset] = 0xFFFFFF;
    weather->color[14][night] = 0xFFFFFF;
    weather->color[16][sunrise] = 0xFFFFFF;
    weather->color[16][day] = 0xFFFFFF;
    weather->color[16][sunset] = 0xFFFFFF;
    weather->color[16][night] = 0xFFFFFF;
    weather->color[15][sunrise] = 0xFFFFFF;
    weather->color[15][day] = 0xFFFFFF;
    weather->color[15][sunset] = 0xFFFFFF;
    weather->color[15][night] = 0xFFFFFF;
    weather->volatility = 1.0f;
    weather->visibility = 1.0f;
}
}   // namespace f4m_14048d9f0

// @f4 0x14048ddd0
// AverageDataColors   tesweather.cpp:395
namespace f4m_14048dde0 {
// src: the weather loader interpolates two time-of-day color slots in each row.
void BlendWeatherColorRows(uint32_t* row, uint32_t rows, uint32_t stride,
                           uint32_t destination, uint32_t first, uint32_t second) {
    for (uint32_t i = 0; i < rows; ++i, row += stride) {
        row[destination] = 0;
        uint32_t shift = 24;
        for (uint32_t mask = 0xff000000; mask; mask >>= 8, shift -= 8) {
            row[destination] <<= 8;
            row[destination] |= (((row[first] & mask) >> shift) + ((row[second] & mask) >> shift)) >> 1;
        }
    }
}
}   // namespace f4m_14048dde0

// @f4 0x14048deb0
// <lambda_b5eec0c400cfa4fb66a8d662f0dea88e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14048dec0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b5eec0c4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048dec0

// @f4 0x14048df30
// <lambda_ab3460250c7dfeefde11b4f3383c828e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14048df40 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ab346025_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048df40

// @f4 0x14048dfc0
// <lambda_1a8c0bd2e748cd4c7b8db4b4198e2f99>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14048dfd0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_1a8c0bd2_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14048dfd0

// @f4 0x14048dfe0
// <lambda_1a8c0bd2e748cd4c7b8db4b4198e2f99>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14048dff0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_1a8c0bd2(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14048dff0

// @f4 0x14048e010
// <lambda_217fefff82028f9adbbc72372f6d8e3b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14048e020 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_217fefff_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14048e020

// @f4 0x14048e060
// <lambda_217fefff82028f9adbbc72372f6d8e3b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14048e070 {
struct Record
{
    void* vtable;
    uint32_t references;
    volatile uint32_t state;
};

struct RecordQueue;

struct RecordManager
{
    RecordQueue& DeferredQueue()
    {
        return *reinterpret_cast<RecordQueue*>(reinterpret_cast<char*>(this) + 0x100);
    }
};

extern RecordManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(RecordQueue* queue, Record* record);

bool lambda_217fefff(Record* const& item)
{
    RecordManager* manager = DAT_1458cd0a0;
    Record* record = item;
    const uint32_t state = record->state & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->DeferredQueue(), record);
        (void)record->state;
    }
    return true;
}
}   // namespace f4m_14048e070

// @f4 0x14048e160
// AverageData<float>   tesweather.cpp:386
namespace f4m_14048e170 {
// src: the weather loader fills intermediate time-of-day slots in cloud alpha rows.
void BlendWeatherAlphaRows(float* row, uint32_t rows, uint32_t stride,
                           uint32_t destination, uint32_t first, uint32_t second) {
    for (uint32_t i = 0; i < rows; ++i, row += stride)
        row[destination] = (row[first] + row[second]) * 0.5f;
}
}   // namespace f4m_14048e170

// @f4 0x14048e260
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::ForEach<SkyStaticFunctors::InitSkyStaticFunctor>   bstarray.h:676
#pragma push_macro("TESForm_14048e270")
#pragma push_macro("TESObjectSTAT_14048e270")
namespace f4m_14048e270 {
// addr: 0x14048e270
// src: public symbol name, PC_PDB_2019 0x14048e270
// BSTArray<TESObjectSTAT*,BSTArrayHeapAllocator>::ForEach<SkyStaticFunctors::InitSkyStaticFunctor>:
// resolves each stored form id to its static and flags it as a sky object.

#define TESForm_14048e270 TESForm
#define TESObjectSTAT_14048e270 TESObjectSTAT

class TESFile;

namespace BSContainer {
enum ForEachResult_14048e270 {
    Stop = 0,
    Continue = 1,
};
}

class TESForm_14048e270
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void SetAltered();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& arFormID, TESFile* apFile);
    static TESForm_14048e270* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectSTAT_14048e270 : public TESForm_14048e270
{
public:
    void SetIsSkyObject(bool abSky);
};

namespace SkyStaticFunctors {
struct InitSkyStaticFunctor_14048e270
{
    TESForm_14048e270* pOwner;

    __forceinline BSContainer::ForEachResult_14048e270 operator()(TESObjectSTAT_14048e270*& arpStatic) const
    {
        TESForm_14048e270* pForm = pOwner;
        unsigned int uiFormID = (unsigned int)(unsigned __int64)arpStatic;
        if (uiFormID && pForm)
        {
            TESForm_14048e270::AddCompileIndex(uiFormID, pForm->GetFile(-1));
            arpStatic = dynamic_cast<TESObjectSTAT_14048e270*>(TESForm_14048e270::GetFormByNumericID(uiFormID));
            if (!arpStatic)
            {
                pOwner->SetAltered();
                return BSContainer::Continue;
            }
        }
        arpStatic->SetIsSkyObject(true);
        return BSContainer::Continue;
    }
};
}

struct StaticArray_14048e270
{
    TESObjectSTAT_14048e270** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;

    class iterator_14048e270
    {
    public:
        explicit iterator_14048e270(TESObjectSTAT_14048e270** apCurrent = 0) : pCurrent(apCurrent) {}
        TESObjectSTAT_14048e270*& operator*() const { return *pCurrent; }
        iterator_14048e270& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator_14048e270& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        TESObjectSTAT_14048e270** pCurrent;
    };

    iterator_14048e270 begin()
    {
        if (!uiSize)
            return iterator_14048e270();
        return iterator_14048e270(pData);
    }

    iterator_14048e270 end()
    {
        return iterator_14048e270(!uiSize ? 0 : pData + uiSize);
    }

    BSContainer::ForEachResult_14048e270 BSTArray_ForEach(SkyStaticFunctors::InitSkyStaticFunctor_14048e270& arFunctor);
};

BSContainer::ForEachResult_14048e270 StaticArray_14048e270::BSTArray_ForEach(
    SkyStaticFunctors::InitSkyStaticFunctor_14048e270& arFunctor)
{
    for (iterator_14048e270 iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (arFunctor(*iter) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_14048e270
#pragma pop_macro("TESForm_14048e270")
#pragma pop_macro("TESObjectSTAT_14048e270")

// @f4 0x14048e340
// TESFile::GetChunkDataStructArrayStream<TESWeather::SpellData>   tesfile.h:665
namespace f4m_14048e350 {
struct Object;

struct Object
{
    uint8_t pad0[0x2b0];
    unsigned short m2b0; // +0x2b0
    uint8_t pad2b2[0x6];
    int m2b8; // +0x2b8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned short m18; // +0x18
};

unsigned char TESFile_GetChunkData(Object*, void*, int);
void* TESWeather_SpellData_LoadFrom(void*, void*);
void* BSStreamer_ScrapAllocator_Allocate(void*, void*, int);
void* BSStreamer_ScrapAllocator_Free(void*);

int TESFile_GetChunkDataStructArrayStream(Object* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg1->m2b8;
    BSStreamer_ScrapAllocator_Allocate(&tmp, apArg2, apArg3);
    int value2 = apArg1->m2b0;
    int value3 = apArg1->m2b8;
    tmp.m10 = tmp.m0;
    tmp.m18 = value2;
    unsigned char result2 = TESFile_GetChunkData(apArg1, tmp.m0, value3);
    void* value8 = apArg2;
    if (result2 != 0 && apArg3 != 0)
    {
        void* cur = apArg2;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            TESWeather_SpellData_LoadFrom(cur, &tmp);
            cur = (uint8_t*)cur + 0x10;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value8 = cur;
    }
    BSStreamer_ScrapAllocator_Free(&tmp);
    return result2;
}
}   // namespace f4m_14048e350

// @f4 0x14048e5a0
// RemoveAllEqual<TESObjectSTAT *,ArrayEqualFunctor<TESObjectSTAT *,TESObjectSTAT const *>,BSTArrayHeapAllocator,TESObjectSTAT const *>   bstarrayalg.h:428
namespace f4m_14048e5b0 {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870

class BGSMaterialSwap;

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray_1402d7870 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator_1402d7870
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor_1402d7870
{
    uint8_t unk00;
};

uint32_t RemoveAllEqual_f(MaterialSwapArray_1402d7870& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor_1402d7870& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator_1402d7870 it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace f4m_14048e5b0

// @f4 0x14048e680
// ShuffleData<unsigned int>   tesweather.cpp:370
namespace f4m_14048e690 {
// Copies count packed 32-bit values into rows of width values, stepping stride values between row starts.
void ShuffleData_f(const uint32_t* source, uint32_t count, uint32_t* destination, uint32_t width, uint32_t stride)
{
    const uint32_t* end = source + count;
    while (source != end)
    {
        uint32_t* row = destination;
        for (uint32_t x = 0; x < width; ++x)
            row[x] = *source++;
        destination += stride;
    }
}
}   // namespace f4m_14048e690

// @f4 0x14048e6d0
// ShuffleData<float>   tesweather.cpp:370
namespace f4m_14048e6e0 {
// src: the weather loader expands compact cloud alpha rows to their in-memory stride.
void ExpandWeatherAlphaRows(const float* source, uint32_t count, float* row,
                            uint32_t width, uint32_t stride) {
    const float* end = source + count;
    while (source != end) {
        for (uint32_t i = 0; i < width; ++i)
            row[i] = *source++;
        row += stride;
    }
}
}   // namespace f4m_14048e6e0

// @f4 0x14048e7d0
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14048e7e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14048e7e0

// @f4 0x14048e830
// ConcreteFormFactory<TESWeather,57>::ConcreteFormFactory<TESWeather,57>   tesform.h:206
namespace f4m_14048e840 {
class TESForm;
class TESWeather;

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
ConcreteFormFactory<TESWeather, 57>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(57, this);
}
}   // namespace f4m_14048e840

// @f4 0x14048e8a0
// ImageSpaceLUTData::ImageSpaceLUTData   imagespacedata.h:181
namespace f4m_14048e8b0 {
struct Str_14048e8b0
{
    void* p;
    Str_14048e8b0() throw();
};

struct Obj_14048e8b0
{
    Str_14048e8b0 names[4];
    uint32_t ints[4];
    void* a[4];
    void* b[4];

    Obj_14048e8b0() throw();
};

Str_14048e8b0* BSFixedString_ctor(Str_14048e8b0* s) throw();

Str_14048e8b0::Str_14048e8b0() throw() { BSFixedString_ctor(this); }

Obj_14048e8b0* ImageSpaceLUTData_ctor(Obj_14048e8b0* self)
{
    Str_14048e8b0* n = self->names;
    int i = 3;
    do { BSFixedString_ctor(n); ++n; } while (--i >= 0);
    self->a[0] = 0;
    self->a[1] = 0;
    self->a[2] = 0;
    self->a[3] = 0;
    for (int i = 0; i < 4; ++i)
    {
        self->ints[i] = 0;
        self->b[i] = 0;
    }
    return self;
}
}   // namespace f4m_14048e8b0

// @f4 0x14048e940
// TESTexture1024::TESTexture1024
namespace f4m_14048e950 {
extern char DAT_142c8a3c8;

struct VtableObject {
    void* vtable;
};

void TESTexture_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESTexture1024_ctor(VtableObject* object)
{
    TESTexture_ctor(object);
    object->vtable = &DAT_142c8a3c8;
    return object;
}
}   // namespace f4m_14048e950

// @f4 0x14048e990
// BSSimpleList<TESWeather::WeatherSound *>::~BSSimpleList<TESWeather::WeatherSound *>   bssimplelist.inl:40
namespace f4m_14048e9a0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14048e9a0

// @f4 0x14048ea30
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::~BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14048ea40 {
struct TESObjectSTAT;  // TESObjectSTAT
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectSTATPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14048ea40

// @f4 0x14048ea90
// ConcreteFormFactory<TESWeather,57>::~ConcreteFormFactory<TESWeather,57>   tesform.h:207
namespace f4m_14048eaa0 {
class TESForm;
class TESWeather;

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
ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(57);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14048eaa0

// @f4 0x14048ebd0
// SkyStaticFunctors::InitSkyStaticFunctor::operator()   tesweather.cpp:87
namespace f4m_14048ebe0 {
// addr: 0x14048ebe0
// src: RTTI

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d5468[];

struct FormVtbl_14048ebe0 {
    uint8_t unk00[0x1c8];
    void (*slot1c8)(void* self);
};

struct FormObj_14048ebe0 {
    FormVtbl_14048ebe0* vtbl;
};

struct FormHolder_14048ebe0 {
    FormObj_14048ebe0* form;
};

union FormSlot_14048ebe0 {
    uint32_t formId;
    void* object;
};

void* TESForm_GetFile(void* form, int index);
void TESForm_AddCompileIndex(uint32_t* formId, void* file);
void* TESForm_GetFormByNumericID(uint32_t formId);
void TESObjectSTAT_SetIsSkyObject(void* object, uint8_t flag);

int SkyStaticFunctors_InitSkyStaticFunctor_op_call(FormHolder_14048ebe0* holder, FormSlot_14048ebe0* slot)
{
    uint32_t formId = slot->formId;
    FormObj_14048ebe0* form = holder->form;
    if (formId != 0 && form != 0) {
        void* file = TESForm_GetFile(form, -1);
        TESForm_AddCompileIndex(&formId, file);
        void* rec = TESForm_GetFormByNumericID(formId);
        slot->object = __RTDynamicCast(rec, 0, DAT_1436cb140, DAT_1436d5468, 0);
        if (slot->object == 0) {
            holder->form->vtbl->slot1c8(holder->form);
            return 1;
        }
    }
    TESObjectSTAT_SetIsSkyObject(slot->object, 1);
    return 1;
}
}   // namespace f4m_14048ebe0

// @f4 0x14048ec70
// BSSimpleList<TESWeather::WeatherSound *>::`scalar deleting destructor'
namespace f4m_14048ec80 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14048ec80 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls14048ec80* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls14048ec80* Cls14048ec80::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14048ec80

// @f4 0x14048ecd0
// ConcreteFormFactory<TESWeather,57>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14048ece0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWeather;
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

ConcreteFormFactory<TESWeather, 57>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESWeather, 57>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14048ece0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048ed40
// ConcreteObjectFormFactory<TESWeather,57,55,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14048ed50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWeather;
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

ConcreteFormFactory<TESWeather, 57>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESWeather, 57>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14048ed50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048edb0
// TESTexture1024::`scalar deleting destructor'
namespace f4m_14048edc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESTexture1024_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESTexture_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14048edc0

// @f4 0x14048ee10
// TESWeather::`scalar deleting destructor'
namespace f4m_14048ee20 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWeather_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWeather_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWeather_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14048ee20

// @f4 0x14048ee70
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14048ee80 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14048ee80

// @f4 0x14048eed0
// BSSimpleList<TESWeather::WeatherSound *>::AddTail   bssimplelist.inl:237
namespace f4m_14048eee0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode14048eee0 {
    explicit ListNode14048eee0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode14048eee0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode14048eee0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode14048eee0::BSSimpleList_AddTail(void* const& value, ListNode14048eee0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode14048eee0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode14048eee0), 0, false);
        node->next = memory ? new (memory) ListNode14048eee0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_14048eee0

// @f4 0x14048efa0
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14048efb0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_14048efb0

// @f4 0x14048efe0
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14048eff0 {
struct TESObjectSTAT;  // TESObjectSTAT

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectSTATPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14048eff0

// @f4 0x14048f020
// ConcreteFormFactory<TESWeather,57>::Create   tesform.h:210
namespace f4m_14048f030 {
class MemoryManager;
class TESWeather;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWeather* TESWeather_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWeather, static_cast<ENUM_FORM_ID>(57)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWeather* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWeather* ConcreteFormFactory<TESWeather, static_cast<ENUM_FORM_ID>(57)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xfc8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESWeather_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14048f030

// @f4 0x14048f080
// ConcreteFormFactory<TESWeather,57>::GetFormID   tesform.h:219
namespace f4m_14048f090 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWeatherFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x39);
}
}   // namespace f4m_14048f090

// @f4 0x14048f090
// ConcreteFormFactory<TESWeather,57>::GetFormName   tesform.h:215
namespace f4m_14048f0a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f0a0

// @f4 0x14048f0a0
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_14048f0b0 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_14048f0b0

// @f4 0x14048f0b0
// BSSimpleList<TESWeather::WeatherSound *>::GetItem   bssimplelist.inl:80
namespace f4m_14048f0c0 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_14048f0c0

// @f4 0x14048f0c0
// TESTexture1024::GetMaxAllowedSize   testexture1024.h:27
namespace f4m_14048f0d0 {
class TESTexture1024;

unsigned int TESTexture1024_GetMaxAllowedSize(const TESTexture1024*)
{
    return 0x400u;
}
}   // namespace f4m_14048f0d0

// @f4 0x14048f0d0
// BSSimpleList<TESWeather::WeatherSound *>::GetNext   bssimplelist.inl:86
namespace f4m_14048f0e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f0e0

// @f4 0x14048f0e0
// ConcreteObjectFormFactory<TESWeather,57,55,7>::GetObjectCategory   tesform.h:235
namespace f4m_14048f0f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESWeatherFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14048f0f0

// @f4 0x14048f0f0
// ConcreteObjectFormFactory<TESWeather,57,55,7>::GetObjectName   tesform.h:233
namespace f4m_14048f100 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f100

// @f4 0x14048f100
// ConcreteObjectFormFactory<TESWeather,57,55,7>::GetObjectType   tesform.h:234
namespace f4m_14048f110 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESWeatherFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x37);
}
}   // namespace f4m_14048f110

// @f4 0x14048f110
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14048f120 {
struct TESObjectSTAT;  // TESObjectSTAT

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESObjectSTATPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESObjectSTAT*));
}
}   // namespace f4m_14048f120

// @f4 0x14048f140
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14048f150 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14048f150

// @f4 0x14048f1a0
// BSSimpleList<TESWeather::WeatherSound *>::RemoveAll   bssimplelist.inl:19
namespace f4m_14048f1b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    typedef void (*NodeDisposer)(ListNode* node, void* context);

    void* value;
    ListNode* next;

    void BSSimpleList_RemoveAll(NodeDisposer dispose, void* context);
};

void ListNode::BSSimpleList_RemoveAll(NodeDisposer dispose, void* context)
{
    while (next)
    {
        ListNode* following = next->next;
        next->next = 0;
        if (dispose)
            dispose(next, context);
        else
        {
            ListNode* detached = next;
            if (detached)
            {
                detached->BSSimpleList_RemoveAll(0, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, detached, false);
            }
        }
        next = following;
    }
    value = 0;
}
}   // namespace f4m_14048f1b0

// @f4 0x14048f270
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14048f280 {
struct ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry** position;

    explicit EntryIterator(ArrayEntry** position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator BSTArray_RemoveAt(const EntryIterator& position);
};

EntryIterator EntryArray::BSTArray_RemoveAt(const EntryIterator& position)
{
    const uint32_t index = IndexOf(position);
    if (count == 1)
    {
        if (entries)
        {
            count = 0;
        }
    }
    else
    {
        BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
        --count;
    }
    if (count == 0)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}
}   // namespace f4m_14048f280

// @f4 0x1429ce950
// `dynamic initializer for 'TESWeather::kImageSpaceBaseData''   tesweather.cpp:63
namespace f4m_1429ce960 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char TESWeather_kImageSpaceBaseData[];
void ImageSpaceBaseData_ctor(void*);

void init_kImageSpaceBaseData()
{
    ImageSpaceBaseData_ctor(TESWeather_kImageSpaceBaseData);
}
}   // namespace f4m_1429ce960

// @f4 0x1429ce960
// `dynamic initializer for 'TESWeather::kImageSpaceLUTData''   tesweather.cpp:64
namespace f4m_1429ce970 {
class NiTexture;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSGraphics
{
    struct Texture;
}

struct ImageSpaceLUTData
{
    enum
    {
        MAX_TEXTURES = 4
    };

    BSFixedString pFilenameA[MAX_TEXTURES];
    float fWeightA[MAX_TEXTURES];
    NiPointer<NiTexture> spTextureA[MAX_TEXTURES];
    BSGraphics::Texture* pTextureA[MAX_TEXTURES];
};

// The static itself: 16-byte aligned because it is a 112-byte global object.
__declspec(align(16)) extern uint8_t TESWeather_kImageSpaceLUTData[];

void BSFixedString_ctor(BSFixedString* str);
void destroy_kImageSpaceLUTData();

// src: PC_PDB_2019 0x1429ce970
void init_kImageSpaceLUTData()
{
    BSFixedString* pFilename = (BSFixedString*)TESWeather_kImageSpaceLUTData;
    for (int i = 3; i >= 0; i--)
        BSFixedString_ctor(pFilename++);

    ImageSpaceLUTData* p = (ImageSpaceLUTData*)TESWeather_kImageSpaceLUTData;

    for (unsigned int i = 0; i < 4; i++)
        p->spTextureA[i].m_pObject = 0;

    for (unsigned int i = 0; i < 4; i++)
    {
        p->fWeightA[i] = 0.0f;
        p->pTextureA[i] = 0;
    }

    atexit(destroy_kImageSpaceLUTData);
}
}   // namespace f4m_1429ce970

// @f4 0x1429ce9e0
// `anonymous namespace'::`dynamic initializer for 'sWeatherFactory''   tesweather.cpp:46
namespace f4m_1429ce9f0 {
extern void* sWeatherFactory_f;
extern void* DAT_142c8a6d8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sWeatherFactory();
int atexit_f(void (*apFunc)());

void init_sWeatherFactory()
{
	IFormFactory_RegisterFormFactory(0x39, &sWeatherFactory_f);
	sWeatherFactory_f = DAT_142c8a6d8;
	atexit_f(destroy_sWeatherFactory);
}
}   // namespace f4m_1429ce9f0

// @f4 0x142b6ad00
// `dynamic atexit destructor for 'TESWeather::kImageSpaceLUTData''
namespace f4m_142b6ad10 {
class Object_142b6ad10
{
public:
    virtual void unk00();
    virtual void unk08();

    long refCount;             
};

struct FixedStringHandle_142b6ad10
{
    uint64_t unk00;            
};

void BSFixedString_dtor(FixedStringHandle_142b6ad10* str);

extern Object_142b6ad10* DAT_1459d9760;
extern FixedStringHandle_142b6ad10 DAT_1459d9730;

void destroy_kImageSpaceLUTData()
{
    int total = 3;
    int index = total;
    Object_142b6ad10** handle = &DAT_1459d9760;
    do
    {
        --handle;
        Object_142b6ad10* object = *handle;
        if (object != 0)
        {
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->unk08();
        }
        --index;
    } while (index >= 0);

    FixedStringHandle_142b6ad10* string = &DAT_1459d9730;
    do
    {
        --string;
        BSFixedString_dtor(string);
        --total;
    } while (total >= 0);
}
}   // namespace f4m_142b6ad10

// @f4 0x142b6ad70
// `anonymous namespace'::`dynamic atexit destructor for 'sWeatherFactory''
namespace f4m_142b6ad80 {
extern const unsigned char DAT_142c8a688[];
extern unsigned __int64 sWeatherFactory_f;

__int64 IFormFactory_dtor(__int64);  // IFormFactory::~IFormFactory
void IFormFactory_UnregisterFormFactory(char);  // IFormFactory::UnregisterFormFactory

// Dynamic atexit destructor for the file-static TESWeather form factory
// (sWeatherFactory) // src: PDB 1.10.155: restores the base IFormFactory
// vtable, unregisters the factory by its id (57), and destroys it.
void destroy_sWeatherFactory()
{
	sWeatherFactory_f = (unsigned __int64)DAT_142c8a688;
	IFormFactory_UnregisterFormFactory('\x39');
	IFormFactory_dtor((__int64)&sWeatherFactory_f);
}
}   // namespace f4m_142b6ad80
