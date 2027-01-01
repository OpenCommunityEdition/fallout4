#pragma once
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourceutil.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
template <> struct FactoryRequestQueueSize<BSTextureDB::DBTraits> {
    enum { Value = 1024 };
};
template <> struct FactoryReleaseSteps<BSTextureDB::DBTraits> {
    enum { Value = 64 };
};
}

template <> struct BSResourceDBToIOFileIndex<BSResource::EntryDB<BSTextureDB::DBTraits> > {
    static const IO_FILE_INDEX Result = IO_FILE_INDEX_TEXTURES;
};

class BSFixedString;
class NiTexture;
class QueuedFile;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; struct EntryBase; struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BSTextureDB { class NameContext; class QueuedHandles; class QueuedHandlesWithCallback; struct DBTraits; struct TextureIDs; }

namespace BSTextureDB {

struct TextureIDs : public BSTSingletonImplicit<BSTextureDB::TextureIDs> {
private:
    TextureIDs(const BSTextureDB::TextureIDs &);
public:
    TextureIDs();
    ~TextureIDs() {}
private:
    const BSTextureDB::TextureIDs & operator=(const BSTextureDB::TextureIDs &);
public:
    const BSResource::ID DDSID;
    const BSResource::ID DDXID;
    const BSResource::ID BTXID;
    const BSResource::ID EmptyID;
};

struct DBTraits {
    class ArgsType {
    public:
        ArgsType(const BSTextureDB::DBTraits::ArgsType &aRhs) :
            uiLoadLevel(aRhs.uiLoadLevel),
            bIsCubeMap(aRhs.bIsCubeMap),
            bReplicateCubeMap(aRhs.bReplicateCubeMap),
            bIsDDX(aRhs.bIsDDX),
            bIsSRGB(aRhs.bIsSRGB),
            AllowDegrade(aRhs.AllowDegrade) {
#ifdef BETAVERSION
            eContext = MemoryManager::Instance().GetContextTracker().GetMemContext();
#endif
        }
        ArgsType(unsigned int auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsDDX, bool abIsSRGB, bool aAllowDegrade) :
            uiLoadLevel(auiLoadLevel),
            bIsCubeMap(abIsCubeMap),
            bReplicateCubeMap(abReplicateCubeMap),
            bIsDDX(abIsDDX),
            bIsSRGB(abIsSRGB),
            AllowDegrade(aAllowDegrade) {
#ifdef BETAVERSION
            eContext = MemoryManager::Instance().GetContextTracker().GetMemContext();
#endif
        }
        ArgsType() : uiLoadLevel(0), bIsCubeMap(false), bReplicateCubeMap(false), bIsDDX(false), bIsSRGB(false), AllowDegrade(true) {
#ifdef BETAVERSION
            eContext = MemoryManager::Instance().GetContextTracker().GetMemContext();
#endif
        }
        ~ArgsType() {}
        const BSTextureDB::DBTraits::ArgsType & operator=(const BSTextureDB::DBTraits::ArgsType & aRhs) {
#ifdef BETAVERSION
            eContext = MemoryManager::Instance().GetContextTracker().GetMemContext();
#endif
            uiLoadLevel = aRhs.uiLoadLevel;
            bIsCubeMap = aRhs.bIsCubeMap;
            bReplicateCubeMap = aRhs.bReplicateCubeMap;
            bIsDDX = aRhs.bIsDDX;
            bIsSRGB = aRhs.bIsSRGB;
            AllowDegrade = aRhs.AllowDegrade;
            return *this;
        }
        void SetIsDDX(bool);
        unsigned int QLoadLevel() const { return uiLoadLevel; }
        bool QIsCubeMap() const;
        bool QReplicateCubeMap() const;
        bool QIsDDX() const { return bIsDDX; }
        bool QIsSRGB() const { return bIsSRGB; }
        bool QAllowDegrade() const { return AllowDegrade; }
    private:
#ifdef BETAVERSION
        MEM_CONTEXT eContext;
#endif
        unsigned int uiLoadLevel;
        bool bIsCubeMap;
        bool bReplicateCubeMap;
        bool bIsDDX;
        bool bIsSRGB;
        bool AllowDegrade;
#ifdef BETAVERSION
    public:
        MEM_CONTEXT QContext() const { return eContext; }
#endif
    };
    typedef NiPointer<NiTexture> StorageType;
    typedef NiPointer<NiTexture> DataType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arpStream, const char *apNameText, const BSTextureDB::DBTraits::ArgsType &aArgs, NiPointer<NiTexture> &arpTexture);
    static void Destroy(NiPointer<NiTexture> &arpTexture);
    static bool IsReleasable(const BSResource::ID &, const NiPointer<NiTexture> &);
    static unsigned int UserFlush(BSResource::IEntryDB::NotifyLoadDone *, unsigned int);
    static bool UserWaitForEntry(BSResource::EntryBase *apEntry, unsigned int aMaxPriority);
};

class NameContext : public BSResource::NameContext {
    NameContext(const BSTextureDB::NameContext &apNameText);
    NameContext();
public:
    NameContext(const char *apNameText);
    ~NameContext();
private:
    BSTextureDB::NameContext & operator=(const BSTextureDB::NameContext &);
};

}  // namespace BSTextureDB

namespace BSTextureDB {

class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2> {
public:
    typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2> BaseType;
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > HandleType;
private:
    QueuedHandles();
    QueuedHandles(const BSTextureDB::QueuedHandles &);
public:
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    virtual ~QueuedHandles();
    void AddRequest(const char *arID, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
    void AddRequest(const BSResource::ID &arID, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
protected:
    virtual unsigned int DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
private:
    BSTextureDB::QueuedHandles & operator=(const BSTextureDB::QueuedHandles &);
    virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &, const BSFixedString &, BSResource::ErrorCode);
    virtual bool TryCompleteTask();
};

class QueuedHandlesWithCallback : public BSTextureDB::QueuedHandles {
    QueuedHandlesWithCallback(const BSTextureDB::QueuedHandlesWithCallback &);
public:
    QueuedHandlesWithCallback(IO_TASK_PRIORITY aePriority, QueuedFile *apParent) :
        BSTextureDB::QueuedHandles(aePriority, apParent),
        pArg(0),
        pCallback(0) {
    }
    void SetCallback(void *apArg, void (*apCallback)(void *)) {
        pArg = apArg;
        pCallback = apCallback;
    }
protected:
    virtual void DoOnCollectionFinished() {
        BSQueuedResourceCollectionBase::DoOnCollectionFinished();
        if (pCallback)
            pCallback(pArg);
    }
private:
    BSTextureDB::QueuedHandlesWithCallback & operator=(const BSTextureDB::QueuedHandlesWithCallback &);
    void *pArg;
    void (*pCallback)(void *);
};

}  // namespace BSTextureDB
