#pragma once
#include "bscore/bstarray.h"
#include "bsdevices/bsinputevent.h"
#include "bssystem/bsfixedstring.h"

class BGSKeyword;
class BSTArrayHeapAllocator;
class ButtonEvent;
class InputEvent;
class MouseMoveEvent;
class NiAVObject;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BuildABot { class ModTreeNode; }

namespace BuildABot {

struct InputHandler : public BSInputEventSingleUser {
    InputHandler();
    virtual ~InputHandler();
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    float fTimeDelta;  // 0x20
    bool bMouseRotation;  // 0x24
};

class ModTreeNode {
public:
    static BuildABot::ModTreeNode * BuildModTree(BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > & arModAndIdxA);
    static bool AddNodesFor3DConnectPoints(BuildABot::ModTreeNode & arRoot, NiAVObject * ap3d);
    ~ModTreeNode();
    unsigned char QIndex() const;
    const BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> & QAvailableModA() const;
    unsigned int GetModsAvailable() const;
    const BuildABot::ModTreeNode * QParent() const;
    const BSTArray<BuildABot::ModTreeNode *, BSTArrayHeapAllocator> & QChildrenA() const;
    const BGSMod::Attachment::Mod * QSelectedMod() const;
    const BGSMod::Attachment::Mod * QMod(unsigned int aIndex) const;
    void SetSelectedMod(const BGSMod::Attachment::Mod * apSelectedMod);
    bool RemoveModsWithoutRecipes();
    const BGSKeyword * QKeyword() const;
    const char * GetName() const;
    void SetName(const char *);
private:
    ModTreeNode();
    ModTreeNode(BuildABot::ModTreeNode & arParent, const BGSKeyword & arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry);
    BuildABot::ModTreeNode * AddChild(const BGSKeyword & arKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry);
    void RebuildChildArray();
    BSFixedString Name;  // 0x0
    BSTArray<BuildABot::ModTreeNode *, BSTArrayHeapAllocator> ChildrenA;  // 0x8
    BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> AvailableModA;  // 0x20
    BuildABot::ModTreeNode * pParent;  // 0x38
    const BGSKeyword * pKeyword;  // 0x40
    unsigned int SelectedModIdx;  // 0x48
    unsigned char ucIndex;  // 0x4c
};

}  // namespace BuildABot
