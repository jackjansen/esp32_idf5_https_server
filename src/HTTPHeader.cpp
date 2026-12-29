#include "HTTPHeader.hpp"

#include <ctype.h>

namespace httpsserver {

HTTPHeader::HTTPHeader(const std::string &name, const std::string &value):
  _name(normalizeHeaderName(name)),
  _value(value) {
    
}

HTTPHeader::~HTTPHeader() {

}

std::string HTTPHeader::print() {
  return _name + ": " + _value;
}

std::string normalizeHeaderName(std::string const &name) {
  // No std::locale or streams here: they add a lot of code to every program (#17)
  std::string result(name);
  bool upper = true;
  for (char &c : result) {
    unsigned char original = c;
    c = upper ? toupper(original) : tolower(original);
    upper = !upper && !isalnum(original);
  }
  return result;
}

} /* namespace httpsserver */
