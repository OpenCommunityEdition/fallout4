#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1402f0c10
// BGSMovableStatic::BGSMovableStatic   bgsmovablestatic.cpp:65
namespace f4m_1402f0c20 {
extern uint8_t DAT_142c70f48[];
extern uint8_t DAT_142c71288[];
extern uint8_t DAT_142c712e8[];
extern uint8_t DAT_142c71328[];
extern uint8_t DAT_142c71368[];
extern uint8_t DAT_142c713a8[];
extern uint8_t DAT_142c713f0[];
void TESObjectSTAT_ctor();
void BGSDestructibleObjectForm_ctor(uint64_t);
void BGSKeywordForm_ctor(uint64_t);

uint64_t * BGSMovableStatic_ctor(uint64_t *argument1)

{
  TESObjectSTAT_ctor();
  BGSDestructibleObjectForm_ctor((uint64_t)(argument1 + 0x1d));
  BGSKeywordForm_ctor((uint64_t)(argument1 + 0x1f));
  *argument1 = (uint64_t)DAT_142c70f48;
  argument1[0xd] = (uint64_t)DAT_142c71288;
  argument1[0x15] = (uint64_t)DAT_142c712e8;
  argument1[0x17] = (uint64_t)DAT_142c71328;
  argument1[0x1d] = (uint64_t)DAT_142c71368;
  argument1[0x1f] = (uint64_t)DAT_142c713a8;
  argument1[0x20] = (uint64_t)DAT_142c713f0;
  *(uint8_t *)(argument1 + 0x24) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x26;
  argument1[0x23] = 0;
  return argument1;
}
}   // namespace f4m_1402f0c20

// @f4 0x1402f1150
// BGSMovableStatic::InitItemImpl   bgsmovablestatic.cpp:86
namespace f4m_1402f1160 {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t BGSAudio_GetSoundDescriptor(uint32_t);

void BGSMovableStatic_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x118);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            const uint64_t callResult361 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
            const uint32_t value541 = outputValue1;
            const uint64_t callResult581 = BGSAudio_GetSoundDescriptor(value541);
            *reinterpret_cast<uint64_t*>(arg1 + 0x118) = callResult581;
        }
        TESForm_SetInitialized(arg1, 1);
    }
}
}   // namespace f4m_1402f1160

// @f4 0x1402f11b0
// `anonymous namespace'::GetComponentsBGSMovableStatic   bgsmovablestatic.cpp:46
namespace f4m_1402f11c0 {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSNavmeshableObject
{
public:
    virtual ~BGSNavmeshableObject();
    uint64_t unk08, unk10, unk18;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

// The first part of the class: up to the components this function returns.
class BGSMovableStatic :
    public TESBoundObject,
    public BGSModelMaterialSwap,
    public BGSPropertySheet,
    public BGSForcedLocRefType,
    public BGSNavmeshableObject,
    public BGSDestructibleObjectForm,
    public BGSKeywordForm
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CDOF = 0x464f4443,   // the destruction data
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// The components of a static.
BaseFormComponent* GetComponentsTESObjectSTAT(TESForm* form, unsigned int componentID);

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a movable static, or null.
BaseFormComponent* GetComponentsMSTT(TESForm* form, unsigned int componentID)
{
    BGSMovableStatic* const item = static_cast<BGSMovableStatic*>(form);
    BaseFormComponent* component;
    if (componentID == COMPONENT_ID_CDOF)
        component = static_cast<BGSDestructibleObjectForm*>(item);
    else if (componentID == COMPONENT_ID_CKWD)
        component = static_cast<BGSKeywordForm*>(item);
    else
        component = GetComponentsTESObjectSTAT(form, componentID);
    return component;
}
}   // namespace f4m_1402f11c0

// @f4 0x1429c17e0
// `anonymous namespace'::`dynamic initializer for 'BGSMovableStaticRegister''   bgsmovablestatic.cpp:60
namespace f4m_1429c17f0 {
extern unsigned char DAT_1458e2fb0[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsBGSMovableStatic_f();

void init_BGSMovableStaticRegister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e2fb0, 0x26, GetComponentsBGSMovableStatic_f);
}
}   // namespace f4m_1429c17f0

// @f4 0x1429c1800
// `dynamic initializer for 'ExplodableCar_DO''   bgsmovablestatic.cpp:35
namespace f4m_1429c1810 {
extern unsigned char ExplodableCar_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ExplodableCar_DO();

void init_ExplodableCar_DO()
{
    BGSDefaultObject_ctor(ExplodableCar_DO_f, "ExplodableCar_DO", 4, "Keyword indicating explodable cars.");
    atexit_f(destroy_ExplodableCar_DO);
}
}   // namespace f4m_1429c1810

// @f4 0x1429c1840
// `anonymous namespace'::`dynamic initializer for 'sMovableStaticFactory''   bgsmovablestatic.cpp:39
namespace f4m_1429c1850 {
extern void* sMovableStaticFactory_f;
extern void* DAT_142c714a8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sMovableStaticFactory();
int atexit_f(void (*apFunc)());

void init_sMovableStaticFactory()
{
	IFormFactory_RegisterFormFactory(0x26, &sMovableStaticFactory_f);
	sMovableStaticFactory_f = DAT_142c714a8;
	atexit_f(destroy_sMovableStaticFactory);
}
}   // namespace f4m_1429c1850

// @f4 0x142b62d40
// `dynamic atexit destructor for 'ExplodableCar_DO''
namespace f4m_142b62d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExplodableCar_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ExplodableCar_DO() { BGSDefaultObject_dtor(&ExplodableCar_DO_f); }
}   // namespace f4m_142b62d50
