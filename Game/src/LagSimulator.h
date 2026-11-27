#pragma once
#include "EnginePCH.h"
#include "Client.h"
#include <random>

/*
	Debug tool: makes incoming snapshots behave like a bad network (delay, jitter, loss)
	so interpolation can be tested and recorded on one PC, where localhost is perfect.
	Only Game_Snapshot (the UDP stream) is affected; reliable TCP messages pass through.
*/
class LagSimulator
{
public:
	float latencyMs = 0.0f;   // added to every packet
	float jitterMs = 0.0f;    // random extra delay 0..jitterMs (also reorders packets)
	float lossPercent = 0.0f; // chance a packet is dropped

	bool IsActive() const { return latencyMs > 0.0f || jitterMs > 0.0f || lossPercent > 0.0f; }

	// Returns true if the message was held back (or dropped) and must not be handled now.
	bool Intercept(const message<GameMsg>& msg, double now);

	// Hands every held message whose delay is over to handler.
	template<typename F>
	void Release(double now, F&& handler)
	{
		for (size_t i = 0; i < m_pending.size();)
		{
			if (m_pending[i].releaseTime <= now)
			{
				message<GameMsg> msg = std::move(m_pending[i].msg);
				m_pending[i] = std::move(m_pending.back());
				m_pending.pop_back();
				handler(msg);
			}
			else
			{
				i++;
			}
		}
	}

private:
	struct Pending
	{
		double releaseTime;
		message<GameMsg> msg;
	};
	std::vector<Pending> m_pending;
	std::mt19937 m_rng{ std::random_device{}() };
};
