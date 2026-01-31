#include "file.h"

#include <stack>
#include <string>

namespace otb {

namespace {

constexpr auto wildcard_identifier = std::string_view{"\0\0\0\0", 4};

constexpr auto check_identifier(iterator it, std::string_view accepted_identifier) {
  const auto identifier = std::string_view(it, 4);
  return identifier == accepted_identifier or identifier == wildcard_identifier;
}

node parse_node(iterator &first, const iterator &last) {
  auto current = node{*first, first + sizeof(node::type)};

  for (first += sizeof(node::type); first != last; ++first) {
    switch (*first) {
    case detail::START: {
      if (current.children.empty()) {
        current.props_end = first;
      }
      if (++first == last) {
        throw std::invalid_argument("File overflow on start node.");
      }
      current.children.push_back(parse_node(first, last));
      break;
    }
    case detail::END: {
      if (current.children.empty()) {
        current.props_end = first;
      }
      return current;
    }
    case detail::ESCAPE:
      if (++first == last) {
        throw std::invalid_argument("File overflow on escape node.");
      }
      break;
    }
  }

  throw std::invalid_argument("File underflow.");
}

// auto parse_tree(iterator first, const iterator &last)
// {
// 	auto root = node{*first, first + sizeof(node::type)};
// 	auto parse_stack = std::stack<node *, std::vector<node *>>{{&root}};

// 	const auto get_current = [&]() {
// 		assert(not parse_stack.empty());
// 		return parse_stack.top();
// 	};

// 	for (first += sizeof(node::type); first != last; ++first) {
// 		switch (*first) {
// 			case detail::START: {
// 				auto node = get_current();
// 				if (node->children.empty()) {
// 					node->props_end = first;
// 				}
// 				++first;
// 				assert(first != last);
// 				auto &child = node->children.emplace_back(*first, first + sizeof(node::type));
// 				parse_stack.push(&child);
// 				break;
// 			}
// 			case detail::END: {
// 				auto node = get_current();
// 				if (node->children.empty()) {
// 					node->props_end = first;
// 				}
// 				parse_stack.pop();
// 				break;
// 			}
// 			case detail::ESCAPE:
// 				++first;
// 				assert(first != last);
// 				break;
// 		}
// 	}

// 	return root;
// }

} // namespace

OTB load(std::string_view filename, std::string_view identifier) {
  const auto file = mapped_file{std::string{filename}};

  if (not check_identifier(file.begin(), identifier)) {
    throw std::invalid_argument("Invalid magic header.");
  }

  auto first = file.begin() + 4;
  if (*first != detail::START) {
    throw std::invalid_argument("Invalid first byte.");
  }

  ++first;
  return {file, parse_node(first, file.end())};
}

} // namespace otb
