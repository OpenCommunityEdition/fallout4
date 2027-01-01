#pragma once
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/nibslodnodeenums.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"

class BSFixedString;
class NiNode;
class QueuedFile;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSSimpleList;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSModelDB { class BSModelProcessor; class HandleListHead; class NameContext; class QueuedHandles; struct DBTraits; }
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace BSModelDB {

class NameContext : public BSResource::NameContext {
    NameContext(const BSModelDB::NameContext & apNameText);
    NameContext();
public:
    NameContext(const char * apNameText);
    ~NameContext();
private:
    BSModelDB::NameContext & operator=(const BSModelDB::NameContext &);
};

enum PrepareState {
    PS_UNPREPARED,
    PS_PREPARING,
    PS_PREPARED,
};

struct DBTraits {
    struct ArgsType {
        ArgsType(const BSModelDB::DBTraits::ArgsType & aRhs);
        ArgsType(ENUM_LOD_MULT aeLODFadeMult, bool abPrepareAfterLoad, bool abFaceGenModel, unsigned int auiTextureLoadLevel, bool abUseErrorMarker, bool abPerformProcess, bool abCreateFadeNode, bool abLoadTextures);
        ArgsType();
        ~ArgsType();
        const BSModelDB::DBTraits::ArgsType & operator=(const BSModelDB::DBTraits::ArgsType & aRhs);
        ENUM_LOD_MULT eLODFadeMult;  // 0x0
        unsigned int uiLoadLevel;  // 0x4
        bool bPrepareAfterLoad : 1;  // 0x8
        bool bFaceGenModel : 1;  // 0x8
        bool bUseErrorMarker : 1;  // 0x8
        bool bPerformProcess : 1;  // 0x8
        bool bCreateFadeNode : 1;  // 0x8
        bool bLoadTextures : 1;  // 0x8
    };
    typedef NiPointer<NiNode> StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream, const char * apNameText, const BSModelDB::DBTraits::ArgsType & aArgs, NiPointer<NiNode> & arpNode, unsigned int & aruiFlags);
    static void Destroy(NiPointer<NiNode> & arpNode);
    static bool IsReleasable(const BSResource::ID &, const NiPointer<NiNode> &);
};

class BSModelProcessor : public BSTSingletonExplicit<BSModelDB::BSModelProcessor> {
public:
    virtual ~BSModelProcessor();
protected:
    virtual void PostCreate(const BSModelDB::DBTraits::ArgsType & arArgs, const char * apNameText, NiPointer<NiNode> & arNode, unsigned int & aruiFlags);
};

class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> {
public:
    typedef BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> BaseType;
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > HandleType;
private:
    QueuedHandles(const BSModelDB::QueuedHandles &);
public:
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile * apParent, bool abPausable);
    virtual ~QueuedHandles();
    BSResource::ErrorCode AddRequest(const char * apNameText, const BSModelDB::DBTraits::ArgsType & arArgs);
    void AddRequestList(const BSSimpleList<const char *> & arModelList, const char * apBasePath, const BSModelDB::DBTraits::ArgsType & arArgs);
private:
    BSModelDB::QueuedHandles & operator=(const BSModelDB::QueuedHandles &);
    virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &, const BSFixedString &, BSResource::ErrorCode);
    virtual bool TryCompleteTask();
};

class HandleListHead {
public:
    class HandleList {
    public:
        HandleList(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > && aHandle);
        void Add(BSModelDB::HandleListHead::HandleList *);
        void Insert(BSModelDB::HandleListHead::HandleList *);
        static BSModelDB::HandleListHead::HandleList * AddTo(BSModelDB::HandleListHead::HandleList * apHead, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > && aHandle);
        BSModelDB::HandleListHead::HandleList * Remove(BSModelDB::HandleListHead::HandleList *, bool &);
        const BSModelDB::HandleListHead::HandleList * QNext() const;
        const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > & QHandle() const;
        const BSModelDB::HandleListHead::HandleList * Find(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &);
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hHandle;  // 0x0
        BSModelDB::HandleListHead::HandleList * pNext;  // 0x8
    };
    HandleListHead();
    ~HandleListHead();
    void Add(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > && aHandle);
    void Clear();
    void Remove(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &);
    bool IsSet() const;
    void Swap(BSModelDB::HandleListHead & arWith);
    const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > & GetHandle() const;
private:
    BSModelDB::HandleListHead::HandleList * pHead;  // 0x0
};

}  // namespace BSModelDB
