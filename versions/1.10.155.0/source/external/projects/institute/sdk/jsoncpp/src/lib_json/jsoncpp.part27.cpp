#include "f4_common.h"
#include <string>
#include <sstream>
#include <memory>

// @f4 0x1414a3c50
// Json::BuiltStyledStreamWriter::writeIndent   jsoncpp.cpp:4939
namespace f4m_1414a3c60 {
struct Sub28 {
    void* data;
};

struct Target {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
    Sub28 sub28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
};

extern "C" void* std_op_shift_left(void* p, char c);
extern "C" void std_op_shift_left_2(void* p, void* sub);

// Runs the second-stage handler on the embedded subobject when the object is active.
void Json_BuiltStyledStreamWriter_writeIndent(Target* self)
{
    if (self->field60)
        std_op_shift_left_2(std_op_shift_left(self->field8, 10), &self->sub28);
}
}   // namespace f4m_1414a3c60

// @f4 0x1414a3c90
// Json::StyledStreamWriter::writeIndent   jsoncpp.cpp:4663
namespace f4m_1414a3ca0 {
// The object this call forwards from; the destination slot sits at +0x20.
struct Self
{
    unsigned char pad18[0x18];
    void* field18;            // 0x18
    void* field20;            // 0x20
};

extern "C" void* std_op_shift_left(void* source, uint8_t kind);
extern "C" void std_op_shift_left_2(void* value, void* out);

// Looks the source value up, then hands it to the builder together with the
// destination slot.
extern "C" void Json_StyledStreamWriter_writeIndent(Self* self)
{
    std_op_shift_left_2(std_op_shift_left(self->field18, 0xa), &self->field20);
}
}   // namespace f4m_1414a3ca0

// @f4 0x1414a3cc0
// Json::StyledWriter::writeIndent   jsoncpp.cpp:4450
namespace f4m_1414a3cd0 {
// src: PC_PDB_2019 0x1414a3cd0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::writeIndent)

namespace Json {
class StyledWriter {
public:
  void writeIndent();
private:
  char unused_[0x20];
  std::string document_;
  std::string indentString_;
};

void StyledWriter::writeIndent() {
  if (!document_.empty()) {
    char last = document_[document_.length() - 1];
    if (last == ' ')
      return;
    if (last != '\n')
      document_ += '\n';
  }
  document_ += indentString_;
}
}
}   // namespace f4m_1414a3cd0

// @f4 0x1414a3dc0
// Json::writeString   jsoncpp.cpp:5088
namespace f4m_1414a3dd0 {
namespace Json {

class Value;

class StreamWriter {
public:
  virtual ~StreamWriter();
  virtual int write(Value const& root, std::ostream& sout) = 0;

  class Factory {
  public:
    virtual ~Factory();
    virtual StreamWriter* newStreamWriter() const = 0;
  };
};

typedef std::auto_ptr<StreamWriter> StreamWriterPtr;

// src: PC_PDB_2019 0x1414a3dd0
std::string writeString(StreamWriter::Factory const& builder, Value const& root) {
  std::ostringstream sout;
  StreamWriterPtr writer(builder.newStreamWriter());
  writer->write(root, sout);
  return sout.str();
}

} // namespace Json
}   // namespace f4m_1414a3dd0
