#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x140658ee0
// Stars::~Stars   stars.cpp:62
namespace f4m_140658ef0 {
class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            if (m_pObject)
            {
                T* pOld = m_pObject;
                m_pObject = apObject;
                pOld->DecRefCount();
            }
            else
            {
                m_pObject = apObject;
            }
        }
        return *this;
    }

    T* m_pObject;
};

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
            unsigned int uiFlags;
        };
    };

    template <class T, class Args>
    class Entry
    {
    public:
        unsigned char pad00[0x18];
        T Result;
    };

    template <class EntryT>
    class EntryQueue
    {
    public:
        unsigned char pad00[24];
        void Push(EntryT* apEntry);
    };

    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;

        void Release();
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

        struct QueueRing
        {
            EntryQueue<ModelEntry> aQueues[512];
            unsigned int uiQueueIndex;

            void PushPrev(ModelEntry* apEntry)
            {
                unsigned int uiPrev = uiQueueIndex;
                for (int i = 0; i < 1; ++i) // Q14: match MSVC ring-index add 0x1ff codegen without stack spill
                    uiPrev += 511;
                aQueues[uiPrev & 511].Push(apEntry);
            }
        };

        unsigned char pad00[0x88700];
        QueueRing ring;

        void QueueRelease(ModelEntry* apEntry)
        {
            ring.PushPrev(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef ModelEntryDB::ModelEntry ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

extern ModelEntryDB* DAT_1458cd0a0;
extern ModelHandle DAT_1459dba38;

template <>
inline void BSResource::RHandleType<ModelEntry, ModelEntryDB>::Release()
{
    ModelEntry* p = pEntry;
    if (p)
    {
        pEntry = 0;
        ModelEntryDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(p)))
            pDB->QueueRelease(p);
    }
}

class SkyObject
{
public:
    virtual ~SkyObject();
    NiPointer<NiNode> spRoot;
};

class Stars : public SkyObject
{
public:
    virtual ~Stars();
    NiPointer<NiNode> spStars;
    float fAlpha;
};

// src: PC_PDB_2019 0x140658ef0
Stars::~Stars()
{
    spStars = 0;
    DAT_1459dba38.Release();
}
}   // namespace f4m_140658ef0

// @f4 0x1429db910
// `dynamic initializer for 'fStarsRotateDays''   stars.cpp:41
namespace f4m_1429db920 {
// src: PC_PDB_2019 0x1429db920: fStarsRotateDays. One definition, two functions: its dynamic initializer 0x1429db920 and its atexit
// destructor 0x142b715d0.
SettingT<GameSettingCollection> fStarsRotateDays("fStarsRotateDays", 4.0f);
}   // namespace f4m_1429db920

// @f4 0x1429db980
// `dynamic initializer for 'fStarsRotateXAxis''   stars.cpp:42
namespace f4m_1429db990 {
// src: PC_PDB_2019 0x1429db990: fStarsRotateXAxis. One definition, two functions: its dynamic initializer 0x1429db990 and its atexit
// destructor 0x142b71610.
SettingT<GameSettingCollection> fStarsRotateXAxis("fStarsRotateXAxis", 0.0f);
}   // namespace f4m_1429db990

// @f4 0x1429db9f0
// `dynamic initializer for 'fStarsRotateYAxis''   stars.cpp:43
namespace f4m_1429dba00 {
// src: PC_PDB_2019 0x1429dba00: fStarsRotateYAxis. One definition, two functions: its dynamic initializer 0x1429dba00 and its atexit
// destructor 0x142b71650.
SettingT<GameSettingCollection> fStarsRotateYAxis("fStarsRotateYAxis", 0.0f);
}   // namespace f4m_1429dba00

// @f4 0x1429dba60
// `dynamic initializer for 'fStarsRotateZAxis''   stars.cpp:44
namespace f4m_1429dba70 {
// src: PC_PDB_2019 0x1429dba70: fStarsRotateZAxis. One definition, two functions: its dynamic initializer 0x1429dba70 and its atexit
// destructor 0x142b71690.
SettingT<GameSettingCollection> fStarsRotateZAxis("fStarsRotateZAxis", 1.0f);
}   // namespace f4m_1429dba70

// @f4 0x142b715c0
// `dynamic atexit destructor for 'fStarsRotateDays''
namespace f4m_142b715d0 {
// src: PC_PDB_2019 0x1429db920: fStarsRotateDays. One definition, two functions: its dynamic initializer 0x1429db920 and its atexit
// destructor 0x142b715d0.
SettingT<GameSettingCollection> fStarsRotateDays("fStarsRotateDays", 4.0f);
}   // namespace f4m_142b715d0

// @f4 0x142b71600
// `dynamic atexit destructor for 'fStarsRotateXAxis''
namespace f4m_142b71610 {
// src: PC_PDB_2019 0x1429db990: fStarsRotateXAxis. One definition, two functions: its dynamic initializer 0x1429db990 and its atexit
// destructor 0x142b71610.
SettingT<GameSettingCollection> fStarsRotateXAxis("fStarsRotateXAxis", 0.0f);
}   // namespace f4m_142b71610

// @f4 0x142b71640
// `dynamic atexit destructor for 'fStarsRotateYAxis''
namespace f4m_142b71650 {
// src: PC_PDB_2019 0x1429dba00: fStarsRotateYAxis. One definition, two functions: its dynamic initializer 0x1429dba00 and its atexit
// destructor 0x142b71650.
SettingT<GameSettingCollection> fStarsRotateYAxis("fStarsRotateYAxis", 0.0f);
}   // namespace f4m_142b71650

// @f4 0x142b71680
// `dynamic atexit destructor for 'fStarsRotateZAxis''
namespace f4m_142b71690 {
// src: PC_PDB_2019 0x1429dba70: fStarsRotateZAxis. One definition, two functions: its dynamic initializer 0x1429dba70 and its atexit
// destructor 0x142b71690.
SettingT<GameSettingCollection> fStarsRotateZAxis("fStarsRotateZAxis", 1.0f);
}   // namespace f4m_142b71690
