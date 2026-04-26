#ifndef ANIMATIONLOADER_HPP
#define ANIMATIONLOADER_HPP

#include <string>

#include "AnimationTypes.hpp"

class AnimationLoader {
public:
	static Animation loadFromFile(const std::string& path);
};

#endif // ANIMATIONLOADER_HPP
