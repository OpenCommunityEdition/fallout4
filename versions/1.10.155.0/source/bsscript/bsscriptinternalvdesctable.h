#pragma once

class BSFixedString;
template <class T, class U> struct BSTTuple;
namespace BSScript { class TypeInfo; }
namespace BSScript { namespace Internal { class StackIndexMap; class VDescTable; }}

namespace BSScript {

namespace Internal {

class VDescTable {
public:
    typedef BSTTuple<BSFixedString, BSScript::TypeInfo> EntryType;
private:
    static const BSTTuple<BSFixedString, BSScript::TypeInfo> & QEmpty();
    VDescTable(const BSScript::Internal::VDescTable &);
public:
    VDescTable(unsigned int auiParamCount, unsigned int auiLocalsCount);
    VDescTable();
    ~VDescTable();
    unsigned int QParamCount() const;
    unsigned int QLocalCount() const;
    unsigned int QEntryCount() const;
    BSTTuple<BSFixedString, BSScript::TypeInfo> & operator[](unsigned int auiIndex);
    const BSTTuple<BSFixedString, BSScript::TypeInfo> & operator[](unsigned int auiIndex) const;
    void GetParam(unsigned int auiParam, BSFixedString & arsParamName, BSScript::TypeInfo & arkParamType) const;
    void GetLocal(unsigned int auiLocal, BSFixedString & arsLocalName, BSScript::TypeInfo & arkLocalType) const;
    void Adopt(BSScript::Internal::VDescTable & arDescTable);
private:
    const BSScript::Internal::VDescTable & operator=(const BSScript::Internal::VDescTable &);
    void RemoveTable();
    BSTTuple<BSFixedString, BSScript::TypeInfo> * pEntries;  // 0x0
    unsigned short usParamCount;  // 0x8
    unsigned short usTotalEntries;  // 0xa
};

class StackIndexMap {
public:
    struct Slot {
    private:
        Slot(const BSScript::Internal::StackIndexMap::Slot &);
    public:
        Slot();
        ~Slot();
    private:
        const BSScript::Internal::StackIndexMap::Slot & operator=(const BSScript::Internal::StackIndexMap::Slot &);
    public:
        unsigned int uiIndex;  // 0x0
    };
private:
    StackIndexMap(const BSScript::Internal::StackIndexMap & arDesc);
public:
    StackIndexMap(const BSScript::Internal::VDescTable & arDesc);
    StackIndexMap();
    ~StackIndexMap();
    bool GetIndex(const BSScript::Internal::VDescTable & arDescTable, const BSFixedString & arKey, unsigned int & aruiIndex) const;
private:
    const BSScript::Internal::StackIndexMap & operator=(const BSScript::Internal::StackIndexMap &);
    static const unsigned int uiEmptySlot;
    BSScript::Internal::StackIndexMap::Slot * pkSlots;  // 0x0
    unsigned int uiSize;  // 0x8
};

}  // namespace Internal

}  // namespace BSScript
