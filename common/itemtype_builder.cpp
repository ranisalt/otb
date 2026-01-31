#include "itemtype_builder.h"

#include <format>
#include <ranges>

namespace common {

namespace {

template <class... Ts> struct overloads : Ts... {
  using Ts::operator()...;
};

} // namespace

bool Field::operator==(const Field &other) const {
  if (value_ != other.value_) {
    return false;
  }
  if (attributes_ != other.attributes_) {
    return false;
  }
  return true;
}

bool ItemTypeBuilder::operator==(const ItemTypeBuilder &other) const {
  if (name_ != other.name_) {
    return false;
  }
  if (article_ != other.article_) {
    return false;
  }
  if (plural_name_ != other.plural_name_) {
    return false;
  }
  if (attributes_ != other.attributes_) {
    return false;
  }
  // if (server_id_ != other.server_id_) {
  //   return false;
  // }
  // if (client_id_ != other.client_id_) {
  //   return false;
  // }
  // if (group_ != other.group_) {
  //   return false;
  // }
  // if (type_ != other.type_) {
  //   return false;
  // }
  // if (flags_ != other.flags_) {
  //   return false;
  // }
  return true;
}

} // namespace common
