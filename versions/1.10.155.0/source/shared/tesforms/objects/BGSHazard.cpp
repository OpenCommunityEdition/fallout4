#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1402ee360
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1402ee370 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402ee370

// @f4 0x1402ee380
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1402ee390 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1402ee390

// @f4 0x1402ee3c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1402ee3d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402ee3d0

// @f4 0x1402ee3d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402ee3e0 {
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
}   // namespace f4m_1402ee3e0

// @f4 0x1402ee420
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402ee430 {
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
}   // namespace f4m_1402ee430

// @f4 0x1402ee490
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1402ee4a0 {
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
}   // namespace f4m_1402ee4a0

// @f4 0x1402ee4f0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1402ee500 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1402ee500

// @f4 0x1402ee570
// BGSHazardData::LoadFrom   bgshazard.cpp:283
namespace f4m_1402ee580 {
namespace packed_record {
struct Reader {
    uintptr_t unknown00;
    uintptr_t unknown08;
    const uint8_t* cursor;

    void ReadWord(void* value) {
        uint8_t* output = static_cast<uint8_t*>(value);
        for (unsigned i = 0; i < sizeof(uint32_t); ++i) {
            *output++ = *cursor;
            ++cursor;
        }
    }
};

struct Record {
    uint32_t leading[6];
    uint64_t widened[4];
    uint32_t trailing[3];
};
}

// src: six leading words, four widened words and three trailing words in the stream.
void ReadMixedWidthRecord(packed_record::Record* output, packed_record::Reader* reader) {
    uint32_t first = 0;
    uint32_t second = 0;
    uint32_t third = 0;
    uint32_t fourth = 0;

    reader->ReadWord(&output->leading[0]);
    reader->ReadWord(&output->leading[1]);
    reader->ReadWord(&output->leading[2]);
    reader->ReadWord(&output->leading[3]);
    reader->ReadWord(&output->leading[4]);
    reader->ReadWord(&output->leading[5]);
    reader->ReadWord(&first);
    reader->ReadWord(&second);
    reader->ReadWord(&third);
    reader->ReadWord(&fourth);
    reader->ReadWord(&output->trailing[0]);
    reader->ReadWord(&output->trailing[1]);
    reader->ReadWord(&output->trailing[2]);

    output->widened[0] = first;
    output->widened[1] = second;
    output->widened[2] = third;
    output->widened[3] = fourth;
}
}   // namespace f4m_1402ee580

// @f4 0x1402ee8b0
// BGSHazard::BGSHazard   bgshazard.cpp:108
namespace f4m_1402ee8c0 {
extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c6fd58[];
extern unsigned char DAT_142c70668[];
extern unsigned char DAT_142c709a8[];
extern unsigned char DAT_142c709f8[];
extern unsigned char DAT_142c70a58[];
extern unsigned char DAT_142c70aa8[];
extern float DAT_1436e1ad0;

void TESImageSpaceModifiableForm_ctor(void*);
void TESModel_ctor(void*);
void BGSLocalizedString_ctor(void*);
void TESBoundObject_ctor(void*);

void* BGSHazard_ctor(void* rsi)
{
    TESBoundObject_ctor(rsi);
    *(void**)((uint8_t*)rsi + 0x68) = (void*)DAT_142c4c1b8;
    BGSLocalizedString_ctor((uint8_t*)rsi + 0x70);
    TESModel_ctor((uint8_t*)rsi + 0x78);
    *(void**)((uint8_t*)rsi + 0xa8) = (void*)DAT_142c6fd58;
    TESImageSpaceModifiableForm_ctor((uint8_t*)rsi + 0xb0);
    *(void**)rsi = (void*)DAT_142c70668;
    *(void**)((uint8_t*)rsi + 0x68) = (void*)DAT_142c709a8;
    *(void**)((uint8_t*)rsi + 0x78) = (void*)DAT_142c709f8;
    *(void**)((uint8_t*)rsi + 0xa8) = (void*)DAT_142c70a58;
    *(void**)((uint8_t*)rsi + 0xb0) = (void*)DAT_142c70aa8;
    uint64_t rax = 0;
    (&*(uint64_t*)((uint8_t*)rsi + 0xd0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xd8))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xe0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xe8))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xf0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xf8))[0] = rax;
    *(uint32_t*)((uint8_t*)rsi + 0x100) = 0;
    (&*(uint8_t*)((uint8_t*)rsi + 0x1a))[0] = 0x34;
    *(uint64_t*)((uint8_t*)rsi + 0xc0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xc8) = rax;
    float xmm0 = DAT_1436e1ad0;
    *(uint64_t*)((uint8_t*)rsi + 0xfc) = rax;
    *(uint32_t*)((uint8_t*)rsi + 0xf8) = 0;
    (&*(float*)((uint8_t*)rsi + 0xd0))[0] = xmm0;
    *(uint32_t*)((uint8_t*)rsi + 0xd4) = 0;
    *(uint64_t*)((uint8_t*)rsi + 0xd8) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xe0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xf0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xe8) = rax;
    return rsi;
}
}   // namespace f4m_1402ee8c0

// @f4 0x1402ee9e0
// BGSHazard::~BGSHazard   bgshazard.cpp:115
namespace f4m_1402ee9f0 {
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    const char* pString;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
    virtual void InitializeDataComponent();
};

class TESForm
{
public:
    virtual ~TESForm() throw();
    char pad[0x60];
};

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject() throw();
};

class TESFullName : public BaseFormComponent
{
public:

    BSFixedStringCS fullName;
};

class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel() throw();
    char pad[0x30 - 8];
};

class BGSPreloadable : public BaseFormComponent
{
public:
    virtual ~BGSPreloadable() throw() {}
};

class TESImageSpaceModifiableForm : public BaseFormComponent
{
public:
    virtual ~TESImageSpaceModifiableForm() throw() {}
};

class BGSHazard : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable, public TESImageSpaceModifiableForm
{
public:
    virtual ~BGSHazard() throw();
    char data[0xc0 - 0xb8 + 0x48];
};

// src: PC_PDB_2019 0x1402ee9f0
BGSHazard::~BGSHazard() throw()
{
}
}   // namespace f4m_1402ee9f0

// @f4 0x1402eea50
// BGSHazard::GetData   bgshazard.cpp:121
namespace f4m_1402eea60 {
struct Obj { char m_pad[1]; };
Obj* BGSHazard_GetData(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_1402eea60

// @f4 0x1402eea60
// BGSHazard::InitializeData   bgshazard.cpp:127
namespace f4m_1402eea70 {
// Sets a hazard form's data to its defaults: everything zero except the target interval.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; BGSHazardData after CommonLibF4 TESBoundObjects.h.
class MagicItem;
class TESObjectLIGH;
class BGSImpactDataSet;
class BGSSoundDescriptorForm;

extern float DAT_1436e1ad0;              // the default target interval

struct BGSHazardData
{
    uint32_t limit;
    float radius;
    float lifetime;
    float imageSpaceRadius;
    float targetInterval;
    uint32_t flags;
    MagicItem* spell;
    TESObjectLIGH* light;
    BGSImpactDataSet* impactDataSet;
    BGSSoundDescriptorForm* sound;
    float fullEffectRadius;
    float taperWeight;
    float taperCurve;
};

// src: RTTI (BGSHazard)
class BGSHazard
{
public:
    void BGSHazard_InitializeData();

    unsigned char unknown000[0xC0];
    BGSHazardData data;
};

void BGSHazard::BGSHazard_InitializeData()
{
    data.limit = 0;
    data.radius = 0.0f;
    data.lifetime = 0.0f;
    data.imageSpaceRadius = 0.0f;
    data.targetInterval = DAT_1436e1ad0;
    data.taperWeight = 0.0f;
    data.taperCurve = 0.0f;
    data.fullEffectRadius = 0.0f;
    data.flags = 0;
    data.spell = 0;
    data.light = 0;
    data.sound = 0;
    data.impactDataSet = 0;
}
}   // namespace f4m_1402eea70

// @f4 0x1402eeac0
// BGSHazard::Load   bgshazard.cpp:168
namespace f4m_1402eead0 {
// BGSHazard::Load  // src: PDB 1.10.155

// Cell's temporary loading data, stored in thread-local storage.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// src: PDB 1.10.155
struct TESFile
{
    char reserved00[0x2b8];
    uint32_t m_actualChunkSize; // +0x2b8
};

// src: PDB 1.10.155
struct TESFullName
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct TESModel
{
    char reserved00[0x40];
};

// src: PDB 1.10.155
struct BGSHazardData
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct BGSModTemplateItems
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct AutoScrapBuffer
{
    char* pPtr; // +0
};

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// BGSHazard vtable order  // src: PDB 1.10.155
struct BGSHazard
{
    virtual void v00() = 0; // +0x000
    virtual void v01() = 0; // +0x008
    virtual void v02() = 0; // +0x010
    virtual void v03() = 0; // +0x018
    virtual void v04() = 0; // +0x020
    virtual void v05() = 0; // +0x028
    virtual void v06() = 0; // +0x030
    virtual void v07() = 0; // +0x038
    virtual void ClearData() = 0; // +0x040 slot 8
    virtual void v09() = 0; // +0x048
    virtual void v10() = 0; // +0x050
    virtual void v11() = 0; // +0x058
    virtual void v12() = 0; // +0x060
    virtual void v13() = 0; // +0x068
    virtual void v14() = 0; // +0x070
    virtual void v15() = 0; // +0x078
    virtual void v16() = 0; // +0x080
    virtual void v17() = 0; // +0x088
    virtual void v18() = 0; // +0x090
    virtual void v19() = 0; // +0x098
    virtual void v20() = 0; // +0x0a0
    virtual void v21() = 0; // +0x0a8
    virtual void v22() = 0; // +0x0b0
    virtual void v23() = 0; // +0x0b8
    virtual void v24() = 0; // +0x0c0
    virtual void v25() = 0; // +0x0c8
    virtual void v26() = 0; // +0x0d0
    virtual void v27() = 0; // +0x0d8
    virtual void v28() = 0; // +0x0e0
    virtual void v29() = 0; // +0x0e8
    virtual void v30() = 0; // +0x0f0
    virtual void v31() = 0; // +0x0f8
    virtual void v32() = 0; // +0x100
    virtual void v33() = 0; // +0x108
    virtual void v34() = 0; // +0x110
    virtual void v35() = 0; // +0x118
    virtual void v36() = 0; // +0x120
    virtual void v37() = 0; // +0x128
    virtual void v38() = 0; // +0x130
    virtual void v39() = 0; // +0x138
    virtual void v40() = 0; // +0x140
    virtual void v41() = 0; // +0x148
    virtual void v42() = 0; // +0x150
    virtual void LoadObjectBound(TESFile* file) = 0; // +0x158 slot 43
    virtual void v44() = 0; // +0x160
    virtual void LoadPreviewTransform(TESFile* file) = 0; // +0x168 slot 45
    virtual void v46() = 0; // +0x170
    virtual void v47() = 0; // +0x178
    virtual void v48() = 0; // +0x180
    virtual void v49() = 0; // +0x188
    virtual void v50() = 0; // +0x190
    virtual void v51() = 0; // +0x198
    virtual void v52() = 0; // +0x1a0
    virtual void v53() = 0; // +0x1a8
    virtual void v54() = 0; // +0x1b0
    virtual void v55() = 0; // +0x1b8
    virtual void v56() = 0; // +0x1c0
    virtual void v57() = 0; // +0x1c8
    virtual void v58() = 0; // +0x1d0
    virtual void SetFormEditorID(const char* text) = 0; // +0x1d8 slot 59
    virtual void v60() = 0; // +0x1e0
    virtual void v61() = 0; // +0x1e8
    virtual void v62() = 0; // +0x1f0
    virtual void v63() = 0; // +0x1f8
    virtual void v64() = 0; // +0x200
    virtual void v65() = 0; // +0x208
    virtual void v66() = 0; // +0x210
    virtual void v67() = 0; // +0x218
    virtual BGSModTemplateItems* GetObjectTemplate() = 0; // +0x220 slot 68

    char reserved08[0x60]; // +0x008
    TESFullName fullName; // +0x068
    TESModel model; // +0x078
    void* pFormImageSpaceModifying; // +0x0b8
    BGSHazardData Data; // +0x0c0
};

// src: PDB 1.10.155
unsigned char TESFile_GetTESForm(TESFile* file);
void TESForm_LoadForm(BGSHazard* self, TESFile* file);
void TESForm_SetInitialized(BGSHazard* self, bool initialized);
int TESFile_GetTESChunk(TESFile* file);
bool TESFile_NextChunk(TESFile* file);
void TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void TESForm_LoadVMData(BGSHazard* self, TESFile* file);
void TESForm_LoadSoundTagComponent(BGSHazard* self, TESFile* file);
void TESFullName_LoadFullNameChunk(TESFullName* name, TESFile* file);
void TESModel_LoadModelChunk(TESModel* model, TESFile* file);
void TESFile_GetChunkDataStructStream(TESFile* file, BGSHazardData* data);
void MemoryManager_AutoScrapBuffer_ctor(AutoScrapBuffer* buffer, uint32_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void Template_Items_Load(BGSModTemplateItems* items, TESFile* file);

char BGSHazard_Load(BGSHazard* self, TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x34)
        return 0;

    self->ClearData();
    TESForm_LoadForm(self, apFile);
    TESForm_SetInitialized(self, false);

    int chunk = TESFile_GetTESChunk(apFile);
    if (chunk != 0)
    {
    for (;;)
    {
        switch (chunk)
        {
        case 0x44414d56: // VMData
            TESForm_LoadVMData(self, apFile);
            break;

        case 0x44494445: // EDID
        {
            AutoScrapBuffer buffer;
            AllocationTagScope scope(0x62);

            MemoryManager_AutoScrapBuffer_ctor(&buffer, apFile->m_actualChunkSize, 8);
            char* text = buffer.pPtr;
            TESFile_GetChunkData(apFile, text, apFile->m_actualChunkSize);
            self->SetFormEditorID(text);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
            etMemContextS = scope.saved;
            break;
        }

        case 0x444e424f: // OBND
            self->LoadObjectBound(apFile);
            break;

        case 0x4554424f: // template
        case 0x4c4d424f: // template
        case 0x544c424f: // template
        {
            BGSModTemplateItems* items = self->GetObjectTemplate();
            if (items != nullptr)
                Template_Items_Load(items, apFile);
            break;
        }

        case 0x4c444f4d: // model
        case 0x54444f4d: // model
            TESModel_LoadModelChunk(&self->model, apFile);
            break;

        case 0x4c4c5546: // FULL
            TESFullName_LoadFullNameChunk(&self->fullName, apFile);
            break;

        case 0x4d414e44: // DNAM
            TESFile_GetChunkDataStructStream(apFile, &self->Data);
            break;

        case 0x4d414e4d: // IMPS
        {
            uint32_t imageModifier = 0;
            TESFile_GetChunkData(apFile, &imageModifier, 4);
            self->pFormImageSpaceModifying = (void*)(uint64_t)imageModifier;
            break;
        }

        case 0x4e525450: // preview transform
            self->LoadPreviewTransform(apFile);
            break;

        case 0x50435453: // SCTP
            TESForm_LoadSoundTagComponent(self, apFile);
            break;

        default:
            break;
        }

        if (TESFile_NextChunk(apFile))
        {
            chunk = TESFile_GetTESChunk(apFile);
            if (chunk != 0)
                continue;
        }
        break;
    }
    }
    return 1;
}
}   // namespace f4m_1402eead0

// @f4 0x1402eed30
// BGSHazard::InitItemImpl   bgshazard.cpp:133
namespace f4m_1402eed40 {
class TESForm{public:virtual ~TESForm();unsigned f8,fc,flags,f14;bool IsDeleted()const{return (flags>>3)&1;}void* TESForm_GetFile(int);void TESForm_SetInitialized(bool);};
class TESObjectLIGH:public TESForm{};class MagicItem:public TESForm{};class BGSImpactDataSet:public TESForm{};
void TESForm_AddCompileIndex(unsigned&,void*);TESForm* TESForm_GetFormByNumericID(unsigned);void* BGSAudio_GetSoundDescriptor(unsigned);
class Object:public TESForm{public:
void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;MagicItem* d8;TESObjectLIGH* e0;BGSImpactDataSet* e8;void* f0;void BGSHazard_InitItemImpl();};
void Object::BGSHazard_InitItemImpl(){if(IsDeleted())return;unsigned id;id=(unsigned)(size_t)e0;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));e0=dynamic_cast<TESObjectLIGH*>(TESForm_GetFormByNumericID(id));}id=(unsigned)(size_t)f0;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));f0=BGSAudio_GetSoundDescriptor(id);}id=(unsigned)(size_t)d8;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));d8=dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(id));}id=(unsigned)(size_t)e8;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));e8=dynamic_cast<BGSImpactDataSet*>(TESForm_GetFormByNumericID(id));}TESForm_SetInitialized(true);}
}   // namespace f4m_1402eed40

// @f4 0x1402eeec0
// BGSHazard::GetDecalTextureSet   bgshazard.cpp:256
namespace f4m_1402eeed0 {
uint64_t BGSImpactDataSet_GetImpactData(uint64_t);

uint64_t BGSHazard_GetDecalTextureSet(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BGSImpactDataSet_GetImpactData(value1);
        if (!(callResult1 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x68);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1402eeed0

// @f4 0x1402eef10
// BGSHazard::TestHavokLayer   bgshazard.cpp:233
namespace f4m_1402eef20 {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void BGSDebris_TestHavokLayer(void* self);

extern "C" void BGSHazard_TestHavokLayer(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (BSFixedString_QLength(p + 0x80)) {
        void** obj = reinterpret_cast<void**>(p + 0x78);
        void** vtable = reinterpret_cast<void**>(*obj);
        typedef void* (__fastcall *VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(vtable[7])(obj);
        BGSDebris_TestHavokLayer(result);
    }
}
}   // namespace f4m_1402eef20

// @f4 0x1402eef50
// BGSHazard::QueueModelsImpl   bgshazard.cpp:224
namespace f4m_1402eef60 {
struct Primary_1402eef60 {
    virtual void unk00();
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
};

struct Secondary_1402eef60 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* arg, uint32_t flags, void* data, void* extra);
};

struct Handler_1402eef60 : Primary_1402eef60, Secondary_1402eef60 {
};

struct Owner_1402eef60 {
    uint8_t unk00[0x40];
    Handler_1402eef60* handler;   
};

struct Context_1402eef60 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

int BSFixedString_QLength(void* object);
int TES_GetLODMult(void* object);
void* BSAutoQueuedResourceCollection_op_arrow(void* object);
void TESModelDB_TESQueuedHandles_AddRequest(void* target, void* arg, Context_1402eef60* context);

void BGSHazard_QueueModelsImpl(uint8_t* self, void* data, uint32_t flags, void* extra)
{
    if (BSFixedString_QLength(self - 0x28)) {
        uint8_t* base = self - 0xa8;
        void* target;
        if (base != 0)
            target = self - 0x30;
        else
            target = 0;

        int value = TES_GetLODMult(base);

        Context_1402eef60 context;
        context.unk00 = value;
        context.unk04 = 0;
        context.unk08 = (uint8_t)((context.unk08 & 0xfd) | 0x3d);

        void* holder = BSAutoQueuedResourceCollection_op_arrow(data);
        TESModelDB_TESQueuedHandles_AddRequest(*(void**)holder, target, &context);
    }

    Handler_1402eef60* handler = ((Owner_1402eef60*)self)->handler;
    if (handler != 0) {
        handler->unk38(data, flags, extra, 0);
    }
}
}   // namespace f4m_1402eef60

// @f4 0x1402ef030
// <lambda_726ab670227beb6a42c8249e36d98d5f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402ef040 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_726ab670_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ef040

// @f4 0x1402ef0b0
// <lambda_521056c554a40b29360a3c0d0b2dac1a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402ef0c0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_521056c5_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ef0c0

// @f4 0x1402ef130
// <lambda_37e52a2e33da1f2948ed85eea09878bc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402ef140 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_37e52a2e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ef140

// @f4 0x1402ef1c0
// <lambda_4ddbb8289e7252ee8cb58eb4908cd050>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402ef1d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4ddbb828_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402ef1d0

// @f4 0x1402ef1e0
// <lambda_4ddbb8289e7252ee8cb58eb4908cd050>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402ef1f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4ddbb828(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402ef1f0

// @f4 0x1402ef210
// <lambda_55c80bbcaf54de7260b1dc765cd03c5e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402ef220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_55c80bbc_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402ef220

// @f4 0x1402ef260
// <lambda_55c80bbcaf54de7260b1dc765cd03c5e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402ef270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_55c80bbc(ManagedObject* const& object)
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
}   // namespace f4m_1402ef270

// @f4 0x1402ef2e0
// <lambda_c4b19af556e2994d027199fe3986925a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402ef2f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4b19af5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402ef2f0

// @f4 0x1402ef330
// <lambda_c4b19af556e2994d027199fe3986925a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402ef340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4b19af5(ManagedObject* const& object)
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
}   // namespace f4m_1402ef340

// @f4 0x1402ef410
// ConcreteFormFactory<BGSHazard,52>::ConcreteFormFactory<BGSHazard,52>   tesform.h:206
namespace f4m_1402ef420 {
class TESForm;
class BGSHazard;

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
ConcreteFormFactory<BGSHazard, 52>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(52, this);
}
}   // namespace f4m_1402ef420

// @f4 0x1402ef4b0
// ConcreteFormFactory<BGSHazard,52>::~ConcreteFormFactory<BGSHazard,52>   tesform.h:207
namespace f4m_1402ef4c0 {
class TESForm;
class BGSHazard;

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
ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(52);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402ef4c0

// @f4 0x1402ef540
// ConcreteFormFactory<BGSHazard,52>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ef550 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSHazard;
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

ConcreteFormFactory<BGSHazard, 52>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSHazard, 52>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ef550
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ef5b0
// ConcreteObjectFormFactory<BGSHazard,52,92,6>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ef5c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSHazard;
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

ConcreteFormFactory<BGSHazard, 52>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSHazard, 52>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ef5c0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ef620
// BGSHazard::`scalar deleting destructor'
namespace f4m_1402ef630 {
// BGSHazard_scalar_deleting_destructor: BGSHazard, virtual function slot 0 (the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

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
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class BGSHazard
{
public:
    virtual BGSHazard* BGSHazard_scalar_deleting_destructor(unsigned int a_flags);

    void BGSHazard_dtor();
};

BGSHazard* BGSHazard::BGSHazard_scalar_deleting_destructor(unsigned int a_flags)
{
    BGSHazard_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1402ef630

// @f4 0x1402ef680
// ConcreteFormFactory<BGSHazard,52>::Create   tesform.h:210
namespace f4m_1402ef690 {
class MemoryManager;
class BGSHazard;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSHazard* BGSHazard_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSHazard, static_cast<ENUM_FORM_ID>(52)> {
public:
    virtual BGSHazard* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
BGSHazard* ConcreteFormFactory<BGSHazard, static_cast<ENUM_FORM_ID>(52)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x108;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSHazard_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402ef690

// @f4 0x1402ef6d0
// ConcreteFormFactory<BGSHazard,52>::GetFormID   tesform.h:219
namespace f4m_1402ef6e0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSHazard;

const ENUM_FORM_ID kHAZD = static_cast<ENUM_FORM_ID>(0x34);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSHazard, kHAZD>*)
{
    return kHAZD;
}
}   // namespace f4m_1402ef6e0

// @f4 0x1402ef6e0
// ConcreteFormFactory<BGSHazard,52>::GetFormName   tesform.h:215
namespace f4m_1402ef6f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ef6f0

// @f4 0x1402ef6f0
// ConcreteObjectFormFactory<BGSHazard,52,92,6>::GetObjectCategory   tesform.h:235
namespace f4m_1402ef700 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSHazard factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSHazardFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402ef700

// @f4 0x1402ef700
// ConcreteObjectFormFactory<BGSHazard,52,92,6>::GetObjectName   tesform.h:233
namespace f4m_1402ef710 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ef710

// @f4 0x1402ef710
// ConcreteObjectFormFactory<BGSHazard,52,92,6>::GetObjectType   tesform.h:234
namespace f4m_1402ef720 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSHazard factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSHazardFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x5c);
}
}   // namespace f4m_1402ef720

// @f4 0x1402ef720
// BGSHazard::QImpactDataSet   bgshazard.h:160
namespace f4m_1402ef730 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* BGSHazard_QImpactDataSet(Obj* self) { return self->m_value; }
}   // namespace f4m_1402ef730

// @f4 0x1429c1680
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c1690 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c1690

// @f4 0x1429c1770
// `anonymous namespace'::`dynamic initializer for 'sHazardFactory''   bgshazard.cpp:62
namespace f4m_1429c1780 {
extern void* sHazardFactory_f;
extern void* DAT_142c70b38[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sHazardFactory();
int atexit_f(void (*apFunc)());

void init_sHazardFactory()
{
	IFormFactory_RegisterFormFactory(0x34, &sHazardFactory_f);
	sHazardFactory_f = DAT_142c70b38;
	atexit_f(destroy_sHazardFactory);
}
}   // namespace f4m_1429c1780
