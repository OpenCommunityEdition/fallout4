#pragma once
#include "bscore/bstsingleton.h"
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
    ~TextureIDs();
private:
    const BSTextureDB::TextureIDs & operator=(const BSTextureDB::TextureIDs &);
public:
    const BSResource::ID DDSID;  // 0x0
    const BSResource::ID DDXID;  // 0xc
    const BSResource::ID BTXID;  // 0x18
    const BSResource::ID EmptyID;  // 0x24
};

struct DBTraits {
    class ArgsType {
    public:
        ArgsType(const BSTextureDB::DBTraits::ArgsType & aRhs);
        ArgsType(unsigned int auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsDDX, bool abIsSRGB, bool aAllowDegrade);
        ArgsType();
        ~ArgsType();
        const BSTextureDB::DBTraits::ArgsType & operator=(const BSTextureDB::DBTraits::ArgsType & aRhs);
        void SetIsDDX(bool);
        unsigned int QLoadLevel() const;
        bool QIsCubeMap() const;
        bool QReplicateCubeMap() const;
        bool QIsDDX() const;
        bool QIsSRGB() const;
        bool QAllowDegrade() const;
    private:
        unsigned int uiLoadLevel;  // 0x0
        bool bIsCubeMap;  // 0x4
        bool bReplicateCubeMap;  // 0x5
        bool bIsDDX;  // 0x6
        bool bIsSRGB;  // 0x7
        bool AllowDegrade;  // 0x8
    };
    typedef NiPointer<NiTexture> StorageType;
    typedef NiPointer<NiTexture> DataType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream, const char * apNameText, const BSTextureDB::DBTraits::ArgsType & aArgs, NiPointer<NiTexture> & arpTexture);
    static void Destroy(NiPointer<NiTexture> & arpTexture);
    static bool IsReleasable(const BSResource::ID &, const NiPointer<NiTexture> &);
    static unsigned int UserFlush(BSResource::IEntryDB::NotifyLoadDone *, unsigned int);
    static bool UserWaitForEntry(BSResource::EntryBase * apEntry, unsigned int aMaxPriority);
};

class NameContext : public BSResource::NameContext {
    NameContext(const BSTextureDB::NameContext & apNameText);
    NameContext();
public:
    NameContext(const char * apNameText);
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
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    virtual ~QueuedHandles();
    void AddRequest(const char * arID, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
    void AddRequest(const BSResource::ID & arID, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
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
    QueuedHandlesWithCallback(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    void SetCallback(void * apArg, void (*apCallback)(void *));
protected:
    virtual void DoOnCollectionFinished();
private:
    BSTextureDB::QueuedHandlesWithCallback & operator=(const BSTextureDB::QueuedHandlesWithCallback &);
    void * pArg;  // 0xd0
    void (*pCallback)(void *);  // 0xd8
};

}  // namespace BSTextureDB
