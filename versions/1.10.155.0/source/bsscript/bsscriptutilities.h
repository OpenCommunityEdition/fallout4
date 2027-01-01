#pragma once
#include <memory>
#include "bscore/bsscraparray.h"
#include "bsscript/bsscriptenums.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptinternalvdesctable.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTScrapHashMap;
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
        const BSFixedString & GetString() const;
        void SetStringData(const char * pData);
    private:
        const char * pOriginalData;  // 0x0
        BSFixedString ConvertedString;  // 0x8
    };
    class StringTableScrapPage {
        StringTableScrapPage(const BSScript::Internal::ReadableStringTable::StringTableScrapPage &);
    public:
        StringTableScrapPage();
        bool StringFits(unsigned int aLength) const;
        bool ReadStringIntoBuffer(const BSStorage & aInput, unsigned int aLength, BSScript::Internal::ReadableStringTable::StringEntry & arNewString);
    private:
        BSScript::Internal::ReadableStringTable::StringTableScrapPage & operator=(const BSScript::Internal::ReadableStringTable::StringTableScrapPage &);
        char Buffer[4096];  // 0x0
        char * pCurr;  // 0x1000
        const char * const pEnd;  // 0x1008
    };
    typedef BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1> ScrapPageArena;
    typedef BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> EntryArray;
private:
    ReadableStringTable(const BSScript::Internal::ReadableStringTable &);
public:
    ReadableStringTable();
    bool Init(const BSStorage & aInput, BSScript::Internal::StringIndexSize aIndexSize);
    void Clear();
    bool ReadString(const BSStorage & aInput, BSFixedString & arString) const;
    bool SkipString(const BSStorage & aInput) const;
private:
    BSScript::Internal::ReadableStringTable & operator=(const BSScript::Internal::ReadableStringTable &);
    bool ReadSizedInt(const BSStorage & aInput, unsigned int & arValue) const;
    BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1> & GetScrapPageArena();
    BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> & GetEntryArray();
    static const unsigned int uiStringTableScrapPageSizeC;
    std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>, std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1> > > spScrapPages;  // 0x0
    std::unique_ptr<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>, std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> > > spEntries;  // 0x8
    BSScript::Internal::StringIndexSize IndexSize;  // 0x10
};

class WritableStringTable {
public:
    typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StringTable;
    typedef BSTScrapHashMap<BSFixedString, unsigned int> ReferenceMap;
private:
    WritableStringTable(const BSScript::Internal::WritableStringTable & aIndexSize);
public:
    WritableStringTable(BSScript::Internal::StringIndexSize aIndexSize);
    void AddToStringTable(const BSFixedString & aString);
    void Clear();
    bool QEmpty() const;
    bool Write(BSStorage & arOutput) const;
    bool WriteString(BSStorage & arOutput, const BSFixedString & aString) const;
private:
    BSScript::Internal::WritableStringTable & operator=(const BSScript::Internal::WritableStringTable &);
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & GetStringTable();
    BSTScrapHashMap<BSFixedString, unsigned int> & GetReferenceMap();
    bool ValidateSize() const;
    bool WriteSizedInt(unsigned int aValue, BSStorage & arOutput) const;
    std::unique_ptr<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, std::default_delete<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> > > spStringTable;  // 0x0
    std::unique_ptr<BSTScrapHashMap<BSFixedString, unsigned int>, std::default_delete<BSTScrapHashMap<BSFixedString, unsigned int> > > spStrReferenceMap;  // 0x8
    const BSScript::Internal::StringIndexSize IndexSize;  // 0x10
};

class ReadableTypeTable {
public:
    class SaveTypeInfo : public BSIntrusiveRefCounted {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64 auiBytes);
        static void operator delete(void *, void *);
        static void operator delete(void * apMem);
    private:
        SaveTypeInfo(const BSScript::Internal::ReadableTypeTable::SaveTypeInfo &);
    public:
        SaveTypeInfo();
    private:
        BSScript::Internal::ReadableTypeTable::SaveTypeInfo & operator=(const BSScript::Internal::ReadableTypeTable::SaveTypeInfo &);
    public:
        BSFixedString asParentType;  // 0x8
        BSScrapArray<unsigned int> VariableIndicies;  // 0x10
    };
    typedef BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> SaveTypeInfoSmartPtr;
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> > SaveTypeInfoMap;
private:
    ReadableTypeTable(const BSScript::Internal::ReadableTypeTable &);
public:
    ReadableTypeTable();
    ~ReadableTypeTable();
    bool Init(const BSStorage & aInput, BSScript::IVMSaveLoadInterface & arSaveLoadInterface, BSScript::IVirtualMachine & arVM);
    void Clear();
    bool GetTypeIndexArray(const BSFixedString & asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> & arIndexArray) const;
private:
    BSScript::Internal::ReadableTypeTable & operator=(const BSScript::Internal::ReadableTypeTable &);
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> > & GetSaveTypeInfo();
    bool ReadObjTable(const BSStorage & aInput, const BSScript::Internal::ReadableStringTable & aStringTable, BSScript::IVirtualMachine & arVM, unsigned int auiCount);
    bool ReadStructTable(const BSStorage & aInput, const BSScript::Internal::ReadableStringTable & aStringTable, BSScript::IVirtualMachine & arVM, unsigned int auiCount);
    bool BuildTypeIndexArrayRecursive(const BSFixedString & asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> & arIndexArray) const;
public:
    static const unsigned int uiInvalidVariableIndexC;
private:
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> > * pSaveTypeInfo;  // 0x0
};

class WritableTypeTable {
public:
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > ObjTypeMap;
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > StructTypeMap;
private:
    WritableTypeTable(const BSScript::Internal::WritableTypeTable &);
public:
    WritableTypeTable();
    ~WritableTypeTable();
    void AddToTypeTable(const BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> & apType, BSScript::IVMSaveLoadInterface & aSaveLoadInterface);
    void AddToTypeTable(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apType, BSScript::IVMSaveLoadInterface & aSaveLoadInterface);
    void ReserveObjTypes(unsigned int auiReserveSize);
    void ReserveStructTypes(unsigned int auiReserveSize);
    void Clear();
    bool QEmpty() const;
    bool Write(BSStorage & arOutput, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface) const;
private:
    BSScript::Internal::WritableTypeTable & operator=(const BSScript::Internal::WritableTypeTable &);
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > & GetObjMap();
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > & GetStructMap();
    bool WriteObjMap(BSStorage & arOutput, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface) const;
    bool WriteStructMap(BSStorage & arOutput, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface) const;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > * pObjTypeMap;  // 0x0
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > * pStructTypeMap;  // 0x8
};

class NativeFunctionStub : public BSScript::IFunction {
public:
    struct CreationParameters {
        CreationParameters();
        BSFixedString sName;  // 0x0
        BSFixedString sObjName;  // 0x8
        BSFixedString sStateName;  // 0x10
        BSScript::TypeInfo kRetType;  // 0x18
        BSScript::Internal::VDescTable kDescTable;  // 0x20
        bool bStatic;  // 0x30
        unsigned int uiUserFlags;  // 0x34
        BSFixedString sDocString;  // 0x38
    };
protected:
    NativeFunctionStub(const BSScript::Internal::NativeFunctionStub & akParams);
public:
    NativeFunctionStub(BSScript::Internal::NativeFunctionStub::CreationParameters & akParams);
    virtual const BSFixedString & GetName() const;
    virtual const BSFixedString & GetObjectTypeName() const;
    virtual const BSFixedString & GetStateName() const;
    virtual BSScript::TypeInfo GetReturnType() const;
    virtual unsigned int GetParamCount() const;
    virtual void GetParam(unsigned int auiParam, BSFixedString & arsParamName, BSScript::TypeInfo & arkParamType) const;
    virtual unsigned int GetStackFrameSize() const;
    virtual bool GetIsNative() const;
    virtual bool GetIsStatic() const;
    virtual bool GetIsEmpty() const;
    virtual BSScript::IFunction::FunctionType GetFunctionType() const;
    virtual unsigned int GetUserFlags() const;
    virtual const BSFixedString & GetDocString() const;
    virtual void InsertLocals(BSScript::StackFrame &) const;
    virtual BSScript::IFunction::CallResult Call(const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> & apStack, BSScript::ErrorLogger & arkErrorLogger, BSScript::Internal::VirtualMachine & arkVM, bool abInScriptTasklet) const;
    virtual const BSFixedString & GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString & arsVariableName) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool abTaskletCallable);
protected:
    BSScript::Internal::NativeFunctionStub & operator=(const BSScript::Internal::NativeFunctionStub &);
    BSFixedString sName;  // 0x10
    BSFixedString sObjName;  // 0x18
    BSFixedString sStateName;  // 0x20
    BSScript::TypeInfo kRetType;  // 0x28
    BSScript::Internal::VDescTable kDescTable;  // 0x30
    bool bStatic;  // 0x40
    bool bCallableFromTasklets;  // 0x41
    unsigned int uiUserFlags;  // 0x44
    BSFixedString sDocString;  // 0x48
};

}  // namespace Internal

}  // namespace BSScript
