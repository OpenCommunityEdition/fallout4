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
            const BSFixedString &GetStartKey() const;
            void SetStartKey(const BSFixedString &);
            const BSFixedString &GetTargetKey() const;
            void SetTargetKey(const BSFixedString &);
        protected:
            BSFixedString m_kStartKey;
            BSFixedString m_kTargetKey;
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
            unsigned int m_uiSequenceID;
            float m_fDuration;
        };
        typedef NiTPrimitiveSet<BlendPair *> BlendPairSet;
        typedef NiTObjectSet<ChainInfo> ChainInfoSet;
        Transition(TransitionType, float);
        Transition();
        ~Transition();
        TransitionType GetType() const;
        TransitionType GetStoredType() const;
        float GetDuration() const;
        void SetDuration(float);
        NiTPrimitiveSet<BlendPair *> &GetBlendPairs();
        NiTObjectSet<ChainInfo> &GetChainInfo();
        void ClearBlendPairs();
        void ClearChainInfo();
    protected:
        TransitionType m_eType;
        float m_fDuration;
        NiTPrimitiveSet<BlendPair *> m_aBlendPairs;
        NiTObjectSet<ChainInfo> m_aChainInfo;
        TransitionType m_eDefaultType;
    };
    class Sequence {
    public:
        Sequence(unsigned int, const BSFixedString &, int);
        Sequence();
        ~Sequence();
        unsigned int GetSequenceID() const;
        void SetSequenceID(unsigned int);
        const BSFixedString &GetFilename() const;
        void SetFilename(const BSFixedString &);
        int GetAnimIndex() const;
        void SetAnimIndex(int);
        NiTPointerMap<unsigned int, Transition *> &GetTransitions();
    protected:
        unsigned int m_uiSequenceID;
        BSFixedString m_kFilename;
        int m_iAnimIndex;
        NiTPointerMap<unsigned int, Transition *> m_mapTransitions;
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
            unsigned int m_uiSequenceID;
            int m_iPriority;
            float m_fWeight;
            float m_fEaseInTime;
            float m_fEaseOutTime;
            unsigned int m_uiSynchronizeSequenceID;
        };
        typedef NiTObjectSet<SequenceInfo> SequenceInfoSet;
        SequenceGroup(unsigned int, const BSFixedString &);
        SequenceGroup();
        ~SequenceGroup();
        unsigned int GetGroupID() const;
        void SetGroupID(unsigned int);
        const BSFixedString &GetName() const;
        void SetName(const BSFixedString &);
        NiTObjectSet<SequenceInfo> &GetSequenceInfo();
    protected:
        unsigned int m_uiGroupID;
        BSFixedString m_kName;
        NiTObjectSet<SequenceInfo> m_aSequenceInfo;
    };
    NiKFMTool(const BSFixedString &);
    virtual ~NiKFMTool();
    KFM_RC AddSequence(unsigned int, const BSFixedString &, int);
    KFM_RC AddTransition(unsigned int, unsigned int, TransitionType, float);
    KFM_RC AddBlendPair(unsigned int, unsigned int, const BSFixedString &, const BSFixedString &);
    KFM_RC AddSequenceToChain(unsigned int, unsigned int, unsigned int, float);
    KFM_RC AddSequenceGroup(unsigned int, const BSFixedString &);
    KFM_RC AddSequenceToGroup(unsigned int, unsigned int, int, float, float, float, unsigned int);
    KFM_RC UpdateSequence(unsigned int, const char *, int);
    KFM_RC UpdateTransition(unsigned int, unsigned int, TransitionType, float);
    KFM_RC UpdateSequenceID(unsigned int, unsigned int);
    KFM_RC UpdateGroupID(unsigned int, unsigned int);
    KFM_RC RemoveSequence(unsigned int);
    KFM_RC RemoveTransition(unsigned int, unsigned int);
    KFM_RC RemoveBlendPair(unsigned int, unsigned int, const BSFixedString &, const BSFixedString &);
    KFM_RC RemoveAllBlendPairs(unsigned int, unsigned int);
    KFM_RC RemoveSequenceFromChain(unsigned int, unsigned int, unsigned int);
    KFM_RC RemoveAllSequencesFromChain(unsigned int, unsigned int);
    KFM_RC RemoveSequenceGroup(unsigned int);
    KFM_RC RemoveSequenceFromGroup(unsigned int, unsigned int);
    KFM_RC RemoveAllSequencesFromGroup(unsigned int);
    Sequence *GetSequence(unsigned int) const;
    Transition *GetTransition(unsigned int, unsigned int) const;
    SequenceGroup *GetSequenceGroup(unsigned int) const;
    void GetSequenceIDs(unsigned int *&, unsigned int &) const;
    void GetGroupIDs(unsigned int *&, unsigned int &) const;
    unsigned int FindUnusedSequenceID() const;
    unsigned int FindUnusedGroupID() const;
    const BSFixedString &GetModelPath() const;
    void SetModelPath(const BSFixedString &);
    const BSFixedString &GetModelRoot() const;
    void SetModelRoot(const BSFixedString &);
    TransitionType GetDefaultSyncTransType() const;
    KFM_RC SetDefaultSyncTransType(TransitionType);
    TransitionType GetDefaultNonSyncTransType() const;
    KFM_RC SetDefaultNonSyncTransType(TransitionType);
    float GetDefaultSyncTransDuration() const;
    void SetDefaultSyncTransDuration(float);
    float GetDefaultNonSyncTransDuration() const;
    void SetDefaultNonSyncTransDuration(float);
    KFM_RC IsTransitionAllowed(unsigned int, unsigned int, bool &) const;
    static const char *LookupReturnCode(KFM_RC);
    bool IsValidChainTransition(unsigned int, unsigned int, Transition *);
    const BSFixedString &GetBaseKFMPath() const;
    void SetBaseKFMPath(const BSFixedString &);
    const BSFixedString &GetFullModelPath();
    void GetFullKFFilename(BSFixedString &, unsigned int);
    KFM_RC LoadFile(const char *);
    KFM_RC SaveFile(const char *, bool, bool);
protected:
    void UpdateTransitionsContainingSequence(unsigned int, unsigned int);
    void UpdateSequenceGroupsContainingSequence(unsigned int, unsigned int);
    void RemoveTransitionsContainingSequence(unsigned int);
    void RemoveSequenceFromSequenceGroups(unsigned int);
    Sequence *GetSequenceFromID(unsigned int) const;
    Transition *GetTransitionFromID(unsigned int, Sequence *) const;
    SequenceGroup *GetSequenceGroupFromID(unsigned int) const;
    void GatherChainIDs(unsigned int, unsigned int, Transition *, NiTPrimitiveSet<unsigned int> &);
    void HandleDelayedBlendsInChains();
    void ConvertRelativePaths(const char *);
    KFM_RC WriteBinary(NiBinaryStream &);
    KFM_RC WriteAscii(NiBinaryStream &);
    KFM_RC ReadBinary(NiBinaryStream &, unsigned int);
    KFM_RC ReadAscii(NiBinaryStream &, unsigned int);
    KFM_RC ReadOldVersionAscii(NiBinaryStream &, unsigned int, bool);
    void SaveCString(NiBinaryStream &, const char *);
    void LoadCString(NiBinaryStream &, char *&);
    void SaveFixedString(NiBinaryStream &, const BSFixedString &);
    void LoadFixedString(NiBinaryStream &, BSFixedString &);
    void LoadCStringAsFixedString(NiBinaryStream &, BSFixedString &);
public:
    static const float MAX_DURATION;
    static const unsigned int SYNC_SEQUENCE_ID_NONE;
protected:
    BSFixedString m_kBaseKFMPath;
    BSFixedString m_kFullPathBuffer;
    BSFixedString m_kModelPath;
    BSFixedString m_kModelRoot;
    NiTPointerMap<unsigned int, Sequence *> m_mapSequences;
    NiTPointerMap<unsigned int, SequenceGroup *> m_mapSequenceGroups;
    Transition *m_pkDefaultSyncTrans;
    Transition *m_pkDefaultNonSyncTrans;
};
