#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1402d0ea0
// BGSDamageType::BGSDamageType   bgsdamagetype.cpp:54
namespace f4m_1402d0eb0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
};
extern void* DAT_142c6ca98[];
void TESForm_ctor(Object* apThis);

Object* BGSDamageType_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142c6ca98;
	apThis->u1a = 0xc;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1402d0eb0

// @f4 0x1402d0f00
// BGSDamageType::InitializeData   bgsdamagetype.cpp:66
namespace f4m_1402d0f10 {
struct Object_1402d0f10
{
    void BGSDamageType_InitializeData();

    uint8_t unk00[0x20];
    void* first; // 0x20
    void* second; // 0x28
};

// Clears both pointers.
void Object_1402d0f10::BGSDamageType_InitializeData()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_1402d0f10

// @f4 0x1402d0f20
// BGSDamageType::Load   bgsdamagetype.cpp:126
namespace f4m_1402d0f30 {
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
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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
    virtual void vf008();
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

class ActorValueInfo : public TESForm
{
};

struct OldDamageTypeData
{
    uint32_t m_actorValueIndex;
    uint64_t m_spell;
};

struct DamageTypeData
{
    ActorValueInfo* m_resistValue;  // form ID until InitItem
    uint64_t m_spell;
};

void TESFile_GetChunkDataStructStream(TESFile* file, OldDamageTypeData* data);     // reads a DNAM from before form version 78
void TESFile_GetChunkDataStructStream_2(TESFile* file, DamageTypeData* data);        // reads a DNAM
ActorValueInfo* ActorValue_RemapActorValueIndex(uint32_t index);                  // actor value by its old index

class BGSDamageType : public TESForm
{
public:
    bool Load(TESFile* file);

    DamageTypeData m_data;  // 20
};

// src: RTTI (BGSDamageType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSDamageType::Load(TESFile* file)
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
        case CHUNK_DNAM:
            if (file->m_formVersion < 0x4e) {
                OldDamageTypeData old;
                old.m_actorValueIndex = 0;
                old.m_spell = 0;
                TESFile_GetChunkDataStructStream(file, &old);
                ActorValueInfo* resist = ActorValue_RemapActorValueIndex(old.m_actorValueIndex);
                m_data.m_resistValue = (ActorValueInfo*)(uintptr_t)(resist ? resist->m_formID : 0);
                m_data.m_spell = old.m_spell;
            } else {
                TESFile_GetChunkDataStructStream_2(file, &m_data);
            }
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
}   // namespace f4m_1402d0f30

// @f4 0x1402d1160
// BGSDamageType::InitItemImpl   bgsdamagetype.cpp:73
namespace f4m_1402d1170 {
// src: PC_PDB_2019 0x1402d1170
class TESForm{public:virtual~TESForm();unsigned field8,fieldc,flags,field14;void*field18;bool IsDeleted()const{return(flags>>3)&1;}void*TESForm_GetFile(int);void TESForm_SetInitialized(bool);};
class MagicItem:public TESForm{};class ActorValueInfo:public TESForm{};void TESForm_AddCompileIndex(unsigned&,void*);TESForm*TESForm_GetFormByNumericID(unsigned);
class BGSDamageType:public TESForm{public:struct Data{ActorValueInfo*actorValue;MagicItem*spell;}kData;virtual void InitItemImpl();};
void BGSDamageType::InitItemImpl(){if(IsDeleted())return;unsigned id=0;if(kData.spell){id=(unsigned)(uintptr_t)kData.spell;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));kData.spell=dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(id));}}if(kData.actorValue){id=(unsigned)(uintptr_t)kData.actorValue;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));kData.actorValue=dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(id));}}TESForm_SetInitialized(true);}
}   // namespace f4m_1402d1170

// @f4 0x1402d12f0
// <lambda_ab9c63ce37d6629497e9d79d2583464f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402d1300 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ab9c63ce_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402d1300

// @f4 0x1402d1370
// <lambda_47dbc4fc5bd3f3cf4a30d9965d7755a8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402d1380 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_47dbc4fc_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402d1380

// @f4 0x1402d1400
// <lambda_99df84613b3d5ad07bef3c8563ed70fe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402d1410 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_99df8461_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402d1410

// @f4 0x1402d1420
// <lambda_99df84613b3d5ad07bef3c8563ed70fe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402d1430 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_99df8461(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402d1430

// @f4 0x1402d1450
// <lambda_4c6833d9baeb09a8cba875329876daa8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402d1460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4c6833d9_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402d1460

// @f4 0x1402d14a0
// <lambda_4c6833d9baeb09a8cba875329876daa8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402d14b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4c6833d9(ManagedObject* const& object)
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
}   // namespace f4m_1402d14b0

// @f4 0x1402d1500
// TESFile::GetChunkDataStructStream<BGSDamageType::Data>   tesfile.h:638
namespace f4m_1402d1510 {
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct LoadedRange
{
    int64_t base;
    uint64_t length;
};
struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void BSStreamer_ScrapAllocator_Allocate(BufferedSubrecord* buffer);
void BSStreamer_ScrapAllocator_Free(BufferedSubrecord* buffer);
bool TESFile_GetChunkData(PluginFile* file, void* buffer, uint32_t size);

bool TESFile_GetChunkDataStructStream_2(PluginFile* file, LoadedRange* range)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord buffer;
    buffer.storage.size = subrecord.size;
    BSStreamer_ScrapAllocator_Allocate(&buffer);

    buffer.reader.cursor = buffer.storage.data;
    buffer.reader.recordTag = subrecord.recordTag;
    bool loaded = TESFile_GetChunkData(file, buffer.storage.data, buffer.storage.size);
    if (loaded)
    {
        int32_t base = 0;
        uint32_t length = 0;
        buffer.reader.ReadWord(&base);
        buffer.reader.ReadWord(&length);
        range->base = base;
        range->length = length;
    }

    BSStreamer_ScrapAllocator_Free(&buffer);
    return loaded;
}
}   // namespace f4m_1402d1510

// @f4 0x1402d1720
// TESForm::InitItemTT<MagicItem,TESForm::DefaultFormIDResolver<MagicItem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_MagicItem_DEFINED")
namespace f4m_1402d1730 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_MagicItem_DEFINED
#define F4_FORM_REFERENCE_MagicItem_DEFINED
class MagicItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<MagicItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<MagicItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402d1730
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_MagicItem_DEFINED")

// @f4 0x1402d17a0
// ConcreteFormFactory<BGSDamageType,12>::ConcreteFormFactory<BGSDamageType,12>   tesform.h:206
namespace f4m_1402d17b0 {
class TESForm;
class BGSDamageType;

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
ConcreteFormFactory<BGSDamageType, 12>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(12, this);
}
}   // namespace f4m_1402d17b0

// @f4 0x1402d1830
// ConcreteFormFactory<BGSDamageType,12>::~ConcreteFormFactory<BGSDamageType,12>   tesform.h:207
namespace f4m_1402d1840 {
class TESForm;
class BGSDamageType;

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
ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(12);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402d1840

// @f4 0x1402d1890
// TESForm::DefaultFormIDResolver<MagicItem>::operator()   tesform.h:1147
namespace f4m_1402d18a0 {
// src: RTTI
class MagicItem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a MagicItem.
MagicItem* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1402d18a0

// @f4 0x1402d18c0
// ConcreteFormFactory<BGSDamageType,12>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d18d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDamageType;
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

ConcreteFormFactory<BGSDamageType, 12>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSDamageType, 12>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d18d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d1930
// ConcreteObjectFormFactory<BGSDamageType,12,118,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402d1940 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDamageType;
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

ConcreteFormFactory<BGSDamageType, 12>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSDamageType, 12>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d1940
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d19a0
// BGSDamageType::`scalar deleting destructor'
namespace f4m_1402d19b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSDamageType, vtable slot 0 is its scalar deleting destructor)
class BGSDamageType
{
public:
	virtual ~BGSDamageType() { TESForm_dtor(this); }

	void* BGSDamageType_scalar_deleting_destructor(unsigned int flags);
};

void* BGSDamageType::BGSDamageType_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSDamageType::~BGSDamageType();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402d19b0

// @f4 0x1402d1a00
// ConcreteFormFactory<BGSDamageType,12>::Create   tesform.h:210
namespace f4m_1402d1a10 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c6ca98[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0xc;
	r1->pVtable = DAT_142c6ca98;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1402d1a10

// @f4 0x1402d1a70
// ConcreteFormFactory<BGSDamageType,12>::GetFormID   tesform.h:219
namespace f4m_1402d1a80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSDamageType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSDamageTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xc);
}
}   // namespace f4m_1402d1a80

// @f4 0x1402d1a80
// ConcreteFormFactory<BGSDamageType,12>::GetFormName   tesform.h:215
namespace f4m_1402d1a90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d1a90

// @f4 0x1402d1a90
// ConcreteObjectFormFactory<BGSDamageType,12,118,4>::GetObjectCategory   tesform.h:235
namespace f4m_1402d1aa0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSDamageType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSDamageTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402d1aa0

// @f4 0x1402d1aa0
// ConcreteObjectFormFactory<BGSDamageType,12,118,4>::GetObjectName   tesform.h:233
namespace f4m_1402d1ab0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402d1ab0

// @f4 0x1402d1ab0
// ConcreteObjectFormFactory<BGSDamageType,12,118,4>::GetObjectType   tesform.h:234
namespace f4m_1402d1ac0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSDamageType factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(118);
}
}   // namespace f4m_1402d1ac0

// @f4 0x1402d1ac0
// OLD_Data::LoadFrom   bgsdamagetype.cpp:109
namespace f4m_1402d1ad0 {
// src: RTTI
class MagicItem;

namespace BSStreamer
{
	// src: PC_PDB_2019 BSStreamer::ScrapStreamer
	class ScrapStreamer
	{
	public:
		template <class T>
		void Read(T& arValue) const
		{
			unsigned char* bytes = reinterpret_cast<unsigned char*>(&arValue);
			for (unsigned int i = 0; i < sizeof(T); ++i) {
				bytes[i] = *pLoc;
				++pLoc;
			}
		}

		char                         pad00[0x10];
		mutable const unsigned char* pLoc;
	};
}

// src: PC_PDB_2019 OLD_Data
struct OLD_Data
{
	void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

	int        eResistance;
	MagicItem* pSpell;
};

// src: PC_PDB_2019 0x1402d1ad0
void OLD_Data::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
	unsigned int uispell = 0;
	int iresistance = 0;
	arStreamer.Read(iresistance);
	arStreamer.Read(uispell);
	eResistance = iresistance;
	pSpell = reinterpret_cast<MagicItem*>(static_cast<unsigned __int64>(uispell));
}
}   // namespace f4m_1402d1ad0

// @f4 0x1429c0c00
// `dynamic initializer for 'DamageTypePhysical_DO''   bgsdamagetype.cpp:36
namespace f4m_1429c0c10 {
extern unsigned char DamageTypePhysical_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DamageTypePhysical_DO();

void init_DamageTypePhysical_DO()
{
    BGSDefaultObject_ctor(DamageTypePhysical_DO_f, "DamageTypePhysical_DO", 0xc, "Physical damage type form");
    atexit_f(destroy_DamageTypePhysical_DO);
}
}   // namespace f4m_1429c0c10

// @f4 0x1429c0c40
// `anonymous namespace'::`dynamic initializer for 'sDamageTypeFactory''   bgsdamagetype.cpp:40
namespace f4m_1429c0c50 {
extern void* sDamageTypeFactory_f;
extern void* DAT_142c6cd78[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sDamageTypeFactory();
int atexit_f(void (*apFunc)());

void init_sDamageTypeFactory()
{
	IFormFactory_RegisterFormFactory(0xc, &sDamageTypeFactory_f);
	sDamageTypeFactory_f = DAT_142c6cd78;
	atexit_f(destroy_sDamageTypeFactory);
}
}   // namespace f4m_1429c0c50

// @f4 0x142b62530
// `dynamic atexit destructor for 'DamageTypePhysical_DO''
namespace f4m_142b62540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DamageTypePhysical_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DamageTypePhysical_DO() { BGSDefaultObject_dtor(&DamageTypePhysical_DO_f); }
}   // namespace f4m_142b62540
