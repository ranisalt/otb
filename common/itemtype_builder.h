#pragma once

#include "itemtype.h"
#include <boost/container/flat_map.hpp>
#include <boost/container/flat_set.hpp>

#include <optional>
#include <variant>
#include <vector>

namespace common {

class Field {
  using Attribute = std::variant<int32_t, uint32_t>;

public:
  explicit Field(std::string &&value) : value_{std::move(value)} {}
  bool operator==(const Field &other) const;

  void attribute(std::string key, Attribute &&value) { attributes_[std::move(key)] = std::move(value); }
  auto attributes() const { return attributes_; }

  void value(std::string &&value) { value_ = std::move(value); }
  const auto &value() const { return value_; }

private:
  std::string value_;
  boost::container::flat_map<std::string, Attribute> attributes_ = {};
};

class ItemTypeBuilder {
  using Attribute = std::variant<std::monostate, Field, boost::container::flat_set<std::string>, std::string, std::pair<uint32_t, uint32_t>, uint64_t, int32_t,
                                 uint32_t, uint16_t, int8_t, uint8_t, bool>;

public:
  ItemTypeBuilder() = default;

  bool operator==(const ItemTypeBuilder &other) const;

  void name(std::string name) { name_ = std::move(name); }
  const auto &name() const { return name_; }

  void article(std::string article) { article_ = std::move(article); }
  const auto &article() const { return article_; }

  void plural_name(std::string plural_name) { plural_name_ = std::move(plural_name); }
  const auto &plural_name() const { return plural_name_; }

  void sprite_hash(std::string sprite_hash) { sprite_hash_ = std::move(sprite_hash); }
  const auto &sprite_hash() const { return sprite_hash_; }

  void editor_suffix(std::string editor_suffix) { editor_suffix_ = std::move(editor_suffix); }
  const auto &editor_suffix() const { return editor_suffix_; }

  void minimap_color(uint16_t minimap_color) { minimap_color_ = minimap_color; }
  const auto &minimap_color() const { return minimap_color_; }

  void light_color(uint16_t light_color) { light_color_ = light_color; }
  const auto &light_color() const { return light_color_; }

  void light_level(uint16_t light_level) { light_level_ = light_level; }
  const auto &light_level() const { return light_level_; }

  void attribute(std::string_view key, Attribute &&value) { attributes_[key] = std::forward<Attribute>(value); }
  Attribute attribute(std::string_view key) const {
    if (attributes_.contains(key)) {
      return attributes_.at(key);
    }
    return std::monostate{};
  }
  const auto &attributes() const { return attributes_; }

  void server_id(uint16_t server_id) { server_id_ = server_id; }
  auto server_id() const { return server_id_; }

  void client_id(uint16_t client_id) { client_id_ = client_id; }

  void group(item_group group) { group_ = group; }
  // void type(item_type type) { type_ = type; }

  // flags
  void flags(uint32_t flags) { flags_ = flags; }
  auto flags() const { return flags_; }

  // void block_solid(bool block_solid) { set_flag(item_flag::BLOCK_SOLID, block_solid); }
  // void block_projectile(bool block_projectile) { set_flag(item_flag::BLOCK_PROJECTILE, block_projectile); }
  void block_pathfind(bool block_pathfind) { set_flag(item_flag::BLOCK_PATHFIND, block_pathfind); }
  void has_height(bool has_height) { set_flag(item_flag::HAS_HEIGHT, has_height); }
  void useable(bool useable) { set_flag(item_flag::USEABLE, useable); }
  void pickupable(bool pickupable) { set_flag(item_flag::PICKUPABLE, pickupable); }
  // void moveable(bool moveable) { set_flag(item_flag::MOVEABLE, moveable); }
  void stackable(bool stackable) { set_flag(item_flag::STACKABLE, stackable); }
  // floor change
  void always_on_top(bool always_on_top) { set_flag(item_flag::ALWAYS_ON_TOP, always_on_top); }
  // void readable(bool readable) { set_flag(item_flag::READABLE, readable); }
  void rotatable(bool rotatable) { set_flag(item_flag::ROTATABLE, rotatable); }
  void hangable(bool hangable) { set_flag(item_flag::HANGABLE, hangable); }
  void is_vertical(bool is_vertical) { set_flag(item_flag::VERTICAL, is_vertical); }
  void is_horizontal(bool is_horizontal) { set_flag(item_flag::HORIZONTAL, is_horizontal); }
  void cannot_decay(bool cannot_decay) { set_flag(item_flag::CANNOT_DECAY, cannot_decay); }
  // void allow_distance_read(bool allow_distance_read) { set_flag(item_flag::ALLOW_DISTANCE_READ, allow_distance_read); }
  void client_duration(bool client_duration) { set_flag(item_flag::CLIENT_DURATION, client_duration); }
  void client_charges(bool client_charges) { set_flag(item_flag::CLIENT_CHARGES, client_charges); }
  void ignore_look(bool ignore_look) { set_flag(item_flag::IGNORE_LOOK, ignore_look); }
  void is_animation(bool is_animation) { set_flag(item_flag::ANIMATION, is_animation); }
  void is_full_tile(bool is_full_tile) { set_flag(item_flag::FULL_TILE, is_full_tile); }
  void is_force_use(bool is_force_use) { set_flag(item_flag::FORCE_USE, is_force_use); }
  void ammunition(bool ammunition) { set_flag(item_flag::AMMUNITION, ammunition); }
  void reportable(bool reportable) { set_flag(item_flag::REPORTABLE, reportable); }
  void lootable(bool lootable) { set_flag(item_flag::LOOTABLE, lootable); }

private:
  void set_flag(item_flag flag, bool value) { flags_[static_cast<size_t>(flag)] = value; }

  std::optional<std::string> name_ = std::nullopt;
  std::optional<std::string> article_ = std::nullopt;
  std::optional<std::string> plural_name_ = std::nullopt;
  std::optional<std::string> sprite_hash_ = std::nullopt;
  std::optional<std::string> editor_suffix_ = std::nullopt;
  std::optional<uint16_t> minimap_color_ = std::nullopt;
  std::optional<uint16_t> light_color_ = std::nullopt;
  std::optional<uint16_t> light_level_ = std::nullopt;

  boost::container::flat_map<std::string_view, Attribute> attributes_ = {};

  ItemType::Flags flags_ = {};

  std::optional<uint16_t> server_id_ = std::nullopt;
  std::optional<uint16_t> client_id_ = std::nullopt;

  item_group group_ = item_group::NONE;
  // item_type type_ = item_type::NONE;
};

} // namespace common
