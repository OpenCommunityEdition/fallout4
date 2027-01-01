#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bsscript/bsscriptboundscript.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript {
class BoundScript;
}

namespace GameScript {
class FragmentSystem;
}

namespace GameScript {

class FragmentSystem {
public:
    class Fragment : public BSIntrusiveRefCounted {
        Fragment(const Fragment &);
    public:
        Fragment(const BSFixedString &asObjectName, const BSFixedString &asFunctionName)
            : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

        const BSFixedString &QObjectName() const { return sObjectName; }
        const BSFixedString &QFunctionName() const { return sFunctionName; }
    private:
        Fragment &operator=(const Fragment &);
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };
    class QuestStageFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kItemFragments;
    };
    class QuestFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<QuestStageFragments>, BSTDefaultScatterTable> kStageFragments;
    };
    class BeginEndFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<Fragment> pBeginFragment;
        BSTSmartPointer<Fragment> pEndFragment;
    };
    class SceneFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<Fragment> pBeginFragment;
        BSTSmartPointer<Fragment> pEndFragment;
        BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kActionFragments;
        BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kPhaseFragments;
    };
    class PackageFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<Fragment> pBeginFragment;
        BSTSmartPointer<Fragment> pEndFragment;
        BSTSmartPointer<Fragment> pChangeFragment;
    };
    class PerkFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kEntryFragments;
    };
    class TerminalFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kMenuItemFragments;
    };
    typedef BSTSmartPointer<Fragment> FragmentSmartPtr;
    typedef BSTSmartPointer<QuestStageFragments> QuestStageFragmentsSmartPtr;
    typedef BSTSmartPointer<QuestFragments> QuestFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> FormIDToQuestFragmentMap;
    typedef BSTSmartPointer<BeginEndFragments> BeginEndFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> FormIDToTopicInfoFragmentMap;
    typedef BSTSmartPointer<SceneFragments> SceneFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> FormIDToSceneFragmentMap;
    typedef BSTSmartPointer<PackageFragments> PackageFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> FormIDToPackageFragmentMap;
    typedef BSTSmartPointer<PerkFragments> PerkFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments>, BSTDefaultScatterTable> FormIDToPerkFragmentMap;
    typedef BSTSmartPointer<TerminalFragments> TerminalFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments>, BSTDefaultScatterTable> FormIDToTerminalFragmentMap;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript>, BSTDefaultScatterTable> FormIDToBoundScriptMap;
private:
    FragmentSystem(const FragmentSystem &);
public:
    FragmentSystem() {}
    void SetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, const BSFixedString &asObjectName,
                          const BSFixedString &asFunctionName);
    bool GetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, BSFixedString &arsObjectName,
                          BSFixedString &arsFunctionName) const;
    void SetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    bool GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    void SetSceneBeginFragment(unsigned int auiSceneFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetSceneEndFragment(unsigned int auiSceneFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString &asObjectName,
                                const BSFixedString &asFunctionName);
    void SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString &asObjectName,
                                    const BSFixedString &asFunctionName);
    void SetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString &asObjectName,
                                  const BSFixedString &asFunctionName);
    bool GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, BSFixedString &arsObjectName,
                                BSFixedString &arsFunctionName) const;
    bool GetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, BSFixedString &arsObjectName,
                                    BSFixedString &arsFunctionName) const;
    bool GetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, BSFixedString &arsObjectName,
                                  BSFixedString &arsFunctionName) const;
    void SetPackageBeginFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetPackageEndFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetPackageChangeFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    bool GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    void SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString &asObjectName,
                              const BSFixedString &asFunctionName);
    bool GetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, BSFixedString &arsObjectName,
                              BSFixedString &arsFunctionName) const;
    void SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString &asObjectName,
                                     const BSFixedString &asFunctionName);
    bool GetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, BSFixedString &arsObjectName,
                                     BSFixedString &arsFunctionName) const;
    void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript> &akBoundScript);
    bool GetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript> &arBoundScript) const;
    void ClearFragments(unsigned int auiFormID);
private:
    FragmentSystem &operator=(const FragmentSystem &);
    void GetOrCreateQuestFragments(unsigned int auiQuestFormID, BSTSmartPointer<QuestFragments> &apFragments);
    void GetOrCreateTopicInfoFragments(unsigned int auiTopicInfoFormID, BSTSmartPointer<BeginEndFragments> &apFragments);
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments> &apFragments);
    void GetOrCreatePackageFragments(unsigned int auiPackageFormID, BSTSmartPointer<PackageFragments> &apFragments);
    void GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments> &apFragments);
    void GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments> &apFragments);
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    mutable BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments>, BSTDefaultScatterTable> kPerkFragments;
    mutable BSSpinLock kPerkFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments>, BSTDefaultScatterTable> kTerminalFragments;
    mutable BSSpinLock kTerminalFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript>, BSTDefaultScatterTable> kBoundScripts;
    mutable BSSpinLock kBindInfoSpinLock;
};

}  // namespace GameScript
