#pragma once
#include "bscore/memorydefs.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class QueuedChildren;
class QueuedFile;

class QueuedFile : public IOTask {
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    QueuedFile(const QueuedFile &);
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile * apParent, bool abPausable);
    virtual ~QueuedFile();
    unsigned int GetChildCount() const;
    bool GetAllChildrenFinished() const;
    bool QQueueing() const;
    void QueueMe();
    void CheckFinished();
    virtual void Run();
    virtual void Finish();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void Cancel(BS_TASK_STATE aePreviousState, void * apTaskOwner);
protected:
    void AddChild(QueuedFile * apChild);
    void BeginQueuing();
private:
    const QueuedFile & operator=(const QueuedFile &);
    void SetParent(QueuedFile * apParent);
    void NotifyChildFinished();
    unsigned int GetChildCountFinished() const;
protected:
    MEM_CONTEXT eContext;  // 0x40
    NiPointer<QueuedFile> spParent;  // 0x48
    QueuedChildren * pChildren;  // 0x50
private:
    volatile unsigned int uiState;  // 0x58
};

class QueuedNamedFile : public QueuedFile {
public:
    QueuedNamedFile(const char *, IO_TASK_PRIORITY, QueuedFile *);
    virtual ~QueuedNamedFile();
    const char * GetFileName() const;
    void SetFileName(const char * apFileName);
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
private:
    BSFixedString FileName;  // 0x60
};
