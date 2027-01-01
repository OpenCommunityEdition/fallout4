#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x1403aabf0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403aac00 {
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
}   // namespace f4m_1403aac00

// @f4 0x1403aac40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403aac50 {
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
}   // namespace f4m_1403aac50

// @f4 0x1403aac90
// TESLandTexture::TESLandTexture   teslandtexture.cpp:44
namespace f4m_1403aaca0 {
// addr: 0x1403aaca0
// src: RTTI (TESLandTexture constructor)

extern void TESForm_ctor(void* self);
extern void TESForm_SetInitialized(void* self, bool initialized);
extern void* DAT_142c865e8[];

struct TESLandTexture_1403aaca0
{
    void* vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x05];
    void* textureSet;
    uint8_t havokFriction;
    uint8_t havokRestitution;
    uint8_t pad2a[0x06];
    void* materialType;
    uint8_t specularExponent;
    uint8_t pad39[0x03];
    int32_t shaderTextureIndex;
    BSSimpleList<void*> textureGrassList;
};

TESLandTexture_1403aaca0* TESLandTexture_ctor(TESLandTexture_1403aaca0* self)
{
    TESForm_ctor(self);
    self->vtable = DAT_142c865e8;
    BSSimpleList<void*>* grassList = &self->textureGrassList;
    grassList->m_item = 0;
    grassList->m_pkNext = 0;
    self->formType = 0x17;
    TESForm_SetInitialized(self, true);
    self->textureSet = 0;
    self->havokFriction = 0x1e;
    self->havokRestitution = 0x1e;
    self->materialType = 0;
    self->specularExponent = 0x1e;
    self->shaderTextureIndex = -1;
    return self;
}
}   // namespace f4m_1403aaca0

// @f4 0x1403aad00
// TESLandTexture::~TESLandTexture   teslandtexture.cpp:55
namespace f4m_1403aad10 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* DAT_142c865e8[];
void TESLandTexture_ClearData(Object* apThis);
void BSSimpleList_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void TESLandTexture_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c865e8;
	TESLandTexture_ClearData(apThis);
	BSSimpleList_dtor(&apThis->k40);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1403aad10

// @f4 0x1403aad40
// TESLandTexture::InitializeData   teslandtexture.cpp:62
namespace f4m_1403aad50 {
// Sets a land texture form's data to its defaults: no texture set or material, friction, restitution and specular
// exponent 30, no shader texture index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSTextureSet;
class BGSMaterialType;

struct TEXTURE_HAVOK_DATA
{
    int8_t friction;
    int8_t restitution;
};

// src: RTTI (TESLandTexture)
class TESLandTexture
{
public:
    void TESLandTexture_InitializeData();

    unsigned char unknown000[0x20];
    BGSTextureSet* textureSet;
    TEXTURE_HAVOK_DATA havokData;
    unsigned char unknown02A[0x6];
    BGSMaterialType* materialType;
    int8_t specularExponent;
    unsigned char unknown039[0x3];
    int32_t shaderTextureIndex;
};

void TESLandTexture::TESLandTexture_InitializeData()
{
    textureSet = 0;
    havokData.friction = 30;
    havokData.restitution = 30;
    materialType = 0;
    specularExponent = 30;
    shaderTextureIndex = -1;
}
}   // namespace f4m_1403aad50

// @f4 0x1403aad70
// TESLandTexture::ClearData   teslandtexture.cpp:80
namespace f4m_1403aad80 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1403aad80
{
    explicit ScopedMemoryContext_1403aad80(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1403aad80() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

class TESGrass;
typedef BSSimpleList<TESGrass*> GrassList;

void BSSimpleList_RemoveAll(GrassList* list, void* a, void* b) throw();   // BSSimpleList<TESGrass*>::RemoveAll

class TESForm
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void ClearData();
    char pad08[0x20 - 0x08];
};

class TESLandTexture : public TESForm
{
public:
    virtual void ClearData();

    char pad20[0x40 - 0x20];
    GrassList TextureGrassList;     // 0x40
};

// src: PC_PDB_2019 0x1403aad80
void TESLandTexture::ClearData()
{
    ScopedMemoryContext_1403aad80 scope(0x62);
    while (TextureGrassList.m_pkNext)
    {
        GrassList* node = TextureGrassList.m_pkNext;
        GrassList* next = node->m_pkNext;
        node->m_pkNext = 0;
        node = TextureGrassList.m_pkNext;
        if (node)
        {
            BSSimpleList_RemoveAll(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(node, false);
        }
        TextureGrassList.m_pkNext = next;
    }
    TextureGrassList.m_item = 0;
}
}   // namespace f4m_1403aad80

// @f4 0x1403aae40
// TESLandTexture::Load   teslandtexture.cpp:203
namespace f4m_1403aae50 {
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
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_HNAM = 0x4D414E48,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_GNAM = 0x4D414E47,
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


void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: modding community (BSSimpleList)
template <class T>
class BSSimpleList
{
public:
    struct Node
    {
        Node(T item) : m_item(item), m_next(0) {}
        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

        T m_item;       // 00
        Node* m_next;   // 08
    };

    __forceinline void PushBack(T item)
    {
        Node* last = &m_head;
        while (last->m_next)
            last = last->m_next;
        if (last->m_item)
            last->m_next = new Node(item);
        else
            last->m_item = item;
    }

    Node m_head;        // 00
};

class BGSTextureSet;
class BGSMaterialType;
class TESGrass;

// src: modding community (TESLandTexture layout)
class TESLandTexture : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    BGSTextureSet* m_textureSet;            // 20 TNAM
    uint8_t m_havokData[2];                 // 28 HNAM
    uint8_t pad2a[0x30 - 0x2a];
    BGSMaterialType* m_materialType;        // 30 MNAM
    uint8_t m_specularExponent;             // 38 SNAM
    uint8_t pad39[0x40 - 0x39];
    BSSimpleList<TESGrass*> m_grasses;      // 40 GNAM
};

// src: symbol map (TESLandTexture::Load)
bool TESLandTexture::Load(TESFile* file)
{
    FormTypeScope scope(0x62);
    if (file->TESFile_GetTESForm() != 0x17) {
        scope.Restore();
        return false;
    }
    TESForm_LoadForm(file);
    do {
        switch (file->TESFile_GetTESChunk()) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope editorScope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            editorScope.Restore();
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
        case CHUNK_TNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_textureSet = (BGSTextureSet*)(uintptr_t)formID;
            break;
        }
        case CHUNK_HNAM:
            file->TESFile_GetChunkData_2(m_havokData, sizeof(m_havokData));
            break;
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_materialType = (BGSMaterialType*)(uintptr_t)formID;
            break;
        }
        case CHUNK_SNAM:
            file->TESFile_GetChunkData_2(&m_specularExponent, sizeof(m_specularExponent));
            break;
        case CHUNK_GNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            if (formID)
                m_grasses.PushBack((TESGrass*)(uintptr_t)formID);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
    } while (file->NextChunk());
    TESForm_SetInitialized(false);
    scope.Restore();
    return true;
}
}   // namespace f4m_1403aae50

// @f4 0x1403ab450
// TESLandTexture::QueueTexture   teslandtexture.cpp:265
namespace f4m_1403ab460 {
struct FUN_1403ab460_Object;
void BGSTextureSet_QueueTextureSet(FUN_1403ab460_Object* object, void* a, void* b, bool flag);

// Reasoned: forwards to the object at 0x20 (with the flag set) when there is one.
struct FUN_1403ab460_Owner
{
    void TESLandTexture_QueueTexture(void* a, void* b);

    uint8_t               unk00[0x20];
    FUN_1403ab460_Object* object; // 0x20
};

void FUN_1403ab460_Owner::TESLandTexture_QueueTexture(void* a, void* b)
{
    if (object)
        BGSTextureSet_QueueTextureSet(object, a, b, true);
}
}   // namespace f4m_1403ab460

// @f4 0x1403ab470
// TESLandTexture::GetGrassList   teslandtexture.cpp:273
namespace f4m_1403ab480 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* TESLandTexture_GetGrassList(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_1403ab480

// @f4 0x1403ab480
// TESLandTexture::AddGrass   teslandtexture.cpp:280
namespace f4m_1403ab490 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1403ab490
{
    explicit ScopedMemoryContext_1403ab490(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1403ab490() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Node_1403ab490 : public BSSimpleList<void*>
{
    explicit Node_1403ab490(const BSSimpleList<void*>* o) throw() { m_item = o->m_item; m_pkNext = 0; }
};

struct Owner_1403ab490
{
    char pad00[0x40];
    BSSimpleList<void*> list;       // 0x40

    void TESLandTexture_AddGrass(void* item);
};

void Owner_1403ab490::TESLandTexture_AddGrass(void* item)
{
    ScopedMemoryContext_1403ab490 scope(0x62);
    if (item)
    {
        BSSimpleList<void*>* head = &list;
        for (BSSimpleList<void*>* it = head; it; it = it->m_pkNext)
        {
            if (it->m_item == item)
                return;
        }
        if (head->m_item)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
            BSSimpleList<void*>* node = memory ? new (memory) Node_1403ab490(head) : 0;
            node->m_pkNext = head->m_pkNext;
            head->m_pkNext = node;
        }
        head->m_item = item;
    }
}
}   // namespace f4m_1403ab490

// @f4 0x1403ab580
// TESLandTexture::RemoveGrass   teslandtexture.cpp:290
namespace f4m_1403ab590 {
// Inside the thread's memory context 0x62: when a key is given, the part at +0x40 handles it (BSSimpleList_Remove,
// key by reference). Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope1403ab590
{
    MemoryContextScope1403ab590(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope1403ab590() { etMemContextS = saved; }

    uint32_t saved;
};

struct Key1403ab590;

struct Part1403ab590
{
    void BSSimpleList_Remove(Key1403ab590* const& key, void* second, void* third) throw();
};

struct Owner1403ab590
{
    void Run(Key1403ab590* key);

    char unk00[0x40];
    Part1403ab590 part;   // 40
};

void Owner1403ab590::Run(Key1403ab590* key)
{
    MemoryContextScope1403ab590 scope(0x62);
    if (key)
        part.BSSimpleList_Remove(key, 0, 0);
}
}   // namespace f4m_1403ab590

// @f4 0x1403ab5e0
// TESLandTexture::GetBaseImage   teslandtexture.cpp:299
namespace f4m_1403ab5f0 {
typedef uint32_t code_t(...);

struct TESLandTexture
{
    uint8_t pad0[0x20];
    int64_t* pTextureSet;
};

void TESLandTexture_GetBaseImage(TESLandTexture* self, int64_t** a2)
{
    int64_t* h10 = 0;
    int64_t* tex = self->pTextureSet;
    if (tex)
    {
        (**(code_t**)(*(int64_t*)((uint8_t*)tex + 0x68) + 0x158))((uint8_t*)tex + 0x68, 0, &h10, 0);
    }
    int64_t* old = *a2;
    if (old != h10)
    {
        int64_t* pNew = h10;
        if (h10)
        {
            _InterlockedIncrement((long*)(h10 + 1));
        }
        *a2 = pNew;
        if (old)
        {
            long n = _InterlockedDecrement((long*)(old + 1));
            if (n == 0)
            {
                (**(code_t**)(*old + 8))();
            }
        }
    }
    if (h10)
    {
        int64_t* q = h10;
        long n = _InterlockedDecrement((long*)(q + 1));
        if (n == 0)
        {
            (**(code_t**)(*q + 8))(q);
        }
    }
}
}   // namespace f4m_1403ab5f0

// @f4 0x1403ab680
// TESLandTexture::GetHavokMaterialType   teslandtexture.cpp:311
namespace f4m_1403ab690 {
struct Data_1403ab690
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    unsigned int value;
};
struct Record_1403ab690
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    Data_1403ab690* data;
};

// src: reasoned - reads an optional data object's integer value, returning zero when absent.
unsigned int GetOptionalDataValue(const Record_1403ab690* record)
{
    if (record->data)
        return record->data->value;
    return 0;
}
}   // namespace f4m_1403ab690

// @f4 0x1403ab6a0
// TESLandTexture::GetHavokFrictionValue   teslandtexture.cpp:322
namespace f4m_1403ab6b0 {
extern float DAT_142c48d60;
extern float DAT_142c4b198;

// Reasoned: the byte level (0x28) scaled, capped at the limit.
struct FUN_1403ab6b0_Object
{
    float TESLandTexture_GetHavokFrictionValue() const;

    uint8_t unk00[0x28];
    uint8_t level; // 0x28
};

float FUN_1403ab6b0_Object::TESLandTexture_GetHavokFrictionValue() const
{
    float v = level * DAT_142c4b198;
    if (v > DAT_142c48d60)
        v = DAT_142c48d60;
    return v;
}
}   // namespace f4m_1403ab6b0

// @f4 0x1403ab6d0
// TESLandTexture::GetHavokRestitutionValue   teslandtexture.cpp:336
namespace f4m_1403ab6e0 {
struct Object1403ab6e0 {
    uint8_t unk00[0x29];
    uint8_t level;
};

extern const float DAT_142c868e4;
extern const float DAT_142c4b198;

// The level scaled by a constant, capped at the maximum.
float TESLandTexture_GetHavokRestitutionValue(Object1403ab6e0* object)
{
    float maximum = DAT_142c868e4;
    float value = object->level * DAT_142c4b198;
    if (value > maximum)
        return maximum;
    return value;
}
}   // namespace f4m_1403ab6e0

// @f4 0x1403ab700
// TESLandTexture::GetSpecularExponent   teslandtexture.cpp:350
namespace f4m_1403ab710 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

unsigned int TESLandTexture_GetSpecularExponent(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1403ab710

// @f4 0x1403ab710
// TESLandTexture::SetSpecularExponent   teslandtexture.cpp:357
namespace f4m_1403ab720 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1403ab720 {
    uint8_t unknown0[56];
    bool value;
};

// Stores the incoming value into the object's field.
void TESLandTexture_SetSpecularExponent(Owner_1403ab720* p, bool value) { p->value = value; }
}   // namespace f4m_1403ab720

// @f4 0x1403ab720
// <lambda_34f346f29baf008f24a5d0e6a3f32f90>::<lambda_34f346f29baf008f24a5d0e6a3f32f90>   bsqueuedresourcecollection.h:216
namespace f4m_1403ab730 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_34f346f2_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403ab730

// @f4 0x1403ab730
// <lambda_34f346f29baf008f24a5d0e6a3f32f90>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403ab740 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_34f346f2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ab740

// @f4 0x1403ab7c0
// <lambda_f9728c43119a862f3e94d3a65641b930>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403ab7d0 {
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

bool lambda_f9728c43_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403ab7d0

// @f4 0x1403ab810
// <lambda_f9728c43119a862f3e94d3a65641b930>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403ab820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f9728c43(ManagedObject* const& object)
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
}   // namespace f4m_1403ab820

// @f4 0x1403ab8a0
// ConcreteFormFactory<TESLandTexture,23>::ConcreteFormFactory<TESLandTexture,23>   tesform.h:206
namespace f4m_1403ab8b0 {
class TESForm;
class TESLandTexture;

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
ConcreteFormFactory<TESLandTexture, 23>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(23, this);
}
}   // namespace f4m_1403ab8b0

// @f4 0x1403ab910
// BSSimpleList<TESGrass *>::~BSSimpleList<TESGrass *>   bssimplelist.inl:40
namespace f4m_1403ab920 {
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
}   // namespace f4m_1403ab920

// @f4 0x1403ab9b0
// ConcreteFormFactory<TESLandTexture,23>::~ConcreteFormFactory<TESLandTexture,23>   tesform.h:207
namespace f4m_1403ab9c0 {
class TESForm;
class TESLandTexture;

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
ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(23);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403ab9c0

// @f4 0x1403aba10
// BSSimpleList<TESGrass *>::`scalar deleting destructor'
namespace f4m_1403aba20 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1403aba20 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1403aba20* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls1403aba20* Cls1403aba20::BSSimpleList_scalar_deleting_destructor(int flags)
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
}   // namespace f4m_1403aba20

// @f4 0x1403aba70
// ConcreteFormFactory<TESLandTexture,23>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403aba80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLandTexture;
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

ConcreteFormFactory<TESLandTexture, 23>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLandTexture, 23>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403aba80
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403abae0
// ConcreteObjectFormFactory<TESLandTexture,23,24,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403abaf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLandTexture;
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

ConcreteFormFactory<TESLandTexture, 23>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLandTexture, 23>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403abaf0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403abb50
// TESLandTexture::`scalar deleting destructor'
namespace f4m_1403abb60 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* DAT_142c865e8[];
void TESLandTexture_ClearData(Object* apThis);
void BSSimpleList_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

Object* TESLandTexture_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c865e8;
	TESLandTexture_ClearData(apThis);
	BSSimpleList_dtor(&apThis->k40);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1403abb60

// @f4 0x1403abbc0
// BSSimpleList<TESGrass *>::AddHead   bssimplelist.inl:93
namespace f4m_1403abbd0 {
struct ListEntry
{
    void* item;
    ListEntry* next;

    explicit ListEntry(void* value) : item(value), next(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* AllocateListEntry()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, sizeof(ListEntry), 0, false);
}

typedef ListEntry* (*CreateEntry)(void* item, void* context);

void BSSimpleList_AddHead(ListEntry* head, void* const& item, CreateEntry create, void* context)
{
    void* value = item;
    if (value)
    {
        if (head->item)
        {
            ListEntry* previous;
            if (create)
                previous = create(head->item, context);
            else
                previous = new (AllocateListEntry()) ListEntry(head->item);
            previous->next = head->next;
            head->next = previous;
            value = item;
        }
        head->item = value;
    }
}
}   // namespace f4m_1403abbd0

// @f4 0x1403abc60
// BSSimpleList<TESGrass *>::AddTail   bssimplelist.inl:237
namespace f4m_1403abc70 {
struct ListItem;

struct ListNode
{
    ListItem* item;
    ListNode* next;

    explicit ListNode(ListItem* value) : item(value), next(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

typedef ListNode* (*CreateListNode)(ListItem* item, void* context);

void BSSimpleList_AddTail(ListNode* head, ListItem* const& item, CreateListNode createNode, void* context)
{
    if (item)
    {
        ListNode* tail = head;
        while (tail->next)
        {
            tail = tail->next;
        }
        if (tail->item)
        {
            if (createNode)
            {
                tail->next = createNode(item, context);
                return;
            }
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ListNode), 0, false);
            tail->next = storage ? new (storage) ListNode(item) : 0;
        }
        else
        {
            tail->item = item;
        }
    }
}
}   // namespace f4m_1403abc70

// @f4 0x1403abd30
// ConcreteFormFactory<TESLandTexture,23>::Create   tesform.h:210
namespace f4m_1403abd40 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class TESGrass;
class BGSTextureSet;
class BGSMaterialType;

class TESForm
{
public:
    TESForm() throw();
    virtual void FormSlot0();
    void SetInitialized(bool initialized) throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

struct TEXTURE_HAVOK_DATA
{
    uint8_t friction;
    uint8_t restitution;
};

// BSSimpleList<TESGrass*> with the engine's inline default ctor (empty list)
struct GrassList_1403abd40 : BSSimpleList<TESGrass*>
{
    GrassList_1403abd40() throw() { m_item = 0; m_pkNext = 0; }
};

// src: RTTI (class name)
class TESLandTexture : public TESForm
{
public:
    TESLandTexture() throw()
    {
        formType = 0x17;
        SetInitialized(true);
        pTextureSet = 0;
        HavokData.friction = 0x1e;
        HavokData.restitution = 0x1e;
        pMaterialType = 0;
        cSpecularExponent = 0x1e;
        iShaderTextureIndex = -1;
    }
    virtual void FormSlot0();

    BGSTextureSet* pTextureSet;                  // 0x20
    TEXTURE_HAVOK_DATA HavokData;                // 0x28
    BGSMaterialType* pMaterialType;              // 0x30
    uint8_t cSpecularExponent;                   // 0x38
    int iShaderTextureIndex;                     // 0x3c
    GrassList_1403abd40 TextureGrassList;        // 0x40
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual TESForm* Create();
};

// src: PC_PDB_2019 0x1403abd40
template <>
TESForm* ConcreteFormFactory<TESLandTexture, 23>::Create()
{
    return new TESLandTexture;
}
}   // namespace f4m_1403abd40

// @f4 0x1403abdd0
// ConcreteFormFactory<TESLandTexture,23>::GetFormID   tesform.h:219
namespace f4m_1403abde0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLandTextureFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x17);
}
}   // namespace f4m_1403abde0

// @f4 0x1403abde0
// ConcreteFormFactory<TESLandTexture,23>::GetFormName   tesform.h:215
namespace f4m_1403abdf0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403abdf0

// @f4 0x1403abdf0
// ConcreteObjectFormFactory<TESLandTexture,23,24,4>::GetObjectCategory   tesform.h:235
namespace f4m_1403abe00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLandTextureFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1403abe00

// @f4 0x1403abe00
// ConcreteObjectFormFactory<TESLandTexture,23,24,4>::GetObjectName   tesform.h:233
namespace f4m_1403abe10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403abe10

// @f4 0x1403abe10
// ConcreteObjectFormFactory<TESLandTexture,23,24,4>::GetObjectType   tesform.h:234
namespace f4m_1403abe20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLandTextureFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x18);
}
}   // namespace f4m_1403abe20

// @f4 0x1403abe20
// BSSimpleList<TESGrass *>::IsInList   bssimplelist.inl:52
namespace f4m_1403abe30 {
struct ListNode
{
    uint64_t value;
    ListNode* next;
};

bool BSSimpleList_IsInList(ListNode* node, const uint64_t& value)
{
    while (node != NULL && node->value != value)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_1403abe30

// @f4 0x1403abe40
// BSSimpleList<TESGrass *>::Remove   bssimplelist.inl:125
namespace f4m_1403abe50 {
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
}   // namespace f4m_1403abe50

// @f4 0x1403abf70
// BSSimpleList<TESGrass *>::RemoveAll   bssimplelist.inl:19
namespace f4m_1403abf80 {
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
}   // namespace f4m_1403abf80

// @f4 0x1403ac040
// BSSimpleList<TESGrass *>::RemoveHead   bssimplelist.inl:190
namespace f4m_1403ac050 {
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
}   // namespace f4m_1403ac050

// @f4 0x1429cbea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429cbeb0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429cbeb0

// @f4 0x1429cbeb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429cbec0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429cbec0

// @f4 0x1429cbec0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cbed0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cbed0

// @f4 0x1429cbed0
// `anonymous namespace'::`dynamic initializer for 'sLandTextureFactory''   teslandtexture.cpp:38
namespace f4m_1429cbee0 {
extern void* sLandTextureFactory_f;
extern void* DAT_142c86898[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLandTextureFactory();
int atexit_f(void (*apFunc)());

void init_sLandTextureFactory()
{
	IFormFactory_RegisterFormFactory(0x17, &sLandTextureFactory_f);
	sLandTextureFactory_f = DAT_142c86898;
	atexit_f(destroy_sLandTextureFactory);
}
}   // namespace f4m_1429cbee0

// @f4 0x142b68f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b68f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b68f50

// @f4 0x142b68f50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b68f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b68f60
