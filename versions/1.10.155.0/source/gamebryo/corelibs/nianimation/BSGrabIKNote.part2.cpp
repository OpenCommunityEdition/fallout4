#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include "NiExtraData.h"

// @f4 0x141c48590
// BSGrabIKNote::CreateObject   bsgrabiknote.cpp:51
namespace f4m_141c485a0 {
extern unsigned int DAT_1438cce00, DAT_1458d4178;
extern char DAT_1438cc980[];
extern BSFixedString BSFurnitureMarkerNode_TagS, DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiObject { protected: NiObject(); public: virtual ~NiObject(); uint64_t refCount; };
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
extern __declspec(thread) unsigned int etMemContextS;
struct AllocationCategory {
    unsigned int previous;
    AllocationCategory(unsigned int category) : previous(etMemContextS) { etMemContextS = category; }
    ~AllocationCategory() { etMemContextS = previous; }
};
class BSAnimNote : public NiObject {
public:
    unsigned int eType;
    float time;
    BSAnimNote() : eType(1), time(0) {}
};
class BSGrabIKNote : public BSAnimNote {
public:
    unsigned int eArm;
    float fGain;
    unsigned int eState;
    BSGrabIKNote() : eArm(0), fGain(0), eState(0) {}
    virtual ~BSGrabIKNote();
    static NiObject* CreateObject();
};
// src: PC_PDB_2019 0x141c485a0
NiObject* BSGrabIKNote::CreateObject()
{
    AllocationCategory category(0x74);
    void* memory = MemoryManager::GetInstance()->Allocate(sizeof(BSGrabIKNote), 0, false);
    return memory ? new(memory) BSGrabIKNote : 0;
}
}   // namespace f4m_141c485a0

// @f4 0x141c48840
// BSGrabIKNote::ParseTextKey   bsgrabiknote.cpp:196
namespace f4m_141c48850 {
// src: PC_PDB_2019 NiTextKey, size 0x10: m_fTime at 0x0, m_kText at 0x8
class NiTextKey
{
public:
	float m_fTime;
	BSFixedString m_kText;
};

// src: PC_PDB_2019 NiString, size 0x8: m_kHandle at 0x0
class NiString
{
public:
	NiString(const char* pcStr);
	~NiString();
	bool ToFloat(float& f);

private:
	char* m_kHandle;
};

// src: PC_PDB_2019 BSAnimNote, size 0x18: eType at 0x10, fTime at 0x14
class BSAnimNote
{
public:
	virtual bool ParseTextKey(const NiTextKey* apTextKey);

protected:
	char pad_08[8];
	int eType;
	float fTime;
};

// src: PC_PDB_2019 BSGrabIKNote, size 0x28: eArm (GRABIK_ARM) at 0x18, fGain at 0x1c, eState (GRABIK_STATE) at 0x20
class BSGrabIKNote : public BSAnimNote
{
public:
	virtual bool ParseTextKey(const NiTextKey* apTextKey);

	int eArm;
	float fGain;
	int eState;
};

// src: PC_PDB_2019 0x141c48850
bool BSGrabIKNote::ParseTextKey(const NiTextKey* apTextKey)
{
	bool bret = BSAnimNote::ParseTextKey(apTextKey);
	const char* ptext = apTextKey->m_kText.QString();

	if (strncmp(ptext, "GrabIK", 6) == 0)
	{
		ptext += 6;
		if (*ptext == ' ' && (ptext[1] == 'R' || ptext[1] == 'L'))
		{
			eArm = (ptext[1] == 'R');
			bret = true;
		}
		ptext += 2;

		if (bret && *ptext == ' ')
		{
			++ptext;

			char gain[5];
			strncpy_s(gain, ptext, 4);
			{
				NiString gainStr(gain);
				if (!gainStr.ToFloat(fGain))
					bret = false;
				ptext += 4;
			}

			if (bret && *ptext == ' ')
			{
				++ptext;
				if (strncmp(ptext, "Start", 5) == 0)
					eState = 1;
				if (strncmp(ptext, "Stop", 4) == 0)
					eState = 2;
			}
		}
		else
		{
			bret = false;
		}
	}
	return bret;
}
}   // namespace f4m_141c48850
