#pragma once

#include "Scene/Common.h"

class Interval
{
	public:
		Interval()
			: m_Min(infinity), m_Max(-infinity)
		{
		}
		Interval(float min, float max)
			: m_Min(min), m_Max(max)
		{
		}
		Interval(const Interval& a, const Interval& b)
			: m_Min(std::min(a.Min(), b.Min())), m_Max(std::max(a.Max(), b.Max()))
		{
		}

		float Min() const { return m_Min; }
		float Max() const { return m_Max; }
		float Size() const { return m_Max - m_Min; }
		bool Contains(float value) const { return value >= m_Min && value <= m_Max; }
		bool Surrounds(float value) const { return value > m_Min && value < m_Max; }
		float Clamp(float x) const 
		{
			if (x < m_Min)
				return m_Min;
			if (x > m_Max)
				return m_Max;
			return x;
		}
		Interval Expand(float delta) const
		{
			float padding = delta / 2.0f;
			return Interval(m_Min - padding, m_Max + padding);
		}

		static const Interval Empty;
		static const Interval Universe;

	private:
		float m_Min, m_Max;
};

inline const Interval Interval::Empty = Interval(infinity, -infinity);
inline const Interval Interval::Universe = Interval(-infinity, infinity);