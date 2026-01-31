#include "otb/items.h"
#include "otb/map.h"
#include "xml/items.h"

#include <chrono>
#include <iostream>
#include <print>
#include <string_view>
// #include <unordered_map>
// #include <unordered_set>
#include <vector>

int main(int argc, char **argv) {
  using namespace std::chrono;

  if (argc < 2)
    return 1;

  auto args = std::vector<std::string_view>(argv, argv + argc);

  auto start = high_resolution_clock::now();
  auto item_builders = otb::load_items(args[1]);
  auto end = high_resolution_clock::now();
  std::println(std::clog, "{:d} items loaded in {:d}ms.", item_builders.size(), duration_cast<milliseconds>(end - start).count());

  start = high_resolution_clock::now();
  xml::load_items(args[2], item_builders);
  end = high_resolution_clock::now();
  std::println(std::clog, "{:d} items loaded in {:d}ms.", item_builders.size(), duration_cast<milliseconds>(end - start).count());

  xml::save_items(std::cout, item_builders);

  // start = high_resolution_clock::now();
  // auto loader = otb::load(args[3], "OTBM");
  // end = high_resolution_clock::now();
  // std::println("OTB nodes loaded in {:.3f}s.", static_cast<double>(duration_cast<milliseconds>(end - start).count()) / 1000);

  // std::vector<otbm::TileArea> tile_areas;
  // const auto visit_tile_area = [&](otbm::TileArea &&tile_area) { tile_areas.emplace_back(std::move(tile_area)); };
  // const auto visit_town = [](otbm::Town &&town) { std::println(">>> Town {:d} ({:s} @ {})", town.id, town.name, town.temple); };
  // const auto visit_waypoint = [](otbm::Waypoint &&waypoint) { std::println(">>> Waypoint {:s}: {}.", waypoint.name, waypoint.coords); };

  // start = high_resolution_clock::now();
  // otbm::load_map(loader, visit_tile_area, visit_town, visit_waypoint);
  // end = high_resolution_clock::now();

  // std::unordered_set<common::Coords> unique_tile_areas;
  // for (auto &&[k, v] : tile_areas) {
  //   unique_tile_areas.emplace(k);
  // }
  // std::println("Map with {:d} tile origins, of which {:d} are unique, loaded in {:.3f}s.", tile_areas.size(), unique_tile_areas.size(),
  //               duration_cast<milliseconds>(end - start).count() / 1000.);

  // std::unordered_map<uint16_t, std::shared_ptr<common::ItemType>> item_types;
  // for (auto &&[item_id, builder] : item_builders) {
  //   item_types[item_id] = builder.build();
  // }

  // otbm::load_tile_area(tile_areas[0], item_types, [](common::Coords coords, otbm::Tile &&tile) {
  //   if (tile.ground.type) {
  //     std::println("Tile at {} with item ID {:d}.", coords, tile.ground.type->id());
  //   } else {
  //     std::println("Tile at {} without ground type.", coords);
  //   }
  // });

  return 0;
}
