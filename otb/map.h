#pragma once

#include "../common/coords.h"
#include "../common/itemtype.h"
#include "file.h"
#include "items.h"

#include <cstdint>
#include <unordered_map>
#include <utility>

namespace otbm {

enum {
  TILESTATE_NONE = 0,

  TILESTATE_FLOORCHANGE_DOWN = 1 << 0,
  TILESTATE_FLOORCHANGE_NORTH = 1 << 1,
  TILESTATE_FLOORCHANGE_SOUTH = 1 << 2,
  TILESTATE_FLOORCHANGE_EAST = 1 << 3,
  TILESTATE_FLOORCHANGE_WEST = 1 << 4,
  TILESTATE_FLOORCHANGE_SOUTH_ALT = 1 << 5,
  TILESTATE_FLOORCHANGE_EAST_ALT = 1 << 6,
  TILESTATE_PROTECTIONZONE = 1 << 7,
  TILESTATE_NOPVPZONE = 1 << 8,
  TILESTATE_NOLOGOUT = 1 << 9,
  TILESTATE_PVPZONE = 1 << 10,
  TILESTATE_TELEPORT = 1 << 11,
  TILESTATE_MAGICFIELD = 1 << 12,
  TILESTATE_MAILBOX = 1 << 13,
  TILESTATE_TRASHHOLDER = 1 << 14,
  TILESTATE_BED = 1 << 15,
  TILESTATE_DEPOT = 1 << 16,
  TILESTATE_BLOCKSOLID = 1 << 17,
  TILESTATE_BLOCKPATH = 1 << 18,
  TILESTATE_IMMOVABLEBLOCKSOLID = 1 << 19,
  TILESTATE_IMMOVABLEBLOCKPATH = 1 << 20,
  TILESTATE_IMMOVABLENOFIELDBLOCKPATH = 1 << 21,
  TILESTATE_NOFIELDBLOCKPATH = 1 << 22,
  TILESTATE_SUPPORTS_HANGABLE = 1 << 23,

  TILESTATE_FLOORCHANGE = TILESTATE_FLOORCHANGE_DOWN | TILESTATE_FLOORCHANGE_NORTH | TILESTATE_FLOORCHANGE_SOUTH | TILESTATE_FLOORCHANGE_EAST |
                          TILESTATE_FLOORCHANGE_WEST | TILESTATE_FLOORCHANGE_SOUTH_ALT | TILESTATE_FLOORCHANGE_EAST_ALT,
};

class TileArea {
public:
  TileArea(const common::Coords &origin, const std::vector<otb::node> &tile_nodes) : origin{origin}, tile_nodes{tile_nodes} {}

  common::Coords origin;
  std::vector<otb::node> tile_nodes;
};

class Tile {
public:
  explicit Tile(common::Item ground, uint32_t flags) : ground{std::move(ground)}, flags{flags} {}
  auto emplace_item(auto &&...item) { return items.emplace_back(std::forward<decltype(item)>(item)...); }

  const common::Item ground;
  const uint32_t flags;

private:
  std::vector<common::Item> items = {};
};

struct Town {
  Town(uint32_t id, std::string &&name, const common::Coords &temple) : id{id}, name{std::move(name)}, temple{temple} {}

  uint32_t id;
  std::string name;
  common::Coords temple;
};

using Tiles = std::unordered_map<common::Coords, Tile>;

struct Waypoint {
  Waypoint(std::string &&name, const common::Coords &coords) : name{std::move(name)}, coords{coords} {}

  std::string name;
  common::Coords coords;
};

void load_map(const otb::OTB &loader, std::function<void(TileArea &&)> visit_tile_area, std::function<void(Town &&)> visit_town,
              std::function<void(Waypoint &&)> visit_waypoint);

void load_tile_area(const TileArea &node, const std::unordered_map<uint16_t, std::shared_ptr<common::ItemType>> &items,
                    std::function<void(common::Coords, otbm::Tile &&)> callback);

} // namespace otbm
