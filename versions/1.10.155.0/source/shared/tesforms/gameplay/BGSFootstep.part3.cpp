#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <new>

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
