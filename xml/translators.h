#pragma once

namespace xml {

struct bool_translator {
  using internal_type = std::string;
  using external_type = bool;

  external_type get_value(const internal_type &s) const { return s.size() != 0 and (s[0] == 't' or s[0] == 'T' or s[0] == 'y' or s[0] == 'Y' or s[0] == '1'); }
};

struct item_type_translator {
  using internal_type = std::string;
  using external_type = common::item_type;

  external_type get_value(const internal_type &s) const { return common::parse_item_type(s); }
};

struct parse_type_translator {
  using internal_type = std::string;
  using external_type = parse_type;

  external_type get_value(const internal_type &s) const { return parse_type_from_string(s); }
};

template <class T> struct arithmetic_translator {
  using internal_type = std::string;
  using external_type = T;

  T get_value(const internal_type &s) const { return xml::cast<T>(s.c_str()); }
};

} // namespace xml
