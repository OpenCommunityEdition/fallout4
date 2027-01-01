#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "TESForm.h"
#include <stdint.h>
#include <cstring>

// @f4 0x14006b480
// BGSDualCastDataDEF::LoadFrom   bgsdualcastdata.cpp:48
namespace f4m_14006b480 {
// src: PC_PDB_2019 0x14006b480
// src: PC_PDB_2019 0x14006b480

struct LoadBuf_14006b480 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* m_ptr;

    void Read(void* dst, uint32_t size) {
        for (uint32_t i = 0; i < size; ++i) {
            ((uint8_t*)dst)[i] = *m_ptr++;
        }
    }
};

struct BGSDualCastDataDEF_14006b480 {
    uint64_t pProjectile;
    uint64_t pExplosion;
    uint64_t pEffectShader;
    uint64_t pHitEffectArt;
    uint64_t pImpactDataSet;
    uint32_t uiFlags;

    void LoadFrom(LoadBuf_14006b480* buf);
};

void BGSDualCastDataDEF_14006b480::LoadFrom(LoadBuf_14006b480* buf) {
    uint32_t f1 = 0;
    uint32_t f2 = 0;
    uint32_t f3 = 0;
    uint32_t f4 = 0;
    uint32_t f5 = 0;
    buf->Read(&f1, 4);
    buf->Read(&f2, 4);
    buf->Read(&f3, 4);
    buf->Read(&f4, 4);
    buf->Read(&f5, 4);
    buf->Read((uint8_t*)&uiFlags + 0, 1);
    buf->Read((uint8_t*)&uiFlags + 1, 1);
    buf->Read((uint8_t*)&uiFlags + 2, 1);
    buf->Read((uint8_t*)&uiFlags + 3, 1);
    pProjectile = f1;
    pExplosion = f2;
    pEffectShader = f3;
    pHitEffectArt = f4;
    pImpactDataSet = f5;
}
}   // namespace f4m_14006b480

// @f4 0x14006b620
// BGSDualCastData::BGSDualCastData   bgsdualcastdata.cpp:64
namespace f4m_14006b620 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x4d];
	volatile unsigned __int64 u68;
	volatile unsigned __int64 u70;
	volatile unsigned __int64 u78;
	volatile unsigned __int64 u80;
	volatile unsigned __int64 u88;
	volatile unsigned int u90;
};
extern void* DAT_142c4d8a8[];
void TESBoundObject_ctor(Object* apThis);

Object* BGSDualCastData_ctor(Object* apThis)
{
	TESBoundObject_ctor(apThis);
	apThis->pVtable = DAT_142c4d8a8;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u1a = 0x85;
	return apThis;
}
}   // namespace f4m_14006b620

// @f4 0x14006b670
// BGSDualCastData::~BGSDualCastData   bgsdualcastdata.cpp:70
namespace f4m_14006b670 {
extern "C" {
    void TESForm_ClearData(void*);
    void* TESBoundObject_dtor(void*);
}

class BGSDualCastData {
public:
    virtual ~BGSDualCastData() {}
};

void* BGSDualCastData_dtor(BGSDualCastData* self)
{
    self->BGSDualCastData::BGSDualCastData();
    TESForm_ClearData(self);
    return TESBoundObject_dtor(self);
}
}   // namespace f4m_14006b670

// @f4 0x14006b6a0
// BGSDualCastData::Load   bgsdualcastdata.cpp:78
namespace f4m_14006b6a0 {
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

// src: PC_PDB_2019 (layout only)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: PC_PDB_2019 (size only)
struct BGSDualCastDataDEF
{
    uint8_t pad[0x30];
};

// src: PC_PDB_2019
class BGSDualCastData : public TESBoundObject
{
public:
    virtual bool Load(TESFile* file);

    BGSDualCastDataDEF Data;                // 68 DATA
};

// src: PC_PDB_2019 (BGSDualCastData::Load)
bool BGSDualCastData::Load(TESFile* file)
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
        case CHUNK_DATA:
            file->GetChunkDataStructStream(Data);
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
}   // namespace f4m_14006b6a0

// @f4 0x14006b870
// BGSDualCastData::InitItemImpl   bgsdualcastdata.cpp:108
namespace f4m_14006b870 {
struct TESFile;

struct TESFile
{
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cef10[];
extern unsigned char DAT_1436cef38[];
extern unsigned char DAT_1436cef60[];
extern unsigned char DAT_1436cef88[];
extern unsigned char DAT_1436cefb0[];
void* TESForm_GetFormByNumericID(int);
void TESForm_AddCompileIndex(unsigned int& uiID, TESFile* apFile);
void TESForm_SetInitialized(void*, unsigned char);
extern "C" TESFile* TESForm_GetFile(void* apForm, int aiIndex);
extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);

struct BGSDualCastData
{
    uint8_t pad0[0x10];
    uint32_t flags;
    uint8_t pad14[0x54];
    uint32_t m68;
    uint8_t pad6c[0x4];
    uint32_t m70;
    uint8_t pad74[0x4];
    uint32_t m78;
    uint8_t pad7c[0x4];
    uint32_t m80;
    uint8_t pad84[0x4];
    uint32_t m88;
};

void BGSDualCastData_InitItemImpl(BGSDualCastData* apThis)
{
    unsigned int uiID;
    uint8_t bFlag;
    uiID = apThis->flags;
    bFlag = (uint8_t)(uiID >> 3);
    if ((bFlag & 1) == 0)
    {
        uiID = apThis->m68;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cef10, 0);
            (*(void**)&apThis->m68) = pkCast;
        }
        uiID = apThis->m70;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cef38, 0);
            (*(void**)&apThis->m70) = pkCast;
        }
        uiID = apThis->m78;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cef60, 0);
            (*(void**)&apThis->m78) = pkCast;
        }
        uiID = apThis->m80;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cef88, 0);
            (*(void**)&apThis->m80) = pkCast;
        }
        uiID = apThis->m88;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, DAT_1436cb140, DAT_1436cefb0, 0);
            (*(void**)&apThis->m88) = pkCast;
        }
        TESForm_SetInitialized(apThis, 1);
    }
}
}   // namespace f4m_14006b870

// @f4 0x14006ba40
// <lambda_470534c63f20c7b724313cdb4ac4aa7b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14006ba40 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_470534c6_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006ba40

// @f4 0x14006bab0
// <lambda_9ee78ffb24a8625df4a517070e3a64bb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14006bab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9ee78ffb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14006bab0

// @f4 0x14006bb00
// <lambda_9ee78ffb24a8625df4a517070e3a64bb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14006bb00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9ee78ffb(ManagedObject* const& object)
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
}   // namespace f4m_14006bb00

// @f4 0x14006bb60
// TESFile::GetChunkDataStructStream<BGSDualCastDataDEF>   tesfile.h:638
namespace f4m_14006bb60 {
extern "C" {
    void BSStreamer_ScrapAllocator_Allocate(void*);
    uint8_t TESFile_GetChunkData_2(void*, void*, uint32_t);
    void BGSDualCastDataDEF_LoadFrom(void*, void*);
    void BSStreamer_ScrapAllocator_Free(void*);
}

struct Local {
    void* f0;
    uint32_t f8;
    void* f10;
    uint16_t f18;
    char pad[6];
};

uint8_t TESFile_GetChunkDataStructStream(void* self, void* arg)
{
    Local loc;
    loc.f8 = *(uint32_t*)((char*)self + 0x2b8);
    BSStreamer_ScrapAllocator_Allocate(&loc);
    uint16_t w = *(uint16_t*)((char*)self + 0x2b0);
    loc.f10 = loc.f0;
    loc.f18 = w;
    uint8_t r = TESFile_GetChunkData_2(self, loc.f0, loc.f8);
    if (r)
        BGSDualCastDataDEF_LoadFrom(arg, &loc);
    BSStreamer_ScrapAllocator_Free(&loc);
    return r;
}
}   // namespace f4m_14006bb60

// @f4 0x14006bcd0
// TESForm::InitItemTT<BGSArtObject,TESForm::DefaultFormIDResolver<BGSArtObject> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSArtObject_DEFINED")
namespace f4m_14006bcd0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSArtObject_DEFINED
#define F4_FORM_REFERENCE_BGSArtObject_DEFINED
class BGSArtObject : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSArtObject>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSArtObject*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006bcd0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSArtObject_DEFINED")

// @f4 0x14006bd50
// TESForm::InitItemTT<BGSExplosion,TESForm::DefaultFormIDResolver<BGSExplosion> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSExplosion_DEFINED")
namespace f4m_14006bd50 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSExplosion_DEFINED
#define F4_FORM_REFERENCE_BGSExplosion_DEFINED
class BGSExplosion : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<BGSExplosion>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSExplosion*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006bd50
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSExplosion_DEFINED")

// @f4 0x14006c040
// TESForm::DefaultFormIDResolver<BGSArtObject>::operator()   tesform.h:1147
namespace f4m_14006c040 {
class BGSArtObject : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSArtObject; looks up a form and checks the requested type.
BGSArtObject* LookupArtObject(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSArtObject*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14006c040

// @f4 0x14006c070
// TESForm::DefaultFormIDResolver<BGSExplosion>::operator()   tesform.h:1147
namespace f4m_14006c070 {
class BGSExplosion : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSExplosion; looks up a form and checks the requested type.
BGSExplosion* LookupExplosionForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSExplosion*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14006c070

// @f4 0x14006c210
// BGSDualCastData::`scalar deleting destructor'
namespace f4m_14006c210 {
extern "C" char DAT_142c4d8a8[];
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void TESForm_ClearData(void*);
extern "C" void TESBoundObject_dtor(void*);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct S { void* vtbl; };
S* BGSDualCastData_scalar_deleting_destructor(S* self, uint32_t flags)
{
    self->vtbl = DAT_142c4d8a8;
    TESForm_ClearData(self);
    TESBoundObject_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, nullptr);
    }
    return self;
}
}   // namespace f4m_14006c210

// @f4 0x1429a3000
// `anonymous namespace'::`dynamic initializer for 'sDualCastDataFactory''   bgsdualcastdata.cpp:42
namespace f4m_1429a3010 {
extern void* sDualCastDataFactory_f;
extern void* DAT_142c4dc38[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sDualCastDataFactory();
int atexit_f(void (*apFunc)());

void init_sDualCastDataFactory()
{
	IFormFactory_RegisterFormFactory(0x85, &sDualCastDataFactory_f);
	sDualCastDataFactory_f = DAT_142c4dc38;
	atexit_f(destroy_sDualCastDataFactory);
}
}   // namespace f4m_1429a3010

// @f4 0x142b52ad0
// `anonymous namespace'::`dynamic atexit destructor for 'sDualCastDataFactory''
namespace f4m_142b52ae0 {
class BGSDualCastData;

// Creates forms of one type.  src: RTTI
class IFormFactory
{
public:
    virtual void* Create();
};

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(IFormFactory* factory);

// The factory for one form class and form type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

extern ConcreteFormFactory<BGSDualCastData, 0x85> sDualCastDataFactory_f;

// At-exit destructor of the dual cast data factory: unregisters form type 0x85.
void destroy_sDualCastDataFactory()
{
    sDualCastDataFactory_f.ConcreteFormFactory<BGSDualCastData, 0x85>::~ConcreteFormFactory();
}
}   // namespace f4m_142b52ae0
