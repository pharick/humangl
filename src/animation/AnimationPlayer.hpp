#ifndef ANIMATIONPLAYER_HPP
#define ANIMATIONPLAYER_HPP

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "AnimationTypes.hpp"

class AnimationPlayer {
public:
	void loadAnimation(const std::string& path);

	void play(const std::string& name, bool loop);
	void pause();
	void resume();
	void stop();
	void setLoop(bool loop);

	[[nodiscard]] std::optional<RotationMap> update(float dt);

	[[nodiscard]] bool isPlaying() const;
	[[nodiscard]] bool isPaused() const;
	[[nodiscard]] const std::string& currentName() const;
	[[nodiscard]] std::vector<std::string> animationNames() const;

private:
	static RotationMap interpolate_(const Animation& anim, float time);
	static Vec3 slerpRotation_(const Vec3& degreesA, const Vec3& degreesB, float t);

	std::unordered_map<std::string, Animation> clips_;
	const Animation* active_ = nullptr;
	float currentTime_ = 0.0F;
	bool playing_ = false;
	bool paused_ = false;
	bool loop_ = false;
};

#endif // ANIMATIONPLAYER_HPP
