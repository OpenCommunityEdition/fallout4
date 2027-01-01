#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1400294b0
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::`scalar deleting destructor'
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace f4m_1400294b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_destructor(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400294b0
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x1400299b0
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1400299b0 {
// Static data object of the package data type check.
extern uint8_t kPackageDataObjectListTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>, virtual slot 2)
struct BGSPackageDataTypeCheck1400299b0 {
    void* BGSPackageDataTypeCheck_GetDefaultTypeName();
};

// Returns the address of the static type data.
void* BGSPackageDataTypeCheck1400299b0::BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace f4m_1400299b0

// @f4 0x1400299f0
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::GetTypeName   ipackagedata.h:143
namespace f4m_1400299f0 {
extern int DAT_1458cd190;
extern unsigned char DAT_1458cd188[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTypeS_2_destroy_str();

void* BGSPackageDataTypeCheck_GetTypeName()
{
    if ((DAT_1458cd190 & 1) == 0)
    {
        DAT_1458cd190 = DAT_1458cd190 | 1;
        BSFixedString_ctor(DAT_1458cd188, "Target");
        atexit_f(QTypeS_2_destroy_str);
    }
    return DAT_1458cd188;
}
}   // namespace f4m_1400299f0

// @f4 0x140029b20
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::QInstanceS   ipackagedata.h:153
namespace f4m_140029b20 {
extern uint32_t DAT_1458cebc8;
extern void* DAT_1458cebc0;
extern void* DAT_142c4b6d8;
extern char QInstanceS_2_destroy_Instance;
void atexit_f(void*);

void** BGSPackageDataTypeCheck_QInstanceS()
{
    if (!(DAT_1458cebc8 & 1)) {
        DAT_1458cebc8 |= 1;
        DAT_1458cebc0 = &DAT_142c4b6d8;
        atexit_f(&QInstanceS_2_destroy_Instance);
    }
    return &DAT_1458cebc0;
}
}   // namespace f4m_140029b20

// @f4 0x140029b90
// BGSPackageDataObjectList::QTypeS   bgspackagedataobjectlist.h:179
namespace f4m_140029b90 {
extern unsigned char kPackageDataObjectListTypeName[];

// Hands out the address of the registry block.
void* BGSPackageDataObjectList_QTypeS()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace f4m_140029b90

// @f4 0x142b52420
// `BGSPackageDataTypeCheck<IAITarget,BGSPackageDataObjectList>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142b52430 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458cebc0;

void QInstanceS_2_destroy_Instance_4()
{
    DAT_1458cebc0 = &DAT_142c49858;
}
}   // namespace f4m_142b52430
