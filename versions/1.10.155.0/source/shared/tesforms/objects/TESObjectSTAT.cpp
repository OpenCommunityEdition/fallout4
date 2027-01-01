#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140346220
// TESObjectSTATData::LoadFrom   tesobjectstat.cpp:197
namespace f4m_140346230 {
class BGSMaterialObject;

namespace BSStreamer
{
class ScrapAllocator {};

template <class A> class BaseT
{
public:
    char pad00[0x10];
    mutable const uint8_t* pCurrent;    // 0x10
    uint16_t usVersion;                 // 0x18
    char pad1a[6];
};

class ScrapStreamer : public BaseT<ScrapAllocator>
{
public:
    template <class T> const ScrapStreamer& operator>>(T& arValue) const
    {
        uint8_t* pDest = (uint8_t*)&arValue;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            pDest[i] = *pCurrent++;
        return *this;
    }
};
}

struct TESObjectSTATData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    BGSMaterialObject* pMaterialObj;    // 0x00
    float fMaterialThresholdAngle;      // 0x08
    float fLeafAmplitude;               // 0x0c
    float fLeafFrequency;               // 0x10
};

// src: PC_PDB_2019 0x140346230
void TESObjectSTATData::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    uint32_t uiid = 0;
    arStreamer >> fMaterialThresholdAngle;
    arStreamer >> uiid;
    if (arStreamer.usVersion >= 107)
    {
        arStreamer >> fLeafAmplitude;
        arStreamer >> fLeafFrequency;
    }
    pMaterialObj = (BGSMaterialObject*)(uint64_t)uiid;
}
}   // namespace f4m_140346230

// @f4 0x140346340
// TESObjectSTAT::TESObjectSTAT   tesobjectstat.cpp:64
namespace f4m_140346350 {
class TESBoundObject
{
public:
    TESBoundObject() throw();
    virtual ~TESBoundObject();
    unsigned char pad08[0x12];
    unsigned char formType;       // 0x1a
    unsigned char pad1b[0x4d];
};

class BGSModelMaterialSwap
{
public:
    BGSModelMaterialSwap() throw();
    virtual ~BGSModelMaterialSwap();
    unsigned char pad08[0x38];
};

class BGSPropertySheet
{
public:
    BGSPropertySheet() throw() : pProperties(0) {}
    virtual ~BGSPropertySheet();
    void* pProperties;
};

class BGSForcedLocRefType
{
public:
    BGSForcedLocRefType() throw();
    virtual ~BGSForcedLocRefType();
    unsigned char pad08[8];
};

class BGSNavmeshableObject
{
public:
    BGSNavmeshableObject() throw() : pNavmesh(0) {}
    void* pNavmesh;
};

struct TESObjectSTATData
{
    TESObjectSTATData() throw() : field0(0), field8(90.0f), fieldC(1.0f), field10(1.0f) {}
    void* field0;
    float field8;
    float fieldC;
    float field10;
    unsigned int pad;
};

// src: PC_PDB_2019 0x140346350
class TESObjectSTAT : public TESBoundObject, public BGSModelMaterialSwap, public BGSPropertySheet, public BGSForcedLocRefType, public BGSNavmeshableObject
{
public:
    TESObjectSTAT() throw();
    virtual ~TESObjectSTAT();
    TESObjectSTATData data;
};

TESObjectSTAT::TESObjectSTAT() throw()
{
    formType = 0x24;
}
}   // namespace f4m_140346350

// @f4 0x140346410
// TESObjectSTAT::~TESObjectSTAT   tesobjectstat.cpp:75
namespace f4m_140346420 {
extern "C" void* DAT_142c7e688;
extern "C" void* DAT_142c7e9c8;
extern "C" void* DAT_142c7ea28;
extern "C" void* DAT_142c7ea68;
extern "C" void* DAT_142c4bf38;
extern "C" void BGSPropertySheet_dtor(void* self);
extern "C" void BGSModelMaterialSwap_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);

struct RefCounted_140346420 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_140346420 {
    void* vtbl00;
    uint8_t unk08[0x60];
    void* vtbl68;
    uint8_t unk70[0x38];
    void* vtbl_a8;
    uint8_t unk_b0[8];
    void* vtbl_b8;
    uint8_t unk_c0[8];
    void* unk_c8;
};

extern "C" void TESObjectSTAT_dtor(Cls_140346420* self)
{
    self->vtbl00 = &DAT_142c7e688;
    self->vtbl68 = &DAT_142c7e9c8;
    self->vtbl_a8 = &DAT_142c7ea28;
    self->vtbl_b8 = &DAT_142c7ea68;
    RefCounted_140346420* rc = static_cast<RefCounted_140346420*>(self->unk_c8);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vtbl_b8 = &DAT_142c4bf38;
    BGSPropertySheet_dtor(&self->vtbl_a8);
    BGSModelMaterialSwap_dtor(&self->vtbl68);
    TESBoundObject_dtor(self);
}
}   // namespace f4m_140346420

// @f4 0x1403464b0
// TESObjectSTAT::Load   tesobjectstat.cpp:83
namespace f4m_1403464c0 {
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
    CHUNK_MODD = 0x44444F4D,
    CHUNK_MOSD = 0x44534F4D,
    CHUNK_MODC = 0x43444F4D,
    CHUNK_MODS = 0x53444F4D,
    CHUNK_PRPS = 0x53505250,
    CHUNK_FTYP = 0x50595446,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);    // reads a versioned struct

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
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    virtual bool Load(TESFile* file);                             // slot 9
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
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class BGSMaterialSwap;

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
    BGSMaterialSwap* m_materialSwap;    // 30 MODS
    float m_colorRemappingIndex;        // 38 MODC
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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

// src: symbol map (BGSLocalizedString)
struct BGSLocalizedString
{
    void BGSLocalizedString_ctor();                       // constructor
    void BGSLocalizedString_LoadChunk(TESFile& file);          // LoadChunk
    void BSFixedStringCS_dtor();                       // destructor (BSFixedStringCS)

    const char* m_data;
};

// src: symbol map (TESFullName::SetSparseFullName)
void TESFullName_SetSparseFullName(TESForm* form, const BGSLocalizedString& name);

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: symbol map (BGSPropertySheet::Load)
class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    static void Load(BGSPropertySheet* sheet, TESFile* file);

    void* m_properties;     // 08
};

class BGSLocationRefType;

// src: RTTI (BGSForcedLocRefType)
class BGSForcedLocRefType
{
public:
    virtual ~BGSForcedLocRefType();

    BGSLocationRefType* m_forcedType;   // 08 FTYP
};

// src: symbol map (BGSNavmeshableObject::LoadEmbeddedNavmesh)
class BGSNavmeshableObject
{
public:
    void LoadEmbeddedNavmesh(TESFile* file);

    void* m_navmesh;        // 00
};

class BGSMaterialObject;

// src: symbol map (TESObjectSTATData, read with TESFile::GetChunkDataStructStream)
struct TESObjectSTATData
{
    float m_maxAngle;               // 00
    BGSMaterialObject* m_material;  // 08
};

// src: RTTI (TESObjectSTAT)
class TESObjectSTAT : public TESBoundObject, public TESModel, public BGSPropertySheet, public BGSForcedLocRefType,
                      public BGSNavmeshableObject
{
public:
    virtual bool Load(TESFile* file);

    TESObjectSTATData m_data;       // d0 DNAM
};

// src: symbol map (TESObjectSTAT::Load)
bool TESObjectSTAT::Load(TESFile* file)
{
    TESForm_LoadForm(file);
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
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_FULL: {
            BGSLocalizedString name;
            name.BGSLocalizedString_ctor();
            name.BGSLocalizedString_LoadChunk(*file);
            TESFullName_SetSparseFullName(this, name);
            name.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
        case CHUNK_MODD:
        case CHUNK_MOSD:
            static_cast<TESModel*>(this)->TESModel_LoadModelChunk(file);
            break;
        case CHUNK_MODC: {
            float colorRemappingIndex = 0.0f;
            file->TESFile_GetChunkData_2(&colorRemappingIndex, sizeof(colorRemappingIndex));
            static_cast<TESModel*>(this)->m_colorRemappingIndex = colorRemappingIndex;
            break;
        }
        case CHUNK_MODS: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            static_cast<TESModel*>(this)->m_materialSwap = (BGSMaterialSwap*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PRPS:
            BGSPropertySheet::Load(static_cast<BGSPropertySheet*>(this), file);
            break;
        case CHUNK_FTYP: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_forcedType = (BGSLocationRefType*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DNAM:
            file->GetChunkDataStructStream(m_data);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        LoadEmbeddedNavmesh(file);
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_1403464c0

// @f4 0x140346820
// TESObjectSTAT::InitItemImpl   tesobjectstat.cpp:131
namespace f4m_140346830 {
class TESFile;

// The base of every game record.  src: modding community (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsDeleted() const { return ((formFlags >> 3) & 1) != 0; }

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

class LinkedForm : public TESForm {
public:
    void TESObjectSTAT_InitItemImpl();
    void TESForm_SetInitialized(bool notify);

    uint8_t unk020[0xb0];
    TESForm* linked;
};

// Resolves the linked form id read from the plugin (type 0x82 only), then refreshes.
void LinkedForm::TESObjectSTAT_InitItemImpl() {
    if (IsDeleted()) {
        return;
    }
    if (linked) {
        TESForm* form;
        {
            uint32_t id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(linked));
            TESForm::AddCompileIndex(id, GetFile(-1));
            form = TESForm_GetFormByNumericID(id);
        }
        if (form && form->formType == 0x82) {
            linked = form;
            TESForm_SetInitialized(true);
            return;
        }
        linked = 0;
    }
    TESForm_SetInitialized(true);
}
}   // namespace f4m_140346830

// @f4 0x1403468b0
// TESObjectSTAT::ClearData   tesobjectstat.cpp:168
namespace f4m_1403468c0 {
// Does nothing (an empty override or callback).
void TESObjectSTAT_ClearData()
{
}
}   // namespace f4m_1403468c0

// @f4 0x1403468c0
// TESObjectSTAT::SetIsSkyObject   tesobjectstat.cpp:176
namespace f4m_1403468d0 {
void TESForm_SetInGameFormFlags(unsigned __int64, unsigned int, unsigned int);

void TESObjectSTAT_SetIsSkyObject(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	TESForm_SetInGameFormFlags(auiArg0, 0x20, (unsigned char)auiArg1);
}
}   // namespace f4m_1403468d0

// @f4 0x1403468e0
// TESObjectSTAT::QIsSkyObject   tesobjectstat.cpp:186
namespace f4m_1403468f0 {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool TESObjectSTAT_QIsSkyObject(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1403468f0

// @f4 0x1403468f0
// TESObjectSTAT::Clone3D   tesobjectstat.cpp:210
namespace f4m_140346900 {
extern "C" void TESBoundObject_Clone3D(void* self);

struct Cls_140346900 {
    uint8_t unk00[0xdc];
    uint32_t f0dc;
    uint32_t f0e0;
};

extern "C" void TESObjectSTAT_Clone3D(Cls_140346900* self, void* a2, void** a3)
{
    TESBoundObject_Clone3D(self);
    void* p = *a3;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn30)(void*);
        void* r = reinterpret_cast<Fn30>(vt[6])(p);
        if (r != nullptr) {
            void** vt2 = *reinterpret_cast<void***>(r);
            typedef void* (__fastcall *Fn220)(void*);
            void* r2 = reinterpret_cast<Fn220>(vt2[0x44])(r);
            if (r2 != nullptr) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r2) + 0x1c4) = self->f0dc;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r2) + 0x1c8) = self->f0e0;
            }
        }
    }
}
}   // namespace f4m_140346900

// @f4 0x140346960
// GetComponentsTESObjectSTAT   tesobjectstat.cpp:36
namespace f4m_140346970 {
// GetComponentsTESObjectSTAT  // src: PDB 1.10.155

struct BaseFormComponent {
    void* vtable;
};

struct TESForm : BaseFormComponent {
    void* sourceFiles;  // 0x08
};

BaseFormComponent* __fastcall GetComponentsTESObjectSTAT_f(TESForm* apForm, unsigned int auiType)
{
    if (auiType == 0x524C4643)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 23;
    }
    else if (auiType == 0x534D4D43)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 13;
    }
    else if (auiType == 0x53525043)
    {
        if (apForm != nullptr)
            return (BaseFormComponent*)apForm + 21;
    }
    return nullptr;
}
}   // namespace f4m_140346970

// @f4 0x1403469b0
// <lambda_4865bca178a5ffcadf827cd4aaaae7e5>::<lambda_4865bca178a5ffcadf827cd4aaaae7e5>   bsqueuedresourcecollection.h:216
namespace f4m_1403469c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_4865bca1_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403469c0

// @f4 0x1403469c0
// <lambda_4865bca178a5ffcadf827cd4aaaae7e5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403469d0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4865bca1_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403469d0

// @f4 0x140346a40
// <lambda_3d3fbd40c2733dd173ae664fdffba4bc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140346a50 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3d3fbd40_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140346a50

// @f4 0x140346ad0
// <lambda_27d86ce5318aafacf0ea00daa5de8b9c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140346ae0 {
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

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_27d86ce5_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140346ae0

// @f4 0x140346b20
// <lambda_27d86ce5318aafacf0ea00daa5de8b9c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140346b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_27d86ce5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140346b30

// @f4 0x140346ba0
// <lambda_cdbfddc7201725015d2263568eda1988>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140346bb0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_cdbfddc7_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140346bb0

// @f4 0x140346bc0
// <lambda_cdbfddc7201725015d2263568eda1988>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140346bd0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_cdbfddc7(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140346bd0

// @f4 0x140346c70
// ConcreteFormFactory<TESObjectSTAT,36>::ConcreteFormFactory<TESObjectSTAT,36>   tesform.h:206
namespace f4m_140346c80 {
class TESForm;
class TESObjectSTAT;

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
ConcreteFormFactory<TESObjectSTAT, 36>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(36, this);
}
}   // namespace f4m_140346c80

// @f4 0x140346d80
// ConcreteFormFactory<TESObjectSTAT,36>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140346d90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectSTAT;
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

ConcreteFormFactory<TESObjectSTAT, 36>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectSTAT, 36>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectSTAT, 36>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140346d90
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140346df0
// ConcreteObjectFormFactory<TESObjectSTAT,36,8,3>::`scalar deleting destructor'
namespace f4m_140346e00 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c7eaa8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESObjectSTAT; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESObjectSTAT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7eaa8;
    IFormFactory_UnregisterFormFactory(36);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140346e00

// @f4 0x140346e60
// TESObjectSTAT::`scalar deleting destructor'
namespace f4m_140346e70 {
// candidate for TESObjectSTAT_scalar_deleting_destructor (0x140346e70, 85 bytes) - TESObjectSTAT scalar deleting destructor

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void TESObjectSTAT_dtor(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void* TESObjectSTAT_scalar_deleting_destructor(void* self, int flags)
{
    TESObjectSTAT_dtor((__int64)self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
        MemoryManager_Deallocate((__int64)DAT_1438cc980, (__int64)self, 0);
    }
    return self;
}
}   // namespace f4m_140346e70

// @f4 0x140346ec0
// ConcreteFormFactory<TESObjectSTAT,36>::Create   tesform.h:210
namespace f4m_140346ed0 {
// ConcreteFormFactory_Create: ConcreteFormFactory<TESObjectSTAT, 0x24>, virtual function slot 1. Allocates
// a 0xe8-byte TESObjectSTAT from the pool and constructs it; null when the pool is exhausted.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned __int64 a_size, unsigned int a_alignment, bool a_aligned);

class TESObjectSTAT
{
public:
    unsigned char pad00[0xe8];
};

TESObjectSTAT* TESObjectSTAT_ctor(void* a_memory);

template <class T, int FORM_TYPE>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();

    T* ConcreteFormFactory_Create();
};

template <class T, int FORM_TYPE>
T* ConcreteFormFactory<T, FORM_TYPE>::ConcreteFormFactory_Create()
{
    if (DAT_1438cce00.state != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false);
    return memory ? TESObjectSTAT_ctor(memory) : 0;
}

template TESObjectSTAT* ConcreteFormFactory<TESObjectSTAT, 0x24>::ConcreteFormFactory_Create();
}   // namespace f4m_140346ed0

// @f4 0x140346f10
// ConcreteFormFactory<TESObjectSTAT,36>::GetFormID   tesform.h:219
namespace f4m_140346f20 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectSTAT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectSTATFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x24);
}
}   // namespace f4m_140346f20

// @f4 0x140346f20
// ConcreteFormFactory<TESObjectSTAT,36>::GetFormName   tesform.h:215
namespace f4m_140346f30 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140346f30

// @f4 0x140346f30
// ConcreteObjectFormFactory<TESObjectSTAT,36,8,3>::GetObjectCategory   tesform.h:235
namespace f4m_140346f40 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectSTAT factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectSTATFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140346f40

// @f4 0x140346f40
// ConcreteObjectFormFactory<TESObjectSTAT,36,8,3>::GetObjectName   tesform.h:233
namespace f4m_140346f50 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140346f50

// @f4 0x140346f50
// ConcreteObjectFormFactory<TESObjectSTAT,36,8,3>::GetObjectType   tesform.h:234
namespace f4m_140346f60 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectSTAT factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(8);
}
}   // namespace f4m_140346f60

// @f4 0x140346f60
// TESObjectSTAT::QLeafAmplitude   tesobjectstat.h:127
namespace f4m_140346f70 {
float TESObjectSTAT_QLeafAmplitude(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}
}   // namespace f4m_140346f70

// @f4 0x140346f70
// TESObjectSTAT::QLeafFrequency   tesobjectstat.h:129
namespace f4m_140346f80 {
struct Obj {
    char m_pad_0x0[0xe0];
    float m_value;
};

float TESObjectSTAT_QLeafFrequency(Obj* self) { return self->m_value; }
}   // namespace f4m_140346f80

// @f4 0x140346f80
// BSLeafAnimNode::SetFrequency   bsleafanimnode.h:52
namespace f4m_140346f90 {
void BSLeafAnimNode_SetFrequency(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1c8) = value;
}
}   // namespace f4m_140346f90

// @f4 0x140346f90
// BSLeafAnimNode::SetReferenceAmplitude   bsleafanimnode.h:48
namespace f4m_140346fa0 {
void BSLeafAnimNode_SetReferenceAmplitude(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1c4) = value;
}
}   // namespace f4m_140346fa0

// @f4 0x1429c6490
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c64a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c64a0

// @f4 0x1429c64a0
// `anonymous namespace'::`dynamic initializer for 'STATregister''   tesobjectstat.cpp:59
namespace f4m_1429c64b0 {
extern unsigned char DAT_1458e3d50[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTESObjectSTAT_f();

void init_STATregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3d50, 0x24, GetComponentsTESObjectSTAT_f);
}
}   // namespace f4m_1429c64b0

// @f4 0x1429c64c0
// `anonymous namespace'::`dynamic initializer for 'sStaticFactory''   tesobjectstat.cpp:56
namespace f4m_1429c64d0 {
extern void* sStaticFactory_f;
extern void* DAT_142c7eaf8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sStaticFactory();
int atexit_f(void (*apFunc)());

void init_sStaticFactory()
{
	IFormFactory_RegisterFormFactory(0x24, &sStaticFactory_f);
	sStaticFactory_f = DAT_142c7eaf8;
	atexit_f(destroy_sStaticFactory);
}
}   // namespace f4m_1429c64d0
