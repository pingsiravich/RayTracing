#pragma once

#include "Scene/Hittable.h"
#include "Scene/BVH.h"

class Scene
{
    public:
        void Add(std::shared_ptr<Hittable> object) { m_World.Add(std::move(object)); }
        void BuildBVH() 
        {
            if (m_World.Objects().empty())
                return;
            m_World = HittableList(std::make_shared<BVHNode>(m_World));
        }
		const HittableList& World() const { return m_World; }

    private:
		HittableList m_World;
};