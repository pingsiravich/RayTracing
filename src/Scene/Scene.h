#pragma once

#include "Scene/Hittable.h"
#include "Scene/BVH.h"

class Scene
{
    public:
        void Add(std::shared_ptr<Hittable> object) 
        { 
            m_World.Add(std::move(object));
            m_BVH.reset();
        }
        void BuildBVH() 
        {
            if (m_World.Objects().empty())
                return;
            //m_World = HittableList(std::make_shared<BVHNode>(m_World));
			HittableList objects = m_World;
			m_BVH = std::make_shared<BVHNode>(objects);
        }
		const Hittable& World(bool useBVH) const
        {
            if (useBVH && m_BVH)
                return *m_BVH;
            return m_World; 
        }

    private:
		HittableList m_World;
        std::shared_ptr<BVHNode> m_BVH;
};