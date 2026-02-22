#include "AnimationPlayer.hpp"

#include <algorithm>
#include <cmath>
#include <set>

#include "AnimationLoader.hpp"
#include "math/Mat4.hpp"
#include "math/Quaternion.hpp"

void AnimationPlayer::loadAnimation(const std::string& path) {
	Animation anim = AnimationLoader::loadFromFile(path);
	std::string name = anim.name;
	clips_.emplace(std::move(name), std::move(anim));
}

void AnimationPlayer::play(const std::string& name, bool loop) {
	auto it = clips_.find(name);
	if (it == clips_.end()) {
		return;
	}
	active_ = &it->second;
	currentTime_ = 0.0F;
	playing_ = true;
	paused_ = false;
	loop_ = loop;
}

void AnimationPlayer::pause() {
	if (playing_) {
		paused_ = true;
	}
}

void AnimationPlayer::resume() {
	if (playing_) {
		paused_ = false;
	}
}

void AnimationPlayer::stop() {
	active_ = nullptr;
	currentTime_ = 0.0F;
	playing_ = false;
	paused_ = false;
}

void AnimationPlayer::setLoop(bool loop) {
	loop_ = loop;
}

std::optional<RotationMap> AnimationPlayer::update(float dt) {
	if (!playing_ || active_ == nullptr) {
		return std::nullopt;
	}

	if (!paused_) {
		currentTime_ += dt;

		if (currentTime_ >= active_->duration) {
			if (loop_) {
				currentTime_ = std::fmod(currentTime_, active_->duration);
			} else {
				currentTime_ = active_->duration;
				playing_ = false;
			}
		}
	}

	return interpolate_(*active_, currentTime_);
}

bool AnimationPlayer::isPlaying() const {
	return playing_;
}

bool AnimationPlayer::isPaused() const {
	return paused_;
}

const std::string& AnimationPlayer::currentName() const {
	static const std::string empty;
	if (active_ == nullptr) {
		return empty;
	}
	return active_->name;
}

std::vector<std::string> AnimationPlayer::animationNames() const {
	std::vector<std::string> names;
	names.reserve(clips_.size());
	for (const auto& [name, _] : clips_) {
		names.push_back(name);
	}
	std::ranges::sort(names.begin(), names.end());
	return names;
}

RotationMap AnimationPlayer::interpolate_(const Animation& anim, float time) {
	const auto& kfs = anim.keyframes;

	// Find bracket: last keyframe with time <= current time
	std::size_t beforeIdx = 0;
	for (std::size_t i = 0; i < kfs.size(); ++i) {
		if (kfs[i].time <= time) {
			beforeIdx = i;
		}
	}

	// Determine the "after" keyframe
	std::size_t afterIdx = beforeIdx + 1;
	bool wrapping = false;
	if (afterIdx >= kfs.size()) {
		// Past the last keyframe — wrap to first for smooth looping
		afterIdx = 0;
		wrapping = true;
	}

	const Keyframe& before = kfs[beforeIdx];
	const Keyframe& after = kfs[afterIdx];

	// Compute interpolation factor
	float t = 0.0F;
	if (wrapping) {
		float gap = anim.duration - before.time + after.time;
		if (gap > 0.0F) {
			t = (time - before.time) / gap;
		}
	} else {
		float gap = after.time - before.time;
		if (gap > 0.0F) {
			t = (time - before.time) / gap;
		}
	}
	t = std::clamp(t, 0.0F, 1.0F);

	// Collect all joints present in either keyframe
	std::set<BodyPart> joints;
	for (const auto& [bp, _] : before.rotations) {
		joints.insert(bp);
	}
	for (const auto& [bp, _] : after.rotations) {
		joints.insert(bp);
	}

	// Interpolate each joint
	RotationMap result;
	Vec3 zero;
	for (BodyPart bp : joints) {
		auto itA = before.rotations.find(bp);
		auto itB = after.rotations.find(bp);
		const Vec3& a = (itA != before.rotations.end()) ? itA->second : zero;
		const Vec3& b = (itB != after.rotations.end()) ? itB->second : zero;
		result[bp] = slerpRotation_(a, b, t);
	}

	return result;
}

Vec3 AnimationPlayer::slerpRotation_(const Vec3& degreesA, const Vec3& degreesB, float t) {
	Quaternion qa = Quaternion::fromEuler(Mat4::radians(degreesA.x), Mat4::radians(degreesA.y),
										  Mat4::radians(degreesA.z));
	Quaternion qb = Quaternion::fromEuler(Mat4::radians(degreesB.x), Mat4::radians(degreesB.y),
										  Mat4::radians(degreesB.z));

	Quaternion qi = Quaternion::slerp(qa, qb, t);

	// Extract Euler angles (ZYX convention matching fromEuler)
	float pitch = Mat4::degrees(std::atan2(2.0F * (qi.w * qi.x + qi.y * qi.z),
										   1.0F - (2.0F * (qi.x * qi.x + qi.y * qi.y))));
	float yaw =
		Mat4::degrees(std::asin(std::clamp(2.0F * (qi.w * qi.y - qi.z * qi.x), -1.0F, 1.0F)));
	float roll = Mat4::degrees(std::atan2(2.0F * (qi.w * qi.z + qi.x * qi.y),
										  1.0F - (2.0F * (qi.y * qi.y + qi.z * qi.z))));

	return {pitch, yaw, roll};
}
