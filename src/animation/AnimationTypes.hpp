#ifndef ANIMATIONTYPES_HPP
#define ANIMATIONTYPES_HPP

#include <string>
#include <vector>

#include "Human.hpp"

struct Keyframe {
	float time = 0.0F;
	RotationMap rotations;
};

struct Animation {
	std::string name;
	float duration = 0.0F;
	std::vector<Keyframe> keyframes;
};

#endif // ANIMATIONTYPES_HPP
