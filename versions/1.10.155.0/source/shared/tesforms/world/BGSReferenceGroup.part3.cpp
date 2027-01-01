#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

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
