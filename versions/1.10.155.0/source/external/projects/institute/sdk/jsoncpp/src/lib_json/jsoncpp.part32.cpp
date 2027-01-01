#include "f4_common.h"
#include <string>
#include <map>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x141497980
// Json::ValueIteratorBase::index   jsoncpp.cpp:2290
namespace f4m_141497990 {
// src: PC_PDB_2019 0x141497990
// src: jsoncpp 1.6.2 src/lib_json/json_valueiterator.inl (ValueIteratorBase::index)

char* Json_duplicateStringValue(const char* value, size_t length);
namespace Json {

class Value {
public:
  class CZString {
  public:
    enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
    CZString(CZString const& other)
      : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                  ? Json_duplicateStringValue(other.cstr_, other.storage_.length_)
                  : other.cstr_) {
      storage_.policy_ = (other.cstr_
                 ? (other.storage_.policy_ == noDuplication
                     ? noDuplication : duplicate)
                 : other.storage_.policy_);
      storage_.length_ = other.storage_.length_;
    }
    ~CZString() {
      if (cstr_ && storage_.policy_ == duplicate)
        free(const_cast<char*>(cstr_));
    }
    bool operator<(CZString const& other) const;
    unsigned int index() const { return index_; }
    char const* data() const { return cstr_; }
    unsigned length() const { return storage_.length_; }
  private:
    struct StringStorage {
      DuplicationPolicy policy_ : 2;
      unsigned length_ : 30;
    };
    char const* cstr_;
    union {
      unsigned int index_;
      StringStorage storage_;
    };
  };
  typedef std::map<CZString, Value> ObjectValues;
private:
  char opaque_[0x28];
};
class ValueIteratorBase {
public:
  unsigned int index() const;
  std::string name() const;
  char const* memberName(char const** end) const;
private:
  Value::ObjectValues::iterator current_;
  bool isNull_;
};
unsigned int ValueIteratorBase::index() const {
  const Value::CZString czstring = (*current_).first;
  if (!czstring.data())
    return czstring.index();
  return unsigned int(-1);
}
}
}   // namespace f4m_141497990
