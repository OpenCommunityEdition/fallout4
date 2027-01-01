#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1402e74b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1402e74c0 {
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
}   // namespace f4m_1402e74c0

// @f4 0x1402e74d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1402e74e0 {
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
}   // namespace f4m_1402e74e0

// @f4 0x1402e7510
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1402e7520 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402e7520

// @f4 0x1402e7520
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402e7530 {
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
}   // namespace f4m_1402e7530

// @f4 0x1402e7570
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402e7580 {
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
}   // namespace f4m_1402e7580

// @f4 0x1402e75e0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1402e75f0 {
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
}   // namespace f4m_1402e75f0

// @f4 0x1402e7640
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1402e7650 {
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
}   // namespace f4m_1402e7650

// @f4 0x1402e7680
// BGSConstructibleObject::BGSConstructibleObject   bgsconstructibleobject.cpp:89
namespace f4m_1402e7690 {
void TESForm_ctor(void* form) throw();
void BGSPickupPutdownSounds_ctor(void* sounds) throw();
void TESDescription_ctor(void* description) throw();
void TESCondition_ctor(void* list) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw()
    {
        TESForm_ctor(this);
    }

    virtual void Slot0();

    char unknown8[0x12];
    uint8_t formType;
    char unknown1B[5];
};

class __declspec(novtable) BGSPickupPutdownSounds {
public:
    BGSPickupPutdownSounds() throw()
    {
        BGSPickupPutdownSounds_ctor(this);
    }

    virtual void SlotA();

    char unknown8[0x10];
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw()
    {
        TESDescription_ctor(this);
    }

    virtual void SlotB();

    char unknown8[0x10];
};

struct BGSConstructibleObjectList {
    BGSConstructibleObjectList() throw()
    {
        TESCondition_ctor(this);
    }

    char unknown0[8];
};

struct BGSConstructibleObjectFields {
    BGSConstructibleObjectFields()
    {
        uint32_t* pFlag = &unknown70;
        *pFlag = 1;
        unknown78 = 0;
        unknown80 = 0;
        unknown60 = 0;
        unknown68 = 0;
        unknown50 = 0;
    }

    void* unknown50;
    BGSConstructibleObjectList list;
    void* unknown60;
    void* unknown68;
    uint32_t unknown70;
    uint32_t unknown74;
    void* unknown78;
    uint32_t unknown80;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    BGSConstructibleObject() throw();

    virtual void SlotC();

    BGSConstructibleObjectFields fields;
};

// src: RTTI
BGSConstructibleObject::BGSConstructibleObject() throw()
{
    formType = 0x8f;
}
}   // namespace f4m_1402e7690

// @f4 0x1402e7710
// BGSConstructibleObject::~BGSConstructibleObject   bgsconstructibleobject.cpp:101
namespace f4m_1402e7720 {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	return DAT_1438cc980;
}

// Base classes: their destructors are called by address.  src: RTTI (class names)
class __declspec(novtable) TESForm
{
public:
	~TESForm() { TESForm_dtor(); }
	void TESForm_dtor() throw();

	virtual void Unk00();

	uint8_t unk08[0x18];
};

class __declspec(novtable) BGSPickupPutdownSounds
{
public:
	~BGSPickupPutdownSounds() { BGSPickupPutdownSounds_dtor(); }
	void BGSPickupPutdownSounds_dtor() throw();

	virtual void Unk00();

	uint8_t unk08[0x10];
};

class BaseFormComponent  // src: RTTI
{
public:
	virtual ~BaseFormComponent() {}
};

class __declspec(novtable) TESDescription : public BaseFormComponent  // src: RTTI
{
public:
	uint8_t unk08[0x18];
};

struct ComponentList
{
	~ComponentList() { TESCondition_dtor(); }
	void TESCondition_dtor() throw();

	uint8_t storage[0x20];
};

// Heap array whose block is always freed.
struct RequirementArray
{
	~RequirementArray()
	{
		void* block = data;
		MemoryManager::GetSingleton().Deallocate(block, false);
		data = 0;
		capacity = 0;
	}

	void*    data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

// src: RTTI (BGSConstructibleObject) - destructor
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
	virtual ~BGSConstructibleObject();
	virtual void Unk00();

	void BGSConstructibleObject_ClearData() throw();  // release the recipe data

	ComponentList    components;    // 58
	RequirementArray requirements;  // 78
};

BGSConstructibleObject::~BGSConstructibleObject()
{
	BGSConstructibleObject_ClearData();
}
}   // namespace f4m_1402e7720

// @f4 0x1402e77c0
// BGSConstructibleObject::InitializeData   bgsconstructibleobject.cpp:107
namespace f4m_1402e77d0 {
// Sets a constructible object form's data to its defaults: no created item, no bench keyword, no required items.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESForm;
class BGSKeyword;

// src: RTTI (BGSConstructibleObject)
class BGSConstructibleObject
{
public:
    void BGSConstructibleObject_InitializeData();

    unsigned char unknown000[0x50];
    void* requiredItems;
    unsigned char unknown058[0x8];
    TESForm* createdItem;
    BGSKeyword* benchKeyword;
};

void BGSConstructibleObject::BGSConstructibleObject_InitializeData()
{
    createdItem = 0;
    benchKeyword = 0;
    requiredItems = 0;
}
}   // namespace f4m_1402e77d0

// @f4 0x1402e77e0
// BGSConstructibleObject::ClearData   bgsconstructibleobject.cpp:115
namespace f4m_1402e77f0 {
struct RegistryEntry {
    void* key;
    void* value;
    RegistryEntry* next;
};

struct RegisteredObject {
    uint8_t unk00[0x50];
    uint8_t member50[8];
    uint8_t member58[0x20];
    void* buffer;
    uint32_t bufferCapacity;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1436e182c;
extern uint32_t DAT_1436e1830;
extern RegistryEntry* DAT_1436e1838;
extern RegistryEntry* DAT_1436e1848;

void MemoryManager_UpdateInitState(void* manager, void* state);
void TESCondition_ClearAllConditionItems(void* member);
void BGSTypedFormValuePair_Clear(void* member);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int seed);

void BGSConstructibleObject_ClearData(RegisteredObject* object)
{
    TESCondition_ClearAllConditionItems(object->member58);
    BGSTypedFormValuePair_Clear(object->member50);
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, object, 0);
    RegistryEntry* entries = DAT_1436e1848;
    if (entries) {
        RegistryEntry* entry = &entries[hash & (DAT_1436e182c - 1)];
        if (entry->next) {
            RegistryEntry* sentinel = DAT_1436e1838;
            RegistryEntry* previous = 0;
            do {
                if (entry->key == object) {
                    RegistryEntry* next = entry->next;
                    if (next == sentinel) {
                        if (previous) {
                            previous->next = sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(RegistryEntry), next, sizeof(RegistryEntry));
                        next->next = 0;
                    }
                    ++DAT_1436e1830;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != sentinel);
        }
    }
    void* buffer = object->buffer;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(buffer, false);
    object->buffer = 0;
    object->bufferCapacity = 0;
}
}   // namespace f4m_1402e77f0

// @f4 0x1402e78f0
// BGSConstructibleObject::Load   bgsconstructibleobject.cpp:184
namespace f4m_1402e7900 {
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
    CHUNK_YNAM = 0x4D414E59,
    CHUNK_ZNAM = 0x4D414E5A,
    CHUNK_DESC = 0x43534544,
    CHUNK_FVPA = 0x41505646,
    CHUNK_CTDA = 0x41445443,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_INTV = 0x56544E49,
    CHUNK_NAM1 = 0x314D414E,
    CHUNK_NAM2 = 0x324D414E,
    CHUNK_NAM3 = 0x334D414E,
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
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, uint32_t alignment);       // constructor: allocates the buffer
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
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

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

class BGSSoundDescriptorForm;
class BGSKeyword;
class BGSArtObject;
class BGSConstructibleObject;

class BGSPickupPutdownSounds
{
public:
    virtual ~BGSPickupPutdownSounds();

    BGSSoundDescriptorForm* m_pickupSound;      // 08
    BGSSoundDescriptorForm* m_putdownSound;     // 10
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void TESDescription_LoadDescriptionData(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

// The required components (FVPA).  src: modding community (BGSConstructibleObject::requiredItems)
struct ConstructibleComponents
{
    void BGSTypedFormValuePair_Load(TESFile* file);                           // loads FVPA

    void* m_items;
};

// stand-in: TESCondition
struct TESCondition
{
    void TESCondition_Load(TESFile* file);                           // loads CTDA

    void* m_head;
};

// The category keywords (FNAM).  src: reasoned name
struct ConstructibleFilterKeywords
{
    void BGSTypedKeywordValueArray_LoadData(TESFile* file, BGSConstructibleObject* owner);   // loads FNAM

    BGSKeyword** m_keywords;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    bool Load(TESFile* file);
    void BGSConstructibleObject_SetMenuArt(BGSArtObject* menuArtObject);             // sets the menu art object

    ConstructibleComponents m_components;       // 50
    TESCondition m_conditions;                  // 58
    TESForm* m_createdItem;                     // 60
    BGSKeyword* m_benchKeyword;                 // 68
    uint32_t m_data;                            // 70
    ConstructibleFilterKeywords m_filterKeywords;   // 78
};

// src: RTTI (BGSConstructibleObject vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSConstructibleObject::Load(TESFile* file)
{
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
        case CHUNK_YNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_pickupSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ZNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_putdownSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->TESDescription_LoadDescriptionData(file);
            break;
        case CHUNK_FVPA:
            m_components.BGSTypedFormValuePair_Load(file);
            break;
        case CHUNK_CTDA:
            m_conditions.TESCondition_Load(file);
            break;
        case CHUNK_CNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_createdItem = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_BNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_benchKeyword = (BGSKeyword*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ANAM: {
            BGSArtObject* menuArtObject = 0;
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData(&formID, 4))
                menuArtObject = (BGSArtObject*)(uintptr_t)formID;
            BGSConstructibleObject_SetMenuArt(menuArtObject);
            break;
        }
        case CHUNK_FNAM:
            m_filterKeywords.BGSTypedKeywordValueArray_LoadData(file, this);
            break;
        case CHUNK_INTV:
            file->TESFile_GetChunkData(&m_data, 4);
            break;
        case CHUNK_NAM1:
        case CHUNK_NAM2:
        case CHUNK_NAM3: {
            uint32_t unused = 0;
            file->TESFile_GetChunkData(&unused, 4);
            break;
        }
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
}   // namespace f4m_1402e7900

// @f4 0x1402e7c70
// BGSConstructibleObject::InitItemImpl   bgsconstructibleobject.cpp:127
namespace f4m_1402e7c80 {
class TESFile;
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
  bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};
class BGSKeyword : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSListForm : public TESForm {
public:
  TESForm **pFormsData;
  unsigned __int64 uiCapacity;
  unsigned uiSize;
  TESForm **begin() { return empty() ? 0 : pFormsData; }
  bool empty() const { return uiSize == 0; }
  TESForm **end() { return empty() ? 0 : pFormsData + uiSize; }
};
class TESCondition;
class BGSConstructibleObject;
extern void BGSTypedFormValuePair_InitItem(void *arpPairs, TESForm *apOwner);
extern void TESCondition_InitItem(TESCondition *self, TESForm *apOwner);
extern TESFile *TESForm_GetFile(const TESForm *self, int aiIndex);
extern void TESForm_AddCompileIndex(unsigned int &aiID, TESFile *apFile);
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern TESForm *BGSConstructibleObject_GetMenuArt(const BGSConstructibleObject *self);
extern void BGSConstructibleObject_SetMenuArt(BGSConstructibleObject *self, BGSArtObject *apObj);
extern void TESForm_SetInGameFormFlags(TESForm *self, unsigned short ausFlags, bool abBool);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);

template <class T> inline T *LookupForm(unsigned id) { return dynamic_cast<T *>(TESForm_GetFormByNumericID(id)); }
template <> inline TESForm *LookupForm(unsigned id) { return TESForm_GetFormByNumericID(id); }
template <class T> inline void LinkForm(T *&field, TESForm *owner) {
  unsigned id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(field));
  if (id) {
    TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
    field = LookupForm<T>(id);
  }
}

class BGSConstructibleObject : public TESForm {
public:
  char components[0x50 - sizeof(TESForm)];
  void *pRequiredItemA;
  TESCondition *Conditions;
  TESForm *pCreatedItem;
  BGSKeyword *pBenchKeyword;
  virtual void InitItemImpl();
};

// src: PC_PDB_2019 0x1402e7c80
void BGSConstructibleObject::InitItemImpl() {
  if (!IsInitialized()) {
    BGSTypedFormValuePair_InitItem(&pRequiredItemA, this);
    TESCondition_InitItem(reinterpret_cast<TESCondition *>(&Conditions), this);
    LinkForm(pCreatedItem, this);
    LinkForm(pBenchKeyword, this);
    if (TESForm *pArt = BGSConstructibleObject_GetMenuArt(this)) {
      BGSArtObject *pMenuArt = static_cast<BGSArtObject *>(pArt);
      LinkForm(pMenuArt, this);
      BGSConstructibleObject_SetMenuArt(this, pMenuArt);
    }
    if (pCreatedItem && !IsDeleted()) {
      if (pCreatedItem->formType == 0x5e) {
        BGSListForm *pList = static_cast<BGSListForm *>(pCreatedItem);
        for (TESForm **it = pList->begin(), **last = pList->end(); it != last; ++it)
          if (*it)
            TESForm_SetInGameFormFlags(*it, 1, true);
      } else {
        TESForm_SetInGameFormFlags(pCreatedItem, 1, true);
      }
    }
    TESForm_SetInitialized(this, true);
  }
}
}   // namespace f4m_1402e7c80

// @f4 0x1402e7e20
// BGSConstructibleObject::GetMenuArt   bgsconstructibleobject.cpp:271
namespace f4m_1402e7e30 {
// src: RTTI (class key)
class TESForm;
// src: RTTI (class key)
class BGSConstructibleObject;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the recipe to menu art hash table.  src: reasoned (key, value, next: 24 bytes)
struct MenuArtEntry {
    const BGSConstructibleObject* key;
    TESForm* value;
    MenuArtEntry* next;
};

// A hash table from recipe to menu art.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct MenuArtMap {
    MenuArtEntry* Find(const BGSConstructibleObject* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        MenuArtEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    MenuArtEntry* sentinel;
    uint64_t pad20;
    MenuArtEntry* entries;
};

// The recipe to menu art table.  src: reasoned (read by GetMenuArt)
extern MenuArtMap DAT_1436e1820;

// A crafting recipe.  src: RTTI
class BGSConstructibleObject {
public:
    TESForm* GetMenuArt() const;
};

// The art shown for this recipe in the crafting menu, or none.  src: modding community (Buffout 4 PDB)
TESForm* BGSConstructibleObject::GetMenuArt() const
{
    TESForm* art = 0;
    MenuArtEntry* entry = DAT_1436e1820.Find(this);
    if (entry) {
        art = entry->value;
    }
    return art;
}
}   // namespace f4m_1402e7e30

// @f4 0x1402e7ea0
// BGSConstructibleObject::SetMenuArt   bgsconstructibleobject.cpp:278
namespace f4m_1402e7eb0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class BGSArtObject;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSConstructibleObject;

typedef BSTScatterTableTraits<const BGSConstructibleObject*, BGSArtObject*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, BGSArtObject*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_1436e1828;        // BGSConstructibleObject -> menu art

// src: PC_PDB_2019
class BGSConstructibleObject
{
public:
    void SetMenuArt(BGSArtObject* apObj);
};

// src: PC_PDB_2019 0x1402e7eb0
void BGSConstructibleObject::SetMenuArt(BGSArtObject* apObj)
{
    if (apObj)
        DAT_1436e1828.SetAt(this, apObj);
    else
        DAT_1436e1828.Remove(this);
}
}   // namespace f4m_1402e7eb0

// @f4 0x1402e8010
// BGSConstructibleObject::CanBeCreatedOnWorkbench   bgsconstructibleobject.cpp:299
namespace f4m_1402e8020 {
struct Source_FUN_1402e8020 {
    virtual void Slot0();
    virtual bool Query(void* key, void* extra);
};

struct Target_FUN_1402e8020 {
        void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* slot58;
        void* unk60;
    void* key68;
};

struct Holder_FUN_1402e8020 {
        void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    Source_FUN_1402e8020 source;
};

extern void* pPlayer;

bool TESCondition_IsTrue(void** slot, void* a, void* b);

bool BGSConstructibleObject_CanBeCreatedOnWorkbench(Target_FUN_1402e8020* self, Holder_FUN_1402e8020* holder, bool enable) {
    bool found;
    if (holder) {
        found = holder->source.Query(self->key68, 0);
        if (found && self->slot58 && enable) {
            return TESCondition_IsTrue(&self->slot58, pPlayer, pPlayer);
        }
    } else {
        found = false;
    }
    return found;
}
}   // namespace f4m_1402e8020

// @f4 0x1402e8080
// BGSConstructibleObject::PlayerPassesConditions   bgsconstructibleobject.cpp:315
namespace f4m_1402e8090 {
extern "C" void* pPlayer;
extern "C" bool  TESCondition_IsTrue(void* field, void* a, void* b);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x58];
    void*   m_pField58;  // 0x58
};

// src: reasoned name
bool BGSConstructibleObject_PlayerPassesConditions(Self* self)
{
    if (self->m_pField58)
    {
        void* global = pPlayer;
        if (!TESCondition_IsTrue(&self->m_pField58, global, global))
            return false;
    }

    return true;
}
}   // namespace f4m_1402e8090

// @f4 0x1402e80d0
// BGSConstructibleObject::CalcRequiredItemListForTier   bgsconstructibleobject.cpp:380
namespace f4m_1402e80e0 {
struct Form;
struct CollectedForms;

struct LeveledEntry
{
    Form* form;
    uint32_t entryInfo;
};

struct LeveledEntries
{
    LeveledEntry* entries;
    size_t capacity;
    uint32_t count;

    LeveledEntry* Iterator(uint32_t index) const
    {
        LeveledEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

struct CollectionContext
{
    CollectedForms* result;
    uint32_t request;
};

struct FormCollection
{
    uint8_t formState[0x50];
    LeveledEntries* leveledEntries;

    void BGSConstructibleObject_CalcRequiredItemListForTier(CollectedForms* result, uint32_t request);
};

void BGSTypedFormValuePair_Clear(CollectedForms* result);
uint32_t lambda_8bb27b98_op_call(CollectionContext* context, Form* form, uint32_t entryInfo);

void FormCollection::BGSConstructibleObject_CalcRequiredItemListForTier(CollectedForms* result, uint32_t request)
{
    BGSTypedFormValuePair_Clear(result);
    LeveledEntries* list = leveledEntries;
    CollectionContext context = { result, request };
    if (list)
    {
        LeveledEntry* current = list->Iterator(0);
        LeveledEntry* end = list->Iterator(list->count);
        for (; current != end; ++current)
        {
            if (!lambda_8bb27b98_op_call(&context, current->form, current->entryInfo))
                break;
        }
    }
}
}   // namespace f4m_1402e80e0

// @f4 0x1402e8160
// BGSConstructibleObject::RefHasRequiredItems   bgsconstructibleobject.cpp:585
namespace f4m_1402e8170 {
extern "C" bool TESObjectREFR_MakeInventoryChanges(void* self);
extern "C" bool BGSConstructibleObject_ListHasRequiredItems(void* self, void* a, void* b, uint8_t c);

struct Cls_1402e8170 {
    uint8_t unk00[0xf8];
    void* unk_f8;
};

extern "C" bool BGSConstructibleObject_RefHasRequiredItems(void* self, Cls_1402e8170* obj, void* a, uint8_t b)
{
    if (TESObjectREFR_MakeInventoryChanges(obj)) {
        if (BGSConstructibleObject_ListHasRequiredItems(self, obj->unk_f8, a, b)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1402e8170

// @f4 0x1402e81d0
// BGSConstructibleObject::ListHasRequiredItems   bgsconstructibleobject.cpp:603
namespace f4m_1402e81e0 {
struct Node_1402e81e0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint32_t unk18;                 
};

struct CallArgs_1402e81e0 {
    bool* flagArg;                  
    bool* result;                   
    void* value;                    
    Node_1402e81e0** node;          
    void** context;                 
};

void BSScrapArrayAllocator_Deallocate(Node_1402e81e0* node);
void BGSTypedFormValuePair_ForEachPair(CallArgs_1402e81e0* args, void* context);

bool BGSConstructibleObject_ListHasRequiredItems(void* context, void* value, Node_1402e81e0* node, bool flag)
{
    bool result = true;
    Node_1402e81e0* activeNode = node;
    if (node != 0 && node->unk08 != 0) {
        BSScrapArrayAllocator_Deallocate(activeNode);
        activeNode->unk18 = 0;
    }
    if (context != 0) {
        CallArgs_1402e81e0 args;
        args.flagArg = &flag;
        args.result = &result;
        args.value = value;
        args.node = &node;
        args.context = &context;
        BGSTypedFormValuePair_ForEachPair(&args, context);
    }
    return result;
}
}   // namespace f4m_1402e81e0

// @f4 0x1402e8270
// BGSConstructibleObject::RequiredItemArrayHasItem   bgsconstructibleobject.cpp:641
namespace f4m_1402e8280 {
template<class T0, class T1> struct BSTTuple {
    T0 first;
    T1 second;
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class TESBoundObject;

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int i;
        float f;
    };
}

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> RequiredItem;
typedef BSTTuple<TESBoundObject*, unsigned int> OwnedItem;

// BGSTypedFormValuePair::GetPairAtIndex
extern const RequiredItem* BGSTypedFormValuePair_GetPairAtIndex(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apPairs, unsigned int auiIndex);

struct HasComponentClosure {
    unsigned int& uihas;
    TESForm*& prequireditem;
    unsigned int& uiscaledcount;
    bool& bhasit;
    unsigned int*& apiOutNeedsMore;
    HasComponentClosure(unsigned int& arHas, TESForm*& arItem, unsigned int& arCount, bool& arHasIt, unsigned int*& arNeedsMore)
        : uihas(arHas), prequireditem(arItem), uiscaledcount(arCount), bhasit(arHasIt), apiOutNeedsMore(arNeedsMore) {}
};

// BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSScrapArrayAllocator>::ForEach<lambda>
extern void BSTArray_ForEach(const BSScrapArray<OwnedItem>* apArray, const HasComponentClosure& arFunctor);

class BGSConstructibleObject {
public:
    static bool RequiredItemArrayHasItem(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apRequiredItemA, unsigned int auiItemIndex,
                                         const BSScrapArray<OwnedItem>* apOutItemA, unsigned int* apiOutNeedsMore);
};

// src: PC_PDB_2019 0x1402e8280
bool BGSConstructibleObject::RequiredItemArrayHasItem(BSTArray<RequiredItem, BSTArrayHeapAllocator>* apRequiredItemA,
                                                      unsigned int auiItemIndex, const BSScrapArray<OwnedItem>* apOutItemA,
                                                      unsigned int* apiOutNeedsMore) {
    TESForm* prequireditem;
    bool bhasit = true;
    const RequiredItem* ppair = BGSTypedFormValuePair_GetPairAtIndex(apRequiredItemA, auiItemIndex);
    if (ppair) {
        prequireditem = ppair->first;
        unsigned int uirequiredcount = ppair->second.i;
        if (prequireditem && uirequiredcount) {
            if (apiOutNeedsMore)
                *apiOutNeedsMore = uirequiredcount;
            bhasit = false;
            if (apOutItemA) {
                if (prequireditem->cFormType == 8) {   // component
                    unsigned int uiscaledcount = uirequiredcount;
                    unsigned int uihas = 0;
                    BSTArray_ForEach(apOutItemA, HasComponentClosure(uihas, prequireditem, uiscaledcount, bhasit, apiOutNeedsMore));
                    if (!bhasit && apiOutNeedsMore)
                        *apiOutNeedsMore = uiscaledcount - uihas;
                } else if (prequireditem->IsBoundObject()) {
                    unsigned int uiindex = 0xffffffff;
                    for (unsigned int i = 0; i < apOutItemA->size && uiindex == 0xffffffff; ++i) {
                        if (reinterpret_cast<TESBoundObject*>(prequireditem) == static_cast<const OwnedItem*>(apOutItemA->data)[i].first)
                            uiindex = i;
                    }
                    if (uiindex != 0xffffffff) {
                        unsigned int uihas = static_cast<const OwnedItem*>(apOutItemA->data)[uiindex].second;
                        if (uihas >= uirequiredcount) {
                            bhasit = true;
                            if (apiOutNeedsMore)
                                *apiOutNeedsMore = 0;
                        } else if (apiOutNeedsMore) {
                            *apiOutNeedsMore = uirequiredcount - uihas;
                        }
                    }
                }
            }
        }
    }
    return bhasit;
}
}   // namespace f4m_1402e8280

// @f4 0x1402e83f0
// BGSConstructibleObject::RefHasRequiredItems   bgsconstructibleobject.cpp:572
namespace f4m_1402e8400 {
extern "C" bool TESObjectREFR_MakeInventoryChanges(void* self);
extern "C" bool BGSConstructibleObject_ListHasRequiredItems(void* self, void* a, void* b, uint8_t c);

struct Cls_1402e8400 {
    uint8_t unk00[0x50];
    void* unk50;
};

struct Cls_1402e8400_arg {
    uint8_t unk00[0xf8];
    void* unk_f8;
};

extern "C" bool BGSConstructibleObject_RefHasRequiredItems_2(Cls_1402e8400* self, Cls_1402e8400_arg* arg, void* r8, uint8_t r9)
{
    void* rbp = self->unk50;
    if (TESObjectREFR_MakeInventoryChanges(arg)) {
        if (BGSConstructibleObject_ListHasRequiredItems(rbp, arg->unk_f8, r8, r9)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1402e8400

// @f4 0x1402e8470
// BGSConstructibleObject::FindRecipe   bgsconstructibleobject.cpp:368
namespace f4m_1402e8480 {
class BGSKeyword;
class BGSArtObject;
class BGSPerk;
class BGSSoundDescriptorForm;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
};

class BGSLocalizedStringDL {
public:
    uint32_t uiID;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

class TESCondition {
public:
    void* pHead;
};

template <int Type>
class BGSTypedKeywordValue {
public:
    unsigned short usKeywordIndex;
};

template <int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCur = 0) : pCur(apCur) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCur != arOther.pCur; }
    BSTArrayIterator& operator++() { ++pCur; return *this; }
    T& operator*() const { return *pCur; }

    T* pCur;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() const { return iterator((this->size == 0) ? 0 : static_cast<T*>(this->data)); }
    iterator end() const { return iterator((this->size == 0) ? 0 : static_cast<T*>(this->data) + this->size); }

    template <class Func>
    void ForEach(Func& aFunc) const {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            if (aFunc(*it) == BSContainer::kStop) {
                break;
            }
        }
    }
};

class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm* apForm) const;

    BSTArray<TESForm*> ArrayOfForms;
    BSTArray<unsigned int>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};

class TESDataHandler {
public:
    void* pSingletonData[12];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* DAT_1458cf080;

class BGSConstructibleObject :
    public TESForm,
    public BGSPickupPutdownSounds,
    public TESDescription {
public:
    struct ConstructibleObjectData {
        uint16_t usNumConstructed;
        uint16_t usWorkbenchKeywordIndex;
    };

    static BGSConstructibleObject* FindRecipe(const TESForm* apForm);

    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
    ConstructibleObjectData Data;
    BGSTypedKeywordValueArray<9> FilterKeywordA;
};

struct FindRecipeFunctor {
    const TESForm* pForm;
    BGSConstructibleObject* pResult;

    BSContainer::ForEachResult operator()(TESForm* apEntry) {
        if (!apEntry) {
            return BSContainer::kContinue;
        }
        if (apEntry->cFormType == 0x8f) {
            BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apEntry);
            if (pRecipe->pCreatedItem == pForm) {
                pResult = pRecipe;
            } else if (pRecipe->pCreatedItem && pRecipe->pCreatedItem->cFormType == 0x5e) {
                if (static_cast<BGSListForm*>(pRecipe->pCreatedItem)->GetItemIndex(pForm) >= 0) {
                    pResult = pRecipe;
                }
            }
        }
        return pResult ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1402e8480
BGSConstructibleObject* BGSConstructibleObject::FindRecipe(const TESForm* apForm) {
    FindRecipeFunctor func = { apForm, 0 };
    DAT_1458cf080->pFormArrayA[143].ForEach(func);
    return func.pResult;
}
}   // namespace f4m_1402e8480

// @f4 0x1402e85a0
// <lambda_a1d85e8cc10fb4ab2a68db96c53ecb89>::operator()   bgsconstructibleobject.cpp:160
namespace f4m_1402e85b0 {
// The game's form records.  src: modding community (Buffout 4 PDB)
class TESForm {
public:
    // TESForm::SetInGameFormFlags(ushort,bool)  // src: modding community (Buffout 4 PDB)
    void TESForm_SetInGameFormFlags(uint16_t flags, bool set);
};

// The lambda.  src: reasoned (a lambda's operator(), written as a functor)
struct SetFormFlagOne {
    uint32_t operator()(TESForm* form) const;
};

// Sets in-game flag 1 on the form.  src: reasoned
uint32_t SetFormFlagOne::operator()(TESForm* form) const
{
    if (form) {
        form->TESForm_SetInGameFormFlags(1, true);
    }
    return 1;
}
}   // namespace f4m_1402e85b0

// @f4 0x1402e85d0
// <lambda_a1d85e8cc10fb4ab2a68db96c53ecb89>::<helper_func_cdecl>   bgsconstructibleobject.cpp:165
namespace f4m_1402e85e0 {
// The game's form records.  src: modding community (Buffout 4 PDB)
class TESForm {
public:
    // TESForm::SetInGameFormFlags(ushort,bool)  // src: modding community (Buffout 4 PDB)
    void TESForm_SetInGameFormFlags(uint16_t flags, bool set);
};

// The lambda's static thunk.  src: reasoned (a lambda's cdecl helper, written as a static function)
struct SetFormFlagOne {
    static uint32_t __cdecl Invoke(TESForm* form);
};

// Sets in-game flag 1 on the form.  src: reasoned
uint32_t __cdecl SetFormFlagOne::Invoke(TESForm* form)
{
    if (form) {
        form->TESForm_SetInGameFormFlags(1, true);
    }
    return 1;
}
}   // namespace f4m_1402e85e0

// @f4 0x1402e8630
// <lambda_8bb27b987a6518944df043b7781db135>::operator()   bgsconstructibleobject.cpp:386
namespace f4m_1402e8640 {
class NiAVObject;
class TESLeveledList;
class ValueArray;

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct ScrapArrayStorage
{
    BSScrapArrayAllocator allocator;
    uint32_t size;
};

struct ContainerItemExtra
{
    TESForm* pOwnerForm;
    union
    {
        void* pOwnerGlobal;
        int32_t iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

struct INSTANCE_FILTER
{
    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    ScrapArrayStorage KeywordChanceA;
};

struct CALCED_OBJECT
{
    TESForm* pObject;
    const char* pOverrideName;
    int32_t iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

void BSTArrayBase_ctor(void*);
void BSTArrayBase_dtor(void*);
void BSScrapArrayAllocator_Deallocate(NiAVObject*);
void* ContainerItemExtra_ctor(void*);
void ContainerItemExtra_dtor(void*);
const CALCED_OBJECT& CALCED_OBJECT_op_assign(CALCED_OBJECT*, const CALCED_OBJECT*);
void TESLeveledList_CalculateCurrentFormList(TESLeveledList*, unsigned short, unsigned short, void*, int, bool, INSTANCE_FILTER*, const char*);
uint32_t BGSTypedFormValuePair_GetFormValue(ValueArray*, const TESForm*);
void BGSTypedFormValuePair_SetFormValue(ValueArray*&, const TESForm*, uint32_t);

struct Lambda
{
    ValueArray** pArray;
    uint16_t level;

    BSContainer::ForEachResult lambda_8bb27b98_op_call(TESForm* apForm, unsigned int auiValue) const;
};

BSContainer::ForEachResult Lambda::lambda_8bb27b98_op_call(TESForm* apForm, unsigned int auiValue) const
{
    if (apForm->cFormType == 0x38)
    {
        ScrapArrayStorage calcedobjA;
        calcedobjA.allocator.heap = 0;
        calcedobjA.allocator.data = 0;
        calcedobjA.allocator.capacity = 0;
        BSTArrayBase_ctor(&calcedobjA.size);

        TESLeveledList_CalculateCurrentFormList(
            (TESLeveledList*)((uint8_t*)apForm + 0x68),
            level,
            (unsigned short)auiValue,
            &calcedobjA,
            0,
            false,
            0,
            0);

        CALCED_OBJECT* first = (CALCED_OBJECT*)calcedobjA.allocator.data;
        uint32_t count = calcedobjA.size;
        CALCED_OBJECT* current = count == 0 ? 0 : first;
        CALCED_OBJECT* end = count == 0
            ? 0
            : (CALCED_OBJECT*)((uint8_t*)first + (uintptr_t)count * 0x58);

        for (; current != end; current = (CALCED_OBJECT*)((uint8_t*)current + 0x58))
        {
            CALCED_OBJECT item;
            ContainerItemExtra_ctor(&item.ItemExtra);
            item.InstanceFilter.uiLevelOverride = 0;
            item.InstanceFilter.cTierStartLevel = 0;
            item.InstanceFilter.cAltLevelsPerTier = 0;
            item.InstanceFilter.bEpic = false;
            item.InstanceFilter.KeywordChanceA.allocator.heap = 0;
            item.InstanceFilter.KeywordChanceA.allocator.data = 0;
            item.InstanceFilter.KeywordChanceA.allocator.capacity = 0;
            BSTArrayBase_ctor(&item.InstanceFilter.KeywordChanceA.size);

            CALCED_OBJECT_op_assign(&item, current);
            BGSTypedFormValuePair_SetFormValue(
                *pArray,
                item.pObject,
                BGSTypedFormValuePair_GetFormValue(*pArray, item.pObject) + (uint32_t)item.iCount);

            if (item.InstanceFilter.KeywordChanceA.allocator.data != 0)
            {
                BSScrapArrayAllocator_Deallocate((NiAVObject*)&item.InstanceFilter.KeywordChanceA.allocator);
                item.InstanceFilter.KeywordChanceA.size = 0;
            }
            BSTArrayBase_dtor(&item.InstanceFilter.KeywordChanceA.size);
            ContainerItemExtra_dtor(&item.ItemExtra);
        }

        uint32_t cleanupCount = calcedobjA.size;
        CALCED_OBJECT* cleanupData = (CALCED_OBJECT*)calcedobjA.allocator.data;
        if (cleanupData != 0)
        {
            if (cleanupCount != 0)
            {
                uint8_t* cursor = (uint8_t*)cleanupData + 0x50;
                uintptr_t remaining = cleanupCount;
                do
                {
                    if (*(uint64_t*)(cursor - 0x10) != 0)
                    {
                        BSScrapArrayAllocator_Deallocate((NiAVObject*)(cursor - 0x18));
                        *(uint32_t*)cursor = 0;
                    }
                    BSTArrayBase_dtor(cursor);
                    ContainerItemExtra_dtor(cursor - 0x38);
                    cursor += 0x58;
                    --remaining;
                } while (remaining != 0);
            }
            BSScrapArrayAllocator_Deallocate((NiAVObject*)&calcedobjA.allocator);
            calcedobjA.size = 0;
        }
        BSTArrayBase_dtor(&calcedobjA.size);
    }
    else
    {
        BGSTypedFormValuePair_SetFormValue(*pArray, apForm, (BGSTypedFormValuePair_GetFormValue(*pArray, apForm)) + auiValue);
    }

    return BSContainer::Continue;
}
}   // namespace f4m_1402e8640

// @f4 0x1402e8a40
// <lambda_b5ffa1317ad6589e8baee38b5e83aeb4>::operator()   bgsconstructibleobject.cpp:611
namespace f4m_1402e8a50 {
unsigned GetWorkshopComponentCount(bool flag, unsigned id);
bool ListHasItem_f(void* owner, void* item, unsigned count, void* extra, uint64_t zero, void* other);

struct ComponentCheckClosure {
    bool* flag;
    bool* result;
    void* owner;
    void** extra;
    void** other;

    uint32_t lambda_b5ffa131_op_call(void* item, unsigned id);
};

uint32_t ComponentCheckClosure::lambda_b5ffa131_op_call(void* item, unsigned id) {
    unsigned count = GetWorkshopComponentCount(*flag, id);
    *result = ListHasItem_f(owner, item, count, *extra, 0, *other) && *result;
    return 1;
}
}   // namespace f4m_1402e8a50

// @f4 0x1402e8af0
// <lambda_aa5ef5230115dd9bb3aca6976dacdb7e>::operator()   bgsconstructibleobject.cpp:664
namespace f4m_1402e8b00 {
uint32_t BGSTypedFormValuePair_GetFormValue(uint8_t *, uint8_t *);

int lambda_aa5ef523_op_call(uint64_t *a1,int64_t *a2)
{
    int64_t v1;
    int *v2;

    v1 = *a2;
    if ((v1 != 0) && (*(char *)(v1 + 0x1a) == '#')) {
        v2 = (int *)*a1;
        *v2 = *v2 + (BGSTypedFormValuePair_GetFormValue(*(uint8_t **)(v1 + 0x158),*(uint8_t **)a1[1])) * (int)a2[1];
        if (*(uint32_t *)*a1 >= *(uint32_t *)a1[2]) {
            *(uint8_t *)a1[3] = 1;
            if (*(uint32_t **)a1[4] != (uint32_t *)0x0) {
                **(uint32_t **)a1[4] = 0;
            }
        }
    }
    return *(char *)a1[3] == '\0';
}
}   // namespace f4m_1402e8b00

// @f4 0x1402e8ba0
// <lambda_1db4ba0ee1538f343ec55707fb5f3100>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402e8bb0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1db4ba0e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e8bb0

// @f4 0x1402e8c20
// <lambda_de81b13b6a20e0b52e5a5303fce9f7d0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402e8c30 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_de81b13b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e8c30

// @f4 0x1402e8ca0
// <lambda_5f6ad810946397c1345167bd536d4b64>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402e8cb0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5f6ad810_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e8cb0

// @f4 0x1402e8d10
// <lambda_47fe83b609c20820db59ddad258361cb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402e8d20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_47fe83b6_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402e8d20

// @f4 0x1402e8d60
// <lambda_47fe83b609c20820db59ddad258361cb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402e8d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_47fe83b6(ManagedObject* const& object)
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
}   // namespace f4m_1402e8d70

// @f4 0x1402e8de0
// <lambda_db1d7b134487e4eab6089ae27ff24a74>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402e8df0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_db1d7b13_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402e8df0

// @f4 0x1402e8e00
// <lambda_db1d7b134487e4eab6089ae27ff24a74>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402e8e10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_db1d7b13(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402e8e10

// @f4 0x1402e8e70
// <lambda_c1c634d16456525d45f0215a40f9d602>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402e8e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c1c634d1_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402e8e80

// @f4 0x1402e8ec0
// <lambda_c1c634d16456525d45f0215a40f9d602>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402e8ed0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c1c634d1(ManagedObject* const& object)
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
}   // namespace f4m_1402e8ed0

// @f4 0x1402e8f20
// BSCRC32::CRC<BGSConstructibleObject const *>   bscrc32.h:107
namespace f4m_1402e8f30 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402e8f30

// @f4 0x1402e8f40
// BSCRC32::CRC<BGSConstructibleObject const *>   bscrc32.h:96
namespace f4m_1402e8f50 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1402e8f50

// @f4 0x1402e8f60
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:606
namespace f4m_1402e8f70 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402e8f70(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402e8f70

// @f4 0x1402e9150
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::ComponentFinder>   bstarray.h:688
namespace f4m_1402e9160 {
struct ItemVisitor;
struct Item;
struct ItemEntry
{
    Item* item;
    void* metadata;
};

enum VisitResult
{
    StopVisit,
    ContinueVisit
};

VisitResult ComponentFinder_op_call(ItemVisitor* visitor, const ItemEntry& entry);

struct ItemArray
{
    ItemEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ItemEntry* GetIterator(uint32_t index) const
    {
        ItemEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

VisitResult BSTArray_ForEach_2(const ItemArray* array, ItemVisitor* visitor)
{
    ItemEntry* iterator = array->GetIterator(0);
    ItemEntry* end = array->GetIterator(array->count);
    VisitResult result = ContinueVisit;
    for (; iterator != end; ++iterator)
    {
        result = ComponentFinder_op_call(visitor, *iterator);
        if (result != ContinueVisit)
            break;
    }
    return result;
}
}   // namespace f4m_1402e9160

// @f4 0x1402e91c0
// BGSInventoryList::ForEach<`anonymous namespace'::ComponentFinder>   bgsinventorylist.h:147
namespace f4m_1402e91d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1402e91d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1402e91d0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1402e91d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1402e91d0 {
    explicit ReadLockGuard1402e91d0(ReadWriteLock1402e91d0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1402e91d0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1402e91d0* lock;
};

struct Collection1402e91d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1402e91d0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection1402e91d0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard1402e91d0 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_1402e91d0

// @f4 0x1402e9210
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::RecipeFinder>   tesdatahandler.h:384
namespace f4m_1402e9220 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:unsigned char FormType()const{return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this)+26);}};
class BGSListForm:public TESForm {public:int GetItemIndex(const TESForm*)const;};
class BGSConstructibleObject:public TESForm {public:TESForm* CreatedItem()const{return *reinterpret_cast<TESForm*const*>(reinterpret_cast<const char*>(this)+96);}};
namespace {struct RecipeFinder {const TESForm*pSearch;BGSConstructibleObject*pFound;};}template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,F&);
};
// src: PC_PDB_2019 0x1402e9220
template<>void TESDataHandler::ForEachFormOfType<RecipeFinder>(ENUM_FORM_ID type,RecipeFinder&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(form){
   if(form->FormType()==0x8f){
    BGSConstructibleObject*recipe=static_cast<BGSConstructibleObject*>(form);
    TESForm*created=recipe->CreatedItem();
    if(created==functor.pSearch||(created&&created->FormType()==0x5e&&static_cast<BGSListForm*>(created)->GetItemIndex(functor.pSearch)>=0))functor.pFound=recipe;
   }
   result=static_cast<BSContainer::ForEachResult>(functor.pFound==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_1402e9220

// @f4 0x1402e92c0
// BGSListForm::ForEachInList<<lambda_a1d85e8cc10fb4ab2a68db96c53ecb89> >   bgslistform.h:75
namespace f4m_1402e92d0 {
class TESForm;

void TESForm_SetInGameFormFlags(TESForm* form, uint16_t flags, bool set);

struct FormArray {
    TESForm** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    TESForm** begin() const { return size == 0 ? nullptr : data; }
    TESForm** end() const { return size == 0 ? nullptr : data + size; }
};

class BGSListForm {
public:
    void BGSListForm_ForEachInList();

    uint8_t list[0x20];
    FormArray forms;
};

void BGSListForm::BGSListForm_ForEachInList()
{
    for (TESForm* form : forms) {
        if (form) {
            TESForm_SetInGameFormFlags(form, 1, true);
        }
    }
}
}   // namespace f4m_1402e92d0

// @f4 0x1402e9320
// BGSTypedFormValuePair::ForEachPair<<lambda_8bb27b987a6518944df043b7781db135> >   tesform.h:1571
namespace f4m_1402e9330 {
extern "C" int lambda_8bb27b98_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_2(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_8bb27b98_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_1402e9330

// @f4 0x1402e9390
// BGSTypedFormValuePair::ForEachPair<<lambda_b5ffa1317ad6589e8baee38b5e83aeb4> >   tesform.h:1571
namespace f4m_1402e93a0 {
class TESForm;
class BGSInventoryList;
struct ItemTupleArray;
unsigned int GetWorkshopComponentCount(bool,unsigned int);
bool ListHasItem(BGSInventoryList&,TESForm*,unsigned int,ItemTupleArray*,unsigned int*,void*);
template<class A,class B>struct BSTTuple {A first;B second;};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
namespace BGSTypedFormValuePair {
union SharedVal {unsigned int i;float f;};
template<class F>void ForEachPair(const F&,const BSTArray<BSTTuple<TESForm*,SharedVal> >*);
}
struct WorkshopInventoryVisitor {
 const bool& useWorkshopCounts;bool& result;BGSInventoryList& inventory;ItemTupleArray*& tuples;void*& context;
 void operator()(TESForm* form,BGSTypedFormValuePair::SharedVal value)const {
  unsigned int count=GetWorkshopComponentCount(useWorkshopCounts,value.i);
  result=ListHasItem(inventory,form,count,tuples,0,context)&&result;
 }
};
// src: PC_PDB_2019 0x1402e93a0
// src: reasoned name for inventory-validation callback captures
namespace BGSTypedFormValuePair {
template<>
void ForEachPair<WorkshopInventoryVisitor>(const WorkshopInventoryVisitor& arFunc,const BSTArray<BSTTuple<TESForm*,SharedVal> >* apPairs) {
 if(apPairs){
  BSTArrayConstIterator<BSTTuple<TESForm*,SharedVal> > current=apPairs->begin();const BSTTuple<TESForm*,SharedVal>* end=apPairs->end();
  for(;current!=end;++current)arFunc((*current).first,(*current).second);
 }
}
}
}   // namespace f4m_1402e93a0

// @f4 0x1402e9460
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:342
namespace f4m_1402e9470 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1402e9470

// @f4 0x1402e94e0
// TESFile::GetChunkFormID<BGSArtObject>   tesfile.h:600
namespace f4m_1402e94f0 {
extern "C" bool TESFile_GetChunkData(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1402e94f0

// @f4 0x1402e9540
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTable   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402e9550 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1402e9550
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402e9600
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:438
namespace f4m_1402e9610 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402e9610

// @f4 0x1402e9770
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTable   bstscattertable.h:1058
namespace f4m_1402e9780 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1402e9780

// @f4 0x1402e9820
// BSScrapArray<CALCED_OBJECT>::BSScrapArray<CALCED_OBJECT>   bsscraparray.inl:23
namespace f4m_1402e9830 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402e9830 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402e9830* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402e9830* Cls1402e9830::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402e9830

// @f4 0x1402e9850
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1402e9860 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402e9860 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402e9860* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402e9860* Cls1402e9860::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402e9860

// @f4 0x1402e99c0
// ConcreteFormFactory<BGSConstructibleObject,143>::ConcreteFormFactory<BGSConstructibleObject,143>   tesform.h:206
namespace f4m_1402e99d0 {
class TESForm;
class BGSConstructibleObject;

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
ConcreteFormFactory<BGSConstructibleObject, 143>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(143, this);
}
}   // namespace f4m_1402e99d0

// @f4 0x1402e9a70
// BGSTypedKeywordValueArray<9>::~BGSTypedKeywordValueArray<9>   bgskeyword.h:377
namespace f4m_1402e9a80 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_dtor(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402e9a80

// @f4 0x1402e9b30
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTable   bstscattertable.h:1024
namespace f4m_1402e9b40 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1402e9b40

// @f4 0x1402e9c30
// ConcreteFormFactory<BGSConstructibleObject,143>::~ConcreteFormFactory<BGSConstructibleObject,143>   tesform.h:207
namespace f4m_1402e9c40 {
class TESForm;
class BGSConstructibleObject;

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
ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(143);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402e9c40

// @f4 0x1402e9d00
// `anonymous namespace'::ComponentFinder::operator()   bgsconstructibleobject.cpp:415
namespace f4m_1402e9d10 {
class TESBoundObject : public TESForm {
public:
  char boundObjectData[0x48];
};
class TESObjectMISC : public TESBoundObject {
public:
  char miscComponents[0xf0];
  void *pComponentDataA;
  void *GetComponentData() const { return pComponentDataA; }
};
class BGSComponent : public TESBoundObject {
public:
  char componentData[0x30];
  TESObjectMISC *pScrapItem;
};
class ExtraDataList;
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  TESBoundObject *GetObject() const { return pObject; }
};

struct OwnedItem {
  TESBoundObject *first;
  unsigned int second;
  OwnedItem(TESBoundObject *apFirst, unsigned int auiSecond) : first(apFirst), second(auiSecond) {}
  OwnedItem(const OwnedItem &arOther) : first(arOther.first), second(arOther.second) {}
  OwnedItem &operator=(const OwnedItem &arOther) {
    if (&arOther != this) {
      first = arOther.first;
      second = arOther.second;
    }
    return *this;
  }
};

struct OwnedItemArray : BSScrapArrayAllocator, BSTArrayBase {
  OwnedItem &operator[](unsigned int index) {
    return static_cast<OwnedItem *>(data)[index];
  }
};

namespace BSContainer { enum ForEachResult : int { kStop, kContinue }; }

class ComponentFinder {
  BGSComponent *pComponent;
  OwnedItemArray *pOut;
  void *pPairs;
  unsigned int requested;
  unsigned int remaining;
  bool bMatch;

public:
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
};

// Each method call passes the object first. The pair lookup and array insertion pass only pointers to their containers.
extern const ExtraDataList *BGSInventoryItem_GetExtraDataAt(const BGSInventoryItem *self, unsigned int auiIndex);
extern bool ExtraDataList_HasQuestObjectAlias(const ExtraDataList *self);
extern unsigned int BGSTypedFormValuePair_GetFormValue(void *apPairs, const TESForm *apForm);
extern unsigned int BGSInventoryItem_SumStackCounts(const BGSInventoryItem *self);
extern unsigned int BSTArray_Add(void *self, TESBoundObject *aP0, unsigned int aP1);

// src: PC_PDB_2019 0x1402e9d10
BSContainer::ForEachResult ComponentFinder::operator()(const BGSInventoryItem &arItem) {
  if (arItem.GetObject() && arItem.GetObject()->cFormType == 0x23 &&
      !ExtraDataList_HasQuestObjectAlias(BGSInventoryItem_GetExtraDataAt(&arItem, 0)) &&
      bMatch == (pComponent->pScrapItem == arItem.GetObject())) {
    unsigned int uiScale = BGSTypedFormValuePair_GetFormValue(
        static_cast<TESObjectMISC *>(arItem.GetObject())->GetComponentData(), pComponent);
    if (uiScale) {
      unsigned int alreadyCounted;
      unsigned int &itemCredit = alreadyCounted;
      unsigned int uiCount = BGSInventoryItem_SumStackCounts(&arItem);
      itemCredit = 0;
      if (pPairs)
        itemCredit = BGSTypedFormValuePair_GetFormValue(pPairs, arItem.GetObject());
      uiCount -= alreadyCounted;
      unsigned int uiNeeded = uiCount * uiScale;
      if (remaining > uiNeeded) {
        remaining -= uiNeeded;
      } else {
        uiCount = remaining / uiScale;
        if (remaining % uiScale)
          ++uiCount;
        remaining = 0;
      }
      OwnedItemArray *items = pOut;
      if (items) {
        TESBoundObject *pFind = arItem.GetObject();
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < items->size && uiIndex == 0xffffffff; ++i) {
          if (pFind == (*items)[i].first)
            uiIndex = i;
        }
        if (uiIndex != 0xffffffff) {
          OwnedItem data((*items)[uiIndex].first, uiCount + alreadyCounted);
          if ((*items)[uiIndex].second < data.second)
            (*items)[uiIndex] = data;
        } else {
          BSTArray_Add(items, arItem.GetObject(), uiCount);
        }
      }
    }
  }
  return static_cast<BSContainer::ForEachResult>(remaining > 0);
}
}   // namespace f4m_1402e9d10

// @f4 0x1402e9e70
// `anonymous namespace'::RecipeFinder::operator()   bgsconstructibleobject.cpp:339
namespace f4m_1402e9e80 {
extern "C" int BGSListForm_GetItemIndex(void* a, void* b);

struct Cls_1402e9e80 {
    void* unk00;
    void* unk08;
};

extern "C" bool RecipeFinder_op_call(Cls_1402e9e80* self, void* arg)
{
    if (arg != nullptr) {
        if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(arg) + 0x1a) == 0x8f) {
            void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(arg) + 0x60);
            void* q = self->unk00;
            if (p == q) {
                self->unk08 = arg;
            } else if (p != nullptr) {
                if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x1a) == 0x5e) {
                    if (BGSListForm_GetItemIndex(p, q) >= 0) {
                        self->unk08 = arg;
                    }
                }
            }
        }
    }
    return self->unk08 == nullptr;
}
}   // namespace f4m_1402e9e80

// @f4 0x1402e9ec4
// ??_EBGSConstructibleObject@@WCA@EAAPEAXI@Z
namespace f4m_1402e9ed4 {
// src: RTTI, secondary base of BGSConstructibleObject
class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    virtual ~BGSPickupPutdownSounds();
};

// src: RTTI, BGSConstructibleObject and its first two bases
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds
{
public:
    BGSConstructibleObject();
    virtual ~BGSConstructibleObject();
};

// src: RTTI, the secondary vtable supplies the deleting destructor thunk.
BGSConstructibleObject::BGSConstructibleObject()
{
}
}   // namespace f4m_1402e9ed4

// @f4 0x1402e9ed0
// ??_EBGSConstructibleObject@@WDI@EAAPEAXI@Z
namespace f4m_1402e9ee0 {
struct BGSConstructibleObjectPrimaryBase_1402e9ee0 {
    virtual ~BGSConstructibleObjectPrimaryBase_1402e9ee0();
    char pad[0x30];
};

struct BGSConstructibleObjectSecondaryBase_1402e9ee0 {
    virtual ~BGSConstructibleObjectSecondaryBase_1402e9ee0();
};

class BGSConstructibleObject : public BGSConstructibleObjectPrimaryBase_1402e9ee0, public BGSConstructibleObjectSecondaryBase_1402e9ee0 {
public:
    // src: RTTI 0x1402e9ee0
    virtual ~BGSConstructibleObject();
};


template <class T>
void InstantiateVtable_1402e9ee0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1402e9ee0<BGSConstructibleObject>();
}   // namespace f4m_1402e9ee0

// @f4 0x1402e9ee0
// BSTScatterTableEntry<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402e9ef0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402e9ef0

// @f4 0x1402e9f30
// ConcreteFormFactory<BGSConstructibleObject,143>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e9f40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSConstructibleObject;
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

ConcreteFormFactory<BGSConstructibleObject, 143>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSConstructibleObject, 143>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e9f40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e9fa0
// ConcreteObjectFormFactory<BGSConstructibleObject,143,63,1>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e9fb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSConstructibleObject;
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

ConcreteFormFactory<BGSConstructibleObject, 143>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSConstructibleObject, 143>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e9fb0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ea010
// BGSConstructibleObject::`scalar deleting destructor'
namespace f4m_1402ea020 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSConstructibleObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSConstructibleObject_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSConstructibleObject_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402ea020

// @f4 0x1402ea070
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402ea080 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>: one slot of the hash table.
struct BGSConstructibleObjectBGSArtObjectEntry {
    void* key;
    void* value;
    BGSConstructibleObjectBGSArtObjectEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>>
struct BGSConstructibleObjectBGSArtObjectEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSConstructibleObjectBGSArtObjectEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSConstructibleObjectBGSArtObjectEntry), 0, false);
}
}   // namespace f4m_1402ea080

// @f4 0x1402ea0d0
// BGSTypedKeywordValueArray<9>::Clear   bgskeyword.h:383
namespace f4m_1402ea0e0 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_Clear(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402ea0e0

// @f4 0x1402ea150
// ConcreteFormFactory<BGSConstructibleObject,143>::Create   tesform.h:210
namespace f4m_1402ea160 {
class MemoryManager;
class BGSConstructibleObject;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSConstructibleObject* BGSConstructibleObject_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSConstructibleObject, static_cast<ENUM_FORM_ID>(143)> {
public:
    virtual BGSConstructibleObject* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
BGSConstructibleObject* ConcreteFormFactory<BGSConstructibleObject, static_cast<ENUM_FORM_ID>(143)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x88;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSConstructibleObject_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402ea160

// @f4 0x1402ea1a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402ea1b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402ea1b0

// @f4 0x1402ea210
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:301
namespace f4m_1402ea220 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1402ea220

// @f4 0x1402ea270
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTable   bstscattertable.h:1133
namespace f4m_1402ea280 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1402ea280
{
    uint64_t key;
    uint64_t value;
    HashEntry_1402ea280* next;
};

struct HashMap_1402ea280
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1402ea280* sentinel;
    uint64_t unk18;
    HashEntry_1402ea280* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1402ea280* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1402ea280* found = nullptr;
    if (map->entries) {
        HashEntry_1402ea280* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1402ea280

// @f4 0x1402ea310
// ConcreteFormFactory<BGSConstructibleObject,143>::GetFormID   tesform.h:219
namespace f4m_1402ea320 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSConstructibleObjectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8f);
}
}   // namespace f4m_1402ea320

// @f4 0x1402ea320
// ConcreteFormFactory<BGSConstructibleObject,143>::GetFormName   tesform.h:215
namespace f4m_1402ea330 {
struct Object_1402ea330
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_GetFormName(const Object_1402ea330* object)
{
    return object->value;
}
}   // namespace f4m_1402ea330

// @f4 0x1402ea330
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:236
namespace f4m_1402ea340 {
// BSTScatterTableEntry<BGSConstructibleObject*, BGSArtObject*>: one slot of the hash table.
struct BGSConstructibleObjectBGSArtObjectEntry {
    void* key;
    void* value;
    BGSConstructibleObjectBGSArtObjectEntry* next;
};

// BSTScatterTableKernel for keys BGSConstructibleObject* and values BGSArtObject*: the counts of a hash table.
struct BGSConstructibleObjectBGSArtObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSConstructibleObjectBGSArtObjectEntry* BSTScatterTableKernel_GetNewEntry(BGSConstructibleObjectBGSArtObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSConstructibleObjectBGSArtObjectEntry* BGSConstructibleObjectBGSArtObjectEntryKernel::BSTScatterTableKernel_GetNewEntry(BGSConstructibleObjectBGSArtObjectEntry* entries)
{
    BGSConstructibleObjectBGSArtObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402ea340

// @f4 0x1402ea390
// ConcreteObjectFormFactory<BGSConstructibleObject,143,63,1>::GetObjectCategory   tesform.h:235
namespace f4m_1402ea3a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSConstructibleObjectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1402ea3a0

// @f4 0x1402ea3a0
// ConcreteObjectFormFactory<BGSConstructibleObject,143,63,1>::GetObjectName   tesform.h:233
namespace f4m_1402ea3b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ea3b0

// @f4 0x1402ea3b0
// ConcreteObjectFormFactory<BGSConstructibleObject,143,63,1>::GetObjectType   tesform.h:234
namespace f4m_1402ea3c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSConstructibleObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSConstructibleObjectFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3f);
}
}   // namespace f4m_1402ea3c0

// @f4 0x1402ea3c0
// BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>::Hash   bstscattertable.h:1634
namespace f4m_1402ea3d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1402ea3d0

// @f4 0x1402ea460
// BGSTypedKeywordValue<9>::Load   bgskeyword.h:261
namespace f4m_1402ea470 {
// BGSTypedKeywordValue_Load: resolves a keyword form ID read from a file (adjusted for the file) and stores
// the keyword's type-9 index in this record. The raw ID doubles as the keyword pointer until it is
// resolved (the original keeps both in one form-or-ID slot).

class BGSKeyword : public TESForm
{
};

class TESFile;

void* TESForm_GetFile(TESFile* a_file, int a_index);
void TESForm_AddCompileIndex(uint32_t* a_formID, void* a_fileInfo);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);
uint16_t BGSKeyword_GetIndexForTypedKeyword(BGSKeyword* a_keyword, uint32_t a_type);

struct KeywordIndexRecord
{
    void BGSTypedKeywordValue_Load(uint32_t a_formID, TESFile* a_file);

    uint16_t index;
};

void KeywordIndexRecord::BGSTypedKeywordValue_Load(uint32_t a_formID, TESFile* a_file)
{
    BGSKeyword* keyword = reinterpret_cast<BGSKeyword*>(static_cast<uint64_t>(a_formID));
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uint64_t>(keyword));
    if (formID && a_file) {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(a_file, -1));
        keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(formID));
    }
    if (keyword) {
        index = BGSKeyword_GetIndexForTypedKeyword(keyword, 9);
    }
}
}   // namespace f4m_1402ea470

// @f4 0x1402ea680
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:148
namespace f4m_1402ea690 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402ea690

// @f4 0x1402ea690
// `anonymous namespace'::RecipeFinder::QFound   bgsconstructibleobject.cpp:356
namespace f4m_1402ea6a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* RecipeFinder_QFound(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ea6a0

// @f4 0x1402ea6a0
// `anonymous namespace'::ComponentFinder::QHasRequired   bgsconstructibleobject.cpp:479
namespace f4m_1402ea6b0 {
struct Obj {
    char m_pad_0x0[0x1c];
    int m_value;
};

bool ComponentFinder_QHasRequired(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1402ea6b0

// @f4 0x1402ea6b0
// BSTScatterTableDefaultKVStorage<BGSConstructibleObject const *,BGSArtObject *>::QKey   bstscattertable.h:1615
namespace f4m_1402ea6c0 {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1402ea6c0

// @f4 0x1402ea6c0
// BSTScatterTableEntry<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402ea6d0 {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1402ea6d0

// @f4 0x1402ea6d0
// `anonymous namespace'::ComponentFinder::QStillNeeded   bgsconstructibleobject.cpp:478
namespace f4m_1402ea6e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402ea6e0 {
    uint8_t unknown0[28];
    int value;
};

// Reads the value through argument 1.
int ComponentFinder_QStillNeeded(Owner_1402ea6e0* p) { return p->value; }
}   // namespace f4m_1402ea6e0

// @f4 0x1402ea6e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:163
namespace f4m_1402ea6f0 {
// src: reasoned name

extern unsigned char DAT_1436e1850[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e1850;
}
}   // namespace f4m_1402ea6f0

// @f4 0x1402ea6f0
// BSTScatterTableDefaultKVStorage<BGSConstructibleObject const *,BGSArtObject *>::QValue   bstscattertable.h:1616
namespace f4m_1402ea700 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402ea700

// @f4 0x1402ea700
// BSTScatterTableEntry<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402ea710 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402ea710

// @f4 0x1402ea710
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTable   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402ea720 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402ea720
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402ea820
// BSTHashMapBase<BSTHashMapTraits<BGSConstructibleObject const *,BGSArtObject *,BSTDefaultScatterTable<BGSConstructibleObject const *,BGSArtObject *> > >::Remove   bsthashmap.h:238
namespace f4m_1402ea830 {
struct StringTableEntry;

struct StringTable
{
    uint32_t storageFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringTableEntry* chainEnd;
    void* allocator;
    StringTableEntry* entries;
};

struct StringRegistry
{
    void* owner;
    StringTable table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(StringTable* table, StringTableEntry* entries, uint32_t hash,
                  const char* const* key, bool* removed);

bool BSTHashMapBase_Remove(StringRegistry* registry, const char* const* key)
{
    StringTable* table = &registry->table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_1402ea830

// @f4 0x1402ea870
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:691
namespace f4m_1402ea880 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1402ea880

// @f4 0x1402ea890
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTable   bstscattertable.h:1159
namespace f4m_1402ea8a0 {
// Helpers from the engine, bound by their addresses.
void BSCRC32_GenerateCRC(uint64_t* out, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* buckets, uint32_t hash, const uint64_t* key, void* out);

// Layout of the map-like object: the bucket array lives at offset 0x20.
struct MapLike {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* buckets;
};

// Removes the entry for a key and reports whether it was present.
bool BSTScatterTableBase_RemoveImpl(MapLike* self, const uint64_t* key) {
    uint32_t removed;
    uint64_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(self, self->buckets, (uint32_t)hash, key, &removed);
}
}   // namespace f4m_1402ea8a0

// @f4 0x1402ea910
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTab   bstscattertable.h:370
namespace f4m_1402ea920 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402ea920

// @f4 0x1402eaa60
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSArtObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatterTable   bstscattertable.h:1077
namespace f4m_1402eaa70 {
struct HashMap_1402eaa70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402eaa70* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402eaa70* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1402eaa70* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402eaa70

// @f4 0x1429c1250
// `dynamic initializer for 'CraftedItemDLC03_DO''   bgsconstructibleobject.cpp:56
namespace f4m_1429c1260 {
extern unsigned char CraftedItemDLC03_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CraftedItemDLC03_DO();

void init_CraftedItemDLC03_DO()
{
    BGSDefaultObject_ctor(CraftedItemDLC03_DO_f, "CraftedItemDLC03_DO", 4, "Keyword to designate an item that can be crafted in Far Harbor.");
    atexit_f(destroy_CraftedItemDLC03_DO);
}
}   // namespace f4m_1429c1260

// @f4 0x1429c1290
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c12a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c12a0

// @f4 0x1429c12b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c12c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c12c0

// @f4 0x1429c12d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c12e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c12e0

// @f4 0x1429c12e0
// `dynamic initializer for 'NukaColaRecipe_DO''   bgsconstructibleobject.cpp:57
namespace f4m_1429c12f0 {
extern unsigned char NukaColaRecipe_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_NukaColaRecipe_DO();

void init_NukaColaRecipe_DO()
{
    BGSDefaultObject_ctor(NukaColaRecipe_DO_f, "NukaColaRecipe_DO", 4, "Keyword designating a recipe for a Nuka Cola flavor");
    atexit_f(destroy_NukaColaRecipe_DO);
}
}   // namespace f4m_1429c12f0

// @f4 0x1429c1320
// `anonymous namespace'::`dynamic initializer for 'RecipeMenuArtMap''   bgsconstructibleobject.cpp:50
namespace f4m_1429c1330 {
extern uint8_t destroy_RecipeMenuArtMap;
void* atexit_f(void*);

void* init_RecipeMenuArtMap(void) {
    return atexit_f(&destroy_RecipeMenuArtMap);
}
}   // namespace f4m_1429c1330

// @f4 0x1429c1330
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c1340 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c1340

// @f4 0x1429c1350
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c1360 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c1360

// @f4 0x1429c1370
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c1380 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c1380

// @f4 0x1429c1390
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c13a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c13a0

// @f4 0x1429c13b0
// `anonymous namespace'::`dynamic initializer for 'iCraftingAptitudeComponentPrimary''   bgsconstructibleobject.cpp:46
namespace f4m_1429c13c0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e17d8[];
void SettingT_InitCollection();
void destroy_iCraftingAptitudeComponentPrimary();
int atexit_f(void (*callback)());

// src: string iCraftingAptitudeComponentPrimary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentPrimary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e17d8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iCraftingAptitudeComponentPrimary);
}
}   // namespace f4m_1429c13c0

// @f4 0x1429c1410
// `anonymous namespace'::`dynamic initializer for 'iCraftingAptitudeComponentSecondary''   bgsconstructibleobject.cpp:47
namespace f4m_1429c1420 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e17f0[];
void SettingT_InitCollection();
void destroy_iCraftingAptitudeComponentSecondary();
int atexit_f(void (*callback)());

// src: string iCraftingAptitudeComponentSecondary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentSecondary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e17f0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iCraftingAptitudeComponentSecondary);
}
}   // namespace f4m_1429c1420

// @f4 0x1429c1470
// `anonymous namespace'::`dynamic initializer for 'iCraftingAptitudeComponentTertiary''   bgsconstructibleobject.cpp:48
namespace f4m_1429c1480 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436e1808[];
void SettingT_InitCollection();
void destroy_iCraftingAptitudeComponentTertiary();
int atexit_f(void (*callback)());

// src: string iCraftingAptitudeComponentTertiary; registers the game setting and its exit handler.
int RegisterICraftingAptitudeComponentTertiary() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436e1808);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iCraftingAptitudeComponentTertiary);
}
}   // namespace f4m_1429c1480

// @f4 0x1429c14d0
// `anonymous namespace'::`dynamic initializer for 'sConstructibleFactory''   bgsconstructibleobject.cpp:44
namespace f4m_1429c14e0 {
extern void* sConstructibleFactory_f;
extern void* DAT_142c6fbc8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sConstructibleFactory();
int atexit_f(void (*apFunc)());

void init_sConstructibleFactory()
{
	IFormFactory_RegisterFormFactory(0x8f, &sConstructibleFactory_f);
	sConstructibleFactory_f = DAT_142c6fbc8;
	atexit_f(destroy_sConstructibleFactory);
}
}   // namespace f4m_1429c14e0

// @f4 0x1429c1500
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c1510 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e2f54;
extern "C" float DAT_1458e2f58;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e2f54 = v;
    DAT_1458e2f58 = v;
}
}   // namespace f4m_1429c1510

// @f4 0x1429c1530
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c1540 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e2f44;
extern "C" float DAT_1458e2f48;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e2f44 = v;
    DAT_1458e2f48 = v;
}
}   // namespace f4m_1429c1540

// @f4 0x142b62990
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b629a0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b629a0

// @f4 0x142b62a30
// `dynamic atexit destructor for 'CraftedItemDLC03_DO''
namespace f4m_142b62a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CraftedItemDLC03_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CraftedItemDLC03_DO() { BGSDefaultObject_dtor(&CraftedItemDLC03_DO_f); }
}   // namespace f4m_142b62a40

// @f4 0x142b62a40
// `dynamic atexit destructor for 'NukaColaRecipe_DO''
namespace f4m_142b62a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NukaColaRecipe_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_NukaColaRecipe_DO() { BGSDefaultObject_dtor(&NukaColaRecipe_DO_f); }
}   // namespace f4m_142b62a50

// @f4 0x142b62a50
// `anonymous namespace'::`dynamic atexit destructor for 'RecipeMenuArtMap''
namespace f4m_142b62a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e1828;
void BSTScatterTableBase_dtor(void *object);

void destroy_RecipeMenuArtMap_2() { BSTScatterTableBase_dtor(&DAT_1436e1828); }
}   // namespace f4m_142b62a60

// @f4 0x142b62a60
// `anonymous namespace'::`dynamic atexit destructor for 'iCraftingAptitudeComponentPrimary''
namespace f4m_142b62a70 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436e17d8;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void destroy_iCraftingAptitudeComponentPrimary()
{
    DAT_1436e17d8.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e17d8);
    Setting_dtor(&DAT_1436e17d8);
}
}   // namespace f4m_142b62a70

// @f4 0x142b62aa0
// `anonymous namespace'::`dynamic atexit destructor for 'iCraftingAptitudeComponentSecondary''
namespace f4m_142b62ab0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iCraftingAptitudeComponentSecondary" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e17f0;

void SettingDestructor_iCraftingAptitudeComponentSecondary()
{
    DAT_1436e17f0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436e17f0);

    Setting_dtor(&DAT_1436e17f0);
}
}   // namespace f4m_142b62ab0

// @f4 0x142b62ae0
// `anonymous namespace'::`dynamic atexit destructor for 'iCraftingAptitudeComponentTertiary''
namespace f4m_142b62af0 {
struct Setting;
struct GameSettingCollection;

extern "C" {
void SettingT_InitCollection();
void Setting_dtor(Setting* pSetting);
extern const unsigned char DAT_142c4a918[];
extern GameSettingCollection* SettingT_pCollection;
extern Setting DAT_1436e1808;
}

// Global setting object; only its vftable pointer is touched here. // src: PDB 1.10.155
struct Setting {
    const void* __vftable;
};

// Game setting collection; Remove is the third virtual slot (offset 0x10). // src: PDB 1.10.155
struct GameSettingCollection {
    virtual void slot0();
    virtual void slot1();
    virtual void Remove(Setting* pSetting);
};

// dynamic atexit destructor for iCraftingAptitudeComponentTertiary // src: PDB 1.10.155
void destroy_iCraftingAptitudeComponentTertiary()
{
    DAT_1436e1808.__vftable = DAT_142c4a918;
    SettingT_InitCollection();
    GameSettingCollection* pCollection = SettingT_pCollection;
    pCollection->Remove(&DAT_1436e1808);
    Setting_dtor(&DAT_1436e1808);
}
}   // namespace f4m_142b62af0
