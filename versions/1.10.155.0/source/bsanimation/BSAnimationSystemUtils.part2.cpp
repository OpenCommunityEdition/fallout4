#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <stdlib.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x1414aead0
// AnimationSystemUtils::BSAnimationInitSDM   bsanimationsystemutils.cpp:105
namespace f4m_1414aeae0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02980;
extern SingletonSource DAT_145b02990;
Singleton* AnimationFileListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void AnimationSystemUtils_BSAnimationInitSDM()
{
    if (!DAT_145b02980)
        DAT_145b02980 = AnimationFileListener_ctor(&DAT_145b02990);
}
}   // namespace f4m_1414aeae0

// @f4 0x1414aeb00
// AnimationSystemUtils::BSAnimationKillSDM   bsanimationsystemutils.cpp:110
namespace f4m_1414aeb10 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b02980;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void AnimationSystemUtils_BSAnimationKillSDM() {
    if (DAT_145b02980) {
        DAT_145b02980->Destroy(false);
        DAT_145b02980 = nullptr;
    }
}
}   // namespace f4m_1414aeb10

// @f4 0x1414aeb30
// AnimationSystemUtils::RetrieveAnimationOffsetSubgraphsWithFiles   bsanimationsystemutils.cpp:116
namespace f4m_1414aeb40 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Object* DAT_145b02980;

void BSTObjectArena_CopyTo(uint8_t* field, void* object);

void AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles(void* object)
{
    BSTObjectArena_CopyTo(&DAT_145b02980->unknown010, object);
}
}   // namespace f4m_1414aeb40

// @f4 0x1414aeb50
// AnimationSystemUtils::RetrieveSpeedInfoSubgraphsWithFiles   bsanimationsystemutils.cpp:122
namespace f4m_1414aeb60 {
extern unsigned __int64 DAT_145b02980;
void BSTObjectArena_CopyTo(unsigned __int64, unsigned __int64);

void AnimationSystemUtils_RetrieveSpeedInfoSubgraphsWithFiles(unsigned __int64 auiArg0)
{
	BSTObjectArena_CopyTo(DAT_145b02980 + 0x48, auiArg0);
}
}   // namespace f4m_1414aeb60

// @f4 0x1414aeb70
// AnimationSystemUtils::RetrieveStanceInfoSubgraphsWithFiles   bsanimationsystemutils.cpp:128
namespace f4m_1414aeb80 {
extern unsigned __int64 DAT_145b02980;
void BSTObjectArena_CopyTo(unsigned __int64, unsigned __int64);

void AnimationSystemUtils_RetrieveStanceInfoSubgraphsWithFiles(unsigned __int64 auiArg0)
{
	BSTObjectArena_CopyTo(DAT_145b02980 - 0xffffffffffffff80, auiArg0);
}
}   // namespace f4m_1414aeb80

// @f4 0x1414aeb90
// AnimationSystemUtils::GetDirectoryFileID   bsanimationsystemutils.cpp:138
namespace f4m_1414aeba0 {
extern char DirectoryFileSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationSystemUtils_GetDirectoryFileID() const;
};

const void* BGSProcedureRangeExecState::AnimationSystemUtils_GetDirectoryFileID() const
{
    return &DirectoryFileSC_f;
}
}   // namespace f4m_1414aeba0

// @f4 0x1414aeba0
// <lambda_ec530963a0121fa4e534c8f486d0ace9>::<lambda_ec530963a0121fa4e534c8f486d0ace9>   bsqueuedresourcecollection.h:216
namespace f4m_1414aebb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_ec530963_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1414aebb0

// @f4 0x1414aebb0
// <lambda_ec530963a0121fa4e534c8f486d0ace9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1414aebc0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ec530963_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1414aebc0

// @f4 0x1414aec40
// <lambda_fb5911dfa92ebf4ccaac827b419050c8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1414aec50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fb5911df_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1414aec50

// @f4 0x1414aec90
// <lambda_fb5911dfa92ebf4ccaac827b419050c8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1414aeca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fb5911df(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1414aeca0

// @f4 0x1414aefa0
// `anonymous namespace'::AnimationFileListener::AnimationFileListener   bsanimationsystemutils.cpp:35
namespace f4m_1414aefb0 {
extern void* DAT_145b02980;
extern const void* const DAT_142dba140[];

struct Secondary_1414aefb0 {
};

struct Object_1414aefb0 {
    void* unk00;                              
    Object_1414aefb0* link;                    
    void* unk10;                              
    void* unk18;                              
    void* unk20;                              
    void* unk28;                              
    uint32_t unk30;                           
};

struct Listener_1414aefb0 {
    const void* const* dispatch;              
    Secondary_1414aefb0 base;                 
    Object_1414aefb0 entries[3];               
};

static inline Listener_1414aefb0* owner_1414aefb0(Secondary_1414aefb0* base)
{
    return base ? reinterpret_cast<Listener_1414aefb0*>(reinterpret_cast<char*>(base) - 8) : 0;
}

void BSResource_RegisterArchive2RegisteredEvent(void* listener);

Listener_1414aefb0* AnimationFileListener_ctor(Listener_1414aefb0* listener)
{
    uint32_t zero = 0;
    DAT_145b02980 = owner_1414aefb0(&listener->base);
    listener->dispatch = DAT_142dba140;

    Object_1414aefb0* first = &listener->entries[0];
    first->unk00 = nullptr;
    first->unk10 = nullptr;
    first->unk18 = nullptr;
    first->unk20 = nullptr;
    first->unk28 = nullptr;
    first->unk30 = zero;
    first->link = first;

    Object_1414aefb0* second = &listener->entries[1];
    second->unk00 = nullptr;
    second->unk10 = nullptr;
    second->unk18 = nullptr;
    second->unk20 = nullptr;
    second->unk28 = nullptr;
    second->unk30 = zero;
    second->link = second;

    Object_1414aefb0* third = &listener->entries[2];
    third->unk00 = nullptr;
    third->unk10 = nullptr;
    third->unk18 = nullptr;
    third->unk20 = nullptr;
    third->unk28 = nullptr;
    third->unk30 = zero;
    third->link = third;

    BSResource_RegisterArchive2RegisteredEvent(listener);
    return listener;
}
}   // namespace f4m_1414aefb0

// @f4 0x1414af1d0
// `anonymous namespace'::AnimationFileListener::~AnimationFileListener   bsanimationsystemutils.cpp:40
namespace f4m_1414af1e0 {
struct Object;

struct Member10_Object
{
	char data[0x38];
};

struct Member48_Object
{
	char data[0x38];
};

struct Member80_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Member48_Object k48;
	Member80_Object k80;
};

extern unsigned __int64 DAT_145b02980;
extern void* DAT_142dba140[];
extern void* DAT_142c56428[];
void BSResource_RegisterArchive2RegisteredEvent();
void BSTObjectArena_dtor(void*);

void AnimationFileListener_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142dba140;
	BSResource_RegisterArchive2RegisteredEvent();
	BSTObjectArena_dtor(&apThis->k80);
	BSTObjectArena_dtor(&apThis->k48);
	BSTObjectArena_dtor(&apThis->k10);
	apThis->pVtable = DAT_142c56428;
	DAT_145b02980 = 0;
}
}   // namespace f4m_1414af1e0

// @f4 0x1414af290
// `anonymous namespace'::AnimationFileListener::`scalar deleting destructor'
namespace f4m_1414af2a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x37];
    unsigned char m48; // +0x48
    uint8_t pad49[0x37];
    unsigned char m80; // +0x80
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c56428[];
extern unsigned char DAT_142dba140[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02980;
void* BSTObjectArena_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_RegisterArchive2RegisteredEvent(Object*, int);

void* AnimationFileListener_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dba140;
    BSResource_RegisterArchive2RegisteredEvent(apArg1, apArg2);
    BSTObjectArena_dtor(&apArg1->m80);
    BSTObjectArena_dtor(&apArg1->m48);
    BSTObjectArena_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c56428;
    DAT_145b02980 = 0;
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
}   // namespace f4m_1414af2a0

// @f4 0x1414af500
// BSTObjectArena<SubgraphIdentifier,BSTObjectArenaHeapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1414af510 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_1414af510 {
    uint64_t items[32];
    Page_1414af510* next;
};

struct ChunkQueue_1414af510 {
    Page_1414af510* head;
    Page_1414af510** tailNext;
    Page_1414af510* tail;
    Page_1414af510* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1414af510(ChunkQueue_1414af510* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_1414af510* cur = q->head;
    uint64_t* pageEnd = cur->items + 32;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_1414af510* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_1414af510* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_1414af510

// @f4 0x1414af5f0
// BSTSingletonSDM<`anonymous namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1414af600 {
// BSTSingletonSDM<AnimationFileListener,BSTSingletonSDMOpStaticBuffer>::InitSDM  // src: PDB 1.10.155
extern unsigned __int64 DAT_145b02980;
extern unsigned char DAT_145b02990[];

extern "C" unsigned __int64 AnimationFileListener_ctor(unsigned char* pBuffer);

void BSTSingletonSDM_InitSDM(void)
{
    if (DAT_145b02980 == 0)
        DAT_145b02980 = AnimationFileListener_ctor(DAT_145b02990);
}
}   // namespace f4m_1414af600

// @f4 0x1414af620
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::AnimationFileListener> > >::InitSDM   bstsingleton.h:101
namespace f4m_1414af630 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02980;
extern SingletonSource DAT_145b02990;
Singleton* AnimationFileListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145b02980)
        DAT_145b02980 = AnimationFileListener_ctor(&DAT_145b02990);
}
}   // namespace f4m_1414af630

// @f4 0x1414af650
// BSTSingletonSDM<`anonymous namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1414af660 {
// `anonymous_namespace'::AnimationFileListener: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_AnimationFileListener {
public:
    virtual ~Anonymous_namespace_AnimationFileListener();
};

extern Anonymous_namespace_AnimationFileListener* g_145b02980;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_AnimationFileListenerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileListenerSDM::KillSDM()
{
    if (g_145b02980) {
        g_145b02980->~Anonymous_namespace_AnimationFileListener();
        g_145b02980 = nullptr;
    }
}
}   // namespace f4m_1414af660

// @f4 0x1414af680
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::AnimationFileListener> > >::KillSDM   bstsingleton.h:128
namespace f4m_1414af690 {
// `anonymous_namespace'::AnimationFileListener: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_AnimationFileListener {
public:
    virtual ~Anonymous_namespace_AnimationFileListener();
};

extern Anonymous_namespace_AnimationFileListener* g_145b02980;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::AnimationFileListener>>>
struct Anonymous_namespace_AnimationFileListenerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileListenerSDMBase::KillSDM()
{
    if (g_145b02980) {
        g_145b02980->~Anonymous_namespace_AnimationFileListener();
        g_145b02980 = nullptr;
    }
}
}   // namespace f4m_1414af690

// @f4 0x1414af6d0
// `anonymous namespace'::AnimationFileListener::ProcessEvent   bsanimationsystemutils.cpp:67
namespace f4m_1414af6e0 {
class BSFixedString;

// src: PDB 1.10.155 - the sink's answer to an event: carry on, or stop the notification.
enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0,
    BSEventNotifyControl_kStop = 1
};

template <class TEvent>
class BSTEventSource;

namespace BSResource
{
    // src: PDB 1.10.155
    enum ErrorCode
    {
        EC_FILE_ERROR = 3,
        EC_INVALID_PARAM = 7
    };

    // src: PDB 1.10.155
    struct ID
    {
        unsigned __int64 data[2];
    };

    namespace Archive2
    {
        // src: PDB 1.10.155 - walks the file names of an opened archive.
        class DataReader
        {
        public:
            const char* QCurrentString() const;
            unsigned int QCurrentStringLength() const;
            ErrorCode NextString() const;

        private:
            unsigned __int64 m_spStream;
            unsigned __int64 m_pDataLoader;
            unsigned __int64 m_pStringLoader;
            unsigned int m_totalFiles;
        };

        // src: PDB 1.10.155
        struct RegisteredEvent
        {
            DataReader Reader;            // 0x00
            BSResource::ID NameID;        // 0x20
            const char* pNameText;        // 0x30
            unsigned int ContentsFormat;  // 0x38
            unsigned int FileCount;       // 0x3c
        };
    }
}

// src: PDB 1.10.155 - a subgraph is identified by the number at the end of its file name.
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;

    SubgraphIdentifier(unsigned __int64 identifier);
};

// src: PDB 1.10.155 - the fixed-length string the path helpers fill in: a 260 character buffer, the
// pointer to the part in use (the buffer itself, or a name that did not fit) and its length. The
// buffer is 16 byte aligned, the way the helpers expect it.
struct __declspec(align(16)) BSStaticStringT
{
    char sBuffer[260];       // 0x000
    char* pString;           // 0x108
    unsigned short sLen;     // 0x110
    unsigned short sMaxLen;  // 0x112

    void Clear()
    {
        pString = nullptr;
        sLen = 0;
        sMaxLen = 0;
    }
};

// The three parts one archive entry name is split into, emptied together before the helpers
// fill them in.
struct FilePathStrings
{
    BSStaticStringT file;   // 0x000
    BSStaticStringT path;   // 0x120
    BSStaticStringT ext;    // 0x240

    FilePathStrings()
    {
        path.Clear();
        file.Clear();
        ext.Clear();
    }
};

// src: PDB 1.10.155 - the arena that collects the subgraphs of one kind of animation file.
struct BSTObjectArena
{
    unsigned char m_storage[0x38];
};

// src: PC_PDB_2019 0x141b457e0 - splits a path into its directory and its file name.
bool FilePathUtilities_SplitPath(const char* pPath, BSStaticStringT& pathOut, BSStaticStringT& fileOut);
// src: PC_PDB_2019 0x141b458a0 - splits a file name into its stem and its extension.
bool FilePathUtilities_SplitExt(const char* pPath, BSStaticStringT& fileOut, BSStaticStringT& extOut);
// src: PC_PDB_2019 0x1414afaa0 - Reserve: hands out the next free slot of the arena.
void* BSTObjectArena_Reserve(BSTObjectArena* pArena);
// src: PC_PDB_2019 0x1414a5c60 - the animation database name, kept as an interned string.
const BSFixedString& BShkbHkxDBUtils_QTXTExtension();
// src: PC_PDB_2019 0x14164aef0 - the relative path of the animation speed information data.
const char* AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath();
// src: PC_PDB_2019 0x14160e020 - the relative path of the animation offset data.
const char* GetMeshesAnimTextDataAnimationOffsetsPath();
// src: PC_PDB_2019 0x1416ab5c0 - the relative path of the animation stance data.
const char* GetMeshesAnimTextDataAnimationStanceDataPath();
// src: PC_PDB_2019 0x141b42020 - compares an interned string with a plain one.
bool operator==(const BSFixedString& lhs, const char* rhs);

// The archive the animation system reads whole, and the suffix that marks a DLC archive carrying
// animation data.
extern const char* DAT_143828f38;  // "Fallout4 - Animations.ba2"
extern const char* DAT_143828f50;  // "Main.ba2"

// src: PC_PDB_2019 0x1414af6e0 - the sink slot the archives notify when a file was registered.
class AnimationFileListener
{
public:
    BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent& arEvt,
                                      BSTEventSource<BSResource::Archive2::RegisteredEvent>* arSource);

private:
    unsigned __int64 m_vftable;            // 0x00
    unsigned __int64 m_singletonStorage;   // 0x08
    BSTObjectArena AnimationOffsetSubgraphsWithFileA;  // 0x10
    BSTObjectArena SpeedInfoSubgraphsWithFileA;        // 0x48
    BSTObjectArena StanceSubgraphsWithFileA;           // 0x80
};

// src: PC_PDB_2019 0x1414af6e0
BSEventNotifyControl AnimationFileListener::ProcessEvent(const BSResource::Archive2::RegisteredEvent& arEvt,
                                                         BSTEventSource<BSResource::Archive2::RegisteredEvent>*)
{
    // Only the animation archive and the DLC archives that end in "Main.ba2" carry animation files.
    bool bIsAnimationArchive = _stricmp(DAT_143828f38, arEvt.pNameText) == 0;
    if (!bIsAnimationArchive)
    {
        const size_t nameLen = strlen(arEvt.pNameText);
        const size_t suffixLen = strlen(DAT_143828f50);
        if (nameLen > suffixLen)
            bIsAnimationArchive = _stricmp(&arEvt.pNameText[nameLen - suffixLen], DAT_143828f50) == 0;
    }
    if (!bIsAnimationArchive)
        return BSEventNotifyControl_kContinue;

    for (const char* pEntry = arEvt.Reader.QCurrentString();
         arEvt.Reader.QCurrentStringLength() != 0;
         pEntry = arEvt.Reader.QCurrentString())
    {
        FilePathStrings paths;

        if (FilePathUtilities_SplitExt(pEntry, paths.file, paths.ext))
        {
            const char* pExt = paths.ext.pString ? paths.ext.pString : "";
            if (operator==(BShkbHkxDBUtils_QTXTExtension(), pExt))
            {
                const char* pFileName = paths.file.pString ? paths.file.pString : "";
                if (FilePathUtilities_SplitPath(pFileName, paths.path, paths.file))
                {
                    if (_stricmp(GetMeshesAnimTextDataAnimationOffsetsPath(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier subgraphID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = BSTObjectArena_Reserve(&AnimationOffsetSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = subgraphID.ulIdentifier;
                    }
                    else if (_stricmp(AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier speedInfoID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = BSTObjectArena_Reserve(&SpeedInfoSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = speedInfoID.ulIdentifier;
                    }
                    else if (_stricmp(GetMeshesAnimTextDataAnimationStanceDataPath(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier stanceID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = BSTObjectArena_Reserve(&StanceSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = stanceID.ulIdentifier;
                    }
                }
            }
        }

        arEvt.Reader.NextString();
    }

    return BSEventNotifyControl_kContinue;
}
}   // namespace f4m_1414af6e0

// @f4 0x142adfbd0
// `anonymous namespace'::`dynamic initializer for 'DirectoryFileSC''   bsanimationsystemutils.cpp:133
namespace f4m_142adfbe0 {
extern unsigned char DirectoryFileSC_f[];
void BSResource_ID_ctor(void*, const char*);

void init_DirectoryFileSC()
{
    BSResource_ID_ctor(DirectoryFileSC_f, "DirList.txt");
}
}   // namespace f4m_142adfbe0
