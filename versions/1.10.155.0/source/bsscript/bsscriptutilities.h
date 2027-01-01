#pragma once
#include <memory>
#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptenums.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class ObjectTypeInfo; class Stack; class StackFrame; class StructTypeInfo; }
namespace BSScript { namespace Internal { class NativeFunctionStub; class ReadableStringTable; class ReadableTypeTable; class VirtualMachine; class WritableStringTable; class WritableTypeTable; }}

namespace BSScript {

namespace Internal {

class ReadableStringTable {
public:
    class StringEntry {
    public:
        StringEntry();
        const BSFixedString &GetString() const;
        void SetStringData(const char *pData);
    private:
        const char *pOriginalData;
        BSFixedString ConvertedString;
    };
    class StringTableScrapPage {
        StringTableScrapPage(const StringTableScrapPage &);
    public:
        StringTableScrapPage();
        bool StringFits(unsigned int aLength) const;
        bool ReadStringIntoBuffer(const BSStorage &aInput, unsigned int aLength, StringEntry &arNewString);
    private:
        StringTableScrapPage &operator=(const StringTableScrapPage &);
        char Buffer[4096];
        char *pCurr;
        const char *const pEnd;
    };
    typedef BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1> ScrapPageArena;
    typedef BSScrapArray<StringEntry> EntryArray;
private:
    ReadableStringTable(const ReadableStringTable &);
public:
    ReadableStringTable();
    bool Init(const BSStorage &aInput, StringIndexSize aIndexSize);
    void Clear();
    bool ReadString(const BSStorage &aInput, BSFixedString &arString) const;
    bool SkipString(const BSStorage &aInput) const;
private:
    ReadableStringTable &operator=(const ReadableStringTable &);
    bool ReadSizedInt(const BSStorage &aInput, unsigned int &arValue) const;
    BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1> &GetScrapPageArena();
    BSScrapArray<StringEntry> &GetEntryArray();
    static const unsigned int uiStringTableScrapPageSizeC;
    std::unique_ptr<BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>, std::default_delete<BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1> > > spScrapPages;
    std::unique_ptr<BSScrapArray<StringEntry>, std::default_delete<BSScrapArray<StringEntry> > > spEntries;
    StringIndexSize IndexSize;
};

class WritableStringTable {
public:
    typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StringTable;
    typedef BSTScrapHashMap<BSFixedString, unsigned int> ReferenceMap;
private:
    WritableStringTable(const WritableStringTable &aIndexSize);
public:
    WritableStringTable(StringIndexSize aIndexSize);
    void AddToStringTable(const BSFixedString &aString);
    void Clear();
    bool QEmpty() const { return !spStringTable || spStringTable->QEmpty(); }
    bool Write(BSStorage &arOutput) const;
    bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
private:
    WritableStringTable &operator=(const WritableStringTable &);
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &GetStringTable();
    BSTScrapHashMap<BSFixedString, unsigned int> &GetReferenceMap();
    bool ValidateSize() const;
    bool WriteSizedInt(unsigned int aValue, BSStorage &arOutput) const;
    std::unique_ptr<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, std::default_delete<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> > > spStringTable;
    std::unique_ptr<BSTScrapHashMap<BSFixedString, unsigned int>, std::default_delete<BSTScrapHashMap<BSFixedString, unsigned int> > > spStrReferenceMap;
    const StringIndexSize IndexSize;
};

class ReadableTypeTable {
public:
    class SaveTypeInfo : public BSIntrusiveRefCounted {
    public:
        static void *operator new(unsigned __int64, void *);
        static void *operator new(unsigned __int64 auiBytes);
        static void operator delete(void *, void *);
        static void operator delete(void *apMem);
    private:
        SaveTypeInfo(const SaveTypeInfo &);
    public:
        SaveTypeInfo();
    private:
        SaveTypeInfo &operator=(const SaveTypeInfo &);
    public:
        BSFixedString asParentType;
        BSScrapArray<unsigned int> VariableIndicies;
    };
    typedef BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> SaveTypeInfoSmartPtr;
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> > SaveTypeInfoMap;
private:
    ReadableTypeTable(const ReadableTypeTable &);
public:
    ReadableTypeTable();
    ~ReadableTypeTable();
    bool Init(const BSStorage &aInput, IVMSaveLoadInterface &arSaveLoadInterface, IVirtualMachine &arVM);
    void Clear();
    bool GetTypeIndexArray(const BSFixedString &asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> &arIndexArray) const;
private:
    ReadableTypeTable &operator=(const ReadableTypeTable &);
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> > &GetSaveTypeInfo();
    bool ReadObjTable(const BSStorage &aInput, const ReadableStringTable &aStringTable, IVirtualMachine &arVM, unsigned int auiCount);
    bool ReadStructTable(const BSStorage &aInput, const ReadableStringTable &aStringTable, IVirtualMachine &arVM, unsigned int auiCount);
    bool BuildTypeIndexArrayRecursive(const BSFixedString &asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> &arIndexArray) const;
public:
    static const unsigned int uiInvalidVariableIndexC;
private:
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> > *pSaveTypeInfo;
};

class WritableTypeTable {
public:
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > ObjTypeMap;
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > StructTypeMap;
private:
    WritableTypeTable(const WritableTypeTable &);
public:
    WritableTypeTable();
    ~WritableTypeTable();
    void AddToTypeTable(const BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> &apType, IVMSaveLoadInterface &aSaveLoadInterface);
    void AddToTypeTable(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apType, IVMSaveLoadInterface &aSaveLoadInterface);
    void ReserveObjTypes(unsigned int auiReserveSize) { GetObjMap().Reserve(auiReserveSize); }
    void ReserveStructTypes(unsigned int auiReserveSize) { GetStructMap().Reserve(auiReserveSize); }
    void Clear();
    bool QEmpty() const { return !pObjTypeMap || pObjTypeMap->QSize() == 0 || !pStructTypeMap || pStructTypeMap->QSize() == 0; }
    bool Write(BSStorage &arOutput, const IVMSaveLoadInterface &aSaveLoadInterface) const;
private:
    WritableTypeTable &operator=(const WritableTypeTable &);
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > &GetObjMap();
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > &GetStructMap();
    bool WriteObjMap(BSStorage &arOutput, const IVMSaveLoadInterface &aSaveLoadInterface) const;
    bool WriteStructMap(BSStorage &arOutput, const IVMSaveLoadInterface &aSaveLoadInterface) const;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > *pObjTypeMap;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > *pStructTypeMap;
};

class NativeFunctionStub : public IFunction {
public:
    struct CreationParameters {
        CreationParameters() : bStatic(false), uiUserFlags(0), sDocString(BSFixedString::QEmptyString()) {}
        BSFixedString sName;
        BSFixedString sObjName;
        BSFixedString sStateName;
        TypeInfo kRetType;
        VDescTable kDescTable;
        bool bStatic;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
    };
protected:
    NativeFunctionStub(const NativeFunctionStub &akParams);
public:
    NativeFunctionStub(CreationParameters &akParams)
        : sName(akParams.sName), sObjName(akParams.sObjName), sStateName(akParams.sStateName), kRetType(akParams.kRetType), bStatic(akParams.bStatic),
          bCallableFromTasklets(false), uiUserFlags(akParams.uiUserFlags), sDocString(akParams.sDocString) {
        kDescTable.Adopt(akParams.kDescTable);
    }
    virtual const BSFixedString &GetName() const;
    virtual const BSFixedString &GetObjectTypeName() const;
    virtual const BSFixedString &GetStateName() const;
    virtual TypeInfo GetReturnType() const;
    virtual unsigned int GetParamCount() const;
    virtual void GetParam(unsigned int auiParam, BSFixedString &arsParamName, TypeInfo &arkParamType) const;
    virtual unsigned int GetStackFrameSize() const;
    virtual bool GetIsNative() const;
    virtual bool GetIsStatic() const;
    virtual bool GetIsEmpty() const;
    virtual IFunction::FunctionType GetFunctionType() const;
    virtual unsigned int GetUserFlags() const;
    virtual const BSFixedString &GetDocString() const;
    virtual void InsertLocals(StackFrame &) const;
    virtual IFunction::CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> &apStack, ErrorLogger &arkErrorLogger, VirtualMachine &arkVM, bool abInScriptTasklet) const;
    virtual const BSFixedString &GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString &arsVariableName) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
protected:
    NativeFunctionStub &operator=(const NativeFunctionStub &);
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklets;
    unsigned int uiUserFlags;
    BSFixedString sDocString;
};

}  // namespace Internal

}  // namespace BSScript
