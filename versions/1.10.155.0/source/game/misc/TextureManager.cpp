#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <windows.h>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x140d69760
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d69770 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d69770

// @f4 0x140d697b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d697c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d697c0

// @f4 0x140d69800
// ProcessObjectsCheck::ProcessObjectsCheck   texturemanager.cpp:1555
namespace f4m_140d69810 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void BSTextureStreamer_TextureModifyBatch_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d3f030[];
extern "C" void* DAT_142d3f048[];

struct Cls_140d69810 {
    void* vtable0;
    void* vtable1;
    uint8_t unk10[0x20];
    void* unk30;
    uint8_t unk38[0x18];
    uint16_t unk50;
};

struct Result_140d69810 {
    Cls_140d69810* ptr;
    uint8_t flag;
};

extern "C" Result_140d69810* ProcessObjectsCheck_ctor(Result_140d69810* self)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Cls_140d69810* obj = static_cast<Cls_140d69810*>(MemoryManager_Allocate(&DAT_1438cc980, 0x58, false, false));
    void* zero = nullptr;
    if (obj != nullptr) {
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10) = zero;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x18) = zero;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = 0;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 0x24) = 0x1000000ULL;
        obj->vtable0 = DAT_142d3f030;
        obj->vtable1 = DAT_142d3f048;
        BSTextureStreamer_TextureModifyBatch_ctor(reinterpret_cast<uint8_t*>(obj) + 0x38);
        obj->unk50 = 0;
        obj->unk30 = zero;
    } else {
        obj = static_cast<Cls_140d69810*>(zero);
    }
    self->ptr = obj;
    self->flag = 0;
    return self;
}
}   // namespace f4m_140d69810

// @f4 0x140d698b0
// ProcessObjectsCheck::~ProcessObjectsCheck   texturemanager.cpp:1557
namespace f4m_140d698c0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ProcessObjectsCheck_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x8));
        (*reinterpret_cast<void (***)(char*, uint32_t)>((value1 + 0x8)))[0]((value1 + 0x8), 1);
    }
}
}   // namespace f4m_140d698c0

// @f4 0x140d698d0
// ProcessObjectsCheck::CheckFinished   texturemanager.cpp:1582
namespace f4m_140d698e0 {
class NiAVObject;
class NiTexture;
namespace BSVisit { enum BSVisitControl; }

class TextureUpdateStage {
public:
    virtual bool Update();
    virtual BSVisit::BSVisitControl Run() = 0;
};
class BSShaderProperty {
public:
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture*) = 0;
    };
};
class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
    NiAVObject* player3D[2];
    uint32_t degradeLevel;
    bool forceDegrade;
    bool visitingPlayer;
    bool allowDegrade;
    bool useDistance;
    uint32_t extraDegradeLevels;
};
class ProcessObjectsLocal : public ProcessObjects {
public:
    NiAVObject* object;
};

extern "C" volatile uint32_t LocalTag;  // Completed local texture updates.
extern "C" uint32_t LocalTagValue;  // Queued local texture updates.

class ProcessObjectsCheck {
public:
    void Set(NiAVObject* object) {
        if (process)
            process->object = object;
        pending = false;
    }
    bool CheckFinished();

    ProcessObjectsLocal* process;
    bool pending;
};

// src: PC_PDB_2019 0x140d698e0
bool ProcessObjectsCheck::CheckFinished() {
    bool finished = !pending;
    if (!finished && process && LocalTag == LocalTagValue) {
        Set(0);
        finished = true;
    }
    return finished;
}
}   // namespace f4m_140d698e0

// @f4 0x140d69910
// ProcessObjectsCheck::Run   texturemanager.cpp:1565
namespace f4m_140d69920 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ProcessObjectsCheck_Run(char* arg0)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x8)) = 0x1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[1](value1);
}
}   // namespace f4m_140d69920

// @f4 0x140d69930
// ProcessObjectsCheck::Set   texturemanager.cpp:1571
namespace f4m_140d69940 {
// The node a wrapper forwards a value to.  src: reasoned name
struct InnerNode {
    unsigned char unknown00[0x30];
    void* value;  // +0x30
};

// A wrapper holding a node and an "active" flag.  src: reasoned name
struct NodeWrapper {
    InnerNode* node;  // +0x00
    bool active;      // +0x08
};

// Publishes a value to the node (when there is one) and clears the flag.
// src: reasoned name
void NodeWrapper_SetValue(NodeWrapper* self, void* value)
{
    if (self->node)
        self->node->value = value;
    self->active = false;
}
}   // namespace f4m_140d69940

// @f4 0x140d69950
// ProcessObjectsCheck::QReady   texturemanager.cpp:1561
namespace f4m_140d69960 {
struct FUN_140d69960_Data
{
    uint8_t unk00[0x30];
    void*   object; // 0x30
};

// Reasoned: whether not disabled (0x08) and the data (0x00) holds an object.
struct FUN_140d69960_Ref
{
    bool ProcessObjectsCheck_QReady() const;

    FUN_140d69960_Data* data;     // 0x00
    bool                disabled; // 0x08
};

bool FUN_140d69960_Ref::ProcessObjectsCheck_QReady() const
{
    if (!disabled && data && data->object)
        return true;
    return false;
}
}   // namespace f4m_140d69960

// @f4 0x140d69980
// Main::EnableTextureUpdate   texturemanager.cpp:1326
namespace f4m_140d69990 {
extern unsigned char TextureUpdateStage_bRestrictedS;
extern unsigned char TextureUpdateStage_bEnabledS;

void Main_EnableTextureUpdate()
{
    TextureUpdateStage_bEnabledS = 1;
    TextureUpdateStage_bRestrictedS = 0;
}
}   // namespace f4m_140d69990

// @f4 0x140d699a0
// Main::InitTextureUpdate   texturemanager.cpp:1335
namespace f4m_140d699b0 {
// src: PC_PDB_2019 0x140d699b0
class Main {
public:
    static void InitTextureUpdate();
};

// src: PDB 1.10.155
extern unsigned char DAT_142d3eff8[];   // vftable of the archive-cache event sink
extern int DAT_143791e48;               // iTextureDegradeDistance0
extern int DAT_143791e60;               // iTextureDegradeDistance1
extern int DAT_143791e78;               // iTextureUpgradeDistance0
extern int DAT_143791e90;               // iTextureUpgradeDistance1
extern float DAT_145ac65a8;             // fLevelDistancesDegrade[0]
extern float DAT_145ac65ac;             // fLevelDistancesDegrade[1]
extern float DAT_145ac65b0;             // fLevelDistancesUpgrade[0]
extern float DAT_145ac65b4;             // fLevelDistancesUpgrade[1]
extern unsigned char TextureUpdateStage_pTextureBatchForce[];   // pTextureBatchForce
extern unsigned char* TextureUpdateStage_pCurTextureBatch;    // pCurTextureBatch
extern unsigned char TextureUpdateStage_TextureBatch[];   // the streamer's texture batch

// src: PDB 1.10.155  (anonymous namespace)
struct ArchiveCacheEvent {
    void* __vftable;
};

extern ArchiveCacheEvent* DAT_145ac66b0;  // pinstanceS
extern ArchiveCacheEvent DAT_145ac66c0;   // the static instance buffer
extern unsigned char DAT_143791ed0[];     // CellWatcher

// src: PC_PDB_2019 0x141caed50
void BSTextureStreamer_CreateTextureModifyBatchNoLimit(unsigned char* pBatch);
// src: PC_PDB_2019 0x141b886a0
void* BSResource_QCacheEventSource();
// src: PC_PDB_2019 0x140d6c290  (BSTEventSource<BSResource::CacheEvent>::RegisterSink)
void BSTEventSource_RegisterSink(void* source, ArchiveCacheEvent* sink);
// src: PC_PDB_2019 0x140100da0  (CellAttachDetachEventSource::RegisterSink)
void CellAttachDetachEventSource_RegisterSink(unsigned char* sink);

void Main::InitTextureUpdate()
{
    BSTextureStreamer_CreateTextureModifyBatchNoLimit(TextureUpdateStage_pTextureBatchForce);
    TextureUpdateStage_pCurTextureBatch = TextureUpdateStage_TextureBatch;
    DAT_145ac65a8 = (float)DAT_143791e48;
    DAT_145ac65ac = (float)DAT_143791e60;
    DAT_145ac65b0 = (float)DAT_143791e78;
    DAT_145ac65b4 = (float)DAT_143791e90;
    if (DAT_145ac66b0 == nullptr) {
        DAT_145ac66b0 = &DAT_145ac66c0;
        DAT_145ac66c0.__vftable = DAT_142d3eff8;
        BSTEventSource_RegisterSink(BSResource_QCacheEventSource(), &DAT_145ac66c0);
        DAT_145ac66b0 = &DAT_145ac66c0;
    }
    CellAttachDetachEventSource_RegisterSink(DAT_143791ed0);
}
}   // namespace f4m_140d699b0

// @f4 0x140d69a70
// Main::ShutdownTextureUpdate   texturemanager.cpp:1350
namespace f4m_140d69a80 {
// Objects whose first virtual slot releases them with a flags argument.
struct TextureBatchSink
{
    virtual void release(int flags) = 0;
};

extern "C" unsigned char TextureUpdateStage_bBatchSubmitted;
extern "C" volatile unsigned TextureUpdateStage_uiTextureBatchTag;
extern "C" unsigned __int64 TextureUpdateStage_pCurTextureBatch;
extern "C" unsigned TextureUpdateStage_uiTextureBatchTagValue;
extern "C" unsigned TextureUpdateStage_uiUpdateStageS;
extern "C" TextureBatchSink* DAT_145ac66b0;
extern "C" unsigned char DAT_143791ed0[];
extern "C" TextureBatchSink* TextureUpdateStage_pTextureBatchForce;

void BSTextureStreamer_ReleaseBatch(unsigned __int64 batch);
void TextureUpdateStage_StartOver();
void ResetAllToggles_f();
void CellAttachDetachEventSource_UnregisterSink(const void* sink);

// src: PC_PDB_2019 0x140d69a80
void Main_ShutdownTextureUpdate()
{
    if (TextureUpdateStage_bBatchSubmitted == 0 || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue)
    {
        BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_bBatchSubmitted = 0;
    }
    TextureUpdateStage_StartOver();
    ResetAllToggles_f();
    TextureBatchSink* pending = DAT_145ac66b0;
    TextureUpdateStage_uiUpdateStageS = 0;
    if (pending != nullptr)
    {
        pending->release(0);
        DAT_145ac66b0 = nullptr;
    }
    CellAttachDetachEventSource_UnregisterSink(DAT_143791ed0);
    TextureBatchSink* forced = TextureUpdateStage_pTextureBatchForce;
    if (forced != nullptr)
    {
        forced->release(1);
    }
    TextureUpdateStage_pTextureBatchForce = nullptr;
}
}   // namespace f4m_140d69a80

// @f4 0x140d69b20
// Main::ResetTextureUpdate   texturemanager.cpp:1362
namespace f4m_140d69b30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Timer;

// The periodic task's state.  src: reasoned name
extern bool TextureUpdateStage_bBatchSubmitted;
extern volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern Timer* TextureUpdateStage_pCurTextureBatch;
extern uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern uint32_t TextureUpdateStage_uiUpdateStageS;

void BSTextureStreamer_ReleaseBatch(Timer* timer);
void TextureUpdateStage_StartOver();
void ResetAllToggles_f();

// Restarts the periodic task when it is idle or has run out, then runs the update steps.
class Main
{
public:
    static void ResetTextureUpdate();
};

// src: PC_PDB_2019 0x140d69b30
void Main::ResetTextureUpdate()
{
    if (!TextureUpdateStage_bBatchSubmitted || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue) {
        BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_bBatchSubmitted = false;
    }
    TextureUpdateStage_StartOver();
    ResetAllToggles_f();
    TextureUpdateStage_uiUpdateStageS = 0;
}
}   // namespace f4m_140d69b30

// @f4 0x140d69b90
// Main::UpdateTextures   texturemanager.cpp:1260
namespace f4m_140d69ba0 {
extern uint32_t DAT_145ac6630;
extern volatile long DAT_145ac6634;
extern float DAT_143791e18;

extern "C" uint32_t (*imp_GetCurrentThreadId)();

void TextureUpdateStage_Update(float afTime);

class Main {
public:
    static void UpdateTextures(float afTime);
};

// src: PC_PDB_2019 0x140d69ba0
void Main::UpdateTextures(float afTime)
{
    uint32_t threadId = imp_GetCurrentThreadId();
    if (DAT_145ac6630 == threadId) {
        _InterlockedIncrement(&DAT_145ac6634);
    } else {
        long oldCount = 0;
        bool acquired = _InterlockedCompareExchange(&DAT_145ac6634, 1, oldCount) == oldCount;
        if (!acquired)
            return;
        DAT_145ac6630 = threadId;
        _mm_mfence();
    }

    if (0.0f < afTime) {
    } else {
        afTime = DAT_143791e18;
    }
    TextureUpdateStage_Update(afTime);

    long count = DAT_145ac6634;
    long newCount = count - 1;
    if (newCount == 0) {
        DAT_145ac6630 = newCount;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145ac6634, newCount, count);
    } else {
        _InterlockedDecrement(&DAT_145ac6634);
    }
}
}   // namespace f4m_140d69ba0

// @f4 0x140d69c30
// Main::ForceUpdateTextures   texturemanager.cpp:1371
namespace f4m_140d69c40 {
class Main
{
public:
    static void ForceUpdateTextures();
    static void UpdateTextures(float aDelta);
};

class TextureUpdateStage
{
public:
    static void Reset();
    static void WaitBatch();
};

namespace BSTextureStreamer
{
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& aBatch);
bool SubmitBatch(TextureModifyBatch& aBatch);
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern unsigned int DAT_145ac6630;
extern volatile long DAT_145ac6634;
extern bool DAT_145ac65b8;
extern bool TextureUpdateStage_bNoUpgradeS;
extern bool DAT_1436d4dc8;
extern bool TextureUpdateStage_bBatchSubmitted;
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pTextureBatchForce;
extern const float DAT_142c553b0;

void ResetAllToggles_f();

// src: PC_PDB_2019 0x140d69c40
void Main::ForceUpdateTextures()
{
    unsigned int threadId = GetCurrentThreadId();
    if (DAT_145ac6630 == threadId)
    {
        _InterlockedIncrement(&DAT_145ac6634);
    }
    else
    {
        bool acquired = _InterlockedCompareExchange(&DAT_145ac6634, 1, 0) == 0;
        if (!acquired)
            return;
        DAT_145ac6630 = threadId;
        _mm_mfence();
    }
    DAT_145ac65b8 = true;
    TextureUpdateStage::Reset();

    bool wasEnabled = TextureUpdateStage_bNoUpgradeS;
    if (DAT_1436d4dc8 == false)
        wasEnabled = false;
    TextureUpdateStage_bNoUpgradeS = wasEnabled;

    if (TextureUpdateStage_bBatchSubmitted == false || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue)
    {
        BSTextureStreamer::ReleaseBatch(*TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        unsigned int cleared = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_uiTextureBatchTagValue = cleared;
        TextureUpdateStage_bBatchSubmitted = false;
    }
    BSTextureStreamer::TextureModifyBatch* saved = TextureUpdateStage_pCurTextureBatch;
    TextureUpdateStage_pCurTextureBatch = TextureUpdateStage_pTextureBatchForce;
    ResetAllToggles_f();
    Main::UpdateTextures(DAT_142c553b0);
    bool submitted = BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
    TextureUpdateStage_bBatchSubmitted = TextureUpdateStage_bBatchSubmitted | submitted;
    TextureUpdateStage::WaitBatch();

    long count = DAT_145ac6634;
    long after = count - 1;
    TextureUpdateStage_pCurTextureBatch = saved;
    DAT_145ac65b8 = false;
    if (after == 0)
    {
        DAT_145ac6630 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145ac6634, 0, count);
    }
    else
        _InterlockedDecrement(&DAT_145ac6634);
}
}   // namespace f4m_140d69c40

// @f4 0x140d69d70
// Main::ForceDegradeAllTextures   texturemanager.cpp:1416
namespace f4m_140d69d80 {
// src: PC_PDB_2019 0x140d69d80
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

namespace BSGraphics {
class Texture {
public:
    char pad[0x3d];
    unsigned char degradeLevel;
};
class Renderer {
public:
    unsigned int GetTextureMaxDegradeLevel(const Texture* t) const;
    Texture* TextureDegrade(Texture* t, unsigned int level, bool b);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSSpinLock DAT_145ac6630;

struct TexNode {
    char pad0[0x18];
    unsigned int flags;
    char pad1c[0x1c];
    BSGraphics::Texture* tex;
    unsigned char level;
};
struct TexNode2 : TexNode {};
struct TexLink {
    char pad0[0x28];
    TexLink* next;
};
extern TexNode* NiTexture_ms_pkHead;

class Main {
public:
    static void ForceDegradeAllTextures();
};

void Main::ForceDegradeAllTextures()
{
    unsigned long tid = GetCurrentThreadId();
    BSSpinLock& lk = DAT_145ac6630;
    if (lk.owningThread == tid) {
        _InterlockedIncrement((long*)&lk.lockCount);
    } else {
        bool got = _InterlockedCompareExchange((long*)&lk.lockCount, 1, 0) == 0;
        if (!got) return;
        lk.owningThread = tid;
        _mm_mfence();
    }
    for (TexNode* p = NiTexture_ms_pkHead; p; p = *(TexNode**)((char*)p + 0x28)) {
        unsigned int f = p->flags;
        if (((unsigned char)(f >> 6) & 1) && !((unsigned char)(f >> 4) & 1) && !((unsigned char)(f >> 10) & 1)) {
            BSGraphics::Texture* t = p->tex;
            if (t) {
                unsigned int lvl = BSGraphics_gRenderer.GetTextureMaxDegradeLevel(t);
                if (lvl > 3) lvl = 3;
                if (p->tex->degradeLevel < lvl) {
                    p->level = (unsigned char)lvl;
                    BSGraphics_gRenderer.TextureDegrade(t, lvl, true);
                }
            }
        }
    }
    lk.Unlock();
}
}   // namespace f4m_140d69d80

// @f4 0x140d69e90
// Main::ForceUpgradeTextures   texturemanager.cpp:1608
namespace f4m_140d69ea0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class NiAVObject;

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1, kSkip = 2 };
}

namespace BSTextureStreamer {
class TextureModifyBatch {
public:
    TextureModifyBatch() throw();
    virtual ~TextureModifyBatch() throw();
private:
    uint8_t unk008[0x10];
};
}

class TextureUpdateStage {
public:
    virtual void Reserved0() throw() {}
};

namespace BSShaderProperty {
class ForEachVisitor {
public:
    virtual void Reserved0() throw() {}
};
}

struct QwordPair { __m128i v; QwordPair() : v(_mm_setzero_si128()) {} };

class ProcessObjectsLocal : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
public:
    ProcessObjectsLocal() throw()
        : unk030(), uiCount(0), uiFlags(0x01000000), uiPad(0)
    {
    }
    virtual BSVisit::BSVisitControl Run() throw();

    QwordPair unk030;
    uint32_t uiCount;
    uint32_t uiFlags;
    uint32_t uiPad;
    NiAVObject* pRoot;
    BSTextureStreamer::TextureModifyBatch kBatch;
    bool bUndo;
    bool bWait;
};

struct ThreadLock {
    uint32_t owningThread;
    volatile long lockCount;

    void Lock() throw()
    {
        const uint32_t uiThread = GetCurrentThreadId();
        if (owningThread == uiThread) {
            _InterlockedIncrement(&lockCount);
        } else {
            uint32_t uiSpins = 0;
            while (_InterlockedCompareExchange(&lockCount, 1, 0) != 0) {
                if (uiSpins < 10000) {
                    ++uiSpins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            owningThread = uiThread;
            _mm_mfence();
        }
    }
    void Unlock() throw()
    {
        const long count = lockCount;
        const long remaining = count - 1;
        if (remaining == 0) {
            owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        } else {
            _InterlockedDecrement(&lockCount);
        }
    }
};

extern ThreadLock DAT_145ac6630;

struct Main {
    static void ForceUpgradeTextures(NiAVObject* apRoot, bool aUndo, bool aWait) throw();
};

// src: PC_PDB_2019 0x140d69ea0
void Main::ForceUpgradeTextures(NiAVObject* apRoot, bool aUndo, bool aWait) throw()
{
    DAT_145ac6630.Lock();
    ProcessObjectsLocal pol;
    pol.bUndo = aUndo;
    pol.bWait = aWait;
    pol.pRoot = apRoot;
    pol.Run();
    DAT_145ac6630.Unlock();
}
}   // namespace f4m_140d69ea0

// @f4 0x140d6a000
// Main::UpgradeTexturesAndCheck   texturemanager.cpp:1597
namespace f4m_140d6a010 {
// addr: 0x140d6a010
// src: reasoned from PC_PDB_2019 0x140d6a010 (Main::UpgradeTexturesAndCheck)

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct SpinLock_140d6a010 {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Backoff_140d6a010 {
    uint32_t n;
    Backoff_140d6a010() : n(0) {}
    void Wait()
    {
        if (n < 10000) {
            ++n;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct Target_140d6a010 {
    virtual void Slot0();
    virtual void Slot1();
    uint8_t pad[0x28];
    void* pData;
};

struct ProcessObjectsCheck_140d6a010 {
    static bool Main_UpgradeTexturesAndCheck(ProcessObjectsCheck_140d6a010& arProcess);

    Target_140d6a010* pTarget;
    bool bDone;
};

extern SpinLock_140d6a010 DAT_145ac6630;

bool ProcessObjectsCheck_140d6a010::Main_UpgradeTexturesAndCheck(ProcessObjectsCheck_140d6a010& arProcess)
{
    if (!arProcess.bDone && arProcess.pTarget && arProcess.pTarget->pData) {
        SpinLock_140d6a010& kLock = DAT_145ac6630;
        uint32_t tid = GetCurrentThreadId();
        if (kLock.owningThread == tid) {
            _InterlockedIncrement(&kLock.lockCount);
        } else {
            Backoff_140d6a010 kBackoff;
            while (_InterlockedCompareExchange(&kLock.lockCount, 1, 0) != 0) {
                kBackoff.Wait();
            }
            kLock.owningThread = tid;
            _mm_mfence();
        }
        arProcess.bDone = true;
        arProcess.pTarget->Slot1();
        long count = kLock.lockCount;
        long remaining = count - 1;
        if (remaining == 0) {
            kLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&kLock.lockCount, 0, count);
        } else {
            _InterlockedDecrement(&kLock.lockCount);
        }
    }
    return arProcess.bDone;
}
}   // namespace f4m_140d6a010

// @f4 0x140d6a1d0
// <lambda_16a078ab6a70c506624d12a5c41b4f86>::operator()   texturemanager.cpp:105
namespace f4m_140d6a1e0 {
void ResetToggle(void*, void*);

int lambda_16a078ab_op_call(void* apArg1, void* apArg2)
{
    ResetToggle(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140d6a1e0

// @f4 0x140d6a1f0
// <lambda_16a078ab6a70c506624d12a5c41b4f86>::<helper_func_cdecl>   texturemanager.cpp:108
namespace f4m_140d6a200 {
void ResetToggle();

int lambda_16a078ab()
{
    ResetToggle();
    return 1;
}
}   // namespace f4m_140d6a200

// @f4 0x140d6a220
// TextureUpdateStage::Reset   texturemanager.cpp:1243
namespace f4m_140d6a230 {
struct Timer;

// The periodic task's state.  src: reasoned name
extern bool TextureUpdateStage_bBatchSubmitted;
extern volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern Timer* TextureUpdateStage_pCurTextureBatch;
extern uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern uint32_t TextureUpdateStage_uiUpdateStageS;

void BSTextureStreamer_ReleaseBatch(Timer* timer);
void TextureUpdateStage_StartOver();
void ResetAllToggles_f();

// Restarts the periodic task when it is idle or has run out, then runs the update steps.
void TextureUpdateStage_Reset()
{
    if (!TextureUpdateStage_bBatchSubmitted || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue) {
        BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_bBatchSubmitted = false;
    }
    TextureUpdateStage_StartOver();
    ResetAllToggles_f();
    TextureUpdateStage_uiUpdateStageS = 0;
}
}   // namespace f4m_140d6a230

// @f4 0x140d6a3f0
// TextureUpdateStage::WaitBatch   texturemanager.cpp:1226
namespace f4m_140d6a400 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

namespace BSTextureStreamer {
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& batch);
}

extern uint8_t TextureUpdateStage_bBatchSubmitted;
extern volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;

void TextureUpdateStage_WaitBatch()
{
    uint32_t spins = 0;
    bool done = false;
    while (!done) {
        if (!TextureUpdateStage_bBatchSubmitted || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue) {
            done = true;
            continue;
        }
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    BSTextureStreamer::ReleaseBatch(*TextureUpdateStage_pCurTextureBatch);
    TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag = 0;
    TextureUpdateStage_bBatchSubmitted = 0;
}
}   // namespace f4m_140d6a400

// @f4 0x140d6a4a0
// `anonymous namespace'::ResetAllToggles   texturemanager.cpp:368
namespace f4m_140d6a4b0 {
extern "C" void ResetToggle(void* obj);
extern "C" int BSPortalGraph_GetAlwaysRenderArrayCount(void* obj);
extern "C" void* BSPortalGraph_GetAlwaysRenderAt(void* obj, uint32_t index);

extern "C" void* Main_pObjectLOD;
extern "C" void* Main_pLandLOD;
extern "C" void* BSShaderManager_St;
extern "C" void* DAT_1458d0a98;
extern "C" uint8_t TextureUpdateStage_bRoundToggleS;

struct Cls_140d6a4b0 {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[2];
    uint16_t unk132;
    uint8_t unk134[0x104];
    void* unk238;
};

struct Cls_140d6a4b0_b {
    uint8_t unk00[0x60];
    Cls_140d6a4b0* unk60;
};

extern "C" void ResetAllToggles_f()
{
    ResetToggle(Main_pObjectLOD);
    ResetToggle(Main_pLandLOD);

    Cls_140d6a4b0* rdi = static_cast<Cls_140d6a4b0*>(BSShaderManager_St);
    uint32_t ebx = 0;
    if (rdi != nullptr) {
        if (rdi->unk132 > 8) {
            ResetToggle(rdi->unk128[8]);
        }
        if (rdi->unk132 > 9) {
            ResetToggle(rdi->unk128[9]);
        }
        void* rsi = rdi->unk238;
        if (rsi != nullptr) {
            uint32_t edi = ebx;
            if (BSPortalGraph_GetAlwaysRenderArrayCount(rsi) != 0) {
                do {
                    void* item = BSPortalGraph_GetAlwaysRenderAt(rsi, edi);
                    ResetToggle(item);
                    ++edi;
                } while (edi < static_cast<uint32_t>(BSPortalGraph_GetAlwaysRenderArrayCount(rsi)));
            }
        }
    }

    Cls_140d6a4b0_b* rax = static_cast<Cls_140d6a4b0_b*>(DAT_1458d0a98);
    Cls_140d6a4b0* rdi2 = rax->unk60;
    if (static_cast<uint16_t>(ebx) < rdi2->unk132) {
        uint32_t count;
        do {
            ResetToggle(rdi2->unk128[ebx]);
            count = rdi2->unk132;
            ++ebx;
        } while (ebx < count);
    }

    TextureUpdateStage_bRoundToggleS = 1;
}
}   // namespace f4m_140d6a4b0

// @f4 0x140d6a620
// <lambda_5c1e66f347a12cace4af13a51a8c249e>::<lambda_5c1e66f347a12cace4af13a51a8c249e>   texturemanager.cpp:705
namespace f4m_140d6a630 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_5c1e66f3_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140d6a630

// @f4 0x140d6a640
// <lambda_5c1e66f347a12cace4af13a51a8c249e>::operator()   texturemanager.cpp:705
namespace f4m_140d6a650 {
int ProcessObjects_UpdateRec(void* object);

struct Context
{
    uint32_t* unknown000;
    void* unknown008;
};

bool lambda_5c1e66f3_op_call(Context* context)
{
    int result = ProcessObjects_UpdateRec(context->unknown008);
    *context->unknown000 = result;
    return *context->unknown000 == 0;
}
}   // namespace f4m_140d6a650

// @f4 0x140d6a690
// <lambda_2968b4ade5b29c1bbab81950a5a539e8>::operator()   texturemanager.cpp:720
namespace f4m_140d6a6a0 {
int ProcessObjects_UpdateRec(void* object);

struct Context
{
    uint32_t* unknown000;
    void* unknown008;
};

bool lambda_2968b4ad_op_call(Context* context)
{
    int result = ProcessObjects_UpdateRec(context->unknown008);
    *context->unknown000 = result;
    return *context->unknown000 == 0;
}
}   // namespace f4m_140d6a6a0

// @f4 0x140d6a6e0
// `ProcessObjectsDecals::Run'::`2'::DoDecal::operator()   texturemanager.cpp:1062
namespace f4m_140d6a6f0 {
// addr: 0x140d6a6f0
// src: reasoned from the shipped code, names from PC_PDB_2019
// src: PC_PDB_2019 0x140d6a6f0
// `ProcessObjectsDecals::Run'::`2'::DoDecal::operator() (Game/Misc/TextureManager.cpp): sets the degrade level for
// the decal's position, then hands each of its (up to 10) textures to the texture processor until it says stop.

class NiPoint3;
class BSTempEffect;

// src: PC_PDB_2019 (NiRefObject, only what this function uses)
class NiTexture_140d6a6f0
{
public:
    virtual ~NiTexture_140d6a6f0();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: Gamebryo NiPointer
template <class T>
class NiPointer_140d6a6f0
{
public:
    NiPointer_140d6a6f0() : m_pObject(0) {}
    ~NiPointer_140d6a6f0() throw()
    {
        T* pObject = m_pObject;
        if (pObject) {
            long newCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (newCount == 0)
                pObject->DeleteThis();
        }
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    // src: PC_PDB_2019 (RHandleType<Entry<NiPointer<NiTexture>, ...>, EntryDB<BSTextureDB::DBTraits>>, opaque here)
    struct TextureHandle_140d6a6f0
    {
        void* pEntry;
    };
}

// BSTextureDB::GetTextureFromHandle(NiPointer<NiTexture>&, RHandleType<...>&)
void BSTextureDB_GetTextureFromHandle(NiPointer_140d6a6f0<NiTexture_140d6a6f0>& arTexture, BSResource::TextureHandle_140d6a6f0& arHandle) throw();

namespace BSDeferredDecal
{
    // src: PC_PDB_2019 (BSDFDecal, only what this function uses)
    class BSDFDecal_140d6a6f0
    {
    public:
        char pad000[0x10];
        BSResource::TextureHandle_140d6a6f0 hTextures[10];  // 010
        char pad060[0x40];
        NiPoint3* pPositionDummy;                  // never used; position starts at 0xa0
    };
}

// src: PC_PDB_2019
class BGSDecalManager_140d6a6f0
{
public:
    BSDeferredDecal::BSDFDecal_140d6a6f0* BGSDecalManager_GetDecal(BSTempEffect* apEffect) const throw();  // GetDecal
};

extern BGSDecalManager_140d6a6f0* DAT_1458d4660;  // BGSDecalManager::pinstanceS

// src: PC_PDB_2019
unsigned int GetDesiredDegradeLevel(const NiPoint3& arPosition, float afDistance) throw();

// The texture processor the decal textures are handed to (vtable slot 1 takes one texture).
class TextureProcessor_140d6a6f0
{
public:
    virtual ~TextureProcessor_140d6a6f0();
    virtual int Process(NiTexture_140d6a6f0* apTexture) throw();
};

// src: PC_PDB_2019 (ProcessObjectsDecals, only what this function uses)
struct ProcessObjectsDecals_140d6a6f0
{
    char pad00[0x8];
    TextureProcessor_140d6a6f0 kProcessor;   // 08
    char pad10[0x10];
    unsigned int uiDegradeLevel;   // 20
};

// src: PC_PDB_2019 (`ProcessObjectsDecals::Run'::`2'::DoDecal, the local functor)
struct DoDecal_140d6a6f0
{
    int f_2_DoDecal_op_call(BSTempEffect* apDecal) throw();

    ProcessObjectsDecals_140d6a6f0* pProcess;  // 00
    int iResult;                     // 08
};

int DoDecal_140d6a6f0::f_2_DoDecal_op_call(BSTempEffect* apDecal) throw()
{
    BSDeferredDecal::BSDFDecal_140d6a6f0* pDecal = DAT_1458d4660->BGSDecalManager_GetDecal(apDecal);
    pProcess->uiDegradeLevel = GetDesiredDegradeLevel(*(const NiPoint3*)((char*)pDecal + 0xa0), 0.0f);
    for (unsigned int i = 0; i < 10; ++i) {
        if (iResult != 1)
            break;
        NiPointer_140d6a6f0<NiTexture_140d6a6f0> sptex;
        BSTextureDB_GetTextureFromHandle(sptex, pDecal->hTextures[i]);
        iResult = pProcess->kProcessor.Process(sptex.get());
    }
    return iResult;
}
}   // namespace f4m_140d6a6f0

// @f4 0x140d6a790
// <lambda_a5847fce980cbd43a2fe2943bdd945a1>::operator()   texturemanager.cpp:1509
namespace f4m_140d6a7a0 {
struct Target;
void ProcessObjectsLocal_UpdateRec(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a5847fce_op_call(Target** slot)
{
    ProcessObjectsLocal_UpdateRec(*slot);
    return 1;
}
}   // namespace f4m_140d6a7a0

// @f4 0x140d6a7c0
// <lambda_3a5b564d10b33a6bd4c3af0f24a959de>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d6a7d0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a5b564d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d6a7d0

// @f4 0x140d6a840
// <lambda_6826966675712269716c34eee5654ac1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d6a850 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_68269666_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d6a850

// @f4 0x140d6a8d0
// <lambda_a0ba410c8a59429abaeca7fb1dfedf07>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d6a8e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a0ba410c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d6a8e0

// @f4 0x140d6a8f0
// <lambda_a0ba410c8a59429abaeca7fb1dfedf07>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d6a900 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_a0ba410c(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d6a900

// @f4 0x140d6a940
// <lambda_ee346209e5ded71fb15c53612a04f7ff>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d6a950 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d6a950 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d6a950 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d6a950* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140d6a950* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ee346209_op_call(void* context, Entry140d6a950** item)
{
    EntryManager140d6a950* manager = DAT_1438ccfd0;
    Entry140d6a950* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d6a950

// @f4 0x140d6a990
// <lambda_ee346209e5ded71fb15c53612a04f7ff>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d6a9a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ee346209(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d6a9a0

// @f4 0x140d6aa60
// Find<BSTEventSink<BSResource::CacheEvent> *,ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *,BSTEventSink<BSResource::CacheEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSResource::CacheEvent>    bstarrayalg.h:197
namespace f4m_140d6aa70 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d6aa70

// @f4 0x140d6aab0
// Find<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSResource::CacheEvent> *>   bstarrayalg.h:220
namespace f4m_140d6aac0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d6aac0

// @f4 0x140d6ab00
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`ProcessObjectsDecals::Run'::`2'::DoDecal>   bstarray.h:712
namespace f4m_140d6ab10 {
struct Item;
struct Context;

uint32_t f_2_DoDecal_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = f_2_DoDecal_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140d6ab10

// @f4 0x140d6ab70
// NiNode::ForEachChild<<lambda_16a078ab6a70c506624d12a5c41b4f86> >   ninode.inl:64
namespace f4m_140d6ac00 {
struct Item_140d6ac00;

struct Owner_140d6ac00
{
    char pad00[0x128];
    Item_140d6ac00** items;     // 0x128
    uint16_t pad130;
    uint16_t count;             // 0x132

    int NiNode_ForEachChild();
};

void ResetToggle(Item_140d6ac00* item);

int Owner_140d6ac00::NiNode_ForEachChild()
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= count)
            done = true;
        else
        {
            if (items[i])
                ResetToggle(items[i]);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_140d6ac00

// @f4 0x140d6abc0
// NiNode::ForEachChild<<lambda_2968b4ade5b29c1bbab81950a5a539e8> >   ninode.inl:64
namespace f4m_140d6ab80 {
extern "C" int32_t ProcessObjects_UpdateRec(void* self, void* param);

struct FUN_140d6ab80_Struct {
    uint8_t unk00[0x128];
    void** unk128;
    uint16_t unk130;
    uint16_t unk132;
};

extern "C" uint32_t NiNode_ForEachChild_2(FUN_140d6ab80_Struct* self, void** param)
{
    uint32_t result = 1;
    uint32_t i = 0;
    while (i < self->unk132) {
        void* ptr = self->unk128[i];
        if (ptr != nullptr) {
            int32_t val = ProcessObjects_UpdateRec(param[1], ptr);
            *(int32_t*)param[0] = val;
            result = (*(int32_t*)param[0] == 0) ? 1 : 0;
        }
        ++i;
        if (result == 1) {
            continue;
        }
        break;
    }
    return result;
}
}   // namespace f4m_140d6ab80

// @f4 0x140d6ac40
// NiNode::ForEachChild<<lambda_5c1e66f347a12cace4af13a51a8c249e> >   ninode.inl:64
namespace f4m_140d6ac50 {
extern "C" int32_t ProcessObjects_UpdateRec(void* self, void* param);

struct FUN_140d6ab80_Struct {
    uint8_t unk00[0x128];
    void** unk128;
    uint16_t unk130;
    uint16_t unk132;
};

extern "C" uint32_t NiNode_ForEachChild_3(FUN_140d6ab80_Struct* self, void** param)
{
    uint32_t result = 1;
    uint32_t i = 0;
    while (i < self->unk132) {
        void* ptr = self->unk128[i];
        if (ptr != nullptr) {
            int32_t val = ProcessObjects_UpdateRec(param[1], ptr);
            *(int32_t*)param[0] = val;
            result = (*(int32_t*)param[0] == 0) ? 1 : 0;
        }
        ++i;
        if (result == 1) {
            continue;
        }
        break;
    }
    return result;
}
}   // namespace f4m_140d6ac50

// @f4 0x140d6acc0
// NiNode::ForEachChild<<lambda_a5847fce980cbd43a2fe2943bdd945a1> >   ninode.inl:64
namespace f4m_140d6acd0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// An object in the scene graph.  src: RTTI
class NiAVObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode {
public:
    // NiNode::ForEachChild<_lambda_a5847fce980cbd43a2fe2943bdd945a1_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_4(F& functor);

    uint8_t pad00[0x120];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// src: modding community (Buffout 4 PDB, name)
class ProcessObjectsLocal {
public:
    // ProcessObjectsLocal::UpdateRec  // src: modding community (Buffout 4 PDB)
    void ProcessObjectsLocal_UpdateRec(NiAVObject* object);
};

// _lambda_a5847fce980cbd43a2fe2943bdd945a1_: updates each child (its type has no name in C++).
struct UpdateChildA5847fce {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        self->ProcessObjectsLocal_UpdateRec(child);
        return BSContainer::kContinue;
    }

    ProcessObjectsLocal* self;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_4<UpdateChildA5847fce>(UpdateChildA5847fce& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_140d6acd0

// @f4 0x140d6ad40
// IsInArray<BSTEventSink<BSResource::CacheEvent> *,ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent> *,BSTEventSink<BSResource::CacheEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSResource::CacheEv   bstarrayalg.h:305
namespace f4m_140d6ad50 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::CacheEvent>*, BSTEventSink<BSResource::CacheEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_CacheEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_CacheEvent* a, const BSTEventSinkBSResource_CacheEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_CacheEventPtrArray& array, BSTEventSinkBSResource_CacheEvent*& key, BSTEventSinkBSResource_CacheEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSResource_CacheEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d6ad50

// @f4 0x140d6ada0
// IsInArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSResource::CacheEvent> *>   bstarrayalg.h:310
namespace f4m_140d6adb0 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_CacheEventPtrArray& array, BSTEventSinkBSResource_CacheEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_CacheEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d6adb0

// @f4 0x140d6ae80
// `anonymous namespace'::ArchiveCacheEvent::ArchiveCacheEvent   texturemanager.cpp:1280
namespace f4m_140d6ae90 {
extern "C" void* DAT_142d3efe0;
extern "C" void* DAT_142d3eff8;
extern "C" void* DAT_145ac66b0;
extern "C" void* BSResource_QCacheEventSource();
extern "C" void BSTEventSource_RegisterSink(void* a, void* b);

struct ArchiveCacheEvent_140d6ae90 {
    void* vtable;
    uint64_t unk08;
};

extern "C" ArchiveCacheEvent_140d6ae90* ArchiveCacheEvent_ctor(ArchiveCacheEvent_140d6ae90* self)
{
    self->vtable = &DAT_142d3efe0;
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145ac66b0 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145ac66b0 = nullptr;
    }
    self->vtable = &DAT_142d3eff8;
    void* r = BSResource_QCacheEventSource();
    BSTEventSource_RegisterSink(r, self);
    return self;
}
}   // namespace f4m_140d6ae90

// @f4 0x140d6b0c0
// ProcessObjectsLocal::ProcessObjectsLocal   texturemanager.cpp:1451
namespace f4m_140d6b0d0 {
void BSTextureStreamer_TextureModifyBatch_ctor(char*);
extern char DAT_142d3f030[];
extern char DAT_142d3f048[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ProcessObjectsLocal_ctor(char* arg0, char* arg1, uint8_t arg2, uint8_t arg3)
{
    *reinterpret_cast<char**>((arg0 + 0x24)) = reinterpret_cast<char*>(0x1000000);
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x38) - 0x38)) = DAT_142d3f030;
    *reinterpret_cast<char**>(((arg0 + 0x38) - 0x30)) = DAT_142d3f048;
    BSTextureStreamer_TextureModifyBatch_ctor((arg0 + 0x38));
    *reinterpret_cast<uint8_t*>((arg0 + 0x50)) = arg2;
    *reinterpret_cast<uint8_t*>((arg0 + 0x51)) = arg3;
    *reinterpret_cast<char**>((arg0 + 0x30)) = arg1;
    return arg0;
}
}   // namespace f4m_140d6b0d0

// @f4 0x140d6b1b0
// `anonymous namespace'::ArchiveCacheEvent::~ArchiveCacheEvent   texturemanager.cpp:1281
namespace f4m_140d6b1c0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145ac66b0;
extern void* DAT_142d3eff8[];
extern void* DAT_142d3efe0[];
unsigned __int64 BSResource_QCacheEventSource();
void BSTEventSource_UnregisterSink(unsigned __int64, Object*);

void ArchiveCacheEvent_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d3eff8;
	unsigned __int64 r0 = BSResource_QCacheEventSource();
	BSTEventSource_UnregisterSink(r0, apThis);
	DAT_145ac66b0 = 0;
	apThis->pVtable = DAT_142d3efe0;
}
}   // namespace f4m_140d6b1c0

// @f4 0x140d6b330
// ProcessObjectsLocal::~ProcessObjectsLocal
namespace f4m_140d6b340 {
void BSTextureStreamer_TextureModifyBatch_dtor(char*);
extern char DAT_142d3ec88[];
extern char DAT_142d3ee10[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ProcessObjectsLocal_dtor(char* arg0)
{
    BSTextureStreamer_TextureModifyBatch_dtor((arg0 + 0x38));
    *reinterpret_cast<char**>(arg0) = DAT_142d3ee10;
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142d3ec88;
}
}   // namespace f4m_140d6b340

// @f4 0x140d6b390
// ProcessObjects::operator()   texturemanager.cpp:526
namespace f4m_140d6b3a0 {
class NiAVObject;
class NiTexture;

namespace BSGraphics
{
    // src: PC_PDB_2019 renderer declarations. The current degrade level is inferred from its use.
    class Texture
    {
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned int : 32;
        unsigned char : 8;

    public:
        unsigned char degradeLevel;
    };

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* texture, unsigned int& width, unsigned int& height);
        unsigned int GetTextureMaxDegradeLevel(const Texture* texture) const;
    };

    extern Renderer gRenderer;
}

namespace BSResource
{
    class Stream;
}

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefCount> class BSTSmartPointer;

template<>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
    BSResource::Stream* pObject;
};

// src: RTTI and PC_PDB_2019 NiTexture layout
class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
};

// src: PC_PDB_2019 base classes and fields
class TextureUpdateStage
{
public:
    virtual ~TextureUpdateStage();
};

class BSShaderProperty
{
public:
    class ForEachVisitor
    {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture* apTexture);
    };
};

class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor
{
public:
    virtual int operator()(NiTexture* apTexture);

    NiAVObject* pPlayer3d;
    NiAVObject* pPlayer3d1stPerson;
    unsigned int uiWantState;
    bool bDegradeAll;
    bool bForceUpgrade;
    bool bNoUpgrade;
    bool bCalculateWantState;
    unsigned int AdditionalDegrade;
};

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 batch function declarations
    struct TextureModifyBatch;
    bool TryAddToBatch(TextureModifyBatch& batch, NiTexture* texture, volatile unsigned int* limit,
                       unsigned int& count, unsigned int degradeLevel);
    bool SubmitBatch(TextureModifyBatch& batch);
}

extern bool DAT_145ac65b8; // src: PC_PDB_2019 bForcedUpdate
extern bool DAT_143791e30;
extern bool TextureUpdateStage_bBatchSubmitted;
extern bool TextureUpdateStage_bRoundToggleS;
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;

// src: reasoned names from the texture flags' use
enum TextureFlags
{
    kInModifyBatch = 1 << 4,
    kUpdatePass = 1 << 5,
    kAllowAdditionalDegrade = 1 << 6,
    kForcedUpgrade = 1 << 7
};

// src: PC_PDB_2019 0x140d6b3a0
int ProcessObjects::operator()(NiTexture* apTexture)
{
    int result = 1;
    if (!apTexture)
        return result;

    if (BSGraphics::Texture* rendererTexture = apTexture->pRendererTexture)
    {
        const bool allowAdditionalDegrade = (apTexture->uiFlags & kAllowAdditionalDegrade) != 0;
        if (allowAdditionalDegrade || rendererTexture->degradeLevel > 0)
        {
            const unsigned int currentDegradeLevel = rendererTexture->degradeLevel;
            unsigned int wantedDegradeLevel = uiWantState;
            if (allowAdditionalDegrade)
            {
                const unsigned int additionalDegrade = AdditionalDegrade;
                if (additionalDegrade < 100)
                {
                    unsigned int h, w;
                    BSGraphics::gRenderer.GetTextureDimensions(rendererTexture, w, h);
                    wantedDegradeLevel += additionalDegrade;
                }
            }

            bool useMaxDegradeLevel = false;
            if (DAT_145ac65b8 && DAT_143791e30)
            {
                const unsigned int nameLength = apTexture->m_kName.QLength();
                if (nameLength > 6)
                {
                    const char* name = apTexture->m_kName.QString();
                    const char suffixSeparator = name[static_cast<size_t>(nameLength) - 6];
                    // Q14: Express the single permitted separator as a character range.
                    if (suffixSeparator >= '_' && static_cast<unsigned char>(suffixSeparator) == '_')
                    {
                        const char suffix = name[static_cast<size_t>(nameLength) - 5];
                        useMaxDegradeLevel = suffix == 'N' || suffix == 'S' || suffix == 'n' || suffix == 's';
                    }
                }
            }

            unsigned int degradeLevel;
            if (useMaxDegradeLevel)
            {
                degradeLevel = BSGraphics::gRenderer.GetTextureMaxDegradeLevel(rendererTexture);
            }
            else
            {
                degradeLevel = BSGraphics::gRenderer.GetTextureMaxDegradeLevel(rendererTexture);
                if (wantedDegradeLevel < degradeLevel)
                    degradeLevel = wantedDegradeLevel;
            }

            const unsigned int flags = apTexture->uiFlags;
            const bool updatePass = (flags >> 5) & 1;
            if (updatePass == TextureUpdateStage_bRoundToggleS)
            {
                const unsigned int previousDegradeLevel = apTexture->DesiredDegradeLevel;
                if (previousDegradeLevel < degradeLevel)
                    degradeLevel = previousDegradeLevel;
            }

            const bool inModifyBatch = (flags >> 4) & 1;
            if (!inModifyBatch &&
                ((!bNoUpgrade && currentDegradeLevel > degradeLevel) || rendererTexture->degradeLevel < degradeLevel))
            {
                if (BSTextureStreamer::TryAddToBatch(*TextureUpdateStage_pCurTextureBatch, apTexture, &TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, degradeLevel))
                {
                    apTexture->uiFlags |= kInModifyBatch;
                    apTexture->DesiredDegradeLevel = static_cast<unsigned char>(degradeLevel);
                    if (bForceUpgrade)
                        apTexture->uiFlags |= kForcedUpgrade;
                }
                else
                {
                    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
                    result = 0;
                }
            }
            else
            {
                // Q14: Evaluate the batch flag again on the path where no texture was added.
                const bool alreadyQueued = (flags >> 4) & 1;
                if (alreadyQueued && apTexture->DesiredDegradeLevel > degradeLevel)
                    apTexture->DesiredDegradeLevel = static_cast<unsigned char>(degradeLevel);
            }

            if (TextureUpdateStage_bRoundToggleS)
                apTexture->uiFlags |= kUpdatePass;
            else
                apTexture->uiFlags &= ~kUpdatePass;
        }
    }
    return result;
}
}   // namespace f4m_140d6b3a0

// @f4 0x140d6b580
// ProcessObjectsLocal::operator()   texturemanager.cpp:1456
namespace f4m_140d6b590 {
// addr: 0x140d6b590
// src: PC_PDB_2019 0x140d6b590
// ProcessObjectsLocal call operator, texture manager


class NiAVObject;
class NiObject_140d6b590 { public: virtual ~NiObject_140d6b590(); unsigned long long refCount; };
namespace BSGraphics { struct Texture_140d6b590 { char pad[0x3d]; unsigned char ready; }; }

// src: reasoned, layout from public symbols
class NiTexture : public NiObject_140d6b590 {
public:
    bool GetFlag(int n) const { return ((uiFlags >> n) & 1) != 0; }
    void SetFlag(int n, bool b) { if (b) uiFlags |= (1u << n); else uiFlags &= ~(1u << n); }
    void* m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    BSGraphics::Texture_140d6b590* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
};

struct TextureModifyBatch_140d6b590 { char pad[24]; };
bool BSTextureStreamer_TryAddToBatch(TextureModifyBatch_140d6b590& b, NiTexture* t, unsigned int* a, unsigned int& c, unsigned int d);
bool BSTextureStreamer_SubmitBatch(TextureModifyBatch_140d6b590& b);
void BSTextureStreamer_BeginBatch(TextureModifyBatch_140d6b590& b);

extern unsigned int LocalTag;
extern unsigned int LocalTagValue;

class ProcessObjects_140d6b590 { public: virtual ~ProcessObjects_140d6b590(); virtual int operator()(NiTexture* t); char pad[32]; };

// src: PC_PDB_2019 0x140d6b590
class ProcessObjectsLocal : public ProcessObjects_140d6b590 {
public:
    NiAVObject* pRoot;
    TextureModifyBatch_140d6b590 Batch;
    bool Undo;
    bool Wait;
    virtual int ProcessObjectsLocal_op_call(NiTexture* apTexture);
};

int ProcessObjectsLocal::ProcessObjectsLocal_op_call(NiTexture* apTexture) {
    if (apTexture) {
        if (Undo) {
            apTexture->SetFlag(6, apTexture->GetFlag(11));
        }
        if (apTexture->GetFlag(6) || apTexture->pRendererTexture->ready > 0) {
            unsigned int level = Undo ? apTexture->SavedDegradeLevel : 0;
            if (!apTexture->GetFlag(4)) {
                if (BSTextureStreamer_TryAddToBatch(Batch, apTexture, &LocalTag, LocalTagValue, level)) {
                    if (!Undo) {
                        apTexture->SavedDegradeLevel = apTexture->DesiredDegradeLevel;
                        apTexture->SetFlag(11, apTexture->GetFlag(6));
                        apTexture->SetFlag(6, false);
                    }
                    apTexture->SetFlag(4, true);
                    apTexture->DesiredDegradeLevel = (unsigned char)level;
                } else {
                    BSTextureStreamer_SubmitBatch(Batch);
                    BSTextureStreamer_BeginBatch(Batch);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140d6b590

// @f4 0x140d6b700
// BSTEventSink<BSResource::CacheEvent>::`scalar deleting destructor'
namespace f4m_140d6b710 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    class CacheEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VCacheEvent@BSResource@@@@)
template <>
class BSTEventSink<BSResource::CacheEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSResource::CacheEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSResource::CacheEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSResource::CacheEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d6b710

// @f4 0x140d6b750
// `anonymous namespace'::ArchiveCacheEvent::`scalar deleting destructor'
namespace f4m_140d6b760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3efe0[];
extern unsigned char DAT_142d3eff8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145ac66b0;
void* BSTEventSource_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_QCacheEventSource(Object*, int);

void* ArchiveCacheEvent_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3eff8;
    void* result = BSResource_QCacheEventSource(apArg1, apArg2);
    BSTEventSource_UnregisterSink(result, apArg1);
    DAT_145ac66b0 = 0;
    apArg1->m0 = DAT_142d3efe0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d6b760

// @f4 0x140d6b7d0
// `anonymous namespace'::CellDetachWatcher::`scalar deleting destructor'
namespace f4m_140d6b7e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CellAttachDetachEvent;

// src: RTTI (BSTEventSink<CellAttachDetachEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* CellDetachWatcher_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<CellAttachDetachEvent>::CellDetachWatcher_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d6b7e0

// @f4 0x140d6b820
// BSShaderProperty::ForEachVisitor::`scalar deleting destructor'
namespace f4m_140d6b830 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachVisitor@BSShaderProperty@@)
class BSShaderProperty {
public:
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor() {}
    };
};

// src: RTTI (slot 0 of BSShaderProperty::ForEachVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSShaderProperty::ForEachVisitor* object, unsigned int flags)
{
    object->BSShaderProperty::ForEachVisitor::~ForEachVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d6b830

// @f4 0x140d6b870
// ProcessObjects1::`scalar deleting destructor'
namespace f4m_140d6b880 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6b880(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6b880

// @f4 0x140d6b8d0
// ProcessObjects2::`scalar deleting destructor'
namespace f4m_140d6b8e0 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6b8e0(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6b8e0

// @f4 0x140d6b930
// ProcessObjects3::`scalar deleting destructor'
namespace f4m_140d6b940 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6b940(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6b940

// @f4 0x140d6b990
// ProcessObjects4::`scalar deleting destructor'
namespace f4m_140d6b9a0 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6b9a0(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6b9a0

// @f4 0x140d6b9f0
// ProcessObjects::`scalar deleting destructor'
namespace f4m_140d6ba00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d3ec88[];
extern char DAT_142d3ee10[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ProcessObjects_scalar_deleting_destructor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d3ee10;
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142d3ec88;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140d6ba00

// @f4 0x140d6ba50
// ProcessObjectsDecals::`scalar deleting destructor'
namespace f4m_140d6ba60 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6ba60(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6ba60

// @f4 0x140d6bab0
// ProcessObjectsDetached::`scalar deleting destructor'
namespace f4m_140d6bac0 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6bac0(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6bac0

// @f4 0x140d6bb10
// ProcessObjectsGrass::`scalar deleting destructor'
namespace f4m_140d6bb20 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6bb20(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6bb20

// @f4 0x140d6bb70
// ProcessObjectsLOD::`scalar deleting destructor'
namespace f4m_140d6bb80 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6bb80(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6bb80

// @f4 0x140d6bbd0
// ProcessObjectsLocal::`scalar deleting destructor'
namespace f4m_140d6bbe0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// ProcessObjects (src: RTTI)
struct ProcessObjects {
    const void* const* vtable;
    const void* const* vtable08;
    char unknown10[0x28];
    char member38[8];
};

// src: RTTI vtable ??_7ProcessObjects@@6B@
extern const void* const DAT_142d3ee10[];
// src: RTTI vtable ??_7ForEachVisitor@BSShaderProperty@@6B@
extern const void* const DAT_142d3ec88[];
void BSTextureStreamer_TextureModifyBatch_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the ProcessObjects vtable)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    BSTextureStreamer_TextureModifyBatch_dtor(object->member38);
    object->vtable = DAT_142d3ee10;
    object->vtable08 = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6bbe0

// @f4 0x140d6bc40
// BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d6bc50 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d6bc50

// @f4 0x140d6bcb0
// BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d6bcc0 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_CacheEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_CacheEvent*));
}
}   // namespace f4m_140d6bcc0

// @f4 0x140d6bd40
// TextureUpdateStage::CheckStop   texturemanager.cpp:309
namespace f4m_140d6bd50 {
extern int64_t TextureUpdateStage_Timer;
extern int64_t DAT_145ac6650;
extern uint32_t DAT_145ac6658;
extern bool DAT_145ac665c;

int64_t BSPrecisionTimer_GetTimer();

bool TextureUpdateStage_CheckStop(uint32_t checkInterval)
{
    bool expired = DAT_145ac665c;
    if (!expired && ++DAT_145ac6658 >= checkInterval)
    {
        DAT_145ac6658 = 0;
        const int64_t elapsed = BSPrecisionTimer_GetTimer() - TextureUpdateStage_Timer;
        expired = elapsed > DAT_145ac6650;
        DAT_145ac665c = expired;
    }
    return expired;
}
}   // namespace f4m_140d6bd50

// @f4 0x140d6bda0
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::ArchiveCacheEvent>::Create   bstsingleton.h:217
namespace f4m_140d6bdb0 {
extern void* DAT_142d3eff8[]; // ??_7ArchiveCacheEvent@?A0x7dc506ac@@6B@

// src: RTTI (ArchiveCacheEvent sink in an anonymous namespace): a static event sink object.
struct ArchiveCacheEvent_140d6bdb0
{
    void** vtable;
};

extern ArchiveCacheEvent_140d6bdb0  DAT_145ac66c0; // the sink
extern ArchiveCacheEvent_140d6bdb0* DAT_145ac66b0; // pointer to it

void* BSResource_QCacheEventSource(); // event source
void  BSTEventSource_RegisterSink(void* source, ArchiveCacheEvent_140d6bdb0* sink); // register

// Builds the static sink and registers it with the event source.
ArchiveCacheEvent_140d6bdb0* BSTSingletonSDMOpStaticBuffer_Create()
{
    DAT_145ac66b0 = &DAT_145ac66c0;
    DAT_145ac66c0.vtable = DAT_142d3eff8;
    BSTEventSource_RegisterSink(BSResource_QCacheEventSource(), &DAT_145ac66c0);
    return &DAT_145ac66c0;
}
}   // namespace f4m_140d6bdb0

// @f4 0x140d6be00
// TextureUpdateStage::DestroyTextureModifyBatchForce   texturemanager.cpp:239
namespace f4m_140d6be10 {
// Destroys the singleton at TextureUpdateStage_pTextureBatchForce (virtual deleting destructor) and clears the pointer.

class Singleton140d6be10
{
public:
	virtual void* DeleteThis(uint32_t a_flags);
};

extern Singleton140d6be10* TextureUpdateStage_pTextureBatchForce;

void TextureUpdateStage_DestroyTextureModifyBatchForce()
{
	if (TextureUpdateStage_pTextureBatchForce)
		TextureUpdateStage_pTextureBatchForce->DeleteThis(1);
	TextureUpdateStage_pTextureBatchForce = 0;
}
}   // namespace f4m_140d6be10

// @f4 0x140d6be40
// TextureUpdateStage::DetermineDegradeParameters   texturemanager.cpp:357
namespace f4m_140d6be50 {
struct Object;
struct Object2;

struct Object
{
    uint32_t pad0[296];
    uint8_t m128;
    char pad129[0x95f];
    int8_t me00;
};

struct Object2
{
    virtual void vf0();
    virtual void vf3();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual float vf7();
};

extern Object* pPlayer;
extern float DAT_143791ea8;
extern bool TextureUpdateStage_bNoUpgradeS;

static __forceinline void Help_1(float result)
{
    TextureUpdateStage_bNoUpgradeS = 0;
    if (result >= DAT_143791ea8)
    {
        TextureUpdateStage_bNoUpgradeS = 1;
    }
}

void TextureUpdateStage_DetermineDegradeParameters()
{
    union { Object* textureManager; unsigned char pad_1[8]; }; textureManager = pPlayer;
    if (((&textureManager->me00)[0] & 0x10) == 0)
    {
        auto t1 = (uint8_t*)textureManager;
        float result = ((Object2*)(t1 + 0x128))->vf7();
        Help_1(result);
    }
    else
    {
        TextureUpdateStage_bNoUpgradeS = 1;
    }
}
}   // namespace f4m_140d6be50

// @f4 0x140d6be80
// TextureUpdateStage::EndBatch   texturemanager.cpp:214
namespace f4m_140d6be90 {
extern uint8_t TextureUpdateStage_bBatchSubmitted;
extern void* TextureUpdateStage_pCurTextureBatch;

uint8_t BSTextureStreamer_SubmitBatch(void*);

void TextureUpdateStage_EndBatch()
{
    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer_SubmitBatch(TextureUpdateStage_pCurTextureBatch);
}
}   // namespace f4m_140d6be90

// @f4 0x140d6bf00
// BSTSingletonSDM<`anonymous namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d6bf10 {
extern const unsigned char DAT_142d3eff8[];
extern unsigned __int64 DAT_145ac66b0;
extern unsigned __int64 DAT_145ac66c0;

void* BSResource_QCacheEventSource();
void BSTEventSource_RegisterSink(void* source, void* sink);

// BSTSingletonSDM<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer>::InitSDM  // src: PDB 1.10.155
void BSTSingletonSDM_InitSDM()
{
    if (DAT_145ac66b0 == 0)
    {
        DAT_145ac66b0 = (unsigned __int64)&DAT_145ac66c0;
        DAT_145ac66c0 = (unsigned __int64)DAT_142d3eff8;
        void* eventSource = BSResource_QCacheEventSource();
        BSTEventSource_RegisterSink(eventSource, &DAT_145ac66c0);
        DAT_145ac66b0 = (unsigned __int64)&DAT_145ac66c0;
    }
}
}   // namespace f4m_140d6bf10

// @f4 0x140d6bf50
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::ArchiveCacheEvent> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d6bf60 {
extern "C" void* DAT_142d3eff8;
extern "C" void* DAT_145ac66b0;
extern "C" void* DAT_145ac66c0;
extern "C" void* BSResource_QCacheEventSource();
extern "C" void BSTEventSource_RegisterSink(void* a, void* b);

extern "C" void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145ac66b0 != nullptr) {
        return;
    }
    void* rbx = &DAT_145ac66c0;
    DAT_145ac66b0 = rbx;
    DAT_145ac66c0 = &DAT_142d3eff8;
    void* rax = BSResource_QCacheEventSource();
    BSTEventSource_RegisterSink(rax, rbx);
    DAT_145ac66b0 = rbx;
}
}   // namespace f4m_140d6bf60

// @f4 0x140d6bfc0
// BSTSingletonSDM<`anonymous namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d6bfd0 {
// `anonymous_namespace'::ArchiveCacheEvent: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_ArchiveCacheEvent {
public:
    virtual ~Anonymous_namespace_ArchiveCacheEvent();
};

extern Anonymous_namespace_ArchiveCacheEvent* g_145ac66b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_ArchiveCacheEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_ArchiveCacheEventSDM::KillSDM()
{
    if (g_145ac66b0) {
        g_145ac66b0->~Anonymous_namespace_ArchiveCacheEvent();
        g_145ac66b0 = nullptr;
    }
}
}   // namespace f4m_140d6bfd0

// @f4 0x140d6bff0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::ArchiveCacheEvent> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d6c000 {
// `anonymous_namespace'::ArchiveCacheEvent: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_ArchiveCacheEvent {
public:
    virtual ~Anonymous_namespace_ArchiveCacheEvent();
};

extern Anonymous_namespace_ArchiveCacheEvent* g_145ac66b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::ArchiveCacheEvent>>>
struct Anonymous_namespace_ArchiveCacheEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_ArchiveCacheEventSDMBase::KillSDM()
{
    if (g_145ac66b0) {
        g_145ac66b0->~Anonymous_namespace_ArchiveCacheEvent();
        g_145ac66b0 = nullptr;
    }
}
}   // namespace f4m_140d6c000

// @f4 0x140d6c020
// BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d6c030 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_CacheEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_CacheEvent*));
}
}   // namespace f4m_140d6c030

// @f4 0x140d6c060
// `anonymous namespace'::ArchiveCacheEvent::ProcessEvent   texturemanager.cpp:1288
namespace f4m_140d6c070 {
enum BSEventNotifyControl
{
	kContinue = 0,
	kStop = 1
};

namespace BSResource
{
	struct CacheEvent
	{
		unsigned int eType;
		unsigned int unk04;
		BSFixedString* pName;
		float fProgress;
	};
}

template <class T> class BSTEventSource;

extern unsigned char TextureUpdateStage_bRestrictedS;
extern unsigned char TextureUpdateStage_bEnabledS;
extern unsigned int DAT_145ac66a8;
extern BSFixedString DAT_145ac66a0;
void ProcessEvent_8_destroy_textures();
void BSFixedString_ctor(BSFixedString* apString, const char* apText);
int atexit(void (*)());

class ArchiveCacheEvent
{
public:
	virtual BSEventNotifyControl ProcessEvent(const BSResource::CacheEvent& arEvt, BSTEventSource<BSResource::CacheEvent>* apSource);
};

// src: PC_PDB_2019 0x140d6c070
BSEventNotifyControl ArchiveCacheEvent::ProcessEvent(const BSResource::CacheEvent& arEvt, BSTEventSource<BSResource::CacheEvent>* apSource)
{
	BSEventNotifyControl result = kContinue;
	switch (arEvt.eType) {
	case 1:
		if (100.0f > arEvt.fProgress)
			return result;
		if (!(DAT_145ac66a8 & 1)) {
			DAT_145ac66a8 |= 1;
			BSFixedString_ctor(&DAT_145ac66a0, "DATA\\SKYRIM - TEXTURES.BSA");
			atexit(ProcessEvent_8_destroy_textures);
		}
		{
			unsigned char found = TextureUpdateStage_bEnabledS;
			if (arEvt.pName->pData == DAT_145ac66a0.pData)
				found = 1;
			TextureUpdateStage_bEnabledS = found;
		}
		return result;
	case 4:
		TextureUpdateStage_bRestrictedS = (unsigned char)result;
		return result;
	default:
		return result;
	}
}
}   // namespace f4m_140d6c070

// @f4 0x140d6c0f0
// `anonymous namespace'::CellDetachWatcher::ProcessEvent   texturemanager.cpp:83
namespace f4m_140d6c100 {
// src: RTTI (CellDetachWatcher, anonymous namespace). Virtual slot 1, the event handler: for event kind 3 about a
// reference that still has a parent cell (TESObjectCELL_Get3D), queues the reference's form id in one of two lists
// (DAT_145ac6600, 0x18 bytes each) chosen by bit 43 of the cell's flags (+0x108). Always continues (returns 0).

struct TESObjectCELL140d6c100
{
    bool IsBit43Set() const { return (cellFlags >> 43) & 1; }

    char unk000[0x108];
    uint64_t cellFlags;   // 108
};

struct TESObjectREFR140d6c100
{
    TESObjectCELL140d6c100* TESObjectCELL_Get3D();   // parent cell

    char unk00[0x14];
    uint32_t formID;   // 14
};

struct FormIDList140d6c100
{
    void AddUnique(const uint32_t& formID);

    char data[0x18];
};

extern FormIDList140d6c100 DAT_145ac6600[2];

struct CellDetachEvent140d6c100
{
    TESObjectREFR140d6c100* reference;   // 00
    uint32_t kind;                       // 08
};

class CellDetachWatcher140d6c100
{
public:
    virtual ~CellDetachWatcher140d6c100();
    virtual int ProcessEvent(const CellDetachEvent140d6c100& event, void* source);   // slot 1
};

int CellDetachWatcher140d6c100::ProcessEvent(const CellDetachEvent140d6c100& event, void* source)
{
    if (event.kind == 3 && event.reference->TESObjectCELL_Get3D()) {
        uint32_t formID = event.reference->formID;
        DAT_145ac6600[!event.reference->TESObjectCELL_Get3D()->IsBit43Set()].AddUnique(formID);
    }
    return 0;
}
}   // namespace f4m_140d6c100

// @f4 0x140d6c280
// BSTEventSource<BSResource::CacheEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d6c290 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d6c290

// @f4 0x140d6c430
// BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d6c440 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d6c440

// @f4 0x140d6c490
// TextureUpdateStage::ResetBatch   texturemanager.cpp:268
namespace f4m_140d6c4a0 {
extern "C" void* TextureUpdateStage_pCurTextureBatch;
extern "C" void BSTextureStreamer_ReleaseBatch(void* p);
extern "C" volatile uint32_t TextureUpdateStage_uiTextureBatchTag;
extern "C" uint32_t TextureUpdateStage_uiTextureBatchTagValue;
extern "C" volatile uint8_t TextureUpdateStage_bBatchSubmitted;

void TextureUpdateStage_ResetBatch()
{
    BSTextureStreamer_ReleaseBatch(TextureUpdateStage_pCurTextureBatch);
    TextureUpdateStage_uiTextureBatchTag = 0;
    TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
    TextureUpdateStage_bBatchSubmitted = 0;
}
}   // namespace f4m_140d6c4a0

// @f4 0x140d6c4d0
// ProcessObjects::ResetFrame   texturemanager.cpp:750
namespace f4m_140d6c4e0 {
class FUN_140d6c4e0_Player {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void* GetHand(bool left);
};

struct FUN_140d6c4e0_Object {
    char unknown0[0x10];
    void* first;
    void* second;
    uint32_t state;

    void ProcessObjects_ResetFrame();
};

extern FUN_140d6c4e0_Player* pPlayer;

// Resets the state and caches both hand objects from the player.
void FUN_140d6c4e0_Object::ProcessObjects_ResetFrame()
{
    state = 0;
    first = pPlayer->GetHand(false);
    second = pPlayer->GetHand(true);
}
}   // namespace f4m_140d6c4e0

// @f4 0x140d6c530
// ProcessObjects1::Run   texturemanager.cpp:866
namespace f4m_140d6c540 {
extern void* Main_pObjectLOD;
void ProcessObjects_UpdateRec(void*, void*);

void ProcessObjects1_Run(void* apArg1)
{
    ProcessObjects_UpdateRec(apArg1, Main_pObjectLOD);
}
}   // namespace f4m_140d6c540

// @f4 0x140d6c540
// ProcessObjects2::Run   texturemanager.cpp:887
namespace f4m_140d6c550 {
uint64_t ProcessObjects_UpdateRec(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSShaderManager_St;

uint64_t ProcessObjects2_Run(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = BSShaderManager_St;
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x132);
        if (!(value2 <= 8)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x40);
            return ProcessObjects_UpdateRec(arg1, value4, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140d6c550

// @f4 0x140d6c570
// ProcessObjects3::Run   texturemanager.cpp:916
namespace f4m_140d6c580 {
uint64_t ProcessObjects_UpdateRec(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSShaderManager_St;

uint64_t ProcessObjects3_Run(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = BSShaderManager_St;
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x132);
        if (!(value2 <= 9)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x48);
            return ProcessObjects_UpdateRec(arg1, value4, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140d6c580

// @f4 0x140d6cc40
// ProcessObjectsDetached::Run   texturemanager.cpp:796
namespace f4m_140d6cc50 {
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}
using BSVisit::BSVisitControl;

class MemoryLevelManager {
public:
    char header[0x10];
    bool bLowMemory;
};
template <class T> class BSTSingletonImplicit {
public:
    static T &QInstance() throw();
};

namespace BSGraphics {
class Texture {
public:
    char data[0x3d];
    unsigned char ucDegradeLevel;
};
}

class NiTexture {
public:
    virtual ~NiTexture() throw();
    unsigned int uiRefCount;
    const char *name;
    unsigned int uiFlags;
    NiTexture *prev;
    NiTexture *next;
    void *stream;
    BSGraphics::Texture *rendererTexture;
    signed char desiredDegradeLevel;

    enum { kQueued = 4, kVisited = 5, kWantDegrade = 6, kLocked = 10 };
    bool TestFlag(unsigned int auiBit) const throw() { return ((uiFlags >> auiBit) & 1) != 0; }
    void SetFlag(unsigned int auiBit) throw() { uiFlags |= 1u << auiBit; }
};

namespace BSTextureStreamer {
struct TextureModifyBatch;
bool TryAddToBatch(TextureModifyBatch &arBatch, NiTexture *apTexture, volatile unsigned int *apTag,
                   unsigned int &aruiTagValue, unsigned int aPriorityOffset) throw();
bool SubmitBatch(TextureModifyBatch &arBatch) throw();
}

extern bool TextureUpdateStage_bNoUpgradeS, TextureManagerDoDetachedDegrades, DAT_143791ec0, DAT_145ac65b8, TextureUpdateStage_bRoundToggleS, TextureUpdateStage_bBatchSubmitted;
extern NiTexture *NiTexture_ms_pkHead;
extern BSTextureStreamer::TextureModifyBatch *TextureUpdateStage_pCurTextureBatch;
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;

class TextureUpdateStage {
public:
    virtual ~TextureUpdateStage();
    virtual BSVisitControl Run() = 0;
};
class ProcessObjects : public TextureUpdateStage {};
class ProcessObjectsDetached : public ProcessObjects {
private:
    virtual BSVisitControl Run();
};

// src: PC_PDB_2019 0x140d6cc50
BSVisitControl ProcessObjectsDetached::Run() {
    BSVisitControl eResult = BSVisit::Continue;
    bool bLowMemory = TextureUpdateStage_bNoUpgradeS || BSTSingletonImplicit<MemoryLevelManager>::QInstance().bLowMemory;
    if (TextureManagerDoDetachedDegrades && DAT_143791ec0 && (bLowMemory || DAT_145ac65b8)) {
        for (NiTexture *ptexture = NiTexture_ms_pkHead; ptexture; ptexture = ptexture->next) {
            BSGraphics::Texture *prenderer = ptexture->rendererTexture;
            if (prenderer && ptexture->TestFlag(NiTexture::kVisited) != TextureUpdateStage_bRoundToggleS &&
                ptexture->TestFlag(NiTexture::kWantDegrade) && !ptexture->TestFlag(NiTexture::kQueued) &&
                !ptexture->TestFlag(NiTexture::kLocked) && prenderer->ucDegradeLevel < 3) {
                if (!BSTextureStreamer::TryAddToBatch(*TextureUpdateStage_pCurTextureBatch, ptexture, &TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, 3)) {
                    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
                    eResult = BSVisit::Stop;
                    break;
                }
                if (bLowMemory)
                    ptexture->desiredDegradeLevel = 3;
                ptexture->SetFlag(NiTexture::kQueued);
            } else if (prenderer && ptexture->TestFlag(NiTexture::kVisited) != TextureUpdateStage_bRoundToggleS &&
                       !ptexture->TestFlag(NiTexture::kWantDegrade) && !ptexture->TestFlag(NiTexture::kQueued) &&
                       !ptexture->TestFlag(NiTexture::kLocked) && prenderer->ucDegradeLevel > 0) {
                if (!BSTextureStreamer::TryAddToBatch(*TextureUpdateStage_pCurTextureBatch, ptexture, &TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, 0)) {
                    TextureUpdateStage_bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*TextureUpdateStage_pCurTextureBatch);
                    eResult = BSVisit::Stop;
                    break;
                }
                ptexture->desiredDegradeLevel = 0;
                ptexture->SetFlag(NiTexture::kQueued);
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140d6cc50

// @f4 0x140d6cde0
// ProcessObjectsGrass::Run   texturemanager.cpp:1027
namespace f4m_140d6cdf0 {
class NiAVObject;

// src: modding community (NiNode: the child array storage at +0x128 and its size at +0x132)
struct GrassRootNode {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;  // 128
    uint16_t unk130;
    uint16_t childCount;    // 132
};

// src: reasoned layout. The scene holder whose +0x60 is the grass root node.
struct GrassSceneHolder {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    GrassRootNode* root;    // 60
};

// src: reasoned layout. The settings object whose +0x58 switches the grass pass mode.
struct GrassSettings {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* override;         // 58
};

extern GrassSettings* tes_f;
extern GrassSceneHolder* DAT_1458d0a98;

// src: RTTI (.?AVProcessObjectsGrass@@); fields from this function
class ProcessObjectsGrass {
public:
    virtual ~ProcessObjectsGrass();

    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t mode;  // 20
};

void ProcessObjects_UpdateRec(ProcessObjectsGrass* process, NiAVObject* object);  // processes one object

// src: RTTI (slot 1 of ProcessObjectsGrass's vtable) and a reasoned name. Picks the pass mode, then processes every
// child of the grass root node.
uint32_t Run(ProcessObjectsGrass* process)
{
    process->mode = tes_f->override ? 3 : 0;
    GrassRootNode* root = DAT_1458d0a98->root;
    for (uint32_t i = 0; i < root->childCount; ++i) {
        NiAVObject* child = root->children[i];
        if (child) {
            ProcessObjects_UpdateRec(process, child);
        }
    }
    return 0;
}
}   // namespace f4m_140d6cdf0

// @f4 0x140d6ce60
// ProcessObjectsLOD::Run   texturemanager.cpp:982
namespace f4m_140d6ce70 {
class NiAVObject;

namespace BSVisit {
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };
}

class ProcessObjects {
protected:
    BSVisit::BSVisitControl UpdateRec(NiAVObject* obj);
public:
    __forceinline BSVisit::BSVisitControl CallUpdateRec(NiAVObject* obj) {
        return UpdateRec(obj);
    }

    uint8_t pad00[0x20];
    int32_t mode;
};

extern "C" {
extern uint8_t BGSTerrainManager_bUpgradeLODTextures;
extern uint8_t BGSTerrainManager_bDegradeLODTextures;
extern NiAVObject* Main_pLandLOD;
}

extern "C" BSVisit::BSVisitControl ProcessObjectsLOD_Run(ProcessObjects* self) {
    self->mode = -1;
    BSVisit::BSVisitControl res = BSVisit::kContinue;
    if (BGSTerrainManager_bDegradeLODTextures) {
        self->mode = 2;
    }
    if (BGSTerrainManager_bUpgradeLODTextures) {
        self->mode = 0;
    }
    if (self->mode != -1) {
        res = self->CallUpdateRec(Main_pLandLOD);
        if (res == BSVisit::kContinue) {
            BGSTerrainManager_bUpgradeLODTextures = 0;
            BGSTerrainManager_bDegradeLODTextures = 0;
        }
    }
    return res;
}
}   // namespace f4m_140d6ce70

// @f4 0x140d6cec0
// ProcessObjectsLocal::Run   texturemanager.cpp:1520
namespace f4m_140d6ced0 {
class NiAVObject;

extern volatile unsigned int LocalTag;
extern unsigned int LocalTagValue;

namespace BSVisit {
enum BSVisitControl {
	kContinue = 0,
	kStop = 1
};
}

namespace BSTextureStreamer {
struct TextureModifyBatch {
	void* pData;
	uint64_t unk08;
	uint64_t unk10;
};
void BeginBatch(TextureModifyBatch& arBatch);
bool SubmitBatch(TextureModifyBatch& arBatch);
}

struct SpinWait {
	SpinWait() : uiCount(0) {}
	void Wait()
	{
		if (uiCount < 10000) {
			++uiCount;
			Sleep(0);
		} else
			Sleep(1);
	}
	unsigned int uiCount;
};

class ProcessObjectsLocal {
public:
	virtual BSVisit::BSVisitControl Run();
	BSVisit::BSVisitControl UpdateRec(NiAVObject* apObject);

	char unk08[0x18];
	unsigned int uiProcessed;
	unsigned int unk24;
	uint64_t unk28;
	NiAVObject* pRoot;
	BSTextureStreamer::TextureModifyBatch Batch;
	bool Undo;
	bool Wait;
};

// src: PC_PDB_2019 0x140d6ced0
BSVisit::BSVisitControl ProcessObjectsLocal::Run()
{
	if (pRoot) {
		uiProcessed = 0;
		LocalTag = 0;
		LocalTagValue = 0;
		BSTextureStreamer::BeginBatch(Batch);
		UpdateRec(pRoot);
		BSTextureStreamer::SubmitBatch(Batch);
		SpinWait kWait;
		while (Wait && LocalTag != LocalTagValue)
			kWait.Wait();
	}
	return BSVisit::kContinue;
}
}   // namespace f4m_140d6ced0

// @f4 0x140d6d010
// TextureUpdateStage::StartOver   texturemanager.cpp:317
namespace f4m_140d6d020 {
// Sub-object at 0x128 of the player object; slot 7 returns the current speed.
class TextureUpdateSource
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual float GetValue();
};

// The player object the stage follows; only the members this function reads.
struct PlayerObject
{
    char pad_0000[0xd0];        // 0x0
    NiPoint3 Location;          // 0xd0: the reference's world location
    char pad_00dc[0x4c];        // 0xdc
    TextureUpdateSource Source; // 0x128
    char pad_0130[0xcd0];       // 0x130
    unsigned char LoadingFlags; // 0xe00
};

extern PlayerObject* pPlayer;      // the player object
extern unsigned char TextureUpdateStage_bRoundToggleS;      // bRoundToggleS
extern unsigned int TextureUpdateStage_uiFrameS;       // uiFrameS
extern unsigned char TextureUpdateStage_bNoUpgradeS;      // bNoUpgradeS
extern float TextureUpdateStage_WorldCenter;              // WorldCenter.x
extern float DAT_145ac663c;              // WorldCenter.y
extern float DAT_145ac6640;              // WorldCenter.z
extern const float DAT_143791ea8;        // fTextureUpgradeDisabledMinSpeed
extern unsigned char NiPoint3_ZERO[];    // NiPoint3::ZERO

// The player pointer, handed out through a holder whose address the helper fills in.
struct PlayerSlot
{
    PlayerObject* Object;
};

inline void GetPlayerSlot(PlayerSlot* apSlot)
{
    apSlot->Object = pPlayer;
}

// The stage object: 8 bytes with a vtable; StartOver is its protected static entry point.
class TextureUpdateStage
{
public:
    virtual ~TextureUpdateStage();

protected:
    static void StartOver();
};

// src: PC_PDB_2019 0x140d6d020
void TextureUpdateStage::StartOver()
{
    TextureUpdateStage_bRoundToggleS = !TextureUpdateStage_bRoundToggleS;
    TextureUpdateStage_uiFrameS = 0;

    // Q14: shaped for the bytes: the pointer comes in through the holder (its address is passed to the
    // helper), which keeps it in rax across the branches; a plain pointer local would be register-allocated
    // into rcx and the this-adjustment would become an add.
    PlayerSlot slot;
    GetPlayerSlot(&slot);
    NiPoint3* location = slot.Object ? &slot.Object->Location : (NiPoint3*)NiPoint3_ZERO;
    TextureUpdateStage_WorldCenter = location->x;
    DAT_145ac663c = location->y;
    DAT_145ac6640 = location->z;

    TextureUpdateStage_bNoUpgradeS = (slot.Object->LoadingFlags & 0x10) != 0 || slot.Object->Source.GetValue() >= DAT_143791ea8;
}
}   // namespace f4m_140d6d020

// @f4 0x140d6d0a0
// TextureUpdateStage::TestBatch   texturemanager.cpp:219
namespace f4m_140d6d0b0 {
namespace BSTextureStreamer {
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& batch);
}

extern "C" bool TextureUpdateStage_bBatchSubmitted;  // Batch submitted.
extern "C" volatile uint32_t TextureUpdateStage_uiTextureBatchTag;  // Completed texture updates.
extern "C" BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;
extern "C" uint32_t TextureUpdateStage_uiTextureBatchTagValue;  // Queued texture updates.

class TextureUpdateStage {
public:
    static bool TestBatch();
};

// src: PC_PDB_2019 0x140d6d0b0
bool TextureUpdateStage::TestBatch() {
    bool finished = !TextureUpdateStage_bBatchSubmitted || TextureUpdateStage_uiTextureBatchTag >= TextureUpdateStage_uiTextureBatchTagValue;
    if (finished) {
        BSTextureStreamer::ReleaseBatch(*TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_bBatchSubmitted = false;
    }
    return finished;
}
}   // namespace f4m_140d6d0b0

// @f4 0x140d6d100
// TextureUpdateStage::TryAddToBatch   texturemanager.cpp:265
namespace f4m_140d6d110 {
extern unsigned char TextureUpdateStage_uiTextureBatchTag[];
extern void* TextureUpdateStage_pCurTextureBatch;
extern unsigned char TextureUpdateStage_uiTextureBatchTagValue[];

void BSTextureStreamer_TryAddToBatch(void*, void*, void*, void*, uint32_t);

void TextureUpdateStage_TryAddToBatch(void* object, uint32_t value)
{
    BSTextureStreamer_TryAddToBatch(TextureUpdateStage_pCurTextureBatch, object, TextureUpdateStage_uiTextureBatchTag, TextureUpdateStage_uiTextureBatchTagValue, value);
}
}   // namespace f4m_140d6d110

// @f4 0x140d6d130
// BSTEventSource<BSResource::CacheEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d6d140 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d6d140

// @f4 0x140d6d2d0
// ProcessObjects::Update   texturemanager.cpp:490
namespace f4m_140d6d2e0 {
class Player {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void* GetTarget(bool secondary);
};

extern Player* pPlayer;
extern uint32_t TextureUpdateStage_uiUpdateStageS;
extern uint32_t TextureUpdateStage_uiFuncCountS;

class PickTracker {
public:
    virtual void Unk00();
    virtual int32_t GetState();

    uint64_t unk08;
    void* primary;
    void* secondary;
    uint32_t count;
};

// Captures the player's two targets; outside state 1, advances the shared counter, wrapping it at the limit.
bool ProcessObjects_Update(PickTracker* tracker) {
    tracker->count = 0;
    tracker->primary = pPlayer->GetTarget(false);
    tracker->secondary = pPlayer->GetTarget(true);
    bool active = tracker->GetState() == 1;
    if (!active) {
        uint32_t counter = ++TextureUpdateStage_uiUpdateStageS;
        if (TextureUpdateStage_uiFuncCountS && counter >= TextureUpdateStage_uiFuncCountS) {
            TextureUpdateStage_uiUpdateStageS = counter % TextureUpdateStage_uiFuncCountS;
        }
    }
    return active;
}
}   // namespace f4m_140d6d2e0

// @f4 0x140d6d360
// TextureUpdateDone::Update   texturemanager.cpp:1135
namespace f4m_140d6d370 {
extern "C" void* TextureUpdateStage_pCurTextureBatch;
extern "C" uint8_t TextureUpdateStage_bBatchSubmitted;
extern "C" uint32_t TextureUpdateStage_uiUpdateStageS;
extern "C" uint32_t TextureUpdateStage_uiFuncCountS;
extern "C" bool BSTextureStreamer_SubmitBatch(void* self);
extern "C" void TextureUpdateStage_StartOver();

extern "C" bool TextureUpdateDone_Update()
{
    TextureUpdateStage_bBatchSubmitted |= static_cast<uint8_t>(BSTextureStreamer_SubmitBatch(TextureUpdateStage_pCurTextureBatch));
    if (TextureUpdateStage_bBatchSubmitted) {
        TextureUpdateStage_StartOver();
        uint32_t count = TextureUpdateStage_uiUpdateStageS + 1;
        uint32_t limit = TextureUpdateStage_uiFuncCountS;
        TextureUpdateStage_uiUpdateStageS = count;
        if (limit != 0 && count >= limit) {
            TextureUpdateStage_uiUpdateStageS = count % limit;
        }
    }
    return true;
}
}   // namespace f4m_140d6d370

// @f4 0x140d6d3b0
// TextureUpdateStart::Update   texturemanager.cpp:1105
namespace f4m_140d6d3c0 {
// src: PC_PDB_2019 0x140d6d3c0

// Private stand-ins until include/ has the types.

namespace BSTextureStreamer
{
// src: PDB 1.10.155 (the type, ReleaseBatch and BeginBatch with their parameters)
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& arBatch);
void BeginBatch(TextureModifyBatch& arBatch);
}

// src: PDB 1.10.155 (the class and Update)
class TextureUpdateStart
{
public:
    bool Update();
};

// globals the shared map does not name, read through their placeholders
extern bool TextureUpdateStage_bBatchSubmitted;
// src: PDB 1.10.155 (this static member is declared volatile there)
extern volatile unsigned int TextureUpdateStage_uiTextureBatchTag;
extern BSTextureStreamer::TextureModifyBatch* TextureUpdateStage_pCurTextureBatch;
extern unsigned int TextureUpdateStage_uiTextureBatchTagValue;
extern unsigned int TextureUpdateStage_uiUpdateStageS;
extern unsigned int TextureUpdateStage_uiFuncCountS;

bool TextureUpdateStart::Update()
{
    bool bResult = true;
    if (!(TextureUpdateStage_bBatchSubmitted && TextureUpdateStage_uiTextureBatchTag < TextureUpdateStage_uiTextureBatchTagValue))
    {
        BSTextureStreamer::ReleaseBatch(*TextureUpdateStage_pCurTextureBatch);
        TextureUpdateStage_uiTextureBatchTag = 0;
        TextureUpdateStage_uiTextureBatchTagValue = TextureUpdateStage_uiTextureBatchTag;
        TextureUpdateStage_bBatchSubmitted = false;
        BSTextureStreamer::BeginBatch(*TextureUpdateStage_pCurTextureBatch);
        unsigned int uiNext = TextureUpdateStage_uiUpdateStageS + 1;
        TextureUpdateStage_uiUpdateStageS = uiNext;
        if (TextureUpdateStage_uiFuncCountS && uiNext >= TextureUpdateStage_uiFuncCountS)
            TextureUpdateStage_uiUpdateStageS = uiNext % TextureUpdateStage_uiFuncCountS;
        bResult = false;
    }
    return bResult;
}
}   // namespace f4m_140d6d3c0

// @f4 0x142aa4510
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa4520 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aa4520

// @f4 0x142aa4540
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa4550 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa4550

// @f4 0x142aa4550
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa4560 {
void destroy_MaxKeyValue();
int atexit_f(void (*cleanup)());

int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa4560

// @f4 0x142aa4560
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa4570 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa4570

// @f4 0x142aa4570
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa4580 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa4580

// @f4 0x142aa4580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa4590 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa4590

// @f4 0x142aa4590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa45a0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa45a0

// @f4 0x142aa45a0
// `dynamic initializer for 'TextureUpdateStage::TextureBatch''   texturemanager.cpp:441
namespace f4m_142aa45b0 {
extern unsigned char TextureUpdateStage_TextureBatch[];
void BSTextureStreamer_TextureModifyBatch_ctor(void*);
void atexit_f(void (*)());
void destroy_TextureBatch();

void init_TextureBatch()
{
    BSTextureStreamer_TextureModifyBatch_ctor(TextureUpdateStage_TextureBatch);
    atexit_f(destroy_TextureBatch);
}
}   // namespace f4m_142aa45b0

// @f4 0x142aa45c0
// `dynamic initializer for 'TextureUpdateStage::WorldCenter''   texturemanager.cpp:424
namespace f4m_142aa45d0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float TextureUpdateStage_WorldCenter;
extern float DAT_145ac663c;
extern float DAT_145ac6640;

void init_WorldCenter()
{
    TextureUpdateStage_WorldCenter = NiPoint3_ZERO;
    DAT_145ac663c = DAT_145c08da4;
    DAT_145ac6640 = DAT_145c08da8;
}
}   // namespace f4m_142aa45d0

// @f4 0x142aa4600
// `dynamic initializer for 'TextureUpdateStage::bUseTextureUpgrade''   texturemanager.cpp:439
namespace f4m_142aa4610 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting TextureUpdateStage_bUseTextureUpgrade;   // INISetting "bUseTextureUpgrade:LOD"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseTextureUpgrade();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTextureUpgrade:LOD": registers it with the INISettingCollection.
// src: STRING "bUseTextureUpgrade:LOD" (the key of the setting at TextureUpdateStage_bUseTextureUpgrade)
void InitINISetting_bUseTextureUpgrade_LOD()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TextureUpdateStage_bUseTextureUpgrade);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseTextureUpgrade);
}
}   // namespace f4m_142aa4610

// @f4 0x142aa4660
// `anonymous namespace'::`dynamic initializer for 'CellWatcher''   texturemanager.cpp:95
namespace f4m_142aa4670 {
void destroy_CellWatcher();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143791ed0 is statically initialised with the `anonymous namespace'::CellDetachWatcher vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CellDetachWatcher object.
int RegisterExitDestructor_CellDetachWatcher()
{
    return atexit_f(destroy_CellWatcher);
}
}   // namespace f4m_142aa4670

// @f4 0x142aa4670
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa4680 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa4680

// @f4 0x142aa4690
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa46a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa46a0

// @f4 0x142aa46b0
// `anonymous namespace'::`dynamic initializer for 'DetachedCellIDA''   texturemanager.cpp:79
namespace f4m_142aa46c0 {
// One element of the global array: an allocator block followed by the element
// count (the BSTArray layout).  src: reasoned name
struct GlobalArray
{
    uint8_t m_auAllocator[0x10];  // 0x00
    uint8_t m_auBase[8];          // 0x10
};

// The global array being constructed.  src: reasoned name
extern "C" uint8_t DAT_145ac6600[];

// BSTArray constructors.  src: reasoned name
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* base);

// The array's atexit destructor and the registration routine.  src: reasoned name
extern "C" void destroy_DetachedCellIDA(void);
extern "C" void atexit_f(void (*function)(void));

// src: reasoned name — constructs the two global arrays and registers their
// destructor.
void init_DetachedCellIDA()
{
    GlobalArray* array = (GlobalArray*)DAT_145ac6600;
    int i = 1;
    do
    {
        BSTArrayHeapAllocator_ctor(array->m_auAllocator);
        BSTArrayBase_ctor(array->m_auBase);
        ++array;
    } while (--i >= 0);

    atexit_f(destroy_DetachedCellIDA);
}
}   // namespace f4m_142aa46c0

// @f4 0x142aa4700
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa4710 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa4710

// @f4 0x142aa4710
// `anonymous namespace'::`dynamic initializer for 'TextureUpdateInProgress''   texturemanager.cpp:120
namespace f4m_142aa4720 {
extern int DAT_145ac6634;

void init_TextureUpdateInProgress()
{
    DAT_145ac6634 = 0;
}
}   // namespace f4m_142aa4720

// @f4 0x142aa4720
// `dynamic initializer for 'UDObjects0''   texturemanager.cpp:1154
namespace f4m_142aa4730 {
void destroy_UDObjects0();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object UDObjects0_f is statically initialised with the ProcessObjectsDetached vtable)
// Registers the exit-time destructor of that ProcessObjectsDetached object.
int RegisterExitDestructor_ProcessObjectsDetached()
{
    return atexit_f(destroy_UDObjects0);
}
}   // namespace f4m_142aa4730

// @f4 0x142aa4730
// `dynamic initializer for 'UDObjects1''   texturemanager.cpp:1155
namespace f4m_142aa4740 {
void destroy_UDObjects1();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object UDObjects1_f is statically initialised with the ProcessObjects1 vtable)
// Registers the exit-time destructor of that ProcessObjects1 object.
int RegisterExitDestructor_ProcessObjects1()
{
    return atexit_f(destroy_UDObjects1);
}
}   // namespace f4m_142aa4740

// @f4 0x142aa4740
// `dynamic initializer for 'UDObjects2''   texturemanager.cpp:1156
namespace f4m_142aa4750 {
void destroy_UDObjects2();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object UDObjects2_f is statically initialised with the ProcessObjects2 vtable)
// Registers the exit-time destructor of that ProcessObjects2 object.
int RegisterExitDestructor_ProcessObjects2()
{
    return atexit_f(destroy_UDObjects2);
}
}   // namespace f4m_142aa4750

// @f4 0x142aa4750
// `dynamic initializer for 'UDObjects3''   texturemanager.cpp:1157
namespace f4m_142aa4760 {
void destroy_UDObjects3();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object UDObjects3_f is statically initialised with the ProcessObjects3 vtable)
// Registers the exit-time destructor of that ProcessObjects3 object.
int RegisterExitDestructor_ProcessObjects3()
{
    return atexit_f(destroy_UDObjects3);
}
}   // namespace f4m_142aa4760

// @f4 0x142aa4760
// `dynamic initializer for 'UDObjects4''   texturemanager.cpp:1158
namespace f4m_142aa4770 {
void destroy_UDObjects4();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object UDObjects4_f is statically initialised with the ProcessObjects4 vtable)
// Registers the exit-time destructor of that ProcessObjects4 object.
int RegisterExitDestructor_ProcessObjects4()
{
    return atexit_f(destroy_UDObjects4);
}
}   // namespace f4m_142aa4770

// @f4 0x142aa4770
// `dynamic initializer for 'UDObjectsDecals''   texturemanager.cpp:1161
namespace f4m_142aa4780 {
void destroy_UDObjectsDecals();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object UDObjectsDecals_f is statically initialised with the ProcessObjectsDecals vtable)
// Registers the exit-time destructor of that ProcessObjectsDecals object.
int RegisterExitDestructor_ProcessObjectsDecals()
{
    return atexit_f(destroy_UDObjectsDecals);
}
}   // namespace f4m_142aa4780

// @f4 0x142aa4780
// `dynamic initializer for 'UDObjectsGrass''   texturemanager.cpp:1160
namespace f4m_142aa4790 {
void destroy_UDObjectsGrass();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object UDObjectsGrass_f is statically initialised with the ProcessObjectsGrass vtable)
// Registers the exit-time destructor of that ProcessObjectsGrass object.
int RegisterExitDestructor_ProcessObjectsGrass()
{
    return atexit_f(destroy_UDObjectsGrass);
}
}   // namespace f4m_142aa4790

// @f4 0x142aa4790
// `dynamic initializer for 'UDObjectsLOD''   texturemanager.cpp:1159
namespace f4m_142aa47a0 {
void destroy_UDObjectsLOD();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object UDObjectsLOD_f is statically initialised with the ProcessObjectsLOD vtable)
// Registers the exit-time destructor of that ProcessObjectsLOD object.
int RegisterExitDestructor_ProcessObjectsLOD()
{
    return atexit_f(destroy_UDObjectsLOD);
}
}   // namespace f4m_142aa47a0

// @f4 0x142aa47a0
// `anonymous namespace'::`dynamic initializer for 'bDegradeDetachedTextures''   texturemanager.cpp:71
namespace f4m_142aa47b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143791eb8;   // INISetting "bDegradeDetachedTextures:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDegradeDetachedTextures();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDegradeDetachedTextures:General": registers it with the INISettingCollection.
// src: STRING "bDegradeDetachedTextures:General" (the key of the setting at DAT_143791eb8)
void InitINISetting_bDegradeDetachedTextures_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143791eb8);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDegradeDetachedTextures);
}
}   // namespace f4m_142aa47b0

// @f4 0x142aa4800
// `anonymous namespace'::`dynamic initializer for 'bForceUpdateDiffuseOnly''   texturemanager.cpp:61
namespace f4m_142aa4810 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143791e28;   // INISetting "bForceUpdateDiffuseOnly:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bForceUpdateDiffuseOnly();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceUpdateDiffuseOnly:General": registers it with the INISettingCollection.
// src: STRING "bForceUpdateDiffuseOnly:General" (the key of the setting at DAT_143791e28)
void InitINISetting_bForceUpdateDiffuseOnly_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143791e28);
    etMemContextS = uiSaved;
    atexit_f(destroy_bForceUpdateDiffuseOnly);
}
}   // namespace f4m_142aa4810

// @f4 0x142aa4860
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa4870 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa4870

// @f4 0x142aa4880
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa4890 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa4890

// @f4 0x142aa48a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa48b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa48b0

// @f4 0x142aa48c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa48d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa48d0

// @f4 0x142aa49c0
// `anonymous namespace'::`dynamic initializer for 'iTextureDegradeDistance0''   texturemanager.cpp:62
namespace f4m_142aa49d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143791e40;   // INISetting "iTextureDegradeDistance0:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iTextureDegradeDistance0();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureDegradeDistance0:General": registers it with the INISettingCollection.
// src: STRING "iTextureDegradeDistance0:General" (the key of the setting at DAT_143791e40)
void InitINISetting_iTextureDegradeDistance0_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143791e40);
    etMemContextS = uiSaved;
    atexit_f(destroy_iTextureDegradeDistance0);
}
}   // namespace f4m_142aa49d0

// @f4 0x142aa4a20
// `anonymous namespace'::`dynamic initializer for 'iTextureDegradeDistance1''   texturemanager.cpp:63
namespace f4m_142aa4a30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143791e58;   // INISetting "iTextureDegradeDistance1:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iTextureDegradeDistance1();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureDegradeDistance1:General": registers it with the INISettingCollection.
// src: STRING "iTextureDegradeDistance1:General" (the key of the setting at DAT_143791e58)
void InitINISetting_iTextureDegradeDistance1_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143791e58);
    etMemContextS = uiSaved;
    atexit_f(destroy_iTextureDegradeDistance1);
}
}   // namespace f4m_142aa4a30

// @f4 0x142aa4a80
// `anonymous namespace'::`dynamic initializer for 'iTextureUpgradeDistance0''   texturemanager.cpp:64
namespace f4m_142aa4a90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143791e70;   // INISetting "iTextureUpgradeDistance0:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iTextureUpgradeDistance0();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureUpgradeDistance0:General": registers it with the INISettingCollection.
// src: STRING "iTextureUpgradeDistance0:General" (the key of the setting at DAT_143791e70)
void InitINISetting_iTextureUpgradeDistance0_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143791e70);
    etMemContextS = uiSaved;
    atexit_f(destroy_iTextureUpgradeDistance0);
}
}   // namespace f4m_142aa4a90

// @f4 0x142aa4ae0
// `anonymous namespace'::`dynamic initializer for 'iTextureUpgradeDistance1''   texturemanager.cpp:65
namespace f4m_142aa4af0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143791e88;   // INISetting "iTextureUpgradeDistance1:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iTextureUpgradeDistance1();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureUpgradeDistance1:General": registers it with the INISettingCollection.
// src: STRING "iTextureUpgradeDistance1:General" (the key of the setting at DAT_143791e88)
void InitINISetting_iTextureUpgradeDistance1_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143791e88);
    etMemContextS = uiSaved;
    atexit_f(destroy_iTextureUpgradeDistance1);
}
}   // namespace f4m_142aa4af0

// @f4 0x142aa4b40
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa4b50 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac6694;
extern float DAT_145ac6698;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac6694 = fBS2HkScaleSC_f;
	DAT_145ac6698 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa4b50

// @f4 0x142aa4b70
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa4b80 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac6684;
extern float DAT_145ac6688;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac6684 = fHk2BSScaleSC;
	DAT_145ac6688 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa4b80

// @f4 0x142bdcb10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdcb20 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bdcb20() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdcb20

// @f4 0x142bdcb70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdcb80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdcb80

// @f4 0x142bdcb80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bdcb90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdcb90

// @f4 0x142bdcb90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdcba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdcba0

// @f4 0x142bdcba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdcbb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdcbb0

// @f4 0x142bdcbb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdcbc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdcbc0

// @f4 0x142bdcbc0
// `dynamic atexit destructor for 'TextureUpdateStage::TextureBatch''
namespace f4m_142bdcbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TextureUpdateStage_TextureBatch;
void BSTextureStreamer_TextureModifyBatch_dtor(void *object);

void destroy_TextureBatch() { BSTextureStreamer_TextureModifyBatch_dtor(&TextureUpdateStage_TextureBatch); }
}   // namespace f4m_142bdcbd0

// @f4 0x142bdcbd0
// `dynamic atexit destructor for 'TextureUpdateStage::bUseTextureUpgrade''
namespace f4m_142bdcbe0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseTextureUpgrade:LOD".
extern SettingT<INISettingCollection> TextureUpdateStage_bUseTextureUpgrade;

// Exit-time destructor of the INI setting "bUseTextureUpgrade:LOD".  src: STRING "bUseTextureUpgrade:LOD" (the setting's key)
void DestroyINISetting_bUseTextureUpgrade_LOD()
{
    TextureUpdateStage_bUseTextureUpgrade.~SettingT();
}
}   // namespace f4m_142bdcbe0

// @f4 0x142bdcc10
// `anonymous namespace'::`dynamic atexit destructor for 'CellWatcher''
namespace f4m_142bdcc20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cff5b8;
extern void* DAT_143791ed0;

void destroy_CellWatcher_2()
{
    DAT_143791ed0 = &DAT_142cff5b8;
}
}   // namespace f4m_142bdcc20

// @f4 0x142bdcc20
// `anonymous namespace'::`dynamic atexit destructor for 'DetachedCellIDA''
namespace f4m_142bdcc30 {
// src: PC_PDB_2019 0x142bdcc30
// `anonymous namespace'::`dynamic atexit destructor for 'DetachedCellIDA''
// Game/Misc/TextureManager.cpp: releases the static list of detached cell ids.

extern "C" char DAT_145ac6630[];
extern "C" void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
extern "C" void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

// A BSTArray of the engine: the heap allocator block first (data, capacity),
// then the element count of BSTArrayBase at +0x10.
template <class T, class A>
class BSTArray : public A {
public:
    BSTArrayBase base;
private:
    void DestructItems(uint32_t first, uint32_t count);
    friend void destroy_DetachedCellIDA();
};

typedef BSTArray<unsigned int, BSTArrayHeapAllocator> DetachedCellIDA;

void destroy_DetachedCellIDA()
{
    DetachedCellIDA* p = reinterpret_cast<DetachedCellIDA*>(DAT_145ac6630);
    int i = 1;
    do {
        --p;
        DetachedCellIDA& ids = *p;
        if (ids.data) {
            ids.DestructItems(0, ids.base.size);
            ids.Deallocate();
            ids.base.size = 0;
        }
        BSTArrayBase_dtor(&ids.base);
        BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(&ids));
    } while (--i >= 0);
}
}   // namespace f4m_142bdcc30

// @f4 0x142bdcc90
// `dynamic atexit destructor for 'UDObjects0''
namespace f4m_142bdcca0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* UDObjects0_f;
extern void* DAT_143791f00;

void* destroy_UDObjects0_2()
{
    UDObjects0_f = DAT_142d3ee10;
    DAT_143791f00 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcca0

// @f4 0x142bdccb0
// `dynamic atexit destructor for 'UDObjects1''
namespace f4m_142bdccc0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* UDObjects1_f;
extern void* DAT_143791f30;

void* destroy_UDObjects1_2()
{
    UDObjects1_f = DAT_142d3ee10;
    DAT_143791f30 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdccc0

// @f4 0x142bdccd0
// `dynamic atexit destructor for 'UDObjects2''
namespace f4m_142bdcce0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* UDObjects2_f;
extern void* DAT_143791f60;

void* destroy_UDObjects2_2()
{
    UDObjects2_f = DAT_142d3ee10;
    DAT_143791f60 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcce0

// @f4 0x142bdccf0
// `dynamic atexit destructor for 'UDObjects3''
namespace f4m_142bdcd00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* UDObjects3_f;
extern void* DAT_143791f90;

void* destroy_UDObjects3_2()
{
    UDObjects3_f = DAT_142d3ee10;
    DAT_143791f90 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd00

// @f4 0x142bdcd10
// `dynamic atexit destructor for 'UDObjects4''
namespace f4m_142bdcd20 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* UDObjects4_f;
extern void* DAT_143791fc0;

void* destroy_UDObjects4_2()
{
    UDObjects4_f = DAT_142d3ee10;
    DAT_143791fc0 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd20

// @f4 0x142bdcd30
// `dynamic atexit destructor for 'UDObjectsDecals''
namespace f4m_142bdcd40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* UDObjectsDecals_f;
extern void* DAT_143792050;

void* destroy_UDObjectsDecals_2()
{
    UDObjectsDecals_f = DAT_142d3ee10;
    DAT_143792050 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd40

// @f4 0x142bdcd50
// `dynamic atexit destructor for 'UDObjectsGrass''
namespace f4m_142bdcd60 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* UDObjectsGrass_f;
extern void* DAT_143792020;

void* destroy_UDObjectsGrass_2()
{
    UDObjectsGrass_f = DAT_142d3ee10;
    DAT_143792020 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd60

// @f4 0x142bdcd70
// `dynamic atexit destructor for 'UDObjectsLOD''
namespace f4m_142bdcd80 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* UDObjectsLOD_f;
extern void* DAT_143791ff0;

void* destroy_UDObjectsLOD_2()
{
    UDObjectsLOD_f = DAT_142d3ee10;
    DAT_143791ff0 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd80

// @f4 0x142bdcd90
// `anonymous namespace'::`dynamic atexit destructor for 'bDegradeDetachedTextures''
namespace f4m_142bdcda0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDegradeDetachedTextures:General".
extern SettingT<INISettingCollection> DAT_143791eb8;

// Exit-time destructor of the INI setting "bDegradeDetachedTextures:General".  src: STRING "bDegradeDetachedTextures:General" (the setting's key)
void DestroyINISetting_bDegradeDetachedTextures_General()
{
    DAT_143791eb8.~SettingT();
}
}   // namespace f4m_142bdcda0

// @f4 0x142bdcdd0
// `anonymous namespace'::`dynamic atexit destructor for 'bForceUpdateDiffuseOnly''
namespace f4m_142bdcde0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceUpdateDiffuseOnly:General".
extern SettingT<INISettingCollection> DAT_143791e28;

// Exit-time destructor of the INI setting "bForceUpdateDiffuseOnly:General".  src: STRING "bForceUpdateDiffuseOnly:General" (the setting's key)
void DestroyINISetting_bForceUpdateDiffuseOnly_General()
{
    DAT_143791e28.~SettingT();
}
}   // namespace f4m_142bdcde0

// @f4 0x142bdce10
// `anonymous namespace'::`dynamic atexit destructor for 'fTextureUpgradeDisabledMinSpeed''
namespace f4m_142bdce20 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fTextureUpgradeDisabledMinSpeed:General".
extern SettingT<INISettingCollection> DAT_143791ea0;

// Exit-time destructor of the INI setting "fTextureUpgradeDisabledMinSpeed:General".  src: STRING "fTextureUpgradeDisabledMinSpeed:General" (the setting's key)
void DestroyINISetting_fTextureUpgradeDisabledMinSpeed_General()
{
    DAT_143791ea0.~SettingT();
}
}   // namespace f4m_142bdce20

// @f4 0x142bdce50
// `anonymous namespace'::`dynamic atexit destructor for 'fUpdateTextureTime''
namespace f4m_142bdce60 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fUpdateTextureTime:General".
extern SettingT<INISettingCollection> DAT_143791e10;

// Exit-time destructor of the INI setting "fUpdateTextureTime:General".  src: STRING "fUpdateTextureTime:General" (the setting's key)
void DestroyINISetting_fUpdateTextureTime_General()
{
    DAT_143791e10.~SettingT();
}
}   // namespace f4m_142bdce60

// @f4 0x142bdce90
// `anonymous namespace'::`dynamic atexit destructor for 'iTextureDegradeDistance0''
namespace f4m_142bdcea0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iTextureDegradeDistance0:General".
extern SettingT<INISettingCollection> DAT_143791e40;

// Exit-time destructor of the INI setting "iTextureDegradeDistance0:General".  src: STRING "iTextureDegradeDistance0:General" (the setting's key)
void DestroyINISetting_iTextureDegradeDistance0_General()
{
    DAT_143791e40.~SettingT();
}
}   // namespace f4m_142bdcea0

// @f4 0x142bdced0
// `anonymous namespace'::`dynamic atexit destructor for 'iTextureDegradeDistance1''
namespace f4m_142bdcee0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iTextureDegradeDistance1:General".
extern SettingT<INISettingCollection> DAT_143791e58;

// Exit-time destructor of the INI setting "iTextureDegradeDistance1:General".  src: STRING "iTextureDegradeDistance1:General" (the setting's key)
void DestroyINISetting_iTextureDegradeDistance1_General()
{
    DAT_143791e58.~SettingT();
}
}   // namespace f4m_142bdcee0

// @f4 0x142bdcf10
// `anonymous namespace'::`dynamic atexit destructor for 'iTextureUpgradeDistance0''
namespace f4m_142bdcf20 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iTextureUpgradeDistance0:General".
extern SettingT<INISettingCollection> DAT_143791e70;

// Exit-time destructor of the INI setting "iTextureUpgradeDistance0:General".  src: STRING "iTextureUpgradeDistance0:General" (the setting's key)
void DestroyINISetting_iTextureUpgradeDistance0_General()
{
    DAT_143791e70.~SettingT();
}
}   // namespace f4m_142bdcf20

// @f4 0x142bdcf50
// `anonymous namespace'::`dynamic atexit destructor for 'iTextureUpgradeDistance1''
namespace f4m_142bdcf60 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iTextureUpgradeDistance1:General".
extern SettingT<INISettingCollection> DAT_143791e88;

// Exit-time destructor of the INI setting "iTextureUpgradeDistance1:General".  src: STRING "iTextureUpgradeDistance1:General" (the setting's key)
void DestroyINISetting_iTextureUpgradeDistance1_General()
{
    DAT_143791e88.~SettingT();
}
}   // namespace f4m_142bdcf60

// @f4 0x142bdcf90
// ``anonymous namespace'::ArchiveCacheEvent::ProcessEvent'::`8'::`dynamic atexit destructor for 'textures''
namespace f4m_142bdcfa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac66a0;
void BSFixedString_dtor(void *object);

void ProcessEvent_8_destroy_textures_2() { BSFixedString_dtor(&DAT_145ac66a0); }
}   // namespace f4m_142bdcfa0
