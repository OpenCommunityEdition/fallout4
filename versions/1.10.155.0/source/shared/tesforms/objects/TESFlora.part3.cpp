#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1403135f0
// TESFlora::TESFlora   tesflora.cpp:59
namespace f4m_140313600 {
uint64_t TESObjectACTI_ctor();
uint64_t TESProduceForm_ctor(uint64_t);
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESObjectACTI_InitializeData(uint64_t);

extern unsigned char DAT_142c75ec8[];
extern unsigned char DAT_142c76208[];
extern unsigned char DAT_142c76258[];
extern unsigned char DAT_142c762b8[];
extern unsigned char DAT_142c762f8[];
extern unsigned char DAT_142c76328[];
extern unsigned char DAT_142c76370[];
extern unsigned char DAT_142c76398[];
extern unsigned char DAT_142c763d8[];
extern unsigned char DAT_142c76418[];
extern unsigned char DAT_142c76458[];

uint64_t TESFlora_ctor(uint64_t arg1)
{
    TESObjectACTI_ctor();
    TESProduceForm_ctor(arg1 + 0x148);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c75ec8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c76208);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x29;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c76258);
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142c762b8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c762f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = reinterpret_cast<uintptr_t>(DAT_142c76328);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = reinterpret_cast<uintptr_t>(DAT_142c76370);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c76398);
    *reinterpret_cast<uint64_t*>(arg1 + 0x100) = reinterpret_cast<uintptr_t>(DAT_142c763d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x110) = reinterpret_cast<uintptr_t>(DAT_142c76418);
    *reinterpret_cast<uint64_t*>(arg1 + 0x148) = reinterpret_cast<uintptr_t>(DAT_142c76458);
    TESForm_SetInitialized(arg1, 1);
    TESObjectACTI_InitializeData(arg1);
    return arg1;
}
}   // namespace f4m_140313600

// @f4 0x140313790
// TESFlora::Load   tesflora.cpp:86
namespace f4m_1403137a0 {
struct PluginFile;

struct TESFlora
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknowna0;
    uint64_t unknowna8;
    uint64_t unknownb0;
    uint64_t unknownb8;
    uint64_t unknownc0;
    uint64_t unknownc8;
    uint64_t unknownd0;
    uint64_t unknownd8;
    uint64_t unknowne0;
    uint64_t unknowne8;
    uint64_t unknownf0;
    uint64_t unknownf8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uintptr_t harvestSound;
    uintptr_t ingredient;
    uint32_t harvestChances;

    bool TESFlora_Load(PluginFile* file);
};

void TESForm_LoadForm(TESFlora* flora, PluginFile* file);
void TESForm_SetInitialized(TESFlora* flora, bool enabled);
uint32_t TESFile_GetTESChunk(PluginFile* file);
bool TESFile_NextChunk(PluginFile* file);
void TESFile_GetChunkData(PluginFile* file, void* data, uint32_t size);
void TESObjectACTI_LoadActivatorData(TESFlora* flora, PluginFile* file);

enum FloraChunk
{
    HarvestChances = 0x43504650,
    Ingredient = 0x47494650,
    HarvestSound = 0x4d414e53
};

inline uintptr_t ReadFormId(PluginFile* file)
{
    uint32_t formId = 0;
    TESFile_GetChunkData(file, &formId, sizeof(formId));
    return formId;
}

bool TESFlora::TESFlora_Load(PluginFile* file)
{
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, false);
    uint32_t chunk = TESFile_GetTESChunk(file);
    while (chunk)
    {
        switch (chunk)
        {
        default:
            TESObjectACTI_LoadActivatorData(this, file);
            break;
        case HarvestSound:
            harvestSound = ReadFormId(file);
            break;
        case Ingredient:
            ingredient = ReadFormId(file);
            break;
        case HarvestChances:
            uint32_t chances;
            TESFile_GetChunkData(file, &chances, sizeof(chances));
            harvestChances = chances;
            break;
        }
        if (!TESFile_NextChunk(file))
        {
            break;
        }
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_1403137a0

// @f4 0x140313890
// TESFlora::InitItemImpl   tesflora.cpp:73
namespace f4m_1403138a0 {
extern void TESObjectACTI_InitActivatorData(void *flora);
extern void TESForm_SetInitialized(void *form, bool initialized);
inline bool IsFloraInitialized(const void *flora) {
  return (*reinterpret_cast<const uint32_t *>(
              static_cast<const uint8_t *>(flora) + 0x10) >>
          3) &
         1;
}
// src: RTTI for TESFlora, reasoned one-time initialization hook.
void InitializeFloraOnce(void *flora) {
  if (!IsFloraInitialized(flora)) {
    TESObjectACTI_InitActivatorData(flora);
    TESForm_SetInitialized(flora, true);
  }
}
}   // namespace f4m_1403138a0

// @f4 0x1403138d0
// TESFlora::Activate   tesflora.cpp:186
namespace f4m_1403138e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m8; // +0x8
};

void TESProduceForm_HandleActivate(void*);

void TESFlora_Activate(Object* apArg1)
{
    TESProduceForm_HandleActivate(&apArg1->m8);
}
}   // namespace f4m_1403138e0

// @f4 0x1403138f0
// TESFlora::GetActivateText   tesflora.cpp:195
namespace f4m_140313900 {
// Engine string with a 16-bit length.
class BSString
{
public:
    char* data;
    uint16_t length;    // 0x08
    uint16_t capacity;  // 0x0a
};

struct Ingredient;

int FormatBSString(BSString* text, const char* format, ...);

// Reference to a placed object; only the form flags are read here.
struct ObjectReference
{
    uint8_t headerData[0x10];
    uint32_t formFlags;  // 0x10

    bool IsHarvested() const { return (formFlags >> 13) & 1; }
};

// Harvestable flora.  src: RTTI (owner class TESFlora)
struct TESFlora
{
    uint8_t headerData[0x158];
    Ingredient* produce;  // 0x158

    bool TESFlora_GetActivateText(ObjectReference* reference, BSString& text);
};

extern const char* DAT_14372fb78;
extern const char* DAT_14372f590;
extern const char DAT_142c72c24[];

bool TESObjectREFR_IsCrimeToActivate(ObjectReference* reference);
const char* TESObjectREFR_GetDisplayFullName(ObjectReference* reference);
bool TESObjectACTI_GetActivateText(TESFlora* flora, ObjectReference* reference, BSString& text);

// Builds the activation prompt for flora that still has something to harvest.
bool TESFlora::TESFlora_GetActivateText(ObjectReference* reference, BSString& text)
{
    if (produce && !reference->IsHarvested())
    {
        if (TESObjectREFR_IsCrimeToActivate(reference))
        {
            FormatBSString(&text, DAT_142c72c24, TESObjectREFR_GetDisplayFullName(reference), DAT_14372f590);
            return true;
        }
        if (TESObjectACTI_GetActivateText(this, reference, text) && text.length != 0)
            return true;
        const char* verb = TESObjectREFR_IsCrimeToActivate(reference) ? DAT_14372f590 : DAT_14372fb78;
        FormatBSString(&text, DAT_142c72c24, TESObjectREFR_GetDisplayFullName(reference), verb);
        return true;
    }
    return false;
}
}   // namespace f4m_140313900

// @f4 0x1403139c0
// TESFlora::CalculateDoFavor   tesflora.cpp:170
namespace f4m_1403139d0 {
struct Source
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

extern float DAT_142c49180;
extern void* pPlayer;

void AIProcess_ProcessGreet(void* object, void* source, uint32_t count, uint32_t flags, void* data, void* context, uint8_t first, uint8_t second, uint8_t third, uint8_t fourth);

uint32_t TESFlora_CalculateDoFavor(void* object, Source* source, uint8_t enabled, uint32_t mode, float value)
{
    if (enabled != 0)
    {
        if (value > DAT_142c49180)
        {
            AIProcess_ProcessGreet(source->unknown300, source, 4, 0x16, pPlayer, nullptr, 0, 0, 1, 0);
            return 3;
        }
    }
    return 0;
}
}   // namespace f4m_1403139d0

// @f4 0x140313aa0
// `anonymous namespace'::GetComponentsFLOR   tesflora.cpp:41
namespace f4m_140313ab0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140313ab0;

struct Object_140313ab0
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};

void* GetComponentsTESObjectACTI(Object_140313ab0*, int);

void* GetComponentsFLOR_f(Object_140313ab0* apArg1, int apArg2)
{
    if (apArg2 == 0x44525043)
    {
        if (apArg1 != 0)
        {
            return &apArg1->m148;
        }
        return 0;
    }
    return GetComponentsTESObjectACTI(apArg1, apArg2);
}
}   // namespace f4m_140313ab0

// @f4 0x1429c34f0
// `anonymous namespace'::`dynamic initializer for 'FLORregister''   tesflora.cpp:53
namespace f4m_1429c3500 {
extern unsigned char DAT_1458e3364[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsFLOR_f();

void init_FLORregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3364, 0x29, GetComponentsFLOR_f);
}
}   // namespace f4m_1429c3500

// @f4 0x1429c35b0
// `anonymous namespace'::`dynamic initializer for 'sFloraFactory''   tesflora.cpp:34
namespace f4m_1429c35c0 {
extern void* sFloraFactory_f;
extern void* DAT_142c764e8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sFloraFactory();
int atexit_f(void (*apFunc)());

void init_sFloraFactory()
{
	IFormFactory_RegisterFormFactory(0x29, &sFloraFactory_f);
	sFloraFactory_f = DAT_142c764e8;
	atexit_f(destroy_sFloraFactory);
}
}   // namespace f4m_1429c35c0

// @f4 0x142b63da0
// `anonymous namespace'::`dynamic atexit destructor for 'sFloraFactory''
namespace f4m_142b63db0 {
struct FloraFormFactory
{
    const void* const* dispatch;
};

extern FloraFormFactory sFloraFactory_f;
extern const void* const DAT_142c76498[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(FloraFormFactory* factory);

void destroy_sFloraFactory()
{
    const uint8_t floraFormType = 0x29;
    sFloraFactory_f.dispatch = DAT_142c76498;
    IFormFactory_UnregisterFormFactory(floraFormType);
    IFormFactory_dtor(&sFloraFactory_f);
}
}   // namespace f4m_142b63db0
