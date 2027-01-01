#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscrapfunction.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class ActiveEffect;
class Actor;
class ActorKnowledge;
class BGSRefAlias;
class BSFadeNode;
class BSFixedString;
class BSGUIOverlay;
class IAnimationGraphManagerHolder;
class NiAVObject;
class NiBinaryStream;
class QuestTargetArray;
class TESForm;
class TESQuest;
template <class T, class U> class BSPointerHandle;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
template <int T> class BSStaticStringT;
namespace BSScript { class IVirtualMachine; class Object; class ObjectTypeInfo; class PropertyGroupInfo; }

namespace {

class PrintPapyrusObjectsToConsole {
public:
    PrintPapyrusObjectsToConsole(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
    bool QPrintedObjects() const;
    BSContainer::ForEachResult operator()(BSScript::Object *);
private:
    bool PrintPapyrusPropertyGroupToConsole(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> &, BSScrapArray<BSFixedString> &) const;
    bool PrintPapyrusVariableToConsole(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, unsigned int, const BSFixedString &) const;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm;
    bool bPrintedObj;
};

class PrintPapyrusObjectsOnAliasToConsole : public TESObjectREFRDef::IAliasFunctor {
    PrintPapyrusObjectsOnAliasToConsole(const PrintPapyrusObjectsOnAliasToConsole &);
public:
    PrintPapyrusObjectsOnAliasToConsole(const BSTSmartPointer<BSScript::IVirtualMachine> &aspVM, const char *aPapyrusVarAndScriptName);
    template <class T>
    PrintPapyrusObjectsOnAliasToConsole(const BSTSmartPointer<BSScript::IVirtualMachine> &aspVM, const char *aPapyrusVarAndScriptName,
                                        T &aCallerHeader);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    PrintPapyrusObjectsOnAliasToConsole &operator=(const PrintPapyrusObjectsOnAliasToConsole &);
    BSTThreadScrapFunction<void __cdecl(void)> CallerHeader;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
    const char *PapyrusVarAndScriptName;
};

class PrintPapyrusObjectsOnMagicEffectToConsole {
    PrintPapyrusObjectsOnMagicEffectToConsole(const PrintPapyrusObjectsOnMagicEffectToConsole &);
public:
    PrintPapyrusObjectsOnMagicEffectToConsole(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &, const char *);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
private:
    PrintPapyrusObjectsOnMagicEffectToConsole &operator=(const PrintPapyrusObjectsOnMagicEffectToConsole &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm;
    const char *sPapyrusVarAndScriptName;
};

class OutputInfoStream : public NiBinaryStream {
    virtual unsigned __int64 DoRead(void *, unsigned __int64);
public:
    const char *PrefixName(const char *);
    OutputInfoStream(const char *);
    virtual ~OutputInfoStream();
    virtual operator bool() const;
    virtual void Seek(__int64);
private:
    virtual unsigned __int64 DoWrite(const void *, unsigned __int64);
    void FlushBuffer();
    char cBuffer[512];
    BSSystemFile File;
    unsigned int uiPos;
};

class SetPapyrusVarFunctor {
public:
    SetPapyrusVarFunctor(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &, char *, const char *);
    BSContainer::ForEachResult operator()(BSScript::Object *) const;
private:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm;
    BSFixedString strVar;
    const char *pValue;
};

}

struct ClearDetectionStateFunctor {
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge> &);
};

struct ClearDetectionStatesFunctor {
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
};

namespace {

struct ShowGlobalHelp {
    ShowGlobalHelp(char *);
    BSContainer::ForEachResult operator()(TESForm *);
    char *pHelpSearchString;
};

struct OutputFaceGenModelsToFile {
private:
    OutputFaceGenModelsToFile(const OutputFaceGenModelsToFile &);
    OutputFaceGenModelsToFile();
public:
    OutputFaceGenModelsToFile(NiBinaryStream *);
    BSContainer::ForEachResult operator()(const BSFixedString &, const NiPointer<BSFaceGenModelMap::Entry> &);
private:
    OutputFaceGenModelsToFile &operator=(const OutputFaceGenModelsToFile &);
public:
    char cOutputBuffer[520];
    NiBinaryStream *pFile;
};

class ShowQuestTargetsFunctor {
public:
    BSContainer::ForEachResult operator()(TESQuest *const &, QuestTargetArray *);
};

struct AddSpellFunctor {
    AddSpellFunctor();
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned int uiCount;
};

struct OverlayDisplayFunctor {
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> &);
};

}

class FadeNodeIntegrityChecker {
public:
    FadeNodeIntegrityChecker(BSFadeNode *apFadeNode);
    BSFadeNode *QFadeNode();
    unsigned int QCount();
    bool FadeNodeEQ(const BSFadeNode *apFadeNode);
    void ClearFadeNode(BSFadeNode *apFadeNode);
    bool SetFadeNode(BSFadeNode *apFadeNode);
    void Recurse(NiAVObject *apObject);
protected:
    BSFadeNode *pFadeNode;
    unsigned int uiCount;
};

namespace {

class ForceReloadLoadingTask : public IAnimationGraphManagerLoadingTask {
public:
    ForceReloadLoadingTask(const BSScrapArray<BSStaticStringT<260> > &, Actor &);
    Actor &QHeldActor() const;
private:
    virtual IAnimationGraphManagerHolder &GetGraphManagerToLoad();
    virtual void ReportTaskFinished();
    Actor &rActor;
};

}
