#include "itemtype.h"

#include <unordered_map>

namespace common {

namespace {

const std::unordered_map<std::string_view, item_type> item_types = {
    {"key", item_type::KEY},
    {"magicfield", item_type::MAGIC_FIELD},
    {"container", item_type::CONTAINER},
    {"depot", item_type::DEPOT},
    {"mailbox", item_type::MAILBOX},
    {"trashholder", item_type::TRASH_HOLDER},
    {"teleport", item_type::TELEPORT},
    {"door", item_type::DOOR},
    {"bed", item_type::BED},
    {"rune", item_type::RUNE},
    {"podium", item_type::PODIUM},
};

const std::unordered_map<item_type, std::string> item_type_names = {
    {item_type::KEY, "key"},
    {item_type::MAGIC_FIELD, "magicfield"},
    {item_type::CONTAINER, "container"},
    {item_type::DEPOT, "depot"},
    {item_type::MAILBOX, "mailbox"},
    {item_type::TRASH_HOLDER, "trashholder"},
    {item_type::TELEPORT, "teleport"},
    {item_type::DOOR, "door"},
    {item_type::BED, "bed"},
    {item_type::RUNE, "rune"},
    {item_type::PODIUM, "podium"},
};

} // namespace

item_type parse_item_type(std::string_view sv) {
  if (auto it = item_types.find(sv); it != item_types.end()) {
    return it->second;
  }
  return item_type::NONE;
}

std::string item_type_to_string(item_type type) {
  if (auto it = item_type_names.find(type); it != item_type_names.end()) {
    return it->second;
  }
  return {};
}

item_type item_type_from_group(item_group group) {
  switch (group) {
  case item_group::CONTAINER:
    return item_type::CONTAINER;

  case item_group::DOOR: // not used
    return item_type::DOOR;

  case item_group::MAGIC_FIELD: // not used
    return item_type::MAGIC_FIELD;

  case item_group::TELEPORT: // not used
    return item_type::TELEPORT;

  case item_group::NONE:
  case item_group::GROUND:
  case item_group::SPLASH:
  case item_group::FLUID:
  case item_group::CHARGES:
  case item_group::DEPRECATED:
    return item_type::NONE;

  default:
    // std::cout << std::format("Invalid item group: {:d}\n", static_cast<uint8_t>(group));
    return item_type::NONE;
  }
}

} // namespace common
