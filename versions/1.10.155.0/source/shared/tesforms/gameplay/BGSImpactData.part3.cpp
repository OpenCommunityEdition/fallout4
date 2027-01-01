#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BaseFormComponent.h"
#include <DirectXMath.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1404ab810
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1404ab820 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404ab820

// @f4 0x1404ab870
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1404ab880 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404ab880;

class Checker_1404ab880 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404ab880* a_item);  // 20
};

struct Callback_1404ab880 {
    bool*              result;   // 00
    Checker_1404ab880* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1404ab880* a_item);
};

uint32_t Callback_1404ab880::lambda_8070c6ed_op_call(void* a_key, Item_1404ab880* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404ab880

// @f4 0x1404ab8b0
// BGSImpactData::BGSImpactData   bgsimpactdata.cpp:41
namespace f4m_1404ab8c0 {
extern uint8_t DAT_142c8f478[];
extern uint8_t DAT_142c8f6d8[];
void TESForm_ctor();
void TESModel_ctor(uint64_t);
void DecalData_ctor(uint64_t);

uint64_t * BGSImpactData_ctor(uint64_t *argument1)

{
  TESForm_ctor();
  TESModel_ctor((uint64_t)(argument1 + 4));
  *argument1 = (uint64_t)DAT_142c8f478;
  argument1[4] = (uint64_t)DAT_142c8f6d8;
  DecalData_ctor((uint64_t)(argument1 + 0x13));
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x67;
  argument1[10] = 0;
  argument1[0xb] = 0;
  argument1[0xc] = 0;
  argument1[0xd] = 0;
  argument1[0xe] = 0;
  argument1[0xf] = 0;
  argument1[0x10] = 0;
  argument1[0x11] = 0;
  argument1[0x12] = 0;
  *(uint32_t *)((int64_t)argument1 + 0xbc) = 0;
  *(uint32_t *)(argument1 + 10) = 0x3e800000;
  *(uint32_t *)((int64_t)argument1 + 0x54) = 2;
  *(uint32_t *)(argument1 + 0xb) = 0x41700000;
  *(uint32_t *)((int64_t)argument1 + 0x5c) = 0x41800000;
  *(uint32_t *)(argument1 + 0xc) = 1;
  return argument1;
}
}   // namespace f4m_1404ab8c0

// @f4 0x1404ab960
// BGSImpactData::~BGSImpactData   bgsimpactdata.cpp:49
namespace f4m_1404ab970 {
struct Member98
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x70];
	Member98 k98;
};
extern void* DAT_142c8f478[];
extern void* DAT_142c8f6d8[];
void DecalData_dtor(void* apThis);
void TESModel_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSImpactData_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c8f478;
	apThis->pVtable20 = DAT_142c8f6d8;
	DecalData_dtor(&apThis->k98);
	TESModel_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1404ab970

// @f4 0x1404ab9c0
// BGSImpactData::InitializeData   bgsimpactdata.cpp:54
namespace f4m_1404ab9d0 {
// Gives a new impact data form its default data: a quarter-second effect, orientation 2, a 15 degree angle
// threshold, a 16 unit placement radius and sound level 1, no decals, sounds, explosion or hazard, and no maximum
// footstep particle distance.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class BGSTextureSet;
class BGSSoundDescriptorForm;
class BGSExplosion;
class BGSHazard;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct IMPACT_DATA_DATA
{
    float effectDuration;
    int32_t orient;       // BGSImpactData::ORIENTATION
    float angleThreshold;
    float placementRadius;
    int32_t soundLevel;   // SOUND_LEVEL
    int8_t flags;
    int8_t resultOverride;
};

// src: RTTI (BGSImpactData)
class BGSImpactData
{
public:
    virtual ~BGSImpactData();
    void BGSImpactData_InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    IMPACT_DATA_DATA data;
    BGSTextureSet* decalTextureSet;
    BGSTextureSet* decalTextureSet2;
    BGSSoundDescriptorForm* sound1;
    BGSSoundDescriptorForm* sound2;
    BGSExplosion* explosion;
    BGSHazard* hazard;
    unsigned char unknown098[0x24];
    float maxFootstepParticleDist;
};

void BGSImpactData::BGSImpactData_InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.effectDuration = 0.25f;
    data.orient = 2;
    data.angleThreshold = 15.0f;
    data.placementRadius = 16.0f;
    decalTextureSet = 0;
    decalTextureSet2 = 0;
    sound1 = 0;
    sound2 = 0;
    explosion = 0;
    hazard = 0;
    data.soundLevel = 1;
    maxFootstepParticleDist = 0.0f;
}
}   // namespace f4m_1404ab9d0

// @f4 0x1404aba20
// BGSImpactData::Load   bgsimpactdata.cpp:82
namespace f4m_1404aba30 {
class TESFile
{
public:
    int32_t lastError;
    TESFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct ImpactModel
{
    void** dispatch;
    const char* path;
    void* textures;
    void* materials;
    void* alternateTextures;
    void* textureData;
};
class DecalData
{
public:
    float minWidth, maxWidth, minHeight, maxHeight, depth, shininess, parallaxScale;
    unsigned char passes, flags;
    unsigned color;
};
struct ImpactData
{
    float duration;
    unsigned orientation;
    float threshold, placementRadius;
    unsigned soundLevel, result;
};
struct OldImpact {
    float minWidth, duration, parallaxScale;
    unsigned orientation;
    unsigned char flags, passes;
    float maxWidth, depth, minHeight, maxHeight, shininess, threshold, placementRadius;
    unsigned color, soundLevel;
};
struct Impact : ObjectForm, ImpactModel {
    ImpactData impact;
    uint64_t primaryTexture, secondaryTexture, sound, firstSound, weaponSound, secondSound;
    DecalData decal;
    unsigned footstep;
    bool BGSImpactData_Load(TESFile*);
};
bool LoadDecalData(DecalData&, TESFile*);
int TESFile_GetTESForm(TESFile*);
void TESForm_LoadData(Impact*, TESFile*, void*, unsigned);
extern __declspec(thread) int32_t etMemContextS;
void TESForm_LoadForm(Impact*, TESFile*);
int32_t TESFile_GetTESChunk(TESFile*);
bool TESFile_NextChunk(TESFile*);
bool TESFile_GetChunkData(TESFile*, void*, uint32_t);
void TESForm_LoadVMData(Impact*, TESFile*);
void TESModel_LoadModelChunk(ImpactModel*, TESFile*);
void MemoryManager_AutoScrapBuffer_ctor(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void Template_Items_Load(void*, TESFile*);
void TESForm_LoadSoundTagComponent(Impact*, TESFile*);
enum SubrecordType {
    kVMAD = 0x44414d56,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kDATA = 0x41544144,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kDODT = 0x54444f44,
    kFNAM = 0x4d414e46,
    kDNAM = 0x4d414e44,
    kENAM = 0x4d414e45,
    kSNAM = 0x4d414e53,
    kNAM1 = 0x314d414e,
    kNAM3 = 0x334d414e,
    kNAM2 = 0x324d414e
};
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool Impact::BGSImpactData_Load(TESFile* file) {
    AllocationContext allocation;
    uint32_t id = 0;
    allocation.Enter(98);
    if (TESFile_GetTESForm(file) != 103) {
        allocation.Leave();
        return false;
    }
    TESForm_LoadForm(this, file);
    int32_t chunk = TESFile_GetTESChunk(file);
    typedef void (*ReadComponent)(Impact*, TESFile*);
    typedef void (*SetEditorID)(Impact*, const char*);
    typedef void* (*GetObjectTemplate)(Impact*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            TESForm_LoadVMData(this, file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            MemoryManager_AutoScrapBuffer_ctor(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            TESFile_GetChunkData(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&text);
            context.Leave();
            break;
        }
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                Template_Items_Load(objectTemplate, file);
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kDATA:
            if (file->formVersion < 10) {
                OldImpact old;
                memset(&old, 0, offsetof(OldImpact, maxWidth));
                memset(&old.maxWidth, 0, sizeof(old) - offsetof(OldImpact, maxWidth));
                TESForm_LoadData(this, file, &old, sizeof(old));
                memset(&impact, 0, sizeof(impact));
                impact.duration = old.duration;
                impact.placementRadius = old.placementRadius;
                impact.threshold = old.threshold;
                impact.orientation = old.orientation;
                impact.soundLevel = old.soundLevel;
                decal.minWidth = old.minWidth;
                decal.maxWidth = old.maxWidth;
                decal.minHeight = old.minHeight;
                decal.maxHeight = old.maxHeight;
                decal.depth = old.depth;
                decal.shininess = old.shininess;
                decal.parallaxScale = old.parallaxScale;
                decal.passes = old.passes;
                decal.flags = old.flags;
                decal.color = old.color;
            } else {
                memset(&impact, 0, sizeof(impact));
                TESForm_LoadData(this, file, &impact, sizeof(impact));
            }
            break;
        case kMODL:
        case kMODT:
            TESModel_LoadModelChunk(static_cast<ImpactModel*>(this), file);
            break;
        case kDODT:
            LoadDecalData(decal, file);
            break;
        case kFNAM:
            TESFile_GetChunkData(file, &footstep, 4);
            break;
        case kDNAM:
            if (TESFile_GetChunkData(file, &id, 4))
                primaryTexture = id;
            break;
        case kENAM:
            if (TESFile_GetChunkData(file, &id, 4))
                secondaryTexture = id;
            break;
        case kSNAM:
            if (TESFile_GetChunkData(file, &id, 4))
                sound = id;
            break;
        case kNAM1:
            if (TESFile_GetChunkData(file, &id, 4))
                firstSound = id;
            break;
        case kNAM3:
            if (TESFile_GetChunkData(file, &id, 4))
                weaponSound = id;
            break;
        case kNAM2:
            if (TESFile_GetChunkData(file, &id, 4))
                secondSound = id;
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }

    allocation.Leave();
    return true;
}
}   // namespace f4m_1404aba30

// @f4 0x1404abed0
// BGSImpactData::InitItemImpl   bgsimpactdata.cpp:210
namespace f4m_1404abee0 {
class TESFile;
class TESForm;
class BGSTextureSet;
struct DecalData;

void DecalData_Copy(DecalData* target, const DecalData* source);

// Decal placement parameters shared by texture sets and impacts.
struct DecalData
{
    float minWidth;         // 0x00
    float maxWidth;         // 0x04
    float minHeight;        // 0x08
    float maxHeight;        // 0x0C
    float depth;            // 0x10
    float shininess;        // 0x14
    float parallaxScale;    // 0x18
    uint8_t parallaxPasses; // 0x1C
    uint8_t flags;          // 0x1D
    uint16_t unk1E;         // 0x1E
    uint32_t color;         // 0x20
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_AddCompileIndex(uint32_t* formID, TESFile* file);

extern const DecalData DecalData_DefaultDecalData;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* TESForm_GetFile(int32_t index);
    void TESForm_SetInitialized(bool altered);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    void* sourceFiles;      // 0x08
    uint32_t formFlags;     // 0x10
    uint32_t formID;        // 0x14
    uint16_t unk18;         // 0x18
    uint8_t unk1A;          // 0x1A
    uint8_t formType;       // 0x1B
};

class BGSSoundDescriptorForm;
class BGSExplosion : public TESForm {};
class BGSHazard : public TESForm {};

BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor(uint32_t formID);

class BGSTextureSet : public TESForm
{
public:
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    void* unk60;            // 0x60
    void* unk68;            // 0x68
    void* unk70;            // 0x70
    void* unk78;            // 0x78
    void* unk80;            // 0x80
    void* unk88;            // 0x88
    void* unk90;            // 0x90
    void* unk98;            // 0x98
    void* unkA0;            // 0xA0
    void* unkA8;            // 0xA8
    void* unkB0;            // 0xB0
    void* unkB8;            // 0xB8
    void* unkC0;            // 0xC0
    void* unkC8;            // 0xC8
    void* unkD0;            // 0xD0
    void* unkD8;            // 0xD8
    void* unkE0;            // 0xE0
    void* unkE8;            // 0xE8
    void* unkF0;            // 0xF0
    void* unkF8;            // 0xF8
    DecalData* decalData;   // 0x100

    // The texture set's own decal data, or the shared defaults when it has none.
    const DecalData* GetDecalData() const { return decalData ? decalData : &DecalData_DefaultDecalData; }
};

class BGSImpactData : public TESForm
{
public:
    void BGSImpactData_InitItemImpl();

    void* unk20;                        // 0x20
    void* unk28;                        // 0x28
    void* unk30;                        // 0x30
    void* unk38;                        // 0x38
    void* unk40;                        // 0x40
    void* unk48;                        // 0x48
    void* unk50;                        // 0x50
    void* unk58;                        // 0x58
    uint32_t unk60;                     // 0x60
    uint8_t flags;                      // 0x64
    BGSTextureSet* textureSet;          // 0x68
    BGSTextureSet* secondaryTextureSet; // 0x70
    BGSSoundDescriptorForm* sound1;     // 0x78
    BGSSoundDescriptorForm* sound2;     // 0x80
    BGSExplosion* explosion;            // 0x88
    BGSHazard* hazard;                  // 0x90
    DecalData decal;                    // 0x98
};

// Resolves the form IDs loaded from the plugin into form pointers and copies the decal data of the
// texture set when the impact has decals.
void BGSImpactData::BGSImpactData_InitItemImpl()
{
    if (IsInitialized())
        return;

    uint32_t id = (uint32_t)(uintptr_t)textureSet;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        textureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(id));
    }

    id = (uint32_t)(uintptr_t)secondaryTextureSet;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        secondaryTextureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(id));
    }

    id = (uint32_t)(uintptr_t)sound1;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        sound1 = BGSAudio_GetSoundDescriptor(id);
    }

    id = (uint32_t)(uintptr_t)sound2;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        sound2 = BGSAudio_GetSoundDescriptor(id);
    }

    id = (uint32_t)(uintptr_t)explosion;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        explosion = dynamic_cast<BGSExplosion*>(TESForm_GetFormByNumericID(id));
    }

    id = (uint32_t)(uintptr_t)hazard;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        hazard = dynamic_cast<BGSHazard*>(TESForm_GetFormByNumericID(id));
    }

    if (flags & 1) {
        if (textureSet)
            DecalData_Copy(&decal, textureSet->GetDecalData());
        else
            DecalData_Copy(&decal, &DecalData_DefaultDecalData);
    }

    TESForm_SetInitialized(true);
}
}   // namespace f4m_1404abee0

// @f4 0x1404ac120
// BGSImpactData::GetSoundLevelValue   bgsimpactdata.cpp:254
namespace f4m_1404ac130 {
extern "C" {
    extern float DAT_142c48d60;
}

extern "C" void AiFormulas_GetSoundLevelValue(uint32_t ecx, float xmm1);

void BGSImpactData_GetSoundLevelValue(uint64_t* rcx) {
    uint32_t val = (uint32_t)rcx[0x60 / 8];
    float f_val = DAT_142c48d60;

    AiFormulas_GetSoundLevelValue(val, f_val);
}
}   // namespace f4m_1404ac130

// @f4 0x1404ac140
// BGSImpactData::GetMaxFootstepParticleDist   bgsimpactdata.cpp:261
namespace f4m_1404ac150 {
extern "C" float DAT_1436eefe0;

struct Target_1404ac150 {
    uint8_t unk00[0xbc];
    float val;
};

extern "C" float BGSImpactData_GetMaxFootstepParticleDist(Target_1404ac150* self)
{
    float a = self->val;
    float b = 0.0f;
    if (!(a > b))
    {
        a = DAT_1436eefe0;
    }
    return a;
}
}   // namespace f4m_1404ac150

// @f4 0x1404ac170
// BGSImpactData::CalculateOrientationVector   bgsimpactdata.cpp:272
namespace f4m_1404ac180 {
// src: PC_PDB_2019 0x1404ac180 (function name, parameter names)
// src: PDB 1.10.155 (class, members, methods, parameter names and layouts of the stand-in types; untouched
// ranges are gaps named by their offset)

// The infinity vector the normalized length compares against: DirectX::g_XMInfinity (src: PDB 1.10.155, the global
// XMVECTORI32 in the game's read-only data), which has no name in the shared map.
extern const __m128 DirectX_g_XMInfinity;

class NiPoint3A;
class BGSExplosion;
class BGSHazard;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class BGSModelMaterialSwap;
enum SOUND_LEVEL;

// src: PDB 1.10.155 (the destructor, the constructor, virtual slots 7 to 9 (overload groups in descending slot order), the overrides declared, static members, the size, 0x30, gaps named by their offset)
class TESModel : public BaseFormComponent
{
public:
    TESModel();

    virtual ~TESModel();
    virtual const char* GetModel() const;
    virtual void SetModel(const char* apModel);
    virtual BGSModelMaterialSwap* GetAsModelMaterialSwap();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static const unsigned int uiComponentType;

    unsigned char unknown008[0x28];
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x24)
struct DECAL_DATA_DATA
{
    float fDecalMinWidth;
    float fDecalMaxWidth;
    float fDecalMinHeight;
    float fDecalMaxHeight;
    float fDepth;
    float fShininess;
    float fParallaxScale;
    unsigned char cParallaxPasses;
    unsigned char cFlags;
    unsigned int iColor;
};

// src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, static members, the size, 0x24)
class DecalData
{
public:
    DecalData();
    ~DecalData();

    static DecalData DefaultDecalData;

    DECAL_DATA_DATA Data;
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, parameter names, members at their offsets, the size, 0xc0)
class BGSImpactData : public TESForm, public TESModel
{
public:
    // src: PDB 1.10.155 (enumeration names and values)
    enum ORIENTATION
    {
        ORIENT_SURFACE_NORMAL = 0,
        ORIENT_PROJ_VECTOR = 1,
        ORIENT_PROJ_REFLECT = 2,
        ORIENT_COUNT = 3
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x18)
    struct IMPACT_DATA_DATA
    {
        float fEffectDuration;
        BGSImpactData::ORIENTATION eOrient;
        float fAngleThreshold;
        float fPlacementRadius;
        SOUND_LEVEL eSoundLevel;
        unsigned char cFlags;
        unsigned char cResultOverride;
    };

    BGSImpactData();

    virtual ~BGSImpactData();

    static void CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation, const NiPoint3A& arProjectileMovement, const NiPoint3A& arSurfaceNormal, bool abBackface, NiPoint3A& arOrientationVec);

    BGSImpactData::IMPACT_DATA_DATA Data;
    BGSTextureSet* pDecalTextureSet;
    BGSTextureSet* pDecalTextureSet2;
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* pSound2;
    BGSExplosion* pExplosion;
    BGSHazard* pHazard;
    DecalData DData;
    float MaxFootstepParticleDist;
};

// src: PDB 1.10.155 (base, members, the conversion to __m128, the constructors, the assignments, the
// operators, NormalizeXM, Unitize and Dot with their parameters; the size, 0x10; the kit's NiPoint3A.h
// carries no members, so this private stand-in carries the ones the function uses)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; }
    NiPoint3A(const NiPoint3A& arRhs) { _mm_store_ps(reinterpret_cast<float*>(this), arRhs); }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(reinterpret_cast<float*>(this), aRhs); }
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    operator __m128() const { return _mm_load_ps(reinterpret_cast<const float*>(this)); }

    const NiPoint3A& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    const NiPoint3A& operator=(const __m128& aXM) { _mm_store_ps(reinterpret_cast<float*>(this), aXM); return *this; }
    const NiPoint3A& operator=(const NiPoint3A& arRhs) { _mm_store_ps(reinterpret_cast<float*>(this), arRhs); return *this; }

    NiPoint3A operator+(const NiPoint3A& pt) const;
    NiPoint3A operator-(void) const { return NiPoint3A(_mm_sub_ps(DirectX::XMVectorZero(), *this)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    float operator*(const NiPoint3A& pt) const;
    NiPoint3A operator/(float fScalar) const;
    NiPoint3A& operator+=(const NiPoint3A& pt);
    NiPoint3A& operator-=(const NiPoint3A& pt);
    NiPoint3A& operator*=(float fScalar);
    NiPoint3A& operator/=(float fScalar);

    static __m128 NormalizeXM(const __m128& aXM)
    {
        __m128 vLengthSq = DirectX::XMVector3Dot(aXM, aXM);
        __m128 vLength = _mm_sqrt_ps(_mm_shuffle_ps(vLengthSq, vLengthSq, 0));
        __m128 vResult = _mm_div_ps(aXM, vLength);
        __m128 vNotInfinity = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
        __m128 vNotZero = DirectX::XMVectorNotEqual(vLength, DirectX::XMVectorZero());
        return DirectX::XMVectorAndInt(DirectX::XMVectorAndInt(vResult, vNotZero), vNotInfinity);
    }

    void Unitize() { *this = NormalizeXM(*this); }
    float UnitizeGetLength();
    NiPoint3A Cross(const NiPoint3A& pt) const;
    NiPoint3A UnitCross(const NiPoint3A& pt) const;
    float Length() const;
    float SqrLength() const;
    float Dot(const NiPoint3A& pt) const { return _mm_cvtss_f32(DirectX::XMVector3Dot(*this, pt)); }
    bool CloseEnough(const NiPoint3A& aptOther, float afDelta) const;

    uint8_t unknown00c[0x4];
};

// src: PC_PDB_2019 0x1404ac180
void BGSImpactData::CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation, const NiPoint3A& arProjectileMovement, const NiPoint3A& arSurfaceNormal, bool abBackface, NiPoint3A& arOrientationVec)
{
    switch (aeOrientation)
    {
    case ORIENT_SURFACE_NORMAL:
        arOrientationVec = arSurfaceNormal;
        break;
    case ORIENT_PROJ_VECTOR:
        arOrientationVec = abBackface ? arProjectileMovement : -arProjectileMovement;
        break;
    case ORIENT_PROJ_REFLECT:
        if (abBackface)
        {
            arOrientationVec = arProjectileMovement;
        }
        else
        {
            NiPoint3A kSurfaceNormal = arSurfaceNormal;
            kSurfaceNormal.Unitize();
            arOrientationVec = arProjectileMovement - kSurfaceNormal * (arProjectileMovement.Dot(kSurfaceNormal) * 2.0f);
        }
        break;
    default:
        arOrientationVec = arSurfaceNormal;
        break;
    }
    arOrientationVec.Unitize();
}
}   // namespace f4m_1404ac180

// @f4 0x1404ac530
// BGSImpactData::`scalar deleting destructor'
namespace f4m_1404ac540 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void DecalData_dtor(void* member);

// The form base of BGSImpactData; its destructor runs out of line.  src: RTTI
class TESForm {
public:
    virtual void Unk00();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// The model base of BGSImpactData; its destructor runs out of line.  src: RTTI
class TESModel {
public:
    virtual void Unk00();
};

class BGSImpactData;
void TESModel_dtor(TESModel* model);
void TESForm_dtor(BGSImpactData* form);

// Impact data: what a hit on a material looks and sounds like.  src: RTTI
class BGSImpactData : public TESForm, public TESModel {
public:
    ~BGSImpactData() {
        DecalData_dtor(reinterpret_cast<char*>(this) + 0x98);
        TESModel_dtor(this);
        TESForm_dtor(this);
    }
    virtual void Unk00();
};

// Deleting destructor: destroys the impact data, then frees it when bit 0 of flags is set.
BGSImpactData* BGSImpactData_scalar_deleting_destructor(BGSImpactData* data, uint32_t flags) {
    data->~BGSImpactData();
    if (flags & 1) {
        GetMemoryManager().Deallocate(data, false);
    }
    return data;
}
}   // namespace f4m_1404ac540

// @f4 0x1404ac680
// BGSImpactData::GetUseTextureSetDecalData   bgsimpactdata.h:133
namespace f4m_1404ac690 {
struct Record_1404ac690
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    bool flag : 1;
};
bool BGSImpactData_GetUseTextureSetDecalData(const Record_1404ac690* record)
{
    return record->flag;
}
}   // namespace f4m_1404ac690

// @f4 0x1429cfd60
// `anonymous namespace'::`dynamic initializer for 'sImpactDataFactory''   bgsimpactdata.cpp:36
namespace f4m_1429cfd70 {
class BGSImpactData;

// src: RTTI
struct IFormFactory
{
    virtual void unk00();
};

void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory); // registers the factory for its form type
void destroy_sImpactDataFactory();                                       // destroys the factory at exit
int  atexit_f(void (*function)());                     // atexit

// src: RTTI
template <class T, uint32_t FormType, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public IFormFactory
{
public:
    // The registration (IFormFactory_RegisterFormFactory) runs before this; the constructor only installs the vtable.
    ConcreteObjectFormFactory() {}
    virtual void unk00();
};

typedef ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6> ImpactDataFactory;

extern ImpactDataFactory sImpactDataFactory_f;

// Start-up initialiser: constructs the factory for impact data forms (form type 0x67) and registers its destructor.
int init_sImpactDataFactory()
{
    IFormFactory_RegisterFormFactory(103, &sImpactDataFactory_f);
    sImpactDataFactory_f.ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::ConcreteObjectFormFactory();
    return atexit_f(destroy_sImpactDataFactory);
}
}   // namespace f4m_1429cfd70
