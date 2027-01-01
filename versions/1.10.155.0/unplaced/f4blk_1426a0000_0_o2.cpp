#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <vector>


// 1.10.163: 0x1426a01f0
namespace f4m_1426a01f0 {
struct StringSlice {
  const char *begin;
  size_t length;
};
struct TokenList;
extern size_t FUN_14259b740(const char *);
extern void FUN_14269f540(TokenList *, size_t);
extern void FUN_1426a05a0(TokenList *, size_t);

struct TokenList {
  StringSlice *first, *last, *limit;
  size_t count;
  StringSlice local[10];

  void appendHeap(const StringSlice &value) {
    if (&value < last && first <= &value) {
      size_t index = &value - first;
      if (last == limit)
        FUN_1426a05a0(this, 1);
      const StringSlice &item = first[index];
      ::new (last) StringSlice(item);
    } else {
      if (last == limit)
        FUN_1426a05a0(this, 1);
      ::new (last) StringSlice(value);
    }
    ++last;
  }

  void append(const StringSlice &value) {
    if (first != last) {
      appendHeap(value);
      count = last - first;
    } else {
      size_t required = count + 1;
      if (required > 10) {
        FUN_14269f540(this, required);
        appendHeap(value);
        count = last - first;
      } else {
        ::new (local + (required - 1)) StringSlice(value);
        ++count;
      }
    }
  }
};

void FUN_1426a01f0(const char *text, char delimiter, TokenList &tokens) {
  size_t start = 0, index = 0;
  if (tokens.first != tokens.last)
    tokens.last = tokens.first;
  tokens.count = 0;
  for (; index < FUN_14259b740(text); ++index) {
    if (text[index] == delimiter) {
      StringSlice token = {text + start, index - start};
      tokens.append(token);
      start = index + 1;
    }
  }
  if (index != start) {
    StringSlice tail = {text + start, index - start};
    tokens.append(tail);
  }
}
}   // namespace f4m_1426a01f0

// 1.10.163: 0x1426a0730
namespace f4m_1426a0730 {
struct Element_1426a0730
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
};

class Allocator_1426a0730
{
public:
    virtual void unk00() = 0;
    virtual void deallocate(Element_1426a0730* data) = 0;
};

struct Source_1426a0730
{
    Allocator_1426a0730* allocator;  
};

struct Container_1426a0730
{
    Allocator_1426a0730* allocator;  
    uint64_t count;                  
    Element_1426a0730* data;         
};

void FUN_142683910(uint64_t* value, int flags);
Element_1426a0730* FUN_142682eb0(Container_1426a0730* container, uint64_t count);

void FUN_1426a0730(Container_1426a0730* container, Source_1426a0730* source, uint64_t count)
{
    Element_1426a0730* oldData = container->data;
    if (oldData != 0) {
        uint64_t remaining = container->count;
        if (remaining != 0) {
            Element_1426a0730* element = oldData;
            do {
                if (element != 0)
                    FUN_142683910(&element->unk28, 0);
                ++element;
                --remaining;
            } while (remaining != 0);
        }
        container->allocator->deallocate(oldData);
    }
    container->allocator = source->allocator;
    if (count != 0) {
        Element_1426a0730* newData = FUN_142682eb0(container, count);
        container->count = count;
        container->data = newData;
    } else {
        container->data = 0;
    }
    container->count = count;
}
}   // namespace f4m_1426a0730
