#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"
#include <new>
#include "Setting.h"

// @f4 0x14032df10
// TESObjectARMA::~TESObjectARMA   tesobjectarma.cpp:58
namespace f4m_14032df20 {
// The base of every form and form component.  src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
    virtual void Unk01();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

class TESFile;

// src: PC_PDB_2019 TESForm
class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObject
class TESObject : public TESForm {
public:
    virtual ~TESObject();
};

class TESRace;

// src: PC_PDB_2019 TESRaceForm
class TESRaceForm : public BaseFormComponent {
public:
    TESRace* pFormRace;
};

// src: PC_PDB_2019 BGSBipedObjectForm
class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual ~BGSBipedObjectForm();

    uint32_t iBipedObjectSlots;
    uint32_t eArmorType;
};

// src: PC_PDB_2019 OBJ_ARMA
struct OBJ_ARMA {
    uint8_t cMalePriority;
    uint8_t cFemalePriority;
    uint8_t cMaleFaceMorphID;
    uint8_t cFemaleFaceMorphID;
    float fDetectionSoundValue;
    float fWeaponAdjust;
    uint32_t unkC;
};

class BGSMaterialSwap;

// src: PC_PDB_2019 TESModel
class TESModel : public BaseFormComponent {
public:
    const char* cModel;
    void* pTextures;
    void* pMaterials;
    void* pAddons;
    uint8_t cNumTextures;
    uint8_t cNumAddons;
};

// src: PC_PDB_2019 BGSModelMaterialSwap
class BGSModelMaterialSwap : public TESModel {
public:
    virtual ~BGSModelMaterialSwap();

    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

// src: PC_PDB_2019 0x141b10fc0 (BSTArrayBase::~BSTArrayBase)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
// src: PC_PDB_2019 0x141b11250 (BSTArrayHeapAllocator::~BSTArrayHeapAllocator)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 BSTArray<T,BSTArrayHeapAllocator>
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BGSTextureSet;
class BGSListForm;
class BGSFootstepSet;
class BGSArtObject;

// An armor addon: the models a piece of armor shows on each race.  src: PC_PDB_2019 TESObjectARMA
class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    virtual ~TESObjectARMA();

    OBJ_ARMA data;  // +0x40
    BGSModelMaterialSwap bipedModel[2];  // +0x50
    BGSModelMaterialSwap bipedModelFacebones[2];  // +0xd0
    BGSModelMaterialSwap bipedModel1stPerson[2];  // +0x150
    BGSTextureSet* pSkinTexturesA[2];  // +0x1d0
    BGSListForm* pSkinTextureSwapListsA[2];  // +0x1e0
    BSTArray<TESRace*> AdditionalRaces;  // +0x1f0
    BGSFootstepSet* pFootstepSet;  // +0x208
    BGSArtObject* pArtObject;  // +0x210
    void* pScaleModifiers[2];  // +0x218  BSTHashMap<BSFixedString,NiPoint3>* (not touched here)
};

// src: PC_PDB_2019 0x14032df20
TESObjectARMA::~TESObjectARMA()
{
    bipedModel[0].ClearDataComponent();
    bipedModel[1].ClearDataComponent();
    bipedModelFacebones[0].ClearDataComponent();
    bipedModelFacebones[1].ClearDataComponent();
    bipedModel1stPerson[0].ClearDataComponent();
    bipedModel1stPerson[1].ClearDataComponent();
}
}   // namespace f4m_14032df20

// @f4 0x142b64a40
// `anonymous namespace'::`dynamic atexit destructor for 'sArmorAddOnFactory''
namespace f4m_142b64a50 {
// Destroys the global ConcreteFormFactory<TESObjectARMA, 105>: clears the factory slot of form type 105 (0x69), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b64a50 {
public:
    virtual ~FormFactoryBase_142b64a50() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectARMA;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b64a50 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectARMA (form type 105).
extern ConcreteFormFactory<TESObjectARMA, 105> sArmorAddOnFactory_f;

// Destroys the global factory at shutdown.
void destroy_sArmorAddOnFactory()
{
    sArmorAddOnFactory_f.ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
}
}   // namespace f4m_142b64a50
