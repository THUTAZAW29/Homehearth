// Self-check for SampleAt (snapshot interpolation math). Not part of the game build.
// Build & run from the repo root in an "x64 Native Tools Command Prompt for VS 2022":
//   cl /nologo /std:c++17 /EHsc /I ThirdParty/DirectXTK/include Game/tests/SnapshotInterpolationTest.cpp && SnapshotInterpolationTest.exe
#include "../src/SnapshotSample.h"
#include <cassert>
#include <cmath>
#include <cstdio>

static bool Near(float a, float b) { return std::abs(a - b) < 1e-4f; }

int main()
{
	const sm::Quaternion id(0, 0, 0, 1);  // literals instead of Identity/Up: no DirectXTK.lib needed
	const sm::Vector3 up(0, 1, 0);
	std::deque<NetSample> s = {
		{ 1.0, { 0, 0, 0 }, id },
		{ 2.0, { 10, 0, 0 }, id },
		{ 3.0, { 10, 0, 20 }, id },
	};

	assert(Near(SampleAt(s, 0.5).position.x, 0.0f));    // before the oldest: hold oldest
	assert(Near(SampleAt(s, 1.5).position.x, 5.0f));    // halfway between samples 1 and 2
	assert(Near(SampleAt(s, 2.0).position.x, 10.0f));   // exactly on a sample
	assert(Near(SampleAt(s, 2.25).position.z, 5.0f));   // a quarter of the way to sample 3
	assert(Near(SampleAt(s, 9.0).position.z, 20.0f));   // after the newest: hold newest

	std::deque<NetSample> one = { { 1.0, { 3, 4, 5 }, id } };
	assert(Near(SampleAt(one, 1.5).position.y, 4.0f));  // a single sample is simply held

	// Rotation: halfway between 0 and 90 degrees around Y is 45 degrees
	std::deque<NetSample> rot = {
		{ 0.0, {}, id },
		{ 1.0, {}, sm::Quaternion::CreateFromAxisAngle(up, DirectX::XM_PIDIV2) },
	};
	const sm::Quaternion half = SampleAt(rot, 0.5).rotation;
	const sm::Quaternion expect = sm::Quaternion::CreateFromAxisAngle(up, DirectX::XM_PIDIV4);
	assert(Near(half.y, expect.y) && Near(half.w, expect.w));

	std::puts("SnapshotInterpolation: all checks passed");
	return 0;
}
