#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include <new>
#include <Windows.h>
#include <windows.h>

// @f4 0x1404b4d20
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::<lambda_b4f61d57904c0ffecd01dc78c216c0cd>   setting.h:704
namespace f4m_1404b4d30 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_b4f61d57_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1404b4d30

// @f4 0x1404b4d40
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1404b4d50 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404b4d50

// @f4 0x1404b4da0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1404b4db0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404b4db0;

class Checker_1404b4db0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404b4db0* a_item);  // 20
};

struct Callback_1404b4db0 {
    bool*              result;   // 00
    Checker_1404b4db0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1404b4db0* a_item);
};

uint32_t Callback_1404b4db0::lambda_8070c6ed_op_call(void* a_key, Item_1404b4db0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404b4db0

// @f4 0x1404b4de0
// BGSMessage::BGSMessage   bgsmessage.cpp:55
namespace f4m_1404b4df0 {
// src: PC_PDB_2019 0x1404b4df0
extern "C" void TESForm_ctor(void* self);
extern "C" void BGSLocalizedString_ctor(void* self);
extern "C" void TESDescription_ctor(void* self);
extern "C" void BSFixedStringCS_ctor(void* self);
extern uint8_t DAT_142c4c1b8[];
extern uint8_t DAT_142c90898[];
extern uint8_t DAT_142c90af8[];
extern uint8_t DAT_142c90b48[];
struct Msg {
    void* vtable;
    char pad[0x18]; void* p1;
    char pad2[0x24]; void* p2;
    char pad3[0x10]; void* p3;
    char pad4[0xc]; unsigned char b1;
    char pad5[1]; unsigned int flags;
    unsigned int displayTime;
    Msg();
};
Msg::Msg() {
    uint64_t* tail58 = (uint64_t*)((char*)this + 0x58);
    TESForm_ctor(this);
    *(void**)((char*)this + 0x20) = DAT_142c4c1b8;
    BGSLocalizedString_ctor((char*)this + 0x28);
    TESDescription_ctor((char*)this + 0x30);
    *(void**)this = DAT_142c90898;
    *(void**)((char*)this + 0x20) = DAT_142c90af8;
    *(void**)((char*)this + 0x30) = DAT_142c90b48;
    *tail58 = 0;
    *(uint64_t*)((char*)this + 0x60) = 0;
    BSFixedStringCS_ctor((char*)this + 0x68);
    BGSLocalizedString_ctor((char*)this + 0x70);
    *(uint64_t*)((char*)this + 0x48) = 0;
    *(unsigned int*)((char*)this + 0x78) = 0;
    *(uint64_t*)((char*)this + 0x50) = 0;
    *(unsigned char*)((char*)this + 0x1a) = 0x6c;
    *(unsigned int*)((char*)this + 0x7c) = 2;
}
}   // namespace f4m_1404b4df0

// @f4 0x1404b4e80
// BGSMessage::~BGSMessage   bgsmessage.cpp:61
namespace f4m_1404b4e90 {
// BGSMessage (src: RTTI)
struct BGSMessage {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESDescription;
    char unknown38[0x20];
    char member58[8];
    char unknown60[0x08];
    char member68[8];
    char member70[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7BGSMessage@@6B@
extern const void* const DAT_142c90898[];
// src: RTTI vtable ??_7BGSMessage@@6BTESFullName@@@
extern const void* const DAT_142c90af8[];
// src: RTTI vtable ??_7BGSMessage@@6BTESDescription@@@
extern const void* const DAT_142c90b48[];
void TESForm_dtor(void* object);
void BGSMessage_ClearData(void* object);
void BSSimpleList_dtor(void* object);
void BSFixedStringCS_dtor(void* object);

// src: RTTI (destructor of BGSMessage; the scalar deleting destructor in vtable slot 0 calls it)
void BGSMessage_Destructor(BGSMessage* object)
{
    object->vtable = DAT_142c90898;
    object->vtableTESFullName = DAT_142c90af8;
    object->vtableTESDescription = DAT_142c90b48;
    BGSMessage_ClearData(object);
    BSFixedStringCS_dtor(object->member70);
    BSFixedStringCS_dtor(object->member68);
    BSSimpleList_dtor(object->member58);
    object->vtableTESDescription = DAT_142c4bf38;
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = DAT_142c4bf38;
    TESForm_dtor(object);
}
}   // namespace f4m_1404b4e90

// @f4 0x1404b4f00
// BGSMessage::Load   bgsmessage.cpp:127
namespace f4m_1404b4f10 {
// src: RTTI (BGSMessage). Loads a message record from the plugin file:
// reads every chunk, including the list of buttons with their conditions.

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

class MessageFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class MessageFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class MessageDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

struct MessageButton
{
    uint64_t text;               // +0x00
    uint64_t conditions;         // +0x08
};

class BGSMessage : public MessageFormPart, public MessageFullName, public MessageDescription
{
public:
    bool BGSMessage_Load(TESFile* file);

    uint64_t icon;               // +0x48  INAM
    uint64_t quest;              // +0x50  QNAM
    uint64_t unk58[2];
    uint64_t shortName;          // +0x68  SNAM
    uint64_t swfFile;            // +0x70  NNAM
    uint32_t flags;              // +0x78  DNAM
    uint32_t displayTime;        // +0x7c  TNAM
};

void    TESForm_LoadForm(BGSMessage* form, TESFile* file);
void    TESForm_SetInitialized(BGSMessage* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    TESDescription_LoadDescriptionData(MessageDescription* description, TESFile* file);
void    TESForm_LoadVMData(BGSMessage* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSLocalizedString_LoadChunk(void* text, TESFile* file);
void    TESFullName_LoadFullNameChunk(MessageFullName* fullName, TESFile* file);
void    TESCondition_Load(uint64_t* conditions, TESFile* file);
void    BSFixedStringCS_op_shift_left(uint64_t* text, const char* value);
void    MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void    BGSLocalizedString_ctor(void* text);
void    TESCondition_ctor(uint64_t* conditions);
void    BGSMessage_AddButton(BGSMessage* form, MessageButton* button);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(BGSMessage* form, TESFile* file);
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

bool BGSMessage::BGSMessage_Load(TESFile* file)
{
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    MessageButton* button = 0;
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        {
            switch (chunk) {
            case 'DIDE':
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
            case 'DAMV':
                TESForm_LoadVMData(this, file);
                break;
            case 'CSED':
                TESDescription_LoadDescriptionData(static_cast<MessageDescription*>(this), file);
                break;
            case 'ADTC':
                if (button)
                    TESCondition_Load(&button->conditions, file);
                break;
            case 'DNBO':
                LoadBounds(file);
                break;
            case 'LLUF':
                TESFullName_LoadFullNameChunk(static_cast<MessageFullName*>(this), file);
                break;
            case 'MAND':
                TESFile_GetChunkData(file, &flags, 4);
                break;
            case 'MANI':
                {
                    uint32_t value = 0;
                    TESFile_GetChunkData(file, &value, 4);
                    icon = value;
                }
                break;
            case 'MANT':
                TESFile_GetChunkData(file, &displayTime, 4);
                break;
            case 'MANS':
                {
                    char text[0x104];
                    TESFile_GetChunkData(file, text, 0x104);
                    BSFixedStringCS_op_shift_left(&shortName, text);
                }
                break;
            case 'MANQ':
                {
                    uint32_t value = 0;
                    TESFile_GetChunkData(file, &value, 4);
                    quest = value;
                }
                break;
            case 'MANN':
                BGSLocalizedString_LoadChunk(&swfFile, file);
                break;
            case 'NRTP':
                LoadPattern(file);
                break;
            case 'TXTI':
                {
                    ContextSave context(0x57);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MessageButton* created = (MessageButton*)DAT_1438cc980.Allocate(0x10, 0, false);
                    if (created) {
                        BGSLocalizedString_ctor(&created->text);
                        TESCondition_ctor(&created->conditions);
                    } else {
                        created = 0;
                    }
                    button = created;
                    BGSLocalizedString_LoadChunk(button, file);
                    BGSMessage_AddButton(this, button);
                    context.Restore();
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        Template_Items_Load(objectTemplate, file);
                }
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, file);
                break;
            }
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_1404b4f10

// @f4 0x1404b5300
// BGSMessage::InitItemImpl   bgsmessage.cpp:85
namespace f4m_1404b5310 {
// src: checked FO4 form resolution reference. BGSMenuIcon/TESQuest bindings recovered from target RTTI; embedded list and component offsets independently reconstructed.
class TESForm{public:virtual ~TESForm();unsigned field8,fieldc,flags,field14;void* TESForm_GetFile(int);void TESForm_SetInitialized(bool);bool IsDeleted()const{return (flags>>3)&1;}};class BGSMenuIcon:public TESForm{};class TESQuest:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);void TESForm_AddCompileIndex(unsigned&,void*);
struct Part{void* value;void TESCondition_InitItem(TESForm*);};struct Element{void* field0;Part component;};struct Node{Element* value;Node* next;};
struct Object:TESForm{void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;BGSMenuIcon* icon;TESQuest* quest;Node list;void BGSMessage_InitItemImpl();};
void Object::BGSMessage_InitItemImpl(){if(IsDeleted())return;unsigned id=(unsigned)(size_t)icon;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));icon=dynamic_cast<BGSMenuIcon*>(TESForm_GetFormByNumericID(id));}id=(unsigned)(size_t)quest;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));quest=dynamic_cast<TESQuest*>(TESForm_GetFormByNumericID(id));}Node* n=&list;while(n){if(!n->next&&!n->value)break;Element* value=n->value;n=n->next;value->component.TESCondition_InitItem(this);}TESForm_SetInitialized(true);}
}   // namespace f4m_1404b5310

// @f4 0x1404b5400
// BGSMessage::ClearData   bgsmessage.cpp:76
namespace f4m_1404b5410 {
// Static empty string BSFixedStringCS::QEmptyString returns, its initialization guard,
// and the empty string literal both it and ClearData pass as the source.
extern unsigned char DAT_1458d0680[];
extern unsigned int DAT_1458d0688;
extern const char DAT_142c4bb83[]; // ""

// BGSMessage // src: PDB 1.10.155 (class layout; RTTI: BGSMessage, vtable slot 8)
class BGSMessage
{
public:
    unsigned char baseComponents[0x48]; // TESForm, TESFullName and TESDescription data
    void* pIcon;                        // BGSMenuIcon* // src: PDB 1.10.155
    void* pOwnerQuest;                  // TESQuest* // src: PDB 1.10.155
    void* buttonList[2];                // BSSimpleList<MESSAGEBOX_BUTTON *> // src: PDB 1.10.155
    unsigned char swfFile[8];           // BSFixedStringCS SWFFile // src: PDB 1.10.155
    unsigned char shortName[8];         // BGSLocalizedString ShortName // src: PDB 1.10.155

    void ClearData();
};

void BGSMessage_ClearButtonList(BGSMessage* message);                // BGSMessage::ClearButtonList // src: PDB 1.10.155
void BSFixedStringCS_ctor_2(void* emptyString, const char* src); // BSFixedStringCS::BSFixedStringCS // src: PDB 1.10.155
void BSFixedStringCS_op_assign(void* self, const void* other);      // BSFixedStringCS::operator= // src: PDB 1.10.155
void BGSLocalizedString_SetString(void* self, const char* src);        // BGSLocalizedString::SetString // src: PDB 1.10.155
void atexit_f(void (*callback)());                 // atexit // src: PDB 1.10.155
void QEmptyString_2_destroy_empty();                                   // dynamic atexit destructor of the static empty string // src: PDB 1.10.155

// Releases everything the message holds: the icon, the buttons, the SWF file name and the short name. // src: PDB 1.10.155
void BGSMessage::ClearData()
{
    pIcon = nullptr;
    BGSMessage_ClearButtonList(this);

    // Build the static empty string once; BSFixedStringCS::QEmptyString hands it out.
    if ((DAT_1458d0688 & 1) == 0)
    {
        DAT_1458d0688 |= 1;
        BSFixedStringCS_ctor_2(DAT_1458d0680, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSFixedStringCS_op_assign(swfFile, DAT_1458d0680);
    BGSLocalizedString_SetString(shortName, DAT_142c4bb83);
}
}   // namespace f4m_1404b5410

// @f4 0x1404b5480
// BGSMessage::InitializeData   bgsmessage.cpp:67
namespace f4m_1404b5490 {
// Sets a message form's data to its defaults: no icon, no owner quest, no flags, display time 2.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSMenuIcon;
class TESQuest;

// src: RTTI (BGSMessage)
class BGSMessage
{
public:
    void BGSMessage_InitializeData();

    unsigned char unknown000[0x48];
    BGSMenuIcon* icon;
    TESQuest* ownerQuest;
    unsigned char unknown058[0x20];
    uint32_t flags;
    uint32_t displayTime;
};

void BGSMessage::BGSMessage_InitializeData()
{
    icon = 0;
    flags = 0;
    ownerQuest = 0;
    displayTime = 2;
}
}   // namespace f4m_1404b5490

// @f4 0x1404b54a0
// BGSMessage::ClearButtonList   bgsmessage.cpp:211
namespace f4m_1404b54b0 {
extern "C" void BSSimpleList_RemoveAll(void* self, void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1404b54b0 {
    uint8_t unk00[0x58];
    void* unk58;
    void* unk60;
};

extern "C" void BGSMessage_ClearButtonList(Cls_1404b54b0* self)
{
    for (;;) {
        void* rbx = self->unk60;
        if (rbx == nullptr && self->unk58 == nullptr) {
            break;
        }
        void* rsi = self->unk58;
        if (rbx != nullptr) {
            void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8);
            self->unk60 = rax;
            void* rax2 = *reinterpret_cast<void**>(rbx);
            self->unk58 = rax2;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
            BSSimpleList_RemoveAll(rbx, nullptr, nullptr);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        } else {
            self->unk58 = nullptr;
        }
        if (rsi != nullptr) {
            TESCondition_dtor(reinterpret_cast<uint8_t*>(rsi) + 8);
            BSFixedStringCS_dtor(rsi);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rsi, false);
        }
    }
}
}   // namespace f4m_1404b54b0

// @f4 0x1404b55a0
// BGSMessage::AddButton   bgsmessage.cpp:224
namespace f4m_1404b55b0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct List{void* item;List* next;List(void* value):item(value),next(0){}static void* operator new(size_t size) throw(){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);return DAT_1438cc980.Allocate(size,0,false);}};
struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;List head;void BGSMessage_AddButton(void*);};void Owner::BGSMessage_AddButton(void* item){if(!item)return;List* node=&head;while(node->next)node=node->next;if(node->item)node->next=new List(item);else node->item=item;}
}   // namespace f4m_1404b55b0

// @f4 0x1404b5660
// BGSMessage::InsertButtonAfter   bgsmessage.cpp:238
namespace f4m_1404b5670 {
extern char DAT_1438cc980[];            // the memory manager's storage
extern unsigned int DAT_1438cce00;      // its init fence

// src: PC_PDB_2019 0x1404b5670 (MemoryManager::Allocate, MemoryManager::UpdateInitState)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct MESSAGEBOX_BUTTON;

typedef BSSimpleList<MESSAGEBOX_BUTTON*> ButtonNode;

static __forceinline ButtonNode* NewButtonNode(MESSAGEBOX_BUTTON* const& arItem)
{
    ButtonNode* pNode = static_cast<ButtonNode*>(MemoryManager::GetSingleton().Allocate(sizeof(ButtonNode), 0, false));
    if (pNode) {
        pNode->m_item = arItem;
        pNode->m_pkNext = 0;
        return pNode;
    }
    return 0;
}

static __forceinline void AddButtonHead(ButtonNode* apList, MESSAGEBOX_BUTTON* apItem)
{
    if (apList->m_item) {
        ButtonNode* pNode = NewButtonNode(apList->m_item);
        pNode->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNode;
        apList->m_item = apItem;
    } else {
        apList->m_item = apItem;
    }
}

// src: PC_PDB_2019 (class layout: TESForm 0x20 bytes, TESFullName 0x10, TESDescription 0x18)
class BGSMessage
{
public:
    void InsertButtonAfter(MESSAGEBOX_BUTTON* apItem, MESSAGEBOX_BUTTON* apAfterItem);

    void* TESFormData[4];
    void* TESFullNameData[2];
    void* TESDescriptionData[3];
    void* pIcon;
    void* pOwnerQuest;
    ButtonNode ButtonList;
};

static __forceinline void AddButtonTail(ButtonNode* apList, MESSAGEBOX_BUTTON* apItem)
{
    ButtonNode* pLast = apList;
    while (pLast->m_pkNext) {
        pLast = pLast->m_pkNext;
    }
    if (pLast->m_item) {
        pLast->m_pkNext = NewButtonNode(apItem);
    } else {
        pLast->m_item = apItem;
    }
}

// src: PC_PDB_2019 0x1404b5670
void BGSMessage::InsertButtonAfter(MESSAGEBOX_BUTTON* apItem, MESSAGEBOX_BUTTON* apAfterItem)
{
    if (!apItem) {
        return;
    }
    if (!apAfterItem) {
        AddButtonHead(&ButtonList, apItem);
        return;
    }

    bool bInserted = false;
    for (ButtonNode* pNode = &ButtonList; pNode; pNode = pNode->m_pkNext) {
        ButtonNode* pNext = pNode->m_pkNext;
        if (!pNext && !pNode->m_item) {
            break;
        }
        if (bInserted) {
            return;
        }
        if (pNode->m_item == apAfterItem) {
            bInserted = true;
            if (pNext) {
                AddButtonHead(pNext, apItem);
            } else {
                AddButtonTail(pNode, apItem);
            }
        }
    }

    if (!bInserted) {
        AddButtonHead(&ButtonList, apItem);
    }
}
}   // namespace f4m_1404b5670

// @f4 0x1404b58e0
// BGSMessage::RemoveButton   bgsmessage.cpp:279
namespace f4m_1404b58f0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__declspec(noalias) void BSSimpleList_Remove(__int64, void* __restrict, int, int);
void TESCondition_dtor(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSFixedStringCS_dtor(__int64);

void BGSMessage_RemoveButton(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1048;
    __int64 v1049;
    __int64 v1063;
    unsigned int v1064;
    __int64 v1065;
    v1002 = (__int64)((__int64)(a1));
    v1003 = (__int64)((__int64)&a1);
    v1004 = (__int64)((__int64)(a0) + (__int64)88);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (unsigned int)((unsigned int)0);
    BSSimpleList_Remove((__int64)(v1004), (void*)((__int64)(v1003)), (int)((int)(v1006)), (int)((int)(v1005)));
    if (v1002 != (__int64)0) {
        v1020 = (__int64)(v1002 + (__int64)8);
        TESCondition_dtor((__int64)(v1020));
        v1034 = (__int64)(v1002);
        BSFixedStringCS_dtor((__int64)(v1034));
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1048 = (__int64)((__int64)DAT_1438cce00);
            v1049 = (__int64)((__int64)DAT_1438cc980);
            MemoryManager_UpdateInitState((__int64)(v1049), (__int64)(v1048));
        }
        v1063 = (__int64)((__int64)DAT_1438cc980);
        v1064 = (unsigned int)((unsigned int)0);
        v1065 = (__int64)(v1002);
        MemoryManager_Deallocate((__int64)(v1063), (__int64)(v1065), (int)((int)(v1064)));
        return;
    }
    return;
}
}   // namespace f4m_1404b58f0

// @f4 0x1404b5ce0
// BGSMessage::IsValidMessageText   bgsmessage.cpp:333
namespace f4m_1404b5cf0 {
extern "C" __declspec(dllimport) int isdigit(int c);

// src: PC_PDB_2019 0x1404b5cf0
bool BGSMessage_IsValidMessageText(const char* apText)
{
    uint32_t count = 0;
    const char* text = apText;
    bool valid = true;
    uint32_t state = 0;
    int8_t ch;

loopTop:
    if (text == 0)
        goto endCheck;
    ch = (int8_t)*text;
    if (ch == 0)
        goto endCheck;

    if (state == 0)
    {
        if (ch == '%')
            state = 1;
        goto increment;
    }
    if (state == 1)
    {
        if (ch == '%')
        {
            state = 0;
            goto increment;
        }
        switch (ch)
        {
        case ' ':
        case '#':
        case '+':
        case '-':
        case '0':
            goto increment;
        }
        state = 2;
    }
    if (state == 2)
    {
        if (isdigit(ch) != 0)
            goto increment;
        if (ch == '.')
        {
            state = 3;
            goto increment;
        }
        if (ch == '*')
        {
            valid = false;
            goto increment;
        }
        state = 5;
    }
    if (!valid)
        goto increment;
    if ((uint32_t)(state - 3) <= 1)
    {
        if (isdigit(ch) != 0)
        {
            state = 4;
            goto increment;
        }
        if (ch == '*')
        {
            valid = false;
            goto increment;
        }
        if (state == 3)
        {
            valid = false;
            goto increment;
        }
    }
    else
    {
        if (state != 5)
            goto increment;
    }
    valid = (ch == 'f');
    state = 0;
    ++count;

increment:
    ++text;
    if (valid)
        goto loopTop;
    return false;

endCheck:
    if (!valid)
        goto falseReturn;
    if (state != 0)
        goto falseReturn;
    if (count > 10)
        goto falseReturn;
    goto trueReturn;
falseReturn:
    return false;
trueReturn:
    return true;
}
}   // namespace f4m_1404b5cf0

// @f4 0x1404b5e20
// <lambda_8117d819b543ad270e631b45c0138a4a>::operator()   bgsbasealias.h:166
namespace f4m_1404b5e30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_8117d819_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1404b5e30

// @f4 0x1404b5e50
// <lambda_8117d819b543ad270e631b45c0138a4a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1404b5e60 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_8117d819(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1404b5e60

// @f4 0x1404b5ed0
// TESForm::InitItemTT<BGSMenuIcon,TESForm::DefaultFormIDResolver<BGSMenuIcon> >   tesform.h:1165
namespace f4m_1404b5ee0 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSMenuIcon : public TESForm
{
public:
    virtual ~BGSMenuIcon();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT(BGSMenuIcon** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSMenuIcon*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1404b5ee0

// @f4 0x1404b5f80
// ConcreteFormFactory<BGSMessage,108>::ConcreteFormFactory<BGSMessage,108>   tesform.h:206
namespace f4m_1404b5f90 {
class TESForm;
class BGSMessage;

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
ConcreteFormFactory<BGSMessage, 108>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(108, this);
}
}   // namespace f4m_1404b5f90

// @f4 0x1404b5ff0
// MESSAGEBOX_BUTTON::MESSAGEBOX_BUTTON   bgsmessage.h:51
namespace f4m_1404b6000 {
// MESSAGEBOX_BUTTON_ctor: runs BGSLocalizedString_ctor on itself and TESCondition_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_1404b6000 {
    uint64_t unk00;  // 00

    void TESCondition_ctor();
};

struct Object_1404b6000 {
    uint64_t unk00;  // 00
    Part_1404b6000 part;  // 08

    void BGSLocalizedString_ctor();
    Object_1404b6000* MESSAGEBOX_BUTTON_ctor();
};

Object_1404b6000* Object_1404b6000::MESSAGEBOX_BUTTON_ctor()
{
    BGSLocalizedString_ctor();
    part.TESCondition_ctor();
    return this;
}
}   // namespace f4m_1404b6000

// @f4 0x1404b6010
// BSSimpleList<MESSAGEBOX_BUTTON *>::~BSSimpleList<MESSAGEBOX_BUTTON *>   bssimplelist.inl:40
namespace f4m_1404b6020 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1404b6020

// @f4 0x1404b60b0
// ConcreteFormFactory<BGSMessage,108>::~ConcreteFormFactory<BGSMessage,108>   tesform.h:207
namespace f4m_1404b60c0 {
class TESForm;
class BGSMessage;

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
ConcreteFormFactory<BGSMessage, 108>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(108);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404b60c0

// @f4 0x1404b6110
// MESSAGEBOX_BUTTON::~MESSAGEBOX_BUTTON
namespace f4m_1404b6120 {
struct FixedString1404b6120 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedStringCS_dtor(FixedString1404b6120* string);
// Destructor of the member at +8.
void TESCondition_dtor(void* member);

// A named entry: the name, then its data.
struct NamedEntry1404b6120 {
    FixedString1404b6120 name;  // 00
    char data[8];               // 08

    void MESSAGEBOX_BUTTON_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry1404b6120::MESSAGEBOX_BUTTON_dtor()
{
    TESCondition_dtor(data);
    BSFixedStringCS_dtor(&name);
}
}   // namespace f4m_1404b6120

// @f4 0x1404b6130
// TESForm::DefaultFormIDResolver<BGSMenuIcon>::operator()   tesform.h:1147
namespace f4m_1404b6140 {
// src: RTTI
class BGSMenuIcon : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMenuIcon.
BGSMenuIcon* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMenuIcon*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1404b6140

// @f4 0x1404b6180
// BSSimpleList<MESSAGEBOX_BUTTON *>::`scalar deleting destructor'
namespace f4m_1404b6190 {
typedef struct BSSimpleList_MESSAGEBOX_BUTTON BSSimpleList_MESSAGEBOX_BUTTON;

void BSSimpleList_RemoveAll(BSSimpleList_MESSAGEBOX_BUTTON *thisPtr, int64_t arg2, int64_t arg3);
void MemoryManager_UpdateInitState(unsigned char *initFlag, unsigned int *fence);
void MemoryManager_Deallocate(unsigned char *cbuffer, void *ptr, int64_t isVirtual);

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

BSSimpleList_MESSAGEBOX_BUTTON * BSSimpleList_scalar_deleting_destructor(BSSimpleList_MESSAGEBOX_BUTTON *thisPtr, int shouldDeallocate)
{
	BSSimpleList_RemoveAll(thisPtr, 0, 0);
	if (shouldDeallocate & 1)
	{
		if (DAT_1438cce00 != 2)
		{
			MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		}
		MemoryManager_Deallocate(DAT_1438cc980, thisPtr, 0);
	}
	return thisPtr;
}
}   // namespace f4m_1404b6190

// @f4 0x1404b61e0
// ConcreteFormFactory<BGSMessage,108>::`scalar deleting destructor'
namespace f4m_1404b61f0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMessage (form type 0x6c).
struct BGSMessageFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c90ba8; // ConcreteFormFactory<BGSMessage, 108> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMessageFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMessage,108> (scalar deleting destructor)
BGSMessageFormFactory* BGSMessageFormFactory_DeletingDestructor(BGSMessageFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c90ba8;
    IFormFactory_UnregisterFormFactory(0x6c);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404b61f0

// @f4 0x1404b6250
// ConcreteObjectFormFactory<BGSMessage,108,62,4>::`scalar deleting destructor'
namespace f4m_1404b6260 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c90ba8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMessage(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c90ba8;
    IFormFactory_UnregisterFormFactory(108);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b6260

// @f4 0x1404b62c0
// BGSMessage::`scalar deleting destructor'
namespace f4m_1404b62d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMessage_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSMessage_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b62d0

// @f4 0x1404b6320
// MESSAGEBOX_BUTTON::`scalar deleting destructor'
namespace f4m_1404b6330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TESCondition_dtor(void*, int);
void BSFixedStringCS_dtor(void*);

void* MESSAGEBOX_BUTTON_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESCondition_dtor((char*)apArg1 + 8, apArg2);
    BSFixedStringCS_dtor(apArg1);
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
}   // namespace f4m_1404b6330

// @f4 0x1404b6390
// BSSimpleList<MESSAGEBOX_BUTTON *>::AddHead   bssimplelist.inl:93
namespace f4m_1404b63a0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1404b63a0

// @f4 0x1404b6430
// BSSimpleList<MESSAGEBOX_BUTTON *>::AddTail   bssimplelist.inl:237
namespace f4m_1404b6440 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404b6440 {
    explicit ListNode1404b6440(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404b6440* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode1404b6440* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404b6440::BSSimpleList_AddTail(void* const& value, ListNode1404b6440* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404b6440* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode1404b6440), 0, false);
        node->next = memory ? new (memory) ListNode1404b6440(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404b6440

// @f4 0x1404b6500
// ConcreteFormFactory<BGSMessage,108>::Create   tesform.h:210
namespace f4m_1404b6510 {
class MemoryManager;
class BGSMessage;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMessage* BGSMessage_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMessage, static_cast<ENUM_FORM_ID>(108)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMessage* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMessage* ConcreteFormFactory<BGSMessage, static_cast<ENUM_FORM_ID>(108)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x80;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSMessage_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404b6510

// @f4 0x1404b6560
// ConcreteFormFactory<BGSMessage,108>::GetFormID   tesform.h:219
namespace f4m_1404b6570 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMessage factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMessageFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6c);
}
}   // namespace f4m_1404b6570

// @f4 0x1404b6570
// ConcreteFormFactory<BGSMessage,108>::GetFormName   tesform.h:215
namespace f4m_1404b6580 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b6580

// @f4 0x1404b6580
// BSSimpleList<MESSAGEBOX_BUTTON *>::GetItem   bssimplelist.inl:80
namespace f4m_1404b6590 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_1404b6590

// @f4 0x1404b6590
// BSSimpleList<MESSAGEBOX_BUTTON *>::GetNext   bssimplelist.inl:86
namespace f4m_1404b65a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b65a0

// @f4 0x1404b65a0
// ConcreteObjectFormFactory<BGSMessage,108,62,4>::GetObjectCategory   tesform.h:235
namespace f4m_1404b65b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMessage factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMessageFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404b65b0

// @f4 0x1404b65b0
// ConcreteObjectFormFactory<BGSMessage,108,62,4>::GetObjectName   tesform.h:233
namespace f4m_1404b65c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b65c0

// @f4 0x1404b65c0
// ConcreteObjectFormFactory<BGSMessage,108,62,4>::GetObjectType   tesform.h:234
namespace f4m_1404b65d0 {
class BGSMessage;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMessage, 108, 62, 4> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 62;
}
}   // namespace f4m_1404b65d0

// @f4 0x1404b65d0
// BSSimpleList<MESSAGEBOX_BUTTON *>::IsEmpty   bssimplelist.inl:46
namespace f4m_1404b65e0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool BSSimpleList_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_1404b65e0

// @f4 0x1404b65f0
// BSStringT<char,-1,DynamicMemoryManagementPol>::QByteLengthWithNull   bsstring.h:509
namespace f4m_1404b6600 {
class DynamicMemoryManagementPol {
};

template <class T, int N, class Alloc>
class BSStringT {
public:
    size_t QByteLengthWithNull() const;
private:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PC_PDB_2019 0x1404b6600
size_t BSStringT<char, -1, DynamicMemoryManagementPol>::QByteLengthWithNull() const
{
    unsigned int len;
    if (sLen == 0xffff) {
        size_t n = (size_t)-1;
        do { ++n; } while (pString[n] != 0);
        len = (unsigned int)n;
    } else {
        len = sLen;
    }
    return (size_t)len + 1;
}
}   // namespace f4m_1404b6600

// @f4 0x1404b6620
// BGSMessage::QOwnerQuest   bgsmessage.h:98
namespace f4m_1404b6630 {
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
    void* unk50;
};

void* BGSMessage_QOwnerQuest(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1404b6630

// @f4 0x1404b6630
// BSSimpleList<MESSAGEBOX_BUTTON *>::Remove   bssimplelist.inl:125
namespace f4m_1404b6640 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1404b6640

// @f4 0x1404b6760
// BSSimpleList<MESSAGEBOX_BUTTON *>::RemoveAll   bssimplelist.inl:19
namespace f4m_1404b6770 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1404b6770

// @f4 0x1404b6830
// BSSimpleList<MESSAGEBOX_BUTTON *>::RemoveHead   bssimplelist.inl:190
namespace f4m_1404b6840 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void BSSimpleList_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_RemoveAll(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1404b6840

// @f4 0x1429cff90
// `anonymous namespace'::`dynamic initializer for 'sMessageFactory''   bgsmessage.cpp:48
namespace f4m_1429cffa0 {
extern void* sMessageFactory_f;
extern void* DAT_142c90bf8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sMessageFactory();
int atexit_f(void (*apFunc)());

void init_sMessageFactory()
{
	IFormFactory_RegisterFormFactory(0x6c, &sMessageFactory_f);
	sMessageFactory_f = DAT_142c90bf8;
	atexit_f(destroy_sMessageFactory);
}
}   // namespace f4m_1429cffa0
