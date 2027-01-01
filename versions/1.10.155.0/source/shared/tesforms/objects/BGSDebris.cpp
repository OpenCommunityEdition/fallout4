#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>

// @f4 0x1402eab90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402eaba0 {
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
}   // namespace f4m_1402eaba0

// @f4 0x1402eabe0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402eabf0 {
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
}   // namespace f4m_1402eabf0

// @f4 0x1402eac30
// BGSDebrisData::SetFileName   bgsdebris.cpp:214
namespace f4m_1402eac40 {
extern uint8_t DAT_1438cc980[];
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState( void* mem, int32_t* initFlag );
void MemoryManager_Deallocate( void* mem, void* ptr, uint32_t align );
void* MemoryManager_Allocate( void* mem, size_t size, uint32_t align, bool zeroed );

struct StringHolder  // src: reasoned
{
	uint64_t unk00[9];
	char* text;

	void BGSDebrisData_SetFileName( const char* str );  // src: reasoned
};

void StringHolder::BGSDebrisData_SetFileName( const char* str )
{
	char* prev = text;
	if ( prev )
	{
		if ( DAT_1438cce00 != 2 )
		{
			MemoryManager_UpdateInitState( DAT_1438cc980, &DAT_1438cce00 );
		}
		MemoryManager_Deallocate( DAT_1438cc980, prev, 0 );
	}
	text = nullptr;
	if ( str )
	{
		size_t size = strlen( str ) + 1;
		if ( DAT_1438cce00 != 2 )
		{
			MemoryManager_UpdateInitState( DAT_1438cc980, &DAT_1438cce00 );
		}
		char* copy = static_cast<char*>( MemoryManager_Allocate( DAT_1438cc980, size, 0, false ) );
		text = copy;
		strcpy_s( copy, size, str );
	}
}
}   // namespace f4m_1402eac40

// @f4 0x1402ead00
// BGSDebrisData::Copy   bgsdebris.cpp:228
namespace f4m_1402ead10 {
extern "C" void BGSDebrisData_SetFileName(void* self, void* ptr);

extern "C" void BGSDebrisData_Copy(void* self, void* other)
{
    if (other == nullptr) {
        return;
    }
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    dst[0x51] = src[0x51];
    BGSDebrisData_SetFileName(self, *reinterpret_cast<void**>(src + 0x48));
    dst[0x52] = src[0x52];
}
}   // namespace f4m_1402ead10

// @f4 0x1402ead40
// BGSDebris::BGSDebris   bgsdebris.cpp:41
namespace f4m_1402ead50 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	volatile unsigned __int64 u28;
	volatile unsigned __int64 u30;
};
extern void* DAT_142c6fda8[];
void TESForm_ctor(Object* apThis);
extern void* DAT_142c70008[];

Object* BGSDebris_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142c6fda8;
	apThis->pVtable20 = DAT_142c70008;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u1a = 0x5b;
	return apThis;
}
}   // namespace f4m_1402ead50

// @f4 0x1402ead80
// BGSDebris::~BGSDebris   bgsdebris.cpp:48
namespace f4m_1402ead90 {
extern "C" void* DAT_142c6fda8;
extern "C" void* DAT_142c70008;
extern "C" void* DAT_142c4bf38;
extern "C" void BGSDebris_ClearData(void* self);
extern "C" void BSSimpleList_dtor(void* self);
extern "C" void TESForm_dtor(void* self);

extern "C" void BGSDebris_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c6fda8;
    *reinterpret_cast<void**>(p + 0x20) = &DAT_142c70008;
    BGSDebris_ClearData(p);
    BSSimpleList_dtor(p + 0x28);
    *reinterpret_cast<void**>(p + 0x20) = &DAT_142c4bf38;
    TESForm_dtor(p);
}
}   // namespace f4m_1402ead90

// @f4 0x1402eadd0
// BGSDebris::InitializeData   bgsdebris.cpp:55
namespace f4m_1402eade0 {
// Does nothing (an empty override or callback).
void BGSDebris_InitializeData()
{
}
}   // namespace f4m_1402eade0

// @f4 0x1402eb1f0
// BGSDebris::TestHavokLayer   bgsdebris.cpp:328
namespace f4m_1402eb200 {
// The selection bits passed to the lookup.  src: reasoned name
struct LookupFilter {
    uint64_t reserved;      // +0x00
    uint8_t selected : 1;   // +0x08
    uint8_t blocked : 1;
    uint8_t usable : 1;
    uint8_t quest : 1;
    uint8_t disabled : 1;
    uint8_t visible : 1;
    uint8_t reserved6 : 1;
    uint8_t reserved7 : 1;
};

// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t refCount;         // +0x08
};

extern "C" void BSModelDB_Demand(void* owner, void** object, LookupFilter* filter);
extern "C" void BSVisit_TraverseScenegraphNPCollision(RefCounted* object, void** out);

// Drops one reference and releases the object on the last one.  src: reasoned name
static __forceinline void ReleaseObject(RefCounted* object)
{
    if (object != NULL && _InterlockedDecrement((long*)&object->refCount) == 0)
        object->Release();
}

// Looks the object up and, when found, hands it to the follow-up step.
// src: reasoned name
void BGSDebris_TestHavokLayer(void* owner)
{
    RefCounted* object = NULL;

    LookupFilter filter;
    filter.reserved = 0;
    filter.selected = 1;
    filter.blocked = 0;
    filter.usable = 1;
    filter.quest = 1;
    filter.disabled = 0;
    filter.visible = 1;

    BSModelDB_Demand(owner, (void**)&object, &filter);

    uint8_t result = 0;
    if (object != NULL) {
        void* slot = &result;
        BSVisit_TraverseScenegraphNPCollision(object, &slot);
    }

    ReleaseObject(object);
}
}   // namespace f4m_1402eb200

// @f4 0x1402eb260
// BGSDebris::TestHavokLayer   bgsdebris.cpp:338
namespace f4m_1402eb270 {
void BSVisit_TraverseScenegraphNPCollision(void* object, bool** found); // visits the object, setting *found on a hit

// Whether the visit finds anything in the object (false without an object).
bool BGSDebris_TestHavokLayer_2(void* object)
{
    bool* pointer;
    bool found = false;
    if (!object)
        return false;
    pointer = &found;
    BSVisit_TraverseScenegraphNPCollision(object, &pointer);
    return found;
}
}   // namespace f4m_1402eb270

// @f4 0x1402eb2a0
// BGSDebris::ClearData   bgsdebris.cpp:61
namespace f4m_1402eb2b0 {
struct ListEntry;
struct ListOwner;

void BGSDebrisData_dtor(ListEntry*);
void BSSimpleList_RemoveAll(ListEntry*, int, int);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct ListEntry {
    ListEntry* next;
    ListEntry* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

struct ListOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ListEntry* head;
    ListEntry* tail;
};

void BGSDebris_ClearData(ListOwner* owner)
{
    for (;;)
    {
        if (owner->tail == nullptr && owner->head == nullptr)
            break;

        ListEntry* entry = owner->head;
        if (entry != nullptr)
        {
            void* block = entry->unk48;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            BGSDebrisData_dtor(entry);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, entry, 0);
        }

        ListEntry* tail = owner->tail;
        if (tail != nullptr)
        {
            owner->tail = tail->unk08;
            owner->head = tail->next;
            tail->unk08 = nullptr;
            BSSimpleList_RemoveAll(tail, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, tail, 0);
        }
        else
        {
            owner->head = nullptr;
        }
    }
}
}   // namespace f4m_1402eb2b0

// @f4 0x1402eb3d0
// BGSDebris::Load   bgsdebris.cpp:81
namespace f4m_1402eb3e0 {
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
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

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

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT
    // LoadModelChildDataChunkIntoArrays(BSTArray<BSResource::ID>&, uint8_t&, BSTArray<uint32_t>&,
    //                                   BSTArray<uint32_t>&, TESFile*)
    static void TESModel_LoadModelChildDataChunkIntoArrays(void* textures, uint8_t& numTextures, void* addons, void* textureFileIDs, TESFile* file);

    uint8_t pad08[0x30 - 0x08];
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

// src: symbol map (BGSDebrisData)
struct BGSDebrisData
{
    uint8_t pad00[0x18];
    uint8_t m_textureFileIDs[0x18];     // 18 BSTArray<uint32_t>
    uint8_t m_addonIDs[0x20];           // 30 BSTArray<uint32_t>
    uint8_t m_numTextures;              // 50
};

// src: RTTI (BGSDebris)
class BGSDebris : public TESForm
{
public:
    virtual bool Load(TESFile* file);

private:
    BGSDebrisData* AddDebrisData(char percentage, const char* modelName, char flags);
};

// src: symbol map (BGSDebris::Load)
bool BGSDebris::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x5b)
        return false;
    ClearData();
    TESForm_LoadForm(file);
    TESForm_SetInitialized(false);
    BGSDebrisData* lastData = 0;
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
        case CHUNK_DATA: {
            const uint32_t size = file->m_chunkSize;
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(size, 8);
            char* data = buffer.m_data;
            file->TESFile_GetChunkData_2(data, size);
            const char* end = data + size;
            if (data < end) {
                const char percentage = *data++;
                const char* modelName = data;
                data += strlen(data) + 1;
                char flags = 0;
                if (data < end)
                    flags = *data;
                lastData = AddDebrisData(percentage, modelName, flags);
            }
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            break;
        }
        case CHUNK_MODT:
            if (lastData)
                TESModel::TESModel_LoadModelChildDataChunkIntoArrays(lastData, lastData->m_numTextures, lastData->m_addonIDs,
                                        lastData->m_textureFileIDs, file);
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
    TESForm_SetInitialized(true);
    return true;
}
}   // namespace f4m_1402eb3e0

// @f4 0x1402eb680
// BGSDebris::QueueModelsImpl   bgsdebris.cpp:299
namespace f4m_1402eb690 {
namespace BSResource {
struct ID {
    uint32_t file;
    uint32_t ext;
};

enum ErrorCode {
    kNone = 0
};
}

struct BSTSmartPointerGamebryoRefCount;

namespace BSModelDB {
namespace DBTraits {
// src: PDB 1.10.155
enum ENUM_LOD_MULT : int {
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1
};

// src: PDB 1.10.155
struct ArgsType {
    ENUM_LOD_MULT eLODFadeMult;
    unsigned int uiLoadLevel;
    __int8 bPrepareAfterLoad : 1;
    __int8 bFaceGenModel : 1;
    __int8 bUseErrorMarker : 1;
    __int8 bPerformProcess : 1;
    __int8 bCreateFadeNode : 1;
    __int8 bLoadTextures : 1;
};
}

class QueuedHandles {
public:
    // 0x141c8e510
    BSResource::ErrorCode AddRequest(const char* apPath, const DBTraits::ArgsType& arArgs);
};
}

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public BSModelDB::QueuedHandles {
public:
    void* pArg;
    void (*pCallback)(void*);
};
}

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    // 0x14007a5e0
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();
};

// src: PDB 1.10.155
struct BGSDebrisData {
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> TextureIDA;    // 00
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> MaterialIDA;   // 18
    BSTArray<unsigned int, BSTArrayHeapAllocator> AddOnsA;         // 30
    char* pFileName;                                               // 48
};

enum IO_TASK_PRIORITY : int;
class QueuedFile;
class TBO_InstanceData;

class BGSDebris {
public:
    BSSimpleList<BGSDebrisData*> DataList;    // 08

private:
    virtual void QueueModelsImpl(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority, QueuedFile* apParent, const TBO_InstanceData* apData);
};

// src: PC_PDB_2019 0x1402eb690
void BGSDebris::QueueModelsImpl(
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
    IO_TASK_PRIORITY, QueuedFile*, const TBO_InstanceData*)
{
    const BSSimpleList<BGSDebrisData*>* pNode = &DataList;

    while (pNode) {
        const BGSDebrisData* pData = pNode->m_item;

        if (pData) {
            BSModelDB::DBTraits::ArgsType arArgs;
            arArgs.eLODFadeMult = BSModelDB::DBTraits::LOD_MULT_OBJECTS;
            arArgs.uiLoadLevel = 0;
            arArgs.bPrepareAfterLoad = true;
            arArgs.bFaceGenModel = false;
            arArgs.bUseErrorMarker = true;
            arArgs.bPerformProcess = true;
            arArgs.bCreateFadeNode = true;
            arArgs.bLoadTextures = true;
            arQueued->AddRequest(pData->pFileName, arArgs);
        }

        pNode = pNode->m_pkNext;
    }
}
}   // namespace f4m_1402eb690

// @f4 0x1402eb700
// BGSDebris::AddDebrisData   bgsdebris.cpp:176
namespace f4m_1402eb710 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class Node_FUN_1402ebea0
{
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    void BGSDebrisData_SetFileName(const char* name) throw();

    uint8_t pad[0x51];
    uint8_t flagA;              // 0x51
    uint8_t flagB;              // 0x52
    uint8_t pad2[5];
};

Node_FUN_1402ebea0* BGSDebrisData_ctor(void* memory) throw();

class Owner_1402eb710
{
public:
    Node_FUN_1402ebea0* BGSDebris_AddDebrisData(uint8_t flagA, const char* name, uint8_t flagB);
    void BGSDebris_AddDebrisData_2(Node_FUN_1402ebea0* node) throw();
};

Node_FUN_1402ebea0* Owner_1402eb710::BGSDebris_AddDebrisData(uint8_t flagA, const char* name, uint8_t flagB)
{
    if (name && flagA) {
        size_t length = strlen(name);
        if (length) {
            void* memory = Node_FUN_1402ebea0::operator new(sizeof(Node_FUN_1402ebea0));
            Node_FUN_1402ebea0* node = memory ? BGSDebrisData_ctor(memory) : 0;
            node->flagA = flagA;
            node->BGSDebrisData_SetFileName(name);
            node->flagB = flagB;
            BGSDebris_AddDebrisData_2(node);
            return node;
        }
    }
    return 0;
}
}   // namespace f4m_1402eb710

// @f4 0x1402eb7e0
// BGSDebris::AddDebrisData   bgsdebris.cpp:198
namespace f4m_1402eb7f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;
};

struct NamedEntry
{
    EntryArray bindings;
    EntryArray handlers;
    EntryArray resources;
    const char* name;
    uint8_t flags;
    int8_t priority;
    uint8_t mode;
};

struct EntryNode
{
    NamedEntry* value;
    EntryNode* next;

    explicit EntryNode(NamedEntry* data) : value(data), next(0) {}
};

struct EntryRegistry
{
    void* dispatch;
    EntryNode primaryEntries;
    EntryNode secondaryEntries;
    EntryNode orderedEntries;
};

bool BGSDebris_AddDebrisData_2(EntryRegistry* registry, NamedEntry* entry)
{
    if (!entry || !entry->priority)
        return false;
    const char* name = entry->name;
    if (!name || !strlen(name))
        return false;

    EntryNode* root = &registry->orderedEntries;
    bool inserted = false;
    EntryNode* node = root;
    EntryNode* previous = 0;
    for (; node && !inserted; node = node->next)
    {
        if (!node->value)
        {
            node->value = entry;
            inserted = true;
        }
        else
        {
            const NamedEntry* existing = node->value;
            const int8_t priority = entry->priority;
            const int order = priority > existing->priority ? -1
                : priority < existing->priority ? 1
                : strcmp(entry->name, existing->name);
            if (order <= 0)
            {
                if (!previous)
                {
                    if (root->value)
                    {
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(EntryNode), 0, false);
                        EntryNode* oldHead = memory ? new (memory) EntryNode(root->value) : 0;
                        oldHead->next = root->next;
                        root->next = oldHead;
                    }
                    root->value = entry;
                }
                else
                {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(EntryNode), 0, false);
                    EntryNode* replacement = memory ? new (memory) EntryNode(entry) : 0;
                    previous->next = replacement;
                    replacement->next = node;
                }
                inserted = true;
            }
            else if (!node->next)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(EntryNode), 0, false);
                node->next = memory ? new (memory) EntryNode(entry) : 0;
                inserted = true;
            }
        }
        previous = node;
    }
    return true;
}
}   // namespace f4m_1402eb7f0

// @f4 0x1402eba00
// BGSDebris::RemoveDebrisData   bgsdebris.cpp:208
namespace f4m_1402eba10 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void BGSDebrisData_dtor(__int64);
__declspec(noalias) void BSSimpleList_Remove(__int64, void* __restrict, int, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void BGSDebris_RemoveDebrisData(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1035;
    __int64 v1049;
    unsigned int v1050;
    __int64 v1051;
    v1002 = (__int64)((__int64)(a1));
    v1004 = (__int64)((__int64)(a0) + (__int64)40);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (unsigned int)((unsigned int)0);
    BSSimpleList_Remove((__int64)(v1004), &a1, (int)((int)(v1006)), (int)((int)(v1005)));
    if (v1002 != (__int64)0) {
        v1020 = (__int64)(v1002);
        BGSDebrisData_dtor((__int64)(v1020));
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1034 = (__int64)((__int64)DAT_1438cce00);
            v1035 = (__int64)((__int64)DAT_1438cc980);
            MemoryManager_UpdateInitState((__int64)(v1035), (__int64)(v1034));
        }
        v1049 = (__int64)((__int64)DAT_1438cc980);
        v1050 = (unsigned int)((unsigned int)0);
        v1051 = (__int64)(v1002);
        MemoryManager_Deallocate((__int64)(v1049), (__int64)(v1051), (int)((int)(v1050)));
        return;
    }
    return;
}
}   // namespace f4m_1402eba10

// @f4 0x1402ebad0
// <lambda_1ce18dabd985e0944769109c107de0d2>::operator()   bgsdebris.cpp:346
namespace f4m_1402ebae0 {
// addr: 0x1402ebae0
// src: reasoned; PC_PDB_2019 0x1402ebae0 (lambda operator() in BGSDebris, param apColObj, local filter)

// Collision filter word; the low seven bits hold the collision layer.
struct CFilter_1402ebae0
{
    unsigned int filter;
};

// bhkNPCollisionObject::GetCollisionFilterInfo, result written through the second argument.
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(const void* apColObj, CFilter_1402ebae0* apResult);

// Closure object: captures the caller's flag by reference.
struct Lambda_1402ebae0
{
    char* result;
    bool lambda_1ce18dab_op_call(const void* apColObj) const;
};

bool Lambda_1402ebae0::lambda_1ce18dab_op_call(const void* apColObj) const
{
    CFilter_1402ebae0 filter;
    bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &filter);
    switch ((int)(filter.filter & 0x7f))
    {
    case 5:
    case 8:
    case 19:
    case 20:
    case 25:
    case 30:
    case 32:
    case 33:
    case 35:
        break;
    default:
        *result = 1;
        break;
    }
    return *result != 0;
}
}   // namespace f4m_1402ebae0

// @f4 0x1402ebb70
// <lambda_8bb4d5e9cdca0782dfee2598d6ffeac5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402ebb80 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8bb4d5e9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ebb80

// @f4 0x1402ebc40
// <lambda_4f659b860607c9011dbf96ed2d8e8da3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402ebc50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4f659b86_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402ebc50

// @f4 0x1402ebc90
// <lambda_4f659b860607c9011dbf96ed2d8e8da3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402ebca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4f659b86(ManagedObject* const& object)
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
}   // namespace f4m_1402ebca0

// @f4 0x1402ebcf0
// BSVisit::TraverseScenegraphNPCollision<<lambda_1ce18dabd985e0944769109c107de0d2> >   bsnodevisitation.h:241
namespace f4m_1402ebd00 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_1ce18dab_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_1ce18dab_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402ebd00

// @f4 0x1402ebe00
// BSTArray<BSResource::ID,BSTArrayHeapAllocator>::BSTArray<BSResource::ID,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402ebe10 {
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
}   // namespace f4m_1402ebe10

// @f4 0x1402ebe20
// ConcreteFormFactory<BGSDebris,91>::ConcreteFormFactory<BGSDebris,91>   tesform.h:206
namespace f4m_1402ebe30 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c70058[];

uint64_t ConcreteFormFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c70058);
    IFormFactory_RegisterFormFactory(0x5b, arg1);
    return arg1;
}
}   // namespace f4m_1402ebe30

// @f4 0x1402ebe90
// BGSDebrisData::BGSDebrisData   bgsdebris.h:40
namespace f4m_1402ebea0 {
struct EventSinkStorage
{
    void* entries;
    uint32_t count;
    uint32_t capacity;
};

struct EventLock
{
    uint32_t state;
};

EventSinkStorage* BSTArrayHeapAllocator_ctor(EventSinkStorage* storage);
EventLock* BSTArrayBase_ctor(EventLock* lock);

struct EventSinkQueue
{
    EventSinkStorage storage;
    EventLock lock;

    EventSinkQueue()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&lock);
    }
};

struct EventDispatcher
{
    EventSinkQueue active;
    EventSinkQueue pendingAdds;
    EventSinkQueue pendingRemovals;
    void* currentEvent;
    bool dispatching;
    uint8_t dispatchLimit;
    bool notifying;

    EventDispatcher() : currentEvent(0), dispatching(false), dispatchLimit(10), notifying(false) {}
    EventDispatcher* BGSDebrisData_ctor();
};

EventDispatcher* EventDispatcher::BGSDebrisData_ctor()
{
    this->EventDispatcher::EventDispatcher();
    return this;
}
}   // namespace f4m_1402ebea0

// @f4 0x1402ebf00
// BSSimpleList<BGSDebrisData *>::~BSSimpleList<BGSDebrisData *>   bssimplelist.inl:40
namespace f4m_1402ebf10 {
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
}   // namespace f4m_1402ebf10

// @f4 0x1402ebfa0
// BSTArray<BSResource::ID,BSTArrayHeapAllocator>::~BSTArray<BSResource::ID,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402ebfb0 {
struct BSResource_ID;  // BSResource::ID
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSResource_IDArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402ebfb0

// @f4 0x1402ebfe0
// ConcreteFormFactory<BGSDebris,91>::~ConcreteFormFactory<BGSDebris,91>   tesform.h:207
namespace f4m_1402ebff0 {
// ConcreteFormFactory<BGSDebris,91>'s vftable. // src: PDB 1.10.155
extern const void* DAT_142c70058[];

// IFormFactory::UnregisterFormFactory  // src: PDB 1.10.155
extern void IFormFactory_UnregisterFormFactory(signed char aFormType);
// IFormFactory::~IFormFactory  // src: PDB 1.10.155
extern void IFormFactory_dtor(void* pthis);

// src: PDB 1.10.155
struct ConcreteFormFactory {
    const void** vftable;
};

void ConcreteFormFactory_dtor(ConcreteFormFactory* pthis) {
    pthis->vftable = DAT_142c70058;
    IFormFactory_UnregisterFormFactory(0x5b);
    IFormFactory_dtor(pthis);
}
}   // namespace f4m_1402ebff0

// @f4 0x1402ec040
// BGSDebrisData::~BGSDebrisData
namespace f4m_1402ec050 {
// A growable array header: element storage, its allocator state and the element count.
struct ElementArray
{
    void* storage;
    void* allocator;
    uint32_t count;
    uint32_t pad14;
};

struct ArrayTriple
{
    ElementArray first;
    ElementArray second;
    ElementArray third;

    void BGSDebrisData_dtor();
};

void BSTArrayHeapAllocator_Deallocate(ElementArray* array);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ElementArray* array);

inline void DestroyArray(ElementArray* array)
{
    if (array->storage)
    {
        BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTArrayHeapAllocator_dtor(array);
}

// Releases the three arrays, last member first.
void ArrayTriple::BGSDebrisData_dtor()
{
    DestroyArray(&third);
    DestroyArray(&second);
    DestroyArray(&first);
}
}   // namespace f4m_1402ec050

// @f4 0x1402ec0f0
// BSSimpleList<BGSDebrisData *>::`scalar deleting destructor'
namespace f4m_1402ec100 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1402ec100 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1402ec100* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls1402ec100* Cls1402ec100::BSSimpleList_scalar_deleting_destructor(int flags)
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
}   // namespace f4m_1402ec100

// @f4 0x1402ec150
// ConcreteFormFactory<BGSDebris,91>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ec160 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDebris;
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

ConcreteFormFactory<BGSDebris, 91>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSDebris, 91>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ec160
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ec1c0
// ConcreteObjectFormFactory<BGSDebris,91,36,6>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402ec1d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDebris;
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

ConcreteFormFactory<BGSDebris, 91>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSDebris, 91>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402ec1d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ec230
// BGSDebris::`scalar deleting destructor'
namespace f4m_1402ec240 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BGSDebris (src: RTTI)
struct BGSDebris {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBGSPreloadable;
    char member28[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7BGSDebris@@6B@
extern const void* const DAT_142c6fda8[];
// src: RTTI vtable ??_7BGSDebris@@6BBGSPreloadable@@@
extern const void* const DAT_142c70008[];
void BGSDebris_ClearData(void* object);
void BSSimpleList_dtor(void* object);
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSDebris vtable)
BGSDebris* BGSDebris_ScalarDeletingDestructor(BGSDebris* object, uint32_t flags)
{
    object->vtable = DAT_142c6fda8;
    object->vtableBGSPreloadable = DAT_142c70008;
    BGSDebris_ClearData(object);
    BSSimpleList_dtor(object->member28);
    object->vtableBGSPreloadable = DAT_142c4bf38;
    TESForm_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402ec240

// @f4 0x1402ec2c0
// BGSDebrisData::`scalar deleting destructor'
namespace f4m_1402ec2d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSDebrisData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSDebrisData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSDebrisData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402ec2d0

// @f4 0x1402ec320
// BGSPreloadable::`scalar deleting destructor'
namespace f4m_1402ec330 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPreloadable_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402ec330

// @f4 0x1402ec370
// BSSimpleList<BGSDebrisData *>::AddHead   bssimplelist.inl:93
namespace f4m_1402ec380 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1402ec380

// @f4 0x1402ec410
// BSTArray<BSResource::ID,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402ec420 {
struct BSResource_ID;  // BSResource::ID

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSResource_IDArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402ec420

// @f4 0x1402ec440
// BGSPreloadable::ClearDataComponent   bgspreloadable.h:60
namespace f4m_1402ec450 {
// Does nothing (an empty override or callback).
void BGSPreloadable_ClearDataComponent()
{
}
}   // namespace f4m_1402ec450

// @f4 0x1402ec450
// BGSPreloadable::CopyComponent   bgspreloadable.h:62
namespace f4m_1402ec460 {
// Does nothing (an empty override or callback).
void BGSPreloadable_CopyComponent()
{
}
}   // namespace f4m_1402ec460

// @f4 0x1402ec500
// ConcreteFormFactory<BGSDebris,91>::GetFormID   tesform.h:219
namespace f4m_1402ec510 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSDebrisFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5b);
}
}   // namespace f4m_1402ec510

// @f4 0x1402ec510
// ConcreteFormFactory<BGSDebris,91>::GetFormName   tesform.h:215
namespace f4m_1402ec520 {
struct Object_1402ec520
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_GetFormName(const Object_1402ec520* object)
{
    return object->value;
}
}   // namespace f4m_1402ec520

// @f4 0x1402ec520
// BGSDebrisData::GetHasCollisionData   bgsdebris.h:46
namespace f4m_1402ec530 {
struct Record_1402ec530
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned short unk50;
    signed char flags;
};

int BGSDebrisData_GetHasCollisionData(const Record_1402ec530* record)
{
    return record->flags & 1;
}
}   // namespace f4m_1402ec530

// @f4 0x1402ec530
// BSSimpleList<BGSDebrisData *>::GetItem   bssimplelist.inl:80
namespace f4m_1402ec540 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_1402ec540

// @f4 0x1402ec540
// BSSimpleList<BGSDebrisData *>::GetNext   bssimplelist.inl:86
namespace f4m_1402ec550 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ec550

// @f4 0x1402ec550
// ConcreteObjectFormFactory<BGSDebris,91,36,6>::GetObjectCategory   tesform.h:235
namespace f4m_1402ec560 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSDebrisFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402ec560

// @f4 0x1402ec560
// ConcreteObjectFormFactory<BGSDebris,91,36,6>::GetObjectName   tesform.h:233
namespace f4m_1402ec570 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402ec570

// @f4 0x1402ec570
// ConcreteObjectFormFactory<BGSDebris,91,36,6>::GetObjectType   tesform.h:234
namespace f4m_1402ec580 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSDebrisFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x24);
}
}   // namespace f4m_1402ec580

// @f4 0x1402ec580
// BGSPreloadable::InitializeDataComponent   bgspreloadable.h:59
namespace f4m_1402ec590 {
// Does nothing (an empty override or callback).
void BGSPreloadable_InitializeDataComponent()
{
}
}   // namespace f4m_1402ec590

// @f4 0x1402ec590
// BSSimpleList<BGSDebrisData *>::Insert   bssimplelist.inl:478
namespace f4m_1402ec5a0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_1402ec5a0)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_1402ec5a0)(void* item, void* userData);

extern "C" void BSSimpleList_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn_1402ec5a0 alloc, void* userData);

namespace sl_1402ec5a0 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_1402ec5a0

extern "C" void BSSimpleList_Insert(BSSimpleList<void*>* self, void* const item, CmpFn_1402ec5a0 cmp, AllocFn_1402ec5a0 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_AddHead(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_1402ec5a0::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_1402ec5a0::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_1402ec5a0

// @f4 0x1402ec750
// BSSimpleList<BGSDebrisData *>::Remove   bssimplelist.inl:125
namespace f4m_1402ec760 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1402ec760

// @f4 0x1402ec880
// BSSimpleList<BGSDebrisData *>::RemoveAll   bssimplelist.inl:19
namespace f4m_1402ec890 {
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

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1402ec890

// @f4 0x1402ec950
// BSSimpleList<BGSDebrisData *>::RemoveHead   bssimplelist.inl:190
namespace f4m_1402ec960 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void BSSimpleList_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_RemoveAll(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1402ec960

// @f4 0x1429c1560
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429c1570 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c1570

// @f4 0x1429c1570
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c1580 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c1580

// @f4 0x1429c1580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429c1590 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c1590

// @f4 0x1429c1590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c15a0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c15a0

// @f4 0x1429c15a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c15b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c15b0

// @f4 0x1429c15b0
// `anonymous namespace'::`dynamic initializer for 'sDebrisFactory''   bgsdebris.cpp:36
namespace f4m_1429c15c0 {
extern void* sDebrisFactory_f;
extern void* DAT_142c700a8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sDebrisFactory();
int atexit_f(void (*apFunc)());

void init_sDebrisFactory()
{
	IFormFactory_RegisterFormFactory(0x5b, &sDebrisFactory_f);
	sDebrisFactory_f = DAT_142c700a8;
	atexit_f(destroy_sDebrisFactory);
}
}   // namespace f4m_1429c15c0

// @f4 0x142b62b50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b62b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b62b60

// @f4 0x142b62b60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b62b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b62b70

// @f4 0x142b62b70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b62b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b62b80

// @f4 0x142b62b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b62b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b62b90
