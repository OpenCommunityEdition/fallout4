#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1405679f0
// BGSIdleMarker::BGSIdleMarker   bgsidlemarker.cpp:37
namespace f4m_140567a00 {
uint64_t TESBoundObject_ctor();
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t TESModel_ctor(uint64_t);
uint64_t BGSIdleCollection_ctor(uint64_t);

extern unsigned char DAT_142cb4c78[];
extern unsigned char DAT_142cb4fb8[];
extern unsigned char DAT_142cb5000[];
extern unsigned char DAT_142cb5028[];
extern unsigned char DAT_142cb5088[];

uint64_t BGSIdleMarker_ctor(uint64_t arg1)
{
    TESBoundObject_ctor();
    BGSKeywordForm_ctor(arg1 + 0x68);
    TESModel_ctor(arg1 + 0x88);
    BGSIdleCollection_ctor(arg1 + 0xb8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x31;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb4c78);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142cb4fb8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x70) = reinterpret_cast<uintptr_t>(DAT_142cb5000);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = reinterpret_cast<uintptr_t>(DAT_142cb5028);
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142cb5088);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0xe0) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_140567a00

// @f4 0x140567aa0
// BGSIdleMarker::~BGSIdleMarker   bgsidlemarker.cpp:45
namespace f4m_140567ab0 {
uint64_t BGSIdleCollection_dtor(uint64_t);
uint64_t TESModel_dtor(uint64_t);
uint64_t BGSKeywordForm_dtor(uint64_t);
uint64_t TESBoundObject_dtor(uint64_t);

extern unsigned char DAT_142cb4c78[];
extern unsigned char DAT_142cb4fb8[];
extern unsigned char DAT_142cb5000[];
extern unsigned char DAT_142cb5028[];
extern unsigned char DAT_142cb5088[];

uint64_t BGSIdleMarker_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8) - 0xb8) = reinterpret_cast<uintptr_t>(DAT_142cb4c78);
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8) - 0x50) = reinterpret_cast<uintptr_t>(DAT_142cb4fb8);
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8) - 0x48) = reinterpret_cast<uintptr_t>(DAT_142cb5000);
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8) - 0x30) = reinterpret_cast<uintptr_t>(DAT_142cb5028);
    *reinterpret_cast<uint64_t*>((arg1 + 0xb8)) = reinterpret_cast<uintptr_t>(DAT_142cb5088);
    BGSIdleCollection_dtor((arg1 + 0xb8));
    TESModel_dtor(arg1 + 0x88);
    BGSKeywordForm_dtor(arg1 + 0x68);
    return TESBoundObject_dtor(arg1);
}
}   // namespace f4m_140567ab0

// @f4 0x140567b30
// BGSIdleMarker::Load   bgsidlemarker.cpp:73
namespace f4m_140567b40 {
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
    CHUNK_KSIZ = 0x5A49534B,
    CHUNK_IDLF = 0x464C4449,
    CHUNK_IDLC = 0x434C4449,
    CHUNK_IDLA = 0x414C4449,
    CHUNK_IDLT = 0x544C4449,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_QNAM = 0x4D414E51,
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

class TESIdleForm;
class BGSKeyword;

// src: symbol map (the game's global array operators)
void* operator new[](size_t size);
void operator delete[](void* memory);

// src: symbol map (LoadBGSIdleCollectionHelper::LoadIdleArray)
namespace LoadBGSIdleCollectionHelper
{
    void LoadIdleArray(TESFile* file, uint8_t count, TESIdleForm**& idles);
}

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: symbol map (BGSKeywordForm::Load)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    void Load(TESFile* file);

    BGSKeyword** m_keywords;    // 08
    uint32_t m_numKeywords;     // 10
    uint8_t pad14[0x20 - 0x14];
};

// src: RTTI (BGSIdleCollection)
class BGSIdleCollection
{
public:
    virtual ~BGSIdleCollection();

    uint8_t m_flags;            // 08 IDLF
    uint8_t m_idleCount;            // 09 IDLC
    TESIdleForm** m_idles;      // 10 IDLA
    float m_timer;              // 18 IDLT
};

// src: RTTI (BGSIdleMarker)
class BGSIdleMarker : public TESBoundObject, public BGSKeywordForm, public TESModel, public BGSIdleCollection
{
public:
    virtual bool Load(TESFile* file);

    TESForm* m_animArchType;    // d8 PNAM
    TESForm* m_flavorAnim;      // e0 QNAM
};

// src: symbol map (BGSIdleMarker::Load)
bool BGSIdleMarker::Load(TESFile* file)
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
        case CHUNK_KSIZ:
            BGSKeywordForm::Load(file);
            break;
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->TESModel_LoadModelChunk(file);
            break;
        case CHUNK_IDLF:
            file->TESFile_GetChunkData_2(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_IDLC: {
            FormTypeScope scope(0x62);
            if (file->m_chunkSize == 1) {
                file->TESFile_GetChunkData_2(&m_idleCount, sizeof(m_idleCount));
            } else {
                uint32_t count = 0;
                file->TESFile_GetChunkData_2(&count, sizeof(count));
                m_idleCount = (uint8_t)count;
            }
            if (m_idleCount) {
                if (m_idles)
                    delete[] m_idles;
                m_idles = new TESIdleForm*[m_idleCount];
                memset(m_idles, 0, m_idleCount * sizeof(TESIdleForm*));
            }
            scope.Restore();
            break;
        }
        case CHUNK_IDLA:
            LoadBGSIdleCollectionHelper::LoadIdleArray(file, m_idleCount, m_idles);
            break;
        case CHUNK_IDLT:
            file->TESFile_GetChunkData_2(&m_timer, sizeof(m_timer));
            break;
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_animArchType = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_QNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_flavorAnim = (TESForm*)(uintptr_t)formID;
            break;
        }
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
}   // namespace f4m_140567b40

// @f4 0x140567ed0
// BGSIdleMarker::InitItemImpl   bgsidlemarker.cpp:50
namespace f4m_140567ee0 {
struct TESForm;

struct ModelNode
{
    void** vtable;
};

union KeywordSlot
{
    uint32_t formID;
    TESForm* form;
};

struct BGSIdleMarker
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    ModelNode node88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    KeywordSlot keyword1;
    KeywordSlot keyword2;

    void BGSIdleMarker_InitItemImpl();
};

extern bool DAT_14378f110;
extern void* DAT_1436cb140;   // RTTI type descriptor of TESForm (src: RTTI)
extern void* DAT_1436cdf48;   // RTTI type descriptor of BGSKeyword (src: RTTI)

int BSFixedString_QLength(void* object);
void* TESForm_GetFile(BGSIdleMarker* self, int32_t value);
void TESForm_AddCompileIndex(uint32_t* formID, void* handle);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInitialized(BGSIdleMarker* self, bool value);

// Runtime helper of the cast operator: object, base offset, source and target type descriptors, is-reference.
extern "C" void* RTDynamicCast(void* object, int32_t baseOffset, void* sourceType, void* targetType, int32_t isReference);

void BGSIdleMarker::BGSIdleMarker_InitItemImpl()
{
    uint8_t flags = (uint8_t)(this->flags10 >> 3);
    if (flags & 1)
        return;

    if (DAT_14378f110)
    {
        if (!BSFixedString_QLength(&this->unk90))
            ((void (*)(ModelNode*, const char*))this->node88.vtable[8])(&this->node88, "marker_idle.nif");
    }

    uint32_t formID = this->keyword1.formID;
    if (formID)
    {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(this, -1));
        this->keyword1.form = (TESForm*)RTDynamicCast(TESForm_GetFormByNumericID(formID), 0, &DAT_1436cb140, &DAT_1436cdf48, 0);
    }

    formID = this->keyword2.formID;
    if (formID)
    {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(this, -1));
        this->keyword2.form = (TESForm*)RTDynamicCast(TESForm_GetFormByNumericID(formID), 0, &DAT_1436cb140, &DAT_1436cdf48, 0);
    }

    TESForm_SetInitialized(this, true);
}
}   // namespace f4m_140567ee0

// @f4 0x140567fe0
// BGSIdleMarker::Clone3D   bgsidlemarker.cpp:120
namespace f4m_140567ff0 {
class BSFixedString;
class MemoryManager;
void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *a2);
class BSFixedString {
public:
    unsigned int QLength() const;
};
class MemoryManager {
    friend void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern char DAT_14378f110;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void TESBoundObject_Clone3DMarker(uint8_t *, uint8_t *, uint8_t *, uint8_t *, char *, float);

uint64_t BSFixedString_ctor(uint8_t *);
uint64_t BSFixedString_ctor_2(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

uint8_t NiObjectNET_SetName(uint64_t, uint64_t);
uint64_t BSFadeNode_ctor(uint8_t *);

inline uint32_t decref_17(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

void BGSIdleMarker_Clone3D(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    int64_t *v1;
    int64_t *v2;
    uint64_t v3;
    uint32_t v4;
    char *v5;
    uint8_t *v6;
    uint8_t *this_00;
    int64_t *v7;
    uint64_t v8;
    uint64_t home_20;
    uint8_t s28[16];

    v2 = *(int64_t **)a2;
    v7 = (int64_t *)0x0;
    if (v2 != (int64_t *)0x0) {
        *(uint64_t *)a2 = 0;
        v1 = v2 + 1;
        decref_17(v1, v2);
    }
    if (DAT_14378f110 != '\0') {
        v4 = ((BSFixedString *)((uint8_t *)(self + 0x90)))->QLength();
        if (v4 != 0) {
            v5 = (char *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(self + 0x88) + 0x38))(self + 0x88);
        }
        else {
            v5 = "marker_idle.nif";
        }
        v6 = (uint8_t *)BSFixedString_ctor((uint8_t *)(&home_20));
        TESBoundObject_Clone3DMarker((uint8_t *)self,(uint8_t *)0x0,a2,v6,v5,1.0f);
        v6 = (uint8_t *)(&home_20);
    }
    else {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x1c0, 0x10, true)));
        if (this_00 != (uint8_t *)0x0) {
            v7 = (int64_t *)BSFadeNode_ctor(this_00);
        }
        v2 = *(int64_t **)a2;
        if (v2 != v7) {
            if (v7 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v7 + 1));
            }
            *(int64_t **)a2 = v7;
            if (v2 != (int64_t *)0x0) {
                v7 = v2 + 1;
                if (_InterlockedDecrement((long *)&*(int *)v7) == 0) {
                    (*(void (**)(int64_t *))(*v2 + 8))(v2);
                }
            }
        }
        v3 = *(uint64_t *)a2;
        v5 = (char *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)self + 0x1d0))(self);
        v8 = BSFixedString_ctor_2(s28,v5);
        NiObjectNET_SetName(v3,v8);
        v6 = s28;
    }
    BSFixedString_dtor(v6);
    return;
}
}   // namespace f4m_140567ff0

// @f4 0x140568130
// BGSIdleMarker::UnClone3D   bgsidlemarker.cpp:145
namespace f4m_140568140 {
void TESObject_ClearRequesterHandle();

void BGSIdleMarker_UnClone3D(void)
{
    TESObject_ClearRequesterHandle();
    return;
}
}   // namespace f4m_140568140

// @f4 0x140568140
// ConcreteFormFactory<BGSIdleMarker,49>::ConcreteFormFactory<BGSIdleMarker,49>   tesform.h:206
namespace f4m_140568150 {
class TESForm;
class BGSIdleMarker;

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
ConcreteFormFactory<BGSIdleMarker, 49>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(49, this);
}
}   // namespace f4m_140568150

// @f4 0x1405681b0
// ConcreteFormFactory<BGSIdleMarker,49>::~ConcreteFormFactory<BGSIdleMarker,49>   tesform.h:207
namespace f4m_1405681c0 {
class TESForm;
class BGSIdleMarker;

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
ConcreteFormFactory<BGSIdleMarker, 49>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(49);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1405681c0

// @f4 0x1405682b0
// ConcreteObjectFormFactory<BGSIdleMarker,49,30,4>::`scalar deleting destructor'
namespace f4m_1405682c0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSIdleMarker (form type 0x31).
struct BGSIdleMarkerFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb50c8; // ConcreteFormFactory<BGSIdleMarker, 49> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSIdleMarkerFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSIdleMarkerFormFactory* ConcreteObjectFormFactory_BGSIdleMarker_ScalarDeletingDestructor(BGSIdleMarkerFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb50c8;
    IFormFactory_UnregisterFormFactory(0x31);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1405682c0

// @f4 0x140568320
// BGSIdleMarker::`scalar deleting destructor'
namespace f4m_140568330 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSIdleMarker_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSIdleMarker_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSIdleMarker_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140568330

// @f4 0x140568390
// ConcreteFormFactory<BGSIdleMarker,49>::Create   tesform.h:210
namespace f4m_1405683a0 {
class MemoryManager;
class BGSIdleMarker;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSIdleMarker* BGSIdleMarker_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSIdleMarker, static_cast<ENUM_FORM_ID>(49)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSIdleMarker* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSIdleMarker* ConcreteFormFactory<BGSIdleMarker, static_cast<ENUM_FORM_ID>(49)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xe8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSIdleMarker_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1405683a0

// @f4 0x1405683e0
// ConcreteFormFactory<BGSIdleMarker,49>::GetFormID   tesform.h:219
namespace f4m_1405683f0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSIdleMarker;

const ENUM_FORM_ID kIDLM = static_cast<ENUM_FORM_ID>(0x31);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSIdleMarker, kIDLM>*)
{
    return kIDLM;
}
}   // namespace f4m_1405683f0

// @f4 0x1405683f0
// ConcreteFormFactory<BGSIdleMarker,49>::GetFormName   tesform.h:215
namespace f4m_140568400 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140568400

// @f4 0x140568400
// BGSIdleMarker::GetIgnoredBySandbox   bgsidlemarker.h:52
namespace f4m_140568410 {
// src: RTTI .?AVBGSIdleMarker@@; slot 39 of its vtable reads one bit of the marker's flags. Its real name is not known
// yet.
class BGSIdleMarker {
public:
    virtual uint32_t BGSIdleMarker_GetIgnoredBySandbox();  // vtable slot 39

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint8_t flags;  // C0
};

// Returns flag bit 4 of the marker as 0 or 1.
uint32_t BGSIdleMarker::BGSIdleMarker_GetIgnoredBySandbox()
{
    return (flags >> 4) & 1;
}
}   // namespace f4m_140568410

// @f4 0x140568410
// BGSIdleCollection::GetNoSandboxAllowed   bgsidlecollection.h:104
namespace f4m_140568420 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
};



unsigned int BGSIdleCollection_GetNoSandboxAllowed(Object* apThis)
{

	return (apThis->u8 >> 4) & 1;
}
}   // namespace f4m_140568420

// @f4 0x140568420
// ConcreteObjectFormFactory<BGSIdleMarker,49,30,4>::GetObjectCategory   tesform.h:235
namespace f4m_140568430 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSIdleMarker;

const OBJECT_CATEGORY_TYPE kBGSIdleMarkerObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(4);
typedef ConcreteObjectFormFactory<
    BGSIdleMarker, static_cast<ENUM_FORM_ID>(0x31),
    static_cast<OBJECT_TYPE>(30), kBGSIdleMarkerObjectCategory> BGSIdleMarkerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSIdleMarkerObjectFactory*)
{
    return kBGSIdleMarkerObjectCategory;
}
}   // namespace f4m_140568430

// @f4 0x140568430
// ConcreteObjectFormFactory<BGSIdleMarker,49,30,4>::GetObjectName   tesform.h:233
namespace f4m_140568440 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140568440

// @f4 0x140568440
// ConcreteObjectFormFactory<BGSIdleMarker,49,30,4>::GetObjectType   tesform.h:234
namespace f4m_140568450 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSIdleMarker;

const OBJECT_TYPE kBGSIdleMarkerObjectType = static_cast<OBJECT_TYPE>(30);
typedef ConcreteObjectFormFactory<
    BGSIdleMarker, static_cast<ENUM_FORM_ID>(0x31),
    kBGSIdleMarkerObjectType, static_cast<OBJECT_CATEGORY_TYPE>(4)> BGSIdleMarkerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSIdleMarkerObjectFactory*)
{
    return kBGSIdleMarkerObjectType;
}
}   // namespace f4m_140568450

// @f4 0x1429d3be0
// `anonymous namespace'::`dynamic initializer for 'sIdleMarkerFactory''   bgsidlemarker.cpp:32
namespace f4m_1429d3bf0 {
extern void* sIdleMarkerFactory_f;
extern void* DAT_142cb5118[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sIdleMarkerFactory();
int atexit_f(void (*apFunc)());

void init_sIdleMarkerFactory()
{
	IFormFactory_RegisterFormFactory(0x31, &sIdleMarkerFactory_f);
	sIdleMarkerFactory_f = DAT_142cb5118;
	atexit_f(destroy_sIdleMarkerFactory);
}
}   // namespace f4m_1429d3bf0
