#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x14031d970
// ConcreteFormFactory<TESLevItem,56>::Create   tesform.h:210
namespace f4m_14031d980 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class TESBoundObject;
class TESLeveledList;
extern void TESBoundObject_ctor(TESBoundObject*);
extern void TESLeveledList_ctor(TESLeveledList*);
extern void TESForm_InitializeData(TESForm*);

class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class __declspec(novtable) TESBoundObject : public TESForm {
public:
    TESBoundObject() { TESBoundObject_ctor(this); }
    short boundData[2][3];
    __declspec(align(8)) unsigned char objectTemplate[32];
    unsigned char previewTransform[16];
    unsigned char soundTagComponent[8];
};

class __declspec(novtable) TESLeveledList {
public:
    TESLeveledList() { TESLeveledList_ctor(this); }
    virtual bool GetMultCalc();
    void* chanceGlobal;
    void* keywordChances;
    void* leveledLists;
    void* scriptAddedLists;
    signed char scriptListCount, baseListCount, chanceNone, llFlags, maxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
public:
    virtual ~TESLevItem();
    virtual bool GetMultCalc();
    TESLevItem() {
        formType = 56;
        TESForm_InitializeData(this);
    }
};
class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class Form, int ID> class ConcreteFormFactory : public IFormFactory {
public:
    virtual TESForm* Create();
    const char* pName;
};
template<>
// src: PC_PDB_2019 0x14031d980
TESForm* ConcreteFormFactory<TESLevItem, 56>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(TESLevItem), 0, false);
    return new (storage) TESLevItem;
}
}   // namespace f4m_14031d980

// @f4 0x142b64210
// `anonymous namespace'::`dynamic atexit destructor for 'sLeveledItemFactory''
namespace f4m_142b64220 {
// Destroys the global ConcreteFormFactory<TESLevItem, 56>: clears the factory slot of form type 56 (0x38), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b64220 {
public:
    virtual ~FormFactoryBase_142b64220() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESLevItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b64220 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESLevItem (form type 56).
extern ConcreteFormFactory<TESLevItem, 56> sLeveledItemFactory_f;

// Destroys the global factory at shutdown.
void destroy_sLeveledItemFactory()
{
    sLeveledItemFactory_f.ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
}
}   // namespace f4m_142b64220
