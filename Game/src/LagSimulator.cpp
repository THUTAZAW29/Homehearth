#include "EnginePCH.h"
#include "LagSimulator.h"

bool LagSimulator::Intercept(const message<GameMsg>& msg, double now)
{
	if (!IsActive() || msg.header.id != GameMsg::Game_Snapshot)
		return false;

	std::uniform_real_distribution<float> unit(0.0f, 1.0f);
	if (unit(m_rng) * 100.0f < lossPercent)
		return true; // dropped

	const double delay = (latencyMs + unit(m_rng) * jitterMs) / 1000.0;
	m_pending.push_back({ now + delay, msg });
	return true;
}
