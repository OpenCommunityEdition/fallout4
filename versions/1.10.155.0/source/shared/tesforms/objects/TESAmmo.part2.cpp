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

// @f4 0x14030e030
// ConcreteObjectFormFactory<TESAmmo,44,20,1>::ConcreteObjectFormFactory<TESAmmo,44,20,1>   tesform.h:231
namespace f4m_14030e040 {
// The constructor of ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 44 (0x2c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESAmmo;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14030e040 {
public:
    IFormFactory_14030e040(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14030e040();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14030e040* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14030e040 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14030e040(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14030e040

// @f4 0x14030e200
// ConcreteObjectFormFactory<TESAmmo,44,20,1>::~ConcreteObjectFormFactory<TESAmmo,44,20,1>
namespace f4m_14030e210 {
// The destructor of ConcreteFormFactory<TESAmmo, 44>: clears the factory slot of form type 44 (0x2c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14030e210 {
public:
    virtual ~FormFactoryBase_14030e210() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESAmmo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14030e210 {
public:
    void ConcreteObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESAmmo, 44>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14030e210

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

// @f4 0x1429c3260
// `dynamic initializer for 'iMaxArrowsInQuiver''   tesammo.cpp:46
namespace f4m_1429c3270 {
// src: PC_PDB_2019 0x1429c3270: iMaxArrowsInQuiver. One definition, two functions: its dynamic initializer 0x1429c3270 and its atexit
// destructor 0x142b63ba0.
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);
}   // namespace f4m_1429c3270

// @f4 0x142b63b90
// `dynamic atexit destructor for 'iMaxArrowsInQuiver''
namespace f4m_142b63ba0 {
// src: PC_PDB_2019 0x1429c3270: iMaxArrowsInQuiver. One definition, two functions: its dynamic initializer 0x1429c3270 and its atexit
// destructor 0x142b63ba0.
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);
}   // namespace f4m_142b63ba0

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
