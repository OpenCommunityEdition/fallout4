#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bsattachtechniques.h"
#include "gamebryo/gamebryoenums.h"

class BGSKeyword;
class BSFixedString;
class BSPSysArrayEmitter;
class BSTArrayHeapAllocator;
class GameSettingCollection;
class NiAVObject;
class NiNode;
struct RefAttachTechniqueInput;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
template <class T> class SettingT;
namespace BSAttachTechniques { class BSAttachTechnique; struct AttachTechniqueInput; }

namespace BGSAttachTechniquesUtil {

struct AttachTechniqueKeywordFinder {
    AttachTechniqueKeywordFinder(const char * apName);
    void SetName(const char * apName);
    const char * QResult() const;
    const unsigned int QNameLen() const;
    BSContainer::ForEachResult operator()(BGSKeyword * apKeyword);
private:
    char pKeywordA[256];  // 0x0
    char * pResult;  // 0x100
    unsigned int uiLen;  // 0x108
};

struct ProcessTechniquesFunctor {
    virtual ~ProcessTechniquesFunctor();
    virtual bool operator()(const RefAttachTechniqueInput &, BSAttachTechniques::BSAttachTechnique *) = 0;
};

struct AttachTechniquesFunctor : public BGSAttachTechniquesUtil::ProcessTechniquesFunctor {
    virtual bool operator()(const RefAttachTechniqueInput & arData, BSAttachTechniques::BSAttachTechnique * apTechnique);
};

struct DetachTechniquesFunctor : public BGSAttachTechniquesUtil::ProcessTechniquesFunctor {
    virtual bool operator()(const RefAttachTechniqueInput & arData, BSAttachTechniques::BSAttachTechnique * apTechnique);
};

}  // namespace BGSAttachTechniquesUtil

class BGSParticleArrayAttach : public BSAttachTechniques::BSAttachTechnique {
public:
    class EmitterPolicy {
    public:
        virtual ~EmitterPolicy();
        virtual void Process(BSPSysArrayEmitter *) = 0;
        virtual void Reset();
    };
    class CollectEmitterPolicy : public BGSParticleArrayAttach::EmitterPolicy {
    public:
        virtual ~CollectEmitterPolicy();
        virtual void Reset();
        unsigned int QSize() const;
        BSPSysArrayEmitter * GetAt(unsigned int auiIndex) const;
        virtual void Process(BSPSysArrayEmitter * apEmitter);
    private:
        BSTArray<BSPSysArrayEmitter *, BSTArrayHeapAllocator> EmittersA;  // 0x8
    };
    class ClearEmitterPolicy : public BGSParticleArrayAttach::EmitterPolicy {
        virtual void Process(BSPSysArrayEmitter * apEmitter);
    };
    class EmitterVisitor {
    public:
        EmitterVisitor(BGSParticleArrayAttach::EmitterPolicy & arPolicy);
        ~EmitterVisitor();
        BSVisit::BSVisitControl operator()(NiAVObject * apObject);
    private:
        BGSParticleArrayAttach::EmitterPolicy * pPolicy;  // 0x0
    };
    class AttachNodeVisitor {
    public:
        AttachNodeVisitor(BGSParticleArrayAttach::CollectEmitterPolicy & arPolicy);
        BSVisit::BSVisitControl operator()(NiAVObject * apObject);
    private:
        BGSParticleArrayAttach::CollectEmitterPolicy * pPolicy;  // 0x0
    };
    virtual bool Attach(const BSAttachTechniques::AttachTechniqueInput & arData);
    virtual bool Detach(const BSAttachTechniques::AttachTechniqueInput & arData);
    virtual void Init();
    static bool IsExcluded(NiAVObject * apObject);
    static bool Instantiate();
    static void Shutdown();
private:
    static SettingT<GameSettingCollection> sParticleArrayAttachExcludeList;
    static BSTArray<BSFixedString, BSTArrayHeapAllocator> ExcludeListA;
};

class BGSHavokGeometryAttach : public BSAttachTechniques::BSAttachTechnique {
public:
    class ActionPolicy {
    public:
        virtual ~ActionPolicy();
        virtual bool Process(RefAttachTechniqueInput &) = 0;
    };
    class AttachPolicy : public BGSHavokGeometryAttach::ActionPolicy {
        virtual bool Process(RefAttachTechniqueInput & arData);
    };
    class DetachPolicy : public BGSHavokGeometryAttach::ActionPolicy {
        virtual bool Process(RefAttachTechniqueInput & arData);
    };
    virtual bool Attach(const BSAttachTechniques::AttachTechniqueInput & arData);
    virtual bool Detach(const BSAttachTechniques::AttachTechniqueInput & arData);
    static bool Instantiate();
    static void Shutdown();
private:
    bool Process(const BSAttachTechniques::AttachTechniqueInput & arData, BGSHavokGeometryAttach::ActionPolicy & arPolicy);
};

class BGSNamedNodeAttach : public BSAttachTechniques::BSAttachTechnique {
public:
    class ActionPolicy {
    public:
        virtual ~ActionPolicy();
        virtual bool Process(RefAttachTechniqueInput &) = 0;
    };
    class AttachPolicy : public BGSNamedNodeAttach::ActionPolicy {
        virtual bool Process(RefAttachTechniqueInput & arData);
    };
    class DetachPolicy : public BGSNamedNodeAttach::ActionPolicy {
        virtual bool Process(RefAttachTechniqueInput & arData);
    };
    virtual bool Attach(const BSAttachTechniques::AttachTechniqueInput & arData);
    virtual bool Detach(const BSAttachTechniques::AttachTechniqueInput & arData);
    static bool Instantiate();
    static void Shutdown();
private:
    static NiNode * GetNodeFromSuffix(const RefAttachTechniqueInput & arData);
    bool Process(const BSAttachTechniques::AttachTechniqueInput & arData, BGSNamedNodeAttach::ActionPolicy & arPolicy);
};

class BGSMultiTechniqueAttach : public BSAttachTechniques::BSAttachTechnique {
public:
    class ActionPolicy {
    public:
        virtual ~ActionPolicy();
        virtual bool Process(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *&, RefAttachTechniqueInput &) = 0;
    };
    class AttachPolicy : public BGSMultiTechniqueAttach::ActionPolicy {
        virtual bool Process(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *& arpAttachObjsA, RefAttachTechniqueInput & arData);
    };
    class DetachPolicy : public BGSMultiTechniqueAttach::ActionPolicy {
        virtual bool Process(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *& arpAttachObjsA, RefAttachTechniqueInput & arData);
    };
    virtual bool Attach(const BSAttachTechniques::AttachTechniqueInput & arData);
    virtual bool Detach(const BSAttachTechniques::AttachTechniqueInput & arData);
    static bool Instantiate();
    static void Shutdown();
private:
    static bool IsValidMultiAttach(RefAttachTechniqueInput & arData);
    static void AttachUnmoved(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & arAttachObjsA, RefAttachTechniqueInput & arData);
    static void PerformMultiAttach(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & arAttachObjsA, RefAttachTechniqueInput & arData);
    bool Process(const BSAttachTechniques::AttachTechniqueInput & arData, BGSMultiTechniqueAttach::ActionPolicy & arPolicy, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *& arpAttachObjsA);
    BSTHashMap<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> AttachObjMap;  // 0x8
};

class BGSSkinnedGeometryAttach : public BSAttachTechniques::BSAttachTechnique {
public:
    virtual bool Attach(const BSAttachTechniques::AttachTechniqueInput &);
    static bool Instantiate();
};
