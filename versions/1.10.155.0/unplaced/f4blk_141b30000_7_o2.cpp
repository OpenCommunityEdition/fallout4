#include "f4_common.h"
#include <stdlib.h>
#include <string>
#include <string.h>
#include <wchar.h>
#include <stddef.h>
#include <stdint.h>


// 1.10.163: 0x141b37210
namespace f4m_141b37210 {
typedef void (*Callback)(__int64);
extern __int64 DAT_142c17af8;
extern __int64 DAT_145b67280;
void FUN_141b37210(__int64, __int64);

void FUN_141b37210(__int64 value, __int64 obj)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    ptr = obj;
    ptr2 = obj;
    if (*(unsigned char*)((char*)obj + 0x19) == 0) {
        do {
            FUN_141b37210(value, *(__int64*)((char*)ptr2 + 0x10));
            ptr2 = *(__int64*)ptr2;
            value2 = DAT_145b67280;
            if ((unsigned __int64)*(__int64*)((char*)ptr + 0x38) >= 8) {
                value3 = *(__int64*)((char*)ptr + 0x20);
                if (value2 != 0) {
                    ((Callback)value2)(value3);
                    value2 = DAT_145b67280;
                    goto done;
                }
                ((Callback)DAT_142c17af8)(value3);
            }
            done:
            *(__int64*)((char*)ptr + 0x38) = 7;
            value4 = ptr;
            *(__int64*)((char*)ptr + 0x30) = 0;
            *(unsigned short*)((char*)ptr + 0x20) = 0;
            if (value2 != 0) {
                ((Callback)value2)(value4);
            } else {
                ((Callback)DAT_142c17af8)(value4);
            }
            ptr = ptr2;
        } while (*(unsigned char*)((char*)ptr2 + 0x19) == 0);
    }
}
}   // namespace f4m_141b37210

// 1.10.163: 0x141b37320
namespace f4m_141b37320 {
// Wide string growth helper (std::basic_string<wchar_t>::_Grow layout).
struct WideString
{
    enum { BUF_SIZE = 8 };
    union
    {
        wchar_t buffer[BUF_SIZE];
        wchar_t* pointer;
    } storage;
    size_t size;
    size_t reserved;

    void FUN_141b370c0(size_t newSize, size_t oldLength);
    void FUN_141b376f0(bool built, size_t newSize);

    wchar_t* Data() { return BUF_SIZE <= reserved ? storage.pointer : storage.buffer; }
    void Eos(size_t newSize) { size = newSize; Data()[newSize] = 0; }

    bool FUN_141b37320(size_t newSize, bool trim);
};

void FUN_141b376f0_dummy();

bool WideString::FUN_141b37320(size_t newSize, bool trim)
{
    if (static_cast<size_t>(0x7ffffffffffffffe) < newSize)
        std::_Xlength_error("string too long");
    if (reserved < newSize)
        FUN_141b370c0(newSize, size);
    else if (trim && newSize < BUF_SIZE)
        FUN_141b376f0(true, newSize < size ? newSize : size);
    else if (newSize == 0)
        Eos(0);
    return 0 < newSize;
}
}   // namespace f4m_141b37320

// 1.10.163: 0x141b37450
namespace f4m_141b37450 {
struct WStringTreeNode {
    WStringTreeNode* left;
    WStringTreeNode* parent;
    WStringTreeNode* right;
    char color;
    char isNil;
    char pad[6];
    std::wstring key;
};

struct WStringTree {
    WStringTreeNode* head;

    WStringTreeNode* FUN_141b37450(const std::wstring& keyVal) const;
};

WStringTreeNode* WStringTree::FUN_141b37450(const std::wstring& keyVal) const
{
    WStringTreeNode* pNode = head->parent;
    WStringTreeNode* where = head;

    while (!pNode->isNil) {
        if (pNode->key < keyVal) {
            pNode = pNode->right;
        } else {
            where = pNode;
            pNode = pNode->left;
        }
    }

    return where;
}
}   // namespace f4m_141b37450

// 1.10.163: 0x141b37540
namespace f4m_141b37540 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool isSentinel;
};

struct OrderedTree
{
    TreeNode* head;
};

void FUN_141b37540(OrderedTree* tree, TreeNode* node)
{
    TreeNode* pivot = node->right;
    node->right = pivot->left;
    if (!pivot->left->isSentinel)
        pivot->left->parent = node;

    pivot->parent = node->parent;
    if (node == tree->head->parent)
        tree->head->parent = pivot;
    else if (node == node->parent->left)
        node->parent->left = pivot;
    else
        node->parent->right = pivot;

    pivot->left = node;
    node->parent = pivot;
}
}   // namespace f4m_141b37540

// 1.10.163: 0x141b375a0
namespace f4m_141b375a0 {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node_141b375a0 {
    Node_141b375a0* left;    // 00
    Node_141b375a0* parent;  // 08
    Node_141b375a0* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Max); the rightmost node below the given one. Name unknown.
Node_141b375a0* FUN_141b375a0(Node_141b375a0* node)
{
    while (!node->right->isnil) {
        node = node->right;
    }
    return node;
}
}   // namespace f4m_141b375a0

// 1.10.163: 0x141b375d0
namespace f4m_141b375d0 {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node_141b375d0 {
    Node_141b375d0* left;    // 00
    Node_141b375d0* parent;  // 08
    Node_141b375d0* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Min); the leftmost node below the given one. Name unknown.
Node_141b375d0* FUN_141b375d0(Node_141b375d0* node)
{
    while (!node->left->isnil) {
        node = node->left;
    }
    return node;
}
}   // namespace f4m_141b375d0

// 1.10.163: 0x141b375f0
namespace f4m_141b375f0 {
__int64 FUN_141b375f0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141b375f0

// 1.10.163: 0x141b37600
namespace f4m_141b37600 {
// src: reasoned (std::wstring layout: 8-character buffer or heap pointer, then size and reserve)
struct WString_141b37600 {
    union {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned; the character data (heap pointer once the reserve reaches 8, else the inline buffer). Name unknown.
wchar_t* FUN_141b37600(WString_141b37600* text)
{
    return text->reserve >= 8 ? text->pointer : text->buffer;
}
}   // namespace f4m_141b37600

// 1.10.163: 0x141b37610
namespace f4m_141b37610 {
// src: reasoned (std::wstring layout: 8-character buffer or heap pointer, then size and reserve)
struct WString_141b37610 {
    union {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned; the character data, the const accessor. Name unknown.
const wchar_t* FUN_141b37610(const WString_141b37610* text)
{
    return text->reserve >= 8 ? text->pointer : text->buffer;
}
}   // namespace f4m_141b37610

// 1.10.163: 0x141b37620
namespace f4m_141b37620 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_141b37620(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_141b37620

// 1.10.163: 0x141b37630
namespace f4m_141b37630 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141b37630(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b37630

// 1.10.163: 0x141b37640
namespace f4m_141b37640 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_141b37640(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_141b37640

// 1.10.163: 0x141b37650
namespace f4m_141b37650 {
struct Target_141b37650
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct Object_141b37650
{
    uint8_t* FUN_141b37650() const;

    Target_141b37650* target; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* Object_141b37650::FUN_141b37650() const
{
    return &target->member;
}
}   // namespace f4m_141b37650

// 1.10.163: 0x141b37660
namespace f4m_141b37660 {
struct Target_141b37660
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct Object_141b37660
{
    uint8_t* FUN_141b37660() const;

    Target_141b37660* target; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* Object_141b37660::FUN_141b37660() const
{
    return &target->member;
}
}   // namespace f4m_141b37660

// 1.10.163: 0x141b37670
namespace f4m_141b37670 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void FUN_141b37670(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_141b37670

// 1.10.163: 0x141b376d0
namespace f4m_141b376d0 {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_141b376d0 {
    Node_141b376d0* next;  // 00
};

struct List_141b376d0 {
    Node_141b376d0* head;  // 00
};

void FUN_141b3a690(List_141b376d0* list, void** result, Node_141b376d0* first, Node_141b376d0* last);

// src: reasoned; FUN_141b3a690 over [head->next, head) into a discarded result (clear via erase(begin, end)). Name unknown.
void FUN_141b376d0(List_141b376d0* list)
{
    void* result;
    FUN_141b3a690(list, &result, list->head->next, list->head);
}
}   // namespace f4m_141b376d0

// 1.10.163: 0x141b376f0
namespace f4m_141b376f0 {
typedef void (*FreeFunction)(void* a_memory);
extern FreeFunction DAT_145b67280;  // optional free hook

struct WideStringStorage
{
	void FUN_141b376f0(bool a_built, size_t a_newSize);

	union
	{
		wchar_t  buffer[8];
		wchar_t* ptr;
	};
	size_t size;      // 10
	size_t reserved;  // 18
};

void WideStringStorage::FUN_141b376f0(bool a_built, size_t a_newSize)
{
	if (!a_built) {
	} else if (8 <= reserved) {
		wchar_t* old = ptr;
		if (a_newSize >= 1)
			memcpy(buffer, old, a_newSize * sizeof(wchar_t));
		if (DAT_145b67280)
			DAT_145b67280(old);
		else
			free(old);
	}
	reserved = 7;
	size = a_newSize;
	buffer[a_newSize] = 0;
}
}   // namespace f4m_141b376f0

// 1.10.163: 0x141b377a0
namespace f4m_141b377a0 {
// Private stand-in until include/ has the type; the fields are named by
// what the code reads and writes, the gaps by offset.
struct Entry
{
    void* buffer;
    int slot;
    uint8_t unknown00c[0x14];
    uint16_t field020;
    uint16_t field022;
    int field024;
    uint8_t unknown028[0x1c0];
};

extern Entry DAT_145b65d60[];
extern void* (*DAT_145b67288)(size_t);

bool FUN_141b35540(unsigned short, unsigned short); // isClone (src: PDB 1.10.155)
bool FUN_141b355a0(unsigned short, unsigned short, int); // isJedi (src: PDB 1.10.155)

Entry* FUN_141b377a0(const wchar_t* name, unsigned char mode)
{
    int jediCount = 0;   // count of second-kind entries
    int cloneCount = 0;   // count of first-kind entries

    for (int index = 0; index < 8; ++index)   // counting loop index
    {
        Entry& entry = DAT_145b65d60[index];   // counting loop entry
        if (entry.buffer != 0)
        {
            if (FUN_141b35540(entry.field020, entry.field022))
            {
                ++cloneCount;
            }
            else if (FUN_141b355a0(entry.field020, entry.field022, entry.field024))
            {
                ++jediCount;
            }
        }
    }

    if (jediCount == 4 && mode == 1)
        return 0;
    if (cloneCount == 4 && mode == 0)
        return 0;

    for (int index = 0; index < 8; ++index)   // allocation loop index
    {
        Entry& entry = DAT_145b65d60[index];   // allocation loop entry
        if (entry.buffer == 0)
        {
            size_t length = wcslen(name) + 1;   // name length plus terminator
            size_t bytes = length * sizeof(wchar_t);   // name allocation size in bytes
            entry.buffer = DAT_145b67288 != 0 ? DAT_145b67288(bytes) : malloc(bytes);
            if (entry.buffer != 0)
            {
                memset(entry.buffer, 0, bytes);
                wcsncpy_s(static_cast<wchar_t*>(entry.buffer), length, name, (size_t)-1);
                entry.slot = index + 1;
                return &entry;
            }
        }
    }

    return 0;
}
}   // namespace f4m_141b377a0

// 1.10.163: 0x141b378e0
namespace f4m_141b378e0 {
// The table holds eight records. Only the first two members are known.
struct TextRecordPrefix
{
    wchar_t* text;
    int index;
};

extern unsigned char DAT_145b65d60[];
extern void* (*DAT_145b67288)(size_t);

TextRecordPrefix* FUN_141b378e0(const wchar_t* text, void*, int index)
{
    if (index < 1 || index > 8)
        return NULL;

    const ptrdiff_t recordSize = 0x1e8;
    TextRecordPrefix* record = reinterpret_cast<TextRecordPrefix*>(DAT_145b65d60 + (index - 1) * recordSize);
    if (!record->text) {
        size_t length = wcslen(text) + 1;
        size_t bytes = length * sizeof(wchar_t);
        record->text = static_cast<wchar_t*>(DAT_145b67288 ? DAT_145b67288(bytes) : malloc(bytes));
        if (record->text) {
            memset(record->text, 0, bytes);
            wcsncpy_s(record->text, length, text, _TRUNCATE);
            record->index = index;
            return record;
        }
    }
    return NULL;
}
}   // namespace f4m_141b378e0

// 1.10.163: 0x141b379c0
namespace f4m_141b379c0 {
extern "C" void* DAT_142c17508;
extern "C" void* DAT_142c17af8;
extern "C" void* DAT_145b67280;
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct Cls_141b379c0 {
    void* unk00;
    uint8_t unk08[8];
    void* handle;
    uint8_t unk18[0x10];
    uint8_t flag28;
};

extern "C" void FUN_141b379c0(Cls_141b379c0* self)
{
    if (self == nullptr) {
        return;
    }
    if (self->flag28 == 0) {
        reinterpret_cast<void(__stdcall*)(void*)>(DAT_142c17508)(self->handle);
    }
    void* fn = DAT_145b67280;
    void* ptr = self->unk00;
    if (fn != nullptr) {
        reinterpret_cast<void(__cdecl*)(void*)>(fn)(ptr);
    } else {
        reinterpret_cast<void(__cdecl*)(void*)>(DAT_142c17af8)(ptr);
    }
    FUN_142936d38(self, 0, 0x1e8);
}
}   // namespace f4m_141b379c0
