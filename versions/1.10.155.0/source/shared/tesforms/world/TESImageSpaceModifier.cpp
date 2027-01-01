#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x14039a030
// TESImageSpaceModifier::ClearCachedModifiers   tesimagespacemodifier.cpp:231
namespace f4m_14039a040 {
extern "C" {
extern void* TESImageSpaceModifier_pGetHit;
extern void* TESImageSpaceModifier_pConcussion;
extern void* TESImageSpaceModifier_pExplosionInFace;
extern void* ImageSpaceManager_pInstance;
extern unsigned char ImageSpaceManager_kInitBaseData;

void ImageSpaceManager_SetOverrideBaseData(void* owner, void* value);
void ImageSpaceManager_SetBaseData(void* owner, void* value);

void TESImageSpaceModifier_ClearCachedModifiers()
{
    TESImageSpaceModifier_pGetHit = nullptr;
    TESImageSpaceModifier_pConcussion = nullptr;
    TESImageSpaceModifier_pExplosionInFace = nullptr;
    ImageSpaceManager_SetOverrideBaseData(ImageSpaceManager_pInstance, nullptr);
    ImageSpaceManager_SetBaseData(ImageSpaceManager_pInstance, &ImageSpaceManager_kInitBaseData);
}
}
}   // namespace f4m_14039a040

// @f4 0x14039a200
// TESImageSpaceModifier::~TESImageSpaceModifier   tesimagespacemodifier.cpp:130
namespace f4m_14039a210 {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;

  unsigned DecRefCount() {
    unsigned count = static_cast<unsigned>(_InterlockedDecrement(&refCount));
    if (count == 0)
      DeleteThis();
    return count;
  }
};
struct NiInterpolator : NiRefObject {};
struct NiFloatInterpolator : NiInterpolator {};
struct NiColorInterpolator : NiInterpolator {};

template <class T> struct InterpolatorRef {
  T *object;
  void release() {
    if (object)
      object->DecRefCount();
  }
};
struct TESImageSpaceModifier;
extern void TESForm_dtor(TESImageSpaceModifier *);

struct FormHeader {
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESImageSpaceModifier {
  virtual ~TESImageSpaceModifier();
  virtual unsigned GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void CopyComponent(void *, void *);
  virtual void CopyComponent(void *);
  virtual void InitializeData();
  virtual void ClearData();
  FormHeader form;
  struct ModifierData {
    bool animatable;
    float duration;
    unsigned keySize[21][2];
    unsigned tintColorKeySize;
    unsigned blurKeySize;
    unsigned doubleKeySize;
    unsigned radialBlurStrengthKeySize;
    unsigned radialBlurRampupKeySize;
    unsigned radialBlurStartKeySize;
    bool useTargetForRadialBlur;
    float radialBlurCenter[2];
    unsigned depthOfFieldStrengthKeySize;
    unsigned depthOfFieldDistanceKeySize;
    unsigned depthOfFieldRangeKeySize;
    bool useTargetForDepthOfField;
    signed char depthOfFieldMode;
    unsigned radialBlurRampDownKeySize;
    unsigned radialBlurDownStartKeySize;
    unsigned fadeColorKeySize;
    unsigned motionBlurStrengthKeySize;
    unsigned depthOfFieldVignetteRadiusKeySize;
    unsigned depthOfFieldVignetteStrengthKeySize;
  } data;
  InterpolatorRef<NiFloatInterpolator> interpolator[42];
  InterpolatorRef<NiFloatInterpolator> blurInterpolator;
  InterpolatorRef<NiFloatInterpolator> doubleInterpolator;
  InterpolatorRef<NiColorInterpolator> tintColorInterpolator;
  InterpolatorRef<NiColorInterpolator> fadeColorInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurRampupInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurStartInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurRampDownInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurDownStartInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldDistanceInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldRangeInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteRadiusInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> motionBlurStrengthInterpolator;
  void *animationData;
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *state);
  void MemoryManager_Deallocate(void *memory, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
static inline void freeMemory(void *memory) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  DAT_1438cc980.MemoryManager_Deallocate(memory, false);
}

extern void TESImageSpaceModifier_ClearData(TESImageSpaceModifier *);

// src: RTTI and the form's deleting destructor
TESImageSpaceModifier::~TESImageSpaceModifier() {
  TESImageSpaceModifier_ClearData(this);
  if (animationData) {
    freeMemory(animationData);
    animationData = 0;
  }
  motionBlurStrengthInterpolator.release();
  depthOfFieldVignetteStrengthInterpolator.release();
  depthOfFieldVignetteRadiusInterpolator.release();
  depthOfFieldRangeInterpolator.release();
  depthOfFieldDistanceInterpolator.release();
  depthOfFieldStrengthInterpolator.release();
  radialBlurDownStartInterpolator.release();
  radialBlurRampDownInterpolator.release();
  radialBlurStartInterpolator.release();
  radialBlurRampupInterpolator.release();
  radialBlurStrengthInterpolator.release();
  fadeColorInterpolator.release();
  tintColorInterpolator.release();
  doubleInterpolator.release();
  blurInterpolator.release();
  InterpolatorRef<NiFloatInterpolator> *end = interpolator + 42;
  for (int i = 41; i >= 0; --i)
    (--end)->release();
  TESForm_dtor(this);
}
}   // namespace f4m_14039a210

// @f4 0x14039abb0
// TESImageSpaceModifier::IsExpired   tesimagespacemodifier.cpp:508
namespace f4m_14039abc0 {
// Reasoned: whether the limit (0x24) is active (0x20) and the value exceeds it.
struct FUN_14039abc0_Limit
{
    bool TESImageSpaceModifier_IsExpired(float value) const;

    uint8_t unk00[0x20];
    bool    active; // 0x20
    uint8_t unk21[3];
    float   limit;  // 0x24
};

bool FUN_14039abc0_Limit::TESImageSpaceModifier_IsExpired(float value) const
{
    return active ? value > limit : false;
}
}   // namespace f4m_14039abc0

// @f4 0x14039b230
// TESImageSpaceModifier::InitializeData   tesimagespacemodifier.cpp:168
namespace f4m_14039b240 {
struct Float2_14039b240
{
    float x;
    float y;
};

struct Self_14039b240
{
    uint8_t pad00[0x20];
    uint8_t b20;
    uint8_t pad21[3];
    float f24;
    uint8_t pad28[0xc0];
    uint8_t bE8;
    uint8_t padE9[3];
    Float2_14039b240 pair;
    uint8_t padF4[0xc];
    uint8_t b100;
    uint8_t b101;
    uint16_t pad102;
};

// addr: 0x14039b240
// src: reasoned; clears the state block and writes the default fields.
void TESImageSpaceModifier_InitializeData(Self_14039b240* self)
{
    memset(&self->b20, 0, 0xfc);
    Float2_14039b240 half;
    half.x = 0.5f;
    half.y = 0.5f;
    self->b20 = 0;
    self->f24 = 1.0f;
    self->bE8 = 0;
    self->b100 = 0;
    self->b101 = 0;
    self->pair = half;
}
}   // namespace f4m_14039b240

// @f4 0x14039b2a0
// TESImageSpaceModifier::ClearData   tesimagespacemodifier.cpp:193
namespace f4m_14039b2b0 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    unsigned DecRefCount() {
        unsigned count = static_cast<unsigned>(_InterlockedDecrement(&refCount));
        if (count == 0) DeleteThis();
        return count;
    }
};
struct NiInterpolator : NiRefObject {};
struct NiFloatInterpolator : NiInterpolator {};
struct NiColorInterpolator : NiInterpolator {};

template<class T> struct InterpolatorRef {
    T* object;
    void reset() {
        T* old = object;
        if (old) {
            object = 0;
            old->DecRefCount();
        }
    }
};
struct ImageModifierFormBase {
    virtual ~ImageModifierFormBase();
    virtual unsigned GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(void*, void*);
    virtual void CopyComponent(void*);
    virtual void InitializeData();
    virtual void ClearData();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct TESImageSpaceModifier : ImageModifierFormBase {
    struct ModifierData {
        bool          animatable;
        float         duration;
        unsigned keySize[21][2];
        unsigned tintColorKeySize;
        unsigned blurKeySize;
        unsigned doubleKeySize;
        unsigned radialBlurStrengthKeySize;
        unsigned radialBlurRampupKeySize;
        unsigned radialBlurStartKeySize;
        bool          useTargetForRadialBlur;
        float         radialBlurCenter[2];
        unsigned depthOfFieldStrengthKeySize;
        unsigned depthOfFieldDistanceKeySize;
        unsigned depthOfFieldRangeKeySize;
        bool          useTargetForDepthOfField;
        signed char   depthOfFieldMode;
        unsigned radialBlurRampDownKeySize;
        unsigned radialBlurDownStartKeySize;
        unsigned fadeColorKeySize;
        unsigned motionBlurStrengthKeySize;
        unsigned depthOfFieldVignetteRadiusKeySize;
        unsigned depthOfFieldVignetteStrengthKeySize;
    } data;
    InterpolatorRef<NiFloatInterpolator> interpolator[21][2];
    InterpolatorRef<NiFloatInterpolator> blurInterpolator;
    InterpolatorRef<NiFloatInterpolator> doubleInterpolator;
    InterpolatorRef<NiColorInterpolator> tintColorInterpolator;
    InterpolatorRef<NiColorInterpolator> fadeColorInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurRampupInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurStartInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurRampDownInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurDownStartInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldDistanceInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldRangeInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteRadiusInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> motionBlurStrengthInterpolator;
    virtual void ClearData();
};
extern void TESForm_ClearData(ImageModifierFormBase*);

// src: RTTI TESImageSpaceModifier and TESForm virtual slot 8
void TESImageSpaceModifier::ClearData() {
    for (unsigned i = 0; i < 21; ++i) {
        for (unsigned j = 0; j < 2; ++j) interpolator[i][j].reset();
    }
    tintColorInterpolator.reset();
    fadeColorInterpolator.reset();
    blurInterpolator.reset();
    doubleInterpolator.reset();
    radialBlurStrengthInterpolator.reset();
    radialBlurRampupInterpolator.reset();
    radialBlurStartInterpolator.reset();
    radialBlurRampDownInterpolator.reset();
    radialBlurDownStartInterpolator.reset();
    depthOfFieldStrengthInterpolator.reset();
    depthOfFieldDistanceInterpolator.reset();
    depthOfFieldRangeInterpolator.reset();
    depthOfFieldVignetteRadiusInterpolator.reset();
    depthOfFieldVignetteStrengthInterpolator.reset();
    motionBlurStrengthInterpolator.reset();
    TESForm_ClearData(this);
}
}   // namespace f4m_14039b2b0

// @f4 0x14039b500
// TESImageSpaceModifier::SetupDefaultInterpolators   tesimagespacemodifier.cpp:137
namespace f4m_14039b510 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct ObjectSlots
{
    void* vtable;
    void* owner;
    void* parent;
    void* context;
    void* allocator;
    void* slots[21];
    void* firstObject;
    void* lastObject;
    void* currentObject;
    void* source;
    uint32_t state;
    Vector3 origin;
    uint32_t flags;
    uint32_t count;
    void* activeObject;
    Vector3 direction;
};

void TESImageSpaceModifier_SetupDefaultInterpolators(ObjectSlots* object)
{
    for (size_t index = 0; index < sizeof(object->slots) / sizeof(object->slots[0]); ++index)
    {
        object->slots[index] = 0;
    }
    object->firstObject = 0;
    object->activeObject = 0;
    object->lastObject = 0;
    object->currentObject = 0;
    object->count = 0;
    object->origin.x = 0.0f;
    object->origin.y = 0.0f;
    object->origin.z = 0.0f;
    object->direction.y = 0.0f;
    object->direction.z = 0.0f;
    object->direction.x = 0.0f;
}
}   // namespace f4m_14039b510

// @f4 0x14039b5a0
// TESImageSpaceModifier::MakeDefaultGetHit   tesimagespacemodifier.cpp:762
namespace f4m_14039b5b0 {
// src: reasoned — invokes the virtual initialization hook and marks the object
// ready.
void InitializeAndMarkObjectReady(void *object) {
  typedef void (*Initialize)(void *);
  Initialize *methods = *static_cast<Initialize **>(object);
  methods[7](object);
  *(static_cast<uint8_t *>(object) + 0x20) = 1;
}
}   // namespace f4m_14039b5b0

// @f4 0x14039b5c0
// TESImageSpaceModifier::GetConcussion   tesimagespacemodifier.cpp:62
namespace f4m_14039b5d0 {
extern bool TESImageSpaceModifier_bAllowGetHit;
extern void* TESImageSpaceModifier_pConcussion;
extern void* DAT_1459d6738;

void* TESImageSpaceModifier_GetConcussion()
{
    if (TESImageSpaceModifier_bAllowGetHit)
    {
        void* value = TESImageSpaceModifier_pConcussion;
        if (value == 0)
        {
            value = DAT_1459d6738;
            TESImageSpaceModifier_pConcussion = value;
        }
        return value;
    }

    TESImageSpaceModifier_pConcussion = 0;
    return 0;
}
}   // namespace f4m_14039b5d0

// @f4 0x14039b600
// TESImageSpaceModifier::GetPowerArmorHudRain   tesimagespacemodifier.cpp:83
namespace f4m_14039b610 {
extern "C" {
    extern void* TESImageSpaceModifier_pPowerArmorHudRain;
    extern void* DAT_1459d6770;
}

void TESImageSpaceModifier_GetPowerArmorHudRain()
{
    void* result = TESImageSpaceModifier_pPowerArmorHudRain;

    if (result == nullptr)
    {
        result = DAT_1459d6770;
    }

    TESImageSpaceModifier_pPowerArmorHudRain = result;
}
}   // namespace f4m_14039b610

// @f4 0x14039b620
// TESImageSpaceModifier::GetDialogueIMod   tesimagespacemodifier.cpp:768
namespace f4m_14039b630 {
uint64_t BSTSingletonImplicit_QInstance();
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern uint8_t DAT_1436e95f8;
extern uint64_t TESImageSpaceModifier_pDialogueIMod;
extern unsigned char DAT_1436cfb18[];
extern unsigned char DAT_1436cb140[];

uint64_t TESImageSpaceModifier_GetDialogueIMod()
{
    const uint8_t value1 = DAT_1436e95f8;
    const uint64_t value2 = TESImageSpaceModifier_pDialogueIMod;
    if (value1 == 0) {
        return value2;
    }
    if (value2 != 0) {
        return value2;
    }
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xb48);
    const uint64_t callResult2 = RTDynamicCast(value4, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfb18), 0);
    TESImageSpaceModifier_pDialogueIMod = callResult2;
    return callResult2;
}
}   // namespace f4m_14039b630

// @f4 0x14039b680
// TESImageSpaceModifier::GetInspectIMod   tesimagespacemodifier.cpp:790
namespace f4m_14039b690 {
extern "C" void* InterfaceStrings_QPowerArmorModMenu(void* self);
extern "C" bool op_equals(void* self, void* arg);
extern "C" void* DAT_1459d67a8;
extern "C" void* DAT_1459d6ad8;

extern "C" void* TESImageSpaceModifier_GetInspectIMod(void* self)
{
    void* r = InterfaceStrings_QPowerArmorModMenu(self);
    bool b = op_equals(self, r);
    void* result = DAT_1459d67a8;
    if (b) {
        result = DAT_1459d6ad8;
    }
    return result;
}
}   // namespace f4m_14039b690

// @f4 0x14039bb30
// ConcreteFormFactory<TESImageSpaceModifier,93>::ConcreteFormFactory<TESImageSpaceModifier,93>   tesform.h:206
namespace f4m_14039bb40 {
class TESForm;
class TESImageSpaceModifier;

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
ConcreteFormFactory<TESImageSpaceModifier, 93>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(93, this);
}
}   // namespace f4m_14039bb40

// @f4 0x14039bbe0
// NiColorData::NiColorData   nicolordata.inl:17
namespace f4m_14039bbf0 {
struct Base_FUN_141b94ee0
{
    virtual void slot0();
    virtual void slot1();
    long referenceCount;
    Base_FUN_141b94ee0() throw();
};
struct NiColorData : Base_FUN_141b94ee0
{
    unsigned int count;
    void* keys;
    int type;
    unsigned char typeByte;
    NiColorData() throw();
};
// src: RTTI vtable.
NiColorData::NiColorData() throw()
{
    count = 0;
    keys = 0;
    type = 0;
    typeByte = 0;
}
}   // namespace f4m_14039bbf0

// @f4 0x14039bc30
// NiFloatData::NiFloatData   nifloatdata.inl:17
namespace f4m_14039bc40 {
extern void* DAT_142c85658[];
struct BaseData {
 void* vtable; long references;
 void NiObject_ctor();
};
struct Data : BaseData {
 int count; void* keys; int type; unsigned char typeByte;
 Data* NiFloatData_ctor();
};
// Initializes the base and clears the key-data fields.
Data* Data::NiFloatData_ctor() {
 NiObject_ctor(); vtable=DAT_142c85658;
 count=0; keys=0; type=0; typeByte=0; return this;
}
}   // namespace f4m_14039bc40

// @f4 0x14039bca0
// ConcreteFormFactory<TESImageSpaceModifier,93>::~ConcreteFormFactory<TESImageSpaceModifier,93>   tesform.h:207
namespace f4m_14039bcb0 {
class TESForm;
class TESImageSpaceModifier;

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
ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(93);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14039bcb0

// @f4 0x14039bd90
// NiPointer<NiColorInterpolator>::operator=   nismartpointer.h:155
namespace f4m_14039bda0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14039bda0

// @f4 0x14039bdd0
// NiPointer<NiFloatInterpolator>::operator=   nismartpointer.h:155
namespace f4m_14039bde0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14039bde0

// @f4 0x14039be40
// NiPointer<NiColorInterpolator>::operator NiColorInterpolator *   nismartpointer.h:125
namespace f4m_14039be50 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be50 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_convert(Owner_14039be50* p) { return p->value; }
}   // namespace f4m_14039be50

// @f4 0x14039be50
// NiPointer<NiFloatInterpolator>::operator NiFloatInterpolator *   nismartpointer.h:125
namespace f4m_14039be60 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be60 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_convert_2(Owner_14039be60* p) { return p->value; }
}   // namespace f4m_14039be60

// @f4 0x14039be60
// NiPointer<NiColorInterpolator>::operator->   nismartpointer.h:137
namespace f4m_14039be70 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be70 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_arrow(Owner_14039be70* p) { return p->value; }
}   // namespace f4m_14039be70

// @f4 0x14039be70
// NiPointer<NiFloatInterpolator>::operator->   nismartpointer.h:137
namespace f4m_14039be80 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be80 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_arrow_2(Owner_14039be80* p) { return p->value; }
}   // namespace f4m_14039be80

// @f4 0x14039be80
// NiLinColorKey::`vector deleting destructor'
namespace f4m_14039be90 {
struct MemoryManager;
struct Element;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, 0);
}

void* NiLinColorKey_vector_deleting_destructor(Element* object, uint8_t deleteFlags)
{
    if (deleteFlags & 2)
    {
        uint32_t* arrayHeader = reinterpret_cast<uint32_t*>(object) - 1;
        if (deleteFlags & 1)
        {
            ReleaseAllocation(arrayHeader);
        }
        return arrayHeader;
    }
    if (deleteFlags & 1)
    {
        ReleaseAllocation(object);
    }
    return object;
}
}   // namespace f4m_14039be90

// @f4 0x14039bf10
// NiLinFloatKey::`vector deleting destructor'
namespace f4m_14039bf20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiLinFloatKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14039bf20

// @f4 0x14039bfa0
// ConcreteFormFactory<TESImageSpaceModifier,93>::`scalar deleting destructor'
namespace f4m_14039bfb0 {
struct MemoryManager;
struct ImageSpaceModifierFactory
{
    const void* vtable;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142c85b78[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ImageSpaceModifierFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ImageSpaceModifierFactory* ConcreteFormFactory_scalar_deleting_destructor(ImageSpaceModifierFactory* factory, uint32_t flags)
{
    const uint8_t imageSpaceModifierType = 0x5d;
    factory->vtable = DAT_142c85b78;
    IFormFactory_UnregisterFormFactory(imageSpaceModifierType);
    IFormFactory_dtor(factory);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14039bfb0

// @f4 0x14039c010
// ConcreteObjectFormFactory<TESImageSpaceModifier,93,60,6>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14039c020 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESImageSpaceModifier;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESImageSpaceModifier, 93>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESImageSpaceModifier, 93>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14039c020
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14039c080
// NiColorData::`scalar deleting destructor'
namespace f4m_14039c090 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NiColorData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiColorData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NiColorData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14039c090

// @f4 0x14039c0e0
// NiFloatData::`scalar deleting destructor'
namespace f4m_14039c0f0 {
struct NiFloatData;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiFloatData_dtor(NiFloatData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeFloatDataMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

NiFloatData* NiFloatData_scalar_deleting_destructor(NiFloatData* data, uint32_t deleteFlags)
{
    NiFloatData_dtor(data);
    if (deleteFlags & 1)
        FreeFloatDataMemory(data);

    return data;
}
}   // namespace f4m_14039c0f0

// @f4 0x14039c140
// TESImageSpaceModifier::`scalar deleting destructor'
namespace f4m_14039c150 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESImageSpaceModifier_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESImageSpaceModifier_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESImageSpaceModifier_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14039c150

// @f4 0x14039c1c0
// ConcreteFormFactory<TESImageSpaceModifier,93>::Create   tesform.h:210
namespace f4m_14039c1d0 {
class MemoryManager;
class TESImageSpaceModifier;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESImageSpaceModifier* TESImageSpaceModifier_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESImageSpaceModifier, static_cast<ENUM_FORM_ID>(93)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESImageSpaceModifier* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESImageSpaceModifier* ConcreteFormFactory<TESImageSpaceModifier, static_cast<ENUM_FORM_ID>(93)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x2f8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESImageSpaceModifier_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14039c1d0

// @f4 0x14039c220
// TESImageSpaceModifier::GetFormEditorID   tesimagespacemodifier.h:355
namespace f4m_14039c230 {
extern "C" {
    extern uint64_t DAT_142c4bb83;
}

struct TargetStruct {
    uint8_t unk00[0x2e8];
    uint64_t unk2e8;
};

uint64_t TESImageSpaceModifier_GetFormEditorID(TargetStruct* self) {
    uint64_t rdx = self->unk2e8;
    uint64_t rax = (uint64_t)&DAT_142c4bb83;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}
}   // namespace f4m_14039c230

// @f4 0x14039c240
// ConcreteFormFactory<TESImageSpaceModifier,93>::GetFormID   tesform.h:219
namespace f4m_14039c250 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESImageSpaceModifierFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5d);
}
}   // namespace f4m_14039c250

// @f4 0x14039c250
// ConcreteFormFactory<TESImageSpaceModifier,93>::GetFormName   tesform.h:215
namespace f4m_14039c260 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14039c260

// @f4 0x14039c260
// ConcreteObjectFormFactory<TESImageSpaceModifier,93,60,6>::GetObjectCategory   tesform.h:235
namespace f4m_14039c270 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESImageSpaceModifierFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_14039c270

// @f4 0x14039c270
// ConcreteObjectFormFactory<TESImageSpaceModifier,93,60,6>::GetObjectName   tesform.h:233
namespace f4m_14039c280 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14039c280

// @f4 0x14039c280
// ConcreteObjectFormFactory<TESImageSpaceModifier,93,60,6>::GetObjectType   tesform.h:234
namespace f4m_14039c290 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESImageSpaceModifierFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3c);
}
}   // namespace f4m_14039c290

// @f4 0x14039c290
// NiColorData::GetRTTI   nicolordata.h:32
namespace f4m_14039c2a0 {
struct NiRTTI;
extern const NiRTTI NiColorData_ms_RTTI;

class NiColorData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorData::GetRTTI() const
{
    return &NiColorData_ms_RTTI;
}
}   // namespace f4m_14039c2a0

// @f4 0x14039c2a0
// NiFloatData::GetRTTI   nifloatdata.h:35
namespace f4m_14039c2b0 {
class NiRTTI;
extern const NiRTTI NiFloatData_ms_RTTI;

class NiFloatData {
public:
    virtual const NiRTTI* NiFloatData_GetRTTI() const;
};

const NiRTTI* NiFloatData::NiFloatData_GetRTTI() const
{
    return &NiFloatData_ms_RTTI;
}
}   // namespace f4m_14039c2b0

// @f4 0x14039c2b0
// NiFloatKey::GetValue   nifloatkey.inl:39
namespace f4m_14039c2c0 {
struct Self14039c2c0 {
    int f000;
    float value;
};

// src: reasoned - field accessor at offset 0x4
float NiFloatKey_GetValue(Self14039c2c0* self)
{
    return self->value;
}
}   // namespace f4m_14039c2c0

// @f4 0x14039c2c0
// ImageSpaceManager::QInitBaseData   imagespacemanager.h:550
namespace f4m_14039c2d0 {
// src: reasoned name

extern unsigned char ImageSpaceManager_kInitBaseData[];

void* ImageSpaceManager_QInitBaseData()
{
    return ImageSpaceManager_kInitBaseData;
}
}   // namespace f4m_14039c2d0

// @f4 0x14039c2d0
// NiPointer<NiColorInterpolator>::Release   nismartpointer.h:82
namespace f4m_14039c2e0 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_14039c2e0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_14039c2e0 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_14039c2e0* a_object);
};

void Object_14039c2e0::NiPointer_Release(Inner_14039c2e0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_14039c2e0

// @f4 0x14039c2f0
// NiPointer<NiFloatInterpolator>::Release   nismartpointer.h:82
namespace f4m_14039c300 {
// NiPointer_Release_2: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_14039c300 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_14039c300 {
    uint64_t unk00;  // 00

    void NiPointer_Release_2(Inner_14039c300* a_object);
};

void Object_14039c300::NiPointer_Release_2(Inner_14039c300* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_14039c300

// @f4 0x14039c310
// TESImageSpaceModifier::SetFormEditorID   tesimagespacemodifier.h:352
namespace f4m_14039c320 {
// Sets an image space modifier's editor ID: the string takes a copy of the text (its length measured).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSStringT.h.
template <class CharT>
class BSStringT
{
public:
    void BSStringT_Set(const CharT* string, uint32_t length);   // copies the text; a length of 0 measures it

    CharT* _data;
    uint16_t _size;
    uint16_t _capacity;
};

// src: RTTI (TESImageSpaceModifier)
class TESImageSpaceModifier
{
public:
    virtual ~TESImageSpaceModifier();
    bool TESImageSpaceModifier_SetFormEditorID(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x2E0];
    BSStringT<char> formEditorID;
};

bool TESImageSpaceModifier::TESImageSpaceModifier_SetFormEditorID(const char* editorID)
{
    formEditorID.BSStringT_Set(editorID, 0);
    return true;
}
}   // namespace f4m_14039c320

// @f4 0x1429cb370
// `dynamic initializer for 'TESImageSpaceModifier::sDefault''   tesimagespacemodifier.cpp:104
namespace f4m_1429cb380 {
void TESImageSpaceModifier_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_sDefault();
extern uint64_t TESImageSpaceModifier_sDefault;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_sDefault() {
    TESImageSpaceModifier_ctor(&TESImageSpaceModifier_sDefault);
    atexit_f(destroy_sDefault);
}
}   // namespace f4m_1429cb380

// @f4 0x1429cb390
// `anonymous namespace'::`dynamic initializer for 'ConcussionEffect''   tesimagespacemodifier.cpp:49
namespace f4m_1429cb3a0 {
extern unsigned char DAT_1459d6718[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ConcussionEffect();

void init_ConcussionEffect()
{
    BGSDefaultObject_ctor(DAT_1459d6718, "ImagespaceConcussion_DO", 0x5d, "The concussion effect used for crippled perception condition.");
    atexit_f(destroy_ConcussionEffect);
}
}   // namespace f4m_1429cb3a0

// @f4 0x1429cb3d0
// `dynamic initializer for 'InspectImageSpacePowerArmor_DO''   tesimagespacemodifier.cpp:785
namespace f4m_1429cb3e0 {
extern unsigned char InspectImageSpacePowerArmor_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_InspectImageSpacePowerArmor_DO();

void init_InspectImageSpacePowerArmor_DO()
{
    BGSDefaultObject_ctor(InspectImageSpacePowerArmor_DO_f, "InspectImageSpacePowerArmor_DO", 0x5d, "Imagespace to use for the inspect menu in power armor mode.");
    atexit_f(destroy_InspectImageSpacePowerArmor_DO);
}
}   // namespace f4m_1429cb3e0

// @f4 0x1429cb410
// `dynamic initializer for 'InspectImageSpace_DO''   tesimagespacemodifier.cpp:784
namespace f4m_1429cb420 {
extern unsigned char InspectImageSpace_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_InspectImageSpace_DO();

void init_InspectImageSpace_DO()
{
    BGSDefaultObject_ctor(InspectImageSpace_DO_f, "InspectImageSpace_DO", 0x5d, "Imagespace to use for the inspect menu.");
    atexit_f(destroy_InspectImageSpace_DO);
}
}   // namespace f4m_1429cb420

// @f4 0x1429cb450
// `anonymous namespace'::`dynamic initializer for 'PowerArmorHudRainEffect''   tesimagespacemodifier.cpp:55
namespace f4m_1429cb460 {
extern unsigned char DAT_1459d6750[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PowerArmorHudRainEffect();

void init_PowerArmorHudRainEffect()
{
    BGSDefaultObject_ctor(DAT_1459d6750, "IMod_PowerArmorHudRain_DO", 0x5d, "Holds vignette blur data for the power armor HUD when in rain.");
    atexit_f(destroy_PowerArmorHudRainEffect);
}
}   // namespace f4m_1429cb460

// @f4 0x1429cb4f0
// `anonymous namespace'::`dynamic initializer for 'sImageSpaceModFactory''   tesimagespacemodifier.cpp:46
namespace f4m_1429cb500 {
extern void* sImageSpaceModFactory_f;
extern void* DAT_142c85bc8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sImageSpaceModFactory();
int atexit_f(void (*apFunc)());

void init_sImageSpaceModFactory()
{
	IFormFactory_RegisterFormFactory(0x5d, &sImageSpaceModFactory_f);
	sImageSpaceModFactory_f = DAT_142c85bc8;
	atexit_f(destroy_sImageSpaceModFactory);
}
}   // namespace f4m_1429cb500

// @f4 0x142b68890
// `dynamic atexit destructor for 'TESImageSpaceModifier::sDefault''
namespace f4m_142b688a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESImageSpaceModifier_sDefault;
void TESImageSpaceModifier_dtor(void *object);

void destroy_sDefault_2() { TESImageSpaceModifier_dtor(&TESImageSpaceModifier_sDefault); }
}   // namespace f4m_142b688a0

// @f4 0x142b688a0
// `anonymous namespace'::`dynamic atexit destructor for 'ConcussionEffect''
namespace f4m_142b688b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6718;
void BGSDefaultObject_dtor(void *object);

void destroy_ConcussionEffect() { BGSDefaultObject_dtor(&DAT_1459d6718); }
}   // namespace f4m_142b688b0

// @f4 0x142b688b0
// `dynamic atexit destructor for 'InspectImageSpacePowerArmor_DO''
namespace f4m_142b688c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InspectImageSpacePowerArmor_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_InspectImageSpacePowerArmor_DO() { BGSDefaultObject_dtor(&InspectImageSpacePowerArmor_DO_f); }
}   // namespace f4m_142b688c0

// @f4 0x142b688c0
// `dynamic atexit destructor for 'InspectImageSpace_DO''
namespace f4m_142b688d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InspectImageSpace_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_InspectImageSpace_DO() { BGSDefaultObject_dtor(&InspectImageSpace_DO_f); }
}   // namespace f4m_142b688d0

// @f4 0x142b688d0
// `anonymous namespace'::`dynamic atexit destructor for 'PowerArmorHudRainEffect''
namespace f4m_142b688e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6750;
void BGSDefaultObject_dtor(void *object);

void destroy_PowerArmorHudRainEffect() { BGSDefaultObject_dtor(&DAT_1459d6750); }
}   // namespace f4m_142b688e0
