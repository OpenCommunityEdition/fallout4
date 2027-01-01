#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1401e1fc0
// NiFormArray::InsertFormAt   niformarray.cpp:18
namespace f4m_1401e1fd0 {
class TESForm;

// Allocation policy of a Gamebryo array using malloc/free.  src: PC_PDB_2019 (class name)
template <class T>
class NiTMallocInterface
{
};

// Gamebryo growable array with a 32-bit size.  src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    // src: PC_PDB_2019 0x1401e2210
    void Compact();
    // src: PC_PDB_2019 0x1401e2400
    void SetSize(unsigned int maxSize);

    void SetAt(unsigned int index, const T& element)
    {
        if (index >= m_uiSize) {
            m_uiSize = index + 1;
            if (element != T(0)) {
                m_uiESize++;
            }
        } else {
            if (element != T(0)) {
                if (m_pBase[index] == T(0)) {
                    m_uiESize++;
                }
            } else {
                if (m_pBase[index] != T(0)) {
                    m_uiESize--;
                }
            }
        }
        m_pBase[index] = element;
    }

    unsigned int SetAtGrow(unsigned int index, const T& element)
    {
        if (index >= m_uiMaxSize) {
            SetSize(index + m_uiGrowBy);
        }
        SetAt(index, element);
        return index;
    }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// Array of forms kept by the engine's form lists.  src: PC_PDB_2019 (class name)
class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >
{
public:
    void InsertFormAt(unsigned int index, TESForm* form);
};

// Inserts a form at the index, shifting the following forms up; past the end it grows the array instead.
// src: PC_PDB_2019 0x1401e1fd0
void NiFormArray::InsertFormAt(unsigned int index, TESForm* form)
{
    Compact();
    if (index > m_uiSize) {
        SetAtGrow(index, form);
    } else {
        unsigned int newSize = m_uiSize + 1;
        if (m_uiMaxSize < newSize) {
            SetSize(newSize + m_uiGrowBy);
        }
        memmove(&m_pBase[index + 1], &m_pBase[index], (m_uiSize - index) * sizeof(TESForm*));
        m_uiSize++;
        m_uiESize = m_uiSize;
        m_pBase[index] = form;
    }
}
}   // namespace f4m_1401e1fd0

// @f4 0x1401e20e0
// NiFormArray::InsertArrayAt   niformarray.cpp:49
namespace f4m_1401e20f0 {
// src: PC_PDB_2019 0x1401e20f0
// NiFormArray::InsertArrayAt

extern "C" __declspec(dllimport) void* __stdcall memmove(void* destination, const void* source, size_t count);

class TESForm;

template <class T>
class NiTMallocInterface {
};

template <class T, class Allocator>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;

    void Compact();
    void SetSize(unsigned int uiMaxSize);
};

class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> > {
public:
    void InsertArrayAt(unsigned int aiIndex, NiFormArray* apArray);
};

void NiFormArray::InsertArrayAt(unsigned int aiIndex, NiFormArray* apArray)
{
    Compact();
    apArray->Compact();
    unsigned int uiNewSize = m_uiSize + apArray->m_uiSize;
    if (m_uiMaxSize < uiNewSize)
        SetSize(m_uiGrowBy + uiNewSize);
    memmove(m_pBase + (aiIndex + apArray->m_uiSize), m_pBase + aiIndex, (size_t)(m_uiSize - aiIndex) * sizeof(TESForm*));
    m_uiSize += apArray->m_uiSize;
    m_uiESize = m_uiSize;
    memcpy(m_pBase + aiIndex, apArray->m_pBase, (size_t)apArray->m_uiSize * sizeof(TESForm*));
}
}   // namespace f4m_1401e20f0

// @f4 0x1401e2190
// NiFormArray::GetIndexForForm   niformarray.cpp:73
namespace f4m_1401e21a0 {
class TESForm;

// A list of forms.  src: modding community (Buffout 4 PDB)
class NiFormArray {
public:
    int32_t GetIndexForForm(TESForm* form);

    void* vtable;  // src: reasoned
    TESForm** forms;  // src: reasoned
    uint32_t capacity;  // src: reasoned
    uint32_t count;  // src: reasoned
};

// The form's index, or -1.  src: modding community (Buffout 4 PDB, name); body src: reasoned
int32_t NiFormArray::GetIndexForForm(TESForm* form)
{
    if (form && count) {
        for (uint32_t i = 0; i < count; ++i) {
            if (forms[i] == form) {
                return i;
            }
        }
    }
    return -1;
}
}   // namespace f4m_1401e21a0

// @f4 0x1401e21d0
// NiFormArray::GetFormAt   niformarray.cpp:101
namespace f4m_1401e21e0 {
struct Array
{
    uint8_t unknown000[8];
    uint64_t* items;
    uint32_t unknown010;
    uint32_t count;
};

uint64_t NiFormArray_GetFormAt(Array* array, uint32_t index)
{
    if (index < array->count)
        return array->items[index];
    return 0;
}
}   // namespace f4m_1401e21e0
