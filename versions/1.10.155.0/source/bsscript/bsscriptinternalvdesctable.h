#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsttuple.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptInternalVDescTable.h"

namespace BSScript {
namespace Internal {
class StackIndexMap;
class VDescTable;
}}

namespace BSScript {

namespace Internal {

class VDescTable {
public:
    typedef BSTTuple<BSFixedString, TypeInfo> EntryType;
private:
    static const BSTTuple<BSFixedString, TypeInfo> &QEmpty() {
        static BSTTuple<BSFixedString, TypeInfo> instance;
        return instance;
    }

    VDescTable(const VDescTable &);
public:
    VDescTable(unsigned int auiParamCount, unsigned int auiLocalsCount);
    VDescTable();
    ~VDescTable();
    unsigned int QParamCount() const { return usParamCount; }

    unsigned int QLocalCount() const {
        BSASSERT(57, usTotalEntries >= usParamCount, "More parameters than total entries");
        return usTotalEntries - usParamCount;
    }

    unsigned int QEntryCount() const { return usTotalEntries; }

    BSTTuple<BSFixedString, TypeInfo> &operator[](unsigned int auiIndex) {
        BSASSERT(69, auiIndex < usTotalEntries, "Bad index");
        return pEntries[auiIndex];
    }

    const BSTTuple<BSFixedString, TypeInfo> &operator[](unsigned int auiIndex) const {
        return auiIndex < usTotalEntries ? pEntries[auiIndex] : QEmpty();
    }

    void GetParam(unsigned int auiParam, BSFixedString &arsParamName, TypeInfo &arkParamType) const {
        const BSTTuple<BSFixedString, TypeInfo> &rkEntry = auiParam < usParamCount ? pEntries[auiParam] : QEmpty();
        arsParamName = rkEntry.First;
        arkParamType = rkEntry.Second;
    }

    void GetLocal(unsigned int auiLocal, BSFixedString &arsLocalName, TypeInfo &arkLocalType) const {
        const BSTTuple<BSFixedString, TypeInfo> &rkEntry = (*this)[usParamCount + auiLocal];
        arsLocalName = rkEntry.First;
        arkLocalType = rkEntry.Second;
    }

    void Adopt(VDescTable &arDescTable);
private:
    const VDescTable &operator=(const VDescTable &);
    void RemoveTable();
    BSTTuple<BSFixedString, TypeInfo> *pEntries;
    unsigned short usParamCount;
    unsigned short usTotalEntries;
};

class StackIndexMap {
public:
    struct Slot {
    private:
        Slot(const Slot &);
    public:
        Slot();
        ~Slot();
    private:
        const Slot &operator=(const Slot &);
    public:
        unsigned int uiIndex;
    };
private:
    StackIndexMap(const StackIndexMap &arDesc);
public:
    StackIndexMap(const VDescTable &arDesc);
    StackIndexMap();
    ~StackIndexMap();
    bool GetIndex(const VDescTable &arDescTable, const BSFixedString &arKey, unsigned int &aruiIndex) const;
private:
    const StackIndexMap &operator=(const StackIndexMap &);
    static const unsigned int uiEmptySlot;
    Slot *pkSlots;
    unsigned int uiSize;
};

}  // namespace Internal

}  // namespace BSScript
