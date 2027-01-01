#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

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
