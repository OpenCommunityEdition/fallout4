#include "f4_common.h"
#include "Setting.h"

// @f4 0x1403444c0
// TESObjectMISC::~TESObjectMISC   tesobjectmisc.cpp:64
namespace f4m_1403444d0 {
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class BSFixedStringCS {
  const char *data;

public:
  ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS {};
class TESBoundObject {
  char boundState[0x60];

public:
  virtual ~TESBoundObject();
};
class TESFullName : public BaseFormComponent {
  BGSLocalizedString fullName;
};
class BGSModelMaterialSwap {
  char modelState[0x38];

public:
  virtual ~BGSModelMaterialSwap();
};
class TESTexture {
  BSFixedStringCS textureName;

public:
  virtual ~TESTexture();
};
class TESIcon : public TESTexture {};
class BGSMessageIcon {
  TESIcon icon;

public:
  virtual ~BGSMessageIcon();
};
class TESValueForm {
  unsigned value;

public:
  virtual ~TESValueForm();
};
class BGSDestructibleObjectForm {
  void *destructible;

public:
  virtual ~BGSDestructibleObjectForm();
};
class BGSPickupPutdownSounds;
extern void BGSPickupPutdownSounds_dtor(BGSPickupPutdownSounds *self);
class __declspec(novtable) BGSPickupPutdownSounds {
  void *pickupSound;
  void *putdownSound;

public:
  virtual ~BGSPickupPutdownSounds() { BGSPickupPutdownSounds_dtor(this); }
};
class BGSFeaturedItemMessage : public BaseFormComponent {
  void *message;

public:
  virtual ~BGSFeaturedItemMessage();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
  void *keywords;
  unsigned numKeywords;

public:
  virtual ~BGSKeywordForm();
};
class TESWeightForm {
  float weight;

public:
  virtual ~TESWeightForm();
};
class TESObjectMISC : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESValueForm,
                      public TESWeightForm,
                      public BGSDestructibleObjectForm,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSKeywordForm,
                      public BGSFeaturedItemMessage {
  void *pComponentDataA;
  unsigned char *pDisplayIndexA;

public:
  virtual ~TESObjectMISC();
  virtual void ClearData();
};

// src: PC_PDB_2019 0x1403444d0
TESObjectMISC::~TESObjectMISC() { ClearData(); }
}   // namespace f4m_1403444d0

// @f4 0x142b65570
// `anonymous namespace'::`dynamic atexit destructor for 'sMiscItemFactory''
namespace f4m_142b65580 {
// Destroys the global ConcreteFormFactory<TESObjectMISC, 35>: clears the factory slot of form type 35 (0x23), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b65580 {
public:
    virtual ~FormFactoryBase_142b65580() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectMISC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b65580 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectMISC (form type 35).
extern ConcreteFormFactory<TESObjectMISC, 35> sMiscItemFactory_f;

// Destroys the global factory at shutdown.
void destroy_sMiscItemFactory()
{
    sMiscItemFactory_f.ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
}
}   // namespace f4m_142b65580
