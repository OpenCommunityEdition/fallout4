#pragma once
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template <class T, class U> class BSTScrapHashMap;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;namespace BSScript { class BoundScript; class MergedBoundScript; }

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptBoundScript.h"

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
        SimpleValue(SimpleValue &&arOther);
        SimpleValue(const SimpleValue &arOther);
        SimpleValue(TypeInfo::RawType arOther);
        SimpleValue() : eType(TypeInfo::NONE), eDiffType(DIFF_EDIT) {
            data[uiLengthElementC] = 0;
            data[uiPointerElementC] = 0;
        }
        ~SimpleValue();
        SimpleValue &operator=(SimpleValue &&arOther);
        SimpleValue &operator=(const SimpleValue &arOther);
        void FromNone();
        void FromObjectHandle(unsigned __int64 ahHandle);
        void FromInt(int aiValue);
        void FromFloat(float afValue);
        void FromString(const BSFixedString &asValue);
        void FromBool(bool abValue);
        void FromArray(const BSScrapArray<SimpleValue> &akValue);
        void FromStruct(const BSTScrapHashMap<BSFixedString, SimpleValue> &aValue);
        TypeInfo::RawType QType() const { return static_cast<TypeInfo::RawType>(eType); }
        DiffType QDiffType() const { return eDiffType; }
        void AsObjectHandle(unsigned __int64 &arhValue) const;
        void AsInt(int &ariValue) const;
        void AsFloat(float &arfValue) const;
        void AsString(BSFixedString &arsValue) const;
        void AsBool(bool &arbValue) const;
        void AsArray(BSScrapArray<SimpleValue> &arkValue) const;
        void AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue> &arValue) const;
        unsigned int ArraySize() const;
        unsigned int StructSize() const;
        void SetDiffType(DiffType aeDiffType) { eDiffType = aeDiffType; }
        bool operator==(const SimpleValue &arOther) const;
        bool operator!=(const SimpleValue &) const;
    private:
        void ConstructArray(unsigned int auiSize);
        void ConstructStruct(unsigned int auiSize);
        void DestructValue();
        static const unsigned int uiLengthElementC = 0;
        static const unsigned int uiPointerElementC = 1;
        static const unsigned int uiObjectHandleElementC = 0;
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];
    };
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };
    typedef BSTScrapHashMap<BSFixedString, SimpleValue> PropertyValueMapType;
    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutResult, const BSFixedString &asType, DiffType aeDiffType, const BSTScrapHashMap<BSFixedString, SimpleValue> &arCopyFrom);
    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutResult, const BSFixedString &asType, DiffType aeDiffType, const BoundScript &arCopyFrom);
    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutResult, const BSFixedString &asType, DiffType aeDiffType);
    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutResult, const BSFixedString &asType, DiffType aeDiffType, unsigned int auiPropCount, const PropertySetting *apValues);
    static void Copy(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutResult, const BoundScript &arCopyFrom);
    static void MergeWithParent(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutMerged, const BoundScript &arChild, const BoundScript &arParent);
    static void MakeDiff(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutDiff, const BoundScript &arChild);
    ~BoundScript() { ClearProperties(); }
private:
    static void operator delete(void *, unsigned int);
public:
    static void operator delete(void *apMem) {
        if (apMem)
            ourFree(apMem);
    }
    const BSFixedString &QType() const { return sType; }
    DiffType QDiffType() const { return eDiffType; }
    void SetDiffType(DiffType aeDiffType) { eDiffType = aeDiffType; }
    bool operator==(const BoundScript &arOther) const;
    bool operator!=(const BoundScript &) const;
    unsigned int QPropertyCount() const { return uiPropertyCount; }
    PropertySetting &QProperty(unsigned int auiIndex) { return reinterpret_cast<PropertySetting *>(this + 1)[auiIndex]; }
    const PropertySetting &QProperty(unsigned int auiIndex) const { return reinterpret_cast<const PropertySetting *>(this + 1)[auiIndex]; }
    void RemoveProperty(unsigned int auiPropIndex);
    bool ReplaceProperty(unsigned int auiPropToReplaceIndex, const BSFixedString &asNewPropName, SimpleValue aNewPropValue);
    unsigned int GetPropertyIndex(const BSFixedString &arName) const;
    void ClearProperties();
    void GetProperties(BSTScrapHashMap<BSFixedString, SimpleValue> &arOutput, bool abClearExisting) const;

    template <class Allocator>
    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutResult, const BSFixedString &asType, DiffType aeDiffType,
                       const BSTArray<PropertySetting, Allocator> &arValues);

    // Calls a functor ForEachResult(name, value) for the properties until it returns Stop.
    template <class T>
    BSContainer::ForEachResult ForEachProperty(T &arFunc) const;

private:
    BoundScript(const BoundScript &);
    BoundScript(const BSFixedString &asType, DiffType aeDiffType, unsigned int auiPropertyCount, const PropertySetting *apProperties);
    BoundScript &operator=(const BoundScript &);
    static void *operator new(unsigned __int64 auiObjectSize, unsigned int auiPropCount) {
        return ourMalloc(auiObjectSize + auiPropCount * sizeof(PropertySetting));
    }
    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned int uiPropertyCount : 29;
};

template <class Allocator>
void BoundScript::Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &arOutResult, const BSFixedString &asType, DiffType aeDiffType,
                         const BSTArray<PropertySetting, Allocator> &arValues) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 290);
    unsigned int uiCount = arValues.QSize();
    arOutResult = new (uiCount) BoundScript(asType, aeDiffType, uiCount, uiCount > 0 ? &arValues[0] : 0);
}

template <class T>
BSContainer::ForEachResult BoundScript::ForEachProperty(T &arFunc) const {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int uiProp = 0, uiCount = uiPropertyCount; uiProp < uiCount && eResult == BSContainer::Continue; uiProp++) {
        const PropertySetting &rProp = QProperty(uiProp);
        eResult = arFunc(rProp.name, rProp.value);
    }
    return eResult;
}

class MergedBoundScript {
public:
    MergedBoundScript(const MergedBoundScript &arkOther) : pkChildScript(arkOther.pkChildScript), pkParentScript(arkOther.pkParentScript) {}
    MergedBoundScript(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &apkChildScript, const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> &apkParentScript)
        : pkChildScript(apkChildScript), pkParentScript(apkParentScript) {}
    MergedBoundScript() {  }
    MergedBoundScript &operator=(const MergedBoundScript &arkOther) {
        pkChildScript = arkOther.pkChildScript;
        pkParentScript = arkOther.pkParentScript;
        return *this;
    }
    bool QHasData() const { return pkChildScript || pkParentScript; }
    const BSFixedString &GetType() const;
    BoundScript::DiffType GetDiffType() const;
    void GetProperties(BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue> &arkPropertyValueMap) const;
    unsigned int GetPropertyCount() const;
    unsigned int GetMaxPropertyCount() const;
private:
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> pkChildScript;
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> pkParentScript;
};

}  // namespace BSScript
