#pragma once
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
template <class T, class U> class BSTScrapHashMap;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class BoundScript; class MergedBoundScript; }

namespace BSScript {

class BoundScript : public BSIntrusiveRefCounted {
public:
    enum DiffType {
        DIFF_ADD,
        DIFF_EDIT,
        DIFF_INHERITED,
        DIFF_DELETE,
    };
    class SimpleValue {
    public:
        SimpleValue(BSScript::BoundScript::SimpleValue && arOther);
        SimpleValue(const BSScript::BoundScript::SimpleValue & arOther);
        SimpleValue(BSScript::TypeInfo::RawType arOther);
        SimpleValue();
        ~SimpleValue();
        BSScript::BoundScript::SimpleValue & operator=(BSScript::BoundScript::SimpleValue && arOther);
        BSScript::BoundScript::SimpleValue & operator=(const BSScript::BoundScript::SimpleValue & arOther);
        void FromNone();
        void FromObjectHandle(unsigned __int64 ahHandle);
        void FromInt(int aiValue);
        void FromFloat(float afValue);
        void FromString(const BSFixedString & asValue);
        void FromBool(bool abValue);
        void FromArray(const BSScrapArray<BSScript::BoundScript::SimpleValue> & akValue);
        void FromStruct(const BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> & aValue);
        BSScript::TypeInfo::RawType QType() const;
        BSScript::BoundScript::DiffType QDiffType() const;
        void AsObjectHandle(unsigned __int64 & arhValue) const;
        void AsInt(int & ariValue) const;
        void AsFloat(float & arfValue) const;
        void AsString(BSFixedString & arsValue) const;
        void AsBool(bool & arbValue) const;
        void AsArray(BSScrapArray<BSScript::BoundScript::SimpleValue> & arkValue) const;
        void AsStruct(BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> & arValue) const;
        unsigned int ArraySize() const;
        unsigned int StructSize() const;
        void SetDiffType(BSScript::BoundScript::DiffType aeDiffType);
        bool operator==(const BSScript::BoundScript::SimpleValue & arOther) const;
        bool operator!=(const BSScript::BoundScript::SimpleValue &) const;
    private:
        void ConstructArray(unsigned int auiSize);
        void ConstructStruct(unsigned int auiSize);
        void DestructValue();
        static const unsigned int uiLengthElementC;
        static const unsigned int uiPointerElementC;
        static const unsigned int uiObjectHandleElementC;
        unsigned int eType : 16;  // 0x0
        BSScript::BoundScript::DiffType eDiffType : 16;  // 0x0
        __int64 data[2];  // 0x8
    };
    struct PropertySetting {
        BSFixedString name;  // 0x0
        BSScript::BoundScript::SimpleValue value;  // 0x8
    };
    typedef BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> PropertyValueMapType;
    static void Create(BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & arOutResult, const BSFixedString & asType, BSScript::BoundScript::DiffType aeDiffType, const BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> & arCopyFrom);
    static void Create(BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & arOutResult, const BSFixedString & asType, BSScript::BoundScript::DiffType aeDiffType, const BSScript::BoundScript & arCopyFrom);
    static void Create(BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & arOutResult, const BSFixedString & asType, BSScript::BoundScript::DiffType aeDiffType);
    static void Create(BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & arOutResult, const BSFixedString & asType, BSScript::BoundScript::DiffType aeDiffType, unsigned int auiPropCount, const BSScript::BoundScript::PropertySetting * apValues);
    static void Copy(BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & arOutResult, const BSScript::BoundScript & arCopyFrom);
    static void MergeWithParent(BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & arOutMerged, const BSScript::BoundScript & arChild, const BSScript::BoundScript & arParent);
    static void MakeDiff(BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & arOutDiff, const BSScript::BoundScript & arChild);
    ~BoundScript();
private:
    static void operator delete(void *, unsigned int);
public:
    static void operator delete(void * apMem);
    const BSFixedString & QType() const;
    BSScript::BoundScript::DiffType QDiffType() const;
    void SetDiffType(BSScript::BoundScript::DiffType aeDiffType);
    bool operator==(const BSScript::BoundScript & arOther) const;
    bool operator!=(const BSScript::BoundScript &) const;
    unsigned int QPropertyCount() const;
    BSScript::BoundScript::PropertySetting & QProperty(unsigned int auiIndex);
    const BSScript::BoundScript::PropertySetting & QProperty(unsigned int auiIndex) const;
    void RemoveProperty(unsigned int auiPropIndex);
    bool ReplaceProperty(unsigned int auiPropToReplaceIndex, const BSFixedString & asNewPropName, BSScript::BoundScript::SimpleValue aNewPropValue);
    unsigned int GetPropertyIndex(const BSFixedString & arName) const;
    void ClearProperties();
    void GetProperties(BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> & arOutput, bool abClearExisting) const;
private:
    BoundScript(const BSScript::BoundScript &);
    BoundScript(const BSFixedString & asType, BSScript::BoundScript::DiffType aeDiffType, unsigned int auiPropertyCount, const BSScript::BoundScript::PropertySetting * apProperties);
    BSScript::BoundScript & operator=(const BSScript::BoundScript &);
    static void * operator new(unsigned __int64 auiObjectSize, unsigned int auiPropCount);
    BSFixedString sType;  // 0x8
    BSScript::BoundScript::DiffType eDiffType : 3;  // 0x10
    unsigned int uiPropertyCount : 29;  // 0x10
};

class MergedBoundScript {
public:
    MergedBoundScript(const BSScript::MergedBoundScript & arkOther);
    MergedBoundScript(const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & apkChildScript, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> & apkParentScript);
    MergedBoundScript();
    BSScript::MergedBoundScript & operator=(const BSScript::MergedBoundScript & arkOther);
    bool QHasData() const;
    const BSFixedString & GetType() const;
    BSScript::BoundScript::DiffType GetDiffType() const;
    void GetProperties(BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> & arkPropertyValueMap) const;
    unsigned int GetPropertyCount() const;
    unsigned int GetMaxPropertyCount() const;
private:
    BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pkChildScript;  // 0x0
    BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pkParentScript;  // 0x8
};

}  // namespace BSScript
