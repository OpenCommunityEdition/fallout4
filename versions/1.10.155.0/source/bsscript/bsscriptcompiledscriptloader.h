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

class CompiledScriptLoader : public BSScript::ILoader {
protected:
    CompiledScriptLoader(const BSScript::CompiledScriptLoader &);
public:
    CompiledScriptLoader(BSScript::ErrorLogger & arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings);
    virtual BSScript::ILoader * Clone() const;
    virtual void SetScriptStore(const BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount> & apNewStore);
    virtual bool GetClass(const char * asName, BSScript::UnlinkedTypes::Object & arUnlinkedClass);
protected:
    BSScript::CompiledScriptLoader & operator=(const BSScript::CompiledScriptLoader &);
    bool VersionOlderThan(unsigned char ucTargetMajor, unsigned char ucTargetMinor);
    bool QLoadDebugInfo() const;
    bool QLoadDocStrings() const;
    bool ReadDocString(BSFixedString & arsString);
    bool ReadHeader(BSScript::UnlinkedTypes::Object & arUnlinkedClass);
    bool ReadStringTable();
    bool ReadDebuggingInfo(BSScript::UnlinkedTypes::Object & arUnlinkedClass, const BSFixedString & asObjectName);
    bool ReadUserFlagInfo(BSScript::UnlinkedTypes::Object & arUnlinkedClass);
    bool FindObject(BSScript::UnlinkedTypes::Object & arUnlinkedClass, const BSFixedString & asObjectName);
    bool ReadObject(BSScript::UnlinkedTypes::Object & arUnlinkedClass);
    bool ReadStruct(const BSFixedString & asObjName, BSFixedString & arsName, BSScript::UnlinkedTypes::ObjStruct *& arpStruct);
    bool ReadVariable(BSFixedString & arsName, BSScript::UnlinkedTypes::ObjVariable & arVar, BSScript::ByteCode::Argument & arInitialValue, bool abHasDocString, BSFixedString & arsDocString);
    bool ReadProperty(BSFixedString & arsName, BSScript::UnlinkedTypes::Property *& arpProperty);
    bool ReadState(BSFixedString & arsName, BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function *> & arState, BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function *> & arStaticFunctions);
    bool ReadFunction(BSFixedString & arsName, BSScript::UnlinkedTypes::Function *& arpResult);
    bool ReadFunctionData(const BSFixedString & asName, BSScript::UnlinkedTypes::Function *& arpResult);
    void VerifyFunctionSignatures(BSScript::UnlinkedTypes::Object & arUnlinkedClass);
    static const unsigned char ucLoadDebugInfoFlagC;
    static const unsigned char ucLoadDocStringsFlagC;
    BSScript::ErrorLogger & rErrorHandler;  // 0x8
    BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount> pScriptStore;  // 0x10
    BSScript::Internal::ReadableStringTable StringTable;  // 0x18
    unsigned char ucFileMajorVersion;  // 0x30
    unsigned char ucFileMinorVersion;  // 0x31
    unsigned char ucLoadFlags;  // 0x32
};

}  // namespace BSScript
