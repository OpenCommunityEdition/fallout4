#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; struct IObjectHandlePolicy; }
namespace GameScript { namespace Internal { class LOSDetectionEventData; class LOSDirectEventData; class LOSEventData; }}

namespace GameScript {

namespace Internal {

class LOSEventData : public BSIntrusiveRefCounted {
public:
    enum DataType {
        DATA_TYPE_DETECTION,
        DATA_TYPE_DIRECT,
        DATA_TYPE_COUNT,
    };
    enum EventType {
        TYPE_GAIN_LOS,
        TYPE_LOST_LOS,
        TYPE_COUNT,
    };
    virtual ~LOSEventData();
    virtual bool Update(bool &, const BSScript::IObjectHandlePolicy &, const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *)> &) = 0;
    virtual GameScript::Internal::LOSEventData::DataType LOSType() const = 0;
    virtual void PreSave(BSScript::IVMSaveLoadInterface &) const;
    virtual bool Save(BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter) const;
    virtual void ConvertToLogMessage(BSFixedString &, const BSScript::IObjectHandlePolicy &) const = 0;
    virtual void DumpToLogIfMatches(const char *, unsigned __int64, const BSFixedString &, const BSScript::IObjectHandlePolicy &, BSScript::ErrorLogger &) const = 0;
protected:
    virtual bool Load(const BSStorage & aStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, const unsigned short aLoadedVersion, BSScript::IVirtualMachine & arVM);
private:
    LOSEventData(const GameScript::Internal::LOSEventData &);
protected:
    LOSEventData();
public:
    LOSEventData(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget, GameScript::Internal::LOSEventData::EventType aeEventType);
    bool Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget) const;
    bool Matches(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject) const;
    void ChangeEventType(GameScript::Internal::LOSEventData::EventType aeEventType);
    static bool LoadAndCreate(const BSStorage & aStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, unsigned short aLoadedVersion, BSScript::IVirtualMachine & arVM, BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> & arNewData);
    bool UsesObject(const unsigned __int64 aObject) const;
    void HandleChanged(unsigned __int64 aOldObject, unsigned __int64 aNewObject);
protected:
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & QObject() const;
    TESObjectREFR * GetViewer(const BSScript::IObjectHandlePolicy & aHandlePolicy) const;
    unsigned __int64 QViewerHandle() const;
    TESObjectREFR * GetTarget(const BSScript::IObjectHandlePolicy & aHandlePolicy) const;
    unsigned __int64 QTargetHandle() const;
    GameScript::Internal::LOSEventData::EventType QEventType() const;
private:
    GameScript::Internal::LOSEventData & operator=(const GameScript::Internal::LOSEventData &);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObject;  // 0x10
    unsigned __int64 ViewerHandle;  // 0x18
    unsigned __int64 TargetHandle;  // 0x20
    GameScript::Internal::LOSEventData::EventType eEventType;  // 0x28
};

class LOSDetectionEventData : public GameScript::Internal::LOSEventData {
    LOSDetectionEventData(const GameScript::Internal::LOSDetectionEventData &);
public:
    LOSDetectionEventData(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget, GameScript::Internal::LOSEventData::EventType aeEventType);
    LOSDetectionEventData();
    virtual bool Update(bool & arPerformedLOSCheck, const BSScript::IObjectHandlePolicy & aHandlePolicy, const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *)> & aSendEventFunctor);
    virtual GameScript::Internal::LOSEventData::DataType LOSType() const;
    static GameScript::Internal::LOSEventData::DataType QType();
    virtual void ConvertToLogMessage(BSFixedString & arsMessage, const BSScript::IObjectHandlePolicy & aHandlePolicy) const;
    virtual void DumpToLogIfMatches(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, const BSScript::IObjectHandlePolicy & aHandlePolicy, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::LOSDetectionEventData & operator=(const GameScript::Internal::LOSDetectionEventData &);
};

class LOSDirectEventData : public GameScript::Internal::LOSEventData {
    LOSDirectEventData(const GameScript::Internal::LOSDirectEventData &);
public:
    LOSDirectEventData(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget, GameScript::Internal::LOSEventData::EventType aeEventType, const BSFixedString & asViewerNode, const BSFixedString & asTargetNode);
    LOSDirectEventData();
    void ChangeNodes(const BSFixedString & asViewerNode, const BSFixedString & asTargetNode);
    virtual bool Update(bool & arPerformedLOSCheck, const BSScript::IObjectHandlePolicy & aHandlePolicy, const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &,bool,TESObjectREFR *,TESObjectREFR *)> & aSendEventFunctor);
    virtual GameScript::Internal::LOSEventData::DataType LOSType() const;
    virtual void PreSave(BSScript::IVMSaveLoadInterface & arSaveLoadInterface) const;
    virtual bool Save(BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter) const;
    static GameScript::Internal::LOSEventData::DataType QType();
    virtual void ConvertToLogMessage(BSFixedString & arsMessage, const BSScript::IObjectHandlePolicy & aHandlePolicy) const;
    virtual void DumpToLogIfMatches(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, const BSScript::IObjectHandlePolicy & aHandlePolicy, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::LOSDirectEventData & operator=(const GameScript::Internal::LOSDirectEventData &);
    virtual bool Load(const BSStorage & aStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, const unsigned short aLoadedVersion, BSScript::IVirtualMachine & arVM);
    BSFixedString sViewerNode;  // 0x30
    BSFixedString sTargetNode;  // 0x38
};

}  // namespace Internal

}  // namespace GameScript
