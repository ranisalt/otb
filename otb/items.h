#pragma once

#include "../common/itemtype_builder.h"

#include <cstdint>
#include <map>
#include <string_view>

namespace otb {

using ItemBuilders = boost::container::flat_map<uint16_t, common::ItemTypeBuilder>;

ItemBuilders load_items(std::string_view filename);

} // namespace otb
