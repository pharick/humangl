#include "AnimationPlayer.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <set>

#include <imgui.h>

#include "AnimationLoader.hpp"
#include "math/Quaternion.hpp"

AnimationPlayer::AnimationPlayer(const std::string& directory) {
	for (const auto& entry : std::filesystem::directory_iterator(directory)) {
		if (entry.is_regular_file() && entry.path().extension() == ".anim") {
			loadAnimation_(entry.path().string());
		}
	}
}

void AnimationPlayer::loadAnimation_(const std::string& path) {
	Animation anim = AnimationLoader::loadFromFile(path);
	std::string name = anim.name;
	clips_.emplace(std::move(name), std::move(anim));
}

void AnimationPlayer::play(const std::string& name) {
	auto it = clips_.find(name);
	if (it == clips_.end()) {
		return;
	}
	active_ = &it->second;
	currentTime_ = 0.0F;
	playing_ = true;
	paused_ = false;
}

void AnimationPlayer::pause() {
	paused_ = true;
}

void AnimationPlayer::stop() {
	active_ = nullptr;
	currentTime_ = 0.0F;
	playing_ = false;
	paused_ = false;
}

void AnimationPlayer::seek(float time) {
	if (active_ != nullptr) {
		currentTime_ = std::clamp(time, 0.0F, active_->duration);
		paused_ = true;
	}
}

std::optional<RotationMap> AnimationPlayer::update(float dt) {
	if (!playing_ || active_ == nullptr) {
		return std::nullopt;
	}

	if (!paused_) {
		currentTime_ += dt * speed_;
		if (currentTime_ >= active_->duration) {
			currentTime_ = std::fmod(currentTime_, active_->duration);
		}
	}

	return interpolate_(*active_, currentTime_);
}

bool AnimationPlayer::isPlaying() const {
	return playing_;
}

const std::string& AnimationPlayer::currentName() const {
	static const std::string empty;
	if (active_ == nullptr) {
		return empty;
	}
	return active_->name;
}

float AnimationPlayer::currentTime() const {
	return currentTime_;
}

float AnimationPlayer::currentDuration() const {
	if (active_ == nullptr) {
		return 0.0F;
	}
	return active_->duration;
}

std::vector<std::string> AnimationPlayer::animationNames() const {
	std::vector<std::string> names;
	names.reserve(clips_.size());
	for (const auto& [name, _] : clips_) {
		names.push_back(name);
	}
	std::ranges::sort(names);
	return names;
}

void AnimationPlayer::renderGui() {
	const auto names = animationNames();
	if (!names.empty()) {
		std::vector<const char*> items;
		items.reserve(names.size());
		for (const auto& n : names) {
			items.push_back(n.c_str());
		}
		if (ImGui::Combo("Clip", &selectedClip_, items.data(), static_cast<int>(items.size()))) {
			stop();
		}
	}

	bool playing = isPlaying();

	ImGui::SliderFloat("Speed", &speed_, 0.1F, 3.0F, "%.1fx");

	if (playing) {
		float time = currentTime_;
		float duration = currentDuration();
		if (ImGui::SliderFloat("Time", &time, 0.0F, duration, "%.2fs")) {
			seek(time);
		}

		if (paused_) {
			if (ImGui::Button("Start")) {
				paused_ = false;
			}
		} else {
			if (ImGui::Button("Pause")) {
				pause();
			}
		}
		ImGui::TextUnformatted(
			("Playing: " + currentName() + (paused_ ? " (paused)" : "")).c_str());
	} else {
		if (ImGui::Button("Start")) {
			if (!names.empty()) {
				play(names[static_cast<std::size_t>(selectedClip_)]);
			}
		}
	}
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
	Quaternion qa = Quaternion::fromEulerDegrees(degreesA);
	Quaternion qb = Quaternion::fromEulerDegrees(degreesB);
	return Quaternion::slerp(qa, qb, t).toEulerDegrees();
}
