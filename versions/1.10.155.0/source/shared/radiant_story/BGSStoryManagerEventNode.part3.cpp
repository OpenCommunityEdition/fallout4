#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x1407f1880
// BGSStoryManagerEventNode::InitializeData   bgsstorymanagereventnode.cpp:22
namespace f4m_1407f1890 {
// Sets a story manager event node's data to its defaults: the node's own defaults, then no event.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSStoryManagerTreeForm.h.
class BGSRegisteredStoryEvent;

class BGSStoryManagerNodeBase
{
public:
    void BGSStoryManagerNodeBase_InitializeData();                // BGSStoryManagerNodeBase::InitializeData
};

// src: RTTI (BGSStoryManagerEventNode)
class BGSStoryManagerEventNode : public BGSStoryManagerNodeBase
{
public:
    void BGSStoryManagerEventNode_InitializeData();

    unsigned char unknown000[0x60];
    const BGSRegisteredStoryEvent* event;
};

void BGSStoryManagerEventNode::BGSStoryManagerEventNode_InitializeData()
{
    BGSStoryManagerNodeBase::BGSStoryManagerNodeBase_InitializeData();
    event = 0;
}
}   // namespace f4m_1407f1890

// @f4 0x1407f18b0
// BGSStoryManagerEventNode::ClearData   bgsstorymanagereventnode.cpp:29
namespace f4m_1407f18c0 {
void BGSStoryManagerNodeBase_ClearData();

void BGSStoryManagerEventNode_ClearData(void)
{
    BGSStoryManagerNodeBase_ClearData();
    return;
}
}   // namespace f4m_1407f18c0

// @f4 0x1407f18c0
// BGSStoryManagerEventNode::Load   bgsstorymanagereventnode.cpp:35
namespace f4m_1407f18d0 {
struct Local18;
struct Object;

struct Local18
{
	unsigned int u0;
	char pad04[0x4];
};

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

unsigned char BGSStoryManagerNodeBase_Load();
unsigned int TESFile_GetTESChunk(unsigned __int64);
void TESFile_GetChunkData(unsigned __int64, void*, unsigned int);
void TESFile_NextChunk(unsigned __int64);

unsigned char BGSStoryManagerEventNode_Load(Object* apThis, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	unsigned char r0 = BGSStoryManagerNodeBase_Load();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	unsigned int r1 = TESFile_GetTESChunk(auiArg1);
	if ((unsigned int)r1 == 0x4d414e45)
	{
	kLocal18.u0 = 0;
	TESFile_GetChunkData(auiArg1, &kLocal18, 4);
	TESFile_NextChunk(auiArg1);
	unsigned int v0 = kLocal18.u0;
	apThis->u60 = (unsigned __int64)v0;
	}
	return 1;
}
}   // namespace f4m_1407f18d0

// @f4 0x1407f1940
// BGSStoryManagerEventNode::InitItemImpl   bgsstorymanagereventnode.cpp:93
namespace f4m_1407f1950 {
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

class BGSRegisteredStoryEvent;
class BGSStoryManagerEventNode;

class BGSStoryEventManager
{
public:
    uint32_t GetEventIndex(uint32_t id) const throw();
    const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const throw();
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class BGSStoryManager
{
public:
    void AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode) throw();
};

extern BGSStoryManager* DAT_1458d32f8;     // BGSStoryManager::pinstanceS

class BGSStoryManagerNodeBase
{
public:
    virtual ~BGSStoryManagerNodeBase();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void InitItemImpl();

    bool IsInitialized() const { return (flags >> 3) & 1; }

    char pad08[0x10 - 0x08];
    uint32_t flags;                 // 0x10
    char pad14[0x60 - 0x14];
};

// src: RTTI (class name), virtual function slot 22
class BGSStoryManagerEventNode : public BGSStoryManagerNodeBase
{
public:
    virtual void InitItemImpl();

    union
    {
        uint32_t eventId;                       // 0x60
        const BGSRegisteredStoryEvent* pEvent;
    };
};

// src: PC_PDB_2019 0x1407f1950
void BGSStoryManagerEventNode::InitItemImpl()
{
    if (IsInitialized())
        return;
    BGSStoryManagerNodeBase::InitItemImpl();
    uint32_t uiEventID = eventId;
    uint32_t index = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventIndex(uiEventID);
    if (index != 0xFFFFFFFF)
    {
        pEvent = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(index);
        DAT_1458d32f8->AddEventNode(pEvent, this);
    }
    else
    {
        pEvent = 0;
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace f4m_1407f1950

// @f4 0x1407f19c0
// BGSStoryManagerEventNode::GetFormEditorID   bgsstorymanagereventnode.cpp:117
namespace f4m_1407f19d0 {
// The node's editor ID: its event's name, or a fixed text when it has no event or is not initialized (form flag bit 3).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSRegisteredStoryEvent)
class BGSRegisteredStoryEvent
{
public:
    const char* BGSRegisteredStoryEvent_QName() const;   // the event's name
};

// src: RTTI (TESForm); formFlags after CommonLibF4 TESForms.h, with a bit test of our own
class TESForm
{
public:
    virtual ~TESForm();

    bool IsFlagSet(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }

    unsigned char unknown008[0x8];
    uint32_t formFlags;   // 010
};

// src: RTTI (BGSStoryManagerEventNode; bases BGSStoryManagerBranchNode ... TESForm); event after CommonLibF4
// BGSStoryManagerTreeForm.h
class BGSStoryManagerEventNode : public TESForm
{
public:
    const char* BGSStoryManagerEventNode_GetFormEditorID() const;

    unsigned char unknown018[0x48];
    const BGSRegisteredStoryEvent* event;   // 060
};

const char* BGSStoryManagerEventNode::BGSStoryManagerEventNode_GetFormEditorID() const
{
    if (IsFlagSet(3))
    {
        if (event)
            return event->BGSRegisteredStoryEvent_QName();
        return "(No event)";
    }
    return "(Uninitialized event node)";
}
}   // namespace f4m_1407f19d0

// @f4 0x1407f1b40
// BGSStoryManagerEventNode::~BGSStoryManagerEventNode   bgsstorymanagereventnode.h:38
namespace f4m_1407f1b50 {
extern void* DAT_142d03cc8[];
void BGSStoryManagerNodeBase_ClearData(void* apThis);
void BGSStoryManagerBranchNode_dtor(void* apThis);

void BGSStoryManagerEventNode_dtor(void** apThis)
{
	*apThis = DAT_142d03cc8;
	BGSStoryManagerNodeBase_ClearData(apThis);
	BGSStoryManagerBranchNode_dtor(apThis);
}
}   // namespace f4m_1407f1b50

// @f4 0x1407f1c50
// BGSStoryManagerEventNode::`scalar deleting destructor'
namespace f4m_1407f1c60 {
void BGSStoryManagerNodeBase_ClearData(void* object);
extern const void* const DAT_142d03cc8[];
void BGSStoryManagerBranchNode_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSStoryManagerEventNode; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSStoryManagerEventNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d03cc8;
    BGSStoryManagerNodeBase_ClearData(object);
    BGSStoryManagerBranchNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1407f1c60

// @f4 0x1407f1d60
// BGSStoryManagerEventNode::QEvent   bgsstorymanagereventnode.h:54
namespace f4m_1407f1d70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

void* BGSStoryManagerEventNode_QEvent(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1407f1d70

// @f4 0x142a6b210
// `anonymous namespace'::`dynamic initializer for 'sStoryEventNodeFactory''   bgsstorymanagereventnode.cpp:17
namespace f4m_142a6b220 {
extern void* sStoryEventNodeFactory_f;
extern void* DAT_142d03f98[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sStoryEventNodeFactory();
int atexit_f(void (*apFunc)());

void init_sStoryEventNodeFactory()
{
	IFormFactory_RegisterFormFactory(0x76, &sStoryEventNodeFactory_f);
	sStoryEventNodeFactory_f = DAT_142d03f98;
	atexit_f(destroy_sStoryEventNodeFactory);
}
}   // namespace f4m_142a6b220
