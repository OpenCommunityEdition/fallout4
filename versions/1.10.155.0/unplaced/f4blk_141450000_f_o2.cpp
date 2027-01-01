#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Setting.h"
#include <functional>
#include <string.h>


// 1.10.163: 0x14145fa30
namespace f4m_14145fa30 {
namespace BSScript
{
	class TypeInfo
	{
	public:
		enum RawType { kNone = 0, kBool = 5 };

		TypeInfo(RawType a_type) { data.complexType = 0; data.rawType = a_type; }
		RawType GetRawType() const throw();

		union Data
		{
			RawType rawType;
			uint64_t complexType;
		} data;
	};

	class Variable
	{
	public:
		Variable(const TypeInfo& a_type) : varType(a_type) { value.u = 0; }
		~Variable() { Cleanup(); }

		void SetBool(bool a_value)
		{
			if (varType.GetRawType() == TypeInfo::kBool)
				value.u = a_value;
		}

		Variable& operator=(Variable& a_rhs)
		{
			TypeInfo type = a_rhs.varType;
			a_rhs.varType = varType;
			varType = type;
			uint64_t v = a_rhs.value.u;
			a_rhs.value.u = value.u;
			value.u = v;
			return *this;
		}

		TypeInfo varType;
		union Value
		{
			bool b;
			uint64_t u;
		} value;

	private:
		void Cleanup() throw();
	};
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
	bool SetSize(uint32_t a_size) throw();

	uint64_t unk00;
	T* data;
	uint32_t capacity;
	uint32_t size;
};

struct AllocContext
{
	AllocContext(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

struct Source_14145fa30
{
	uint64_t unk00;
	uint8_t value;  // 08
};

struct Lambda_14145fa30
{
	Source_14145fa30& source;

	bool FUN_14145fa30(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& a_args) const;
};

// src: PC_PDB_2019 0x14145fa30
bool Lambda_14145fa30::FUN_14145fa30(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& a_args) const
{
	AllocContext context(0x12);
	a_args.SetSize(1);
	{
		uint8_t value = source.value;
		BSScript::Variable var((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
		var.SetBool(value != 0);
		a_args.data[0] = var;
	}
	context.Restore();
	return true;
}
}   // namespace f4m_14145fa30
