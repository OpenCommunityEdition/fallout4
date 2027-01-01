#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class TESObjectREFR;
template <class T> class BSTThreadScrapFunction;

namespace BSScript {
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
struct IHandleReaderWriter;
struct IObjectHandlePolicy;
}

namespace GameScript {
namespace Internal {
class LOSDetectionEventData;
class LOSDirectEventData;
class LOSEventData;
}}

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
    virtual bool Update(bool &, const BSScript::IObjectHandlePolicy &,
                        const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object> const &,
                                                                  bool, TESObjectREFR *, TESObjectREFR *)> &) = 0;
    virtual DataType LOSType() const = 0;
    virtual void PreSave(BSScript::IVMSaveLoadInterface &) const;
    virtual bool Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                      const BSScript::IHandleReaderWriter &aHandleReaderWriter) const;
    virtual void ConvertToLogMessage(BSFixedString &, const BSScript::IObjectHandlePolicy &) const = 0;
    virtual void DumpToLogIfMatches(const char *, unsigned __int64, const BSFixedString &, const BSScript::IObjectHandlePolicy &,
                                    BSScript::ErrorLogger &) const = 0;
protected:
    virtual bool Load(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                      const BSScript::IHandleReaderWriter &aHandleReaderWriter, const unsigned short aLoadedVersion,
                      BSScript::IVirtualMachine &arVM);
private:
    LOSEventData(const LOSEventData &);
protected:
    LOSEventData();
public:
    LOSEventData(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget,
                 EventType aeEventType);
    bool Matches(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget) const;
    bool Matches(const BSTSmartPointer<BSScript::Object> &apObject) const;
    void ChangeEventType(EventType aeEventType);
    static bool LoadAndCreate(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                              const BSScript::IHandleReaderWriter &aHandleReaderWriter, unsigned short aLoadedVersion,
                              BSScript::IVirtualMachine &arVM, BSTSmartPointer<LOSEventData> &arNewData);
    bool UsesObject(const unsigned __int64 aObject) const;
    void HandleChanged(unsigned __int64 aOldObject, unsigned __int64 aNewObject);
protected:
    const BSTSmartPointer<BSScript::Object> &QObject() const;
    TESObjectREFR *GetViewer(const BSScript::IObjectHandlePolicy &aHandlePolicy) const;
    unsigned __int64 QViewerHandle() const;
    TESObjectREFR *GetTarget(const BSScript::IObjectHandlePolicy &aHandlePolicy) const;
    unsigned __int64 QTargetHandle() const;
    EventType QEventType() const;
private:
    LOSEventData &operator=(const LOSEventData &);
    BSTSmartPointer<BSScript::Object> pObject;
    unsigned __int64 ViewerHandle;
    unsigned __int64 TargetHandle;
    EventType eEventType;
};

class LOSDetectionEventData : public LOSEventData {
    LOSDetectionEventData(const LOSDetectionEventData &);
public:
    LOSDetectionEventData(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget,
                          LOSEventData::EventType aeEventType);
    LOSDetectionEventData();
    virtual bool Update(bool &arPerformedLOSCheck, const BSScript::IObjectHandlePolicy &aHandlePolicy,
                        const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object> const &,
                                                                  bool, TESObjectREFR *, TESObjectREFR *)> &aSendEventFunctor);
    virtual LOSEventData::DataType LOSType() const;
    static LOSEventData::DataType QType();
    virtual void ConvertToLogMessage(BSFixedString &arsMessage, const BSScript::IObjectHandlePolicy &aHandlePolicy) const;
    virtual void DumpToLogIfMatches(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                    const BSScript::IObjectHandlePolicy &aHandlePolicy, BSScript::ErrorLogger &arLogger) const;
private:
    LOSDetectionEventData &operator=(const LOSDetectionEventData &);
};

class LOSDirectEventData : public LOSEventData {
    LOSDirectEventData(const LOSDirectEventData &);
public:
    LOSDirectEventData(const BSTSmartPointer<BSScript::Object> &apObject, const unsigned __int64 aViewer, const unsigned __int64 aTarget,
                       LOSEventData::EventType aeEventType, const BSFixedString &asViewerNode, const BSFixedString &asTargetNode);
    LOSDirectEventData();
    void ChangeNodes(const BSFixedString &asViewerNode, const BSFixedString &asTargetNode);
    virtual bool Update(bool &arPerformedLOSCheck, const BSScript::IObjectHandlePolicy &aHandlePolicy,
                        const BSTThreadScrapFunction<void __cdecl(BSTSmartPointer<BSScript::Object> const &,
                                                                  bool, TESObjectREFR *, TESObjectREFR *)> &aSendEventFunctor);
    virtual LOSEventData::DataType LOSType() const;
    virtual void PreSave(BSScript::IVMSaveLoadInterface &arSaveLoadInterface) const;
    virtual bool Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                      const BSScript::IHandleReaderWriter &aHandleReaderWriter) const;
    static LOSEventData::DataType QType();
    virtual void ConvertToLogMessage(BSFixedString &arsMessage, const BSScript::IObjectHandlePolicy &aHandlePolicy) const;
    virtual void DumpToLogIfMatches(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                    const BSScript::IObjectHandlePolicy &aHandlePolicy, BSScript::ErrorLogger &arLogger) const;
private:
    LOSDirectEventData &operator=(const LOSDirectEventData &);
    virtual bool Load(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
                      const BSScript::IHandleReaderWriter &aHandleReaderWriter, const unsigned short aLoadedVersion,
                      BSScript::IVirtualMachine &arVM);
    BSFixedString sViewerNode;
    BSFixedString sTargetNode;
};

}  // namespace Internal

}  // namespace GameScript
