#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0b30
// finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo   hkmultiplevertexbufferreflection.cpp:75
namespace f4m_141df0b40 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo_f()
{
}
}   // namespace f4m_141df0b40

// @f4 0x141df0b40
// cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo   hkmultiplevertexbufferreflection.cpp:81
namespace f4m_141df0b50 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo_f(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141df0b50

// @f4 0x141df0bb0
// cleanupLoadedObjecthkMultipleVertexBufferElementInfo   hkmultiplevertexbufferreflection.cpp:127
namespace f4m_141df0bc0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMultipleVertexBufferElementInfo_f()
{
}
}   // namespace f4m_141df0bc0

// @f4 0x141df0bc0
// cleanupLoadedObjecthkMultipleVertexBufferLockedElement   hkmultiplevertexbufferreflection.cpp:178
namespace f4m_141df0bd0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMultipleVertexBufferLockedElement_f()
{
}
}   // namespace f4m_141df0bd0

// @f4 0x141df0bd0
// finishLoadedObjecthkMultipleVertexBuffer   hkmultiplevertexbufferreflection.cpp:235
namespace f4m_141df0be0 {
void hkMultipleVertexBuffer_ctor(void* apThis);

void finishLoadedObjecthkMultipleVertexBuffer_f(void* apThis)
{
	if (apThis)
		hkMultipleVertexBuffer_ctor(apThis);
}
}   // namespace f4m_141df0be0

// @f4 0x141df0bf0
// cleanupLoadedObjecthkMultipleVertexBuffer   hkmultiplevertexbufferreflection.cpp:241
namespace f4m_141df0c00 {
struct Object_141df0c00
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkMultipleVertexBuffer_f();
};

// Calls virtual function 0 with 0.
void Object_141df0c00::cleanupLoadedObjecthkMultipleVertexBuffer_f()
{
    Call(0);
}
}   // namespace f4m_141df0c00

// @f4 0x141df0c00
// getVtablehkMultipleVertexBuffer   hkmultiplevertexbufferreflection.cpp:245
namespace f4m_141df0c10 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x158];
};

void hkMultipleVertexBuffer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkMultipleVertexBuffer_f()
{
    Result result;
    hkMultipleVertexBuffer_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0c10

// @f4 0x142b06480
// `dynamic initializer for 'hkMultipleVertexBufferClass''   hkmultiplevertexbufferreflection.cpp:225
namespace f4m_142b06490 {
extern const char hkMultipleVertexBuffer_Members[];
extern unsigned char hkMeshVertexBufferClass[];
extern unsigned char hkMultipleVertexBufferClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferClass()
{
    hkClass_ctor(hkMultipleVertexBufferClass_f, "hkMultipleVertexBuffer", hkMeshVertexBufferClass, 352, 0, 0, 0, 0, hkMultipleVertexBuffer_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b06490

// @f4 0x142b064f0
// `dynamic initializer for 'hkMultipleVertexBufferElementInfoClass''   hkmultiplevertexbufferreflection.cpp:117
namespace f4m_142b06500 {
extern unsigned char hkMultipleVertexBuffer_ElementInfoClass_Members[];
extern unsigned char hkMultipleVertexBufferElementInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferElementInfoClass()
{
    hkClass_ctor(hkMultipleVertexBufferElementInfoClass_f, "hkMultipleVertexBufferElementInfo", 0, 2, 0, 0, 0, 0, hkMultipleVertexBuffer_ElementInfoClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b06500

// @f4 0x142b06550
// `dynamic initializer for 'hkMultipleVertexBufferLockedElementClass''   hkmultiplevertexbufferreflection.cpp:168
namespace f4m_142b06560 {
extern unsigned char hkMultipleVertexBuffer_LockedElementClass_Members[];
extern unsigned char hkMultipleVertexBufferLockedElementClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferLockedElementClass()
{
    hkClass_ctor(hkMultipleVertexBufferLockedElementClass_f, "hkMultipleVertexBufferLockedElement", 0, 7, 0, 0, 0, 0, hkMultipleVertexBuffer_LockedElementClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b06560

// @f4 0x142b065b0
// `dynamic initializer for 'hkMultipleVertexBufferTypeInfo''   hkmultiplevertexbufferreflection.cpp:267
namespace f4m_142b065c0 {
extern const void* hkMultipleVertexBufferTypeInfo_f;
extern const void* DAT_14656dd58;
extern void (*DAT_14656dd60)();
extern void (*DAT_14656dd68)();
extern void* DAT_14656dd70;
extern unsigned __int64 DAT_14656dd78;
extern char DAT_142e74588[];
extern char DAT_142e745a0[];
void* getVtablehkMultipleVertexBuffer_f();
void finishLoadedObjecthkMultipleVertexBuffer_f();
void cleanupLoadedObjecthkMultipleVertexBuffer_f();

void init_hkMultipleVertexBufferTypeInfo()
{
	void* pResult = getVtablehkMultipleVertexBuffer_f();
	hkMultipleVertexBufferTypeInfo_f = DAT_142e74588;
	DAT_14656dd58 = DAT_142e745a0;
	DAT_14656dd60 = finishLoadedObjecthkMultipleVertexBuffer_f;
	DAT_14656dd68 = cleanupLoadedObjecthkMultipleVertexBuffer_f;
	DAT_14656dd70 = pResult;
	DAT_14656dd78 = 0x160;
}
}   // namespace f4m_142b065c0

// @f4 0x142b06610
// `dynamic initializer for 'hkMultipleVertexBufferVertexBufferInfoClass''   hkmultiplevertexbufferreflection.cpp:65
namespace f4m_142b06620 {
extern unsigned char hkMultipleVertexBuffer_VertexBufferInfoClass_Members[];
extern unsigned char hkMultipleVertexBufferVertexBufferInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferVertexBufferInfoClass()
{
    hkClass_ctor(hkMultipleVertexBufferVertexBufferInfoClass_f, "hkMultipleVertexBufferVertexBufferInfo", 0, 24, 0, 0, 0, 0, hkMultipleVertexBuffer_VertexBufferInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b06620
