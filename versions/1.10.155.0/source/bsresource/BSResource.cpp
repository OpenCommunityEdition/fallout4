#include <utility>
#include "bscore/bsautolock.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresource.local.h"
#include "bsresource/bsresourcearchive2.local.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bstsmartpointer.h"

namespace BSResource { const char *SkipPrefix(const char *, const char *, const RemapTable &); }
namespace BSResource { extern bool AllowRuntimeStreamCreation; }
namespace BSResource {
extern bool AllowRuntimeStreamCreation;
const char *SkipPrefix(const char *apNameText, const char *apPrefix, const RemapTable &arTable);
void RegisterArchive(const char *apNameText, Location *apOptionalStart, ArchiveFoundStreamCB *apCB);
void RegisterArchive2(const char *apNameText, Location *apOptionalStart, ArchiveFoundStreamCB *apCB);
void RegisterPrefix(const char *apPrefixText, const char *apPrefixSkip, Location *apOptionalStart);
namespace Archive2 {
void InitSDM();
void Register(const char *apNameText, Location *apLocation, ArchiveFoundStreamCB *apCB);
}
namespace Private { void RegisterDefaultLocations(bool abClearCacheDrives); }
namespace ReadBuffer { void InitSDM(); }
}
#undef BS_FILE
#define BS_FILE "BSResource.cpp"

namespace BSResource {

const char *SkipPrefix(const char *apNameText, const char *apPrefix, const RemapTable &arTable) {
    const char *pcskip = apNameText;
    const char *pcstr = apNameText;
    const char *presult = apPrefix;
    int c = 0;
    while (c != 2) {
        int iValue = *pcstr++;
        if (!iValue)
            break;
        if (arTable.RemapChar(iValue) == arTable.RemapChar(*presult)) {
            ++presult;
            if (!*presult) {
                pcskip = pcstr;
                c = 2;
            } else if (!c)
                c = 1;
        } else if (c == 1) {
            presult = apPrefix;
            c = 0;
        }
    }
    return pcskip;
}

ArchiveRegisteredEvent::~ArchiveRegisteredEvent() {}

}  // namespace BSResource

namespace BSResource { namespace {

template <class T>
TCreateStreamFunctor<T>::TCreateStreamFunctor(T &arspResult, Location *&arpLocation, bool abWriteable, LocationTraverser *apTraverser) :
    rspResult(arspResult), rpLocation(arpLocation), pTraverser(apTraverser), bWriteable(abWriteable) {
}

template <class T>
TCreateStreamFunctor<T>::~TCreateStreamFunctor() {}

template <class T>
ErrorCode TCreateStreamFunctor<T>::operator()(Location *apLocation, const char *apPath) {
    return apLocation->CreateStream(apPath, rspResult, rpLocation, bWriteable, pTraverser);
}

DeleteFunctor::DeleteFunctor() {}

DeleteFunctor::~DeleteFunctor() {}

ErrorCode DeleteFunctor::operator()(Location *apLocation, const char *apPath) { return apLocation->Delete(apPath); }

GetInfoFunctor::GetInfoFunctor(Info &arResult, LocationTraverser *apTraverser) : rResult(arResult), pTraverser(apTraverser) {}

GetInfoFunctor::~GetInfoFunctor() {}

ErrorCode GetInfoFunctor::operator()(Location *apLocation, const char *apPath) { return apLocation->GetInfo(apPath, rResult, pTraverser); }

GetInfoLocationFunctor::GetInfoLocationFunctor(Info &arResult, Location *&arpLocation) : rResult(arResult), rpLocation(arpLocation) {}

GetInfoLocationFunctor::~GetInfoLocationFunctor() {}

ErrorCode GetInfoLocationFunctor::operator()(Location *apLocation, const char *apPath) { return apLocation->GetInfo(apPath, rResult, rpLocation); }

RegisterFoundStreamTraverser::RegisterFoundStreamTraverser(const ID &arID) : rID(arID) {}

TraversePrefixFunctor::TraversePrefixFunctor(LocationTraverser &arTraverser) : rTraverser(arTraverser) {}

TraversePrefixFunctor::~TraversePrefixFunctor() {}

ErrorCode TraversePrefixFunctor::operator()(Location *apLocation, const char *apPath) { return apLocation->TraversePrefix(apPath, rTraverser); }

GlobalLocations::Entry::Entry() : pNext(0), pLocation(0), uiPriority(0xFFFFFFFF) {}

template <class T>
ErrorCode GlobalLocations::Traverse(const char *apPath, T &arFunctor) {
    BSAutoLock<BSSpinLock> lock(Lock);
    Entry *pcurr = pHead;
    ErrorCode eresult = EC_NOT_EXIST;
    while (pcurr && eresult != EC_NONE) {
        eresult = arFunctor(pcurr->pLocation, apPath);
        pcurr = pcurr->pNext;
    }
    return eresult;
}

GlobalLocations::GlobalLocations() : pHead(nullptr), pPendingMount(nullptr), pFree(nullptr) { SetMounted(true); }

ErrorCode GlobalLocations::DoCreateStream(const char *apPath, BSTSmartPointer<Stream> &arspResult, Location *&arpLocation, bool abWriteable, LocationTraverser *apTraverser) {
    TCreateStreamFunctor<BSTSmartPointer<Stream> > functor(arspResult, arpLocation, abWriteable, apTraverser);
    return Traverse(apPath, functor);
}

ErrorCode GlobalLocations::DoCreateAsyncStream(const char *apPath, BSTSmartPointer<AsyncStream> &arspResult, Location *&arpLocation, bool abWriteable, LocationTraverser *apTraverser) {
    TCreateStreamFunctor<BSTSmartPointer<AsyncStream> > functor(arspResult, arpLocation, abWriteable, apTraverser);
    return Traverse(apPath, functor);
}

void GlobalLocations::Register(Location *apLocation, unsigned int auiPriority) {
    FlushPendingMounts();
    Insert(apLocation, auiPriority);
}

LocationTree::LocationTree(Location *apLhs, Location *apRhs) : pLhs(apLhs), pRhs(apRhs) {}

LocationTree::~LocationTree() {}

ErrorCode LocationTree::DoCreateStream(const char *apPath, BSTSmartPointer<Stream> &arspResult, Location *&arpLocation, bool abWriteable, LocationTraverser *apTraverser) {
    TCreateStreamFunctor<BSTSmartPointer<Stream> > functor(arspResult, arpLocation, abWriteable, apTraverser);
    return Traverse(apPath, functor);
}

ErrorCode LocationTree::DoCreateAsyncStream(const char *apPath, BSTSmartPointer<AsyncStream> &arspResult, Location *&arpLocation, bool abWriteable, LocationTraverser *apTraverser) {
    TCreateStreamFunctor<BSTSmartPointer<AsyncStream> > functor(arspResult, arpLocation, abWriteable, apTraverser);
    return Traverse(apPath, functor);
}

GlobalPaths::GlobalPaths() : pRootLocation(nullptr) {}

GlobalPaths::~GlobalPaths() {}

void GlobalPaths::SetRootLocation(Location *apLocation) {
    pRootLocation = apLocation;
}

template <class T>
ErrorCode GlobalPaths::Traverse(const char *apPath, T &arFunctor) {
    BSASSERT(818, pRootLocation, "can't use global paths without root location!");
    ErrorCode eresult = EC_NOT_EXIST;
    char cbuffer[260];
    for (unsigned int i = 0; i < NamesA.QSize() && eresult != EC_NONE; ++i) {
        BSstrcpy(cbuffer, sizeof(cbuffer), NamesA[i]);
        BSstrcat(cbuffer, sizeof(cbuffer), apPath);
        eresult = arFunctor(pRootLocation, cbuffer);
    }
    if (eresult != EC_NONE)
        eresult = arFunctor(pRootLocation, apPath);
    return eresult;
}

ErrorCode GlobalPaths::DoCreateStream(const char *apPath, BSTSmartPointer<Stream> &arspResult, Location *&arpLocation, bool abWriteable, LocationTraverser *apTraverser) {
    TCreateStreamFunctor<BSTSmartPointer<Stream> > functor(arspResult, arpLocation, abWriteable, apTraverser);
    return Traverse(apPath, functor);
}

ErrorCode GlobalPaths::DoCreateAsyncStream(const char *apPath, BSTSmartPointer<AsyncStream> &arspResult, Location *&arpLocation, bool abWriteable, LocationTraverser *apTraverser) {
    TCreateStreamFunctor<BSTSmartPointer<AsyncStream> > functor(arspResult, arpLocation, abWriteable, apTraverser);
    return Traverse(apPath, functor);
}

DevNull::NullStream::NullStream(bool abWritable) : Stream(0, abWritable) {}

DevNull::NullStream::~NullStream() {}

DevNull::NullStream::NullStream(const NullStream &arRhs) : Stream(arRhs) {}

ErrorCode DevNull::NullStream::DoOpen() {
    return EC_NONE;
}

ErrorCode DevNull::NullStream::DoRead(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_NONE;
}

ErrorCode DevNull::NullStream::DoSeek(__int64 aiValue, SeekMode aeSeekMode, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_NONE;
}

ErrorCode DevNull::NullStream::DoWrite(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_NONE;
}

void DevNull::NullStream::DoClose() {}

DevNull::DevNull() : spNullReader(new NullStream(false)), spNullWriter(new NullStream(true)) {}

DevNull::~DevNull() {}

ErrorCode DevNull::DoMount() {
    return EC_NONE;
}

void DevNull::DoUnmount() {}

ErrorCode DevNull::DoTraversePrefix(const char *apString, LocationTraverser &arLocationTraverser) {
    return EC_NOT_EXIST;
}

ExtensionToDB::ExtensionToDB() {}

ExtensionToDB::~ExtensionToDB() {}

EventSources::EventSources() {}

EventSources::~EventSources() {}

}}  // namespace BSResource

namespace BSResource {

void InitSDM(bool abClearCacheDrives) {
    AutoMemContext tempMemContext7(MC_FILE_SYSTEM, true, "BSResource.cpp", 1096);
    GlobalLocations::InitSDM();
    ExtensionToDB::InitSDM();
    Private::RegisterDefaultLocations(abClearCacheDrives);
    ReadBuffer::InitSDM();
    GlobalPaths::InitSDM();
    GlobalPaths::QInstance().SetRootLocation(&GlobalLocations::QInstance());
    DevNull::InitSDM();
    EventSources::InitSDM();
    Archive2::InitSDM();
    SDirectory2::InitSDM();
}

void SetAllowRuntimeStreamCreation(bool aAllow) {
    AllowRuntimeStreamCreation = aAllow;
}

void UnregisterLocation(Location *apLocation) {
    GlobalLocations::QInstance().Unregister(apLocation);
}

bool GetDBForExtension(unsigned int auiExt, IEntryDB *&arpResult) {
    return ExtensionToDB::QInstance().GetDB(auiExt, arpResult);
}

bool UnregisterDBExtension(unsigned int auiExt, IEntryDB *&arpDB) {
    return ExtensionToDB::QInstance().Unregister(auiExt, arpDB);
}

template <class T>
ErrorCode TGetOrCreateStream(const char *apNameText, T &arResult, bool abWriteable, Location *apOptionalStart) {
    ID id(apNameText);
    ErrorCode eresult = EC_NOT_EXIST;
    if (!abWriteable)
        eresult = SDirectory2::Retrieve(SDirectory2::GetReader(), id, arResult) ? EC_NONE : EC_NOT_EXIST;
    if (eresult != EC_NONE && (AllowRuntimeStreamCreation || abWriteable)) {
        LocationTree locs(apOptionalStart, &GlobalPaths::QInstance());
        RegisterFoundStreamTraverser traverser(id);
        Location *plocation = nullptr;
        eresult = locs.CreateStream(apNameText, arResult, plocation, abWriteable, &traverser);
    }
    return eresult;
}

ErrorCode GetStream(const ID &arID, BSTSmartPointer<Stream> &arpResult) {
    return static_cast<ErrorCode>(!SDirectory2::Retrieve(*SDirectory2::GetReader().GetPtr(), arID,
        arpResult));
}

ErrorCode GetOrCreateStream(const char *apNameText, BSTSmartPointer<Stream> &arpResult, bool abWriteable, Location *apOptionalStart) {
    return TGetOrCreateStream(apNameText, arpResult, abWriteable, apOptionalStart);
}

ErrorCode GetOrCreateAsyncStream(const char *apNameText, BSTSmartPointer<AsyncStream> &arpResult, bool abWriteable, Location *apOptionalStart) {
    return TGetOrCreateStream(apNameText, arpResult, abWriteable, apOptionalStart);
}

ErrorCode ReplicateAt(const BSFixedString &aSourceNameText, const ID &aTargetNameID, bool abRescanIfMissing, Location *apOptionalStart) {
    ID id(aSourceNameText);
    SDirectory2::WriterHandle hw = SDirectory2::GetWriter();
    ErrorCode eresult = EC_NOT_EXIST;
    if (SDirectory2::Exists(hw, id)) {
        SDirectory2::ReplicateTo(hw, aTargetNameID);
        eresult = EC_NONE;
    } else if (abRescanIfMissing) {
        // Registers the file where it is found, and its copy.
        class ReplicateFoundFunctor : public LocationTraverser {
        public:
            ReplicateFoundFunctor(const ID &arID, const ID &arTargetID, SDirectory2::WriterHandle &&amhW) : rID(arID), rTargetID(arTargetID), hW(std::move(amhW)) {}

        private:
            ReplicateFoundFunctor &operator=(ReplicateFoundFunctor &) { return *this; }

            virtual void ProcessName(const char *apNameText, Location &arSource) {
                SDirectory2::Register(hW, rID, apNameText, &arSource);
                SDirectory2::ReplicateTo(hW, rTargetID);
            }

            const ID &rID;
            const ID &rTargetID;
            SDirectory2::WriterHandle hW;
        };
        Info scratch;
        LocationTree locs(apOptionalStart, &GlobalPaths::QInstance());
        ReplicateFoundFunctor functor(id, aTargetNameID, std::move(hw));
        eresult = locs.GetInfo(aSourceNameText, scratch, &functor);
    }
    return eresult;
}

void RegisterArchive(const char *apNameText, Location *apOptionalStart, ArchiveFoundStreamCB *apCB) {
    if (!BSstrempty(apNameText)) {
        LocationTree locs(apOptionalStart, &GlobalPaths::QInstance());
        Archive2::Register(apNameText, &locs, apCB);
    }
}

void RegisterArchiveList(const char *apNameTextList, Location *apOptionalStart, ArchiveFoundStreamCB *apCB) {
    TraverseNameTextList(apNameTextList, [=](const char *apPath) { RegisterArchive(apPath, apOptionalStart, apCB); });
}

void RegisterArchive2(const char *apNameText, Location *apOptionalStart, ArchiveFoundStreamCB *apCB) {
    LocationTree locs(apOptionalStart, &GlobalPaths::QInstance());
    Archive2::Register(apNameText, &locs, apCB);
}

void RegisterArchive2List(const char *apNameTextList, Location *apOptionalStart, ArchiveFoundStreamCB *apCB) {
    TraverseNameTextList(apNameTextList, [=](const char *apPath) { RegisterArchive2(apPath, apOptionalStart, apCB); });
}

void RegisterNameFoundEventSink(BSTEventSink<NameFoundEvent> *apSink) {
    EventSources::QInstance().NameFoundEventSource.RegisterSink(apSink);
}

void UnregisterNameFoundEventSink(BSTEventSink<NameFoundEvent> *apSink) {
    EventSources::QInstance().NameFoundEventSource.UnregisterSink(apSink);
}

void RegisterPrefix(const char *apPrefixText, const char *apPrefixSkip, Location *apOptionalStart) {
    // Registers all files whose names begin so.
    class Traverser : public LocationTraverser {
    public:
        Traverser(const char *apPrefixSkip) : SD2Writer(SDirectory2::GetWriter()), pPrefixSkip(apPrefixSkip), rTable(RemapTable::QInstance()) {}
        virtual ~Traverser() {}

        const char *PrepareName(const char *apPrefix) const { return SkipPrefix(apPrefix, pPrefixSkip, rTable); }

    private:
        Traverser(const Traverser &) : rTable(RemapTable::QInstance()) {}
        const Traverser &operator=(const Traverser &) { return *this; }

        virtual void ProcessName(const char *apNameText, Location &arSource) {
            ID id(PrepareName(apNameText));
            SDirectory2::Register(SD2Writer, id, apNameText, &arSource);
            EventSources::QInstance().NameFoundEventSource.Notify(NameFoundEvent(apNameText, id, arSource));
        }

        SDirectory2::WriterHandle SD2Writer;
        const char *pPrefixSkip;
        const RemapTable &rTable;
    };

    LocationTree locs(apOptionalStart, &GlobalPaths::QInstance());
    Traverser traverser(apPrefixSkip);
    locs.TraversePrefix(apPrefixText, traverser);
}

void RegisterPrefixList(const char *apPrefixTextList, const char *apPrefixDirSkip, Location *apOptionalStart) {
    TraverseNameTextList(apPrefixTextList, [=](const char *apPath) { RegisterPrefix(apPath, apPrefixDirSkip, apOptionalStart); });
}

void Update() {
    GlobalLocations::QInstance().FlushPendingMounts();
}

const char *SkipPrefix(const char *apNameText, const char *apPrefix) {
    return SkipPrefix(apNameText, apPrefix, BSTSingletonImplicit<RemapTable>::QInstance());
}

}  // namespace BSResource

void *BSResource::DAP::Allocate(unsigned int auiSize) {
    return MemoryManager::Instance().Allocate(auiSize);
}

void BSResource::DAP::Deallocate(void *apPtr) {
    MemoryManager::Instance().Deallocate(apPtr);
}

void UnitTestBSResource() {}
