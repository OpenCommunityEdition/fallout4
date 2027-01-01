#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x141499330
// Json::StreamWriterBuilder::newStreamWriter   jsoncpp.cpp:5020
namespace f4m_141499340 {
// src: PC_PDB_2019 0x141499340
// src: jsoncpp 1.6.2 json_writer.cpp, StreamWriterBuilder::newStreamWriter (BuiltStyledStreamWriter ctor inlined)

void* AllocateDefaultAlignedBytes(size_t size);
void FreeDefaultAlignedAllocation(void* p);

inline void* operator new(size_t size) {
  return AllocateDefaultAlignedBytes(size);
}
inline void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

namespace Json {
class Value;
}
extern const Json::Value* Json_Value_nullRef;

namespace Json {

class Value {
public:
  bool asBool() const;
  std::string asString() const;
  const Value* find(const char* begin, const char* end) const;
  const Value& operator[](const char* key) const {
    const Value* found = find(key, key + strlen(key));
    if (!found)
      return *Json_Value_nullRef;
    return *found;
  }

private:
  char storage_[40];
};

__declspec(noreturn) void throwRuntimeError(const std::string& msg);

class StreamWriter {
public:
  StreamWriter() : sout_(0) {}
  virtual ~StreamWriter() {}
  virtual int write(const Value& root, std::ostream* sout) = 0;

protected:
  std::ostream* sout_;
};

class StreamWriterFactory {
public:
  virtual ~StreamWriterFactory() {}
  virtual StreamWriter* newStreamWriter() const = 0;
};

struct CommentStyle {
  enum Enum { None, Most, All };
};

struct BuiltStyledStreamWriter : public StreamWriter {
  BuiltStyledStreamWriter(const std::string& indentation, CommentStyle::Enum cs, const std::string& colonSymbol,
                          const std::string& nullSymbol, const std::string& endingLineFeedSymbol);
  virtual int write(const Value& root, std::ostream* sout);

private:
  typedef std::vector<std::string> ChildValues;

  ChildValues childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  CommentStyle::Enum cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

inline BuiltStyledStreamWriter::BuiltStyledStreamWriter(const std::string& indentation, CommentStyle::Enum cs,
                                                        const std::string& colonSymbol,
                                                        const std::string& nullSymbol,
                                                        const std::string& endingLineFeedSymbol)
    : rightMargin_(74),
      indentation_(indentation),
      cs_(cs),
      colonSymbol_(colonSymbol),
      nullSymbol_(nullSymbol),
      endingLineFeedSymbol_(endingLineFeedSymbol),
      addChildValues_(false),
      indented_(false) {}

class StreamWriterBuilder : public StreamWriterFactory {
public:
  virtual StreamWriter* newStreamWriter() const;

private:
  Value settings_;
};

StreamWriter* StreamWriterBuilder::newStreamWriter() const {
  std::string indentation = settings_["indentation"].asString();
  std::string cs_str = settings_["commentStyle"].asString();
  bool eyc = settings_["enableYAMLCompatibility"].asBool();
  bool dnp = settings_["dropNullPlaceholders"].asBool();
  CommentStyle::Enum cs = CommentStyle::All;
  if (cs_str == "All") {
    cs = CommentStyle::All;
  } else if (cs_str == "None") {
    cs = CommentStyle::None;
  } else {
    throwRuntimeError("commentStyle must be 'All' or 'None'");
  }
  std::string colonSymbol = " : ";
  if (eyc) {
    colonSymbol = ": ";
  } else if (indentation.empty()) {
    colonSymbol = ":";
  }
  std::string nullSymbol = "null";
  if (dnp) {
    nullSymbol = "";
  }
  std::string endingLineFeedSymbol = "";
  return new BuiltStyledStreamWriter(indentation, cs, colonSymbol, nullSymbol, endingLineFeedSymbol);
}

} // namespace Json
}   // namespace f4m_141499340

// @f4 0x1414a3120
// Json::StyledWriter::writeArrayValue   jsoncpp.cpp:4372
namespace f4m_1414a3130 {
// src: PC_PDB_2019 0x1414a3130
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp, StyledWriter::writeArrayValue (MIT licence, (c) 2007-2010 Baptiste Lepilleur)

extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);
extern const wchar_t DAT_142db9560[];
extern const wchar_t DAT_142db8898[];

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };

class Value {
public:
  const Value& operator[](unsigned int index) const;
  unsigned int size() const;
private:
  union { long long i_; double r_; void* p_; } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

class StyledWriter {
public:
  void writeArrayValue(const Value& value);
private:
  void writeValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      document_ += value;
  }
  void writeIndent();
  void writeWithIndent(const std::string& value) {
    writeIndent();
    document_ += value;
  }
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  typedef std::vector<std::string> ChildValues;

  void* vtbl_;
  ChildValues childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

void StyledWriter::writeArrayValue(const Value& value) {
  unsigned size = value.size();
  if (size == 0)
    pushValue("[]");
  else {
    bool isArrayMultiLine = isMultineArray(value);
    if (isArrayMultiLine) {
      writeWithIndent("[");
      indent();
      bool hasChildValue = !childValues_.empty();
      unsigned index = 0;
      for (;;) {
        const Value& childValue = value[index];
        writeCommentBeforeValue(childValue);
        if (hasChildValue)
          writeWithIndent(childValues_[index]);
        else {
          writeIndent();
          writeValue(childValue);
        }
        if (++index == size) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        document_ += ',';
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("]");
    } else {
      if (!(childValues_.size() == size)) imp_wassert(DAT_142db9560, DAT_142db8898, 4403);
      document_ += "[ ";
      for (unsigned index = 0; index < size; ++index) {
        if (index > 0)
          document_ += ", ";
        document_ += childValues_[index];
      }
      document_ += " ]";
    }
  }
}
}
}   // namespace f4m_1414a3130

// @f4 0x1414a3f30
// Json::BuiltStyledStreamWriter::writeValue   jsoncpp.cpp:4798
namespace f4m_1414a3f40 {
// src: PC_PDB_2019 0x1414a3f40
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (BuiltStyledStreamWriter::writeValue)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value;
extern const Value& Json_Value_nullRef;

inline void decodePrefixedString(bool isPrefixed, const char* prefixed, unsigned* length, const char** value) {
  if (!isPrefixed) {
    *length = static_cast<unsigned>(strlen(prefixed));
    *value = prefixed;
  } else {
    *length = *reinterpret_cast<const unsigned*>(prefixed);
    *value = prefixed + sizeof(unsigned);
  }
}

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  bool getString(const char** str, const char** cend) const {
    if (type_ != stringValue)
      return false;
    if (value_.string_ == 0)
      return false;
    unsigned length;
    decodePrefixedString(this->allocated_, this->value_.string_, &length, str);
    *cend = *str + length;
    return true;
  }
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return Json_Value_nullRef;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    char* string_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedStringN(const char* value, unsigned int length);

class BuiltStyledStreamWriter {
public:
  virtual ~BuiltStyledStreamWriter();

private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  void writeIndent() {
    if (!indentation_.empty())
      *sout_ << '\n' << indentString_;
  }
  void indent() { indentString_ += indentation_; }
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      *sout_ << value;
  }
  void writeWithIndent(const std::string& value);

  // Q14: second copy of writeWithIndent, inlined around the braces as in the bytes
  void writeWithIndentInline(const std::string& value) {
    if (!indented_)
      writeIndent();
    *sout_ << value;
    indented_ = false;
  }

  enum CommentStyle { None, Most, All };

  std::ostream* sout_;
  std::vector<std::string> childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  CommentStyle cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void BuiltStyledStreamWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    pushValue(nullSymbol_);
    break;
  case intValue:
    pushValue(valueToString(value.asInt64()));
    break;
  case uintValue:
    pushValue(valueToString(value.asUInt64()));
    break;
  case realValue:
    pushValue(valueToString(value.asDouble()));
    break;
  case stringValue: {
    const char* str;
    const char* end;
    bool ok = value.getString(&str, &end);
    if (ok)
      pushValue(valueToQuotedStringN(str, static_cast<unsigned>(end - str)));
    else
      pushValue("");
    break;
  }
  case booleanValue:
    pushValue(valueToString(value.asBool()));
    break;
  case arrayValue:
    writeArrayValue(value);
    break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    if (members.empty())
      pushValue("{}");
    else {
      writeWithIndentInline("{");
      indent();
      Value::Members::iterator it = members.begin();
      for (;;) {
        const std::string& name = *it;
        const Value& childValue = value[name];
        writeCommentBeforeValue(childValue);
        writeWithIndent(valueToQuotedStringN(name.data(), static_cast<unsigned>(name.length())));
        *sout_ << colonSymbol_;
        writeValue(childValue);
        if (++it == members.end()) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        *sout_ << ",";
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndentInline("}");
    }
  } break;
  }
}

}
}   // namespace f4m_1414a3f40

// @f4 0x1414a4510
// Json::FastWriter::writeValue   jsoncpp.cpp:4248
namespace f4m_1414a4520 {
// src: PC_PDB_2019 0x1414a4520
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (FastWriter::writeValue)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value;
extern const Value& Json_Value_nullRef;

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  const char* asCString() const;
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return Json_Value_nullRef;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedString(const char* value);
std::string valueToQuotedStringN(const char* value, unsigned int length);

class FastWriter {
public:
  virtual ~FastWriter();
  void writeValue(const Value& value);

private:
  std::string document_;
  bool yamlCompatiblityEnabled_;
  bool dropNullPlaceholders_;
  bool omitEndingLineFeed_;
};

void FastWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    if (!dropNullPlaceholders_)
      document_ += "null";
    break;
  case intValue:
    document_ += valueToString(value.asInt64());
    break;
  case uintValue:
    document_ += valueToString(value.asUInt64());
    break;
  case realValue:
    document_ += valueToString(value.asDouble());
    break;
  case stringValue:
    document_ += valueToQuotedString(value.asCString());
    break;
  case booleanValue:
    document_ += valueToString(value.asBool());
    break;
  case arrayValue: {
    document_ += '[';
    int size = value.size();
    for (int index = 0; index < size; ++index) {
      if (index > 0)
        document_ += ',';
      writeValue(value[index]);
    }
    document_ += ']';
  } break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    document_ += '{';
    for (Value::Members::iterator it = members.begin(); it != members.end(); ++it) {
      const std::string& name = *it;
      if (it != members.begin())
        document_ += ',';
      document_ += valueToQuotedStringN(name.data(), static_cast<unsigned>(name.length()));
      document_ += yamlCompatiblityEnabled_ ? ": " : ":";
      writeValue(value[name]);
    }
    document_ += '}';
  } break;
  }
}

}
}   // namespace f4m_1414a4520

// @f4 0x1414a4c90
// Json::StyledStreamWriter::writeValue   jsoncpp.cpp:4531
namespace f4m_1414a4ca0 {
// src: PC_PDB_2019 0x1414a4ca0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::writeValue)

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value;
extern const Value& Json_Value_nullRef;

class Value {
public:
  typedef std::vector<std::string> Members;

  ValueType type() const { return type_; }
  __int64 asInt64() const;
  unsigned __int64 asUInt64() const;
  double asDouble() const;
  bool asBool() const;
  const char* asCString() const;
  unsigned int size() const;
  const Value& operator[](int index) const;
  const Value& operator[](const std::string& key) const {
    const Value* found = find(key.data(), key.data() + key.length());
    if (!found)
      return Json_Value_nullRef;
    return *found;
  }
  __declspec(noalias) Members getMemberNames() const;   // Q14: noalias chosen for the bytes
  const Value* find(const char* key, const char* end) const;

private:
  union ValueHolder {
    __int64 int_;
    void* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  size_t start_;
  size_t limit_;
};

std::string valueToString(__int64 value);
std::string valueToString(unsigned __int64 value);
std::string valueToString(double value);
std::string valueToString(bool value);
std::string valueToQuotedString(const char* value);

class StyledStreamWriter {
public:
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  void writeIndent() { *document_ << '\n' << indentString_; }
  void indent() { indentString_ += indentation_; }
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      *document_ << value;
  }
  void writeWithIndent(const std::string& value) {
    if (!indented_)
      writeIndent();
    *document_ << value;
    indented_ = false;
  }

  std::vector<std::string> childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void StyledStreamWriter::writeValue(const Value& value) {
  switch (value.type()) {
  case nullValue:
    pushValue("null");
    break;
  case intValue:
    pushValue(valueToString(value.asInt64()));
    break;
  case uintValue:
    pushValue(valueToString(value.asUInt64()));
    break;
  case realValue:
    pushValue(valueToString(value.asDouble()));
    break;
  case stringValue:
    pushValue(valueToQuotedString(value.asCString()));
    break;
  case booleanValue:
    pushValue(valueToString(value.asBool()));
    break;
  case arrayValue:
    writeArrayValue(value);
    break;
  case objectValue: {
    Value::Members members(value.getMemberNames());
    if (members.empty())
      pushValue("{}");
    else {
      writeWithIndent("{");
      indent();
      Value::Members::iterator it = members.begin();
      for (;;) {
        const std::string& name = *it;
        const Value& childValue = value[name];
        writeCommentBeforeValue(childValue);
        writeWithIndent(valueToQuotedString(name.c_str()));
        *document_ << " : ";
        writeValue(childValue);
        if (++it == members.end()) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        *document_ << ",";
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("}");
    }
  } break;
  }
}

}
}   // namespace f4m_1414a4ca0
