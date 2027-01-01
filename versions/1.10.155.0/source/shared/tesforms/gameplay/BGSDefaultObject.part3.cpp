#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1402d1f90
// BGSDefaultObject::InitItemImpl   bgsdefaultobject.cpp:117
namespace f4m_1402d1fa0 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    bool IsInitialized() const { return ((flags >> 3) & 1) != 0; }

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint8_t unk18[2];
    uint8_t formType;
    uint8_t unk1b[5];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

class FormReference : public TESForm {
public:
    void BGSDefaultObject_InitItemImpl();

    union {
        TESForm* target;
        uint32_t targetID;
    };
    uint8_t targetType;
};

// Resolves the loaded target ID to a form of the expected type.
void FormReference::BGSDefaultObject_InitItemImpl() {
    if (!target) {
        return;
    }
    if (IsInitialized()) {
        return;
    }
    uint32_t id = targetID;
    if (id) {
        AddCompileIndex(id, GetFile(-1));
        target = TESForm_GetFormByNumericID(id);
        if (!target) {
            target = 0;
            return;
        }
    }
    if (!target || target->formType != targetType) {
        target = 0;
    }
}
}   // namespace f4m_1402d1fa0

// @f4 0x1402d2010
// BGSDefaultObject::ClearDataComponent   bgsdefaultobject.cpp:132
namespace f4m_1402d2020 {
struct Obj {
    char m_pad_0x0[0x20];
    void* m_value;
};

void BGSDefaultObject_ClearDataComponent(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1402d2020

// @f4 0x1402d2200
// `anonymous namespace'::DefaultObjectFormFactory::DefaultObjectFormFactory   bgsdefaultobject.cpp:31
namespace f4m_1402d2210 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c6d038[];

uint64_t DefaultObjectFormFactory_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6d038);
    IFormFactory_RegisterFormFactory(0x6f, arg1);
    return arg1;
}
}   // namespace f4m_1402d2210

// @f4 0x1402d2230
// `anonymous namespace'::DefaultObjectFormFactory::~DefaultObjectFormFactory   bgsdefaultobject.cpp:32
namespace f4m_1402d2240 {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char DAT_142c6d038[];

uint64_t DefaultObjectFormFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6d038);
    IFormFactory_UnregisterFormFactory(0x6f);
    return IFormFactory_dtor(arg1);
}
}   // namespace f4m_1402d2240

// @f4 0x1402d2280
// BGSDefaultObject::`scalar deleting destructor'
namespace f4m_1402d2290 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSDefaultObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSDefaultObject_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSDefaultObject_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402d2290

// @f4 0x1402d22e0
// `anonymous namespace'::DefaultObjectFormFactory::`scalar deleting destructor'
namespace f4m_1402d22f0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c6d038[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI DefaultObjectFormFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteDefaultObjectFormFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c6d038;
    IFormFactory_UnregisterFormFactory(111);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d22f0

// @f4 0x1402d23f0
// `anonymous namespace'::DefaultObjectFormFactory::Create   bgsdefaultobject.cpp:34
namespace f4m_1402d2400 {
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void BGSDefaultObject_ctor(void*, const char*, int, const char*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void DefaultObjectFormFactory_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 56, 0, 0);
    if (result != 0) {
        BGSDefaultObject_ctor(result, DAT_142c4bb83, 0, DAT_142c4bb83);
    }
}
}   // namespace f4m_1402d2400

// @f4 0x1402d2460
// `anonymous namespace'::DefaultObjectFormFactory::GetFormID   bgsdefaultobject.cpp:36
namespace f4m_1402d2470 {
enum class ENUM_FORM_ID : int32_t { kDFOB = 0x6F };
namespace {
class DefaultObjectFormFactory;
}

// src: RTTI and the modding community form factory interface.
ENUM_FORM_ID GetFormID(const DefaultObjectFormFactory*)
{
    return ENUM_FORM_ID::kDFOB;
}
}   // namespace f4m_1402d2470

// @f4 0x1402d2470
// `anonymous namespace'::DefaultObjectFormFactory::GetFormName   bgsdefaultobject.cpp:35
namespace f4m_1402d2480 {
class IFormFactory;

// src: DefaultObjectFormFactory RTTI, IFormFactory slot 2 and the returned literal.
const char* GetDefaultObjectFactoryFormName(const IFormFactory*)
{
    return "DefaultObject";
}
}   // namespace f4m_1402d2480

// @f4 0x1402d2480
// `anonymous namespace'::DefaultObjectFormFactory::GetObjectCategory   bgsdefaultobject.cpp:40
namespace f4m_1402d2490 {
// Returns the constant 4.
int DefaultObjectFormFactory_GetObjectCategory()
{
    return 4;
}
}   // namespace f4m_1402d2490

// @f4 0x1402d2490
// `anonymous namespace'::DefaultObjectFormFactory::GetObjectName   bgsdefaultobject.cpp:38
namespace f4m_1402d24a0 {
class IFormFactory;

// src: DefaultObjectFormFactory RTTI, IFormFactory slot 4 and the returned literal.
const char* GetDefaultObjectFactoryObjectName(const IFormFactory*)
{
    return "DefaultObject";
}
}   // namespace f4m_1402d24a0

// @f4 0x1402d24a0
// `anonymous namespace'::DefaultObjectFormFactory::GetObjectType   bgsdefaultobject.cpp:39
namespace f4m_1402d24b0 {
// Returns the fixed state value 107.
int DefaultObjectFormFactory_GetObjectType()
{
    return 107;
}
}   // namespace f4m_1402d24b0

// @f4 0x1402d2540
// BGSDefaultObject::SetFormEditorID   bgsdefaultobject.h:81
namespace f4m_1402d2550 {
extern "C" void* BSFixedString_ctor(void* string, const char* str);
extern "C" void  BSFixedString_op_assign(void* a, void* b);
extern "C" void  BSFixedString_dtor(void* string);
bool BGSDefaultObject_SetFormEditorID(void* self, const char* str)
{
    uint8_t buffer[8];
    void* temp = BSFixedString_ctor(buffer, str);
    BSFixedString_op_assign((char*)self + 0x30, temp);
    BSFixedString_dtor(buffer);
    return true;
}
}   // namespace f4m_1402d2550

// @f4 0x1429c0c70
// `anonymous namespace'::`dynamic initializer for 'DOFactory''   bgsdefaultobject.cpp:42
namespace f4m_1429c0c80 {
extern unsigned char DAT_1436e0d18[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_DOFactory();

void init_DOFactory()
{
    IFormFactory_RegisterFormFactory(0x6f, DAT_1436e0d18);
    atexit_f(destroy_DOFactory);
}
}   // namespace f4m_1429c0c80

// @f4 0x142b62570
// `anonymous namespace'::`dynamic atexit destructor for 'DOFactory''
namespace f4m_142b62580 {
extern unsigned char DAT_142c6d038[];
extern void* DAT_1436e0d18;
void IFormFactory_dtor(void*);
void IFormFactory_UnregisterFormFactory(unsigned char);

void destroy_DOFactory()
{
    DAT_1436e0d18 = DAT_142c6d038;
    IFormFactory_UnregisterFormFactory(0x6f);
    IFormFactory_dtor(&DAT_1436e0d18);
}
}   // namespace f4m_142b62580
