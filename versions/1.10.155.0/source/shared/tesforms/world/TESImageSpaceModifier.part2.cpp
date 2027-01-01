#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include "Setting.h"

// @f4 0x14039abd0
// TESImageSpaceModifier::Load   tesimagespacemodifier.cpp:339
namespace f4m_14039abe0 {
// Loads an image space modifier form from the plugin file: reads every chunk,
// resolving each animated value into a shared interpolator pointer.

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
typedef MemoryManager::AutoScrapBuffer ScrapBuffer;

class NiRefObject
{
public:
    virtual void V0();
    virtual void DeleteThis();
    volatile long refCount;      // +0x08

    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
};

struct TexturePtr
{
    void Set(NiRefObject* object)
    {
        NiRefObject* old = ptr;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
    NiRefObject* ptr;
};

struct MaterialPtr
{
    void Set(NiRefObject* object)
    {
        NiRefObject* old = ptr;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
    NiRefObject* ptr;
};

struct TextureRef
{
    NiRefObject* ptr;
};

struct ColorRef
{
    NiRefObject* ptr;
};

struct DefaultColor
{
    DefaultColor(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r;
    float g;
    float b;
    float a;
};

class FormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class TESImageSpaceModifier : public FormPart
{
public:
    virtual bool Load(TESFile* apFile);

    uint8_t  flags;              // +0x20
    uint8_t  unk21[7];
    uint32_t slotIds[21][2];     // +0x28
    uint32_t tintId;             // +0xd0  TNAM
    uint32_t baseId;             // +0xd4  BNAM
    uint32_t vId;                // +0xd8  VNAM
    uint32_t rId;                // +0xdc  RNAM
    uint32_t sId;                // +0xe0  SNAM
    uint32_t uId;                // +0xe4  UNAM
    uint32_t unke8[3];
    uint32_t wId;                // +0xf4  WNAM
    uint32_t xId;                // +0xf8  XNAM
    uint32_t yId;                // +0xfc  YNAM
    uint32_t unk100;
    uint32_t name1Id;            // +0x104
    uint32_t name2Id;            // +0x108
    uint32_t name3Id;            // +0x10c
    uint32_t name4Id;            // +0x110
    uint32_t name5Id;            // +0x114
    uint32_t name6Id;            // +0x118
    uint32_t unk11c;
    TexturePtr slots[21][2];     // +0x120
    TexturePtr base;             // +0x270
    TextureRef v;                // +0x278
    ColorRef tint;               // +0x280
    ColorRef name3;              // +0x288
    TexturePtr r;                // +0x290
    TextureRef s;                // +0x298
    TextureRef u;                // +0x2a0
    MaterialPtr name1;            // +0x2a8
    TextureRef name2;            // +0x2b0
    TextureRef w;                // +0x2b8
    TextureRef x;                // +0x2c0
    TextureRef y;                // +0x2c8
    TextureRef name5;            // +0x2d0
    MaterialPtr name6;            // +0x2d8
    TextureRef name4;            // +0x2e0
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(TESImageSpaceModifier* form, TESFile* file);
void    TESForm_SetInitialized(TESImageSpaceModifier* form, bool done);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TESImageSpaceModifier* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESImageSpaceModifier* form, TESFile* file);
NiRefObject* LoadChunk(TESFile* file, uint32_t* id, uint8_t flags, float scale);
NiRefObject* LoadChunkColor(TESFile* file, uint32_t* id, uint8_t flags, const DefaultColor& color);
void    NiPointer_op_assign(TextureRef* ref, NiRefObject* object);
void    NiPointer_op_assign_2(ColorRef* ref, NiRefObject* object);
extern "C" const float TESImageSpaceModifier_fOpDefault[];

// src: PC_PDB_2019 0x14039abe0
bool TESImageSpaceModifier::Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x5d)
        return false;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        {
            switch (chunk) {
            case 'MANB':
                base.Set(LoadChunk(apFile, &baseId, flags, 0.0f));
                break;
            case '5MAN':
                NiPointer_op_assign(&name5, LoadChunk(apFile, &name5Id, flags, 0.0f));
                break;
            case '4MAN':
                NiPointer_op_assign(&name4, LoadChunk(apFile, &name4Id, flags, 0.0f));
                break;
            case '3MAN':
                NiPointer_op_assign_2(&name3, LoadChunkColor(apFile, &name3Id, flags, DefaultColor(1.0f, 1.0f, 1.0f, 0.0f)));
                break;
            case '2MAN':
                NiPointer_op_assign(&name2, LoadChunk(apFile, &name2Id, flags, 0.0f));
                break;
            case '1MAN':
                name1.Set(LoadChunk(apFile, &name1Id, flags, 0.0f));
                break;
            case '6MAN':
                name6.Set(LoadChunk(apFile, &name6Id, flags, 0.0f));
                break;
            case 'DNBO':
                LoadBounds(apFile);
                break;
            case 'DIDE':
                {
                    AutoMemContext context(MEM_CONTEXT_FORMS, false, 0, 0);
                    ScrapBuffer buffer(apFile->chunkSize, 8);
                    char* text = buffer.data;
                    TESFile_GetChunkData(apFile, text, apFile->chunkSize);
                    SetFormEditorID(text);
                }
                break;
            case 'DAMV':
                TESForm_LoadVMData(this, apFile);
                break;
            case 'MAND':
                TESFile_GetChunkData(apFile, &flags, 0xfc);
                break;
            case 'MANR':
                r.Set(LoadChunk(apFile, &rId, flags, 0.0f));
                break;
            case 'MANV':
                NiPointer_op_assign(&v, LoadChunk(apFile, &vId, flags, 0.0f));
                break;
            case 'MANS':
                NiPointer_op_assign(&s, LoadChunk(apFile, &sId, flags, 0.0f));
                break;
            case 'MANU':
                NiPointer_op_assign(&u, LoadChunk(apFile, &uId, flags, 0.0f));
                break;
            case 'MANT':
                NiPointer_op_assign_2(&tint, LoadChunkColor(apFile, &tintId, flags, DefaultColor(1.0f, 1.0f, 1.0f, 0.0f)));
                break;
            case 'MANW':
                NiPointer_op_assign(&w, LoadChunk(apFile, &wId, flags, 0.0f));
                break;
            case 'MANX':
                NiPointer_op_assign(&x, LoadChunk(apFile, &xId, flags, 0.0f));
                break;
            case 'MANY':
                NiPointer_op_assign(&y, LoadChunk(apFile, &yId, flags, 0.0f));
                break;
            case 'NRTP':
                LoadPattern(apFile);
                break;
            default:
                if ((uint32_t)(chunk - 0x44414900) <= 0xff) {
                    int32_t slot = chunk & 0x3f;
                    int32_t layer = (chunk >> 6) & 3;
                    slots[slot][layer].Set(LoadChunk(apFile, &slotIds[slot][layer], flags, TESImageSpaceModifier_fOpDefault[layer]));
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        Template_Items_Load(objectTemplate, apFile);
                }
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, apFile);
                break;
            }
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    TESForm_SetInitialized(this, true);
    return true;
}
}   // namespace f4m_14039abe0

// @f4 0x142b68920
// `anonymous namespace'::`dynamic atexit destructor for 'sImageSpaceModFactory''
namespace f4m_142b68930 {
// Destroys the global ConcreteFormFactory<TESImageSpaceModifier, 93>: clears the factory slot of form type 93 (0x5d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68930 {
public:
    virtual ~FormFactoryBase_142b68930() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESImageSpaceModifier;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68930 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESImageSpaceModifier (form type 93).
extern ConcreteFormFactory<TESImageSpaceModifier, 93> sImageSpaceModFactory_f;

// Destroys the global factory at shutdown.
void destroy_sImageSpaceModFactory()
{
    sImageSpaceModFactory_f.ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68930
