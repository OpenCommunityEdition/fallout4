#pragma once
#include "bscore/bsstring.h"
#include "bsmain/bspointerhandle.h"
#include "bscore/bssimplelist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

class Actor;
class BGSLoadFormBuffer;
class BGSPackageDataList;
class BGSSaveFormBuffer;
class BGSStoryEvent;
class BSCriticalSection;
class IStringForwarder;
class NiBinaryStream;
class Script;
class ScriptCompileData;
class ScriptCompiler;
class ScriptLocals;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESQuest;
struct ACTION_OBJECT;
struct ConditionCheckParams;
struct SCRIPT_EFFECT_DATA;
struct SCRIPT_LOCAL;
struct SCRIPT_PARAMETER;
struct SCRIPT_REFERENCED_OBJECT;
struct ScriptVariable;
template <class T, class U> class BSPointerHandle;
template <class T> class BSSimpleList;

class IStringForwarder {
public:
    virtual ~IStringForwarder() {}
    virtual void Forward(const char *) const = 0;
};

struct ACTION_OBJECT {
    TESForm *pForm;
    unsigned int iFlags;
};

struct SCRIPT_EFFECT_DATA {
    bool m_bScriptEffectStart;
    bool m_bScriptEffectFinish;
    float m_fSecondsElapsed;
};

class ScriptLocals {
public:
    ScriptLocals();
    ~ScriptLocals();
    void ClearActionFlags();
    bool SetActionFlag(TESForm *apActionForm, unsigned int aiFlag);
    void AddActionObject(TESForm *apActionForm);
    bool CheckActionFlag(TESForm *apActionForm, unsigned int aiFlag);
    ACTION_OBJECT *GetActionObject(TESForm *apActionForm, bool abReturnDefault);
    void ClearActionList();
    void ClearVariableList();
    void CopyActionList(ScriptLocals *pCopy);
    BSSimpleList<ACTION_OBJECT *> *GetActionList() { return m_pActionList; }
    void InitializeData(Script *apScript);
    void SetVariable(unsigned int auiID, float value);
    float GetVariable(unsigned int auiID, const Script *apScript) const;
    const BSSimpleList<SCRIPT_LOCAL *> *GetLocalList() const { return m_pLocalList; }
    BSSimpleList<SCRIPT_LOCAL *> *GetLocalList() { return m_pLocalList; }
    bool IsReferenceVariable(unsigned int auiID) const;
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer *);
    static void ClearOptimizations();
protected:
    static const ScriptLocals *pLastVarSearchScriptLocals;
    static unsigned int iLastVarSearchID;
    static SCRIPT_LOCAL *pLastVar;
public:
    Script *m_pMasterScript;
    char m_cFlags;
    BSSimpleList<ACTION_OBJECT *> *m_pActionList;
    BSSimpleList<SCRIPT_LOCAL *> *m_pLocalList;
    SCRIPT_EFFECT_DATA *m_pScriptEffectData;
};

class Script : public TESForm {
public:
    Script();
    virtual ~Script();
    virtual void InitializeData();
    virtual void ClearData();
    void Init(ScriptCompileData *apCompileData);
    bool NeedsUpdate(ScriptCompileData *apCompileData);
    static bool QShowConsoleOutput();
    static void SetShowConsoleOutput(bool abVal);
    void CopyResultScript(Script *apScriptToCopy);
    void SetCompileData(unsigned int auiDataSize, char *apCompileData);
    virtual bool Load(TESFile *pFile);
    SCRIPT_HEADER *GetHeader() { return &m_header; }
    char *GetText() { return m_text; }
    unsigned int GetTextLength() const { return m_text ? strlen(m_text) : 0; }
    void SetText(const char *newText);
    char *GetCompiledData() { return m_data; }
    ScriptLocals *CloneLocals();
    BSSimpleList<SCRIPT_LOCAL *> *CreateLocalList();
    bool Run(TESObjectREFR *ownerObject, ScriptLocals *ownerVars, TESObjectREFR *ownerContainer, bool abIsPartialScript);
    void RunScriptEffectStart(TESObjectREFR *apTargetRef, ScriptLocals *apEffectLocals);
    void RunScriptEffectFinish(TESObjectREFR *apTargetRef, ScriptLocals *apEffectLocals);
    void RunScriptEffectUpdate(TESObjectREFR *apTargetRef, ScriptLocals *apEffectLocals, float afSecondsElapsed);
    bool CompileAndRun(ScriptCompiler *apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR *apOwnerObject);
    bool CompilePartialScript(ScriptCompiler *apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR *apOwnerObject);
    bool RunPartialScript(COMPILER_NAME aeCompilerIndex, TESObjectREFR *apOwnerObject, ScriptLocals *apOwnerLocals);
    static void ExecConsoleBatch(NiBinaryStream &arFile, ScriptCompiler &arCompiler, BSPointerHandle<TESObjectREFR> ahRef,
                                 IStringForwarder *apStringForwarder);
    const char *GetVariableName(unsigned int auiID);
    unsigned int ConvertIndexToID(unsigned int auiIndex);
    char FindVariable(const char *varName, unsigned int *auiID) const;
    static void CopyReferencedObjectList(BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *pCopyFromList,
                                         BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *pCopyToList, Script *apOwner);
    static void CopyVariableList(BSSimpleList<ScriptVariable *> *, BSSimpleList<ScriptVariable *> *, Script *);
    virtual void InitItemImpl();
    void InitItem(TESForm *apOwner);
    bool GetIsCompiled();
    void SetIsCompiled(bool abCompiled) { m_header.bIsCompiled = abCompiled; }
    TESQuest *QParentQuest() const { return pParentQuest; }
    void SetParentQuest(TESQuest *apQuest) { pParentQuest = apQuest; }
    bool CheckParentQuest(TESQuest *apOwner) const;
    const BSSimpleList<ScriptVariable *> *GetVariableList() const { return &listVariables; }
    BSSimpleList<ScriptVariable *> *GetVariableList() { return &listVariables; }
    SCRIPT_REFERENCED_OBJECT *GetReferencedObject(unsigned int aiIndex, ScriptLocals *apScriptLocals);
    const BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *GetReferencedObjectList() const;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *GetReferencedObjectList() { return &listRefObjects; }
    static bool ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, unsigned int &auiOffset,
                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                ...);
    static bool GetValue(float &adValue, const char *apCompiledData, unsigned int &auiDataOffset, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, bool abEndian);
    static void PutNumericIDInFloat(const unsigned int &aiID, float &adVal);
    static void GetNumericIDFromFloat(unsigned int &aiID, const float &adVal);
    static bool UnimplementedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool MessageBoxFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool BuildMessageBoxStringFromParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset,
                                                    const char *apText, char *apBuffer, unsigned __int64 aBufferLength);
    static bool BuildMessageBoxButtonsFromParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                     TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                     ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset,
                                                     BSString *aButtons);
    static void HandleMessageMenu(char acButtonPressed);
    static bool MessageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool ShowHelpMessageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetButtonPressedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsWaterObjectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetWithinDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetWithinActivateDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool AddItemFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool RemoveItemFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool DropItemFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool RemoveMeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool DropMeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool RemoveAllItemsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool OnActivateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool OnOpenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool OnCloseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool OnGrabFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool OnDestructionStageChangeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool OnReleaseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ActivateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool IsActionRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleHeapTrackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool TogglePoolTrackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool RumbleManager(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool InstallMemoryTracker(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool UninstallMemoryTracker(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool CheckMemory(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool SetStackDepth(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool PlayerSpellBook(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                                unsigned int &);
    static bool ToggleMapMarkersFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool ToggleConversationStatsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                                ScriptLocals *, float &, unsigned int &);
    static bool ToggleFullHelp(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ToggleCombatStatsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ToggleMagicStatsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool ToggleGodModeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool ToggleImmortalModeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool ToggleCollisionGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ToggleCharControllerShapeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ToggleMaterialGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ToggleStairsGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool ToggleHiResHeightfieldGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SaveWorldFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool ToggleBordersFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ToggleMenusFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleSafeZoneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ToggleSkyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ToggleCollisionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ToggleWireframeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ToggleDebugTextFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ToggleEventLogFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SetDebugTextFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetDebugTextFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool RunMemoryPass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ToggleLiteBriteFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ShowScenegraphFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ShowFullScenegraphFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ShowViewerStringsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ToggleLODLandFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool TriggerPipboyEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool CharacterLight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ShowLightBounds(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool VatsTarget(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool ToggleAO(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool ToggleSAO(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool ToggleMB(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool ToggleSSR(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool ToggleSSSSS(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool ToggleFXAA(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool ToggleTAA(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool ToggleHDRCS(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool ViewGBuffer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool ToggleCombinedWeapon(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool ToggleMeshCombinerGPU(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ToggleWeaponCombination(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ToggleWeaponCombinationBounds(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetThreadsMeshCombiner(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool CombineObject(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ToggleHandsCulled(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ToggleBokeh(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool ToggleLensFlare(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SetSSRIntensity(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SetSSRBlendingPower(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetSSRAngleThreshold(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetSSREdgeFadeFactor(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetSSRVerticalBlurPower(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool SetSSRVerticalAlignmentPower(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool SetSSRVerticalStretchingPower(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetSSRRayStepScale(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ToggleZPrepass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ToggleSunbeams(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool RenderLocalMap(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool SetLODObjectDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool TriggerHUDShudderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool HelpFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool ToggleNavMeshFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool TogglePathlinesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool PathToRefFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool StartAIControlledRobotTest(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool SetFaceTargetFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool PickRefByIDFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool PickLastRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool PickNextRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool PickNextActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool PickClosestActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetSelectedRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool IsLastRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ToggleFadeNodeAccumFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                            ScriptLocals *, float &, unsigned int &);
    static bool SetLightingPassesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ToggleGrassUpdateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool SetFogDepthFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetClipDistFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleShadowVolumesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool SetForceWetness(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SetWorldWetnessLevel(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetWorldRainLevel(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetImageSpaceGlowParamFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool AddDecal(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool HairTint(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool ToggleAiDetection(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ToggleAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool ToggleMovement(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ToggleAnimations(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ShowHeadTrackTarget(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleHighProcess(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ToggleLowProcess(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ToggleMiddleLowProcess(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ToggleMiddleHighProcess(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ToggleAISchedules(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SpeakSoundFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ToggleScriptsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool ToggleGrassFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool RefreshINIFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool ToggleEmotionsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool TestCode(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                         unsigned int &);
    static bool TestDegradeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool PrintAILists(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool PrintNPCDialog(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool CenterOnCellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool CenterOnExteriorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool CenterOnWorldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ToggleDialogSubtitle(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool ShowRenderPasses(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool FreezeRendererAccumulation(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool ToggleOcclusion(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                                unsigned int &);
    static bool OutputMemContexts(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool ResetMemContexts(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool OutputMemStats(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool OutputMemStatsFullWalk(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool SetMemCheckPoint(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool GetMemCheckPoint(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool IncMemCheckPoint(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool OutputAllocations(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool RunCompaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ToggleAnimatorCam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetSubgraphToDebug(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool HavokVDBCapture(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool PlaySyncAnim(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool AddWatchAddress(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                                unsigned int &);
    static bool RemoveWatchAddress(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool OutputTextureUseMap(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool OutputArchiveProfile(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool QuitGame(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                         unsigned int &);
    static bool Screenshot(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                           unsigned int &);
    static bool SaveIniFiles(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool DPageSnapshot(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                              unsigned int &);
    static bool OutputFixedStringTable(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool PurgeCellBuffers(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool RevertWorld(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                            unsigned int &);
    static bool ToggleDetectionStats(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetTargetRefraction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetTargetFalloff(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SetTargetDOF(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool ToggleFullScreenMotionBlur(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetTrilinearThreshold(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ToggleMotionBlur(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ToggleFootIK(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool ToggleGrabIK(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool ToggleLookIK(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool ToggleRagdollAnim(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool DrawSkeleton(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool SetVelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool SetTargetRefractionFire(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ToggleRefractionDebug(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ToggleCombatAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ToggleGamePause(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool StepOneFrame(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool ToggleFlyCam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool ToggleFXCam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool ToggleMapCamera(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool TogglePathingInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ToggleNavmeshInfos(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool SetFreeCameraSpeedMult(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool ToggleTestLight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool ToggleMultibound(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool AddOcclusionPlane(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetGlobalRadialBlur(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleBoundVisGeometry(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ToggleEOFImageSpace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetInputLerpGraph(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ExportPerfTrackingData(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool FindForm(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool IsUniqueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool HasLoaded3DFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetActorValuePercentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetPermanentActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetBaseActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetActorValueInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool SetActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetSizeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool ModActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool DamageActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool RestoreActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetGameSettingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SetGameSettingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetINISettingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetINISettingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ShowINISettingFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool KillActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool KillAllActorsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool KillAllHostileFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ResurrectActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ResetReferenceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ForceActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool RadioShutOffFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool IsGoreDisabledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetActorsInHighFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetFullyEnabledActorsInHighFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetActorStaggerDirectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetActorStaggerMagnitudeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool WornCoversBipedSlotFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetInventoryValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ShowVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ShowGlobalVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ShowQuestVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ShowQuestsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ShowFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool SetPapyrusVariable(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool SetPapyrusQuestVariable(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ShowQuestAliasesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool SetQuestAliasesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ClearQuestAliasesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool SetEssentialFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool RotateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool GetPosFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool SetPosFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ModPosFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool GetStartingPosFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetRelativeAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arfReturnValue,
                                         unsigned int &aruiOffset);
    static bool GetStartingAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool SetAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ModAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SetAtStartFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static void SetPosBase(TESObjectREFR *apRefObject, char acAxis, float afValue);
    static void SetAngleBase(TESObjectREFR *apRefObject, char acAxis, float afValue);
    static void SetScaleBase(TESObjectREFR *apRefObject, float afValue);
    static void SetRigidBodyMassBase(TESObjectREFR *apRefObject, float afValue);
    static void DamageObjectBase(TESObjectREFR *apRef, float afValue);
    static bool GetCurrentTimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetSecondsPassedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool PlayGroupFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool LoopGroupFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool PlayExplosionFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool SkipAnimFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool StartCombatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool StopCombatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool StopCombatAlarmOnActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetScaleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SetScaleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ModScaleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetLOSFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool AddSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool RemoveSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool CastFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool CastImmediateOnSelfFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool DispelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool DispelAllSpellsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool HasEquippedSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetCurrentCastingTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetCurrentDeliveryTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsCurrentSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool CurrentSpellHasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetEquippedItemTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool PlaySoundFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool PlaySound3DFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool RemoveMusicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool AddMusicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool FadeSFXFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool CalcPathToPointFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool CalcLowPathToPointFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ShowAnimFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool Show1stPersonFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool MenuModeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GameModeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ScriptEffectStartFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ScriptEffectFinishFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ScriptEffectUpdateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ScriptEffectElapsedTimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool EnableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool DisableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool GetDisabledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetLockedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetLockLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetIsLockBrokenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool DisableAllActors(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetIsFormTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetIsVoiceTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool PlaceAtMeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool PlaceThereFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool PlaceFurnTestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SpawnFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool SaveGame_Script(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool LoadGame_Script(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool Autosave(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool ForceSave(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool CopySaveGames(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool DisplayPlayerIDs(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SetDisplayPlayerID(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ExportBetaComment(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ExportGameComment(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ToggleCellNode(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ToggleTrees(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool SetCameraFOV(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool ReloadShaders(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ReloadFXP(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool DumpTexturePalette(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool DumpModelMap(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool DumpSoundMap(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool SexChange(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool SetLastExtDoorActivated(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetDisease(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool GetClothingValue(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SameFaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool SameRace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool SameSex(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset);
    static bool SameFactionAsPC(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SameRaceAsPC(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool SameSexAsPC(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool GetDetected(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool GetDead(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset);
    static bool GetDying(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool GetItemCount(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool GetComponentCount(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetKeywordItemCount(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool WornApparelHasKeywordCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetItemHealthPercentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetGold(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset);
    static bool GetSleeping(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool GetSitting(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool GetFurnitureMarkerID(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool IsCurrentFurnitureRef(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsCurrentFurnitureObj(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool CurrentFurnitureHasKeyword(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetTalkedToPC(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GetTalkedToPCParam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool GetQuestRunning(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool GetQuestCompleted(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool IgnoreRenderPass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool IsBleedingOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetNoBleedoutRecoveryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetNoBleedoutRecoveryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetAllowFlyingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetCanFlyHereFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetResistingArrestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool IsCastingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                  unsigned int &arOffset);
    static bool IsScenePackageRunningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool PerformActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsUnlockedDoorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool StartTrackPlayerPath(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool StopTrackPlayerPath(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool CheckPlayerPath(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool GetStage(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool GetStageDone(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool StartQuestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool StopQuestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetStageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool UpdateQuestInstanceGlobalFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset);
    static bool GetFactionRankDifference(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetAlarmed(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool GetIsPleasant(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GetIsCloudy(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool GetIsRaining(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool GetIsSnowing(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool GetWindSpeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetWeatherPercentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetIsCurrentWeatherFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetAttacked(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool GetIsCreature(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GetShouldAttack(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool GetShouldHelp(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool IsHostileToActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetInCell(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool GetInCellParam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool GetInWorldspace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SetCellPublicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetInSameCell(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GetIsClass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool GetIsRace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool GetIsCreatureType(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetIsSex(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool GetIsPlayableRace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetInFaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool GetIsID(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset);
    static bool GetIsChild(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool GetIsUsedItem(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GetIsUsedItemType(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool IsInListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool MessageBoxIconFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool GetIsRef(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool GetFactionRank(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool SetFactionRank(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ModFactionRank(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool GetFactionReaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool SetFactionReaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ModFactionReaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool TestAllCellsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool RenderTestCellFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool RenderTestHereFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool GetGlobalValue(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool GetRandomPercent(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetLevel(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool GetDayOfWeekFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool IsPCInJailFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool GetDeadCount(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool AddMarkerToMap(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool StartConversation(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool AddTopicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SayFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool SayToFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool EvaluatePackageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ResetAIFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SendAssaultAlarmFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool ModPCMiscStat(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GetPCMiscStat(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GetPairedAnimationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetAlertFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetAlertFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool LookFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool StopLookFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SetCinematicParamFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                          ScriptLocals *, float &, unsigned int &);
    static bool SetTintParamFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool SetHDRParamFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool PrintHDRParamFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool ToggleHDRDebugFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool ShowRefPositionFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                        float &, unsigned int &);
    static bool ShowPivotFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static void CheckFlagFunction(unsigned int aiFlag, TESObjectREFR *apRefObject, TESForm *apActionForm, ScriptLocals *apScriptLocals,
                                  float &afReturnValue);
    static bool OnAddFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool OnEquipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool OnUnequipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool OnDropFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool OnHitFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool OnHitWithFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool OnDeathFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool OnMurderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool OnCombatEndFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool OnPackageStartFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool OnPackageEndFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool OnPackageChangeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool OnLoadFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool OnMagicEffectHitFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool OnSellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool OnTriggerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool OnTriggerEnterFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool OnTriggerLeaveFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool OnStartCombatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ActorOnEquipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool ActorOnUnequipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool OnResetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool OnSayToDoneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool EnablePlayerControlsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool DisablePlayerControlsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ForceEnablePlayerControls(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ResetForceEnabledPlayerControls(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPlayerControlsDisabledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetHeadingAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool IsWeaponMagicOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsWeaponInListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool PickIdleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool PlayIdleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool PlayVATSCamerasFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                        float &, unsigned int &);
    static bool IsTorchOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool IsShieldOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool IsFacingUpFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool IsLeftUpFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetKnockedStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetKnockStateEnumFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetAttackStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetWeaponAnimTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool IsWeaponSkillTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetCurrentAIPackageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool IsWaitingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool IsIdlePlayingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsTalkingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetPlayerDialogueInPutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPlayerWalkawayFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ShowQuestLogFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool ShowFullQuestLogFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                         float &, unsigned int &);
    static bool CompleteQuestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ShowQuestTargetsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                         float &, unsigned int &);
    static bool LockFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool UnlockFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool GetCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetCrimeKnownFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsGuard(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset);
    static bool GetStaminaPercentageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetHealthPercentageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetCurrentAIProcedureFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetTrespassWarningLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsTrespassingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsInMyOwnedCellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool IsContinuingPackagePCNearFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool CanHaveFlamesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool HasFlamesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool AddFlamesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool RemoveFlamesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetOpenStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool MoveToFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool MoveToQuestTargetFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                          ScriptLocals *, float &, unsigned int &);
    static void MoveToFunctionBase(TESObjectREFR *apMoveRef, TESObjectREFR *apTargetRef, float afX, float afY, float afZ);
    static bool GetIsCurrentPackageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool AddFaceAnimNoteFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool WakeUpPCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool IsPCSleepingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool IsPCAMurdererFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetCombatStyleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SelectPlayerSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool EquipSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool AddToContainerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool IsActorDetected(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                                unsigned int &);
    static bool GetEquippedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool WaitFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool StopWaitingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool IsSwimming(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool GetPlayerSleepHours(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetPlayerSleepHours(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetAmountStolenSoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool ModAmountStolenSoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetPCExpelledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetPCExpelledFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetPCFactionMurderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetPCFactionMurderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetPlayerEnemyofFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetPlayerEnemyofFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPCFactionAttackFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetPCFactionAttackFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetDestroyedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetDestroyedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetActionRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetSelfFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool GetContainerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetCombatTargetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetPackageTargetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetParentRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool HasLinkedRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetLinkedRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetForceRun(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool SetForceRun(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool GetForceSneak(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool SetForceSneak(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool AdvanceLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool HasMagicEffectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool IsSpellTargetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetSpellUsageNumberFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSModeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetVATSQueuedTargetCountUniqueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSTargetHeightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetTargetHeightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetDefaultOpenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SetDefaultOpenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SetOpenStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool ShowClassMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ShowRaceMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool ShowSPECIALMenu(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                                unsigned int &);
    static bool ShowNameMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool ShowBarterMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ShowRepairMenuFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ShowGenericMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                unsigned int &arOffset);
    static bool GetPersuasionNumberFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetTotalPersuasionNumberFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVampireFeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetCannibalFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetIsClassDefaultFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetIsMyClassDefaultFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool ReloadCurrentClimate(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool ReloadCurrentWeather(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool TestSeenData(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool TestLocalMap(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool ShowSpellmakingMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetGhostFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetGhostFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool EquipItemFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool UnequipAllFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool UnEquipItemFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool UnEquipItemSlotFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool SetClassFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SetUnconsciousFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetUnconsciousFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SetRestrainedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetRestrainedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ForceFleeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ForceTakeCoverFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool GetOffersServiceNowFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool SetActiveWeather(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ReleaseWeatherOverride(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool IsTimePassingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool TrapUpdateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool DoTrapFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool UseSkillFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool IncrementSkillFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool UpdateLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ModPCAttributeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool SetCanPCFastTravelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetActorRefOwnerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool SetActorRefOwnerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool HasActorRefOwnerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsTimeSpanSunriseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool IsTimeSpanMorningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool IsTimeSpanAfternoonFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool IsTimeSpanEveningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool IsTimeSpanSunsetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsTimeSpanNightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool IsTimeSpanMidnightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool IsTimeSpanDayAnyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsTimeSpanNightAnyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetCellOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool SetCellOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsHorseStolenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetCellFullNameFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool SetActorFullNameFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsSneakingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool IsRunningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool IsSprintingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetWantBlockingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool IsBlockingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool GetFriendHitFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool IsInCombatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool SetPackageDurationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool PlayMagicShader(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool PlayMagicEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool StopMagicShader(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool StopMagicEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool PreloadMagicEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool SetActorAlpha(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ResetCellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool IsAnimPlayingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool EnableLinkedPathPointsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool DisableLinkedPathPointsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsInInteriorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetInChargenFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool ForceWeather(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool ToggleActorAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool IsActorsAIOff(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool SetAllReachable(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SetAllVisible(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool SetNoAvoidance(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool IsActorUsingATorchFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ResetFallDamageTimerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool IsXBoxFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool IsPS3Function(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool IsPCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool IsActorVictimFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetIdleDoneOnceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetNoRumorsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetNoRumorsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool TriggerHitShaderFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool ToggleWaterSystem(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool ToggleWaterRadius(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool ModifyWaterShader(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool ModifyWaterColor(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool ShowWhoDetectsPlayer(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool Reset3DStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool IsActorRidingMountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool IsActorBeingRiddenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetRealHoursPassedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool AddAchievement(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool SetRigidBodyMass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool DuplicateAllItemsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool IsInDangerousWaterFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool EssentailDeathReloadFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool BeginTrace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool SetShowQuestItemsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool DuplicateNPCStatsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ResetHealthFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetIgnoreFriendlyHitsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetIgnoreFriendlyHitsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsPlayersLastRiddenMountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetActorRefractionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool RunCellTest(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                            unsigned int &);
    static bool SetItemValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool StartAllQuests(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool CompleteAllQuestStages(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool ShowQuestObjectives(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleFogOfWar(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool OutputLocalMapPictures(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool SendCrimeAlarmFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SetSceneIsComplex(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetGamma(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                         unsigned int &);
    static bool WasteMemory(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                            unsigned int &);
    static bool ClearAdaptedLight(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool ToggleCastShadows(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool SetHUDGlowConstants(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetTreeMipmapBias(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ForceCloseFile(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool StartMasterFileSeekData(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool DumpMasterFileSeekData(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool IsEssentialFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool IsActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool IsPlayerMovingIntoNewSpaceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool CreateFullCopyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool DeleteFullCopyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetTimeDeadFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool DamageObjectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetLastPlayerActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool IsPlayerActionActiveFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool SetTalkingActivatorActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetTalkingActivatorActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool RewardExperiencePointsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                               ScriptLocals *, float &, unsigned int &);
    static bool AddPerkFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool RemovePerkFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool HasPerkFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SetAllyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SetEnemyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool AddNoteFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool AddFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool RemoveFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetDepthOfField(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                                unsigned int &);
    static bool SetDepthOfFieldRange(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool SetGlobalTimeMultiplierFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetHitLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool IsPC1stPersonFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsCameraUnderWaterFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetActorsAIFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ClearOwnershipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool PushActorAwayFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetCauseofDeathFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool IsLimbGoneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool GetKillingBlowLimbFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ApplyImageSpaceModifier(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool RemoveImageSpaceModifier(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool ApplyImageSpaceModifierCrossFade(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool RemoveImageSpaceModifierCrossFade(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetCellImageSpace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetImageSpace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ShowCharGenMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool ShowLockpickMenu(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ShowLockpickMenuDebug(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetKillerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetKillerObjectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetFactionCombatReactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetIsMovingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetIsTurningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool UseWeaponFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool IsOverEncumberedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool WouldBeStealingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool EvaluateSpellConditionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SendSherlockDebugPage(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool DebugCombatFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool ToggleCombatDebugFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                          ScriptLocals *, float &, unsigned int &);
    static bool PlaceLocationMarkerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool ClearLocationMarkersFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool ShowInventoryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ShowInventoryVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                          unsigned int &aOffset);
    static bool ResetPerformanceTimers(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool ToggleDecalDebug(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool ToggleDecalRendering(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool SetImageSpaceModifiersEnable(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                             ScriptLocals *, float &, unsigned int &);
    static bool ExistsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool DoesNotExistFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetGroupMemberCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetGroupTargetCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool SetObjectiveCompletedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetObjectiveDisplayedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetObjectiveFailedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetObjectiveFailedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetObjectiveCompletedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetObjectiveDisplayedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPlantedExplosiveFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool CompleteAllObjectivesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool FailAllObjectivesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool TogglePrimitivesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetIsObjectTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool TriggerScreenBlood(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ClearScreenBlood(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool ResetDialogueFlags(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool SetAudioMultiThreading(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool PlayerCreatePotionFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool PlayerEnchantObjectFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                            ScriptLocals *, float &, unsigned int &);
    static bool ShowWarningFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool TriggerEnterFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool MarkForDeleteFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool PipboyRadio(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool SetNPCRadio(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool SetBroadcastState(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetBroadcastState(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool StartRadioConversation(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ForceRadioStationUpdateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ExitGame(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool GetInZoneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetVelocityFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetFactionRelationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool IsLastPlayedIdleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool SetPlayerTeammateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetPlayerTeammateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetPlayerTeammateCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool OpenActorContainerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ClearFactionPlayerEnemyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ClearActorsFactionsPlayerEnemyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetActorCrimePlayerEnemyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPlayerGrabbedRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool IsPlayerGrabbedRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool PlaceLeveledActorAtMeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetRumbleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetLeveledEncounterValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetDestructionStageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool ClearDestructionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetAggroRadiusViolatedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetIsAlignmentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ResetQuestFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool SetQuestDelayFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetThreatRatioFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool MatchFaceGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetIsUsedItemEquipTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPlayerName(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool FireWeaponFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool AgeRaceFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                                unsigned int &);
    static bool MatchRaceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetRaceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool ToggleActorMover(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool IsCarryableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetConcussedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetZoneRespawnsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool SetVATSTargetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetMapMarkerVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool ResetInventoryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool PlayerKnowsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetLastCrippledActorValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool CreateDetectionEventFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetWeaponHealthPercFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                            ScriptLocals *, float &, unsigned int &);
    static bool SetWeaponHealthPercFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                            ScriptLocals *, float &, unsigned int &);
    static bool ModWeaponHealthPercFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                            ScriptLocals *, float &, unsigned int &);
    static bool EnableRumbleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool IsGreetingPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool StartSandmanFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool StartCannibalFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool HasBeenEatenFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool HasBeenReadFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool IgnoreCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetIgnoreCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetLastHitCriticalFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool IsCombatTargetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool RewardKarmaFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool GetVATSRightAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSLeftAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSFrontAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSBackAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSBackRightAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSBackLeftAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSRightMinusLeftAreaFreeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                      ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSRightTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSLeftTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSFrontTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSBackTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSBackRightTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                      ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSBackLeftTargetVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                     TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                     ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetVATSTargetLimbVisibleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool AttachAshPileFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetCritStageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool IsInCritStageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool RemoveFromAllFactionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetXPForNextLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ToggleDepthBiasFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                        float &, unsigned int &);
    static bool SetMinimalUseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ShowQuestStagesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ToggleSPURenderBatchFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                             ScriptLocals *, float &, unsigned int &);
    static bool ToggleSPUTransformUpdateFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                                 ScriptLocals *, float &, unsigned int &);
    static bool ToggleSPUCullingFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                         float &, unsigned int &);
    static bool ForceRSXCrashFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool EvalActorTextures(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ModifyFaceGen(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                              unsigned int &);
    static bool DisableAllMinesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool SetEmitterParticleMax(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool SetMPSParticleMax(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool SetTaskThreadSleepFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool SetTaskThreadUpdateSleepFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                                 ScriptLocals *, float &, unsigned int &);
    static bool CreateSaveDataFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool CreateGameDataFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool LoadFlashMovie(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool ShowMenu(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                         unsigned int &);
    static bool HideMenu(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                         unsigned int &);
    static bool SendAnimEvent(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ReceiveAnimEvent(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SetAnimGraphVariable(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool RunConsoleBatch(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                                unsigned int &);
    static bool TestHandleManagerWarnAndKillSDM(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                                ScriptLocals *, float &, unsigned int &);
    static bool SetTreeTrunkFlexibility(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                        float &, unsigned int &);
    static bool SetTreeBranchFlexibility(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                         float &, unsigned int &);
    static bool SetTreeBranchAnimationRange(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                            ScriptLocals *, float &, unsigned int &);
    static bool SetTreeLeafFlexibility(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool SetTreeLeafAmplitude(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool SetTreeLeafFrequency(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool SetTreeWindDirection(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool SetTreeWindMagnitude(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool RegisterPrefix(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool CreateEventA(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool SetBloodParam(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                              unsigned int &);
    static bool SetRelationshipRankFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetRelationshipRankFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool StartSceneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool StopSceneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetSceneActiveFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetSceneActionCompletedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetIsInSceneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetRefTypeDeadCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetRefTypeAliveCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetInContainerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool IsLocationLoadedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsLocAliasLoadedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetLocationClearedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetLocationClearedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetLocAliasClearedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetLocAliasClearedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetLocAliasRefTypeDeadCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetLocAliasRefTypeAliveCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                     TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                     ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ForceRefIntoAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ForceLocIntoAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetReplacedItemTypeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                            ScriptLocals *, float &, unsigned int &);
    static bool ClearAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool DisplayGraphVariable(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool InDialogueWithPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool IsPlayerInConversationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsInDialogueCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool UseLeftSideCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool IsTryingEventCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool IsMyDialogueTargetPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsMyDialogueTargetActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetDialogueTargetDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ApplyHavokImpulse(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool FastTravelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ToggleGUIOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool GetIsFlying(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool GetFlyingState(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool GetIsInjured(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool GetIsCrashLandRequest(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetIsHastyLandRequest(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ToggleCellInfo(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool ToggleTextures(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool ToggleActorsOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool ToggleQuestOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool ToggleParticlesOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool ToggleTiming(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool TogglePolygons(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                               unsigned int &);
    static bool ToggleMemory(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool FileStreamerStats(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool SetGraphicMemoryHysteresis(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool AllocateGraphicMemory(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool ToggleWarningsOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool ToggleControlsOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool ModifyGUIOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool AddCustomOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool SetCustomOverlayForm(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool CloseCustomOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool SetActionCompleteConsoleFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                                 ScriptLocals *, float &, unsigned int &);
    static bool SetConsoleScopeQuestConsoleFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                                    ScriptLocals *, float &, unsigned int &);
    static bool HasAssociationTypeIdFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool HasFamilyRelationshipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool HasParentRelationshipFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsWardStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetDistanceFromActorsPath(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                          ScriptLocals *, float &, unsigned int &);
    static bool GetCrimeGoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetCrimeGoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool ModCrimeGoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool PayFineFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool GoToJailFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetCanPayCrimeGoldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ServeTimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetCrimeGoldViolentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetCrimeGoldNonViolentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ClearConsole(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool ToggleMarkers(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                              unsigned int &);
    static bool KillAllProjectilesFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool PlayTerrainEffect(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool SetFormKnown(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool SetDebugQuest(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool SetQuestAliasLogging(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetMovementSpeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetPathingTargetOffsetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPathingTargetAngleOffsetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPathingTargetSpeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPathingTargetSpeedAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPathingCurrentSpeedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPathingCurrentSpeedAngleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPlayerActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool DualCastSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsDualCastingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                      unsigned int &arOffset);
    static bool EffectWasDualCastFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                          unsigned int &arOffset);
    static bool GetLastBumpDirectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool CameraShakeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetCrimeFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetIsCrimeFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetDaysInJailFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetCommandStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool IsInFavorStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                       unsigned int &arOffset);
    static bool HasTwoHandedWeaponEquippedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset);
    static bool ShowNodes(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                          unsigned int &);
    static bool ShowBones(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                          unsigned int &);
    static bool GetInfamyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                  unsigned int &arOffset);
    static bool GetViolentInfamyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                         unsigned int &arOffset);
    static bool GetNonViolentInfamyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &arReturnValue, unsigned int &arOffset);
    static bool AttachPapyrusScript(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool CallPapyrusFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool CallQuestPapyrusFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                         float &, unsigned int &);
    static bool CallGlobalPapyrusFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                          ScriptLocals *, float &, unsigned int &);
    static bool SaveHavokSnapshot(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool SetNPCWeight(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                             unsigned int &);
    static bool ShowClosestLocationForSphere(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                             ScriptLocals *, float &, unsigned int &);
    static bool SetAllowFlyingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                       unsigned int &arOffset);
    static bool PrintShaderMacros(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool ToggleAudioOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool TogglePapyrusLog(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool DumpPapyrusStacks(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool DumpPapyrusTimers(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool DumpPapyrusLOSEvents(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool DumpPapyrusDistanceEvents(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                          ScriptLocals *, float &, unsigned int &);
    static bool DumpPapyrusPersistenceInfo(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool DumpPapyrusEventRegistrations(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                              ScriptLocals *, float &, unsigned int &);
    static bool ToggleContextOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool ForceOutOfMemory(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool GetInSharedCrimeFactionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset);
    static bool GetBribeAmountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetBribeSuccessFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                        unsigned int &arOffset);
    static bool GetIntimidateSuccessFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &arReturnValue, unsigned int &arOffset);
    static bool GetArrestedStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                         unsigned int &arOffset);
    static bool GetArrestingActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                          unsigned int &arOffset);
    static bool ClearArrestStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool SetActorHorseFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                      unsigned int &arOffset);
    static bool IsSmallBumpFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                    unsigned int &arOffset);
    static bool PlayReferenceEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool StopReferenceEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool PlayShaderParticleGeometry(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                           unsigned int &arOffset);
    static bool StopShaderParticleGeometry(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                           unsigned int &arOffset);
    static bool IsRotatingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                   unsigned int &arOffset);
    static bool GetCombatStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                       unsigned int &arOffset);
    static bool IsAttackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                    unsigned int &arOffset);
    static bool IsPowerAttackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                         unsigned int &arOffset);
    static bool IsMeleeAttackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                         unsigned int &arOffset);
    static bool IsLastHostileActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                           unsigned int &arOffset);
    static bool ShouldAttackKillFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                         unsigned int &arOffset);
    static bool CreateGrassAt(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GetGraphVariableIntFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &arReturnValue, unsigned int &arOffset);
    static bool GetGraphVariableFloatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset);
    static bool SetWarning(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset);
    static bool TestFadeNodes(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool DisplayLookIKDebug(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool SoundCatMod(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool PlayImpactEffectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                         unsigned int &arOffset);
    static bool ShowLowMaxHeights(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ShowHighMaxHeights(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool SendStealAlarmFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                       unsigned int &arOffset);
    static bool GetActivationHeightFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &arReturnValue, unsigned int &arOffset);
    static bool EnableStoryManagerLoggingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &auiOffset);
    static bool KnockAreaEffectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                        unsigned int &arOffset);
    static bool IsFleeingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool InterruptCastFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetStolenItemValueCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetStolenItemValueNoCrimeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsCloserToAThanBFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool LevelMinusPCLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                          unsigned int &aOffset);
    static bool IsProtectedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool IsInFriendStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool IsBribedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool IsIntimidatedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsPlayerInRegion(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool SetPlayerAIDrivenFuncton(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool PrintQuestSceneInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool IsInvulnerableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool MountActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                   unsigned int &arOffset);
    static bool DismountActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
                                      unsigned int &arOffset);
    static bool CanProduceForWorkshopFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetWorkshopObjectCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetActorStanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetActorGunStateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool ToggleHUDOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool SetHUDOverlayMode(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool ToggleWeaponOverlay(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                    float &, unsigned int &);
    static bool GetVoiceLineLengthFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ToggleAnimationOverlay(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetActorActivatedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetMovementIdleMatchesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ChangeAnimationArchetype(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool ChangeAnimationFlavor(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetAngryWithPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetAngryWithPlayerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ForceRepathFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ForcePathFailureFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool DumpFormListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool TraceAnimationEventsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool ShowModsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool DumpInputEnableLayers(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ResetInputEnableLayer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool AttachModFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool RemoveModFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SpawnTemplatedObjectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetCommandDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetCommandLocationDistanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetTypeofCommandPerformFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsPoweredFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetOutfit(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset);
    static bool PassTime(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset);
    static bool LinkLocations(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ShowLinkedLocations(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetLinkedRef(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool GetSpeechChallengeSuccessFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ResetContainer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool SetDebugScene(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool PreloadExterior(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool TestPathFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool ToggleMTRFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool DynamicResolution(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool SetBookViewport(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool SetBookOffset(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ToggleMTRDeferredLightsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetNumMTRJobsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SwitchSkeletonFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool DumpPowerGridsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SetBoneTintRegionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetLoadedAmmoCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetHelloorGreeting(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool GetInfoChallengeSuccessFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool HasValidRumorTopicFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetWeaponEquipIndexFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool RefreshFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool TestLoadingMenuFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool RecalcInstanceDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetPyConsoleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetLuaConsoleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool DismemberActor(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ToggleReferencePose(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetSceneActionPercentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool PlayEventCamera(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool HasSharedPowerGridFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool SetPersistLocFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SetLocRefTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool ShowLocDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ReserveLocFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool UpdateAwakeSound(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool PrintAudioDeviceInfo(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool SetHarvestedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool PauseSceneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool SpawnDupeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool CombineLoadedObjectsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool ShowCombinedObjectsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool ShowMeshLODFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ForceKillSound(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool DisableDistanceReferencesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool FireAssertFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ForcePersistentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ChangeStanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool IsSeatOccupiedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool IsPlayerRidingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool AuditionSoundDescriptor(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                        float &, unsigned int &);
    static bool PushSoundCategorySnapshot(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool RemoveSoundCategorySnapshot(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetPlayerVisualDetectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetPlayerAudioDetectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetCombatVisualDetectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetCombatAudioDetectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool BuildAnimationDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool WouldRefuseCommandFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool GetNoteTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool CaptureNextFrameGPU(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool TogglePreCulling(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool HideNonOccluders(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool IsStartingActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsMidActionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleContextRollOptim(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SendDialogueEventFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetWorkshopResourceDamageFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetForceSpeechChallengeSucceedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetForceSpeechChallengeFailFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool RunMaterialsAnalysis(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool CaptureMessages(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool IsInWaterFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                  float &, unsigned int &);
    static bool IsUnderWaterFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool HasKeyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ToggleDynamicObjectQueryManagerFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                        TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                        ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ScrapAllFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool GetBudgetCountsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool CalculateWorkshopBudgetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ToggleLookAtDebugFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool ToggleMTAFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool BuildABot(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &,
                          unsigned int &);
    static bool SetVoiceTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool CommandedActivate(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool StoreInWorkshopFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool ExportInstanceNamingRulesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetOrbisModInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool UnimplementedConditionFunction(TESObjectREFR *, void *, void *, float &);
    static bool IsInCritStageConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasBeenEatenConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasBeenReadConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWeaponHealthPercConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetMapMarkerVisibleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsUsedItemEquipTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetThreatRatioConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsAlignmentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDestructionStageConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPlayerGrabbedRefConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInZoneConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVelocityConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsWaterObjectConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDistanceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWithinDistanceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWithinActivateDistanceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetPosConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetAngleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetStartingPosConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetRelativeAngleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &arfReturnValue);
    static bool GetStartingAngleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetMenuModeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetSecondsPassedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsUniqueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasLoaded3DConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActorValueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActorValuePercentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPermanentActorValueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetBaseActorValueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCurrentTimeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetScaleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLOSConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDisabledConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDiseaseConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVampireFeedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetClothingValueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool SameFactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool SameRaceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool SameSexConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool SameFactionAsPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool SameRaceAsPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool SameSexAsPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDetectedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDeadConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDyingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetItemCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetComponentCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetKeywordItemCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool WornApparelHasKeywordCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                            float &afReturnValue);
    static bool GetItemHealthPercentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetGoldConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetSleepingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetSittingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFurnitureMarkerIDConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsCurrentFurnitureRefConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsCurrentFurnitureObjConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool CurrentFurnitureHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                            float &afReturnValue);
    static bool GetTalkedToPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetSpecificVMScriptVariableConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                             float &afReturnValue);
    static bool HasVMScriptConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetVMScriptVariableConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVMQuestVariableConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetQuestRunningConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetQuestCompletedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetStageConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetStageDoneConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFactionRankDifferenceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetAlarmedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsPleasantConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsCloudyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsRainingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsSnowingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWindSpeedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWeatherPercentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsCurrentWeatherConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCraftingAptitudeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsBleedingOutConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetNoBleedoutRecoveryConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetAllowFlyingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCanFlyHereConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool CanProduceForWorkshopConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWorkshopObjectCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetAttackedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsCreatureConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetShouldAttackConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsHostileToActorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetShouldHelpConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInCellConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInWorldspaceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInSameCellConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsClassConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsRaceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsCreatureTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsSexConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsPlayableRaceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInFactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsIDConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsVoiceTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsChildConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsUsedItemConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsUsedItemTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsRefConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFactionRankConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetGlobalValueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLocalValueConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetRandomPercentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDeadCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetAlertConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPlayerControlsDisabledConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetHeadingAngleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsWeaponMagicOutConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsWeaponInListConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTorchOutConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsShieldOutConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsYieldingConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsFacingUpConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsLeftUpConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetKnockedStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetKnockStateEnumConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetAttackStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWeaponAnimTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsWeaponSkillTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCurrentAIPackageConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsWaitingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsIdlePlayingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCrimeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsGuardConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetStaminaPercentageConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetHealthPercentageConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTalkingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCurrentAIProcedureConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetTrespassWarningLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool IsTrespassingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInMyOwnedCellConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsContinuingPackagePCNearConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool CanHaveFlamesConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasFlamesConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetOpenStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsCurrentPackageConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDayOfWeekConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPCSleepingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPCAMurdererConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLockedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLockLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsLockBrokenConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetEquippedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsSwimmingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetAmountStolenSoldConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInListConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPCExpelledConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPCFactionMurderConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPlayerEnemyofFactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetPCFactionAttackConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDestroyedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasMagicEffectConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetDefaultOpenConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsSpellTargetConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetSpellUsageNumberConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVATSModeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVATSQueuedTargetCountUniqueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                                float &afReturnValue);
    static bool GetVATSTargetHeightConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetTargetHeightConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPersuasionNumberConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetTotalPersuasionNumberConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool HasEquippedSpellConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCurrentCastingTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCurrentDeliveryTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsCurrentSpellConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool CurrentSpellHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCannibalConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsClassDefaultConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsMyClassDefaultConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetGhostConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetUnconsciousConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetRestrainedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetOffersServiceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInvestmentGoldConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsTimePassingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetOwnershipConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCellOwnershipConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActorRefOwnerConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasActorRefOwnerConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanSunriseConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanMorningConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanAfternoonConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanEveningConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanSunsetConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanNightConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanMidnightConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanDayAnyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsTimeSpanNightAnyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsHorseStolenConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsSneakingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsRunningConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsSprintingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWantBlockingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsBlockingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFriendHitConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInCombatConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInInteriorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsActorUsingATorchConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPCMiscStatConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPairedAnimationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsActorVictimConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIdleDoneOnceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetNoRumorsConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsActorRidingMountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsActorBeingRiddenConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInDangerousWaterConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIgnoreFriendlyHitsConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPlayersLastRiddenMountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool IsXboxConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPS3ConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPCConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsEssentialConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsActorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPlayerMovingIntoNewSpaceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                            float &afReturnValue);
    static bool GetTimeDeadConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLastPlayerActionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPlayerActionActiveConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetTalkingActivatorActorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetHitLocationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPC1stPersonConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsCameraUnderWaterConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCauseofDeathConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsLimbGoneConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetKillingBlowLimbConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetKillerConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetKillerObjectConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFactionCombatReactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetIsMovingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsTurningConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool ExistsConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool DoesNotExistConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetGroupMemberCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetGroupTargetCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPlantedExplosiveConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsObjectTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFactionRelationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsLastPlayedIdleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasPerkConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool SetConsoleOutputFileFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                             ScriptLocals *, float &, unsigned int &);
    static bool GetPlayerTeammateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPlayerTeammateCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActorCrimePlayerEnemyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetAggroRadiusViolatedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsCarryableConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetConcussedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsGreetingPlayerConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLastHitCriticalConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsCombatTargetConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVATSRightAreaFreeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVATSLeftAreaFreeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVATSBackRightAreaFreeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetVATSBackLeftAreaFreeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetVATSBackAreaFreeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVATSFrontAreaFreeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVATSRightMinusLeftAreaFreeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                               float &afReturnValue);
    static bool GetVATSRightTargetVisibleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetVATSLeftTargetVisibleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetVATSBackTargetVisibleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetVATSBackRightTargetVisibleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                               float &afReturnValue);
    static bool GetVATSBackLeftTargetVisibleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                              float &afReturnValue);
    static bool GetVATSFrontTargetVisibleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetVATSTargetLimbVisibleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetXPForNextLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIgnoreCrimeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsGoreDisabledConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActorsInHighConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFullyEnabledActorsInHighConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                             float &afReturnValue);
    static bool GetActorStaggerDirectionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetActorStaggerMagnitudeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool WornCoversBipedSlotConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInventoryValueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasMagicEffectKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsCommandedActorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool WornHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasRefTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool LocationHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool LocationHasRefTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCurrentLocationClearedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool IsInSameSpaceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool LocationAllowsResetConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInLocationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInCurrentLocationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInCurrentLocFormListConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetInCurrentLocAliasConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsAliasRefConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInAliasLocConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInSameLocAsRefConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInSameLocAsRefAliasConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInSameCurrLocAsRefConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInSameCurrLocAsRefAliasConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool LocAliasIsLocationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsLinkedToConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetKeywordDataForCurrentLocationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                                  float &afReturnValue);
    static bool GetKeywordDataForLocationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetKeywordDataForLocAliasConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool LocAliasHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsFurnitureEntryTypeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsFurnitureExitTypeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetHighestRelationshipRankConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                            float &afReturnValue);
    static bool GetLowestRelationshipRankConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool HasFamilyRelationshipAnyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool HasAssociationTypeAnyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetEventDataConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetEquippedItemTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetRelationshipRankConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetSceneActiveConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetSceneActionCompletedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetIsInSceneConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetRefTypeDeadCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetRefTypeAliveCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInContainerConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsLocationLoadedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsLocAliasLoadedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetLocationClearedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetLocAliasClearedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetLocAliasRefTypeDeadCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                             float &afReturnValue);
    static bool GetLocAliasRefTypeAliveCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                              float &afReturnValue);
    static bool InDialogueWithPlayerConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsPlayerInConversationConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsInDialogueCameraConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool UseLeftSideCameraConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsTryingEventCameraConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetMovementDirectionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsFlyingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFlyingStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsInjuredConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetIsCrashLandRequestConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetIsHastyLandRequestConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool HasAssociationTypeIdConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasFamilyRelationshipConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasParentRelationshipConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsWardStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCrimeGoldConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool CanPayCrimeGoldConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCrimeGoldViolentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCrimeGoldNonViolentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetFavorPointsConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetIsOwnedByConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsNullPackageDataConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetNumericPackageDataConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWithinPackageLocationConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool IsPlayerRadioOnConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPlayerRadioFrequencyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetMovementSpeedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPathingTargetOffsetConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPathingTargetAngleOffsetConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                             float &afReturnValue);
    static bool GetPathingTargetSpeedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPathingTargetSpeedAngleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                            float &afReturnValue);
    static bool GetPathingCurrentSpeedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPathingCurrentSpeedAngleConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                             float &afReturnValue);
    static bool GetPlayerActionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsDualCastingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &arReturnValue);
    static bool EffectWasDualCastConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &arReturnValue);
    static bool GetIsCrimeFactionConditionFunction(ConditionCheckParams &arData, void *apFaction, void *apParam2, float &afReturnValue);
    static bool GetDaysInJailConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsCastingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &arReturnValue);
    static bool IsInFavorStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &arReturnValue);
    static bool HasTwoHandedWeaponEquippedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetFavorPointsToSpendConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetLastBumpDirectionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInfamyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &arReturnValue);
    static bool GetViolentInfamyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &arReturnValue);
    static bool GetNonViolentInfamyConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &arReturnValue);
    static bool GetInSharedCrimeFactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &arReturnValue);
    static bool GetBribeSuccessConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIntimidateSuccessConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetArrestedStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetArrestingActorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsSmallBumpConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsRotatingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCombatStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsAttackingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPowerAttackingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsMeleeAttackingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsLastHostileActorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool ShouldAttackKillConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetGraphVariableIntConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetGraphVariableFloatConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasLinkedRefConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActivationHeightConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool Magic_SpellHasCastingPerkConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool EPMagic_SpellHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool EPMagic_SpellHasSkillConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool EPAlchemy_GetMakingPoisonConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool EPAlchemy_GetEffectHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                               float &afReturnValue);
    static bool EPIsDamageTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsFleeingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetStolenItemValueNoCrimeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetStolenItemValueCrimeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool IsAttackTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsWarningAboutConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetIsWeaponOutConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasSpellConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool PlayerKnowsConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsScenePackageRunningConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsCloserToAThanBConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool LevelMinusPCLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &aReturnValue);
    static bool IsStaggeredConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsRecoilingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPathingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsProtectedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasBoundWeaponEquippedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool HasScopeWeaponEquippedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetAllowWorldInteractionsConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetCombatTargetHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetCombatGroupMemberCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool IsInFriendStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsBribedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsIntimidatedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPlayerInRegionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsIgnoringCombatConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLightLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsUndeadConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetRealHoursPassedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsUnlockedDoorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPoisonConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPlayerDialogueInPutConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPlayerWalkawayConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActorStanceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActorGunStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetVoiceLineLengthConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActorActivatedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool ObjectTemplateItemHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                              float &afReturnValue);
    static bool ObjectTemplateItemCheckNameConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                             float &afReturnValue);
    static bool ObjectTemplateItemGetLevelConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                            float &afReturnValue);
    static bool GetMovementIdleMatchesConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActionDataConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActionDataIntConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActionDataShortConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActionDataByteConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetActionDataFlagConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetModdedItemHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetLastCrippledActorValueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetAngryWithPlayerConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCommandDistanceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCommandLocationDistanceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                            float &afReturnValue);
    static bool GetTypeofCommandPerformConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetSpeechChallengeSuccessConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool GetInIronSightsConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetLoadedAmmoCountConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetInfoChallengeSuccessConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool HasValidRumorTopicConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWeaponEquipIndexConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsOverEncumberedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetSceneActionPercentConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool HasSharedPowerGridConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPackageRequestingBlockedIdlesConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                                 float &afReturnValue);
    static bool IsMyDialogueTargetPlayerConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool IsMyDialogueTargetActorConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetDialogueTargetDistanceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool IsSeatOccupiedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsPlayerRidingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetPlayerVisualDetectionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetPlayerAudioDetectionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool GetCombatVisualDetectionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                          float &afReturnValue);
    static bool GetCombatAudioDetectionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                         float &afReturnValue);
    static bool WouldBeStealingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool WouldRefuseCommandConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetNoteTypeConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool LocationHasPlayerOwnedWorkshopConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                                float &afReturnValue);
    static bool IsStartingActionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsMidActionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetWorkshopResourceDamageConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                                           float &afReturnValue);
    static bool IsWeaponChargeAttackConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsInWorkshopModeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsWeaponChargingHoldAttackConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsEncounterAbovePlayerLevelFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsPoweredConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetTransmitterDistanceConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool GetCameraPlaybackTimeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsInWaterConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsUnderWaterConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool HasKeyConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsPlayerListeningConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool PathingRequestedFastTurnFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool EPIsCalculatingBaseDamageConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetReanimatingConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool IsInRobotWorkbenchConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool DeprecatedConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
    static bool ForceFileCacheFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool DumpNiUpdatesFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool SinFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool CosFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool TanFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool SqrtFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset);
    static bool LogFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool AbsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool AutoDisplayObjectives(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool KillQuestUpdates(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool IsImageSpaceActiveFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool HasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool AddKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool HasMagicEffectKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsCommandedActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool WornHasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool HasRefTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool LocationHasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool LocationHasRefTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool IsInSameSpaceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool LocationAllowsResetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetInLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetInCurrentLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetInCurrentLocFormListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetInCurrentLocAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetIsAliasRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetInAliasLocFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool IsInSameLocAsRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool IsInSameLocAsRefAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsInSameCurrLocAsRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool IsInSameCurrLocAsRefAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool LocAliasIsLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool IsLinkedToFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool GetKeywordDataForCurrentLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                         TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                         ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetKeywordDataForLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetKeywordDataForLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetKeywordDataForLocAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool SetKeywordDataForLocAliasFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool LocAliasHasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool IsFurnitureEntryTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool IsFurnitureExitTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool GetHighestRelationshipRankFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetLowestRelationshipRankFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool HasFamilyRelationshipAnyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool HasAssociationTypeAnyFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetAliasedRefFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool GetEventDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool PrecomputedLOSGenerationFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                                 ScriptLocals *, float &, unsigned int &);
    static bool PrecomputedLOSDebugFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                            ScriptLocals *, float &, unsigned int &);
    static bool GenerateCoverEdgesFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool GenerateCoverDebugFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *,
                                           ScriptLocals *, float &, unsigned int &);
    static bool SetPathSprinting(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool ToggleMotionDriven(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &);
    static bool ToggleControlsDriven(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                     float &, unsigned int &);
    static bool GetMovementDirectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetIsNullPackageDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetNumericPackageDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetWithinPackageLocationFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool AddFormToFormListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool RevertFormListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool AddFormToLeveledListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool RevertLeveledListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetIsWarningAboutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool GetIsWeaponOutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool HasSpellFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset);
    static bool IsStaggeredFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool IsRecoilingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool IsPathingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool HasBoundWeaponEquippedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset);
    static bool HasScopeWeaponEquippedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &arReturnValue, unsigned int &arOffset);
    static bool GetAllowWorldInteractions(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &arOffset);
    static bool GetCombatTargetHasKeywordFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool GetCombatGroupMemberCountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool IsIgnoringCombatFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool GetLightLevelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool SavePCFaceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool IsolateRenderingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool ToggleWaterCurrentGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ExportInventoryItemInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool StartPapyrusScriptProfile(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool StopPapyrusScriptProfile(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset);
    static bool StartPapyrusFormProfile(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool StopPapyrusFormProfile(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool StartPapyrusStackRootProfile(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &aReturnValue, unsigned int &aOffset);
    static bool StopPapyrusStackRootProfile(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                            unsigned int &aOffset);
    static bool TogglePapyrusGlobalProfiler(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
    static bool ReloadPapyrusScript(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleCollisionMesh(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool ToggleHavokStepOverlay(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ClearAchievement(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                 float &, unsigned int &);
    static bool ForceGameReset(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ForceCloseFiles(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool HotLoadPlugin(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool GenerateBendableSpline(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SetCurrentWeaponModifier(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                         float &, unsigned int &);
    static bool TestAimFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
    static bool PushCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool MoveToEditorCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool MoveToEditorSelectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                              ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool DumpConditionFunctions(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool ReloadAnimationGraphs(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                      float &, unsigned int &);
    static bool ForceDetectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool RefreshGlobalTextureFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                             float &afReturnValue, unsigned int &auiOffset);
    static bool GetReanimatingFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                       float &, unsigned int &);
    static bool ToggleRainOcclusion(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool SetGpuMemoryPriority(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                     unsigned int &aOffset);
    static bool ToggleRainSplashes(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool CaptureMessage(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static bool ToggleTrijuice(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                               unsigned int &aOffset);
    static bool SetPresentThreshold(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                    unsigned int &aOffset);
    static bool SetPresentInterval(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                   unsigned int &aOffset);
    static bool BNetLoginFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool BNetLoginSSOFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool BNetLogoutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool IsLoggedInFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool BNetCreateAccountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool BNetLinkAccountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool BNetUnlinkAccountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool RequestOTPFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool VerifyOTPFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool GetLegalDocsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool AcceptLegalDocFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool SubscribeUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool UnsubscribeUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset);
    static bool GetSubscribedListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset);
    static bool FollowUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool UnfollowUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool GetFollowedListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool GetUGCDetailsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset);
    static bool DownloadUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool UpdateGodraySettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool UpdateFlexSettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool UpdateHBAOSettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset);
    static bool ToggleStaticObjectTessellation(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
    static bool ExportWorkshopPowerGrid(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool EnterWorkshopMode(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ToggleVBlankOptim(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset);
    static bool ProcessValidDismemberments(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                           unsigned int &auiOffset);
    static bool ToggleSegmentVisibility(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset);
    static bool SetAmbientParticlesEnabled(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                           unsigned int &aOffset);
    static bool SetESRAMSetup(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset);
    static bool ToggleESRAM(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset);
    static bool CallStackTraceDepth(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset);
    static bool MatlockCapture(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset);
    static void AddPendingDisabledReference(TESObjectREFR *, bool);
    static void AddPendingEnabledReference(TESObjectREFR *apRef);
    static bool IsPendingEnabledReference(TESObjectREFR *apRef);
    static bool IsPendingDisabledReference(TESObjectREFR *apRef);
    static bool IsPendingFadeDisabledReference(TESObjectREFR *apRef);
    static void RemoveDelayedScriptActionReference(TESObjectREFR *);
    static void RunDelayedScriptActionsOnReferences();
    static void SetProcessScripts(bool);
    static bool GetProcessScripts();
    static void ClearAllProfilerTimers();
    void ClearProfilerTimer() { fProfilerTimer = 0.0f; }
    void AddProfilerTime(float afAddProfilerTime) { fProfilerTimer += afAddProfilerTime; }
    float GetProfilerTimer();
    static void DisplayDebugText(int, int *, int *);
    float GetQuestScriptGetSecondsBuffer() { return fQuestScriptGetSecondsBuffer; }
    static void ClearCachedValues();
    static void SetCrimeVictim(TESForm *apform) { pCrimeVictim = apform; }
    static void ClearButtonPressed() {
        m_cButtonValue = 255;
        m_iButtonOwner = 0;
    }
    static void ClearOptimizations();
    static void ClearOptimizationsForVar(ScriptLocals *, unsigned int);
    static const TESQuest *SetScopeQuest(const TESQuest *apQuest) {
        const TESQuest *poldquest = pScopeQuest;
        pScopeQuest = apQuest;
        return poldquest;
    }
    static const BGSStoryEvent *SetScopeEvent(const BGSStoryEvent *apEvent) {
        const BGSStoryEvent *poldEvent = pScopeEvent;
        pScopeEvent = apEvent;
        return poldEvent;
    }
    static Actor *SetScopeActor(Actor *apActor) {
        Actor *pprevActor = pScopeActor;
        pScopeActor = apActor;
        return pprevActor;
    }
    static TESObjectREFR *SetScopeRef(TESObjectREFR *apRef) {
        TESObjectREFR *pprevRef = pScopeRef;
        pScopeRef = apRef;
        return pprevRef;
    }
    static TESObjectREFR *QScopeRef() { return pScopeRef; }
    static const BGSPackageDataList *SetScopePackageDataList(const BGSPackageDataList *apPackDataList) {
        const BGSPackageDataList *ppackDataList = pScopePackageDataList;
        pScopePackageDataList = apPackDataList;
        return ppackDataList;
    }
protected:
    void ClearLocalVariableRefObjects();
    void ClearAllReferenceObjects();
    void ClearVariableList();
private:
    Script &operator=(const Script &);
    static __declspec(thread) TESForm *pCrimeVictim;
    static BSCriticalSection ScriptRefListCrit;
    static BSSimpleList<TESObjectREFR *> ReferencesToEnable;
    static BSSimpleList<TESObjectREFR *> ReferencesToDisable;
    static BSSimpleList<TESObjectREFR *> ReferencesToDelete;
    static BSSimpleList<TESObjectREFR *> ReferencesToFadeDisable;
    static __declspec(thread) bool m_bSystemOutput;
    static char m_cButtonValue;
    static unsigned int m_iButtonOwner;
    static Script *pLastRefSearchScript;
    static ScriptLocals *pLastScriptLocals;
    static unsigned int iLastRefSearchIndex;
    static SCRIPT_REFERENCED_OBJECT *pLastRefObject;
    static __declspec(thread) const TESQuest *pScopeQuest;
    static __declspec(thread) const BGSStoryEvent *pScopeEvent;
    static __declspec(thread) Actor *pScopeActor;
    static __declspec(thread) TESObjectREFR *pScopeRef;
    static __declspec(thread) const BGSPackageDataList *pScopePackageDataList;
    SCRIPT_HEADER m_header;
    char *m_text;
    char *m_data;
    float fProfilerTimer;
    float fQuestScriptDelay;
    float fQuestScriptGetSecondsBuffer;
    TESQuest *pParentQuest;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> listRefObjects;
    BSSimpleList<ScriptVariable *> listVariables;
#ifdef BETAVERSION
public:
    static void ValidateScriptSharedData();
#endif
};
