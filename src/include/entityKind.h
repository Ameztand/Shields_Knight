#pragma once

#include <cstddef>//size_t

enum class EntityKind {
	Null,
	Card,
	Player,
	COUNT
};

inline constexpr size_t kEntityKindCount = (size_t)EntityKind::COUNT;
