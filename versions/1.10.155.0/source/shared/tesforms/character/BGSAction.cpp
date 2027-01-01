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

// @f4 0x14055ad10
// ConcreteFormFactory<BGSAction,6>::ConcreteFormFactory<BGSAction,6>   tesform.h:206
namespace f4m_14055ad20 {
class TESForm;
class BGSAction;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAction, 6>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(6, this);
}
}   // namespace f4m_14055ad20

// @f4 0x14055ad80
// ConcreteFormFactory<BGSAction,6>::~ConcreteFormFactory<BGSAction,6>   tesform.h:207
namespace f4m_14055ad90 {
class TESForm;
class BGSAction;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAction, 6>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(6);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14055ad90

// @f4 0x14055ae50
// ConcreteObjectFormFactory<BGSAction,6,76,0>::`scalar deleting destructor'
namespace f4m_14055ae60 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSAction (form type 0x6).
struct BGSActionFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb2008; // ConcreteFormFactory<BGSAction, 6> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSActionFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSAction, 6, 76, 0> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSActionFormFactory* ConcreteObjectFormFactory_BGSAction_ScalarDeletingDestructor(BGSActionFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb2008;
    IFormFactory_UnregisterFormFactory(0x6);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14055ae60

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

// @f4 0x14055afb0
// ConcreteFormFactory<BGSAction,6>::GetFormID   tesform.h:219
namespace f4m_14055afc0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSAction;

const ENUM_FORM_ID kAACT = static_cast<ENUM_FORM_ID>(0x06);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSAction, kAACT>*)
{
    return kAACT;
}
}   // namespace f4m_14055afc0

// @f4 0x14055afc0
// ConcreteFormFactory<BGSAction,6>::GetFormName   tesform.h:215
namespace f4m_14055afd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055afd0

// @f4 0x14055afd0
// ConcreteObjectFormFactory<BGSAction,6,76,0>::GetObjectCategory   tesform.h:235
namespace f4m_14055afe0 {
int ConcreteObjectFormFactory_GetObjectCategory(void* self)
{
    return 0;
}
}   // namespace f4m_14055afe0

// @f4 0x14055afe0
// ConcreteObjectFormFactory<BGSAction,6,76,0>::GetObjectName   tesform.h:233
namespace f4m_14055aff0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14055aff0

// @f4 0x14055aff0
// ConcreteObjectFormFactory<BGSAction,6,76,0>::GetObjectType   tesform.h:234
namespace f4m_14055b000 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSAction;

const OBJECT_TYPE kBGSActionObjectType = static_cast<OBJECT_TYPE>(76);
typedef ConcreteObjectFormFactory<
    BGSAction, static_cast<ENUM_FORM_ID>(0x06),
    kBGSActionObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> BGSActionObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSActionObjectFactory*)
{
    return kBGSActionObjectType;
}
}   // namespace f4m_14055b000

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
