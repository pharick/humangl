#ifndef ANIMATIONPLAYER_HPP
#define ANIMATIONPLAYER_HPP

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "AnimationTypes.hpp"

class AnimationPlayer {
public:
	explicit AnimationPlayer(const std::string& directory);

	void play(const std::string& name);
	void pause();
	void stop();
	void seek(float time);

	[[nodiscard]] std::optional<RotationMap> update(float dt);

	[[nodiscard]] bool isPlaying() const;
	[[nodiscard]] const std::string& currentName() const;
	[[nodiscard]] float currentTime() const;
	[[nodiscard]] float currentDuration() const;
	[[nodiscard]] std::vector<std::string> animationNames() const;

	void renderGui();

private:
	void loadAnimation_(const std::string& path);
	static RotationMap interpolate_(const Animation& anim, float time);
	static Quaternion slerpRotation_(const Quaternion& a, const Quaternion& b, float t);

	std::unordered_map<std::string, Animation> clips_;
	const Animation* active_ = nullptr;
	float currentTime_ = 0.0F;
	bool playing_ = false;
	bool paused_ = false;
	float speed_ = 1.0F;
	int selectedClip_ = 0;
};

#endif // ANIMATIONPLAYER_HPP
