#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x14055ac90
// BGSAction::BGSAction   bgsaction.cpp:23
namespace f4m_14055aca0 {
uint64_t BGSKeyword_ctor();
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);

extern unsigned char DAT_142cb1da8[];
extern uint32_t BGSAction_uiActionCount;

uint64_t BGSAction_ctor(uint64_t arg1)
{
    BGSKeyword_ctor();
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 6;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb1da8);
    TESForm_SetInitialized(arg1, 1);
    const uint32_t value5 = BGSAction_uiActionCount;
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value5;
    BGSAction_uiActionCount = (BGSAction_uiActionCount + 1);
    return arg1;
}
}   // namespace f4m_14055aca0

// @f4 0x14055ace0
// BGSAction::~BGSAction   bgsaction.cpp:33
namespace f4m_14055acf0 {
extern void* DAT_142cb1da8[];
void BGSKeyword_ClearData(void* apThis);
void BGSKeyword_dtor(void* apThis);

void BGSAction_dtor(void** apThis)
{
	*apThis = DAT_142cb1da8;
	BGSKeyword_ClearData(apThis);
	BGSKeyword_dtor(apThis);
}
}   // namespace f4m_14055acf0

// @f4 0x14055aec0
// BGSAction::`scalar deleting destructor'
namespace f4m_14055aed0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* DAT_142cb1da8[];
void BGSKeyword_ClearData(Object* apThis);
void BGSKeyword_dtor(Object* apThis);

Object* BGSAction_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142cb1da8;
	BGSKeyword_ClearData(apThis);
	BGSKeyword_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14055aed0

// @f4 0x14055af30
// ConcreteFormFactory<BGSAction,6>::Create   tesform.h:210
namespace f4m_14055af40 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class BGSKeyword;
extern void BGSKeyword_ctor(BGSKeyword*) throw();
extern void TESForm_SetInitialized(TESForm*, bool) throw();
extern unsigned BGSAction_uiActionCount;

class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class __declspec(novtable) BGSKeyword : public TESForm {
    const char* formEditorID;
public:
    BGSKeyword() { BGSKeyword_ctor(this); }
};

class BGSAction : public BGSKeyword {
    unsigned index;
public:
    BGSAction() {
        formType = 6;
        TESForm_SetInitialized(this, true);
        index = BGSAction_uiActionCount++;
    }
    virtual ~BGSAction();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x14055af40
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSAction, 6>::Create();
}   // namespace f4m_14055af40

// @f4 0x1429d2a60
// `anonymous namespace'::`dynamic initializer for 'sActorActionFactory''   bgsaction.cpp:15
namespace f4m_1429d2a70 {
extern void* sActorActionFactory_f;
extern void* DAT_142cb2058[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sActorActionFactory();
int atexit_f(void (*apFunc)());

void init_sActorActionFactory()
{
	IFormFactory_RegisterFormFactory(6, &sActorActionFactory_f);
	sActorActionFactory_f = DAT_142cb2058;
	atexit_f(destroy_sActorActionFactory);
}
}   // namespace f4m_1429d2a70
