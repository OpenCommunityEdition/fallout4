#pragma once

inline hkTaskGraph::TaskId hkTaskGraph::addTask(hkTask *task, int multiplicity) {
    const TaskId taskId(m_tasks.getSize());
    TaskInfo &info = m_tasks.expandOne();
    info.m_task = task;
    info.m_multiplicity = multiplicity;
    return taskId;
}

inline hkTaskGraph::TaskId hkTaskGraph::addTaskAndDontIncrementReference(hkTask *task, int multiplicity) {
    const TaskId taskId(m_tasks.getSize());
    TaskInfo &info = m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = multiplicity;
    return taskId;
}

inline void hkTaskGraph::addDependency(TaskId parentId, TaskId childId) {
    Dependency &dependency = m_dependencies.expandOne();
    dependency.m_parentId = parentId;
    dependency.m_childId = childId;
}

inline void hkTaskGraph::clear() {
    m_tasks.clear();
    m_dependencies.clear();
}

inline void hkTaskGraph::reserve(int numTasks, int numDependencies) {
    m_tasks.reserve(numTasks);
    m_dependencies.reserve(numDependencies);
}
