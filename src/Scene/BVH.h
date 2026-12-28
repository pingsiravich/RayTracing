#pragma once

#include <algorithm>
#include "Scene/Hittable.h"

class BVHNode : public Hittable
{
	public:
        BVHNode(HittableList& list)
            : BVHNode(list.Objects(), 0, list.Objects().size())
        {
        }
        BVHNode(std::vector<std::shared_ptr<Hittable>>& objects, size_t start, size_t end)
        {
            AABB boundingBox = AABB::Empty;
            for (size_t i = start; i < end; i++)
                boundingBox = AABB(boundingBox, objects[i]->BoundingBox());

            int axis = boundingBox.LongestAxis();
            auto comparator = (axis == 0) ? BoxCompareX : (axis == 1) ? BoxCompareY : BoxCompareZ;

            size_t objectSpan = end - start;
            if (objectSpan == 1)
                m_Left = m_Right = objects[start];
            else if (objectSpan == 2)
            {
                m_Left = objects[start];
                m_Right = objects[start + 1];
            }
            else
            {
                std::sort(objects.begin() + start, objects.begin() + end, comparator);
                size_t mid = start + objectSpan / 2;
                m_Left = std::make_shared<BVHNode>(objects, start, mid);
                m_Right = std::make_shared<BVHNode>(objects, mid, end);
            }

            m_BoundingBox = AABB(m_Left->BoundingBox(), m_Right->BoundingBox());
        }

        bool Hit(const Ray& r, Interval interval, HitRecord& hitRecord) const
        {
            if (!m_BoundingBox.Hit(r, interval))
                return false;

            bool hitLeft = m_Left->Hit(r, interval, hitRecord);
            bool hitRight = m_Right->Hit(r, Interval(interval.Min(), hitLeft ? hitRecord.t : interval.Max()), hitRecord);

            return hitLeft || hitRight;
        }

        virtual AABB BoundingBox() const { return m_BoundingBox; }

	private:
        static bool BoxCompare(const std::shared_ptr<Hittable>& a, const std::shared_ptr<Hittable>& b, int axis)
        {
            const Interval IntervalA = a->BoundingBox().AxisInterval(axis);
            const Interval IntervalB = b->BoundingBox().AxisInterval(axis);
            return IntervalA.Min() < IntervalB.Min();
        }
        static bool BoxCompareX(const std::shared_ptr<Hittable>& a, const std::shared_ptr<Hittable>& b) { return BoxCompare(a, b, 0); }
        static bool BoxCompareY(const std::shared_ptr<Hittable>& a, const std::shared_ptr<Hittable>& b) { return BoxCompare(a, b, 1); }
        static bool BoxCompareZ(const std::shared_ptr<Hittable>& a, const std::shared_ptr<Hittable>& b) { return BoxCompare(a, b, 2); }

		AABB m_BoundingBox;
		std::shared_ptr<Hittable> m_Left;
		std::shared_ptr<Hittable> m_Right;
};