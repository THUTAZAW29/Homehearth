#pragma once
#include "EnginePCH.h"
#include "SnapshotSample.h"

/*
	Client-side snapshot interpolation.

	The server sends entity transforms ~60 times a second over UDP. Writing them
	straight into comp::Transform makes remote players and enemies stutter whenever
	packets arrive late, bunched together, or not at all.

	Instead, every snapshot is stored with the server time it was simulated at, and
	entities are drawn slightly in the past (renderTime = estimated server time - delay),
	blending between the two snapshots around renderTime. A short delay (default 100 ms)
	hides network jitter and a lost packet or two at the cost of showing remote objects
	that much later.
*/

namespace ecs::component // aliased as comp:: in Components.h
{
	// Recent network samples for one entity (client only).
	struct NetInterpolation
	{
		std::deque<NetSample> samples; // oldest first
	};
}

class SnapshotInterpolator
{
public:
	// Call once for every snapshot packet, before its entities are added.
	void OnServerTime(double serverTime);

	// Store a received transform instead of applying it immediately.
	void AddSample(Entity e, const comp::Transform& received, double serverTime);

	// Move every interpolated entity to where it was at renderTime.
	void Update(float dt, Scene& scene);

	bool IsEnabled() const { return m_enabled; }
	void SetEnabled(bool enabled, Scene& scene);
	void SetDelay(float seconds) { m_delay = seconds; }
	float GetDelay() const { return m_delay; }

	// From the last Update: entities being interpolated, and how many had no newer
	// sample to move toward (if that is most of them, the delay is too short for the network).
	int GetEntityCount() const { return m_entityCount; }
	int GetHoldingCount() const { return m_holdingCount; }

private:
	int m_entityCount = 0;
	int m_holdingCount = 0;
	bool m_enabled = true;
	float m_delay = 0.1f;   // how far in the past entities are drawn (seconds)
	double m_clock = 0.0;   // client's estimate of the current server time
	bool m_hasClock = false;
};
