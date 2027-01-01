#include "f4_common.h"
#include "Setting.h"

// @f4 0x1405a8dd0
// TESIdleForm::InitParents   tesidleform.cpp:384
namespace f4m_1405a8de0 {
class IDLE_ANIM_ROOT;
class NiFormArray;
class TESForm;
class TESIdleForm;
class TESIdleManager;
extern class NiFormArray * TESIdleManager_GetLooseIdleArray(TESIdleManager const *self, class TESForm * apForm);
extern class IDLE_ANIM_ROOT * TESIdleManager_AddIdleAnimRoot(TESIdleManager *self, class TESIdleForm * apForm);
extern void NiFormArray_InsertFormAt(NiFormArray *self, unsigned int aiIndex, class TESForm * apForm);
extern class NiFormArray * TESIdleForm_CreateChildArray(TESIdleForm *self);
extern unsigned int NiFormArray_GetIndexForForm(NiFormArray const *self, class TESForm * apForm);
extern void TESIdleForm_FixNextIdles(TESIdleForm *self, class NiFormArray * apArray);
extern class TESForm * NiFormArray_GetFormAt(NiFormArray const *self, unsigned int aiIndex);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

extern TESIdleManager* DAT_1458d0aa0;
class TESForm {
public:
    char formBase[16];
    unsigned formFlags;
    char formIDAndType[12];
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};
class NiFormArray {
public:
    char arrayStorage[20];
    unsigned size;
};
struct IDLE_DATA {
    unsigned char loopMin, loopMax, flags;
};
class TESIdleForm : public TESForm {
public:
    void* Conditions;
    IDLE_DATA data;
    NiFormArray* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    bool InitParents(bool abForcePrevOnNext);
};

// src: PC_PDB_2019 0x1405a8de0
bool TESIdleForm::InitParents(bool abForcePrevOnNext)
{
    MemoryContextScope context(0x62);
    bool success = true;
    TESIdleForm* parent = pParentIdle;
    TESIdleForm* previous = pPrevIdle;
    if (data.flags & 1) {
        NiFormArray* loose = TESIdleManager_GetLooseIdleArray(DAT_1458d0aa0, this);
        if (!loose) {
            TESIdleManager_AddIdleAnimRoot(DAT_1458d0aa0, this);
            loose = TESIdleManager_GetLooseIdleArray(DAT_1458d0aa0, this);
        }
        if (loose)
            NiFormArray_InsertFormAt(loose, loose->size, this);
        else
            success = false;
        return success;
    }
    unsigned index = 0;
    if (parent) {
        NiFormArray* array = TESIdleForm_CreateChildArray(parent);
        if (array) {
            if (previous) {
                unsigned previousIndex = NiFormArray_GetIndexForForm(array, previous);
                if (previousIndex != unsigned(-1))
                    ++previousIndex;
                index = previousIndex;
            }
            if (index == unsigned(-1) || IsDeleted())
                index = array->size + 1;
            NiFormArray_InsertFormAt(array, index, this);
            TESIdleForm_FixNextIdles(this, array);
            if (abForcePrevOnNext) {
                TESIdleForm* next = static_cast<TESIdleForm*>(NiFormArray_GetFormAt(array, index + 1));
                if (next)
                    next->pPrevIdle = this;
            }
        }
    }
    return true;
}
}   // namespace f4m_1405a8de0

// @f4 0x142b6e380
// `anonymous namespace'::`dynamic atexit destructor for 'sIdleFactory''
namespace f4m_142b6e390 {
// Destroys the global ConcreteFormFactory<TESIdleForm, 81>: clears the factory slot of form type 81 (0x51), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e390 {
public:
    virtual ~FormFactoryBase_142b6e390() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESIdleForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e390 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESIdleForm (form type 81).
extern ConcreteFormFactory<TESIdleForm, 81> sIdleFactory_f;

// Destroys the global factory at shutdown.
void destroy_sIdleFactory()
{
    sIdleFactory_f.ConcreteFormFactory<TESIdleForm, 81>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e390
