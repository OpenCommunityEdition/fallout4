#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class BoundScript; }
namespace GameScript { class FragmentSystem; }

namespace GameScript {

class FragmentSystem {
public:
    class Fragment : public BSIntrusiveRefCounted {
        Fragment(const Fragment &);
    public:
        Fragment(const BSFixedString &asObjectName, const BSFixedString &asFunctionName) {
                        : sObjectName(asObjectName), sFunctionName(asFunctionName) {}
        }
        const BSFixedString &QObjectName() const { return sObjectName; }
        const BSFixedString &QFunctionName() const { return sFunctionName; }
    private:
        Fragment &operator=(const Fragment &);
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };
    class QuestStageFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kItemFragments;
    };
    class QuestFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<QuestStageFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kStageFragments;
    };
    class BeginEndFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
    };
    class SceneFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
        BSTHashMap<unsigned int, BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kActionFragments;
        BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kPhaseFragments;
    };
    class PackageFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pChangeFragment;
    };
    class PerkFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEntryFragments;
    };
    class TerminalFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kMenuItemFragments;
    };
    typedef BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> FragmentSmartPtr;
    typedef BSTSmartPointer<QuestStageFragments, BSTSmartPointerIntrusiveRefCount> QuestStageFragmentsSmartPtr;
    typedef BSTSmartPointer<QuestFragments, BSTSmartPointerIntrusiveRefCount> QuestFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToQuestFragmentMap;
    typedef BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> BeginEndFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToTopicInfoFragmentMap;
    typedef BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> SceneFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToSceneFragmentMap;
    typedef BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> PackageFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToPackageFragmentMap;
    typedef BSTSmartPointer<PerkFragments, BSTSmartPointerIntrusiveRefCount> PerkFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToPerkFragmentMap;
    typedef BSTSmartPointer<TerminalFragments, BSTSmartPointerIntrusiveRefCount> TerminalFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToTerminalFragmentMap;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToBoundScriptMap;
private:
    FragmentSystem(const FragmentSystem &);
public:
    FragmentSystem() {  }
    void SetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    bool GetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    void SetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    bool GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    void SetSceneBeginFragment(unsigned int auiSceneFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetSceneEndFragment(unsigned int auiSceneFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    bool GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    void SetPackageBeginFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetPackageEndFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    void SetPackageChangeFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    bool GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    bool GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    void SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    bool GetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    void SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName);
    bool GetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const;
    void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> &akBoundScript);
    bool GetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> &arBoundScript) const;
    void ClearFragments(unsigned int auiFormID);
private:
    FragmentSystem &operator=(const FragmentSystem &);
    void GetOrCreateQuestFragments(unsigned int auiQuestFormID, BSTSmartPointer<QuestFragments, BSTSmartPointerIntrusiveRefCount> &apFragments);
    void GetOrCreateTopicInfoFragments(unsigned int auiTopicInfoFormID, BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> &apFragments);
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> &apFragments);
    void GetOrCreatePackageFragments(unsigned int auiPackageFormID, BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> &apFragments);
    void GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments, BSTSmartPointerIntrusiveRefCount> &apFragments);
    void GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments, BSTSmartPointerIntrusiveRefCount> &apFragments);
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kTopicInfoFragments;
    BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kPackageFragments;
    BSSpinLock kPackageFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kPerkFragments;
    BSSpinLock kPerkFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kTerminalFragments;
    BSSpinLock kTerminalFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kBoundScripts;
    BSSpinLock kBindInfoSpinLock;
};

}  // namespace GameScript
