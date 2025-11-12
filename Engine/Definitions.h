#pragma once
#include <memory>
#include <bitset>

#define DEBUGDRAW 1

template<typename T>
using sptr = std::shared_ptr<T>;

template<typename T>
using uptr = std::unique_ptr<T>;

const size_t MAX_ENTITIES = 5000;

typedef size_t EntityID;

constexpr EntityID INVALID_ENTITY = MAX_ENTITIES + 1;

const size_t MAX_COMPONENTS = 32;
typedef std::bitset<MAX_COMPONENTS> ComponentMask;

struct Entity {
	EntityID id;
	ComponentMask mask;

	Entity() : id(INVALID_ENTITY), mask(0) { mask.reset(); };
	Entity(EntityID id) : id(id), mask(0) { mask.reset(); };
	Entity(EntityID id, ComponentMask mask) : id(id), mask(mask) {};

};

inline bool operator<(const Entity& lhs, const Entity& rhs) {
	return lhs.id < rhs.id;
}
inline bool operator>(const Entity& lhs, const Entity& rhs) {
	return lhs.id > rhs.id;
}
inline bool operator==(const Entity& lhs, const Entity& rhs) {
	return lhs.id == rhs.id;
}
inline bool operator!=(const Entity& lhs, const Entity& rhs) {
	return lhs.id != rhs.id;
}

enum class ShapeType {
	Circle = 0,
	Box = 1
};