#include "f4_common.h"
#include "BSTArray.h"
#include <cstdlib>
#include <new>

// @f4 0x1401e6b10
// ActorUtils::GetBodyPart3D   tesactorutils.cpp:39
namespace f4m_1401e6b20 {
class BSFixedString  // src: RTTI
{
public:
	~BSFixedString();

	BSFixedString* BSFixedString_ctor();  // construct empty
	BSFixedString& BSFixedString_op_assign(const BSFixedString& a_rhs);  // assign
	uint32_t BSFixedString_QLength() const;  // length

	const char* data;  // 00
};

struct NameEntry
{
	BSFixedString name;       // 00
	BSFixedString shortName;  // 08
};

struct NameTable
{
	NameEntry* BGSBodyPartData_GetBodyPart(int32_t a_index);
};

struct SceneRoot
{
	void* BSUtilities_GetObjectByName(const BSFixedString& a_name, bool a_recursive, bool a_exact);
};

void* ActorUtils_GetBodyPart3D(NameTable* a_table, SceneRoot* a_root, const int32_t* a_index, bool a_short)
{
	void* result = 0;
	if (*a_index < 0x1A) {
		BSFixedString name;
		name.BSFixedString_ctor();
		if (a_table) {
			NameEntry* entry = a_table->BGSBodyPartData_GetBodyPart(*a_index);
			if (entry)
				name.BSFixedString_op_assign(a_short ? entry->shortName : entry->name);
		}
		if (name.BSFixedString_QLength())
			result = a_root->BSUtilities_GetObjectByName(name, true, true);
	}
	return result;
}
}   // namespace f4m_1401e6b20

// @f4 0x1401e6f60
// TESRace::GetEquipSlotNode   tesrace.h:704
namespace f4m_1401e6f70 {
class BSFixedString
{
public:
    explicit BSFixedString(const char* text);

private:
    const void* entry;
};

class BGSEquipSlot;

struct EquipSlotData
{
    BGSEquipSlot* slot;
    BSFixedString node;
};

class BGSEquipIndex
{
public:
    unsigned int GetIndex() const { return index; }

private:
    unsigned int index;
};

struct EquipSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

class TESRace
{
public:
    const BSFixedString& GetEquipSlotNode(BGSEquipIndex equipIndex) const;

private:
    unsigned char precedingRaceData[0x5d8];
    EquipSlotArray equipSlots;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern "C" void QEmptyString_2_destroy_empty();

// src: PC_PDB_2019 0x1401e6f70
const BSFixedString& TESRace::GetEquipSlotNode(BGSEquipIndex equipIndex) const
{
    const unsigned int index = equipIndex.GetIndex();
    if (index < equipSlots.size)
        return static_cast<const EquipSlotData*>(equipSlots.data)[index].node;

    const unsigned int initialized = DAT_1458d4178;
    if (!(initialized & 1))
    {
        DAT_1458d4178 = initialized | 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        std::atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_1401e6f70
