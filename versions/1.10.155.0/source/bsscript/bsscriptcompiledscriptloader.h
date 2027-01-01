#pragma once
#include "bsscript/bsscriptiloader.h"
#include "bsscript/bsscriptutilities.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
template <class T, class U> class BSTScrapHashMap;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class CompiledScriptLoader; class ErrorLogger; class IStore; }
namespace BSScript { namespace ByteCode { class Argument; }}
namespace BSScript { namespace UnlinkedTypes { class Function; struct ObjStruct; struct ObjVariable; struct Object; struct Property; }}

namespace BSScript {

class CompiledScriptLoader : public ILoader {
protected:
    CompiledScriptLoader(const CompiledScriptLoader &);
public:
    CompiledScriptLoader(ErrorLogger &arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings);
    virtual ILoader *Clone() const;
    virtual void SetScriptStore(const BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount> &apNewStore);
    virtual bool GetClass(const char *asName, UnlinkedTypes::Object &arUnlinkedClass);
protected:
    CompiledScriptLoader &operator=(const CompiledScriptLoader &);
    bool VersionOlderThan(unsigned char ucTargetMajor, unsigned char ucTargetMinor) {
        return ucFileMajorVersion < ucTargetMajor || (ucFileMajorVersion == ucTargetMajor && ucFileMinorVersion < ucTargetMinor);
    }
    bool QLoadDebugInfo() const { return (ucLoadFlags & ucLoadDebugInfoFlagC) != 0; }
    bool QLoadDocStrings() const { return QLoadDebugInfo() && (ucLoadFlags & ucLoadDocStringsFlagC) != 0; }
    bool ReadDocString(BSFixedString &arsString);
    bool ReadHeader(UnlinkedTypes::Object &arUnlinkedClass);
    bool ReadStringTable();
    bool ReadDebuggingInfo(UnlinkedTypes::Object &arUnlinkedClass, const BSFixedString &asObjectName);
    bool ReadUserFlagInfo(UnlinkedTypes::Object &arUnlinkedClass);
    bool FindObject(UnlinkedTypes::Object &arUnlinkedClass, const BSFixedString &asObjectName);
    bool ReadObject(UnlinkedTypes::Object &arUnlinkedClass);
    bool ReadStruct(const BSFixedString &asObjName, BSFixedString &arsName, UnlinkedTypes::ObjStruct *& arpStruct);
    bool ReadVariable(BSFixedString &arsName, UnlinkedTypes::ObjVariable &arVar, ByteCode::Argument &arInitialValue, bool abHasDocString, BSFixedString &arsDocString);
    bool ReadProperty(BSFixedString &arsName, UnlinkedTypes::Property *& arpProperty);
    bool ReadState(BSFixedString &arsName, BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function *> &arState, BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function *> &arStaticFunctions);
    bool ReadFunction(BSFixedString &arsName, UnlinkedTypes::Function *& arpResult);
    bool ReadFunctionData(const BSFixedString &asName, UnlinkedTypes::Function *& arpResult);
    void VerifyFunctionSignatures(UnlinkedTypes::Object &arUnlinkedClass);
    static const unsigned char ucLoadDebugInfoFlagC = 1;
    static const unsigned char ucLoadDocStringsFlagC = 2;
    ErrorLogger &rErrorHandler;
    BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount> pScriptStore;
    Internal::ReadableStringTable StringTable;
    unsigned char ucFileMajorVersion;
    unsigned char ucFileMinorVersion;
    unsigned char ucLoadFlags;
};

}  // namespace BSScript
