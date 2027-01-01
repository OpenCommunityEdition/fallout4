#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class BoundScript; }
namespace GameScript { class FragmentSystem; }

namespace GameScript {

class FragmentSystem {
public:
    class Fragment : public BSIntrusiveRefCounted {
        Fragment(const GameScript::FragmentSystem::Fragment &);
    public:
        Fragment(const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
        const BSFixedString & QObjectName() const;
        const BSFixedString & QFunctionName() const;
    private:
        GameScript::FragmentSystem::Fragment & operator=(const GameScript::FragmentSystem::Fragment &);
        BSFixedString sObjectName;  // 0x8
        BSFixedString sFunctionName;  // 0x10
    };
    class QuestStageFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kItemFragments;  // 0x8
    };
    class QuestFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kStageFragments;  // 0x8
    };
    class BeginEndFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;  // 0x8
        BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;  // 0x10
    };
    class SceneFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;  // 0x8
        BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;  // 0x10
        BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kActionFragments;  // 0x18
        BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kPhaseFragments;  // 0x48
    };
    class PackageFragments : public BSIntrusiveRefCounted {
    public:
        BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;  // 0x8
        BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;  // 0x10
        BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount> pChangeFragment;  // 0x18
    };
    class PerkFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEntryFragments;  // 0x8
    };
    class TerminalFragments : public BSIntrusiveRefCounted {
    public:
        BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kMenuItemFragments;  // 0x8
    };
    typedef BSTSmartPointer<GameScript::FragmentSystem::Fragment, BSTSmartPointerIntrusiveRefCount> FragmentSmartPtr;
    typedef BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments, BSTSmartPointerIntrusiveRefCount> QuestStageFragmentsSmartPtr;
    typedef BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, BSTSmartPointerIntrusiveRefCount> QuestFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToQuestFragmentMap;
    typedef BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments, BSTSmartPointerIntrusiveRefCount> BeginEndFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToTopicInfoFragmentMap;
    typedef BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, BSTSmartPointerIntrusiveRefCount> SceneFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToSceneFragmentMap;
    typedef BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, BSTSmartPointerIntrusiveRefCount> PackageFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToPackageFragmentMap;
    typedef BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, BSTSmartPointerIntrusiveRefCount> PerkFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToPerkFragmentMap;
    typedef BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, BSTSmartPointerIntrusiveRefCount> TerminalFragmentsSmartPtr;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToTerminalFragmentMap;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> FormIDToBoundScriptMap;
private:
    FragmentSystem(const GameScript::FragmentSystem &);
public:
    FragmentSystem();
    void SetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    bool GetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    void SetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    void SetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    bool GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    bool GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    void SetSceneBeginFragment(unsigned int auiSceneFormID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    void SetSceneEndFragment(unsigned int auiSceneFormID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    void SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    void SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    void SetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    bool GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    bool GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    bool GetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    bool GetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    bool GetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    void SetPackageBeginFragment(unsigned int auiPackageFormID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    void SetPackageEndFragment(unsigned int auiPackageFormID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    void SetPackageChangeFragment(unsigned int auiPackageFormID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    bool GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    bool GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    bool GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    void SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    bool GetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    void SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString & asObjectName, const BSFixedString & asFunctionName);
    bool GetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, BSFixedString & arsObjectName, BSFixedString & arsFunctionName) const;
    void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & akBoundScript);
    bool GetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & arBoundScript) const;
    void ClearFragments(unsigned int auiFormID);
private:
    GameScript::FragmentSystem & operator=(const GameScript::FragmentSystem &);
    void GetOrCreateQuestFragments(unsigned int auiQuestFormID, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, BSTSmartPointerIntrusiveRefCount> & apFragments);
    void GetOrCreateTopicInfoFragments(unsigned int auiTopicInfoFormID, BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments, BSTSmartPointerIntrusiveRefCount> & apFragments);
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, BSTSmartPointerIntrusiveRefCount> & apFragments);
    void GetOrCreatePackageFragments(unsigned int auiPackageFormID, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, BSTSmartPointerIntrusiveRefCount> & apFragments);
    void GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, BSTSmartPointerIntrusiveRefCount> & apFragments);
    void GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, BSTSmartPointerIntrusiveRefCount> & apFragments);
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kQuestFragments;  // 0x0
    BSSpinLock kQuestFragmentSpinLock;  // 0x30
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::BeginEndFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kTopicInfoFragments;  // 0x38
    BSSpinLock kTopicInfoFragmentSpinLock;  // 0x68
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kSceneFragments;  // 0x70
    BSSpinLock kSceneFragmentSpinLock;  // 0xa0
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kPackageFragments;  // 0xa8
    BSSpinLock kPackageFragmentSpinLock;  // 0xd8
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kPerkFragments;  // 0xe0
    BSSpinLock kPerkFragmentSpinLock;  // 0x110
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kTerminalFragments;  // 0x118
    BSSpinLock kTerminalFragmentSpinLock;  // 0x148
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kBoundScripts;  // 0x150
    BSSpinLock kBindInfoSpinLock;  // 0x180
};

}  // namespace GameScript
