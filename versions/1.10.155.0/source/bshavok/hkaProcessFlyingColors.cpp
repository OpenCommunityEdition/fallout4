
namespace {

int hexCharToInt(char c) {
    return static_cast<unsigned char>(c - 48) <= 9 ? c - 48 : static_cast<unsigned char>(c - 65) <= 5 ? c - 55 :
        static_cast<unsigned char>(c - 97) <= 5 ? c - 87 : -1;
}

}  // namespace
