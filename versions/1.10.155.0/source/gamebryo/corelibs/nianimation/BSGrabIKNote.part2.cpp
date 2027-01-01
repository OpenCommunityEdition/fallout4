#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include "NiExtraData.h"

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
