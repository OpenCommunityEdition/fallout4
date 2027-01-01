#include "f4_common.h"


// @f4 0x1425f59e0
// ?Push@Network@bnet@@UEAAXV?$UniquePtr@VJob@bnet@@@2@@Z
namespace f4m_1425f59f0 {
namespace bnet
{
    class Job;

    // Owning job pointer with its deleter function.
    struct JobPtr
    {
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;                  // 00
        void (*pDeleter)(Job*);     // 08
    };

    // src: RTTI (bnet::IDispenser<bnet::Job>)
    template <class T>
    class IDispenser
    {
    public:
        virtual void Dispense() = 0;
    };

    // src: RTTI (bnet::IHttpConnectionProvider)
    class IHttpConnectionProvider
    {
    public:
        virtual void Slot0() = 0;
    };

    // src: RTTI (bnet::IJobCollection): one virtual, adding a job
    class IJobCollection
    {
    public:
        virtual void AddJob(JobPtr aJob) = 0;
    };

    // The queue of pending jobs the network owns (virtual slot 3 takes a job).
    class JobQueue
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Push(JobPtr& arJob);
    };

    // src: RTTI (bnet::Network)
    class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection
    {
    public:
        virtual void Dispense();
        virtual void Slot0();
        virtual void AddJob(JobPtr aJob);

        char unk18[0x450 - 0x18];
        JobQueue PendingJobs;       // 450
    };

    // src: reasoned name (IJobCollection's only virtual: hands the job to the pending queue)
    void Network::AddJob(JobPtr aJob)
    {
        PendingJobs.Push(aJob);
    }
}
}   // namespace f4m_1425f59f0
