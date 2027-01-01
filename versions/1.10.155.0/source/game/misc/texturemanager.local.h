#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bstexturestreamer.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/gamebryoenums.h"

class INISettingCollection;
class NiAVObject;
class NiPoint3;
class NiTexture;
class PeriodicUpdateTimer;
class TextureUpdateStage;
struct CellAttachDetachEvent;
template <class T> class BSTEventSource;
template <class T> class SettingT;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSResource { class CacheEvent; }
namespace BSTextureStreamer { struct TextureModifyBatch; }

namespace {

struct CellDetachWatcher : public BSTEventSink<CellAttachDetachEvent> {
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent &, BSTEventSource<CellAttachDetachEvent> *);
};

}  // namespace

class TextureUpdateStage {
public:
    virtual bool Update() = 0;
#ifdef BETAVERSION
    virtual void GetDescription(char *apBuffer, unsigned int auiBufferSize) const;
#endif
    TextureUpdateStage(const char *apName);
    static void Update(float afTime);
    static unsigned int QFrameTotal();
    static bool QToggle();
    static bool QNoUpgrade();
    static void ForceAllowUpgrade();
    static const NiPoint3 &QWorldCenter();
    static void Reset();
    static void SetEnabled(bool abTF);
    static bool QEnabled();
    static void SetRestricted(bool abTF);
    static bool QRestricted();
    static void WaitBatch();
    static void OutputTotals();
    static void EndBatch();
    static bool TestBatch();
    static void SetRoundToggle(bool abToggle);
    static void CreateTextureModifyBatchForce();
    static void DestroyTextureModifyBatchForce();
    static void SetCurrentTextureModifyBatch(BSTextureStreamer::TextureModifyBatch &arTextureBatch);
    static BSTextureStreamer::TextureModifyBatch &QCurrentTextureModifyBatch();
    static BSTextureStreamer::TextureModifyBatch &QTextureModifyBatch();
    static BSTextureStreamer::TextureModifyBatch &QTextureModifyBatchForce();
protected:
    static bool TryAddToBatch(NiTexture *apTexture, unsigned int aDegradeLevel);
    static void ResetBatch();
    static void AddFrame();
    static bool CheckStop(unsigned int auiCount);
    static void NextStage();
    static void StartOver();
    void ResetFrame();
#ifdef BETAVERSION
    void FinishStage();
#else
    void FinishStage() {}
#endif
    static void DetermineDegradeParameters();
    static BSTextureStreamer::TextureModifyBatch TextureBatch;
    static BSTextureStreamer::TextureModifyBatch *pTextureBatchForce;
    static BSTextureStreamer::TextureModifyBatch *pCurTextureBatch;
    static volatile unsigned int uiTextureBatchTag;
    static unsigned int uiTextureBatchTagValue;
    static bool bBatchSubmitted;
    static NiPoint3 WorldCenter;
    static PeriodicUpdateTimer Timer;
    static unsigned int uiFrameS;
#ifdef BETAVERSION
    static unsigned int uiObjectTotalS;
    static unsigned int uiTextureTotalS;
#endif
    static unsigned int uiUpdateStageS;
    static bool bRoundToggleS;
    static bool bEnabledS;
    static bool bRestrictedS;
    static bool bNoUpgradeS;
    static TextureUpdateStage *StageA[0];
    static unsigned int uiFuncCountS;
    static SettingT<INISettingCollection> bUseTextureUpgrade;
#ifdef BETAVERSION
    unsigned int uiIterCount;
    unsigned int uiIterTotal;
    unsigned int uiProcessedCount;
    unsigned int uiFrameCount;
    const char *pStageName;
#endif
#ifdef BETAVERSION
public:
    unsigned int QIterCount() const;
    unsigned int QIterTotal() const;
    unsigned int QProcessedCount() const;
    unsigned int QFrameCount() const;
    const char *QStageName() const;
    static unsigned int QObjectTotal();
    static unsigned int QTextureTotal();
    static unsigned int QTaskTotal(unsigned int);
    static unsigned int QCurrentStageIndex();
    static unsigned int QStageCount();
    static TextureUpdateStage *GetStage(unsigned int);
protected:
    static void AddObjects(unsigned int auiObjects);
    static void AddTextures(unsigned int);
#endif
};

class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
protected:
    virtual BSVisit::BSVisitControl Run() = 0;
public:
    ProcessObjects(const char *apName, bool abDegradeAll);
    virtual ~ProcessObjects();
    virtual bool Update();
    virtual int operator()(NiTexture *apTexture);
protected:
    BSVisit::BSVisitControl UpdateRec(NiAVObject *apObject);
    void ResetFrame();
    void FinishStage();
public:
    static const unsigned int NO_ADDITIONAL_DEGRADE = 100;
protected:
    static const unsigned int TIMER_CHECK = 25;
    NiAVObject *pPlayer3d;
    NiAVObject *pPlayer3d1stPerson;
    unsigned int uiWantState;
    bool bDegradeAll;
    bool bForceUpgrade;
    bool bNoUpgrade;
    bool bCalculateWantState;
    unsigned int AdditionalDegrade;
};

class ProcessObjectsDetached : public ProcessObjects {
public:
    ProcessObjectsDetached();
private:
    virtual BSVisit::BSVisitControl Run();
};

class ProcessObjects1 : public ProcessObjects {
public:
    ProcessObjects1();
    virtual ~ProcessObjects1();
private:
    virtual BSVisit::BSVisitControl Run();
};

class ProcessObjects2 : public ProcessObjects {
public:
    ProcessObjects2();
    virtual ~ProcessObjects2();
private:
    virtual BSVisit::BSVisitControl Run();
};

class ProcessObjects3 : public ProcessObjects {
public:
    ProcessObjects3();
    virtual ~ProcessObjects3();
private:
    virtual BSVisit::BSVisitControl Run();
};

class ProcessObjects4 : public ProcessObjects {
public:
    ProcessObjects4();
    virtual ~ProcessObjects4();
private:
    virtual BSVisit::BSVisitControl Run();
};

class ProcessObjectsLOD : public ProcessObjects {
public:
    ProcessObjectsLOD();
    virtual ~ProcessObjectsLOD();
private:
    virtual BSVisit::BSVisitControl Run();
};

class ProcessObjectsGrass : public ProcessObjects {
public:
    ProcessObjectsGrass();
    virtual ~ProcessObjectsGrass();
private:
    virtual BSVisit::BSVisitControl Run();
};

class ProcessObjectsDecals : public ProcessObjects {
public:
    ProcessObjectsDecals();
private:
    virtual BSVisit::BSVisitControl Run();
};

class TextureUpdateStart : public TextureUpdateStage {
public:
    TextureUpdateStart();
    virtual bool Update();
};

class TextureUpdateDone : public TextureUpdateStage {
public:
    TextureUpdateDone();
    virtual bool Update();
};

namespace {

class ArchiveCacheEvent : public BSTEventSink<BSResource::CacheEvent>,
        public BSTSingletonSDM<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer> {
public:
    ArchiveCacheEvent();
    virtual ~ArchiveCacheEvent();
    virtual BSEventNotifyControl ProcessEvent(const BSResource::CacheEvent &, BSTEventSource<BSResource::CacheEvent> *);
};

}  // namespace

class ProcessObjectsLocal : public ProcessObjects {
public:
    ProcessObjectsLocal(NiAVObject *apRoot, bool aUndo, bool aWait);
    virtual int operator()(NiTexture *apTexture);
    BSVisit::BSVisitControl UpdateRec(NiAVObject *apObject);
    virtual BSVisit::BSVisitControl Run();
    bool QDone() const;
    void SetRoot(NiAVObject *apRoot);
    NiAVObject *QRoot() const;
    NiAVObject *pRoot;
    BSTextureStreamer::TextureModifyBatch Batch;
    bool Undo;
    bool Wait;
};
