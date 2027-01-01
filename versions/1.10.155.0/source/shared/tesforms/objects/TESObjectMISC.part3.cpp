#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x1403446a0
// TESObjectMISC::Load   tesobjectmisc.cpp:102
namespace f4m_1403446b0 {
// src: RTTI (TESKey). Loads a key record from the plugin file chunk by chunk.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class KeyFormBase
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void LoadBounds(TESFile* file);
    virtual void V044();
    virtual void LoadPattern(TESFile* file);
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual bool SetFormEditorID(const char* id);
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void* GetObjectTemplate();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void LoadUnknownChunk(TESFile* file, int32_t chunk);

    uint64_t unk08[12];
};

class KeyFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class KeyModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t textureSwap;        // +0x30
    float    colorRemap;         // +0x38
    uint32_t unk3c;
};

class KeyIcon
{
public:
    virtual void Unk00();
    uint64_t path;
};

class KeyValueForm
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class KeyDestructible
{
public:
    virtual void Unk00();
    uint64_t data;
};

class KeyMessageIcon
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class TESKey : public KeyFormBase, public KeyFullName, public KeyModel, public KeyIcon,
               public KeyValueForm, public KeyDestructible, public KeyMessageIcon
{
public:
    bool TESObjectMISC_Load(TESFile* file);

    uint64_t pickupSound;        // +0x118
    uint64_t putdownSound;       // +0x120
    uint64_t keywords[5];        // +0x128
    uint64_t featuredItem;       // +0x150
    void*    properties;         // +0x158
    void*    extraData;          // +0x160
};

void    TESForm_LoadForm(TESKey* form, TESFile* file);
void    TESForm_SetInitialized(TESKey* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TESKey* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESKey* form, TESFile* file);
void    TESForm_LoadData(TESKey* form, TESFile* file, void* a, void* b);
void    BGSTypedFormValuePair_Load(void** properties, TESFile* file);
uint32_t BGSTypedFormValuePair_CountPairs(void* properties);
void    TESModel_LoadModelChunk(KeyModel* model, TESFile* file);
void    TESFullName_LoadFullNameChunk(KeyFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(KeyIcon* icon, TESFile* file);
void    BGSMessageIcon_LoadMessageIcon(KeyMessageIcon* icon, TESFile* file);
void    BGSDestructibleObjectForm_LoadChunk(KeyDestructible* destructible, TESFile* file);
void    BGSKeywordForm_Load(uint64_t* keywords, TESFile* file);
void    MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

bool TESKey::TESObjectMISC_Load(TESFile* file)
{
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 0x43444f4d:
            {
                float value = 0;
                TESFile_GetChunkData(file, &value, 4);
                static_cast<KeyModel*>(this)->colorRemap = value;
            }
            break;
        case 0x41544144:
            TESForm_LoadData(this, file, 0, 0);
            break;
        case 0x41505643:
            BGSTypedFormValuePair_Load(&properties, file);
            break;
        case 0x44444f4d: case 0x44534f4d: case 0x4c444f4d: case 0x54444f4d:
            TESModel_LoadModelChunk(static_cast<KeyModel*>(this), file);
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x444d4946:
            {
                uint32_t id = 0;
                if (TESFile_GetChunkData(file, &id, 4))
                    featuredItem = id;
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    Template_Items_Load(objectTemplate, file);
            }
            break;
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(static_cast<KeyFullName*>(this), file);
            break;
        case 0x4d414e59:
            {
                uint32_t id = 0;
                TESFile_GetChunkData(file, &id, 4);
                pickupSound = id;
            }
            break;
        case 0x4d414e5a:
            {
                uint32_t id = 0;
                TESFile_GetChunkData(file, &id, 4);
                putdownSound = id;
            }
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(static_cast<KeyIcon*>(this), file);
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x4f43494d:
            BGSMessageIcon_LoadMessageIcon(static_cast<KeyMessageIcon*>(this), file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case 0x53444f4d:
            {
                uint32_t id = 0;
                TESFile_GetChunkData(file, &id, 4);
                static_cast<KeyModel*>(this)->textureSwap = id;
            }
            break;
        case 0x434d4144: case 0x44545344: case 0x54534544:
            BGSDestructibleObjectForm_LoadChunk(static_cast<KeyDestructible*>(this), file);
            break;
        case 0x58494443:
            {
                uint32_t size = BGSTypedFormValuePair_CountPairs(properties);
                if (size) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    extraData = DAT_1438cc980.Allocate(size, 0, false);
                    TESFile_GetChunkData(file, extraData, size);
                }
            }
            break;
        case 0x5a49534b:
            BGSKeywordForm_Load(keywords, file);
            break;
        default:
            LoadUnknownChunk(file, chunk);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_1403446b0

// @f4 0x140344bf0
// TESObjectMISC::InitItemImpl   tesobjectmisc.cpp:81
namespace f4m_140344c00 {
class TESKey {
public:
    virtual ~TESKey();
    void TESObjectMISC_InitItemImpl();

    bool IsInitialized() const { return (formFlags & (1u << 3)) != 0; }
    bool UsesComponentValue() const { return (formFlags & (1u << 11)) != 0; }

private:
    void* sourceFiles;
    uint32_t formFlags;
};

class TESValueForm;
class ComponentArray;

extern void BGSTypedFormValuePair_InitItem(ComponentArray** components, TESKey* owner);
extern int32_t TESObjectMISC_GetComponentsValue(TESKey* key);
extern void TESValueForm_SetFormValue(TESValueForm* form, int32_t value);
extern void TESForm_SetInitialized(TESKey* key, bool initialized);

void TESKey::TESObjectMISC_InitItemImpl()
{
    if (IsInitialized()) {
        return;
    }

    char* object = reinterpret_cast<char*>(this);
    ComponentArray** componentData = reinterpret_cast<ComponentArray**>(object + 0x158);
    BGSTypedFormValuePair_InitItem(componentData, this);
    if (UsesComponentValue()) {
        TESValueForm* valueForm = reinterpret_cast<TESValueForm*>(object + 0xC8);
        TESValueForm_SetFormValue(valueForm, TESObjectMISC_GetComponentsValue(this));
    }
    TESForm_SetInitialized(this, true);
}
}   // namespace f4m_140344c00

// @f4 0x140344c50
// TESObjectMISC::IsLockpick   tesobjectmisc.cpp:175
namespace f4m_140344c60 {
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESObjectMISC : public TESBoundObject {
public:
    static bool IsLockpick(TESForm* form);
};

class BSHandleRefObject : public NiRefObject {};
template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

extern TESObjectMISC* pLockpick;  // Lockpick base object.

// src: PC_PDB_2019 0x140344c60
bool TESObjectMISC::IsLockpick(TESForm* form)
{
    bool isLockpick = false;
    if (form) {
        if (form == pLockpick) {
            isLockpick = true;
        } else if (TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(form)) {
            if (reference->data.objectReference == pLockpick)
                isLockpick = true;
        }
    }
    return isLockpick;
}
}   // namespace f4m_140344c60

// @f4 0x140344dc0
// TESObjectMISC::GetDefaultMod   tesobjectmisc.cpp:217
namespace f4m_140344dd0 {
// src: PC_PDB_2019 0x140344dd0
// Shared/TESForms/Objects/TESObjectMISC.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }
    bool GetFormFlag7() const { return ((uiFormFlags >> 7) & 1) != 0; }  // the flag bit 7 (meaning not known)

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESObjectMISC : public TESForm
{
public:
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

// the default mod of each loose-mod misc item, by form ID
extern BSTHashMap<unsigned int, BGSMod::Attachment::Mod*, BSTDefaultScatterTable> DAT_1436e5288;

BGSMod::Attachment::Mod* TESObjectMISC::GetDefaultMod() const
{
    BGSMod::Attachment::Mod* pMod = 0;
    if (cFormType == 0x23 && GetFormFlag7())
        DAT_1436e5288.GetValue(GetFormID(), pMod);
    return pMod;
}
}   // namespace f4m_140344dd0

// @f4 0x140344e70
// TESObjectMISC::SetDefaultMod   tesobjectmisc.cpp:227
namespace f4m_140344e80 {
// Global lookup table and its key.  src: reasoned name
extern "C" char DAT_1436e5290[];
extern "C" void* DAT_1436e52b0;

// Builds a lookup key from the object's id.  src: reasoned name
void BSCRC32_GenerateCRC(uint32_t* out, uint32_t id, uint32_t mode);

// Looks the object up in the table.  src: reasoned name
bool BSTScatterTableKernel_SetAt(void* table, void* key, uint32_t id, uint32_t* value,
                   void** arg, uint32_t* outB);

// Advances the table to the next entry.  src: reasoned name
void BSTScatterTableBase_Rehash(void* table);

// One 32-bit lookup field.  src: reasoned name
struct LookupField {
    volatile uint32_t value;
    uint32_t pad;
};

// Object that feeds ids into the lookup table.  src: reasoned name
struct IdSource {
    char pad000[0x10];
    uint32_t flags10;   // +0x10
    uint32_t id14;      // +0x14
    char pad018[2];
    uint8_t kind1a;     // +0x1a
};

// Feeds the object's id into the table until the table accepts it.  src: reasoned name
void TESObjectMISC_SetDefaultMod(IdSource* self, void* arg)
{
    if (self->kind1a != 0x23)
        return;
    bool enabled = ((self->flags10 >> 7) & 1) != 0;
    if (!enabled)
        return;
    if (!arg)
        return;

    uint32_t outB;
    uint32_t id = self->id14;
    LookupField value;
    LookupField key;
    value.value = id;
    BSCRC32_GenerateCRC((uint32_t*)&key.value, id, 0);
    uint32_t lookupKey = key.value;
    while (!BSTScatterTableKernel_SetAt(DAT_1436e5290, DAT_1436e52b0, lookupKey,
                          (uint32_t*)&value.value, &arg, &outB))
        BSTScatterTableBase_Rehash(DAT_1436e5290);
}
}   // namespace f4m_140344e80

// @f4 0x140344f40
// TESObjectMISC::GetComponentsValue   tesobjectmisc.cpp:261
namespace f4m_140344f50 {
// TESForm: base form type // src: PDB 1.10.155
struct TESForm
{
    char pad_0[0x1a];
    unsigned __int8 formType;     // offset 0x1a
    char pad_1b[0x65];
    unsigned int value;           // offset 0x80
};

// BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> // src: PDB 1.10.155
// 16 bytes: 8-byte form pointer + 4-byte value + 4 bytes padding
struct ComponentTuple
{
    TESForm* pForm;       // offset 0
    int componentValue;   // offset 8
};

// BSTArray<ComponentTuple, BSTArrayHeapAllocator> // src: PDB 1.10.155
struct ComponentArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ComponentTuple* Items() { return (ComponentTuple*)this->data; }
};

// TESObjectMISC::GetComponentsValue // src: PDB 1.10.155
// Returns the sum of component values where the form's type is 8.
unsigned int __fastcall TESObjectMISC_GetComponentsValue(void* thisPtr)
{
    ComponentArray* pComponentDataA = *(ComponentArray**)((char*)thisPtr + 0x158);
    unsigned int result = 0;

    if (pComponentDataA != nullptr)
    {
        unsigned int iSize = pComponentDataA->size;
        ComponentTuple* pBuffer = (iSize == 0) ? (ComponentTuple*)nullptr : pComponentDataA->Items();
        ComponentTuple* pEnd;
        if (iSize == 0)
        {
            pEnd = (ComponentTuple*)nullptr;
        }
        else
        {
            pEnd = pComponentDataA->Items() + iSize;
        }

        for (; pBuffer != pEnd; ++pBuffer)
        {
            TESForm* pForm = pBuffer->pForm;
            if (pForm != nullptr && pForm->formType == 8)
            {
                result += pBuffer->componentValue * pForm->value;
            }
        }
    }
    return result;
}
}   // namespace f4m_140344f50

// @f4 0x140344fb0
// GetComponentsMISC   tesobjectmisc.cpp:38
namespace f4m_140344fc0 {
extern "C" void* GetComponentsMISC_f(void* self, uint32_t type)
{
    if (type == 0x4d494546)
    {
        if (self != nullptr)
        {
            return reinterpret_cast<uint8_t*>(self) + 0x148;
        }
    }
    return nullptr;
}
}   // namespace f4m_140344fc0

// @f4 0x140344fe0
// <lambda_caf8147c7046b8b71d23ca1f5b13c81e>::operator()   tesobjectmisc.cpp:264
namespace f4m_140344ff0 {
uint32_t lambda_caf8147c_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 8) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value3) = (*reinterpret_cast<const uint32_t*>(value3) + (value2 * static_cast<uint32_t>(arg3)));
    return 1;
}
}   // namespace f4m_140344ff0

// @f4 0x1429c6420
// `anonymous namespace'::`dynamic initializer for 'MISCregister''   tesobjectmisc.cpp:49
namespace f4m_1429c6430 {
extern unsigned char DAT_1458e3d40[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsMISC_f();

void init_MISCregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3d40, 0x23, GetComponentsMISC_f);
}
}   // namespace f4m_1429c6430

// @f4 0x1429c6440
// `anonymous namespace'::`dynamic initializer for 'sMiscItemFactory''   tesobjectmisc.cpp:48
namespace f4m_1429c6450 {
extern void* sMiscItemFactory_f;
extern void* DAT_142c7e608[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sMiscItemFactory();
int atexit_f(void (*apFunc)());

void init_sMiscItemFactory()
{
	IFormFactory_RegisterFormFactory(0x23, &sMiscItemFactory_f);
	sMiscItemFactory_f = DAT_142c7e608;
	atexit_f(destroy_sMiscItemFactory);
}
}   // namespace f4m_1429c6450

// @f4 0x142b65560
// `anonymous namespace'::`dynamic atexit destructor for 'DefaultModMap''
namespace f4m_142b65570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e5290;
void BSTScatterTableBase_dtor(void *object);

void destroy_DefaultModMap() { BSTScatterTableBase_dtor(&DAT_1436e5290); }
}   // namespace f4m_142b65570
