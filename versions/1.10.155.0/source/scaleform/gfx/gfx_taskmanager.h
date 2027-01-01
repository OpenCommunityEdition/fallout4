#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { class Task; }}

namespace Scaleform {

namespace GFx {

class Task : public Scaleform::RefCountBase<Scaleform::GFx::Task, 2> {
public:
    enum TaskType {
        Type_Computation = 0x10000,
        Type_IO = 0x20000,
        Type_Mask = 0xff0000,
    };
    enum TaskId {
        Id_Unknown = 0x10001,
        Id_MovieDecoding,
        Id_MovieDataLoad = 0x20001,
        Id_MovieImageLoad,
        Id_MovieBind,
    };
    enum TaskState {
        State_Idle,
        State_Pending,
        State_Running,
        State_Abandoned,
        State_Finished,
    };
    virtual void Execute() = 0;
    virtual void OnAbandon(bool) {}
    Task(Scaleform::GFx::Task::TaskId aeTaskId) : ThisTaskId(aeTaskId), CurrentState(State_Idle) {}
    virtual ~Task() {}
    Scaleform::GFx::Task::TaskId GetTaskId() const;
    Scaleform::GFx::Task::TaskType GetTaskType() const;
    Scaleform::GFx::Task::TaskState GetTaskState() const;
protected:
    Scaleform::GFx::Task::TaskId ThisTaskId;  // 0x10
    volatile Scaleform::GFx::Task::TaskState CurrentState;  // 0x14
};

class TaskManager : public Scaleform::GFx::State {
public:
    virtual bool AddTask(Scaleform::GFx::Task *) = 0;
    virtual bool AbandonTask(Scaleform::GFx::Task *) = 0;
    virtual void RequestShutdown() = 0;
    TaskManager();
    virtual ~TaskManager();
};

}  // namespace GFx

}  // namespace Scaleform
