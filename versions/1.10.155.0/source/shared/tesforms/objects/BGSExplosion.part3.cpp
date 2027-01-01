#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <stddef.h>
#include "BSSimpleList.h"

// @f4 0x1402ecbd0
// BGSExplosionData::LoadFrom   bgsexplosion.cpp:402
namespace f4m_1402ecbe0 {
struct SavedRecordReader {
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;
    uint16_t version;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord {
    uint64_t forms[6];
    uint32_t extendedAttributes[5];
    uint32_t attributes[10];

    void BGSExplosionData_LoadFrom(SavedRecordReader* reader);
};

void SavedRecord::BGSExplosionData_LoadFrom(SavedRecordReader* reader) {
    uint32_t formID1 = 0;
    uint32_t formID2 = 0;
    uint32_t formID3 = 0;
    uint32_t formID4 = 0;
    uint32_t formID5 = 0;
    uint32_t formID6 = 0;
    reader->ReadBytes(&formID1, 4);
    reader->ReadBytes(&formID2, 4);
    reader->ReadBytes(&formID3, 4);
    reader->ReadBytes(&formID4, 4);
    reader->ReadBytes(&formID5, 4);
    reader->ReadBytes(&formID6, 4);
    reader->ReadBytes(&attributes[0], 4);
    reader->ReadBytes(&attributes[1], 4);
    if (reader->version >= 97)
        reader->ReadBytes(&attributes[2], 4);
    reader->ReadBytes(&attributes[3], 4);
    reader->ReadBytes(&attributes[4], 4);
    reader->ReadBytes(&attributes[5], 4);
    reader->ReadBytes(&attributes[6], 4);
    reader->ReadBytes(&attributes[7], 4);
    if (reader->version >= 70)
        reader->ReadBytes(&attributes[8], 4);
    if (reader->version >= 91)
        reader->ReadBytes(&attributes[9], 4);
    if (reader->version >= 112) {
        reader->ReadBytes(&extendedAttributes[0], 4);
        reader->ReadBytes(&extendedAttributes[1], 4);
        reader->ReadBytes(&extendedAttributes[2], 4);
        reader->ReadBytes(&extendedAttributes[3], 4);
        reader->ReadBytes(&extendedAttributes[4], 4);
    }
    forms[0] = formID1;
    forms[1] = formID2;
    forms[2] = formID3;
    forms[3] = formID4;
    forms[4] = formID5;
    forms[5] = formID6;
}
}   // namespace f4m_1402ecbe0

// @f4 0x1402ed460
// BGSExplosion::Load   bgsexplosion.cpp:228
namespace f4m_1402ed470 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_EITM = 0x4D544945,
    CHUNK_EAMT = 0x544D4145,
    CHUNK_MNAM = 0x4D414E4D,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class EnchantmentItem;
class TESImageSpaceModifier;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESEnchantableForm
{
public:
    virtual ~TESEnchantableForm();

    EnchantmentItem* m_enchantment;     // 08
    uint16_t m_castingType;             // 10
    uint16_t m_amountOfEnchantment;     // 12
};

class BGSPreloadable
{
public:
    virtual ~BGSPreloadable();
};

class BGSImageSpaceModifiableForm
{
public:
    virtual ~BGSImageSpaceModifiableForm();

    TESImageSpaceModifier* m_imageSpaceModifier;    // 08
};

// DATA of an explosion.  src: modding community (BGSExplosionData)
struct BGSExplosionData
{
    uint8_t pad00[0x10];

    static void TESFile_GetChunkDataStructStream(TESFile* file, BGSExplosionData* data);   // reads DATA
};

class BGSExplosion : public TESBoundObject, public TESFullName, public TESModel, public TESEnchantableForm,
    public BGSPreloadable, public BGSImageSpaceModifiableForm
{
public:
    bool Load(TESFile* file);

    BGSExplosionData m_data;            // d8
};

// src: RTTI (BGSExplosion vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSExplosion::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x5a)
        return false;
    ClearData();
    TESForm_LoadForm(file);
    TESForm_SetInitialized(false);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_FULL:
            TESFullName::TESFullName_LoadFullNameChunk(file);
            break;
        case CHUNK_MODL:
        case CHUNK_MODT:
            TESModel::TESModel_LoadModelChunk(file);
            break;
        case CHUNK_EITM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_enchantment = (EnchantmentItem*)(uintptr_t)formID;
            break;
        }
        case CHUNK_EAMT: {
            uint16_t amount = 0;
            file->TESFile_GetChunkData(&amount, 2);
            m_amountOfEnchantment = amount;
            break;
        }
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_imageSpaceModifier = (TESImageSpaceModifier*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DATA:
            BGSExplosionData::TESFile_GetChunkDataStructStream(file, &m_data);
            break;
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_1402ed470

// @f4 0x1402ed740
// BGSExplosion::InitItemImpl   bgsexplosion.cpp:186
namespace f4m_1402ed750 {
class TESFile;
class TESForm;
class TESBoundObject;
class TESObjectLIGH;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSProjectile;

extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);
extern void TESForm_SetInitialized(TESForm* form, bool initialized);
extern BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor(uint32_t formID);

class TESForm {
public:
    virtual void InitItemImpl();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const {
        return ((formFlags >> 3) & 1) != 0;
    }

    template <class T>
    void ResolveForm(T*& field) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(field));
        if (formID != 0) {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            field = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        }
    }

    void ResolveSound(BGSSoundDescriptorForm*& field) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(field));
        if (formID != 0) {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            field = BGSAudio_GetSoundDescriptor(formID);
        }
    }

    uint8_t pad08[0x08];
    uint32_t formFlags;
    uint8_t pad14[0x0C];
};

class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSProjectile : public TESForm {};

struct BGSExplosionData {
    TESObjectLIGH* light;
    BGSSoundDescriptorForm* sound1;
    BGSSoundDescriptorForm* sound2;
    BGSImpactDataSet* impactDataSet;
    TESBoundObject* impactPlacedObject;
    BGSProjectile* spawnProjectile;
    uint8_t pad30[0x1C];
    float innerRadius;
    float outerRadius;
};

class BGSExplosion : public TESBoundObject {
public:
    virtual void InitItemImpl();

    uint8_t pad20[0xB8];
    BGSExplosionData data;
};

static inline float MaxFloat(float a, float b) {
    return (a > b) ? a : b;
}

// src: RTTI (BGSExplosion, virtual function slot 22; modding community: TESForm::InitItemImpl)
void BGSExplosion::InitItemImpl() {
    if (IsInitialized()) {
        return;
    }

    data.outerRadius = MaxFloat(data.innerRadius, data.outerRadius);

    ResolveForm(data.light);
    ResolveSound(data.sound1);
    ResolveSound(data.sound2);
    ResolveForm(data.impactDataSet);
    ResolveForm(data.impactPlacedObject);
    ResolveForm(data.spawnProjectile);

    TESForm_SetInitialized(this, true);
}
}   // namespace f4m_1402ed750

// @f4 0x1402edad0
// BGSExplosion::UnClone3D   bgsexplosion.cpp:387
namespace f4m_1402edae0 {
// Releases the explosion's cloned 3D through TESObject's version, unless bit 5 of the explosion's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
};

// src: RTTI (Explosion), flags after CommonLibF4 TESObjectREFRs.h
class Explosion : public TESObjectREFR
{
public:
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x5F0];
    uint32_t flags;   // 5F8
};

// src: RTTI (TESObject)
class TESObject
{
public:
    virtual ~TESObject();

    void TESObject_UnClone3D(TESObjectREFR* requester);   // TESObject::UnClone3D (src: CommonLibF4 TESForms.h, TESObject slot 4F)
};

// src: RTTI (BGSExplosion; TESObject's line first)
class BGSExplosion : public TESObject
{
public:
    void UnClone3D(TESObjectREFR* requester);   // src: CommonLibF4 TESForms.h (TESObject slot 4F; vtable from the f4decomp symbol map)
};

void BGSExplosion::UnClone3D(TESObjectREFR* requester)
{
    if (!static_cast<Explosion*>(requester)->IsFlagSet(5))
        TESObject_UnClone3D(requester);
}
}   // namespace f4m_1402edae0

// @f4 0x1402edbc0
// BGSExplosion::QueueModelsImpl   bgsexplosion.cpp:294
namespace f4m_1402edbd0 {
// addr: 0x1402edbd0
// src: reasoned name, PC_PDB_2019 0x1402edbd0
// BGSExplosion::QueueModelsImpl: the explosion queues its own model, hands the
// request on to the object it is attached to, and queues the model of the
// shared default explosion. The preload interface this virtual belongs to sits
// 0xc0 bytes into the form, after the object and model bases.

// IO_TASK_PRIORITY
enum IO_TASK_PRIORITY_1402edbd0
{
    kPriorityLow_1402edbd0 = 0
};

// ENUM_LOD_MULT
enum ENUM_LOD_MULT_1402edbd0
{
    kLODMultNone_1402edbd0 = 0
};

// BSFixedString
class BSFixedString_1402edbd0
{
public:
    // QLength
    unsigned int BSFixedString_QLength() const;

    const char* pString;
};

// TESObject
class TESObject_1402edbd0
{
public:
    virtual ~TESObject_1402edbd0();
    char pad08[0x70];
};

// TESModel
class TESModel_1402edbd0
{
public:
    virtual ~TESModel_1402edbd0();
    BSFixedString_1402edbd0 Name;   // 0x08
    char pad10[0x38];
};

class QueuedFile_1402edbd0;
class TBO_InstanceData_1402edbd0;

// BSModelDB::DBTraits::ArgsType
struct ArgsType_1402edbd0
{
    ArgsType_1402edbd0(uint32_t auiLODMult) : uiLODMult(auiLODMult), uiUnk04(0)
    {
        bFlag0 = true;
        bFlag1 = false;
        bFlag2 = true;
        bFlag3 = true;
        bFlag4 = true;
        bFlag5 = true;
    }

    uint32_t uiLODMult;   // 0x00
    uint32_t uiUnk04;     // 0x04
    uint8_t bFlag0 : 1;   // 0x08
    uint8_t bFlag1 : 1;
    uint8_t bFlag2 : 1;
    uint8_t bFlag3 : 1;
    uint8_t bFlag4 : 1;
    uint8_t bFlag5 : 1;
};

// TESModelDB::TESQueuedHandles
class TESQueuedHandles_1402edbd0
{
public:
    // AddRequest
    void TESModelDB_TESQueuedHandles_AddRequest(TESModel_1402edbd0* apModel, const ArgsType_1402edbd0& arArgs);
};

// BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles>
class HandlesPointer_1402edbd0
{
public:
    TESQueuedHandles_1402edbd0* operator->() const
    {
        return pObject;
    }

    TESQueuedHandles_1402edbd0* pObject;
};

// BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>
class QueuedCollection_1402edbd0
{
public:
    // operator->
    const HandlesPointer_1402edbd0& BSAutoQueuedResourceCollection_op_arrow();
};

// The object an explosion is attached to; its queue interface sits at +0x20.
class QueueModelsTarget_1402edbd0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                                 QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0* apInstance);
};

class QueueModelsHolder_1402edbd0
{
public:
    char pad00[0x20];
    QueueModelsTarget_1402edbd0 Target;   // 0x20
};

// The model preload interface.
class BSResourcePreload_1402edbd0
{
public:
    virtual void Slot00();
    virtual void BGSExplosion_QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                               QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*) = 0;
    char pad08[0x28];
    QueueModelsHolder_1402edbd0* pHolder;   // 0x30
};

// TES
class TES_1402edbd0
{
public:
    // GetLODMult
    static ENUM_LOD_MULT_1402edbd0 TES_GetLODMult(TESObject_1402edbd0* apObject);
};

// BGSExplosion
class BGSExplosion_1402edbd0 : public TESObject_1402edbd0, public TESModel_1402edbd0, public BSResourcePreload_1402edbd0
{
public:
    virtual void BGSExplosion_QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                               QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*);
};

// The shared default explosion.
extern BGSExplosion_1402edbd0* pWaterExplosion;

void BGSExplosion_1402edbd0::BGSExplosion_QueueModelsImpl(QueuedCollection_1402edbd0& arQueued, IO_TASK_PRIORITY_1402edbd0 aePriority,
                                           QueuedFile_1402edbd0* apParent, const TBO_InstanceData_1402edbd0*)
{
    if (Name.BSFixedString_QLength() != 0)
        arQueued.BSAutoQueuedResourceCollection_op_arrow()->TESModelDB_TESQueuedHandles_AddRequest(this, ArgsType_1402edbd0(TES_1402edbd0::TES_GetLODMult(this)));

    if (pHolder)
        pHolder->Target.QueueModelsImpl(arQueued, aePriority, apParent, 0);

    BGSExplosion_1402edbd0* pShared = pWaterExplosion;
    if (pShared)
        arQueued.BSAutoQueuedResourceCollection_op_arrow()->TESModelDB_TESQueuedHandles_AddRequest(pShared, ArgsType_1402edbd0(TES_1402edbd0::TES_GetLODMult(this)));
}
}   // namespace f4m_1402edbd0

// @f4 0x1429c1620
// `anonymous namespace'::`dynamic initializer for 'sExplosionFactory''   bgsexplosion.cpp:58
namespace f4m_1429c1630 {
extern void* sExplosionFactory_f;
extern void* DAT_142c70618[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sExplosionFactory();
int atexit_f(void (*apFunc)());

void init_sExplosionFactory()
{
	IFormFactory_RegisterFormFactory(0x5a, &sExplosionFactory_f);
	sExplosionFactory_f = DAT_142c70618;
	atexit_f(destroy_sExplosionFactory);
}
}   // namespace f4m_1429c1630
