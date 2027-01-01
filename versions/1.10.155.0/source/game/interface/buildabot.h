#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsdevices/bsinputevent.h"
#include "bssystem/bsfixedstring.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\interface\\menus\\..\\BuildABot.h"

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
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const MouseMoveEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    float fTimeDelta;
    bool bMouseRotation;
};

class ModTreeNode {
public:
    static BuildABot::ModTreeNode *BuildModTree(BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > &arModAndIdxA);
    static bool AddNodesFor3DConnectPoints(BuildABot::ModTreeNode &arRoot, NiAVObject *ap3d);
    ~ModTreeNode() { ClearArray(ChildrenA, true); }
    unsigned char QIndex() const { return ucIndex; }
    const BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> &QAvailableModA() const { return AvailableModA; }
    unsigned int GetModsAvailable() const { return AvailableModA.QSize() > 0; }
    const BuildABot::ModTreeNode *QParent() const;
    const BSTArray<BuildABot::ModTreeNode *, BSTArrayHeapAllocator> &QChildrenA() const { return ChildrenA; }

    const BGSMod::Attachment::Mod *QSelectedMod() const {
        return SelectedModIdx < AvailableModA.QSize() ? AvailableModA[SelectedModIdx] : nullptr;
    }

    const BGSMod::Attachment::Mod *QMod(unsigned int aIndex) const { return AvailableModA[aIndex]; }
    void SetSelectedMod(const BGSMod::Attachment::Mod *apSelectedMod);
    bool RemoveModsWithoutRecipes();
    const BGSKeyword *QKeyword() const { return pKeyword; }
    const char *GetName() const;
    void SetName(const char *);
private:
    ModTreeNode() : pParent(nullptr), pKeyword(nullptr), SelectedModIdx(0), ucIndex(0) {}
    ModTreeNode(BuildABot::ModTreeNode &arParent, const BGSKeyword &arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry);
    BuildABot::ModTreeNode *AddChild(const BGSKeyword &arKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry);
    void RebuildChildArray();
    BSFixedString Name;
    BSTArray<BuildABot::ModTreeNode *, BSTArrayHeapAllocator> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> AvailableModA;
    BuildABot::ModTreeNode *pParent;
    const BGSKeyword *pKeyword;
    unsigned int SelectedModIdx;
    unsigned char ucIndex;
};

// Calls arFunctor(node) for the nodes that have mods, until it returns Stop.
template <class Functor>
BSContainer::ForEachResult ForEachModSlot(ModTreeNode *apNode, Functor &arFunctor) {
    BSContainer::ForEachResult eResult = apNode ? BSContainer::Continue : BSContainer::Stop;

    if (eResult == BSContainer::Continue) {
        if (apNode->GetModsAvailable())
            eResult = arFunctor(apNode);
        apNode->QChildrenA().ForEach([&eResult, &arFunctor](ModTreeNode *apChild) -> BSContainer::ForEachResult {
            BSASSERT(155, apChild, "null child found in mod tree node.");
            if (apChild)
                eResult = ForEachModSlot(apChild, arFunctor);
            return eResult;
        });
    }

    return eResult;
}

template <class Functor>
void ForEachAvailableMod(ModTreeNode *apNode, Functor &arFunctor) {
    if (apNode) {
        apNode->QAvailableModA().ForEach([&arFunctor](const BGSMod::Attachment::Mod *apMod) -> BSContainer::ForEachResult {
            if (apMod)
                arFunctor(apMod);
            return BSContainer::Continue;
        });
    }
}

}  // namespace BuildABot
