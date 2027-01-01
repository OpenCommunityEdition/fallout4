#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x14038e030
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14038e040 {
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
}   // namespace f4m_14038e040

// @f4 0x14038e050
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14038e060 {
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
}   // namespace f4m_14038e060

// @f4 0x14038e090
// BGSReferenceGroup::BGSReferenceGroup   bgsreferencegroup.cpp:33
namespace f4m_14038e0a0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* DAT_142c83fc8[];
void TESForm_ctor(Object* apThis);

Object* BGSReferenceGroup_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142c83fc8;
	apThis->uiValue = 0x8c;
	return apThis;
}
}   // namespace f4m_14038e0a0

// @f4 0x14038e0e0
// BGSReferenceGroup::Load   bgsreferencegroup.cpp:44
namespace f4m_14038e0f0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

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

// src: PC_PDB_2019
class BGSReferenceGroup : public TESForm
{
public:
    virtual bool Load(TESFile* file);
};

// src: PC_PDB_2019 (BGSReferenceGroup::Load)
bool BGSReferenceGroup::Load(TESFile* file)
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
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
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
}   // namespace f4m_14038e0f0

// @f4 0x14038e2a0
// BGSReferenceGroup::InitItemImpl   bgsreferencegroup.cpp:105
namespace f4m_14038e2b0 {
// BGSReferenceGroup, virtual function slot 22 (src: pack metadata / RTTI).
struct BGSReferenceGroup {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;

    int TESForm_SetInitialized(bool arg);
    int BGSReferenceGroup_InitItemImpl();
};

int BGSReferenceGroup::BGSReferenceGroup_InitItemImpl() {
    uint32_t v = flags >> 3;
    if (v & 1)
        return (int)v;
    return TESForm_SetInitialized(true);
}
}   // namespace f4m_14038e2b0

// @f4 0x14038e2c0
// <lambda_88395aeeade9663d2242edb58a63dae0>::<lambda_88395aeeade9663d2242edb58a63dae0>   bsqueuedresourcecollection.h:216
namespace f4m_14038e2d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_88395aee_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14038e2d0

// @f4 0x14038e2d0
// <lambda_88395aeeade9663d2242edb58a63dae0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14038e2e0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_88395aee_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14038e2e0

// @f4 0x14038e350
// <lambda_3a8eca26a5459eab05389e8d6cc3ed03>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14038e360 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3a8eca26_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14038e360

// @f4 0x14038e3e0
// <lambda_5e5eb0bb5ce968c2b2128d2eaf0cd7a4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14038e3f0 {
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

bool lambda_5e5eb0bb_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14038e3f0

// @f4 0x14038e430
// <lambda_5e5eb0bb5ce968c2b2128d2eaf0cd7a4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14038e440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5e5eb0bb(ManagedObject* const& object)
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
}   // namespace f4m_14038e440

// @f4 0x14038e4b0
// <lambda_8e2cf8270c1678f710fd5859bfe4296b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14038e4c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_8e2cf827_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14038e4c0

// @f4 0x14038e4d0
// <lambda_8e2cf8270c1678f710fd5859bfe4296b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14038e4e0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8e2cf827(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14038e4e0

// @f4 0x14038e500
// ConcreteFormFactory<BGSReferenceGroup,140>::ConcreteFormFactory<BGSReferenceGroup,140>   tesform.h:206
namespace f4m_14038e510 {
class TESForm;
class BGSReferenceGroup;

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
ConcreteFormFactory<BGSReferenceGroup, 140>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(140, this);
}
}   // namespace f4m_14038e510

// @f4 0x14038e570
// ConcreteFormFactory<BGSReferenceGroup,140>::~ConcreteFormFactory<BGSReferenceGroup,140>   tesform.h:207
namespace f4m_14038e580 {
class TESForm;
class BGSReferenceGroup;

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
ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(140);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14038e580

// @f4 0x14038e5d0
// ConcreteFormFactory<BGSReferenceGroup,140>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038e5e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSReferenceGroup;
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

ConcreteFormFactory<BGSReferenceGroup, 140>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSReferenceGroup, 140>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038e5e0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038e640
// ConcreteObjectFormFactory<BGSReferenceGroup,140,104,9>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038e650 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSReferenceGroup;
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

ConcreteFormFactory<BGSReferenceGroup, 140>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSReferenceGroup, 140>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038e650
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038e6b0
// BGSReferenceGroup::`scalar deleting destructor'
namespace f4m_14038e6c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSReferenceGroup, vtable slot 0 is its scalar deleting destructor)
class BGSReferenceGroup
{
public:
	virtual ~BGSReferenceGroup() { TESForm_dtor(this); }

	void* BGSReferenceGroup_scalar_deleting_destructor(unsigned int flags);
};

void* BGSReferenceGroup::BGSReferenceGroup_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSReferenceGroup::~BGSReferenceGroup();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14038e6c0

// @f4 0x14038e710
// ConcreteFormFactory<BGSReferenceGroup,140>::Create   tesform.h:210
namespace f4m_14038e720 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern const void* const DAT_142c83fc8;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct BGSReferenceGroup
{
	const void* const* vtable;
	void* unk08;
	uint32_t unk10;
	uint32_t unk14;
	uint16_t unk18;
	uint8_t formType;
	uint8_t unk1B;
	uint32_t unk1C;
};

void TESForm_ctor(BGSReferenceGroup* a_form);

BGSReferenceGroup* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	BGSReferenceGroup* form = static_cast<BGSReferenceGroup*>(DAT_1438cc980.Allocate(sizeof(BGSReferenceGroup), 0, false));
	if (form)
	{
		TESForm_ctor(form);
		form->formType = 0x8C;
		form->vtable = &DAT_142c83fc8;
		return form;
	}
	return 0;
}
}   // namespace f4m_14038e720

// @f4 0x14038e780
// ConcreteFormFactory<BGSReferenceGroup,140>::GetFormID   tesform.h:219
namespace f4m_14038e790 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReferenceGroupFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8c);
}
}   // namespace f4m_14038e790

// @f4 0x14038e790
// ConcreteFormFactory<BGSReferenceGroup,140>::GetFormName   tesform.h:215
namespace f4m_14038e7a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038e7a0

// @f4 0x14038e7a0
// ConcreteObjectFormFactory<BGSReferenceGroup,140,104,9>::GetObjectCategory   tesform.h:235
namespace f4m_14038e7b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReferenceGroupFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_14038e7b0

// @f4 0x14038e7b0
// ConcreteObjectFormFactory<BGSReferenceGroup,140,104,9>::GetObjectName   tesform.h:233
namespace f4m_14038e7c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038e7c0

// @f4 0x14038e7c0
// ConcreteObjectFormFactory<BGSReferenceGroup,140,104,9>::GetObjectType   tesform.h:234
namespace f4m_14038e7d0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSReferenceGroupFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x68);
}
}   // namespace f4m_14038e7d0

// @f4 0x1429cb080
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cb090 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cb090

// @f4 0x1429cb090
// `anonymous namespace'::`dynamic initializer for 'sReferenceGroupFactory''   bgsreferencegroup.cpp:21
namespace f4m_1429cb0a0 {
extern void* sReferenceGroupFactory_f;
extern void* DAT_142c84278[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sReferenceGroupFactory();
int atexit_f(void (*apFunc)());

void init_sReferenceGroupFactory()
{
	IFormFactory_RegisterFormFactory(0x8c, &sReferenceGroupFactory_f);
	sReferenceGroupFactory_f = DAT_142c84278;
	atexit_f(destroy_sReferenceGroupFactory);
}
}   // namespace f4m_1429cb0a0
