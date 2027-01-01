#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1404df730
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404df740 {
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
}   // namespace f4m_1404df740

// @f4 0x1404df780
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404df790 {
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

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404df790

// @f4 0x1404df7d0
// TESLoadScreen::TESLoadScreen   tesloadscreen.cpp:31
namespace f4m_1404df7e0 {
extern "C" void TESForm_ctor(void* self);
extern "C" void TESCondition_ctor(void* self);
extern "C" void BGSLocalizedString_ctor(void* self);
extern "C" void TESForm_SetInitialized(void* self, bool flag);
extern "C" void* DAT_142c977f8;

struct TESLoadScreen_1404df7e0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" TESLoadScreen_1404df7e0* TESLoadScreen_ctor(TESLoadScreen_1404df7e0* self)
{
    TESForm_ctor(self);
    self->vtable = &DAT_142c977f8;
    TESCondition_ctor(&self->unk20);
    self->unk28 = 0;
    BGSLocalizedString_ctor(&self->unk30);
    self->unk1a = 0x54;
    TESForm_SetInitialized(self, true);
    return self;
}
}   // namespace f4m_1404df7e0

// @f4 0x1404df820
// TESLoadScreen::~TESLoadScreen   tesloadscreen.cpp:41
namespace f4m_1404df830 {
struct Member20
{
	char data[0x10];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member30 k30;
};
extern void* DAT_142c977f8[];
void TESLoadScreen_ClearData(Object* apThis);
void BSFixedStringCS_dtor(void* apThis);
void TESCondition_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void TESLoadScreen_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c977f8;
	TESLoadScreen_ClearData(apThis);
	BSFixedStringCS_dtor(&apThis->k30);
	TESCondition_dtor(&apThis->k20);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1404df830

// @f4 0x1404df860
// TESLoadScreen::InitializeData   tesloadscreen.cpp:47
namespace f4m_1404df870 {
// Does nothing (an empty override or callback).
void TESLoadScreen_InitializeData()
{
}
}   // namespace f4m_1404df870

// @f4 0x1404df870
// TESLoadScreen::ClearData   tesloadscreen.cpp:52
namespace f4m_1404df880 {
// Teardown: resets the member at +0x20, shuts down and frees the owned object at +0x28, then runs the base teardown.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Inner1404df880 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void Shutdown();
};

struct Owned1404df880 {
    uint8_t unk00[0x10];
    Inner1404df880 inner;
};

struct Owner1404df880 {
    uint8_t unk00[0x20];
    uint8_t member20[8];
    Owned1404df880* owned;
};

void TESCondition_ClearAllConditionItems(void* member);
void TESModel_dtor(Inner1404df880* inner);   // the inner object's destructor
void TESForm_ClearData(Owner1404df880* owner);   // base teardown

void TESLoadScreen_ClearData(Owner1404df880* owner)
{
    TESCondition_ClearAllConditionItems(owner->member20);
    if (owner->owned) {
        owner->owned->inner.Shutdown();
        Owned1404df880* owned = owner->owned;
        if (owned) {
            TESModel_dtor(&owned->inner);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, owned, false);
        }
        owner->owned = 0;
    }
    TESForm_ClearData(owner);
}
}   // namespace f4m_1404df880

// @f4 0x1404df900
// TESLoadScreen::Load   tesloadscreen.cpp:74
namespace f4m_1404df910 {
// Loads a form record whose optional extra block (model, ranges, limits) is
// created on first use by the chunks that fill it.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

struct ExtraModel
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void SetModel(void* model);      // +0x40
    uint64_t unk08[5];
};

struct ExtraRange
{
    int16_t minValue;
    int16_t maxValue;
};

struct FormExtra
{
    uint64_t   linkedID;         // +0x00
    ExtraRange range;            // +0x08
    uint32_t   unk0c;
    ExtraModel model;            // +0x10
    uint64_t   targetID;         // +0x40
    float      lower;            // +0x48
    float      upper;            // +0x4c
};

void TESModel_ctor(ExtraModel* model);

class AVFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};


class ExtraForm : public AVFormPart
{
public:
    bool TESLoadScreen_Load(TESFile* file);

    uint8_t    conditions[8];    // +0x20
    FormExtra* extra;            // +0x28
    uint8_t    keywords[0x10];   // +0x30
};

void       TESForm_LoadForm(ExtraForm* form, TESFile* file);
void       TESForm_SetInitialized(ExtraForm* form, uint32_t value);
int32_t    TESFile_GetTESChunk(TESFile* file);
bool       TESFile_NextChunk(TESFile* file);
bool       TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void       MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void       MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void       BGSLocalizedString_LoadChunk(void* list, TESFile* file);
void       TESCondition_Load(void* conditions, TESFile* file);
void*      AllocateDefaultAlignedBytes(uint64_t size);
FormExtra* TESLoadScreen_LoadNIFData_ctor(void* mem);
void       TESFile_GetChunkData_2(TESFile* file, void* model);
void       TESForm_LoadVMData(ExtraForm* form, TESFile* file);
void       Template_Items_Load(void* objectTemplate, TESFile* file);
void       TESForm_LoadSoundTagComponent(ExtraForm* form, TESFile* file);
void       MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t  pfilename;

bool ExtraForm::TESLoadScreen_Load(TESFile* file)
{
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 0x43534544:
            BGSLocalizedString_LoadChunk(keywords, file);
            break;
        case 0x41445443:
            TESCondition_Load(conditions, file);
            break;
        case 0x32444f4d:
            if (file->chunkSize != 0) {
                if (!extra) {
                    void* mem = AllocateDefaultAlignedBytes(0x50);
                    extra = mem ? TESLoadScreen_LoadNIFData_ctor(mem) : 0;
                }
                TESFile_GetChunkData_2(file, &pfilename);
                extra->model.SetModel(&pfilename);
            }
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    Template_Items_Load(objectTemplate, file);
            }
            break;
        case 0x4d414e4e:
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                if (!extra) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    void* mem = DAT_1438cc980.Allocate(0x50, 0, false);
                    extra = mem ? TESLoadScreen_LoadNIFData_ctor(mem) : 0;
                }
                extra->linkedID = value;
            }
            break;
        case 0x4d414e4f:
            if (!extra) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    void* mem = DAT_1438cc980.Allocate(0x50, 0, false);
                    extra = mem ? TESLoadScreen_LoadNIFData_ctor(mem) : 0;
                }
            TESFile_GetChunkData(file, &extra->range, 4);
            break;
        case 0x4d414e54:
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                if (!extra) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    void* mem = DAT_1438cc980.Allocate(0x50, 0, false);
                    extra = mem ? TESLoadScreen_LoadNIFData_ctor(mem) : 0;
                }
                extra->targetID = value;
            }
            break;
        case 0x4d414e5a:
            if (!extra) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                FormExtra* created = (FormExtra*)DAT_1438cc980.Allocate(0x50, 0, false);
                if (created) {
                    created->linkedID = 0;
                    TESModel_ctor(&created->model);
                    created->targetID = 0;
                    created->range.minValue = -180;
                    created->range.maxValue = 180;
                    created->lower = -1.0f;
                    created->upper = 1.0f;
                } else {
                    created = 0;
                }
                extra = created;
            }
            TESFile_GetChunkData(file, &extra->lower, 8);
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_1404df910

// @f4 0x1404dfdc0
// TESLoadScreen::InitItemImpl   tesloadscreen.cpp:175
namespace f4m_1404dfdd0 {
// src: PC_PDB_2019 0x1404dfdd0
// virtual void TESLoadScreen::InitItemImpl() (Shared/TESForms/Gameplay/TESLoadScreen.cpp): resolves the loading
// screen's conditions and its NIF object and transform form IDs; a missing object drops the NIF data.

extern char DAT_1438cc980[];          // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;    // MemoryManager singleton init state

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESFile;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex) const;
    bool GetInitialized() const { return (iFormFlags >> 3) & 1; }   // reasoned name
    void SetInitialized(bool abInitialized);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aiFormID);

    void* SourceFiles;                // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

class TESBoundObject : public TESForm
{
};

class BGSTransform : public TESForm
{
};

// src: PC_PDB_2019 (TESCondition, reduced)
class TESCondition
{
public:
    void InitItem(TESForm* apOwner);

    void* pHead;   // 00
};

// src: PC_PDB_2019 (TESModel, reduced)
class TESModel
{
public:
    virtual ~TESModel();

    void* pModel;          // 08
    void* pTextures;       // 10
    void* pAddons;         // 18
    void* pFaceGenFlags;   // 20
    void* pModelFlags;     // 28
};

// src: PC_PDB_2019 (TESLoadScreen)
class TESLoadScreen : public TESForm
{
public:
    struct LoadNIFData
    {
        static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

        union
        {
            TESBoundObject* pObject;      // 00
            unsigned int iObjectID;       // 00, while loading
        };
        void* pCameraData;                // 08
        TESModel Model;                   // 10
        union
        {
            BGSTransform* pTransform;     // 40
            unsigned int iTransformID;    // 40, while loading
        };
    };

    virtual void InitItemImpl();

    TESCondition Conditions;      // 20
    LoadNIFData* pLoadNIFData;    // 28
};

void TESLoadScreen::InitItemImpl()
{
    if (GetInitialized())
        return;

    Conditions.InitItem(this);
    if (pLoadNIFData) {
        unsigned int uitempint = 0;
        LoadNIFData* pData = pLoadNIFData;
        uitempint = pData->iObjectID;
        if (uitempint) {
            AddCompileIndex(uitempint, GetFile(-1));
            pData->pObject = dynamic_cast<TESBoundObject*>(GetFormByNumericID(uitempint));
            if (!pData->pObject) {
                delete pLoadNIFData;
                pLoadNIFData = 0;
            }
        }
        pData = pLoadNIFData;
        if (pData) {
            uitempint = pData->iTransformID;
            if (uitempint) {
                AddCompileIndex(uitempint, GetFile(-1));
                pData->pTransform = dynamic_cast<BGSTransform*>(GetFormByNumericID(uitempint));
            }
        }
    }
    SetInitialized(true);
}
}   // namespace f4m_1404dfdd0

// @f4 0x1404dff30
// TESLoadScreen::CanDisplay   tesloadscreen.cpp:219
namespace f4m_1404dff40 {
extern unsigned __int64 pPlayer;
void TESCondition_IsTrue(unsigned __int64, unsigned __int64, unsigned __int64);

void TESLoadScreen_CanDisplay(unsigned __int64 auiArg0)
{
	TESCondition_IsTrue(auiArg0 + 0x20, pPlayer, pPlayer);
}
}   // namespace f4m_1404dff40

// @f4 0x1404dff50
// TESLoadScreen::IsDefaultLoadScreen   tesloadscreen.cpp:226
namespace f4m_1404dff60 {
struct Object_1404dff60
{
    bool TESLoadScreen_IsDefaultLoadScreen() const;

    uint8_t unk00[0x20];
    void* value; // 0x20
};

// Compares the field with zero.
bool Object_1404dff60::TESLoadScreen_IsDefaultLoadScreen() const
{
    return value == NULL;
}
}   // namespace f4m_1404dff60

// @f4 0x1404dff60
// TESLoadScreen::GetLoadNIF   tesloadscreen.cpp:234
namespace f4m_1404dff70 {
// src: reasoned — locates the shared component of the two supported form types.
void *GetSupportedNestedFormComponent(const void *object) {
  void **holder = *reinterpret_cast<void **const *>(
      static_cast<const uint8_t *>(object) + 0x28);
  if (holder && *holder) {
    uint8_t *form = static_cast<uint8_t *>(*holder);
    if (form[0x1A] == 36)
      return form + 0x68;
    if (form[0x1A] == 37)
      return form + 0x68;
  }
  return 0;
}
}   // namespace f4m_1404dff70

// @f4 0x1404dff90
// TESLoadScreen::GetLoadingText   tesloadscreen.cpp:212
namespace f4m_1404dffa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BGSLocalizedString_QString(void*);

void TESLoadScreen_GetLoadingText(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m30);
}
}   // namespace f4m_1404dffa0

// @f4 0x1404dffa0
// <lambda_1daff324a766886f7e6252c11f5f8c4c>::<lambda_1daff324a766886f7e6252c11f5f8c4c>   bsqueuedresourcecollection.h:216
namespace f4m_1404dffb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_1daff324_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404dffb0

// @f4 0x1404dffb0
// <lambda_1daff324a766886f7e6252c11f5f8c4c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404dffc0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1daff324_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404dffc0

// @f4 0x1404e0030
// <lambda_3009f38ca4a9173d2e3fd792b0645f9e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404e0040 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3009f38c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404e0040

// @f4 0x1404e00c0
// <lambda_f6caae381923f7079c3f7021b28e67aa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404e00d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f6caae38_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404e00d0

// @f4 0x1404e00e0
// <lambda_f6caae381923f7079c3f7021b28e67aa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404e00f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f6caae38(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404e00f0

// @f4 0x1404e0130
// <lambda_10e2142bff2772392fe607f91bceb436>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404e0140 {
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

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_10e2142b_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404e0140

// @f4 0x1404e0180
// <lambda_10e2142bff2772392fe607f91bceb436>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404e0190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_10e2142b(ManagedObject* const& object)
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
}   // namespace f4m_1404e0190

// @f4 0x1404e0210
// ConcreteFormFactory<TESLoadScreen,84>::ConcreteFormFactory<TESLoadScreen,84>   tesform.h:206
namespace f4m_1404e0220 {
class TESForm;
class TESLoadScreen;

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
ConcreteFormFactory<TESLoadScreen, 84>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(84, this);
}
}   // namespace f4m_1404e0220

// @f4 0x1404e0280
// TESLoadScreen::LoadNIFData::LoadNIFData   tesloadscreen.h:120
namespace f4m_1404e0290 {
struct Member10
{
	char data[0x30];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};
void TESModel_ctor(void* apThis);

Object* TESLoadScreen_LoadNIFData_ctor(Object* apThis)
{
	apThis->u0 = 0;
	TESModel_ctor(&apThis->k10);
	apThis->u40 = 0;
	apThis->u8 = 0xb4ff4c;
	apThis->u48 = 0xbf800000;
	apThis->u4c = 0x3f800000;
	return apThis;
}
}   // namespace f4m_1404e0290

// @f4 0x1404e02c0
// ConcreteFormFactory<TESLoadScreen,84>::~ConcreteFormFactory<TESLoadScreen,84>   tesform.h:207
namespace f4m_1404e02d0 {
class TESForm;
class TESLoadScreen;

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
ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(84);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404e02d0

// @f4 0x1404e0330
// ConcreteFormFactory<TESLoadScreen,84>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404e0340 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLoadScreen;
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

ConcreteFormFactory<TESLoadScreen, 84>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLoadScreen, 84>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e0340
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e03a0
// ConcreteObjectFormFactory<TESLoadScreen,84,26,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404e03b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLoadScreen;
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

ConcreteFormFactory<TESLoadScreen, 84>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLoadScreen, 84>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404e03b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e0410
// TESLoadScreen::LoadNIFData::`scalar deleting destructor'
namespace f4m_1404e0420 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct OwnedState
{
    void* storage;
};

void TESModel_dtor(OwnedState* state);

struct StateOwner
{
    void* vtable;
    void* owner;
    OwnedState state;

    StateOwner* TESLoadScreen_LoadNIFData_scalar_deleting_destructor(unsigned deletionFlags);
};

StateOwner* StateOwner::TESLoadScreen_LoadNIFData_scalar_deleting_destructor(unsigned deletionFlags)
{
    TESModel_dtor(&state);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404e0420

// @f4 0x1404e0470
// TESLoadScreen::`scalar deleting destructor'
namespace f4m_1404e0480 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x10];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member30 k30;
};
extern void* DAT_142c977f8[];
void TESLoadScreen_ClearData(Object* apThis);
void BSFixedStringCS_dtor(void* apThis);
void TESCondition_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

Object* TESLoadScreen_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c977f8;
	TESLoadScreen_ClearData(apThis);
	BSFixedStringCS_dtor(&apThis->k30);
	TESCondition_dtor(&apThis->k20);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1404e0480

// @f4 0x1404e04f0
// ConcreteFormFactory<TESLoadScreen,84>::Create   tesform.h:210
namespace f4m_1404e0500 {
struct Result1;

struct Member20_Result1
{
	char data[0x8];
};

struct Member30_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20_Result1 k20;
	unsigned __int64 u28;
	Member30_Result1 k30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c977f8[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void TESCondition_ctor(void*);
void BGSLocalizedString_ctor(void*);
void TESForm_SetInitialized(Result1*, unsigned char);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = DAT_142c977f8;
	TESCondition_ctor(&r1->k20);
	r1->u28 = 0;
	BGSLocalizedString_ctor(&r1->k30);
	r1->u1a = 0x54;
	TESForm_SetInitialized(r1, 1);
	return r1;
	}
	return r1;
}
}   // namespace f4m_1404e0500

// @f4 0x1404e0580
// ConcreteFormFactory<TESLoadScreen,84>::GetFormID   tesform.h:219
namespace f4m_1404e0590 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLoadScreen factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLoadScreenFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x54);
}
}   // namespace f4m_1404e0590

// @f4 0x1404e0590
// ConcreteFormFactory<TESLoadScreen,84>::GetFormName   tesform.h:215
namespace f4m_1404e05a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e05a0

// @f4 0x1404e05a0
// ConcreteObjectFormFactory<TESLoadScreen,84,26,4>::GetObjectCategory   tesform.h:235
namespace f4m_1404e05b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLoadScreen factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLoadScreenFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404e05b0

// @f4 0x1404e05b0
// ConcreteObjectFormFactory<TESLoadScreen,84,26,4>::GetObjectName   tesform.h:233
namespace f4m_1404e05c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404e05c0

// @f4 0x1404e05c0
// ConcreteObjectFormFactory<TESLoadScreen,84,26,4>::GetObjectType   tesform.h:234
namespace f4m_1404e05d0 {
class TESLoadScreen;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 26;
}
}   // namespace f4m_1404e05d0

// @f4 0x1429d1350
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d1360 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d1360

// @f4 0x1429d1370
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d1380 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d1380

// @f4 0x1429d1390
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d13a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d13a0

// @f4 0x1429d13a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d13b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d13b0

// @f4 0x1429d13c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d13d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d13d0

// @f4 0x1429d13e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d13f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d13f0

// @f4 0x1429d1400
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d1410 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d1410

// @f4 0x1429d1420
// `anonymous namespace'::`dynamic initializer for 'sLoadScreenFactory''   tesloadscreen.cpp:26
namespace f4m_1429d1430 {
extern void* sLoadScreenFactory_f;
extern void* DAT_142c97aa8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLoadScreenFactory();
int atexit_f(void (*apFunc)());

void init_sLoadScreenFactory()
{
	IFormFactory_RegisterFormFactory(0x54, &sLoadScreenFactory_f);
	sLoadScreenFactory_f = DAT_142c97aa8;
	atexit_f(destroy_sLoadScreenFactory);
}
}   // namespace f4m_1429d1430

// @f4 0x1429d1450
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d1460 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d9e24;
extern "C" float DAT_1459d9e28;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d9e24 = v;
    DAT_1459d9e28 = v;
}
}   // namespace f4m_1429d1460

// @f4 0x1429d1480
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d1490 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d9e14;
extern "C" float DAT_1459d9e18;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d9e14 = v;
    DAT_1459d9e18 = v;
}
}   // namespace f4m_1429d1490

// @f4 0x142b6c3b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6c3c0 {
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
void DestroyNiPtrArray_142b6c3c0() {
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
}   // namespace f4m_142b6c3c0
