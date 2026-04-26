#include "AnimationLoader.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>

std::string AnimationLoader::nameFromPath_(const std::string& path) {
	auto slash = path.find_last_of('/');
	std::size_t nameStart = (slash == std::string::npos) ? 0 : slash + 1;
	std::string name = path.substr(nameStart);
	auto dot = name.find_last_of('.');
	if (dot != std::string::npos) {
		name = name.substr(0, dot);
	}
	return name;
}

Animation AnimationLoader::loadFromFile(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("Cannot open animation file: " + path);
	}

	Animation anim;
	Keyframe* current = nullptr;

	anim.name = nameFromPath_(path);

	std::string line;
	while (std::getline(file, line)) {
		// Skip leading whitespace
		auto start = line.find_first_not_of(" \t");
		if (start == std::string::npos) {
			continue;
		}
		line = line.substr(start);

		// Skip comments and empty lines
		if (line.empty() || line[0] == '#') {
			continue;
		}

		std::istringstream ss(line);
		std::string token;
		ss >> token;

		if (token == "duration") {
			ss >> anim.duration;
		} else if (token == "@keyframe") {
			anim.keyframes.emplace_back();
			current = &anim.keyframes.back();
			ss >> current->time;
		} else if (current != nullptr) {
			// Joint rotation line: <joint> <pitch> <yaw> <roll>
			float p = 0.0F;
			float y = 0.0F;
			float r = 0.0F;
			ss >> p >> y >> r;
			BodyPart bp = bodyPartFromString(token);
			current->rotations.at(bodyPartIndex(bp)) = Quaternion::fromEulerDegrees({p, y, r});
		}
	}

	if (anim.keyframes.empty()) {
		throw std::runtime_error("No keyframes in: " + path);
	}

	std::ranges::sort(anim.keyframes,
					  [](const Keyframe& a, const Keyframe& b) { return a.time < b.time; });

	if (anim.duration <= 0.0F) {
		anim.duration = anim.keyframes.back().time;
	}

	return anim;
}
