#pragma once
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "facegen/fanfgfile.hpp"
#include "facegen/trifileio.hpp"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFaceGenMorphData;
class BSFixedString;
class BSResourceFaceGenBinaryFile;
class QueuedFile;
class TESModelTri;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSFaceGenDB { class BaseData; }
namespace BSFaceGenDB { namespace FG { class CoordData; }}
namespace BSFaceGenDB { namespace TRI { class QueuedHandles; class TriData; struct DBTraits; }}
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }

namespace BSFaceGenDB {

class BaseData : public BSIntrusiveRefCounted {
public:
    const BSFixedString & QName() const;
private:
    BaseData(const BSFaceGenDB::BaseData & arFile);
protected:
    BaseData(BSResourceFaceGenBinaryFile & arFile);
    ~BaseData();
private:
    const BSFaceGenDB::BaseData & operator=(const BSFaceGenDB::BaseData &);
    BSFixedString Name;  // 0x8
};

namespace TRI {

struct DBTraits {
    struct ArgsType {
        ArgsType(const BSFaceGenDB::TRI::DBTraits::ArgsType &aRhs)
            : WrinkleMapPath(aRhs.WrinkleMapPath), uiBaseVertexCount(aRhs.uiBaseVertexCount), bHair(aRhs.bHair),
              bOverrideBaseVertexCount(aRhs.bOverrideBaseVertexCount), bHasWrinkleData(aRhs.bHasWrinkleData) {}
        ArgsType(bool abHair, unsigned int auiBaseVertexCount, bool abOverrideBaseVertexCount, bool abHasWrinkleData, const char *apWrinkleMapPath)
            : WrinkleMapPath(apWrinkleMapPath), uiBaseVertexCount(auiBaseVertexCount), bHair(abHair),
              bOverrideBaseVertexCount(abOverrideBaseVertexCount), bHasWrinkleData(abHasWrinkleData) {}
        ArgsType() : uiBaseVertexCount(0), bHair(false), bOverrideBaseVertexCount(false), bHasWrinkleData(false) {}
        ~ArgsType() {}
        const BSFaceGenDB::TRI::DBTraits::ArgsType &operator=(const BSFaceGenDB::TRI::DBTraits::ArgsType &aRhs) {
            bHair = aRhs.bHair;
            uiBaseVertexCount = aRhs.uiBaseVertexCount;
            bOverrideBaseVertexCount = aRhs.bOverrideBaseVertexCount;
            bHasWrinkleData = aRhs.bHasWrinkleData;
            WrinkleMapPath = aRhs.WrinkleMapPath;
            return *this;
        }
        BSFixedString WrinkleMapPath;  // 0x0
        unsigned int uiBaseVertexCount;  // 0x8
        bool bHair;  // 0xc
        bool bOverrideBaseVertexCount;  // 0xd
        bool bHasWrinkleData;  // 0xe
    };
    typedef BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, const char * apNameText, const BSFaceGenDB::TRI::DBTraits::ArgsType & arArgs, BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> & arspTriData);
    static void Destroy(BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> & arspTriData);
    static bool IsReleasable(const BSResource::ID &, const BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> &);
};

class TriData : public BSFaceGenDB::BaseData {
    TriData(const BSFaceGenDB::TRI::TriData &);
public:
    TriData(BSResourceFaceGenBinaryFile & arFile, const char * apNameText, const BSFaceGenDB::TRI::DBTraits::ArgsType & arArgs);
    ~TriData();
    const FffTriFileDataS &QData() const { return Data; }
    BSFaceGenMorphData *QMorphData() { return spMorphData; }
    const BSFaceGenMorphData * QMorphData() const;
private:
    const BSFaceGenDB::TRI::TriData & operator=(const BSFaceGenDB::TRI::TriData &);
    FffTriFileDataS Data;  // 0x10
    NiPointer<BSFaceGenMorphData> spMorphData;  // 0x58
};

class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2> {
public:
    typedef BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2> BaseType;
    typedef BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > HandleType;
private:
    QueuedHandles(const BSFaceGenDB::TRI::QueuedHandles &);
    QueuedHandles();
public:
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    virtual ~QueuedHandles() {}
    void AddRequest(TESModelTri * apTESModelTri, const BSFaceGenDB::TRI::DBTraits::ArgsType & arArgs);
private:
    const BSFaceGenDB::TRI::QueuedHandles & operator=(const BSFaceGenDB::TRI::QueuedHandles &);
    virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > &, const BSFixedString &, BSResource::ErrorCode);
};

}  // namespace TRI

namespace FG {

struct DBTraits {
    typedef BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount> StorageType;
    typedef bool ArgsType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, bool, BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount> &);
    static void Destroy(BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount> & arspCoordData);
    static bool IsReleasable(const BSResource::ID &, const BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount> &);
};

class CoordData : public BSFaceGenDB::BaseData {
    CoordData(const BSFaceGenDB::FG::CoordData & arFile);
public:
    CoordData(BSResourceFaceGenBinaryFile & arFile);
    ~CoordData();
    FanFgFileDataS & QData();
    const FanFgFileDataS & QData() const;
private:
    const BSFaceGenDB::FG::CoordData & operator=(const BSFaceGenDB::FG::CoordData &);
    FanFgFileDataS Data;  // 0x10
};

}  // namespace FG

}  // namespace BSFaceGenDB
