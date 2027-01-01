#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfb90
// finishLoadedObjecthkbAttachmentSetup   hkbattachmentsetupreflection.cpp:214
namespace f4m_141ddfba0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e48b20;

void finishLoadedObjecthkbAttachmentSetup_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e48b20;
    }
}
}   // namespace f4m_141ddfba0

// @f4 0x141ddfbb0
// cleanupLoadedObjecthkbAttachmentSetup   hkbattachmentsetupreflection.cpp:220
namespace f4m_141ddfbc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAttachmentSetup_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfbc0

// @f4 0x141ddfbc0
// getVtablehkbAttachmentSetup   hkbattachmentsetupreflection.cpp:224
namespace f4m_141ddfbd0 {
extern unsigned char DAT_142e48b20[];

void* getVtablehkbAttachmentSetup_f()
{
    return DAT_142e48b20;
}
}   // namespace f4m_141ddfbd0

// @f4 0x142af99b0
// `dynamic initializer for 'hkbAttachmentSetupClass''   hkbattachmentsetupreflection.cpp:204
namespace f4m_142af99c0 {
extern unsigned char hkbAttachmentSetup_Default[];
extern unsigned char hkbAttachmentSetupEnums[];
extern unsigned char hkbAttachmentSetupClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbAttachmentSetupClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbAttachmentSetupClass()
{
    hkClass_ctor(hkbAttachmentSetupClass_f, "hkbAttachmentSetup", hkReferencedObjectClass_f, 48, 0, 0, hkbAttachmentSetupEnums, 1, hkbAttachmentSetupClass_Members_f, 8, hkbAttachmentSetup_Default, 0, 0, 2);
}
}   // namespace f4m_142af99c0

// @f4 0x142af9a30
// `dynamic initializer for 'hkbAttachmentSetupClass_Members''   hkbattachmentsetupreflection.cpp:163
namespace f4m_142af9a40 {
extern uint64_t hkbAttachmentSetupAttachmentTypeEnum;
extern uint64_t DAT_143856198;

void init_hkbAttachmentSetupClass_Members()
{
    DAT_143856198 = hkbAttachmentSetupAttachmentTypeEnum;
}
}   // namespace f4m_142af9a40

// @f4 0x142af9a40
// `dynamic initializer for 'hkbAttachmentSetupTypeInfo''   hkbattachmentsetupreflection.cpp:246
namespace f4m_142af9a50 {
extern const char* hkbAttachmentSetupTypeInfo_f;
extern const char* DAT_146565a68;
extern void* DAT_146565a70;
extern void* DAT_146565a78;
extern void* DAT_146565a80;
extern unsigned __int64 DAT_146565a88;
void* getVtablehkbAttachmentSetup_f();
void finishLoadedObjecthkbAttachmentSetup_f(void* apObject);
void cleanupLoadedObjecthkbAttachmentSetup_f(void* apObject);

void init_hkbAttachmentSetupTypeInfo()
{
	void* pType = getVtablehkbAttachmentSetup_f();
	hkbAttachmentSetupTypeInfo_f = "hkbAttachmentSetup";
	DAT_146565a68 = "!hkbAttachmentSetup";
	DAT_146565a70 = finishLoadedObjecthkbAttachmentSetup_f;
	DAT_146565a78 = cleanupLoadedObjecthkbAttachmentSetup_f;
	DAT_146565a80 = pType;
	DAT_146565a88 = 0x30;
}
}   // namespace f4m_142af9a50
