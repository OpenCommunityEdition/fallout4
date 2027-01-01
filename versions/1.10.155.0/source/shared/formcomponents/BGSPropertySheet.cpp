#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140054d30
// BGSPropertySheet::~BGSPropertySheet   bgspropertysheet.cpp:31
namespace f4m_140054d30 {
extern char DAT_142c4bf38;
extern char DAT_142c4c508;
extern void BGSTypedFormValuePair_Clear(void*);

struct S { void* vptr; char pad[8]; };

void BGSPropertySheet_dtor(S* self)
{
    void* v = &DAT_142c4c508;
    self->vptr = v;
    ((void**)((char*)self + 8))[-1] = v;
    BGSTypedFormValuePair_Clear((char*)self + 8);
    self->vptr = &DAT_142c4bf38;
}
}   // namespace f4m_140054d30

// @f4 0x140054d70
// BGSPropertySheet::GetPropertyValue   bgspropertysheet.cpp:39
namespace f4m_140054d70 {
float BGSTypedFormValuePair_GetFormValueFloat(void* p);

float BGSPropertySheet_GetPropertyValue(char* self) {
    void* p = *(void**)(self + 8);
    if (p)
        return BGSTypedFormValuePair_GetFormValueFloat(p);
    return 0.0f;
}
}   // namespace f4m_140054d70

// @f4 0x140054d90
// BGSPropertySheet::SetPropertyValue   bgspropertysheet.cpp:51
namespace f4m_140054d90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSTypedFormValuePair_SetFormValueFloat(void*);

void BGSPropertySheet_SetPropertyValue(Object* apArg1)
{
    BGSTypedFormValuePair_SetFormValueFloat(&apArg1->m8);
}
}   // namespace f4m_140054d90

// @f4 0x140054da0
// BGSPropertySheet::InitializeDataComponent   bgspropertysheet.cpp:57
namespace f4m_140054da0 {
// Does nothing (an empty override or callback).
void BGSPropertySheet_InitializeDataComponent()
{
}
}   // namespace f4m_140054da0

// @f4 0x140054db0
// BGSPropertySheet::ClearDataComponent   bgspropertysheet.cpp:62
namespace f4m_140054db0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSTypedFormValuePair_Clear(void*);

void BGSPropertySheet_ClearDataComponent(Object* apArg1)
{
    BGSTypedFormValuePair_Clear(&apArg1->m8);
}
}   // namespace f4m_140054db0

// @f4 0x140054dc0
// BGSPropertySheet::CopyComponent   bgspropertysheet.cpp:69
namespace f4m_140054dc0 {
struct V { char pad[8]; int (*fn)(void*); };
struct Obj { V* vt; void* f8; };

extern "C" void BGSTypedFormValuePair_Copy(void*, void*);

void BGSPropertySheet_CopyComponent(Obj* a, Obj* b)
{
    if (!b)
        return;
    int x = b->vt->fn(b);
    int y = a->vt->fn(a);
    if (x == y)
        BGSTypedFormValuePair_Copy((char*)a + 8, b->f8);
}
}   // namespace f4m_140054dc0

// @f4 0x140054e20
// BGSPropertySheet::Load   bgspropertysheet.cpp:87
namespace f4m_140054e20 {
struct Arg { char pad[0x2b0]; uint16_t f2b0; };
extern "C" void BGSTypedFormValuePair_Load(void*);
extern "C" void BGSTypedFormValuePair_ChangeIntToFloat(void*);

void BGSPropertySheet_Load(void* self, Arg* arg)
{
    if (!self || !arg)
        return;
    char* p = (char*)self + 8;
    BGSTypedFormValuePair_Load(p);
    if (arg->f2b0 < 0x5e)
        BGSTypedFormValuePair_ChangeIntToFloat(p);
}
}   // namespace f4m_140054e20

// @f4 0x140054e70
// BGSPropertySheet::InitComponent   bgspropertysheet.cpp:101
namespace f4m_140054e70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSTypedFormValuePair_InitItem(void*);

void BGSPropertySheet_InitComponent(Object* apArg1)
{
    BGSTypedFormValuePair_InitItem(&apArg1->m8);
}
}   // namespace f4m_140054e70

// @f4 0x140054e80
// <lambda_87bab08d85328366d75475b6643b7133>::<lambda_87bab08d85328366d75475b6643b7133>   bsqueuedresourcecollection.h:216
namespace f4m_140054e80 {
// A 32-bit value wrapper.
struct Value140054e80 {
    uint32_t value;

    Value140054e80& lambda_87bab08d_ctor(const Value140054e80& other);
};

// Copies the value from another wrapper and returns this one.
Value140054e80& Value140054e80::lambda_87bab08d_ctor(const Value140054e80& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140054e80

// @f4 0x140054e90
// <lambda_87bab08d85328366d75475b6643b7133>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140054e90 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_87bab08d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140054e90

// @f4 0x140054f20
// <lambda_4ec7a831918283edafa9d834adaf4631>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140054f20 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4ec7a831_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140054f20

// @f4 0x140054f40
// <lambda_4ec7a831918283edafa9d834adaf4631>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140054f40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4ec7a831(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140054f40

// @f4 0x140054f70
// BGSPropertySheet::`scalar deleting destructor'
namespace f4m_140054f70 {
class BaseFormComponent { public: virtual void vf(); };
class BGSPropertySheet : public BaseFormComponent { public: virtual void vf2(); };

extern "C" void BGSTypedFormValuePair_Clear(void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

BGSPropertySheet* BGSPropertySheet_scalar_deleting_destructor(BGSPropertySheet* self, uint32_t flags)
{
    self->BGSPropertySheet::BGSPropertySheet();
    BGSTypedFormValuePair_Clear((char*)self + 8);
    self->BaseFormComponent::BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140054f70

// @f4 0x140054fe0
// BGSPropertySheet::CopyComponent   bgspropertysheet.h:51
namespace f4m_140054fe0 {
// Does nothing (an empty override or callback).
void BGSPropertySheet_CopyComponent_2()
{
}
}   // namespace f4m_140054fe0

// @f4 0x140054ff0
// BGSPropertySheet::GetFormComponentType   bgspropertysheet.h:44
namespace f4m_140054ff0 {
class BGSPropertySheet;

unsigned int BGSPropertySheet_GetFormComponentType(const BGSPropertySheet*)
{
    return 0x53525043u;
}
}   // namespace f4m_140054ff0
