#include "EnginePCH.h"
#include "SnapshotInterpolation.h"

namespace
{
	constexpr size_t MAX_SAMPLES = 8;            // ~130 ms of history at 60 Hz
	constexpr double SERVER_TICK = 1.0 / 60.0;   // server snapshot rate (Stats tickrate)
	constexpr double CLOCK_RESYNC = 0.25;        // snap the clock if it is this far off
	constexpr double CLOCK_CORRECTION = 0.05;    // otherwise nudge it this much per packet
}

void SnapshotInterpolator::OnServerTime(double serverTime)
{
	// The local clock runs on its own between packets (see Update) and is only nudged
	// toward the server, so one late or early packet does not make entities jump.
	if (!m_hasClock || std::abs(serverTime - m_clock) > CLOCK_RESYNC)
	{
		m_clock = serverTime;
		m_hasClock = true;
	}
	else
	{
		m_clock += (serverTime - m_clock) * CLOCK_CORRECTION;
	}
}

void SnapshotInterpolator::AddSample(Entity e, const comp::Transform& received, double serverTime)
{
	// Scale and collider flags are not interpolated; keep them up to date directly.
	comp::Transform* t = e.GetComponent<comp::Transform>();
	if (!t)
	{
		t = e.AddComponent<comp::Transform>(received);
	}
	t->scale = received.scale;
	t->syncColliderScale = received.syncColliderScale;

	comp::NetInterpolation* interp = e.GetComponent<comp::NetInterpolation>();
	if (!interp)
	{
		interp = e.AddComponent<comp::NetInterpolation>();
	}
	auto& samples = interp->samples;

	if (!samples.empty())
	{
		// UDP can deliver packets out of order or twice: never go back in time.
		if (serverTime <= samples.back().time)
			return;

		// The server only sends entities that changed. After a gap the entity was standing
		// still, so add a "hold" sample one tick earlier; otherwise it would slowly slide
		// across the whole gap instead of starting to move when it really did.
		if (serverTime - samples.back().time > 2.0 * SERVER_TICK)
		{
			NetSample hold = samples.back();
			hold.time = serverTime - SERVER_TICK;
			samples.push_back(hold);
		}
	}

	samples.push_back({ serverTime, received.position, received.rotation });
	while (samples.size() > MAX_SAMPLES)
	{
		samples.pop_front();
	}
}

void SnapshotInterpolator::Update(float dt, Scene& scene)
{
	m_entityCount = 0;
	m_holdingCount = 0;
	if (!m_hasClock)
		return;

	m_clock += dt; // keep the clock running while disabled, so re-enabling does not jump
	if (!m_enabled)
		return;

	const double renderTime = m_clock - m_delay;

	scene.ForEachComponent<comp::Transform, comp::NetInterpolation>([&](Entity e, comp::Transform& t, comp::NetInterpolation& interp)
		{
			if (interp.samples.empty())
				return;

			m_entityCount++;
			if (renderTime >= interp.samples.back().time)
				m_holdingCount++; // no newer data yet: frozen on the last sample

			const auto s = SampleAt(interp.samples, renderTime);
			t.position = s.position;
			t.rotation = s.rotation;
		});
}

void SnapshotInterpolator::SetEnabled(bool enabled, Scene& scene)
{
	m_enabled = enabled;
	// Old samples are stale once we stop collecting them.
	scene.GetRegistry()->clear<comp::NetInterpolation>();
}
