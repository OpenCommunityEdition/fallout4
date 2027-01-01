#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x14030c6a0
// TESAmmo::TESAmmo   tesammo.cpp:67
namespace f4m_14030c6b0 {
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class BSFixedStringCS {
  const char *data;

public:
  ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS { public: BGSLocalizedString(); };
extern void BGSLocalizedString_SetString(BGSLocalizedString *self, const char *apData);
class TESBoundObject {
protected:
  char formData[0x12];
  unsigned char cFormType;
  char boundState[0x4d];

public:
  TESBoundObject();
  virtual ~TESBoundObject();
};
class TESFullName : public BaseFormComponent {
  BGSLocalizedString fullName;
};
class BGSModelMaterialSwap {
  char modelState[0x38];

public:
  BGSModelMaterialSwap();
  virtual ~BGSModelMaterialSwap();
};
class TESTexture {
  BSFixedStringCS textureName;

public:
  virtual ~TESTexture();
};
class TESIcon : public TESTexture { public: TESIcon(); };
class BGSMessageIcon {
  TESIcon icon;

public:
  BGSMessageIcon();
  virtual ~BGSMessageIcon();
};
class TESValueForm {
  unsigned value;

public:
  TESValueForm();
  virtual ~TESValueForm();
};
class BGSDestructibleObjectForm {
  void *destructible;

public:
  BGSDestructibleObjectForm();
  virtual ~BGSDestructibleObjectForm();
};
class BGSPickupPutdownSounds {
  void *pickupSound, *putdownSound;
public:
  BGSPickupPutdownSounds();
  virtual ~BGSPickupPutdownSounds();
};
class TESDescription : public BaseFormComponent {
public:
  TESDescription();
  virtual ~TESDescription();
  char descriptionState[0x10];
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
  void *keywords;
  unsigned numKeywords;

public:
  BGSKeywordForm();
  virtual ~BGSKeywordForm();
};
class TESWeightForm {
  float weight;

public:
  TESWeightForm();
  virtual ~TESWeightForm();
};
class TESModel {
  char modelState[40];

public:
  TESModel();
  virtual ~TESModel();
  virtual void InitializeData();
  virtual void ClearData();
};
class TESAmmo : public TESBoundObject,
                public TESFullName,
                public BGSModelMaterialSwap,
                public TESIcon,
                public BGSMessageIcon,
                public TESValueForm,
                public BGSDestructibleObjectForm,
                public BGSPickupPutdownSounds,
                public TESDescription,
                public BGSKeywordForm,
                public TESWeightForm {
  char data[24];
  BGSLocalizedString ShortDesc;
  TESModel ShellCasing;

public:
  TESAmmo();
  virtual ~TESAmmo();
};

// src: PC_PDB_2019 0x14030c6b0
TESAmmo::TESAmmo() {
  cFormType = 44;
  memset(&data, 0, sizeof(data));
  BGSLocalizedString_SetString(&ShortDesc, 0);
  ShellCasing.ClearData();
}
}   // namespace f4m_14030c6b0

// @f4 0x14030e610
// BSTArray<bhkUtilFunctions::SystemIndexData,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14030e620 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class bhkPhysicsSystem;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14030e620Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown14030e620Functor& functor, uint32_t count, uint32_t itemSize);

// A BSScrapArray<unsigned int>.
class Unknown14030e620IndexArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown14030e620IndexArray(uint32_t count)
    {
        BSTArrayBase_ctor(this);
        Unknown14030e620Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
    }
};

// bhkUtilFunctions::SystemIndexData.  src: PC_PDB_2019 bhkUtilFunctions::SystemIndexData
struct Unknown14030e620Data {
    Unknown14030e620Data() : pOldSystem(0), BodyIdxA(32) {}

    bhkPhysicsSystem* pOldSystem;
    Unknown14030e620IndexArray BodyIdxA;
};

// A BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14030e620
class Unknown14030e620Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::ConstructDefaultItems
    // src: PC_PDB_2019 0x14030e620
    void BSTArray_ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
};

// Default-constructs aiCount items from aiStartIndex on.
void Unknown14030e620Array::BSTArray_ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    Unknown14030e620Data* item = static_cast<Unknown14030e620Data*>(pBuffer) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (item) Unknown14030e620Data;
        ++item;
    }
}
}   // namespace f4m_14030e620

// @f4 0x142b63bd0
// `anonymous namespace'::`dynamic atexit destructor for 'sAmmoFactory''
namespace f4m_142b63be0 {
// Destroys the global ConcreteFormFactory<TESAmmo, 44>: clears the factory slot of form type 44 (0x2c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b63be0 {
public:
    virtual ~FormFactoryBase_142b63be0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESAmmo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b63be0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESAmmo (form type 44).
extern ConcreteFormFactory<TESAmmo, 44> sAmmoFactory_f;

// Destroys the global factory at shutdown.
void destroy_sAmmoFactory()
{
    sAmmoFactory_f.ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory();
}
}   // namespace f4m_142b63be0
