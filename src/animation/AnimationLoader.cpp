#include "AnimationLoader.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

std::runtime_error parseError(const std::string& path, int lineNo, const std::string& message) {
	return std::runtime_error(path + ":" + std::to_string(lineNo) + ": " + message);
}

// Parses "<joint> <pitch> <yaw> <roll>" (token already extracted) into the keyframe
void parseJointRotation(Keyframe& keyframe, const std::string& token, std::istringstream& ss,
						const std::string& path, int lineNo) {
	BodyPart bp{};
	try {
		bp = bodyPartFromString(token);
	} catch (const std::exception&) {
		throw parseError(path, lineNo, "unknown keyword or joint name: " + token);
	}
	float p = 0.0F;
	float y = 0.0F;
	float r = 0.0F;
	if (!(ss >> p >> y >> r)) {
		throw parseError(path, lineNo, "expected '" + token + " <pitch> <yaw> <roll>'");
	}
	keyframe.rotations.at(bodyPartIndex(bp)) = Quaternion::fromEulerDegrees({p, y, r});
}

} // anonymous namespace

Animation AnimationLoader::loadFromFile(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("Cannot open animation file: " + path);
	}

	Animation anim;
	Keyframe* current = nullptr;

	anim.name = std::filesystem::path(path).stem().string();

	std::string line;
	int lineNo = 0;
	while (std::getline(file, line)) {
		++lineNo;

		// Trim whitespace on both ends (including a trailing CR from CRLF files)
		auto start = line.find_first_not_of(" \t\r");
		if (start == std::string::npos) {
			continue;
		}
		auto end = line.find_last_not_of(" \t\r");
		line = line.substr(start, end - start + 1);

		// Skip comments
		if (line[0] == '#') {
			continue;
		}

		std::istringstream ss(line);
		std::string token;
		ss >> token;

		if (token == "duration") {
			if (!(ss >> anim.duration) || anim.duration <= 0.0F) {
				throw parseError(path, lineNo, "duration must be a positive number");
			}
		} else if (token == "@keyframe") {
			anim.keyframes.emplace_back();
			current = &anim.keyframes.back();
			// Shoes are part of every pose, even when an older clip does not
			// explicitly animate the ankles. They still inherit the full leg motion.
			current->rotations.at(bodyPartIndex(BodyPart::LeftFoot)) = Quaternion{};
			current->rotations.at(bodyPartIndex(BodyPart::RightFoot)) = Quaternion{};
			if (!(ss >> current->time) || current->time < 0.0F) {
				throw parseError(path, lineNo, "@keyframe requires a non-negative time");
			}
		} else {
			if (current == nullptr) {
				throw parseError(path, lineNo, "joint rotation before the first @keyframe");
			}
			parseJointRotation(*current, token, ss, path, lineNo);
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
	if (anim.duration <= 0.0F) {
		throw std::runtime_error("Animation has zero duration: " + path);
	}
	if (anim.keyframes.back().time > anim.duration) {
		throw std::runtime_error("Keyframe time exceeds duration in: " + path);
	}

	return anim;
}
