#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14031a7a0
// TESGrass::TESGrass   tesgrass.cpp:37
namespace f4m_14031a7b0 {
// addr: 0x14031a7b0
// src: RTTI (TESGrass constructor)

extern void TESBoundObject_ctor(void* object);
extern void TESModel_ctor(void* model);
extern void* DAT_142c77488[];
extern void* DAT_142c77898[];

struct TESGrass_14031a7b0
{
    void* vtableTESBoundObject;         // 00
    uint8_t unk08[0x1a - 0x08];         // 08
    uint8_t formType;                   // 1a
    uint8_t unk1b[0x68 - 0x1b];         // 1b
    void* vtableTESModel;               // 68
    uint8_t unk70[0x98 - 0x70];         // 70
    uint8_t density;                    // 98
    uint8_t minSlopeDegrees;            // 99
    uint8_t maxSlopeDegrees;            // 9a
    uint8_t pad9b;                      // 9b
    uint16_t distanceFromWaterLevel;    // 9c
    uint16_t pad9e;                     // 9e
    uint32_t underwater;                // a0
    float positionRange;                // a4
    float heightRange;                  // a8
    float colorRange;                   // ac
    float wavePeriod;                   // b0
    uint8_t flags;                      // b4
};

TESGrass_14031a7b0* TESGrass_ctor(TESGrass_14031a7b0* self)
{
    TESBoundObject_ctor(self);
    TESModel_ctor(&self->vtableTESModel);
    self->vtableTESBoundObject = DAT_142c77488;
    self->vtableTESModel = DAT_142c77898;
    self->formType = 0x27;
    self->density = 30;
    self->minSlopeDegrees = 0;
    self->maxSlopeDegrees = 90;
    self->distanceFromWaterLevel = 0;
    self->underwater = 0;
    self->positionRange = 32.0f;
    self->heightRange = 0.2f;
    self->colorRange = 0.5f;
    self->wavePeriod = 10.0f;
    self->flags = 0;
    return self;
}
}   // namespace f4m_14031a7b0

// @f4 0x14031a840
// TESGrass::~TESGrass   tesgrass.cpp:46
namespace f4m_14031a850 {
extern "C" void* DAT_142c77488;
extern "C" void* DAT_142c77898;
extern "C" void TESModel_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);

extern "C" void TESGrass_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c77488;
    *reinterpret_cast<void**>(p + 0x68) = &DAT_142c77898;
    TESModel_dtor(p + 0x68);
    TESBoundObject_dtor(p);
}
}   // namespace f4m_14031a850

// @f4 0x14031a880
// TESGrass::SetDensity   tesgrass.cpp:55
namespace f4m_14031a890 {
// Sets the density when it is at most 100; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetDensity (src: CommonLibF4 TESBoundObjects.h, slot 68).
class TESGrass
{
public:
    bool TESGrass_SetDensity(uint8_t density);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::TESGrass_SetDensity(uint8_t density)
{
    if (density <= 100)
    {
        data.density = density;
        return true;
    }
    return false;
}
}   // namespace f4m_14031a890

// @f4 0x14031a8a0
// TESGrass::SetMinSlopeDegrees   tesgrass.cpp:69
namespace f4m_14031a8b0 {
// Sets the minimum slope when it is at most 90 degrees and not above the maximum; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetMinSlopeDegrees (src: CommonLibF4 TESBoundObjects.h, slot 6A).
class TESGrass
{
public:
    bool TESGrass_SetMinSlopeDegrees(uint8_t degrees);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::TESGrass_SetMinSlopeDegrees(uint8_t degrees)
{
    if (degrees > 90 || degrees > data.maxSlopeDegrees)
        return false;
    data.minSlopeDegrees = degrees;
    return true;
}
}   // namespace f4m_14031a8b0

// @f4 0x14031a8c0
// TESGrass::SetMaxSlopeDegrees   tesgrass.cpp:83
namespace f4m_14031a8d0 {
// Sets the maximum slope when it is at most 90 degrees and not below the minimum; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetMaxSlopeDegrees (src: CommonLibF4 TESBoundObjects.h, slot 6C).
class TESGrass
{
public:
    bool TESGrass_SetMaxSlopeDegrees(uint8_t degrees);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::TESGrass_SetMaxSlopeDegrees(uint8_t degrees)
{
    if (degrees > 90 || degrees < data.minSlopeDegrees)
        return false;
    data.maxSlopeDegrees = degrees;
    return true;
}
}   // namespace f4m_14031a8d0

// @f4 0x14031a8e0
// TESGrass::SetPositionRange   tesgrass.cpp:98
namespace f4m_14031a8f0 {
// Sets the grass's position range when it lies in 0..512 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool TESGrass_SetPositionRange(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::TESGrass_SetPositionRange(float range)
{
    if (!(range >= 0.0f) || range > 512.0f)
        return false;
    positionRange = range;
    return true;
}
}   // namespace f4m_14031a8f0

// @f4 0x14031a910
// TESGrass::SetHeightRange   tesgrass.cpp:113
namespace f4m_14031a920 {
// Sets the grass's height range when it lies in 0..1 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool TESGrass_SetHeightRange(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::TESGrass_SetHeightRange(float range)
{
    if (!(range >= 0.0f) || range > 1.0f)
        return false;
    heightRange = range;
    return true;
}
}   // namespace f4m_14031a920

// @f4 0x14031a940
// TESGrass::SetColorRange   tesgrass.cpp:128
namespace f4m_14031a950 {
// Sets the grass's color range when it lies in 0..1 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool TESGrass_SetColorRange(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::TESGrass_SetColorRange(float range)
{
    if (!(range >= 0.0f) || range > 1.0f)
        return false;
    colorRange = range;
    return true;
}
}   // namespace f4m_14031a950

// @f4 0x14031a970
// TESGrass::SetWavePeriod   tesgrass.cpp:143
namespace f4m_14031a980 {
// Sets the wave period when it is positive; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetWavePeriod (src: CommonLibF4 TESBoundObjects.h, slot 7A).
class TESGrass
{
public:
    bool TESGrass_SetWavePeriod(float period);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::TESGrass_SetWavePeriod(float period)
{
    if (period > 0.0f)
    {
        data.wavePeriod = period;
        return true;
    }
    return false;
}
}   // namespace f4m_14031a980

// @f4 0x14031a990
// TESGrass::InitializeData   tesgrass.cpp:156
namespace f4m_14031a9a0 {
// Sets a grass form's data to its defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h.
struct GRASS_DATA
{
    int8_t density;
    int8_t minSlopeDegrees;
    int8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass)
class TESGrass
{
public:
    void TESGrass_InitializeData();

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

void TESGrass::TESGrass_InitializeData()
{
    data.density = 30;
    data.minSlopeDegrees = 0;
    data.distanceFromWaterLevel = 0;
    data.underwater = 0;
    data.flags = 0;
    data.maxSlopeDegrees = 90;
    data.positionRange = 32.0f;
    data.heightRange = 0.2f;
    data.colorRange = 0.5f;
    data.wavePeriod = 10.0f;
}
}   // namespace f4m_14031a9a0

// @f4 0x14031a9f0
// TESGrass::Load   tesgrass.cpp:174
namespace f4m_14031aa00 {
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
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b8];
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

    uint8_t pad08[0x20 - 0x08];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

struct GrassData
{
    uint64_t m_values[4];
};

class TESGrass : public TESBoundObject, public TESModel
{
public:
    bool Load(TESFile* file);

    GrassData m_data;   // 98
};

// src: RTTI (TESGrass vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESGrass::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x27)
        return false;
    memset(&m_data, 0, sizeof(m_data));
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
        case CHUNK_DATA:
            TESForm_LoadData(file, &m_data, sizeof(m_data));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->TESModel_LoadModelChunk(file);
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
}   // namespace f4m_14031aa00

// @f4 0x14031ad30
// ConcreteFormFactory<TESGrass,39>::ConcreteFormFactory<TESGrass,39>   tesform.h:206
namespace f4m_14031ad40 {
class TESForm;
class TESGrass;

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
ConcreteFormFactory<TESGrass, 39>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(39, this);
}
}   // namespace f4m_14031ad40

// @f4 0x14031ada0
// ConcreteFormFactory<TESGrass,39>::~ConcreteFormFactory<TESGrass,39>   tesform.h:207
namespace f4m_14031adb0 {
class TESForm;
class TESGrass;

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
ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(39);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14031adb0

// @f4 0x14031adf8
// ??_ETESGrass@@WGI@EAAPEAXI@Z
namespace f4m_14031ae08 {
struct TESGrassPrimaryBase_14031ae08 {
    virtual ~TESGrassPrimaryBase_14031ae08();
    char pad[0x60];
};

struct TESGrassSecondaryBase_14031ae08 {
    virtual ~TESGrassSecondaryBase_14031ae08();
};

class TESGrass : public TESGrassPrimaryBase_14031ae08, public TESGrassSecondaryBase_14031ae08 {
public:
    // src: RTTI 0x14031ae08
    virtual ~TESGrass();
};


template <class T>
void InstantiateVtable_14031ae08() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14031ae08<TESGrass>();
}   // namespace f4m_14031ae08

// @f4 0x14031ae10
// ConcreteFormFactory<TESGrass,39>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031ae20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESGrass;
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

ConcreteFormFactory<TESGrass, 39>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESGrass, 39>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031ae20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031ae80
// ConcreteObjectFormFactory<TESGrass,39,9,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031ae90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESGrass;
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

ConcreteFormFactory<TESGrass, 39>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESGrass, 39>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031ae90
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031aef0
// TESGrass::`scalar deleting destructor'
namespace f4m_14031af00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESGrass (src: RTTI)
struct TESGrass {
    const void* const* vtable;
    char unknown08[0x60];
    const void* const* vtableTESModel;
};

// src: RTTI vtable ??_7TESGrass@@6B@
extern const void* const DAT_142c77488[];
// src: RTTI vtable ??_7TESGrass@@6BTESModel@@@
extern const void* const DAT_142c77898[];
void TESModel_dtor(void* object);
void TESBoundObject_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESGrass vtable)
TESGrass* TESGrass_ScalarDeletingDestructor(TESGrass* object, uint32_t flags)
{
    object->vtable = DAT_142c77488;
    object->vtableTESModel = DAT_142c77898;
    TESModel_dtor(&object->vtableTESModel);
    TESBoundObject_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14031af00

// @f4 0x14031af70
// ConcreteFormFactory<TESGrass,39>::Create   tesform.h:210
namespace f4m_14031af80 {
class MemoryManager;
class TESGrass;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESGrass* TESGrass_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESGrass, static_cast<ENUM_FORM_ID>(39)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESGrass* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESGrass* ConcreteFormFactory<TESGrass, static_cast<ENUM_FORM_ID>(39)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xb8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESGrass_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14031af80

// @f4 0x14031afc0
// TESGrass::GetColorRange   tesgrass.h:152
namespace f4m_14031afd0 {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float TESGrass_GetColorRange(Obj* self) { return self->m_value; }
}   // namespace f4m_14031afd0

// @f4 0x14031afd0
// TESGrass::GetDensity   tesgrass.h:100
namespace f4m_14031afe0 {
// movzx eax, byte ptr [rcx + 0x98]. // src: reasoned name

unsigned char TESGrass_GetDensity(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x98);
}
}   // namespace f4m_14031afe0

// @f4 0x14031afe0
// TESGrass::GetDistanceFromWaterLevel   tesgrass.h:123
namespace f4m_14031aff0 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt9C(const uint16_t* fields) {
    return fields[78];
}
}   // namespace f4m_14031aff0

// @f4 0x14031aff0
// TESGrass::GetFitToSlope   tesgrass.h:167
namespace f4m_14031b000 {
// Reasoned: bit 2 of the signed flag byte at 0xb4.
struct FUN_14031b000_Object
{
    bool TESGrass_GetFitToSlope() const;

    uint8_t unk000[0xb4];
    char    flags; // 0xb4
};

bool FUN_14031b000_Object::TESGrass_GetFitToSlope() const
{
    return (((uint32_t)flags >> 2) & 1) ? true : false;
}
}   // namespace f4m_14031b000

// @f4 0x14031b000
// ConcreteFormFactory<TESGrass,39>::GetFormID   tesform.h:219
namespace f4m_14031b010 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESGrassFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x27);
}
}   // namespace f4m_14031b010

// @f4 0x14031b010
// ConcreteFormFactory<TESGrass,39>::GetFormName   tesform.h:215
namespace f4m_14031b020 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031b020

// @f4 0x14031b020
// TESGrass::GetHeightRange   tesgrass.h:146
namespace f4m_14031b030 {
struct Obj {
    char m_pad_0x0[0xa8];
    float m_value;
};

float TESGrass_GetHeightRange(Obj* self) { return self->m_value; }
}   // namespace f4m_14031b030

// @f4 0x14031b030
// TESGrass::GetMaxSlope   tesgrass.h:119
namespace f4m_14031b040 {
// The maximum slope in radians.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its GetMaxSlope (src: CommonLibF4 TESBoundObjects.h, slot 6E).
class TESGrass
{
public:
    float TESGrass_GetMaxSlope() const;

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

float TESGrass::TESGrass_GetMaxSlope() const
{
    return static_cast<float>(data.maxSlopeDegrees) * 0.0174532924f;
}
}   // namespace f4m_14031b040

// @f4 0x14031b050
// TESGrass::GetMaxSlopeDegrees   tesgrass.h:110
namespace f4m_14031b060 {
// movzx eax, byte ptr [rcx + 0x9a]. // src: reasoned name

unsigned char TESGrass_GetMaxSlopeDegrees(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x9a);
}
}   // namespace f4m_14031b060

// @f4 0x14031b060
// TESGrass::GetMinSlope   tesgrass.h:115
namespace f4m_14031b070 {
// The minimum slope in radians.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its GetMinSlope (src: CommonLibF4 TESBoundObjects.h, slot 6D).
class TESGrass
{
public:
    float TESGrass_GetMinSlope() const;

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

float TESGrass::TESGrass_GetMinSlope() const
{
    return static_cast<float>(data.minSlopeDegrees) * 0.0174532924f;
}
}   // namespace f4m_14031b070

// @f4 0x14031b080
// TESGrass::GetMinSlopeDegrees   tesgrass.h:105
namespace f4m_14031b090 {
// movzx eax, byte ptr [rcx + 0x99]. // src: reasoned name

unsigned char TESGrass_GetMinSlopeDegrees(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x99);
}
}   // namespace f4m_14031b090

// @f4 0x14031b090
// ConcreteObjectFormFactory<TESGrass,39,9,3>::GetObjectCategory   tesform.h:235
namespace f4m_14031b0a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESGrassFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_14031b0a0

// @f4 0x14031b0a0
// ConcreteObjectFormFactory<TESGrass,39,9,3>::GetObjectName   tesform.h:233
namespace f4m_14031b0b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031b0b0

// @f4 0x14031b0b0
// ConcreteObjectFormFactory<TESGrass,39,9,3>::GetObjectType   tesform.h:234
namespace f4m_14031b0c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESGrassFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x9);
}
}   // namespace f4m_14031b0c0

// @f4 0x14031b0c0
// TESGrass::GetPositionRange   tesgrass.h:140
namespace f4m_14031b0d0 {
struct Obj {
    char m_pad_0x0[0xa4];
    float m_value;
};

float TESGrass_GetPositionRange(Obj* self) { return self->m_value; }
}   // namespace f4m_14031b0d0

// @f4 0x14031b0d0
// TESGrass::GetUnderwaterState   tesgrass.h:131
namespace f4m_14031b0e0 {
struct ObjectWithValueA0 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *unk58;
  void *unk60;
  void *unk68;
  void *unk70;
  void *unk78;
  void *unk80;
  void *unk88;
  void *unk90;
  void *unk98;
  uint32_t valueA0;
};

uint32_t TESGrass_GetUnderwaterState(const ObjectWithValueA0 *object) {
  return object->valueA0;
}
}   // namespace f4m_14031b0e0

// @f4 0x14031b0e0
// TESGrass::GetUniformScaling   tesgrass.h:164
namespace f4m_14031b0f0 {
// Reasoned: bit 1 of the signed flag byte at 0xb4.
struct FUN_14031b0f0_Object
{
    bool TESGrass_GetUniformScaling() const;

    uint8_t unk000[0xb4];
    char    flags; // 0xb4
};

bool FUN_14031b0f0_Object::TESGrass_GetUniformScaling() const
{
    return (((uint32_t)flags >> 1) & 1) ? true : false;
}
}   // namespace f4m_14031b0f0

// @f4 0x14031b0f0
// TESGrass::GetVertexLighting   tesgrass.h:161
namespace f4m_14031b100 {
struct Object_14031b100
{
    bool TESGrass_GetVertexLighting() const;

    uint8_t unk00[0xB4];
    bool flag : 1; // 0xB4, bit 0
};

// Whether flag bit 0 is set.
bool Object_14031b100::TESGrass_GetVertexLighting() const
{
    return flag;
}
}   // namespace f4m_14031b100

// @f4 0x14031b100
// TESGrass::GetWavePeriod   tesgrass.h:158
namespace f4m_14031b110 {
struct Obj {
    char m_pad_0x0[0xb0];
    float m_value;
};

float TESGrass_GetWavePeriod(Obj* self) { return self->m_value; }
}   // namespace f4m_14031b110

// @f4 0x14031b110
// TESGrass::SetDistanceFromWaterLevel   tesgrass.h:127
namespace f4m_14031b120 {
void TESGrass_SetDistanceFromWaterLevel(void* self, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(self) + 0x9c) = value;
}
}   // namespace f4m_14031b120

// @f4 0x14031b120
// TESGrass::SetFitToSlope   tesgrass.h:168
namespace f4m_14031b130 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtB4Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x4;
    } else {
        fields[180] &= ~0x4;
    }
}
}   // namespace f4m_14031b130

// @f4 0x14031b140
// TESGrass::SetUnderwaterState   tesgrass.h:135
namespace f4m_14031b150 {
struct Obj {
    char m_pad[0xa0];
    int m_value;
};

void TESGrass_SetUnderwaterState(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_14031b150

// @f4 0x14031b150
// TESGrass::SetUniformScaling   tesgrass.h:165
namespace f4m_14031b160 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtB4Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x2;
    } else {
        fields[180] &= ~0x2;
    }
}
}   // namespace f4m_14031b160

// @f4 0x14031b170
// TESGrass::SetVertexLighting   tesgrass.h:162
namespace f4m_14031b180 {
void TESGrass_SetVertexLighting(void *object, bool value) {
  uint8_t *flag =
      reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0xb4);
  if (value) {
    *flag |= 1;
  } else {
    *flag &= 0xfe;
  }
}
}   // namespace f4m_14031b180

// @f4 0x1429c3d50
// `dynamic initializer for 'TESGrass::fWaveOffsetRange''   tesgrass.cpp:28
namespace f4m_1429c3d60 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESGrass_fWaveOffsetRange;
void DestroyINISetting_fWaveOffsetRange_Grass();
int atexit_f(void (*apFunc)());

// src: STRING "fWaveOffsetRange:Grass"
void InitINISetting_fWaveOffsetRange_Grass()
{
    INISettingCollection::Register(&TESGrass_fWaveOffsetRange, 1.75f);
    atexit_f(DestroyINISetting_fWaveOffsetRange_Grass);
}
}   // namespace f4m_1429c3d60

// @f4 0x1429c3dc0
// `anonymous namespace'::`dynamic initializer for 'sGrassFactory''   tesgrass.cpp:32
namespace f4m_1429c3dd0 {
extern void* sGrassFactory_f;
extern void* DAT_142c77958[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sGrassFactory();
int atexit_f(void (*apFunc)());

void init_sGrassFactory()
{
	IFormFactory_RegisterFormFactory(0x27, &sGrassFactory_f);
	sGrassFactory_f = DAT_142c77958;
	atexit_f(destroy_sGrassFactory);
}
}   // namespace f4m_1429c3dd0

// @f4 0x142b64060
// `dynamic atexit destructor for 'TESGrass::fWaveOffsetRange''
namespace f4m_142b64070 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWaveOffsetRange:Grass".
extern SettingT<INISettingCollection> TESGrass_fWaveOffsetRange;

// Exit-time destructor of the INI setting "fWaveOffsetRange:Grass".  src: STRING "fWaveOffsetRange:Grass" (the setting's key)
void DestroyINISetting_fWaveOffsetRange_Grass()
{
    TESGrass_fWaveOffsetRange.~SettingT();
}
}   // namespace f4m_142b64070
