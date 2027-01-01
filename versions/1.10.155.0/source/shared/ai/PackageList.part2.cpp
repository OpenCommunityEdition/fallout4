#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140725390
// PackageList::PackageList   packagelist.cpp:59
namespace f4m_1407253a0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* PackageList_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_1407253a0

// @f4 0x1407253b0
// PackageList::~PackageList   packagelist.cpp:67
namespace f4m_1407253c0 {
void PackageList_FreePackageList(void*);
void BSSimpleList_dtor(void*);

void PackageList_dtor(void* apArg1)
{
    PackageList_FreePackageList(apArg1);
    BSSimpleList_dtor(apArg1);
}
}   // namespace f4m_1407253c0

// @f4 0x1407253e0
// PackageList::HasPackage   packagelist.cpp:85
namespace f4m_1407253f0 {
struct Node
{
    uint64_t value;
    Node* next;
};

bool PackageList_HasPackage(Node* node, uint64_t value)
{
    while (node != NULL && node->value != value)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_1407253f0

// @f4 0x140725400
// PackageList::AddPackage   packagelist.cpp:96
namespace f4m_140725410 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Node{void* item;Node* next;Node(void* p):item(p),next(0){}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}void PackageList_AddPackage(void*);};
void Node::PackageList_AddPackage(void* value){if(!value)return;Node* last=this;while(last->next)last=last->next;if(last->item)last->next=new Node(value);else last->item=value;}
}   // namespace f4m_140725410

// @f4 0x1407254c0
// PackageList::MovePackage   packagelist.cpp:107
namespace f4m_1407254d0 {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESPackage;
typedef BSSimpleList<TESPackage*> PackageNode;

void BSSimpleList_AddTail(PackageNode* apList, TESPackage* const& arItem, void* apfnCreate, void* apData);   // BSSimpleList::AddTail
void BSSimpleList_Remove(PackageNode* apList, TESPackage* const& arItem, void* apfnDelete, void* apData);   // BSSimpleList::Remove
void BSSimpleList_RemoveHead(PackageNode* apList, void* apfnDelete, void* apData);                             // BSSimpleList::RemoveHead

// The node constructor, inlined.  src: reasoned name
template <class T>
__forceinline BSSimpleList<T>* Construct(BSSimpleList<T>* apNode, const T& arItem)
{
    apNode->m_item = arItem;
    apNode->m_pkNext = 0;
    return apNode;
}

// BSSimpleList::AddHead, inlined: puts an item in front of the list's first item.  src: reasoned name
template <class T>
__forceinline void AddHead(BSSimpleList<T>* apList, T arItem)
{
    if (arItem) {
        if (apList->m_item) {
            void* pMemory = GetMemoryManager().Allocate(sizeof(BSSimpleList<T>), 0, false);
            BSSimpleList<T>* pNode = pMemory ? Construct((BSSimpleList<T>*)pMemory, apList->m_item) : 0;
            pNode->m_pkNext = apList->m_pkNext;
            apList->m_pkNext = pNode;
            apList->m_item = arItem;
        } else {
            apList->m_item = arItem;
        }
    }
}

// src: PC_PDB_2019
class PackageList {
public:
    bool MovePackage(TESPackage* apPack, bool abDown);

    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x1407254d0
bool PackageList::MovePackage(TESPackage* apPack, bool abDown)
{
    PackageNode* pPrev = 0;
    PackageNode* pNext = 0;
    PackageNode* pNode = &listPackages;
    while (pNode) {
        pNext = pNode->m_pkNext;
        if (!pNext && !pNode->m_item) break;
        if (pNode->m_item == apPack) break;
        pPrev = pNode;
        pNode = pNext;
    }
    if (!pNode) return false;

    if (abDown) {
        if (!pNext) return false;
        PackageNode* pAfter = pNext->m_pkNext;
        if (pAfter) AddHead(pAfter, apPack);
        else BSSimpleList_AddTail(pNext, apPack, 0, 0);
        if (pPrev) BSSimpleList_Remove(pPrev, apPack, 0, 0);
        else BSSimpleList_RemoveHead(pNode, 0, 0);
        return true;
    }

    if (!pPrev) return false;
    AddHead(pPrev, apPack);
    BSSimpleList_Remove(pPrev->m_pkNext, apPack, 0, 0);
    return true;
}
}   // namespace f4m_1407254d0

// @f4 0x1407256c0
// PackageList::InsertPackageAt   packagelist.cpp:173
namespace f4m_1407256d0 {
class TESPackage;
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  void *MemoryManager_Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

struct PackageNode {
  TESPackage *value;
  PackageNode *next;
  PackageNode(TESPackage *package) : value(package), next(0) {}
  void BSSimpleList_AddTail(TESPackage *const &, void *, void *);
  void BSSimpleList_Remove(TESPackage *const &, void *, void *);
};
struct PackageList : PackageNode {
  void InsertPackageAt(TESPackage *, TESPackage *, bool);
};
// src: PDB, package-list insertion relative to an existing package.
void PackageList::InsertPackageAt(TESPackage *package, TESPackage *anchor,
                                  bool after) {
  if (package && package != anchor) {
    TESPackage *const inserted = package;
    TESPackage *removed = package;
    BSSimpleList_Remove(removed, 0, 0);
    if (!anchor) {
      if (after)
        BSSimpleList_AddTail(package, 0, 0);
      else {
        PackageNode *head = this;
        if (head->value) {
          if (DAT_1438cce00 != 2)
            DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
          void *storage =
              DAT_1438cc980.MemoryManager_Allocate(sizeof(PackageNode), 0, false);
          PackageNode *old = new (storage) PackageNode(head->value);
          old->next = head->next;
          head->next = old;
        }
        head->value = inserted;
      }
    } else {
      PackageNode *found = 0;
      for (PackageNode *node = this; node && node->value && !found;
           node = node->next)
        if (node->value == anchor)
          found = node;
      if (found) {
        if (after) {
          if (found->next) {
            PackageNode *head = found->next;
            if (head->value) {
              if (DAT_1438cce00 != 2)
                DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
              void *storage =
                  DAT_1438cc980.MemoryManager_Allocate(sizeof(PackageNode), 0, false);
              PackageNode *old = new (storage) PackageNode(head->value);
              old->next = head->next;
              head->next = old;
            }
            head->value = inserted;
          } else
            found->BSSimpleList_AddTail(package, 0, 0);
        } else {
          {
            PackageNode *head = found;
            if (head->value) {
              if (DAT_1438cce00 != 2)
                DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
              void *storage =
                  DAT_1438cc980.MemoryManager_Allocate(sizeof(PackageNode), 0, false);
              PackageNode *old = new (storage) PackageNode(head->value);
              old->next = head->next;
              head->next = old;
            }
            head->value = inserted;
          }
        }
      }
    }
  }
}
}   // namespace f4m_1407256d0

// @f4 0x140725910
// PackageList::RemovePackage   packagelist.cpp:224
namespace f4m_140725920 {
struct Object;
struct Arg;
void BSSimpleList_Remove(Object* object, Arg** arg, void* first, void* second);

// Forwards the argument by address with no extras.
void PackageList_RemovePackage(Object* object, Arg* arg)
{
    BSSimpleList_Remove(object, &arg, 0, 0);
}
}   // namespace f4m_140725920

// @f4 0x140725940
// PackageList::FreePackageList   packagelist.cpp:76
namespace f4m_140725950 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);

struct ListNode {
    ListNode* head;
    ListNode* next;
};

void BSSimpleList_RemoveAll(ListNode* list, void* callback, void* context);

static inline void HeapFree(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

void PackageList_FreePackageList(ListNode* list)
{
    if (list->next) {
        ListNode* rest;
        do {
            ListNode* first = list->next;
            rest = first->next;
            first->next = 0;
            ListNode* dead = list->next;
            if (dead) {
                BSSimpleList_RemoveAll(dead, 0, 0);
                HeapFree(dead);
            }
            list->next = rest;
        } while (rest);
    }
    list->head = 0;
}
}   // namespace f4m_140725950

// @f4 0x1407259f0
// PackageList::InitItem   packagelist.cpp:378
namespace f4m_140725a00 {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESFile;

// src: PC_PDB_2019 (layout); virtual functions: modding community
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019
class TESForm : public BaseFormComponent {
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019
class TESPackage : public TESForm {
};

class DynamicMemoryManagementPol;

// src: modding community
template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // The inlined destructor.
    void Free()
    {
        if (pString) {
            GetMemoryManager().Deallocate(pString, false);
            pString = 0;
        }
    }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSSimpleList<TESPackage*> PackageNode;

void BSSimpleList_RemoveAll(PackageNode* apList, void* apfnDelete, void* apData);   // BSSimpleList::RemoveAll

// Deletes a node taken out of a list (BSSimpleList destructor and operator delete, inlined).  src: reasoned name
__forceinline void DeleteNode(PackageNode* apNode)
{
    apNode->m_pkNext = 0;
    BSSimpleList_RemoveAll(apNode, 0, 0);
    GetMemoryManager().Deallocate(apNode, false);
}

// BSSimpleList::RemoveHead, inlined.  src: reasoned name
__forceinline void RemoveHead(PackageNode* apList)
{
    PackageNode* pNext = apList->m_pkNext;
    if (pNext) {
        apList->m_pkNext = pNext->m_pkNext;
        apList->m_item = pNext->m_item;
        DeleteNode(pNext);
    } else {
        apList->m_item = 0;
    }
}

// BSSimpleList::Remove, inlined.  src: reasoned name
__forceinline void Remove(PackageNode* apList, TESPackage* const& arItem)
{
    if (!arItem) return;
    if (!apList->m_pkNext && !apList->m_item) return;
    PackageNode* pNode = apList;
    PackageNode* pPrev = apList;
    for (; pNode; pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem) {
            if (pNode == apList) {
                RemoveHead(apList);
            } else {
                pPrev->m_pkNext = pNode->m_pkNext;
                DeleteNode(pNode);
            }
            return;
        }
        pPrev = pNode;
    }
}

// src: PC_PDB_2019
class PackageList {
public:
    void InitItem(TESForm* apOwner);
    static bool GetIsValidPackage(TESPackage* apPackage, BSStringT<char, -1, DynamicMemoryManagementPol>& arWarning, TESForm* apOwner);

    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x140725a00
void PackageList::InitItem(TESForm* apOwner)
{
    PackageNode* pPrev = 0;
    TESFile* pFile = apOwner ? apOwner->GetFile(-1) : 0;
    PackageNode* pNode = &listPackages;
    while (pNode && !(!pNode->m_pkNext && !pNode->m_item)) {
        uint32_t tempint = (uint32_t)(uintptr_t)pNode->m_item;
        if (apOwner) TESForm::AddCompileIndex(tempint, pFile);
        TESPackage* pPackage = dynamic_cast<TESPackage*>(TESForm::GetFormByNumericID(tempint));
        bool bValid = false;
        char* pWarn = 0;
        BSStringT<char, -1, DynamicMemoryManagementPol> cwarnBuf;
        if (pPackage) { bValid = GetIsValidPackage(pPackage, cwarnBuf, apOwner); pWarn = cwarnBuf.pString; }
        if (bValid) {
            pNode->m_item = pPackage;
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        } else if (pPrev) {
            Remove(pPrev, (TESPackage*)(uintptr_t)tempint);
            pNode = pPrev->m_pkNext;
        } else {
            RemoveHead(pNode);
        }
        if (pWarn) {
            GetMemoryManager().Deallocate(pWarn, false);
            cwarnBuf.pString = 0;
        }
    }
}
}   // namespace f4m_140725a00

// @f4 0x140725c80
// PackageList::Copy   packagelist.cpp:246
namespace f4m_140725c90 {
extern "C" void PackageList_FreePackageList(void* self);
extern "C" void PackageList_AddPackage(void* self, void* item);

struct Node_140725c90 {
    void* unk00;
    Node_140725c90* unk08;
};

extern "C" void PackageList_Copy(void* self, Node_140725c90* node)
{
    PackageList_FreePackageList(self);
    if (node->unk08 != nullptr || node->unk00 != nullptr) {
        do {
            PackageList_AddPackage(self, node->unk00);
            node = node->unk08;
        } while (node != nullptr);
    }
}
}   // namespace f4m_140725c90

// @f4 0x140725cd0
// PackageList::GetIsValidPackage   packagelist.cpp:332
namespace f4m_140725ce0 {
class TESPackage;
class BSString;

// A form's virtual functions up to slot 58 (vtable offset 0x1D0), which gives its editor id.
class PackageCheckFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// A reference's virtual functions up to slot 26 (vtable offset 0xD0), which writes its display name.
class PackageCheckRefVirtuals26 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void GetDisplayName(char* buffer, uint32_t size);  // 26
};

void BSStringT_Set(BSString* text, const char* value, uint32_t unk);   // sets the text
void BSStringT_SPrintF(BSString* text, const char* format, ...);          // formats into the text
void BSStringT_op_add(BSString* text, const char* value);                // appends to the text
uint32_t TESPackage_QInterruptOverrideType(TESPackage* package);                          // the package's type

// A form's id (+0x14).
inline uint32_t PackageCheckFormID(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// src: STRING "Combat override package '%s' (%08X) is invalid" (this check's messages); reasoned name (the real name
// is not known yet).
// Whether a package can be run: a missing package, a template package (procedure type 0x13), a combat override
// package (type 4) or a quest-owned package (+0x70) is not, and the reason is written to the message, followed by
// " on <reference name>" when a reference is given and a final ".".
bool PackageList_GetIsValidPackage(TESPackage* package, BSString* message, PackageCheckRefVirtuals26* ref)
{
    if (!package) {
        BSStringT_Set(message, "Package is null.", 0);
    } else if (reinterpret_cast<const uint8_t*>(package)[0x24] == 0x13) {
        const uint32_t formID = PackageCheckFormID(package);
        BSStringT_SPrintF(message, "Template package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(package)->GetFormEditorID(), formID);
    } else if (TESPackage_QInterruptOverrideType(package) == 4) {
        const uint32_t formID = PackageCheckFormID(package);
        BSStringT_SPrintF(message, "Combat override package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(package)->GetFormEditorID(), formID);
    } else if (*reinterpret_cast<void**>(reinterpret_cast<char*>(package) + 0x70)) {
        const uint32_t formID = PackageCheckFormID(package);
        BSStringT_SPrintF(message, "Quest owned package '%s' (%08X) is invalid",
                      reinterpret_cast<PackageCheckFormVirtuals58*>(package)->GetFormEditorID(), formID);
    } else {
        return true;
    }
    if (ref) {
        char name[512];
        ref->GetDisplayName(name, 0x200);
        BSStringT_op_add(message, " on ");
        BSStringT_op_add(message, name);
    }
    BSStringT_op_add(message, ".");
    return false;
}
}   // namespace f4m_140725ce0

// @f4 0x140725de0
// PackageList::VisitPackages   packagelist.cpp:931
namespace f4m_140725df0 {
class TESPackage;

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class PackageList {
public:
    struct IPackageVisitor {
        virtual BSContainer::ForEachResult Visit(TESPackage* package) = 0;
    };

    void VisitPackages(IPackageVisitor& visitor) const;

private:
    BSSimpleList<TESPackage*> listPackages;
};

// src: PC_PDB_2019 0x140725df0
void PackageList::VisitPackages(IPackageVisitor& visitor) const
{
    const BSSimpleList<TESPackage*>* node = &listPackages;
    TESPackage* package;
    do {
        if (!node || !(package = node->m_item))
            return;
        node = node->m_pkNext;
    } while (visitor.Visit(package) == BSContainer::kContinue);
}
}   // namespace f4m_140725df0

// @f4 0x140725e60
// BSSimpleList<TESPackage *>::~BSSimpleList<TESPackage *>   bssimplelist.inl:40
namespace f4m_140725e70 {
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
}   // namespace f4m_140725e70

// @f4 0x140725f00
// BSSimpleList<TESPackage *>::`scalar deleting destructor'
namespace f4m_140725f10 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140725f10 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140725f10* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls140725f10* Cls140725f10::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140725f10

// @f4 0x140725f60
// BSSimpleList<TESPackage *>::AddHead   bssimplelist.inl:93
namespace f4m_140725f70 {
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
}   // namespace f4m_140725f70

// @f4 0x140726000
// BSSimpleList<TESPackage *>::AddTail   bssimplelist.inl:237
namespace f4m_140726010 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140726010 {
    explicit ListNode140726010(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140726010* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode140726010* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140726010::BSSimpleList_AddTail(void* const& value, ListNode140726010* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140726010* node = this;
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
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode140726010), 0, false);
        node->next = memory ? new (memory) ListNode140726010(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140726010

// @f4 0x140726130
// BSSimpleList<TESPackage *>::Remove   bssimplelist.inl:125
namespace f4m_140726140 {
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
}   // namespace f4m_140726140

// @f4 0x140726260
// BSSimpleList<TESPackage *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140726270 {
// BSSimpleList_RemoveAll: clears a singly linked list of nodes, optionally applying a
// callback to each node before unlinking it.  The default path frees each node.
// src: reasoned name (linked-list clear / destroy helper)

extern "C" {
    void MemoryManager_Deallocate(void*, void*, void*);
    void MemoryManager_UpdateInitState(void*, void*);
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
}

struct ClearListNode {
    void* first;
    ClearListNode* next;
};

void BSSimpleList_RemoveAll(ClearListNode* owner, void (*callback)(ClearListNode*, void*), void* context)
{
    if (owner->next != nullptr) {
        ClearListNode* nextNode;
        do {
            nextNode = owner->next->next;
            owner->next->next = nullptr;
            if (callback) {
                callback(owner->next, context);
            } else if (ClearListNode* node = owner->next) {
                BSSimpleList_RemoveAll(node, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, node, nullptr);
            }
            owner->next = nextNode;
        } while (nextNode);
    }
    owner->first = nullptr;
}
}   // namespace f4m_140726270

// @f4 0x140726330
// BSSimpleList<TESPackage *>::RemoveHead   bssimplelist.inl:190
namespace f4m_140726340 {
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
}   // namespace f4m_140726340
