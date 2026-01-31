#pragma once

#include <bitset>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <variant>

namespace common {

enum class item_group : uint8_t {
  NONE,

  GROUND,
  CONTAINER,
  WEAPON,     // deprecated
  AMMUNITION, // deprecated
  ARMOR,      // deprecated
  CHARGES,
  TELEPORT,    // deprecated
  MAGIC_FIELD, // deprecated
  WRITEABLE,   // deprecated
  KEY,         // deprecated
  SPLASH,
  FLUID,
  DOOR, // deprecated
  DEPRECATED,
  PODIUM,

  LAST
};

enum class item_type : uint8_t { NONE, DEPOT, MAILBOX, TRASH_HOLDER, CONTAINER, DOOR, MAGIC_FIELD, TELEPORT, BED, KEY, RUNE, PODIUM, LAST };

item_type parse_item_type(std::string_view sv);
std::string item_type_to_string(item_type type);
item_type item_type_from_group(item_group);

enum class item_flag {
  BLOCK_SOLID,
  BLOCK_PROJECTILE,
  BLOCK_PATHFIND,
  HAS_HEIGHT,
  USEABLE, // use with
  PICKUPABLE,
  MOVEABLE,
  STACKABLE,
  FLOOR_CHANGE_DOWN,  // unused
  FLOOR_CHANGE_NORTH, // unused
  FLOOR_CHANGE_EAST,  // unused
  FLOOR_CHANGE_SOUTH, // unused
  FLOOR_CHANGE_WEST,  // unused
  ALWAYS_ON_TOP,
  READABLE,
  ROTATABLE,
  HANGABLE,
  VERTICAL,
  HORIZONTAL,
  CANNOT_DECAY, // unused
  ALLOW_DISTANCE_READ,
  CLIENT_DURATION, // wearout
  CLIENT_CHARGES,  // expire
  IGNORE_LOOK,
  ANIMATION,
  FULL_TILE, // unused
  FORCE_USE,
  AMMUNITION,
  REPORTABLE,
  LOOTABLE,

  LAST,
};

class ItemType {
  static constexpr auto flag_count = static_cast<size_t>(item_flag::LAST);

public:
  using Flags = std::bitset<flag_count>;

  ItemType() = default;
  ItemType(std::string name, std::string description, uint64_t weight, uint32_t flags, uint16_t server_id, uint16_t client_id, uint16_t speed,
           uint16_t max_items, uint16_t rotate_to, uint16_t read_only_id, uint16_t max_text_length, uint16_t ware_id, uint16_t light_level,
           uint16_t light_color, uint8_t always_on_top_order, item_group group, item_type type)
      : name_{std::move(name)}, description{std::move(description)}, weight{weight}, flags{flags}, server_id{server_id}, client_id{client_id}, speed{speed},
        max_items{max_items}, rotate_to{rotate_to}, read_only_id{read_only_id}, max_text_length{max_text_length}, ware_id{ware_id}, light_level{light_level},
        light_color{light_color}, always_on_top_order{always_on_top_order}, group{group}, type{type} {}

  auto charges() const { return charges_; }

  bool block_solid() const { return has_flag(item_flag::BLOCK_SOLID); }
  bool block_projectile() const { return has_flag(item_flag::BLOCK_PROJECTILE); }
  bool block_path_find() const { return has_flag(item_flag::BLOCK_PATHFIND); }
  bool has_height() const { return has_flag(item_flag::HAS_HEIGHT); }
  bool useable() const { return has_flag(item_flag::USEABLE); }
  bool pickupable() const { return has_flag(item_flag::PICKUPABLE); }
  bool moveable() const { return has_flag(item_flag::MOVEABLE); }
  bool stackable() const { return has_flag(item_flag::STACKABLE); }
  bool always_on_top() const { return has_flag(item_flag::ALWAYS_ON_TOP); }
  bool readable() const { return has_flag(item_flag::READABLE); }
  bool rotatable() const { return has_flag(item_flag::ROTATABLE); }
  bool hangable() const { return has_flag(item_flag::HANGABLE); }
  bool is_vertical() const { return has_flag(item_flag::VERTICAL); }
  bool is_horizontal() const { return has_flag(item_flag::HORIZONTAL); }
  bool allow_distance_read() const { return has_flag(item_flag::ALLOW_DISTANCE_READ); }
  bool ignore_look() const { return has_flag(item_flag::IGNORE_LOOK); }
  bool is_animation() const { return has_flag(item_flag::ANIMATION); }
  bool is_full_tile() const { return has_flag(item_flag::FULL_TILE); }
  bool is_force_use() const { return has_flag(item_flag::FORCE_USE); }
  bool is_ammunition() const { return has_flag(item_flag::AMMUNITION); }
  bool reportable() const { return has_flag(item_flag::REPORTABLE); }
  bool lootable() const { return has_flag(item_flag::LOOTABLE); }

  bool is_ground_tile() const { return group == item_group::GROUND; }
  bool is_container() const { return group == item_group::CONTAINER; }
  bool is_splash() const { return group == item_group::SPLASH; }
  bool is_fluid_container() const { return group == item_group::FLUID; }

  auto id() const { return server_id; }

  void name(std::string name) { name_ = std::move(name); }
  auto &name() const { return name_; }

  void article(std::string article) { article_ = std::move(article); }
  auto &article() const { return article_; }

  void plural_name(std::string plural_name) { plural_name_ = std::move(plural_name); }
  auto &plural_name() const { return plural_name_; }

private:
  bool has_flag(item_flag flag) const { return flags.test(static_cast<size_t>(flag)); }

  std::string name_ = {};
  std::string description = {};
  std::string article_ = {};
  std::string plural_name_ = {};

  uint64_t weight;

  Flags flags;
  uint16_t charges_ = 0;

  uint16_t server_id;
  uint16_t client_id;
  uint16_t speed;
  uint16_t max_items;
  uint16_t rotate_to;
  uint16_t read_only_id;
  uint16_t max_text_length;
  uint16_t ware_id;
  uint16_t light_level;
  uint16_t light_color;

  uint8_t always_on_top_order;

  item_group group;
  item_type type;
};

struct Item {
  explicit Item(const std::shared_ptr<ItemType> type) : type{type}, charges{type->charges()} {}

  Item(const Item &) = default;
  Item &operator=(const Item &) = default;

  void subtype(uint8_t value) {
    if (type->is_fluid_container() or type->is_splash()) {
      fluid_type = value;
    } else if (type->stackable() or type->charges() == 0) {
      count = value;
    } else {
      charges = value;
    }
  }

  using attribute = std::variant<std::string, int64_t, double, bool>;

  const std::shared_ptr<ItemType> type;
  std::unordered_map<std::string, attribute> custom_attributes = {};
  std::string text = {};
  std::string writer = {};
  std::string description = {};
  std::string name = {};
  std::string article = {};
  std::string plural_name = {};
  uint32_t written_at = 0;
  uint32_t weight = 0;
  int32_t duration = 0;
  int32_t attack = 0;
  int32_t defense = 0;
  int32_t extra_defense = 0;
  int32_t armor = 0;
  int32_t decay_to = 0;
  uint16_t fluid_type = 0;
  uint16_t count = 0;
  uint16_t charges;
  uint16_t action_id = 0;
  uint16_t unique_id = 0;
  uint16_t wrap_id = 0;
  uint8_t shoot_range = 0;
  uint8_t store_item = 0;
  uint8_t hit_chance = 0;
};

} // namespace common
