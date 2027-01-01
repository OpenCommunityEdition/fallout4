#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14056e550
// BGSNote::Load   bgsnote.cpp:95
namespace f4m_14056e560 {
// Loads a note record from the plugin file chunk by chunk.

class TESFile
{
public:
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_FORMS = 0x62 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t align);
        ~AutoScrapBuffer();
        char* data;
    };
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};

class NoteFormBase
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void LoadBounds(TESFile* file);
    virtual void V044();
    virtual void LoadPattern(TESFile* file);
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual bool SetFormEditorID(const char* id);
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void* GetObjectTemplate();

    uint64_t unk08[12];
};

class NoteWeightForm
{
public:
    virtual void Unk00();
    float    weight;             // +0x70
    uint32_t unk0c;
    uint8_t  sound[0x10];        // +0x78
};

class NoteModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
};

class NoteFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class NoteIcon
{
public:
    virtual void Unk00();
    uint64_t path;
};

class BGSNote : public NoteFormBase, public NoteWeightForm, public NoteModel, public NoteFullName, public NoteIcon
{
public:
    virtual bool Load(TESFile* apFile);

    uint64_t unkd8;
    uint64_t pickupSound;        // +0xe0
    uint64_t putdownSound;       // +0xe8
    BSFixedString text;          // +0xf0
    uint64_t data;               // +0xf8
    int8_t   type;               // +0x100
};

class TESForm
{
public:
    static void AddCompileIndex(uint32_t& id, TESFile* file);
};

uint32_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(BGSNote* form, TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(BGSNote* form, TESFile* file);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(BGSNote* form, TESFile* file);
void    TESForm_LoadData(BGSNote* form, TESFile* file, void* a, void* b);
void    BGSNote_SetNoteType(BGSNote* form, uint8_t type);
void    TESValueForm_SetFormValue(void* sound, uint32_t value);
void    TESModel_LoadModelChunk(NoteModel* model, TESFile* file);
void    TESFullName_LoadFullNameChunk(NoteFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(NoteIcon* icon, TESFile* file);

// src: PC_PDB_2019 0x14056e560
bool BGSNote::Load(TESFile* apFile)
{
    AutoMemContext context(MEM_CONTEXT_FORMS, false, 0, 0);
    if (TESFile_GetTESForm(apFile) != 0x32)
        return false;
    TESForm_LoadForm(this, apFile);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 0x444e424f:
            LoadBounds(apFile);
            break;
        case 0x44494445:
            {
                AutoMemContext editorContext(MEM_CONTEXT_FORMS, false, 0, 0);
                MemoryManager::AutoScrapBuffer buffer(apFile->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
            }
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, apFile);
            break;
        case 0x4d414e59:
            {
                uint32_t uipickupTemp = 0;
                TESFile_GetChunkData(apFile, &uipickupTemp, 4);
                pickupSound = uipickupTemp;
            }
            break;
        case 0x4d414e5a:
            {
                uint32_t uiputdownTemp = 0;
                TESFile_GetChunkData(apFile, &uiputdownTemp, 4);
                putdownSound = uiputdownTemp;
            }
            break;
        case 0x41544144:
            if (apFile->version >= 0x41) {
                TESForm_LoadData(this, apFile, 0, 0);
                break;
            }
        case 0x4d414e44:
            {
                uint8_t ctype = 0;
                TESFile_GetChunkData(apFile, &ctype, 1);
                BGSNote_SetNoteType(this, ctype);
                weight = 0.0f;
                TESValueForm_SetFormValue(sound, 0);
            }
            break;
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(static_cast<NoteFullName*>(this), apFile);
            break;
        case 0x4d414e53:
            switch (type) {
            case 0:
                {
                    uint32_t itempint = 0;
                    TESFile_GetChunkData(apFile, &itempint, 4);
                    if (type == 0)
                        data = itempint;
                }
                break;
            case 1:
            case 3:
                {
                    uint32_t uitempInt = 0;
                    TESFile_GetChunkData(apFile, &uitempInt, 4);
                    TESForm::AddCompileIndex(uitempInt, apFile);
                    data = uitempInt;
                }
                break;
            }
            break;
        case 0x4d414e50:
            if (type == 2) {
                char cfile[0x104];
                TESFile_GetChunkData(apFile, cfile, 0x104);
                text = cfile;
            }
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(static_cast<NoteIcon*>(this), apFile);
            break;
        case 0x4e525450:
            LoadPattern(apFile);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 0x4c444f4d:
        case 0x54444f4d:
            TESModel_LoadModelChunk(static_cast<NoteModel*>(this), apFile);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    Template_Items_Load(objectTemplate, apFile);
            }
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace f4m_14056e560

// @f4 0x142b6d550
// `anonymous namespace'::`dynamic atexit destructor for 'sNoteFactory''
namespace f4m_142b6d560 {
// Destroys the global ConcreteFormFactory<BGSNote, 50>: clears the factory slot of form type 50 (0x32), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d560 {
public:
    virtual ~FormFactoryBase_142b6d560() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSNote;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d560 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSNote (form type 50).
extern ConcreteFormFactory<BGSNote, 50> sNoteFactory_f;

// Destroys the global factory at shutdown.
void destroy_sNoteFactory()
{
    sNoteFactory_f.ConcreteFormFactory<BGSNote, 50>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d560
