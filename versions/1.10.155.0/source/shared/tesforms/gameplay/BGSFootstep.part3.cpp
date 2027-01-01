#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <new>

// @f4 0x1404a9f70
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1404a9f80 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404a9f80

// @f4 0x1404a9fd0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1404a9fe0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404a9fe0;

class Checker_1404a9fe0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404a9fe0* a_item);  // 20
};

struct Callback_1404a9fe0 {
    bool*              result;   // 00
    Checker_1404a9fe0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1404a9fe0* a_item);
};

uint32_t Callback_1404a9fe0::lambda_8070c6ed_op_call(void* a_key, Item_1404a9fe0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404a9fe0

// @f4 0x1404aa010
// BGSFootstep::BGSFootstep   bgsfootstep.cpp:27
namespace f4m_1404aa020 {
struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20 k20;
	unsigned __int64 u28;
};
void TESForm_ctor(Object* apThis);
extern void* DAT_142c8ee28[];
void BSFixedString_ctor(void* apThis);

Object* BGSFootstep_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142c8ee28;
	BSFixedString_ctor(&apThis->k20);
	apThis->u28 = 0;
	apThis->u1a = 0x72;
	return apThis;
}
}   // namespace f4m_1404aa020

// @f4 0x1404aa050
// BGSFootstep::InitializeData   bgsfootstep.cpp:33
namespace f4m_1404aa060 {
// The BGSFootstep vtable.  src: data in the executable
extern "C" char DAT_142c8ee28[];

// The base-form constructor.  src: traced callee
extern "C" void TESForm_ctor(void* self);

// The base-form destructor.  src: traced callee
extern "C" void TESForm_dtor(void* self);

// The BSFixedString default constructor.  src: traced callee
extern "C" void BSFixedString_ctor(void* str);

// A fixed string (8-byte pointer).  src: reasoned name
struct BSFixedString {
    void* m_pData;
    ~BSFixedString();
};

// Builds and destroys a temporary BGSFootstep.  src: reasoned name
void BGSFootstep_InitializeData()
{
    uint8_t buf[0x30];

    TESForm_ctor(buf);
    *(void**)buf = (void*)DAT_142c8ee28;
    BSFixedString_ctor(buf + 0x20);
    *(uint64_t*)(buf + 0x28) = 0;
    buf[0x1a] = 0x72;

    ((BSFixedString*)(buf + 0x20))->~BSFixedString();
    TESForm_dtor(buf);
}
}   // namespace f4m_1404aa060

// @f4 0x1404aa320
// BGSFootstep::InitItemImpl   bgsfootstep.cpp:87
namespace f4m_1404aa330 {
// Finishes initializing a footstep form the first time: unless form flag bit 3 is already set, turns the form ID
// stored in the impact set slot into the impact data set it names, then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    TESFile* GetFile(int index);                                    // name from the shared symbol map
    static void AddCompileIndex(unsigned int& formID, TESFile* file);   // name from the shared symbol map
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);
    void TESForm_SetInitialized(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

// src: RTTI (BGSImpactDataSet)
class BGSImpactDataSet : public TESForm
{
};

// src: RTTI (BGSFootstep); fields after CommonLibF4 TESForms.h.
class BGSFootstep : public TESForm
{
public:
    void BGSFootstep_InitItemImpl();

    BSFixedString tagString;
    BGSImpactDataSet* impactSet;
};

void BGSFootstep::BGSFootstep_InitItemImpl()
{
    if (!TestFlag(3))
    {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(impactSet));
        if (formID)
        {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            impactSet = dynamic_cast<BGSImpactDataSet*>(TESForm::TESForm_GetFormByNumericID(formID));
        }
        TESForm_SetInitialized(true);
    }
}
}   // namespace f4m_1404aa330

// @f4 0x1404aa560
// BGSFootstep::`scalar deleting destructor'
namespace f4m_1404aa570 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void TESForm_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BGSFootstep_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 0x20);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404aa570

// @f4 0x1404aa5d0
// ConcreteFormFactory<BGSFootstep,114>::Create   tesform.h:210
namespace f4m_1404aa5e0 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142c8ee28[]; // ??_7BGSFootstep@@6B@

class BGSFootstep;
void TESForm_ctor(BGSFootstep* form) throw(); // TESForm constructor

// src: Bethesda's BSFixedString
struct BSFixedString
{
    void BSFixedString_ctor() throw(); // default constructor
    void* data;
};

// src: RTTI
class BGSFootstep
{
public:
    BGSFootstep() throw()
    {
        TESForm_ctor(this);
        vtable = DAT_142c8ee28;
        tag.BSFixedString_ctor();
        impactSet = NULL;
        formType = 0x72;
    }

    void**        vtable;      // 0x00
    uint8_t       unk08[0x12];
    uint8_t       formType;    // 0x1A
    uint8_t       unk1B[5];
    BSFixedString tag;         // 0x20
    void*         impactSet;   // 0x28
};

// The form factory's create function: allocates and constructs a BGSFootstep.
BGSFootstep* ConcreteFormFactory_Create()
{
    void* memory = MemoryManager::GetSingleton().Allocate(sizeof(BGSFootstep), 0, false);
    return new (memory) BGSFootstep();
}
}   // namespace f4m_1404aa5e0

// @f4 0x1404aa6b0
// BGSFootstep::SetTag   bgsfootstep.h:31
namespace f4m_1404aa6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void BSFixedString_op_assign(void*);

void BGSFootstep_SetTag(Object* apArg1)
{
    BSFixedString_op_assign(&apArg1->m20);
}
}   // namespace f4m_1404aa6c0

// @f4 0x1429cfc30
// `anonymous namespace'::`dynamic initializer for 'sFootstepFactory''   bgsfootstep.cpp:21
namespace f4m_1429cfc40 {
extern void* sFootstepFactory_f;
extern void* DAT_142c8f118[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sFootstepFactory();
int atexit_f(void (*apFunc)());

void init_sFootstepFactory()
{
	IFormFactory_RegisterFormFactory(0x72, &sFootstepFactory_f);
	sFootstepFactory_f = DAT_142c8f118;
	atexit_f(destroy_sFootstepFactory);
}
}   // namespace f4m_1429cfc40

// @f4 0x142b6b980
// `anonymous namespace'::`dynamic atexit destructor for 'sFootstepFactory''
namespace f4m_142b6b990 {
// Registers the BGSFootstep form factory and hands the registered factory to
// the form-manager setup routine.  src: RTTI (ConcreteFormFactory<BGSFootstep>
// vtable referenced here) and the callee addresses.

extern void* sFootstepFactory_f;       // global BGSFootstep factory slot
extern char DAT_142c8f0c8[];      // vtable of ConcreteFormFactory<BGSFootstep, 0xHC>

void IFormFactory_UnregisterFormFactory(unsigned char formType);
void IFormFactory_dtor(void* factory);

void destroy_sFootstepFactory()
{
    sFootstepFactory_f = DAT_142c8f0c8;
    IFormFactory_UnregisterFormFactory(0x72);
    IFormFactory_dtor(&sFootstepFactory_f);
}
}   // namespace f4m_142b6b990
