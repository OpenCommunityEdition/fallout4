#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x14038d6b0
// BGSReferenceEffect::BGSReferenceEffect   bgsreferenceeffect.cpp:25
namespace f4m_14038d6c0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	volatile unsigned __int64 u20;
	volatile unsigned __int64 u28;
	volatile unsigned int u30;
};
void TESForm_ctor(Object* apThis);
extern void* DAT_142c83cb8[];

Object* BGSReferenceEffect_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->u1a = 0x3c;
	apThis->pVtable = DAT_142c83cb8;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_14038d6c0

// @f4 0x14038d710
// BGSReferenceEffect::Load   bgsreferenceeffect.cpp:47
namespace f4m_14038d720 {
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

class BGSArtObject;
class TESEffectShader;

// src: PC_PDB_2019
class BGSReferenceEffect : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSReferenceEffect::Data); field names: modding community
    struct Data
    {
        BGSArtObject* pArtObject;           // 00
        TESEffectShader* pEffectShader;     // 08
        uint32_t uiFlags;                   // 10
    };

    virtual bool Load(TESFile* file);

    Data tData;                             // 20 DATA
};

// src: PC_PDB_2019 (BGSReferenceEffect::Load)
bool BGSReferenceEffect::Load(TESFile* file)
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
            file->GetChunkDataStructStream(tData);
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
}   // namespace f4m_14038d720

// @f4 0x14038d8e0
// BGSReferenceEffect::InitItemImpl   bgsreferenceeffect.cpp:77
namespace f4m_14038d8f0 {
extern "C" {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cef60[];
extern unsigned char DAT_1436cef88[];

void* TESForm_GetFile(void* pForm, int fileIndex);
void TESForm_AddCompileIndex(unsigned int* puiID, void* pFile);
void* TESForm_GetFormByNumericID(unsigned int uiID);
void TESForm_SetInitialized(void* pForm, bool bInitialized);
__int64 RTDynamicCast(__int64 object, int, __int64, __int64, int);
}

struct BGSReferenceEffectData  // src: PDB 1.10.155
{
    void* pArtObject;      // 0x00
    void* pEffectShader;   // 0x08
    unsigned int uiFlags;  // 0x10
};

struct BGSReferenceEffect  // src: PDB 1.10.155
{
    void* pVtbl;                     // 0x00
    void* pSourceFiles;              // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1A
    BGSReferenceEffectData tData;    // 0x20
};

// BGSReferenceEffect::InitItemImpl  // src: PDB 1.10.155
void BGSReferenceEffect_InitItemImpl(BGSReferenceEffect* self)
{
    unsigned char initByte = (unsigned char)(self->iFormFlags >> 3);
    if ((initByte & 1) == 0)
    {
        unsigned int uiID = (unsigned int)self->tData.pArtObject;
        if (uiID != 0)
        {
            void* pFile = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&uiID, pFile);
            void* pForm = TESForm_GetFormByNumericID(uiID);
            self->tData.pArtObject = (void*)RTDynamicCast((__int64)pForm, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436cef88, 0);
        }

        uiID = (unsigned int)self->tData.pEffectShader;
        if (uiID != 0)
        {
            void* pFile = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&uiID, pFile);
            void* pForm = TESForm_GetFormByNumericID(uiID);
            self->tData.pEffectShader = (void*)RTDynamicCast((__int64)pForm, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436cef60, 0);
        }

        TESForm_SetInitialized(self, true);
    }
}
}   // namespace f4m_14038d8f0

// @f4 0x14038d9b0
// BGSReferenceEffect::InitializeData   bgsreferenceeffect.cpp:37
namespace f4m_14038d9c0 {
struct FormSourceFiles;
struct BGSArtObject;
struct TESEffectShader;

struct TESForm
{
    void* vtable;
    FormSourceFiles* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct BGSReferenceEffect : TESForm
{
    BGSArtObject* effectArt;
    TESEffectShader* effectShader;
    uint32_t effectFlags;

    void BGSReferenceEffect_InitializeData();
};

void BGSReferenceEffect::BGSReferenceEffect_InitializeData()
{
    effectArt = 0;
    effectShader = 0;
    effectFlags = 0;
}
}   // namespace f4m_14038d9c0

// @f4 0x14038d9d0
// BGSReferenceEffect::Data::Clear   bgsreferenceeffect.cpp:94
namespace f4m_14038d9e0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
}
}   // namespace f4m_14038d9e0

// @f4 0x14038d9f0
// BGSReferenceEffect::Data::LoadFrom   bgsreferenceeffect.cpp:103
namespace f4m_14038da00 {
// src: RTTI
class BGSArtObject;
// src: RTTI
class TESEffectShader;

namespace BSStreamer
{
    // src: PC_PDB_2019 BSStreamer::ScrapAllocator
    class ScrapAllocator
    {
    public:
        unsigned char* BufferA;
        unsigned int uiSize;
    };

    // src: PC_PDB_2019 BSStreamer::BaseT
    template<class Allocator>
    class BaseT : public Allocator
    {
    public:
        mutable unsigned char* pLoc;
        unsigned short usVersion;
    };

    // src: PC_PDB_2019 BSStreamer::ScrapStreamer
    class ScrapStreamer : public BaseT<ScrapAllocator>
    {
    };
}

// src: RTTI
class BGSReferenceEffect
{
public:
    // src: PC_PDB_2019 0x14038da00
    struct Data
    {
        BGSArtObject* pArtObject;
        TESEffectShader* pEffectShader;
        unsigned int uiFlags;

        void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);
    };
};

// src: PC_PDB_2019 0x14038da00
void BGSReferenceEffect::Data::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    unsigned int uiartObject = 0;
    unsigned int uieffectShader = 0;
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uiartObject)[i] = *arStreamer.pLoc++;
    }
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uieffectShader)[i] = *arStreamer.pLoc++;
    }
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uiFlags)[i] = *arStreamer.pLoc++;
    }
    pArtObject = reinterpret_cast<BGSArtObject*>(static_cast<uintptr_t>(uiartObject));
    pEffectShader = reinterpret_cast<TESEffectShader*>(static_cast<uintptr_t>(uieffectShader));
}
}   // namespace f4m_14038da00

// @f4 0x14038dad0
// <lambda_4a57735c83ea32d49c17fb48f5c98090>::<lambda_4a57735c83ea32d49c17fb48f5c98090>   bsqueuedresourcecollection.h:216
namespace f4m_14038dae0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_4a57735c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14038dae0

// @f4 0x14038dae0
// <lambda_4a57735c83ea32d49c17fb48f5c98090>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14038daf0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4a57735c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14038daf0

// @f4 0x14038db50
// <lambda_7bb9a946cf1808e808459e7dcbe7641d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14038db60 {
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

bool lambda_7bb9a946_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14038db60

// @f4 0x14038dba0
// <lambda_7bb9a946cf1808e808459e7dcbe7641d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14038dbb0 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(void* owner, RefTarget* target);

bool lambda_7bb9a946(RefTarget** targetRef)
{
    char* owner = DAT_1458cd0a0;
    RefTarget* target = *targetRef;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace f4m_14038dbb0

// @f4 0x14038dd30
// ConcreteFormFactory<BGSReferenceEffect,60>::ConcreteFormFactory<BGSReferenceEffect,60>   tesform.h:206
namespace f4m_14038dd40 {
class TESForm;
class BGSReferenceEffect;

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
ConcreteFormFactory<BGSReferenceEffect, 60>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(60, this);
}
}   // namespace f4m_14038dd40

// @f4 0x14038de10
// ConcreteFormFactory<BGSReferenceEffect,60>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038de20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSReferenceEffect;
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

ConcreteFormFactory<BGSReferenceEffect, 60>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSReferenceEffect, 60>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038de20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038de80
// ConcreteObjectFormFactory<BGSReferenceEffect,60,89,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14038de90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSReferenceEffect;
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

ConcreteFormFactory<BGSReferenceEffect, 60>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSReferenceEffect, 60>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14038de90
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038def0
// BGSReferenceEffect::`scalar deleting destructor'
namespace f4m_14038df00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSReferenceEffect, vtable slot 0 is its scalar deleting destructor)
class BGSReferenceEffect
{
public:
	virtual ~BGSReferenceEffect() { TESForm_dtor(this); }

	void* BGSReferenceEffect_scalar_deleting_destructor(unsigned int flags);
};

void* BGSReferenceEffect::BGSReferenceEffect_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSReferenceEffect::~BGSReferenceEffect();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14038df00

// @f4 0x14038df50
// BGSReferenceEffect::ClearData   bgsreferenceeffect.h:54
namespace f4m_14038df60 {
// Clears a reference effect form's data: no art object, no effect shader, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSArtObject;
class TESEffectShader;

struct BGSReferenceEffectData
{
    BGSArtObject* artObject;
    TESEffectShader* effectShader;
    uint32_t flags;
};

// src: RTTI (BGSReferenceEffect)
class BGSReferenceEffect
{
public:
    void BGSReferenceEffect_ClearData();

    unsigned char unknown000[0x20];
    BGSReferenceEffectData data;
};

void BGSReferenceEffect::BGSReferenceEffect_ClearData()
{
    data.artObject = 0;
    data.effectShader = 0;
    data.flags = 0;
}
}   // namespace f4m_14038df60

// @f4 0x14038df60
// ConcreteFormFactory<BGSReferenceEffect,60>::Create   tesform.h:210
namespace f4m_14038df70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    explicit TESForm(unsigned char type) { TESForm_ctor(this); formType = type; }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BGSArtObject;
class TESEffectShader;

class BGSReferenceEffect : public TESForm {
    struct Data {
        BGSArtObject* artObject;
        TESEffectShader* effectShader;
        unsigned flags;
        Data() : artObject(0), effectShader(0), flags(0) {}
    };
    Data data;
public:
    BGSReferenceEffect() : TESForm(60) {}
    virtual ~BGSReferenceEffect();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x14038df70
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSReferenceEffect, 60>::Create();
}   // namespace f4m_14038df70

// @f4 0x14038dfe0
// ConcreteFormFactory<BGSReferenceEffect,60>::GetFormID   tesform.h:219
namespace f4m_14038dff0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReferenceEffect factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReferenceEffectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3c);
}
}   // namespace f4m_14038dff0

// @f4 0x14038dff0
// ConcreteFormFactory<BGSReferenceEffect,60>::GetFormName   tesform.h:215
namespace f4m_14038e000 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038e000

// @f4 0x14038e000
// ConcreteObjectFormFactory<BGSReferenceEffect,60,89,7>::GetObjectCategory   tesform.h:235
namespace f4m_14038e010 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReferenceEffect factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReferenceEffectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14038e010

// @f4 0x14038e010
// ConcreteObjectFormFactory<BGSReferenceEffect,60,89,7>::GetObjectName   tesform.h:233
namespace f4m_14038e020 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14038e020

// @f4 0x14038e020
// ConcreteObjectFormFactory<BGSReferenceEffect,60,89,7>::GetObjectType   tesform.h:234
namespace f4m_14038e030 {
class ReferenceEffectFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_GetObjectType() const;
};

// The factory's registered object type for BGSReferenceEffect.
unsigned int ReferenceEffectFormFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 89;
}
}   // namespace f4m_14038e030

// @f4 0x1429cb030
// `anonymous namespace'::`dynamic initializer for 'sRefEffectFactory''   bgsreferenceeffect.cpp:19
namespace f4m_1429cb040 {
extern void* sRefEffectFactory_f;
extern void* DAT_142c83f68[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sRefEffectFactory();
int atexit_f(void (*apFunc)());

void init_sRefEffectFactory()
{
	IFormFactory_RegisterFormFactory(0x3c, &sRefEffectFactory_f);
	sRefEffectFactory_f = DAT_142c83f68;
	atexit_f(destroy_sRefEffectFactory);
}
}   // namespace f4m_1429cb040
