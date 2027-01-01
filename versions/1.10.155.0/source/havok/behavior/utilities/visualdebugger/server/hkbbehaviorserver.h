#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"

class hkClass;
class hkProcess;
class hkProcessContext;
class hkReferencedObject;
class hkVector4f;
class hkbAiControlCancelPathCommand;
class hkbAiControlPathToCommand;
class hkbAuxiliaryNodeInfo;
class hkbBehaviorGraph;
class hkbCameraVariablesChangedCommand;
class hkbCharacter;
class hkbEvent;
class hkbRaiseEventCommand;
class hkbRebuildScriptsCommand;
class hkbSetBehaviorCommand;
class hkbSetLocalTimeOfClipGeneratorCommand;
class hkbSetNodePropertyCommand;
class hkbSetSelectedCharacterCommand;
class hkbSetWordVariableCommand;
class hkbSimulationControlCommand;
class hkbStateMachine;
class hkbVariableValue;
class hkbWatchNodeCommand;
class hkbWorld;
struct hkContainerHeapAllocator;
template <class T> class hkRefPtr;

class hkbActiveSelfTransitions {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbActiveSelfTransitions);
    hkStringPtr m_transitionName;
    hkbStateMachine *m_stateMachine;
    hkbCharacter *m_character;
    int m_remainingFrames;
};

class hkbBehaviorServer : public hkbWorldViewerBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbBehaviorServer);
    hkbBehaviorServer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbBehaviorServer();
    virtual int getProcessTag() { return m_tag; }
    virtual void worldAddedCallback(hkbWorld *);
    virtual void showCharacter(hkbCharacter *);
    virtual void hideCharacter(hkbCharacter *);
    virtual void characterAddedToContextCallback(hkbCharacter *);
    virtual void characterRemovedFromContextCallback(hkbCharacter *);
    virtual void activeNodesChangedCallback(hkbCharacter *);
    virtual void characterActivatedCallback(hkbCharacter *);
    virtual void characterDeactivatedCallback(hkbCharacter *);
    virtual void eventRaisedCallback(hkbCharacter *, const hkbEvent &, bool);
    virtual void postGenerateCallback(hkbCharacter *, float);
    virtual void postLinkCallback(hkbCharacter *, hkbBehaviorGraph *);
    virtual void receiveObjectCallback(hkReferencedObject *, const hkClass *);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    static const char *getName() { return "BehaviorServer"; }
protected:
    void handleSimulationControlCommand(hkbSimulationControlCommand &);
    void handleRaiseEventCommand(hkbRaiseEventCommand &);
    void handleSetWordVariableCommand(hkbSetWordVariableCommand &);
    void handleWatchNodeCommand(hkbWatchNodeCommand &);
    void handleSetLocalTimeOfClipGeneratorCommand(hkbSetLocalTimeOfClipGeneratorCommand &);
    void handleSetBehaviorCommand(hkbSetBehaviorCommand &);
    void handleSetNodePropertyCommand(hkbSetNodePropertyCommand &);
    void handleSetSelectedCharacterCommand(hkbSetSelectedCharacterCommand &);
    void handleRebuildScriptsCommand(hkbRebuildScriptsCommand &);
    void handleCameraVariablesChangedCommand(hkbCameraVariablesChangedCommand &);
    void handleAiControlPathToCommand(hkbAiControlPathToCommand &);
    void handleAiControlCancelPathCommand(hkbAiControlCancelPathCommand &);
    void setWordVariableValue(hkbBehaviorGraph *, const hkbVariableValue &, hkbVariableInfo::VariableType, int);
    void setQuadVariableValue(hkbBehaviorGraph *, const hkVector4f &, hkbVariableInfo::VariableType, int);
    void getAuxiliaryData(hkbCharacter *, hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator> &);
    void sendBehaviorInfo(hkbCharacter *, hkbBehaviorGraph *);
    void sendBehaviorEventsInfo(hkbWorld *, hkbCharacter *, hkbBehaviorGraph *);
    void sendSimulationStateInfo();
    void sendBehaviorGraphInternalStateInfo(hkbCharacter *);
    bool loadClips(hkbCharacter *, hkbBehaviorGraph *);
    void activateCharacterAndSetStartState(hkbCharacter *);
    static int m_tag;
    hkArray<hkbActiveSelfTransitions, hkContainerHeapAllocator> m_activeSelfTransitions;
    hkbCharacter *m_selectedCharacter;
    hkBool m_isSelectedCharacterDebuggable;
};
