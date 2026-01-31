#pragma once

#include "../otb/items.h"

#include <string_view>

namespace xml {

void load_items(std::string_view filename, otb::ItemBuilders &builders);
void save_items(std::ostream &os, const otb::ItemBuilders &builders);

} // namespace xml
