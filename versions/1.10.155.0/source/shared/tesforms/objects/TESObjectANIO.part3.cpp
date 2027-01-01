#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14032d4c0
// TESObjectANIO::TESObjectANIO   tesobjectanio.cpp:29
namespace f4m_14032d4d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x12];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    void* m20; // +0x20
    uint8_t pad28[0x38];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142c7ade8[];
extern unsigned char DAT_142c7b048[];
extern unsigned char DAT_1458d4170[];
void* BGSModelMaterialSwap_ctor(void*);
void* TESForm_ctor(void*);
void* BSFixedString_ctor(void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* TESObjectANIO_ctor(Object* apArg1)
{
    TESForm_ctor(apArg1);
    BGSModelMaterialSwap_ctor(&apArg1->m20);
    apArg1->m0 = DAT_142c7ade8;
    apArg1->m20 = DAT_142c7b048;
    BSFixedString_ctor(&apArg1->m60);
    BSFixedString_ctor(&apArg1->m68);
    apArg1->m1a = 0x56;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&apArg1->m68, DAT_1458d4170);
    return apArg1;
}
}   // namespace f4m_14032d4d0

// @f4 0x14032d560
// TESObjectANIO::~TESObjectANIO   tesobjectanio.cpp:36
namespace f4m_14032d570 {
uint64_t TESForm_ClearData();
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BGSModelMaterialSwap_dtor(uint64_t);
uint64_t TESForm_dtor(uint64_t);

extern unsigned char DAT_142c7ade8[];
extern unsigned char DAT_142c7b048[];

uint64_t TESObjectANIO_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7ade8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c7b048);
    TESForm_ClearData();
    BSFixedString_dtor(arg1 + 0x68);
    BSFixedString_dtor(arg1 + 0x60);
    BGSModelMaterialSwap_dtor(arg1 + 0x20);
    return TESForm_dtor(arg1);
}
}   // namespace f4m_14032d570

// @f4 0x14032d8f0
// TESObjectANIO::InitItemImpl   tesobjectanio.cpp:42
namespace f4m_14032d900 {
// Initializes the animated object's form once: when it is not yet initialized, TESForm_SetInitialized is called with true.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm), members after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    bool IsInitialized() const { return (formFlags & (1u << 3)) != 0; }   // src: CommonLibF4 TESForms.h
    void TESForm_SetInitialized(bool value);

    void* sourceFiles;      // 08 (TESFileContainer)
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
};

// src: RTTI (TESObjectANIO; TESForm first)
class TESObjectANIO : public TESForm
{
public:
    void InitItemImpl();   // src: CommonLibF4 TESForms.h (TESForm slot 16; vtable from the f4decomp symbol map)
};

void TESObjectANIO::InitItemImpl()
{
    if (!IsInitialized())
        TESForm_SetInitialized(true);
}
}   // namespace f4m_14032d900

// @f4 0x14032db70
// TESObjectANIO::`scalar deleting destructor'
namespace f4m_14032db80 {
struct MemoryManager;
struct StringEntry;
struct MaterialSwap;
class TESObjectANIO;

struct ModelComponent
{
    const void* dispatchTable;
    StringEntry* meshPath;
    void* textureData;
    void* modelData;
    void* textureSwaps;
    uint32_t textureSwapCount;
    uint32_t modelFlags;
    MaterialSwap* materialSwap;
    void* modelCache;
};

extern const void* DAT_142c7b048;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void TESForm_ClearData(TESObjectANIO* object);
void BSFixedString_dtor(StringEntry** string);
void BGSModelMaterialSwap_dtor(ModelComponent* model);
void TESForm_dtor(TESObjectANIO* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class TESObjectANIO
{
public:
    virtual ~TESObjectANIO()
    {
        model.dispatchTable = &DAT_142c7b048;
        TESForm_ClearData(this);
        BSFixedString_dtor(&animationName);
        BSFixedString_dtor(&attachmentName);
        BGSModelMaterialSwap_dtor(&model);
        TESForm_dtor(this);
    }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    ModelComponent model;
    StringEntry* attachmentName;
    StringEntry* animationName;
};

TESObjectANIO* TESObjectANIO_scalar_deleting_destructor(TESObjectANIO* object, uint32_t flags)
{
    object->TESObjectANIO::~TESObjectANIO();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032db80

// @f4 0x14032dc60
// TESObjectANIO::GetFormEditorID   tesobjectanio.h:63
namespace f4m_14032dc70 {
extern const char DAT_142c4bb83[]; // the shared empty string ""

// src: modding community (BSFixedString-style string holder)
const char* BSFixedString_QString(void* str);

// src: RTTI
class TESObjectANIO
{
public:
    const char* TESObjectANIO_GetFormEditorID();

    uint8_t unk00[0x60];
    uint8_t animFile[0x10]; // 0x60
};

// Virtual slot 58: the animation file name, or "" when none is set.
const char* TESObjectANIO::TESObjectANIO_GetFormEditorID()
{
    if (BSFixedString_QString(animFile))
    {
        return BSFixedString_QString(animFile);
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_14032dc70

// @f4 0x1429c4e40
// `anonymous namespace'::`dynamic initializer for 'sAnimObjectFactory''   tesobjectanio.cpp:24
namespace f4m_1429c4e50 {
// Static initializer of the TESObjectANIO object factory: constructs it in place (registering it for form type
// 0x56) and registers its exit-time teardown.

class TESObjectANIO;  // src: RTTI
class IFormFactory;

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory* a_factory) throw();

class __declspec(novtable) IFormFactory  // src: RTTI
{
public:
	virtual void* Create();
};

template <class T, int FORM_TYPE>
class __declspec(novtable) ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory() { IFormFactory_RegisterFormFactory((uint8_t)FORM_TYPE, this); }

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	virtual void* Create();
};

extern ConcreteObjectFormFactory<TESObjectANIO, 0x56, 0x1C, 4> sAnimObjectFactory_f;

void destroy_sAnimObjectFactory();
int atexit_f(void (*a_func)());

void init_sAnimObjectFactory()
{
	new (&sAnimObjectFactory_f) ConcreteObjectFormFactory<TESObjectANIO, 0x56, 0x1C, 4>();
	atexit_f(destroy_sAnimObjectFactory);
}
}   // namespace f4m_1429c4e50
