#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nitpointermap.h"
#include "gamebryo/corelibs/nimain/nitset.h"

class NiBinaryStream;

class NiKFMTool : public NiRefObject {
public:
    enum KFM_RC {
        KFM_SUCCESS,
        KFM_ERROR,
        KFM_ERR_SEQUENCE,
        KFM_ERR_TRANSITION,
        KFM_ERR_TRANSITION_TYPE,
        KFM_ERR_BLEND_PAIR,
        KFM_ERR_NULL_TEXT_KEYS,
        KFM_ERR_BLEND_PAIR_INDEX,
        KFM_ERR_CHAIN_SEQUENCE,
        KFM_ERR_SEQUENCE_IN_CHAIN,
        KFM_ERR_INFINITE_CHAIN,
        KFM_ERR_SEQUENCE_GROUP,
        KFM_ERR_SEQUENCE_IN_GROUP,
        KFM_ERR_FILE_IO,
        KFM_ERR_FILE_FORMAT,
        KFM_ERR_FILE_VERSION,
        KFM_ERR_ENDIAN_MISMATCH,
        KFM_ERR_SYNC_TRANS_TYPE,
        KFM_ERR_NONSYNC_TRANS_TYPE,
    };
    enum TransitionType {
        TYPE_BLEND,
        TYPE_MORPH,
        TYPE_CROSSFADE,
        TYPE_CHAIN,
        TYPE_DEFAULT_SYNC,
        TYPE_DEFAULT_NONSYNC,
        TYPE_DEFAULT_INVALID,
    };
    class Transition {
    public:
        class BlendPair {
        public:
            BlendPair(const BSFixedString &, const BSFixedString &);
            BlendPair();
            ~BlendPair();
            const BSFixedString & GetStartKey() const;
            void SetStartKey(const BSFixedString &);
            const BSFixedString & GetTargetKey() const;
            void SetTargetKey(const BSFixedString &);
        protected:
            BSFixedString m_kStartKey;  // 0x0
            BSFixedString m_kTargetKey;  // 0x8
        };
        class ChainInfo {
        public:
            ChainInfo(unsigned int, float);
            ChainInfo();
            unsigned int GetSequenceID() const;
            void SetSequenceID(unsigned int);
            float GetDuration() const;
            void SetDuration(float);
        protected:
            unsigned int m_uiSequenceID;  // 0x0
            float m_fDuration;  // 0x4
        };
        typedef NiTPrimitiveSet<NiKFMTool::Transition::BlendPair *> BlendPairSet;
        typedef NiTObjectSet<NiKFMTool::Transition::ChainInfo> ChainInfoSet;
        Transition(NiKFMTool::TransitionType, float);
        Transition();
        ~Transition();
        NiKFMTool::TransitionType GetType() const;
        NiKFMTool::TransitionType GetStoredType() const;
        float GetDuration() const;
        void SetDuration(float);
        NiTPrimitiveSet<NiKFMTool::Transition::BlendPair *> & GetBlendPairs();
        NiTObjectSet<NiKFMTool::Transition::ChainInfo> & GetChainInfo();
        void ClearBlendPairs();
        void ClearChainInfo();
    protected:
        NiKFMTool::TransitionType m_eType;  // 0x0
        float m_fDuration;  // 0x4
        NiTPrimitiveSet<NiKFMTool::Transition::BlendPair *> m_aBlendPairs;  // 0x8
        NiTObjectSet<NiKFMTool::Transition::ChainInfo> m_aChainInfo;  // 0x18
        NiKFMTool::TransitionType m_eDefaultType;  // 0x28
    };
    class Sequence {
    public:
        Sequence(unsigned int, const BSFixedString &, int);
        Sequence();
        ~Sequence();
        unsigned int GetSequenceID() const;
        void SetSequenceID(unsigned int);
        const BSFixedString & GetFilename() const;
        void SetFilename(const BSFixedString &);
        int GetAnimIndex() const;
        void SetAnimIndex(int);
        NiTPointerMap<unsigned int, NiKFMTool::Transition *> & GetTransitions();
    protected:
        unsigned int m_uiSequenceID;  // 0x0
        BSFixedString m_kFilename;  // 0x8
        int m_iAnimIndex;  // 0x10
        NiTPointerMap<unsigned int, NiKFMTool::Transition *> m_mapTransitions;  // 0x18
    };
    class SequenceGroup {
    public:
        class SequenceInfo {
        public:
            SequenceInfo(unsigned int, int, float, float, float, unsigned int);
            SequenceInfo();
            unsigned int GetSequenceID() const;
            void SetSequenceID(unsigned int);
            int GetPriority() const;
            void SetPriority(int);
            float GetWeight() const;
            void SetWeight(float);
            float GetEaseInTime() const;
            void SetEaseInTime(float);
            float GetEaseOutTime() const;
            void SetEaseOutTime(float);
            unsigned int GetSynchronizeSequenceID() const;
            void SetSynchronizeSequenceID(unsigned int);
        protected:
            unsigned int m_uiSequenceID;  // 0x0
            int m_iPriority;  // 0x4
            float m_fWeight;  // 0x8
            float m_fEaseInTime;  // 0xc
            float m_fEaseOutTime;  // 0x10
            unsigned int m_uiSynchronizeSequenceID;  // 0x14
        };
        typedef NiTObjectSet<NiKFMTool::SequenceGroup::SequenceInfo> SequenceInfoSet;
        SequenceGroup(unsigned int, const BSFixedString &);
        SequenceGroup();
        ~SequenceGroup();
        unsigned int GetGroupID() const;
        void SetGroupID(unsigned int);
        const BSFixedString & GetName() const;
        void SetName(const BSFixedString &);
        NiTObjectSet<NiKFMTool::SequenceGroup::SequenceInfo> & GetSequenceInfo();
    protected:
        unsigned int m_uiGroupID;  // 0x0
        BSFixedString m_kName;  // 0x8
        NiTObjectSet<NiKFMTool::SequenceGroup::SequenceInfo> m_aSequenceInfo;  // 0x10
    };
    NiKFMTool(const BSFixedString &);
    virtual ~NiKFMTool();
    NiKFMTool::KFM_RC AddSequence(unsigned int, const BSFixedString &, int);
    NiKFMTool::KFM_RC AddTransition(unsigned int, unsigned int, NiKFMTool::TransitionType, float);
    NiKFMTool::KFM_RC AddBlendPair(unsigned int, unsigned int, const BSFixedString &, const BSFixedString &);
    NiKFMTool::KFM_RC AddSequenceToChain(unsigned int, unsigned int, unsigned int, float);
    NiKFMTool::KFM_RC AddSequenceGroup(unsigned int, const BSFixedString &);
    NiKFMTool::KFM_RC AddSequenceToGroup(unsigned int, unsigned int, int, float, float, float, unsigned int);
    NiKFMTool::KFM_RC UpdateSequence(unsigned int, const char *, int);
    NiKFMTool::KFM_RC UpdateTransition(unsigned int, unsigned int, NiKFMTool::TransitionType, float);
    NiKFMTool::KFM_RC UpdateSequenceID(unsigned int, unsigned int);
    NiKFMTool::KFM_RC UpdateGroupID(unsigned int, unsigned int);
    NiKFMTool::KFM_RC RemoveSequence(unsigned int);
    NiKFMTool::KFM_RC RemoveTransition(unsigned int, unsigned int);
    NiKFMTool::KFM_RC RemoveBlendPair(unsigned int, unsigned int, const BSFixedString &, const BSFixedString &);
    NiKFMTool::KFM_RC RemoveAllBlendPairs(unsigned int, unsigned int);
    NiKFMTool::KFM_RC RemoveSequenceFromChain(unsigned int, unsigned int, unsigned int);
    NiKFMTool::KFM_RC RemoveAllSequencesFromChain(unsigned int, unsigned int);
    NiKFMTool::KFM_RC RemoveSequenceGroup(unsigned int);
    NiKFMTool::KFM_RC RemoveSequenceFromGroup(unsigned int, unsigned int);
    NiKFMTool::KFM_RC RemoveAllSequencesFromGroup(unsigned int);
    NiKFMTool::Sequence * GetSequence(unsigned int) const;
    NiKFMTool::Transition * GetTransition(unsigned int, unsigned int) const;
    NiKFMTool::SequenceGroup * GetSequenceGroup(unsigned int) const;
    void GetSequenceIDs(unsigned int *&, unsigned int &) const;
    void GetGroupIDs(unsigned int *&, unsigned int &) const;
    unsigned int FindUnusedSequenceID() const;
    unsigned int FindUnusedGroupID() const;
    const BSFixedString & GetModelPath() const;
    void SetModelPath(const BSFixedString &);
    const BSFixedString & GetModelRoot() const;
    void SetModelRoot(const BSFixedString &);
    NiKFMTool::TransitionType GetDefaultSyncTransType() const;
    NiKFMTool::KFM_RC SetDefaultSyncTransType(NiKFMTool::TransitionType);
    NiKFMTool::TransitionType GetDefaultNonSyncTransType() const;
    NiKFMTool::KFM_RC SetDefaultNonSyncTransType(NiKFMTool::TransitionType);
    float GetDefaultSyncTransDuration() const;
    void SetDefaultSyncTransDuration(float);
    float GetDefaultNonSyncTransDuration() const;
    void SetDefaultNonSyncTransDuration(float);
    NiKFMTool::KFM_RC IsTransitionAllowed(unsigned int, unsigned int, bool &) const;
    static const char * LookupReturnCode(NiKFMTool::KFM_RC);
    bool IsValidChainTransition(unsigned int, unsigned int, NiKFMTool::Transition *);
    const BSFixedString & GetBaseKFMPath() const;
    void SetBaseKFMPath(const BSFixedString &);
    const BSFixedString & GetFullModelPath();
    void GetFullKFFilename(BSFixedString &, unsigned int);
    NiKFMTool::KFM_RC LoadFile(const char *);
    NiKFMTool::KFM_RC SaveFile(const char *, bool, bool);
protected:
    void UpdateTransitionsContainingSequence(unsigned int, unsigned int);
    void UpdateSequenceGroupsContainingSequence(unsigned int, unsigned int);
    void RemoveTransitionsContainingSequence(unsigned int);
    void RemoveSequenceFromSequenceGroups(unsigned int);
    NiKFMTool::Sequence * GetSequenceFromID(unsigned int) const;
    NiKFMTool::Transition * GetTransitionFromID(unsigned int, NiKFMTool::Sequence *) const;
    NiKFMTool::SequenceGroup * GetSequenceGroupFromID(unsigned int) const;
    void GatherChainIDs(unsigned int, unsigned int, NiKFMTool::Transition *, NiTPrimitiveSet<unsigned int> &);
    void HandleDelayedBlendsInChains();
    void ConvertRelativePaths(const char *);
    NiKFMTool::KFM_RC WriteBinary(NiBinaryStream &);
    NiKFMTool::KFM_RC WriteAscii(NiBinaryStream &);
    NiKFMTool::KFM_RC ReadBinary(NiBinaryStream &, unsigned int);
    NiKFMTool::KFM_RC ReadAscii(NiBinaryStream &, unsigned int);
    NiKFMTool::KFM_RC ReadOldVersionAscii(NiBinaryStream &, unsigned int, bool);
    void SaveCString(NiBinaryStream &, const char *);
    void LoadCString(NiBinaryStream &, char *&);
    void SaveFixedString(NiBinaryStream &, const BSFixedString &);
    void LoadFixedString(NiBinaryStream &, BSFixedString &);
    void LoadCStringAsFixedString(NiBinaryStream &, BSFixedString &);
public:
    static const float MAX_DURATION;
    static const unsigned int SYNC_SEQUENCE_ID_NONE;
protected:
    BSFixedString m_kBaseKFMPath;  // 0x10
    BSFixedString m_kFullPathBuffer;  // 0x18
    BSFixedString m_kModelPath;  // 0x20
    BSFixedString m_kModelRoot;  // 0x28
    NiTPointerMap<unsigned int, NiKFMTool::Sequence *> m_mapSequences;  // 0x30
    NiTPointerMap<unsigned int, NiKFMTool::SequenceGroup *> m_mapSequenceGroups;  // 0x50
    NiKFMTool::Transition * m_pkDefaultSyncTrans;  // 0x70
    NiKFMTool::Transition * m_pkDefaultNonSyncTrans;  // 0x78
};
