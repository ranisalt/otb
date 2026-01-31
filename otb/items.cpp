#include "items.h"

#include "../common/itemtype_builder.h"
#include "stream.h"

#include <iostream>
#include <print>

namespace otb {

namespace {

constexpr auto ROOT_ATTR_VERSION = 0x01;
constexpr auto CLIENT_VERSION_1098 = 57;

enum class item_attr {
  FIRST = 0x10,
  SERVER_ID = FIRST,
  CLIENT_ID,
  NAME,
  DESCRIPTION,
  SPEED,
  SLOT,
  MAX_ITEMS,
  WEIGHT,
  WEAPON,
  AMMUNITION,
  ARMOR,
  MAGIC_LEVEL,
  MAGIC_FIELD_TYPE,
  WRITEABLE,
  ROTATE_TO,
  DECAY,
  SPRITE_HASH,
  MINIMAP_COLOR,
  MAX_READ_WRITE_LENGTH,
  MAX_READ_LENGTH,
  LIGHT,

  // 1-byte aligned
  DECAY2,      // deprecated
  WEAPON2,     // deprecated
  AMMUNITION2, // deprecated
  ARMOR2,      // deprecated
  WRITEABLE2,  // deprecated
  LIGHT2,
  TOP_ORDER,
  WRITEABLE3, // deprecated

  WARE_ID,
  UPGRADE_CLASSIFICATION,
  ARTICLE,
  ITEM_CATEGORY,

  LAST,
};

auto read_version(otb::iterator &first, const otb::iterator &last) {
  constexpr auto VERSION_INFO_SIZE = 140;

  auto length = read<uint16_t>(first, last);
  if (length != VERSION_INFO_SIZE) {
    throw std::invalid_argument(std::format("Invalid data length for version info: expected 140, got {:d}", length));
  }

  auto major = read<uint32_t>(first, last);
  auto minor = read<uint32_t>(first, last);
  skip(first, last, VERSION_INFO_SIZE - 2 * sizeof(uint32_t));
  return std::make_pair(major, minor);
}

} // namespace

ItemBuilders load_items(std::string_view filename) {
  auto loader = otb::load(filename, "OTBI");

  auto root_begin = loader.begin();
  const auto root_end = loader.end();
  /*auto flags =*/read<uint32_t>(root_begin, root_end); // unused
  auto root_attr = read<uint8_t>(root_begin, root_end);

  uint32_t major = 0;
  uint32_t minor = 0;
  if (root_attr == ROOT_ATTR_VERSION) {
    std::tie(major, minor) = read_version(root_begin, root_end);
  }

  if (major == std::numeric_limits<uint32_t>::max()) {
    std::println(std::cerr, "[Warning] items.otb using generic client version.");
  } else if (major != 3) {
    throw std::invalid_argument("Old version detected, a newer version of items.otb is required.");
  } else if (minor < CLIENT_VERSION_1098) {
    throw std::invalid_argument("A newer version of items.otb is required.");
  }

  auto items = ItemBuilders{};

  for (const auto &item_node : loader.children()) {
    auto node_begin = item_node.props_begin;
    const auto node_end = item_node.props_end;

    constexpr auto MAX_TEXT_LENGTH = 256;

    uint16_t server_id = 0, client_id = 0;

    common::ItemTypeBuilder builder;
    builder.flags(read<uint32_t>(node_begin, node_end));

    while (node_begin != node_end) {
      auto attr = read<uint8_t>(node_begin, node_end);
      auto length = read<uint16_t>(node_begin, node_end);

      switch (static_cast<item_attr>(attr)) {
      case item_attr::SERVER_ID:
        if (length != sizeof(uint16_t)) {
          throw std::invalid_argument(std::format("Invalid server ID attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        }

        server_id = read<uint16_t>(node_begin, node_end);
        builder.server_id(server_id);
        break;

      case item_attr::CLIENT_ID:
        if (length != sizeof(uint16_t)) {
          throw std::invalid_argument(std::format("Invalid client ID attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        }

        client_id = read<uint16_t>(node_begin, node_end);
        builder.client_id(client_id);
        break;

      case item_attr::NAME:
        if (length >= MAX_TEXT_LENGTH) {
          std::println(std::cerr, "[Warning] Unexpected item name length: {:d}", length);
        }

        builder.name(read_string(node_begin, node_end, length));
        break;

      case item_attr::DESCRIPTION: {
        if (length >= MAX_TEXT_LENGTH) {
          std::println(std::cerr, "[Warning] Unexpected item description length: {:d}", length);
        }

        builder.attribute("description", read_string(node_begin, node_end, length));
        break;
      }

      case item_attr::SPEED: {
        if (length != sizeof(uint16_t)) {
          throw std::invalid_argument(std::format("Invalid speed attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        }

        auto speed = read<uint16_t>(node_begin, node_end);
        if (speed != 0) {
          builder.attribute("speed", speed);
        }
        break;
      }

      case item_attr::MAX_ITEMS:
        if (length != sizeof(uint16_t)) {
          throw std::invalid_argument(std::format("Invalid max. items attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        }

        builder.attribute("maxItems", read<uint16_t>(node_begin, node_end));
        break;

      case item_attr::WEIGHT:
        if (length != sizeof(uint64_t)) {
          throw std::invalid_argument(std::format("Invalid weight attribute length: expected {:d}, got {:d}", sizeof(uint64_t), length));
        }

        builder.attribute("weight", read<uint64_t>(node_begin, node_end));
        break;

      case item_attr::ROTATE_TO:
        if (length != sizeof(uint16_t)) {
          throw std::invalid_argument(std::format("Invalid rotate to attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        }

        builder.attribute("rotateTo", read<uint16_t>(node_begin, node_end));
        break;

        // case item_attr::SPRITE_HASH:
        //   if (length != 16) {
        //     throw std::invalid_argument(std::format("Invalid sprite hash attribute length: expected {:d}, got {:d}", sizeof(uint32_t), length));
        //   }

        //   builder.sprite_hash(read_string(node_begin, node_end, 16));
        //   break;

        // case item_attr::MINIMAP_COLOR:
        //   if (length != sizeof(uint16_t)) {
        //     throw std::invalid_argument(std::format("Invalid minimap color attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        //   }

        //   builder.minimap_color(read<uint16_t>(node_begin, node_end));
        //   break;

        // case item_attr::LIGHT2:
        //   if (length != 2 * sizeof(uint16_t)) {
        //     throw std::invalid_argument(std::format("Invalid light2 attribute length: expected {:d}, got {:d}", 2 * sizeof(uint16_t), length));
        //   }

        //   builder.light_level(read<uint16_t>(node_begin, node_end));
        //   builder.light_color(read<uint16_t>(node_begin, node_end));
        //   break;

        // case item_attr::TOP_ORDER:
        //   skip(node_begin, node_end, length);
        //   if (length != sizeof(uint8_t)) {
        //     throw std::invalid_argument(std::format("Invalid top order attribute length: expected {:d}, got {:d}", sizeof(uint8_t), length));
        //   }

        //   builder.attribute("alwaysOnTopOrder", read<uint8_t>(node_begin, node_end));
        //   break;

        // case item_attr::WRITEABLE3:
        //   if (length != 2 * sizeof(uint16_t)) {
        //     throw std::invalid_argument(std::format("Invalid writeable3 attribute length: expected {:d}, got {:d}", 2 * sizeof(uint16_t), length));
        //   }

        //   builder.attribute("readOnlyId", read<uint16_t>(node_begin, node_end));
        //   builder.attribute("maxTextLength", read<uint16_t>(node_begin, node_end));
        //   break;

        // case item_attr::WARE_ID:
        //   if (length != sizeof(uint16_t)) {
        //     throw std::invalid_argument(std::format("Invalid ware ID attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        //   }

        //   builder.attribute("wareId", read<uint16_t>(node_begin, node_end));
        //   break;

        // case item_attr::UPGRADE_CLASSIFICATION:
        //   if (length != sizeof(uint8_t)) {
        //     throw std::invalid_argument(std::format("Invalid upgrade classification attribute length: expected {:d}, got {:d}", sizeof(uint8_t), length));
        //   }

        //   builder.attribute("upgradeClassification", read<uint8_t>(node_begin, node_end));
        //   break;

      case item_attr::ARTICLE:
        if (length >= MAX_TEXT_LENGTH) {
          std::println(std::cerr, "[Warning] Unexpected item article length: {:d}", length);
        }

        builder.article(read_string(node_begin, node_end, length));
        break;

        // case item_attr::ITEM_CATEGORY:
        //   if (length != sizeof(uint8_t)) {
        //     throw std::invalid_argument(std::format("Invalid item category attribute length: expected {:d}, got {:d}", sizeof(uint8_t), length));
        //   }

        //   builder.attribute("itemCategory", read<uint8_t>(node_begin, node_end));
        //   break;

        // case item_attr::MAX_READ_WRITE_LENGTH: {
        //   if (length != sizeof(uint16_t)) {
        //     throw std::invalid_argument(std::format("Invalid max read/write length attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        //   }

        //   auto value = read<uint16_t>(node_begin, node_end);
        //   builder.attribute("maxReadLength", value);
        //   builder.attribute("maxWriteLength", value);
        //   break;
        // }

        // case item_attr::MAX_READ_LENGTH:
        //   if (length != sizeof(uint16_t)) {
        //     throw std::invalid_argument(std::format("Invalid max read length attribute length: expected {:d}, got {:d}", sizeof(uint16_t), length));
        //   }

        //   builder.attribute("maxReadLength", read<uint16_t>(node_begin, node_end));
        //   break;

      case item_attr::SPRITE_HASH:
      case item_attr::MINIMAP_COLOR:
      case item_attr::LIGHT2:
      case item_attr::TOP_ORDER:
      case item_attr::WRITEABLE3:
      case item_attr::WARE_ID:
      case item_attr::UPGRADE_CLASSIFICATION:
      case item_attr::ITEM_CATEGORY:
      case item_attr::MAX_READ_WRITE_LENGTH:
      case item_attr::MAX_READ_LENGTH:
        skip(node_begin, node_end, length);
        break;

      default:
        // skip unknown attributes
        skip(node_begin, node_end, length);

        std::println(std::cerr, "[Warning] Unknown attribute {:d} length {:d} sid {:d} cid {:d}", attr, length, server_id, client_id);
        break;
      }
    }

    auto group = static_cast<common::item_group>(item_node.type);
    builder.group(group);

    auto type = common::item_type_from_group(group);
    if (type != common::item_type::NONE) {
      builder.attribute("type", common::item_type_to_string(type));
    }

    items.emplace(server_id, builder);
  }

  return items;
}

} // namespace otb
