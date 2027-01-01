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

// @f4 0x14032fd30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:438
namespace f4m_14032fd40 {
// Source: disassembly of 0x14032fd40; PC_PDB_2019 function facts (SetAt parameter names) and class layouts of
// BSTScatterTableKernel (uiSize 4, uiFree 8, uiLastFree 0xc, pTerminator 0x10), BSTScatterTableEntry,
// BSTScatterTableDefaultKVStorage; shared NiPoint3.h; decorated names of every callee.

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);   // src: PC_PDB_2019 BSFixedString::BSFixedString (copy)
    ~BSFixedString();   // src: PC_PDB_2019 BSFixedString::~BSFixedString (map 0x141b41e60); the key's real destructor, it shapes the no-free-entry branch
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }   // src: reasoned (interned handles compare by pointer, disasm +0x80)
    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

// src: PC_PDB_2019 struct BSTScatterTableDefaultKVStorage (Key, Value)
template<class K, class V> struct BSTScatterTableDefaultKVStorage {
    BSTScatterTableDefaultKVStorage(const K& aKey, const V& aValue) : Key(aKey) {   // src: reasoned (key copy then value copy, disasm +0x43)
        CopyValue(Value, aValue);
    }
    static void CopyValue(V& arDest, const V& arSource) {   // src: reasoned (member-wise value copy, disasm +0x53); Q14: copy through its own reference, as the game's NiPoint3 copy does
        arDest.x = arSource.x;
        arDest.y = arSource.y;
        arDest.z = arSource.z;
    }
    K Key;
    V Value;
};

// src: PC_PDB_2019 struct BSTScatterTableEntry (pNext after the storage)
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext) : S<K, V>(aKey, aValue), pNext(apNext) {}   // src: reasoned (storage then link, disasm +0x43)
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 struct BSTScatterTableDefaultHashPolicy<BSFixedString>
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& arKey) const {   // src: reasoned (CRC32 of the handle, disasm +0xac)
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 struct BSTScatterTableHeapAllocator
template<class E> struct BSTScatterTableHeapAllocator {
};

// src: PC_PDB_2019 struct BSTScatterTableTraits
template<class K, class V, template<class, class> class S, class H, class A, int N> struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef H hasher;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

// src: PC_PDB_2019 class BSTScatterTableKernel (24 bytes)
template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::hasher {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
        void operator()(const mapped_type&) {}   // src: reasoned (no-op handler, nothing emitted)
    };

    entry_type* GetNewEntry(entry_type* apTable);   // src: PDB function facts (BSTScatterTableKernel::GetNewEntry; exe call target at +0x9b)
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& aKey, const mapped_type& aValue) {   // src: reasoned (key copy, value copy, link, disasm +0x3f)
        new (apEntry) entry_type(aKey, aValue, apNext);
    }

    template<class F> bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const mapped_type& aValue, F& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

// src: PC_PDB_2019 0x14032fd40
template<class Traits> template<class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const mapped_type& aValue, F& arPreviousValueHandler)
{
    bool bResult = false;   // Q14: one result flag with a loop that stops on it, as the matched twin SetAt does
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
            --uiFree;
            bResult = true;
        } else {
            entry_type* pIter = pEntry;
            do {
                if (pIter->Key == aKey) {
                    arPreviousValueHandler(pIter->Value);
                    pIter->Value = aValue;
                    bResult = true;
                } else {
                    pIter = pIter->pNext;
                }
            } while (!bResult && pIter != pTerminator);   // Q14: loop tests the result flag
            if (!bResult) {
                entry_type* pFree = GetNewEntry(apTable);
                if (pFree) {
                    entry_type* pHome = &apTable[Traits::hasher::operator()(pEntry->Key) & (uiSize - 1)];
                    if (pEntry == pHome) {
                        ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                        pEntry->pNext = pFree;
                    } else {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
                        pHome->pNext = pFree;
                        ConstructEntry(pEntry, pTerminator, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> >, 8> > FixedStringPointKernel;   // src: reasoned (typedef only)
template bool FixedStringPointKernel::SetAt<FixedStringPointKernel::NoOpPreviousValueFunctor>(FixedStringPointKernel::entry_type*, unsigned int, const BSFixedString&, const NiPoint3&, FixedStringPointKernel::NoOpPreviousValueFunctor&);
}   // namespace f4m_14032fd40

// @f4 0x140330100
// ConcreteObjectFormFactory<TESObjectARMA,105,57,1>::ConcreteObjectFormFactory<TESObjectARMA,105,57,1>   tesform.h:231
namespace f4m_140330110 {
// The constructor of ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 105 (0x69); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectARMA;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140330110 {
public:
    IFormFactory_140330110(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140330110();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140330110* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140330110 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140330110(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESObjectARMA, 105, 57, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140330110

// @f4 0x140330210
// ConcreteObjectFormFactory<TESObjectARMA,105,57,1>::~ConcreteObjectFormFactory<TESObjectARMA,105,57,1>
namespace f4m_140330220 {
// The destructor of ConcreteFormFactory<TESObjectARMA, 105>: clears the factory slot of form type 105 (0x69), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140330220 {
public:
    virtual ~FormFactoryBase_140330220() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectARMA;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140330220 {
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

template void ConcreteFormFactory<TESObjectARMA, 105>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_140330220

// @f4 0x1403304e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:209
namespace f4m_1403304f0 {
// Stand-in for the engine string type: the function uses its copy constructor.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);

private:
    const char* m_data;
};

// Three dwords copied into the object.
struct Values_1403304f0
{
    unsigned int value00; // +0x00
    unsigned int value04; // +0x04
    unsigned int value08; // +0x08
};

// Record initialized in place. The destination fields are volatile so the
// stores keep their source order, as in the original.
struct Object_1403304f0
{
    BSFixedString name;            // +0x00
    volatile unsigned int field08; // +0x08
    volatile unsigned int field0C; // +0x0c
    volatile unsigned int field10; // +0x10
    void* volatile field18;        // +0x18
};

void BSTScatterTableKernel_ConstructEntry(Object_1403304f0* self, void* p,
                   const BSFixedString& name,
                   const Values_1403304f0* values)
{
    if (!self)
        return;

    new (&self->name) BSFixedString(name);

    self->field08 = values->value00;
    self->field0C = values->value04;
    self->field10 = values->value08;
    self->field18 = p;
}
}   // namespace f4m_1403304f0

// @f4 0x1429c4f40
// `dynamic initializer for 'bCalculateArmorMeshAndTextureFileCounts''   tesobjectarma.cpp:40
namespace f4m_1429c4f50 {
// src: PC_PDB_2019 0x1429c4f50: bCalculateArmorMeshAndTextureFileCounts. One definition, two functions: its dynamic initializer 0x1429c4f50 and its atexit
// destructor 0x142b649d0.
SettingT<INISettingCollection> bCalculateArmorMeshAndTextureFileCounts("bCalculateArmorMeshAndTextureFileCounts:General", true);
}   // namespace f4m_1429c4f50

// @f4 0x1429c4fa0
// `dynamic initializer for 'bUseLooseScalingFiles''   tesobjectarma.cpp:96
namespace f4m_1429c4fb0 {
// src: PC_PDB_2019 0x1429c4fb0: bUseLooseScalingFiles. One definition, two functions: its dynamic initializer 0x1429c4fb0 and its atexit
// destructor 0x142b64a10.
SettingT<INISettingCollection> bUseLooseScalingFiles("bUseLooseScalingFiles:General", false);
}   // namespace f4m_1429c4fb0

// @f4 0x142b649c0
// `dynamic atexit destructor for 'bCalculateArmorMeshAndTextureFileCounts''
namespace f4m_142b649d0 {
// src: PC_PDB_2019 0x1429c4f50: bCalculateArmorMeshAndTextureFileCounts. One definition, two functions: its dynamic initializer 0x1429c4f50 and its atexit
// destructor 0x142b649d0.
SettingT<INISettingCollection> bCalculateArmorMeshAndTextureFileCounts("bCalculateArmorMeshAndTextureFileCounts:General", true);
}   // namespace f4m_142b649d0

// @f4 0x142b64a00
// `dynamic atexit destructor for 'bUseLooseScalingFiles''
namespace f4m_142b64a10 {
// src: PC_PDB_2019 0x1429c4fb0: bUseLooseScalingFiles. One definition, two functions: its dynamic initializer 0x1429c4fb0 and its atexit
// destructor 0x142b64a10.
SettingT<INISettingCollection> bUseLooseScalingFiles("bUseLooseScalingFiles:General", false);
}   // namespace f4m_142b64a10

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
