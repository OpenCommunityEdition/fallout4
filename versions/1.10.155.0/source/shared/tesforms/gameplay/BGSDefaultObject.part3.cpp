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
