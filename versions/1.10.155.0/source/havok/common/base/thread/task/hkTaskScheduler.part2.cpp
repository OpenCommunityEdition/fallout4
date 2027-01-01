#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1418e5470
// hkTaskScheduler::init   hktaskscheduler.cpp:16
namespace f4m_1418e5480 {
class hkTask;

// Havok 2014.1 hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray( int capacity )
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if( wasReallocated() != true )
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		T* m_localMemory;
		int m_initialCapacity;
};

// Havok 2014.1 hkTaskGraph.h
struct hkTaskGraph
{
	public:

		struct TaskIdDiscriminant {}; typedef hkHandle<hkUint16, 0xFFFF, TaskIdDiscriminant> TaskId;

		struct TaskInfo
		{
			hkRefPtr<hkTask> m_task;
			int m_multiplicity;
		};

		struct Dependency
		{
			TaskId m_parentId;
			TaskId m_childId;
		};

	public:

		__forceinline const hkArray<TaskInfo>& getTasks() const { return m_tasks; }
		__forceinline const hkArray<Dependency>& getDependencies() const { return m_dependencies; }

	protected:

		hkArray<TaskInfo> m_tasks;
		hkArray<Dependency> m_dependencies;
};

// Havok 2014.1 hkTaskScheduler.h
class hkTaskScheduler
{
	public:

		typedef hkTaskGraph::TaskId TaskId;
		typedef hkUint8 Multiplicity;

		enum ExecutionPolicy
		{
			EXECUTION_POLICY_DEFAULT,
			EXECUTION_POLICY_BREADTH_FIRST,
			EXECUTION_POLICY_DEPTH_FIRST,
		};

		void init(const hkTaskGraph* graph, ExecutionPolicy executionPolicy = EXECUTION_POLICY_DEFAULT);

	protected:

		struct TaskInfo
		{
			__forceinline void set(const hkTaskGraph::TaskInfo& taskInfo)
			{
				m_task = taskInfo.m_task;
				m_numUnfinishedParents = 0;
				m_numChildren = 0;
				m_reaminingMultiplicity = (Multiplicity) taskInfo.m_multiplicity;
			}

			hkTask* m_task;
			int m_firstChildIndex;
			TaskId::Type m_numUnfinishedParents;
			TaskId::Type m_numChildren;
			Multiplicity m_reaminingMultiplicity;
		};

		void reorderTasksForExecutionPolicy(ExecutionPolicy executionPolicy);

	protected:

		hkArray<TaskInfo> m_taskInfos;
		hkArray<TaskId> m_children;
		hkArray<TaskId> m_availableTasks;
		int m_nextTask;
		int m_numAvailableTasks;
		hkUint32 m_numUnfinishedTasks;
};

// Report strings of hkTaskScheduler.cpp, not in the shared map: the message text and the file name (HK_CURRENT_FILE).
extern "C" const char DAT_142dd3be0[];
extern "C" const char DAT_142dd3c10[];

// src: PC_PDB_2019 0x1418e5480
void hkTaskScheduler::init(const hkTaskGraph* graph, ExecutionPolicy executionPolicy)
{
	const hkArray<hkTaskGraph::TaskInfo>& tasks = graph->getTasks();
	const int numTasks = tasks.getSize();
	m_numUnfinishedTasks = numTasks;

	m_availableTasks.setSize(numTasks);
	m_nextTask = 0;
	m_numAvailableTasks = 0;

	m_taskInfos.setSize(numTasks);
	for (int i = 0; i < numTasks; ++i)
	{
		m_taskInfos[i].set(tasks[i]);
	}

	const hkArray<hkTaskGraph::Dependency>& dependencies = graph->getDependencies();
	const int numDependencies = dependencies.getSize();
	if (numDependencies)
	{
		const int bufferSize = ((((numTasks + 1) * sizeof(int)) + (16 - 1)) & (~(16 + 0 - 1)));
		hkLocalArray<int> childrenCounts(bufferSize / sizeof(int));
		childrenCounts.setSize(bufferSize / sizeof(int));
		hkString::memClear16(childrenCounts.begin(), bufferSize >> 4);

		for (int i = 0; i < numDependencies; ++i)
		{
			const hkTaskGraph::Dependency& dependency = dependencies[i];
			const int parentId = dependency.m_parentId.value();
			const TaskId childId = dependency.m_childId;
			childrenCounts[parentId + 1]++;
			m_taskInfos[childId.value()].m_numUnfinishedParents++;
		}

		for (int i = 0; i < numTasks; ++i)
		{
			TaskInfo& taskInfo = m_taskInfos[i];
			taskInfo.m_firstChildIndex = childrenCounts[i];
			taskInfo.m_numChildren = (TaskId::Type)childrenCounts[i + 1];
			childrenCounts[i + 1] += childrenCounts[i];
		}

		m_children.setSize(childrenCounts[numTasks]);
		for (int i = 0; i < numDependencies; ++i)
		{
			const hkTaskGraph::Dependency& dependency = dependencies[i];
			const int parentId = dependency.m_parentId.value();
			const TaskId childId = dependency.m_childId;
			m_children[childrenCounts[parentId]++] = childId;
		}
	}

	reorderTasksForExecutionPolicy(executionPolicy);

	for (int i = 0; i < numTasks; ++i)
	{
		if (m_taskInfos[i].m_numUnfinishedParents == 0)
		{
			if (m_numAvailableTasks < m_availableTasks.getSize())
			{
				m_availableTasks[m_numAvailableTasks++] = TaskId(i);
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << DAT_142dd3be0;
				if (hkError::messageError(0xd2303d5, assertBuf, DAT_142dd3c10, 85))
				{
					__debugbreak();
				}
			}
		}
	}
}
}   // namespace f4m_1418e5480

// @f4 0x1418e5d20
// hkTaskScheduler::reorderTasksForExecutionPolicy   hktaskscheduler.cpp:161
namespace f4m_1418e5d30 {
// Havok 2014.1 hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray( int capacity )
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if( wasReallocated() != true )
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		T* m_localMemory;
		int m_initialCapacity;
};

// Havok 2014.1 hkSort.h
namespace hkAlgorithm
{
	template< typename T, typename L >
	void __cdecl quickSortRecursive(T *pArr, int d, int h, L cmpLess);

	template<typename T, typename L>
	__forceinline void __cdecl quickSort(T *pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}
}

class hkTask;

// Havok 2014.1 hkTaskGraph.h
struct hkTaskGraph
{
	struct TaskIdDiscriminant {};
	typedef hkHandle<hkUint16, 0xFFFF, TaskIdDiscriminant> TaskId;
};

// Havok 2014.1 hkTaskScheduler.h
class hkTaskScheduler
{
	public:

		typedef hkTaskGraph::TaskId TaskId;
		typedef hkUint8 Multiplicity;

		enum ExecutionPolicy
		{
			EXECUTION_POLICY_DEFAULT,
			EXECUTION_POLICY_BREADTH_FIRST,
			EXECUTION_POLICY_DEPTH_FIRST,
		};

	protected:

		struct TaskInfo
		{
			hkTask* m_task;
			int m_firstChildIndex;
			TaskId::Type m_numUnfinishedParents;
			TaskId::Type m_numChildren;
			Multiplicity m_reaminingMultiplicity;
		};

	public:

		struct TaskDepth
		{
			static __forceinline bool __cdecl lessDepthFirst(const TaskDepth& a, const TaskDepth& b)
			{ return b.m_depth < a.m_depth; }
			static __forceinline bool __cdecl lessBreadthFirst(const TaskDepth& a, const TaskDepth& b)
			{ return a.m_depth < b.m_depth; }

			TaskId m_taskId;
			int m_depth;
		};

	protected:


		void calculateTaskDepths(hkArrayBase<TaskDepth>& taskDepths);
		void setDepthFirstExecOrderRec(
			TaskId taskId, int& newId, const hkArrayBase<int>& taskIdToDepthId, hkArrayBase<TaskDepth>& taskDepths,
			hkArrayBase<int>& remapTable);
		void reorderTasksForExecutionPolicy(ExecutionPolicy executionPolicy);
		void reshuffleTasks(hkArrayBase<int>& remapTable);

		hkArray<TaskInfo> m_taskInfos;
		hkArray<TaskId> m_children;
		hkArray<TaskId> m_availableTasks;
		int m_nextTask;
		int m_numAvailableTasks;
		hkUint32 m_numUnfinishedTasks;
};

// TaskDepth::lessDepthFirst and TaskDepth::lessBreadthFirst (inline SDK comparators, not in the shared map)
extern "C" bool __cdecl hkTaskScheduler_TaskDepth_lessDepthFirst(const hkTaskScheduler::TaskDepth& a, const hkTaskScheduler::TaskDepth& b);
extern "C" bool __cdecl hkTaskScheduler_TaskDepth_lessBreadthFirst(const hkTaskScheduler::TaskDepth& a, const hkTaskScheduler::TaskDepth& b);

// src: PC_PDB_2019 0x1418e5d30
void hkTaskScheduler::reorderTasksForExecutionPolicy(ExecutionPolicy executionPolicy)
{
	if (executionPolicy == EXECUTION_POLICY_DEFAULT)
	{
		return;
	}

	const int numTasks = m_taskInfos.getSize();

	hkLocalArray<TaskDepth> taskDepths(numTasks);
	taskDepths.setSize(numTasks);
	calculateTaskDepths(taskDepths);

	hkLocalArray<int> remapTable(numTasks);
	remapTable.setSize(numTasks, -1);

	if (executionPolicy == EXECUTION_POLICY_DEPTH_FIRST)
	{
		hkAlgorithm::quickSort(taskDepths.begin(), taskDepths.getSize(), hkTaskScheduler_TaskDepth_lessDepthFirst);

		hkLocalArray<int> taskIdToDepthId(numTasks);
		taskIdToDepthId.setSize(numTasks);
		const int numDepths = taskDepths.getSize();
		for (int i = 0; i < numDepths; ++i)
		{
			taskIdToDepthId[taskDepths[i].m_taskId.value()] = i;
		}

		int newId = 0;
		for (int i = 0; i < taskDepths.getSize(); ++i)
		{
			setDepthFirstExecOrderRec(taskDepths[i].m_taskId, newId, taskIdToDepthId, taskDepths, remapTable);
		}
	}
	else if (executionPolicy == EXECUTION_POLICY_BREADTH_FIRST)
	{
		hkAlgorithm::quickSort(taskDepths.begin(), taskDepths.getSize(), hkTaskScheduler_TaskDepth_lessBreadthFirst);

		for (int i = 0; i < m_taskInfos.getSize(); ++i)
		{
			remapTable[taskDepths[i].m_taskId.value()] = i;
		}
	}
	else
	{
		return;
	}

	reshuffleTasks(remapTable);
}
}   // namespace f4m_1418e5d30
