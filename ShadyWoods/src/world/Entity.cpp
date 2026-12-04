#include "world/Entity.h"

#include <utility>

Entity::Entity(std::string name) : name_(std::move(name)) {}
