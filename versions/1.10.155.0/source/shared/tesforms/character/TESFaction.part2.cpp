#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <float.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1405a4510
// TESFaction::TESFaction   tesfaction.cpp:60
namespace f4m_1405a4520 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A form's reactions to other factions and races.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESReactionForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESReactionForm();
    virtual ~TESReactionForm();
    uint8_t pad08[0x18];
};

class TESNPC;
// One rank of a faction.  src: PC_PDB_2019 (struct name)
struct RANK_DATA;
// A game time used by the AI.  src: PC_PDB_2019 (class name); layout src: reasoned
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}
    float fTime;
};

// A group actors belong to, with ranks, crimes and vendors.  src: PC_PDB_2019 (class name, field names)
class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESFaction();
    virtual ~TESFaction();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    // A BSTHashMap<const TESNPC*, unsigned int>.  src: PC_PDB_2019 (field name)
    void* pCrimeGoldMap;
    // FACTION_DATA, FACTION_CRIME_DATA and FACTION_VENDOR_DATA (set by InitializeData).  src: PC_PDB_2019 (field names);
    // layout src: reasoned
    uint8_t data[0x8];
    uint8_t CrimeData[0x48];
    uint8_t VendorData[0x38];
    BSSimpleList<RANK_DATA*> m_rankDataList;
    int iMajorCrime;
    int iMinorCrime;
    AITimeStamp fResistArrestTimeStamp;
    float fPCEnemyFlagTimeStamp;
};

TESFaction::TESFaction()
{
    m_rankDataList.m_item = 0;
    m_rankDataList.m_pkNext = 0;
    InitializeData();
    formType = 0xe;
}
}   // namespace f4m_1405a4520

// @f4 0x1405a5780
// TESFaction::AddRankData   tesfaction.cpp:606
namespace f4m_1405a5790 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct EntryName {
    void BGSLocalizedString_ctor();

    void* text;
};

struct EntryData {
    void TESTexture_ctor();

    void* unk00;
    void* unk08;
};

// Entry kept in the owner's list: two names and a data block.
struct Entry {
    static void* operator new(size_t size) { return AllocateFromHeap(size); }
    static void operator delete(void* memory);

    Entry()
    {
        name.BGSLocalizedString_ctor();
        label.BGSLocalizedString_ctor();
        data.TESTexture_ctor();
    }

    EntryName name;
    EntryName label;
    EntryData data;
};

template <class T> struct SimpleList {
    struct Node {
        static void* operator new(size_t size) { return AllocateFromHeap(size); }
        static void operator delete(void* memory);

        Node(T* value) : item(value), next(0) {}

        T* item;
        Node* next;
    };

    Node head;
};

struct EntryOwner {
    uint8_t unk00[0xe0];
    SimpleList<Entry> entries;

    uint32_t TESFaction_AddRankData();
};

// Creates a new entry, appends it to the list and returns its index.
uint32_t EntryOwner::TESFaction_AddRankData()
{
    uint32_t index = 0;
    Entry* entry = new Entry();
    SimpleList<Entry>::Node* last = 0;
    SimpleList<Entry>::Node* node = &entries.head;
    while (node) {
        SimpleList<Entry>::Node* next = node->next;
        if (!next && !node->item)
            break;
        ++index;
        last = node;
        node = next;
    }
    if (last) {
        if (entry) {
            SimpleList<Entry>::Node* tail = last;
            while (tail->next)
                tail = tail->next;
            if (tail->item)
                tail->next = new SimpleList<Entry>::Node(entry);
            else
                tail->item = entry;
        }
    } else if (entry) {
        SimpleList<Entry>::Node& head = entries.head;
        if (head.item) {
            SimpleList<Entry>::Node* moved = new SimpleList<Entry>::Node(head.item);
            moved->next = head.next;
            head.next = moved;
        }
        head.item = entry;
    }
    return index;
}
}   // namespace f4m_1405a5790

// @f4 0x142b6e340
// `anonymous namespace'::`dynamic atexit destructor for 'sFactionFactory''
namespace f4m_142b6e350 {
// Destroys the global ConcreteFormFactory<TESFaction, 14>: clears the factory slot of form type 14 (0xe), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e350 {
public:
    virtual ~FormFactoryBase_142b6e350() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESFaction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e350 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESFaction (form type 14).
extern ConcreteFormFactory<TESFaction, 14> sFactionFactory_f;

// Destroys the global factory at shutdown.
void destroy_sFactionFactory()
{
    sFactionFactory_f.ConcreteFormFactory<TESFaction, 14>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e350
