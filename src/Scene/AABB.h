#pragma once

#include "Scene/Interval.h"

class AABB
{
    public:
        AABB() {}
        AABB(const Interval& x, const Interval& y, const Interval& z)
            : m_X(x), m_Y(y), m_Z(z) 
        {
        }
        AABB(const glm::vec3& min, const glm::vec3& max)
            : m_X(Interval(min.x, max.x)), m_Y(Interval(min.y, max.y)), m_Z(Interval(min.z, max.z))
        {
        }
        AABB(const AABB& a, const AABB& b)
            : m_X(Interval(a.X(), b.X())), m_Y(Interval(a.Y(), b.Y())), m_Z(Interval(a.Z(), b.Z()))
        {
        }

        const Interval& AxisInterval(int axis) const
        {
            switch(axis)
            {
                case 0: return m_X;
                case 1: return m_Y;
                case 2: return m_Z;
                default: throw std::out_of_range("Invalid axis");
            }
        }

        bool Hit(const Ray& ray, Interval t) const
        {
            const glm::vec3& origin = ray.Origin();
            const glm::vec3& direction = ray.Direction();

            for(int axis = 0; axis < 3; axis++)
            {
                const Interval& axisInterval = AxisInterval(axis);
                float invD = 1.0f / direction[axis];

                float t0 = (axisInterval.Min() - origin[axis]) * invD;
                float t1 = (axisInterval.Max() - origin[axis]) * invD;
                
                if(t0 < t1) 
                {
                    if(t0 > t.Min())
                        t = Interval(t0, t.Max());
                    if(t1 < t.Max())
                        t = Interval(t.Min(), t1);
                }
                else
                {
                    if(t1 > t.Min())
                        t = Interval(t1, t.Max());
                    if(t0 < t.Max())
                        t = Interval(t.Min(), t0);
                }

                if(t.Min() > t.Max())
                    return false;
            }
            return true;
        }
        int LongestAxis() const
        {
            if(m_X.Size() > m_Y.Size())
                return m_X.Size() > m_Z.Size() ? 0 : 2;
            else
                return m_Y.Size() > m_Z.Size() ? 1 : 2;
        }

        const Interval& X() const { return m_X; }
        const Interval& Y() const { return m_Y; }
        const Interval& Z() const { return m_Z; }

    private:
        Interval m_X;
        Interval m_Y;
        Interval m_Z;

    public:
        static const AABB Empty, Universe;
};

inline const AABB AABB::Empty = AABB(Interval::Empty, Interval::Empty, Interval::Empty);
inline const AABB AABB::Universe = AABB(Interval::Universe, Interval::Universe, Interval::Universe);
