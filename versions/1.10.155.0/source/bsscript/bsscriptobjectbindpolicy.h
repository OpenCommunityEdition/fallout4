#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscripttypeinfo.h"

class BSFixedString;
class BSStorage;
template <class T, class U> class BSTScrapHashMap;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTSmallSharedArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class BoundScript; class IVirtualMachine; class MergedBoundScript; class Object; class Variable; struct IFindBoundObjectFunctor; struct IHandleReaderWriter; struct IVMObjectBindInterface; }

namespace BSScript {

struct IFindBoundObjectFunctor {
    virtual ~IFindBoundObjectFunctor() {}
    virtual bool operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &) const = 0;
private:
    IFindBoundObjectFunctor(const IFindBoundObjectFunctor &);
public:
    IFindBoundObjectFunctor();
private:
    IFindBoundObjectFunctor &operator=(const IFindBoundObjectFunctor &);
};

struct IVMObjectBindInterface {
    virtual ~IVMObjectBindInterface() {}
    virtual unsigned __int64 GetBoundHandle(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool TypeCanBeBound(const BSFixedString &, unsigned __int64) = 0;
    virtual void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &, unsigned __int64, bool) = 0;
    virtual void HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &, unsigned __int64, bool) = 0;
    virtual void RemoveAllBoundObjects(unsigned __int64) = 0;
    virtual void RemoveAllDiskLoadedBoundObjects(unsigned __int64) = 0;
    virtual void HandleCObjectDeletion(unsigned __int64) = 0;
    virtual void UnbindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool CreateObject(const BSFixedString &, unsigned int, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool InitObjectProperties(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &, const BSTScrapHashMap<BSFixedString, Variable> &, unsigned int, bool) = 0;
};

class ObjectBindPolicy {
public:
    typedef BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > BoundScriptArray;
    typedef BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >, BSTDefaultScatterTable> BoundScriptMap;
    virtual ~ObjectBindPolicy();
    virtual void EnsureBaseDataLoaded(unsigned __int64) = 0;
    virtual void ObjectNoLongerNeeded(unsigned __int64) = 0;
protected:
    virtual void AddBoundInfoImpl(unsigned __int64) = 0;
    virtual void ClearBoundInfoImpl(unsigned __int64) = 0;
    virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64) = 0;
    virtual void ClearAllBoundInfoImpl() = 0;
    virtual void PostBindObject(unsigned __int64) const = 0;
    virtual unsigned int GetExtraInfoSize(unsigned __int64) const = 0;
    virtual void WriteExtraInfo(unsigned __int64, const IHandleReaderWriter &, BSStorage &) const = 0;
    virtual void ReadExtraInfo(unsigned __int64, unsigned short, const IHandleReaderWriter &, const BSStorage &) = 0;
    virtual bool IsIgnoringClear() const = 0;
    virtual void ResolveProperties(unsigned __int64, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &, bool) = 0;
    virtual void ResolveProperties(unsigned __int64, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &, const MergedBoundScript &, bool) = 0;
    virtual void ConvertProperties(unsigned __int64, const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &, bool, BSTScrapHashMap<BSFixedString, Variable> &, unsigned int &) const = 0;
    virtual void ConvertProperties(unsigned __int64, const MergedBoundScript &, bool, BSTScrapHashMap<BSFixedString, Variable> &, unsigned int &) const = 0;
public:
    void GetBoundInfoDiff(unsigned __int64 auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &arBoundScripts) const;
    void GetBoundInfo(unsigned __int64 auiCObjHandle, BSScrapArray<MergedBoundScript> &arBoundScripts) const;
    void GetBoundInfoWithDeleted(unsigned __int64, BSScrapArray<MergedBoundScript> &) const;
    MergedBoundScript GetSingleBoundInfo(unsigned __int64 auiCObjHandle, const BSFixedString &asObjName) const;
    void GetInitialPropertyValues(unsigned __int64 auiCObjHandle, const BSFixedString &asObjName, BSTScrapHashMap<BSFixedString, Variable> &arkPropertyValues, unsigned int &aruiFailedConversionCount) const;
    bool HasBoundInfo(unsigned __int64 auiCObjHandle) const;
    bool BoundInfoChanged(unsigned __int64 auiCObjHandle, const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &arBoundScripts) const;
    void AddBoundInfo(unsigned __int64 auiCObjHandle, const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > &akBoundScripts);
    void ClearBoundInfo(unsigned __int64 auiCObjHandle);
    void ClearAllDiskLoadedBoundInfo();
    void ClearAllBoundInfo();
    void ClearDiskLoadedBoundInfo(unsigned __int64 auiCObjHandle);
    void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apObj, unsigned __int64 auiCObjHandle);
    void HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apObj, unsigned __int64 auiCObjHandle, bool abLoadedFromDisk);
    void UnbindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &apObj);
    unsigned int GetBoundInfoSize(unsigned __int64 auiCObjHandle) const;
    void FillBoundInfoBuffer(unsigned __int64 auiCObjHandle, const IHandleReaderWriter &akHandleReaderWriter, BSStorage &arkStorage) const;
    void LoadFromBoundInfoBuffer(unsigned __int64 auiCObjHandle, const IHandleReaderWriter &akHandleReaderWriter, const BSStorage &akStorage);
    unsigned int GetScriptedObjectCount() const;
    bool FindBoundObject(unsigned __int64 auiCObjHandle, const IFindBoundObjectFunctor &akFunctor) const;
protected:
    static unsigned int GetStringSaveSize(const BSFixedString &asStr);
    static bool ReadString(const BSStorage &akStorage, BSFixedString &arsStr);
    static bool WriteString(BSStorage &arkStorage, const BSFixedString &asStr);
    static bool ReadObjectHandle(const BSStorage &akStorage, const IHandleReaderWriter &akHandleReaderWriter, unsigned short ausReadHandleVersion, unsigned __int64 &arhHandle);
    static bool WriteObjectHandle(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter, unsigned __int64 ahHandle);
    static unsigned int GetBoundInfoSaveSize(const BoundScript *akBoundInfo);
    static bool ReadBoundInfo(const BSStorage &aStorage, const IHandleReaderWriter &aHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arpBoundInfo);
    static bool WriteBoundInfo(BSStorage &arkStorage, const IHandleReaderWriter &akHandleReaderWriter, const BoundScript *akBoundInfo);
private:
    void GetBoundInfoImpl(unsigned __int64 auiCObjHandle, bool abIncludeDeleted, BSScrapArray<MergedBoundScript> &arBoundScripts) const;
    static bool ReadPropertyValue(const BSStorage &aStorage, const IHandleReaderWriter &aHandleReaderWriter, unsigned short ausHandleVersion, BSFixedString &arsName, BoundScript::SimpleValue &arValue);
    static bool WritePropertyValue(BSStorage &arStorage, const IHandleReaderWriter &aHandleReaderWriter, const BSFixedString &asName, const BoundScript::SimpleValue &aValue);
    static bool ReadSingleValue(TypeInfo::RawType aeValueType, const IHandleReaderWriter &aHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage &aStorage, BoundScript::SimpleValue &arValue);
    static bool WriteSingleValue(TypeInfo::RawType aeValueType, BSStorage &arStorage, const IHandleReaderWriter &aHandleReaderWriter, const BoundScript::SimpleValue &aValue);
protected:
    IVirtualMachine *pVM;
    IVMObjectBindInterface *pBindInterface;
    BSSpinLock kAttachedScriptsLock;
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >, BSTDefaultScatterTable> kAttachedScripts;
};

}  // namespace BSScript
