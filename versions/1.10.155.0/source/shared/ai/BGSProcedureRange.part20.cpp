#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include <string.h>

// @f4 0x14001d750
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTO   bstbtree.h:461
namespace f4m_14001d750 {
class BSFixedString;
extern BSFixedString* BSFixedString_ctor(BSFixedString*);
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& key) { BSFixedString_ctor_2(this, key); }
    ~BSFixedString() { BSFixedString_dtor(this); }
};

struct SettingMapEntry {
    BSFixedString key;
    Setting* value;
    SettingMapEntry() : value(0) {}
};
struct BSTObjectArenaHeapAlloc {};
extern bool BSTBTreePolicy_InsertEntry(void *self, void * apNode, unsigned int & aruiHeightModified, void * arAccum, class BSFixedString const & arKey, class Setting * const & arValue, void * arPreviousValue, bool abRequireUnique);
extern void * BSTObjectArenaHeapAlloc_Allocate(BSTObjectArenaHeapAlloc const *self, unsigned int auiSize);
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, Setting*, SettingMapEntry,
                       BSTObjectArenaHeapAlloc, 128, false> SettingTree;
template <>
class BSTBTreePolicy<BSFixedString, Setting*, SettingMapEntry,
                     BSTObjectArenaHeapAlloc, 128, false> : public BSTObjectArenaHeapAlloc {
    typedef SettingMapEntry Entry;
    struct Node;
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
        void SetFromAccum(unsigned auiIndex, const EntryAccum& arAccum) {
            new (keys + auiIndex) Entry(arAccum.entry);
            children[auiIndex + 1] = arAccum.right;
        }
    };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    Node* NewNode() {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaHeapAlloc_Allocate(this, 128));
            uiAllocatedSize += 4;
        }
        root->children[0] = 0;
        root->size = 0;
        return root;
    }
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const BSFixedString &arKey, Setting* const &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14001d750
bool SettingTree::InsertEntry(Node *&arpNode, const BSFixedString &arKey, Setting* const &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    Node *oldRoot = arpNode;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node* root = NewNode();
        ++root->size;
        root->children[0] = oldRoot;
        root->SetFromAccum(0, accum);
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_14001d750

// @f4 0x1400263f0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::Node::SetFromAccum   bstbtree.h:188
namespace f4m_1400263f0 {
// Stand-in for the engine string type: the function uses its copy constructor.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);

private:
    const char* m_data;
};

// One 16-byte array slot: string + pointer.
struct Slot_1400263f0
{
    BSFixedString name; // +0x00
    void* field08;      // +0x08
};

// Source element: string + two pointers.
struct Element_1400263f0
{
    BSFixedString name; // +0x00
    void* field08;      // +0x08
    void* field10;      // +0x10
};

// Container: 16-byte slots at +0, parallel pointer array at +0x40
// (addressed one past the index, as in the original).
struct Container_1400263f0
{
    Slot_1400263f0 slots[4]; // +0x00..+0x3f
    void* parallel[5];       // +0x40
};

void BSTBTreePolicy_Node_SetFromAccum(Container_1400263f0* self, unsigned int index,
                   const Element_1400263f0* src)
{
    if (&self->slots[index] != 0)
    {
        Slot_1400263f0* slot = &self->slots[index];
        new (&slot->name) BSFixedString(src->name);
        slot->field08 = src->field08;
    }

    self->parallel[index + 1] = src->field10;
}
}   // namespace f4m_1400263f0
