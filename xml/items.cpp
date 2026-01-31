#include "items.h"

#include "../common/itemtype_builder.h"
#include "../otb/items.h"
#include "lexical_cast.h"
#include "parse_type.h"
#include "translators.h"

#include <boost/algorithm/string.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <format>
#include <iostream>
#include <numeric>
#include <print>
#include <ranges>

namespace xml {

namespace {

std::pair<uint16_t, uint16_t> parse_item_ids(const boost::property_tree::ptree &item_node) {
  const auto &id = item_node.get_optional<uint16_t>("<xmlattr>.id");
  if (id.has_value()) {
    return {id.get(), id.get()};
  }

  const auto &from_id = item_node.get_optional<uint16_t>("<xmlattr>.fromid");
  if (not from_id.has_value()) {
    std::println(std::cerr, "[Warning - {:s}] no item id found\n", __func__);
    return {-1, 0};
  }

  const auto &to_id = item_node.get_optional<uint16_t>("<xmlattr>.toid");
  if (not to_id.has_value()) {
    std::println(std::cerr, "[Warning - {:s}] fromid ({:d})) without toid\n", __func__, *from_id);
    return {-1, 0};
  }

  return {from_id.get(), to_id.get()};
}

void parse_attributes(common::ItemTypeBuilder &builder, const boost::property_tree::ptree &item_node) {
  for (const auto &[node_type, attribute_node] : item_node) {
    if (node_type != "attribute") {
      continue;
    }

    const auto &key = boost::algorithm::to_lower_copy(attribute_node.get<std::string>("<xmlattr>.key"));

    switch (parse_type_from_string(key)) {
    case parse_type::TYPE: {
      const auto &value = attribute_node.get_child("<xmlattr>.value");

      auto type = value.get_value<common::item_type>(item_type_translator{});
      if (type != common::item_type::NONE) {
        builder.attribute("type", common::item_type_to_string(type));
      }
      break;
    }

    case parse_type::DESCRIPTION:
      builder.attribute("description", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::RUNE_SPELL_NAME:
      builder.attribute("runeSpellName", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::WEIGHT:
      builder.attribute("weight", attribute_node.get<uint32_t>("<xmlattr>.value"));
      break;

    case parse_type::SHOW_COUNT:
      builder.attribute("showCount", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::ARMOR:
      builder.attribute("armor", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::DEFENSE:
      builder.attribute("defense", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::EXTRA_DEF:
      builder.attribute("extraDef", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::ATTACK:
      builder.attribute("attack", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::ATTACK_SPEED:
      builder.attribute("attackSpeed", attribute_node.get<uint32_t>("<xmlattr>.value"));
      break;

    case parse_type::ROTATE_TO:
      builder.attribute("rotateTo", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MOVEABLE:
      builder.attribute("moveable", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::BLOCK_PROJECTILE:
      builder.attribute("blockProjectile", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::PICKUPABLE:
      builder.attribute("pickupable", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::FORCE_SERIALIZE:
      builder.attribute("forceSerialize", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::FLOOR_CHANGE: {
      const auto &value = attribute_node.get_child("<xmlattr>.value");

      auto attr = builder.attribute("floorChange");
      if (not std::holds_alternative<boost::container::flat_set<std::string>>(attr)) {
        attr = boost::container::flat_set<std::string>{};
      }
      std::get<boost::container::flat_set<std::string>>(attr).insert(value.get_value<std::string>());
      builder.attribute("floorChange", std::move(attr));
      break;
    }

    case parse_type::CORPSE_TYPE:
      builder.attribute("corpseType", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::CONTAINER_SIZE:
      builder.attribute("containerSize", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::FLUID_SOURCE:
      builder.attribute("fluidSource", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::READABLE:
      // writeable implies readable
      if (builder.attribute("writeable").index() == 0) {
        builder.attribute("readable", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      }
      break;

    case parse_type::WRITEABLE:
      builder.attribute("writeable", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      // builder.attribute("readable", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      builder.attribute("readable", std::monostate{}); // writeable implies readable
      break;

    case parse_type::MAX_TEXT_LEN:
      builder.attribute("maxTextLen", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::WRITE_ONCE_ITEM_ID:
      builder.attribute("writeOnceItemId", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::WEAPON_TYPE:
      builder.attribute("weaponType", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::SLOT_TYPE:
      builder.attribute("slotType", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::AMMO_TYPE:
      builder.attribute("ammoType", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::SHOOT_TYPE:
      builder.attribute("shootType", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::EFFECT:
      builder.attribute("effect", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::RANGE:
      builder.attribute("range", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::STOP_DURATION:
      builder.attribute("stopDuration", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::DECAY_TO:
      builder.attribute("decayTo", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::TRANSFORM_EQUIP_TO:
      builder.attribute("transformEquipTo", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::TRANSFORM_DEEQUIP_TO:
      builder.attribute("transformDeEquipTo", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::DURATION: {
      const auto &value = attribute_node.get_optional<uint32_t>("<xmlattr>.value");
      if (value.has_value()) {
        builder.attribute("duration", std::make_pair(*value, *value));
      } else {
        const auto &minValue = attribute_node.get_child("<xmlattr>.minvalue");
        const auto &maxValue = attribute_node.get_child("<xmlattr>.maxvalue");

        builder.attribute("duration", std::make_pair(minValue.get_value<uint32_t>(), maxValue.get_value<uint32_t>()));
      }
      break;
    }

    case parse_type::SHOW_DURATION:
      builder.attribute("showDuration", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::CHARGES:
      builder.attribute("charges", attribute_node.get<uint32_t>("<xmlattr>.value"));
      break;

    case parse_type::SHOW_CHARGES:
      builder.attribute("showCharges", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SHOW_ATTRIBUTES:
      builder.attribute("showAttributes", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::HIT_CHANCE:
      builder.attribute("hitChance", attribute_node.get<int8_t>("<xmlattr>.value"));
      break;

    case parse_type::MAX_HIT_CHANCE:
      builder.attribute("maxHitChance", attribute_node.get<int8_t>("<xmlattr>.value"));
      break;

    case parse_type::INVISIBLE:
      builder.attribute("invisible", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SPEED:
      builder.attribute("speed", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::HEALTH_GAIN:
      builder.attribute("healthGain", attribute_node.get<uint32_t>("<xmlattr>.value"));
      break;

    case parse_type::HEALTH_TICKS:
      builder.attribute("healthTicks", attribute_node.get<uint32_t>("<xmlattr>.value"));
      break;

    case parse_type::MANA_GAIN:
      builder.attribute("manaGain", attribute_node.get<uint32_t>("<xmlattr>.value"));
      break;

    case parse_type::MANA_TICKS:
      builder.attribute("manaTicks", attribute_node.get<uint32_t>("<xmlattr>.value"));
      break;

    case parse_type::MANA_SHIELD:
      builder.attribute("manaShield", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SKILL_SWORD:
      builder.attribute("skillSword", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::SKILL_AXE:
      builder.attribute("skillAxe", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::SKILL_CLUB:
      builder.attribute("skillClub", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::SKILL_DIST:
      builder.attribute("skillDist", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::SKILL_FISH:
      builder.attribute("skillFish", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::SKILL_SHIELD:
      builder.attribute("skillShield", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::SKILL_FIST:
      builder.attribute("skillFist", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::MAX_HITPOINTS:
      builder.attribute("maxHitpoints", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MAX_HITPOINTS_PERCENT:
      builder.attribute("maxHitpointsPercent", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MAX_MANA_POINTS:
      builder.attribute("maxManaPoints", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MAX_MANA_POINTS_PERCENT:
      builder.attribute("maxManaPointsPercent", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MAGIC_POINTS:
      builder.attribute("magicPoints", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MAGIC_LEVEL_POINTS:
      builder.attribute("magicLevelPoints", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MAGIC_POINTS_PERCENT:
      builder.attribute("magicPointsPercent", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::CRITICAL_HIT_CHANCE:
      builder.attribute("criticalHitChance", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::CRITICAL_HIT_AMOUNT:
      builder.attribute("criticalHitAmount", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::LIFE_LEECH_CHANCE:
      builder.attribute("lifeLeechChance", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::LIFE_LEECH_AMOUNT:
      builder.attribute("lifeLeechAmount", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MANA_LEECH_CHANCE:
      builder.attribute("manaLeechChance", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::MANA_LEECH_AMOUNT:
      builder.attribute("manaLeechAmount", attribute_node.get<int32_t>("<xmlattr>.value"));
      break;

    case parse_type::FIELD_ABSORB_PERCENT_ENERGY:
      builder.attribute("fieldAbsorbPercentEnergy", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::FIELD_ABSORB_PERCENT_FIRE:
      builder.attribute("fieldAbsorbPercentFire", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::FIELD_ABSORB_PERCENT_EARTH:
      builder.attribute("fieldAbsorbPercentEarth", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_ALL:
      builder.attribute("absorbPercentAll", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_ELEMENTS:
      builder.attribute("absorbPercentElements", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_MAGIC:
      builder.attribute("absorbPercentMagic", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_ENERGY:
      builder.attribute("absorbPercentEnergy", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_FIRE:
      builder.attribute("absorbPercentFire", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_EARTH:
      builder.attribute("absorbPercentEarth", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_ICE:
      builder.attribute("absorbPercentIce", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_HOLY:
      builder.attribute("absorbPercentHoly", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_DEATH:
      builder.attribute("absorbPercentDeath", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_LIFE_DRAIN:
      builder.attribute("absorbPercentLifeDrain", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_MANA_DRAIN:
      builder.attribute("absorbPercentManaDrain", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_DROWN:
      builder.attribute("absorbPercentDrown", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_PHYSICAL:
      builder.attribute("absorbPercentPhysical", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_HEALING:
      builder.attribute("absorbPercentHealing", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::ABSORB_PERCENT_UNDEFINED:
      builder.attribute("absorbPercentUndefined", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_ALL:
      builder.attribute("reflectPercentAll", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_ELEMENTS:
      builder.attribute("reflectPercentElements", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_MAGIC:
      builder.attribute("reflectPercentMagic", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_ENERGY:
      builder.attribute("reflectPercentEnergy", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_FIRE:
      builder.attribute("reflectPercentFire", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_EARTH:
      builder.attribute("reflectPercentEarth", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_ICE:
      builder.attribute("reflectPercentIce", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_HOLY:
      builder.attribute("reflectPercentHoly", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_DEATH:
      builder.attribute("reflectPercentDeath", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_LIFE_DRAIN:
      builder.attribute("reflectPercentLifeDrain", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_MANA_DRAIN:
      builder.attribute("reflectPercentManaDrain", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_DROWN:
      builder.attribute("reflectPercentDrown", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_PHYSICAL:
      builder.attribute("reflectPercentPhysical", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_PERCENT_HEALING:
      builder.attribute("reflectPercentHealing", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_ALL:
      builder.attribute("reflectChanceAll", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_ELEMENTS:
      builder.attribute("reflectChanceElements", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_MAGIC:
      builder.attribute("reflectChanceMagic", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_ENERGY:
      builder.attribute("reflectChanceEnergy", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_FIRE:
      builder.attribute("reflectChanceFire", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_EARTH:
      builder.attribute("reflectChanceEarth", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_ICE:
      builder.attribute("reflectChanceIce", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_HOLY:
      builder.attribute("reflectChanceHoly", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_DEATH:
      builder.attribute("reflectChanceDeath", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_LIFE_DRAIN:
      builder.attribute("reflectChanceLifeDrain", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_MANA_DRAIN:
      builder.attribute("reflectChanceManaDrain", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_DROWN:
      builder.attribute("reflectChanceDrown", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_PHYSICAL:
      builder.attribute("reflectChancePhysical", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::REFLECT_CHANCE_HEALING:
      builder.attribute("reflectChanceHealing", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_ALL:
      builder.attribute("boostPercentAll", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_ELEMENTS:
      builder.attribute("boostPercentElements", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_MAGIC:
      builder.attribute("boostPercentMagic", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_ENERGY:
      builder.attribute("boostPercentEnergy", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_FIRE:
      builder.attribute("boostPercentFire", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_EARTH:
      builder.attribute("boostPercentEarth", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_ICE:
      builder.attribute("boostPercentIce", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_HOLY:
      builder.attribute("boostPercentHoly", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_DEATH:
      builder.attribute("boostPercentDeath", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_LIFE_DRAIN:
      builder.attribute("boostPercentLifeDrain", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_MANA_DRAIN:
      builder.attribute("boostPercentManaDrain", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_DROWN:
      builder.attribute("boostPercentDrown", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_PHYSICAL:
      builder.attribute("boostPercentPhysical", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;

    case parse_type::BOOST_PERCENT_HEALING:
      builder.attribute("boostPercentHealing", attribute_node.get<int16_t>("<xmlattr>.value"));
      break;
    // case parse_type::MAGIC_LEVEL_ENERGY:
    // 	break;
    // case parse_type::MAGIC_LEVEL_FIRE:
    // 	break;
    // case parse_type::MAGIC_LEVEL_EARTH:
    // 	break;
    // case parse_type::MAGIC_LEVEL_ICE:
    // 	break;
    // case parse_type::MAGIC_LEVEL_HOLY:
    // 	break;
    // case parse_type::MAGIC_LEVEL_DEATH:
    // 	break;
    // case parse_type::MAGIC_LEVEL_LIFE_DRAIN:
    // 	break;
    // case parse_type::MAGIC_LEVEL_MANA_DRAIN:
    // 	break;
    // case parse_type::MAGIC_LEVEL_DROWN:
    // 	break;
    // case parse_type::MAGIC_LEVEL_PHYSICAL:
    // 	break;
    // case parse_type::MAGIC_LEVEL_HEALING:
    // 	break;
    // case parse_type::MAGIC_LEVEL_UNDEFINED:
    // 	break;
    case parse_type::SUPPRESS_DRUNK:
      builder.attribute("suppressDrunk", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SUPPRESS_ENERGY:
      builder.attribute("suppressEnergy", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SUPPRESS_FIRE:
      builder.attribute("suppressFire", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SUPPRESS_POISON:
      builder.attribute("suppressPoison", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SUPPRESS_DROWN:
      builder.attribute("suppressDrown", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SUPPRESS_PHYSICAL:
      builder.attribute("suppressPhysical", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SUPPRESS_FREEZE:
      builder.attribute("suppressFreeze", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SUPPRESS_DAZZLE:
      builder.attribute("suppressDazzle", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::SUPPRESS_CURSE:
      builder.attribute("suppressCurse", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::FIELD: {
      builder.group(common::item_group::MAGIC_FIELD);
      builder.attribute("type", common::item_type_to_string(common::item_type::MAGIC_FIELD));

      common::Field f{attribute_node.get<std::string>("<xmlattr>.value")};
      for (const auto &[node_type, field_attribute_node] : attribute_node) {
        if (node_type != "attribute") {
          continue;
        }

        const auto &key = boost::algorithm::to_lower_copy(field_attribute_node.get<std::string>("<xmlattr>.key"));
        if (key == "initdamage" || key == "count" || key == "start" || key == "damage") {
          f.attribute(key, field_attribute_node.get<int32_t>("<xmlattr>.value"));
        } else if (key == "ticks") {
          f.attribute(key, field_attribute_node.get<uint32_t>("<xmlattr>.value"));
        } else {
          std::println(std::cerr, "[Warning] Unknown field attribute {:s} for item id {:d}\n", key, builder.server_id().value_or(0));
        }
      }
      builder.attribute("field", std::move(f));
      break;
    }

    case parse_type::REPLACEABLE:
      builder.attribute("replaceable", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::PARTNER_DIRECTION:
      builder.attribute("partnerDirection", attribute_node.get<std::string>("<xmlattr>.value"));
      break;

    case parse_type::LEVEL_DOOR:
      builder.attribute("levelDoor", attribute_node.get<uint32_t>("<xmlattr>.value"));
      break;

    case parse_type::MALE_TRANSFORM_TO:
    case parse_type::MALE_SLEEPER:
      builder.attribute("maleTransformTo", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::FEMALE_TRANSFORM_TO:
    case parse_type::FEMALE_SLEEPER:
      builder.attribute("femaleTransformTo", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::TRANSFORM_TO:
      builder.attribute("transformTo", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::DESTROY_TO:
      builder.attribute("destroyTo", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::ELEMENT_ICE:
      builder.attribute("elementIce", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::ELEMENT_EARTH:
      builder.attribute("elementEarth", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::ELEMENT_FIRE:
      builder.attribute("elementFire", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::ELEMENT_ENERGY:
      builder.attribute("elementEnergy", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::ELEMENT_DEATH:
      builder.attribute("elementDeath", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::ELEMENT_HOLY:
      builder.attribute("elementHoly", attribute_node.get<uint16_t>("<xmlattr>.value"));
      break;

    case parse_type::WALK_STACK:
      builder.attribute("walkStack", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::BLOCKING:
      builder.attribute("blocking", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    case parse_type::ALLOW_DIST_READ:
      builder.attribute("allowDistRead", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

      // case parse_type::STORE_ITEM:
      // 	break;

    case parse_type::WORTH:
      builder.attribute("worth", attribute_node.get<uint64_t>("<xmlattr>.value"));
      break;

    case parse_type::SUPPLY:
      builder.attribute("supply", attribute_node.get<bool>("<xmlattr>.value", bool_translator{}));
      break;

    default:
      // builder.attribute(parse_type_to_string(parse_type), value.get_value<std::string>());
      std::println(std::cerr, "[Warning] Unknown attribute {:s} for item id {:d}\n", key, builder.server_id().value_or(0));
      break;
    }
  }
}

} // namespace

void load_items(std::string_view filename, otb::ItemBuilders &builders) {
  using namespace boost::property_tree;

  ptree tree;
  read_xml(std::string{filename}, tree);

  const auto &items = tree.get_child("items");

  std::vector<common::ItemType> item_types;
  for (const auto &[node_type, item_node] : items) {
    if (node_type != "item") {
      continue;
    }

    const auto &name = item_node.get_optional<std::string>("<xmlattr>.name");
    const auto &article = item_node.get_optional<std::string>("<xmlattr>.article");
    const auto &plural = item_node.get_optional<std::string>("<xmlattr>.plural");
    const auto &editor_suffix = item_node.get_optional<std::string>("<xmlattr>.editorsuffix");

    for (auto [from_id, to_id] = parse_item_ids(item_node); from_id <= to_id; ++from_id) {
      auto &builder = builders[from_id];
      builder.server_id(from_id);

      if (name.has_value()) {
        builder.name(*name);
      }
      if (article.has_value()) {
        builder.article(*article);
      }
      if (plural.has_value()) {
        builder.plural_name(*plural);
      }
      if (editor_suffix.has_value()) {
        builder.editor_suffix(*editor_suffix);
      }
      parse_attributes(builder, item_node);
    }
  }
}

template <class... Ts> struct overloads : Ts... {
  using Ts::operator()...;
};

void save_items(std::ostream &os, const otb::ItemBuilders &builders) {
  using namespace boost::property_tree;

  ptree tree;
  ptree &items_node = tree.add("items", "");

  for (auto it = builders.begin(); it != builders.end();) {
    const auto &[from_id, builder] = *it;
    auto to_id = from_id;

    auto next = std::next(it);
    while (next != builders.end() && next->first == to_id + 1 && next->second == builder) {
      to_id = next->first;
      ++next;
    }
    it = next;

    if (!builder.name().has_value() && !builder.article().has_value() && !builder.plural_name().has_value() && builder.attributes().empty()) {
      continue;
    }

    ptree item_node;
    if (from_id != to_id) {
      item_node.add("<xmlattr>.fromid", std::to_string(from_id));
      item_node.add("<xmlattr>.toid", std::to_string(to_id));
    } else {
      item_node.add("<xmlattr>.id", std::to_string(from_id));
    }

    if (builder.article().has_value()) {
      item_node.add("<xmlattr>.article", *builder.article());
    }
    if (builder.name().has_value()) {
      item_node.add("<xmlattr>.name", *builder.name());
    }
    if (builder.plural_name().has_value()) {
      item_node.add("<xmlattr>.plural", *builder.plural_name());
    }
    if (builder.editor_suffix().has_value()) {
      item_node.add("<xmlattr>.editorsuffix", *builder.editor_suffix());
    }

    for (auto &&[key, value] : builder.attributes()) {
      std::visit(overloads{
                     [](std::monostate) {},
                     [&](const common::Field &f) {
                       ptree attribute_node;
                       attribute_node.add("<xmlattr>.key", key);
                       attribute_node.add("<xmlattr>.value", f.value());
                       for (auto &&[k, v] : f.attributes()) {
                         ptree field_attribute_node;
                         field_attribute_node.add("<xmlattr>.key", k);
                         std::visit(overloads{[&](auto &&v) { field_attribute_node.add("<xmlattr>.value", v); }}, v);
                         attribute_node.add_child("attribute", field_attribute_node);
                       }
                       item_node.add_child("attribute", attribute_node);
                     },
                     [&](const boost::container::flat_set<std::string> &v) {
                       for (const auto &str : v) {
                         ptree attribute_node;
                         attribute_node.add("<xmlattr>.key", key);
                         attribute_node.add("<xmlattr>.value", str);
                         item_node.add_child("attribute", attribute_node);
                       }
                     },
                     [&](const std::pair<uint32_t, uint32_t> &v) {
                       ptree attribute_node;
                       attribute_node.add("<xmlattr>.key", key);

                       const auto [minValue, maxValue] = v;
                       if (minValue == maxValue) {
                         attribute_node.add("<xmlattr>.value", minValue);
                       } else {
                         attribute_node.add("<xmlattr>.minvalue", minValue);
                         attribute_node.add("<xmlattr>.maxvalue", maxValue);
                       }

                       item_node.add_child("attribute", attribute_node);
                     },
                     [&](auto &&v) {
                       ptree attribute_node;
                       attribute_node.add("<xmlattr>.key", key);
                       attribute_node.add("<xmlattr>.value", v);
                       item_node.add_child("attribute", attribute_node);
                     },
                 },
                 value);
    }

    items_node.add_child("item", item_node);
  }

  write_xml(os, tree, {' ', 2});
}

} // namespace xml
