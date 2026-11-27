#pragma once
// Interpolation math only (no engine headers), so it can be unit-tested on its own.
#include <windows.h> // SimpleMath needs RECT; already included by EnginePCH in the game build
#include <SimpleMath.h>
#include <deque>

namespace sm = DirectX::SimpleMath;

// One received transform and the server time it was simulated at.
struct NetSample
{
	double time;
	sm::Vector3 position;
	sm::Quaternion rotation;
};

// Where an entity was at time t: blended from the two samples around t,
// held at the oldest/newest sample outside that range. `samples` must not be empty.
inline NetSample SampleAt(const std::deque<NetSample>& samples, double t)
{
	if (t <= samples.front().time) return samples.front();
	if (t >= samples.back().time) return samples.back(); // no newer data yet: hold

	size_t i = 1;
	while (samples[i].time < t)
	{
		i++;
	}
	const NetSample& a = samples[i - 1];
	const NetSample& b = samples[i];
	const float alpha = static_cast<float>((t - a.time) / (b.time - a.time));

	return { t, sm::Vector3::Lerp(a.position, b.position, alpha), sm::Quaternion::Slerp(a.rotation, b.rotation, alpha) };
}
