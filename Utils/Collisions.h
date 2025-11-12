#pragma once

#include "Vec.h"
#include "MathUtils.h"
#include <array>
#include <vector>
#include <limits>

namespace Collisions {
#pragma region helpers
	//project a set of vertices onto an axis and get back the min and max values
	template<size_t N>
	inline void ProjectVertices(const std::array<Vec2, N>& vertices, const Vec2& axis, float& min, float& max) {
		min = (std::numeric_limits<float>::max)();
		max = (std::numeric_limits<float>::lowest)();

		//we can just use the dot product as an approximation of the project, we don't need a full project just the min
		//and max values
		for (size_t i = 0; i < N; i++) {
			float proj = Math::Dot(vertices[i], axis);
			min = (std::min)(min, proj);
			max = (std::max)(max, proj);
		}
	}

	//Finds the closest point on a polygon into a circle
	template<size_t N>
	inline uint32_t ClosetPointToCircleOnPolygon(const Vec2& circleCenter, const std::array<Vec2, N>& vertices) {
		uint32_t result = -1;
		float min = (std::numeric_limits<float>::max)();

		for (uint32_t i = 0; i < vertices.size(); i++) {
			float distance = Math::Magnitude(vertices[i] - circleCenter);
			if (distance < min) {
				min = distance;
				result = i;
			}
		}

		return result;
	}

	//Projects a circle onto an axis
	inline void ProjectCircle(const Vec2& circleCenter, const float& circleRadius, const Vec2& axis, float& min, float& max) {
		//get the direction of the axis times the radius
		const Vec2 direction = Math::Normalized(axis) * circleRadius;

		//get the two points along the axis on either side of the circle
		const Vec2 p1 = circleCenter + direction;
		const Vec2 p2 = circleCenter - direction;

		//use the dot product to project them onto the axis
		min = Math::Dot(p1, axis);
		max = Math::Dot(p2, axis);

		//if the min and max numbers are inverted just swap them
		if (min > max) std::swap(min, max);
	}

	//Get the closest point on a line segment to another point in space
	inline Vec2 ClosestPointOnLine(const Vec2& target, const Vec2& lineEnd1, const Vec2& lineEnd2, float& squaredDistance) {
		const Vec2 end1To2 = lineEnd2 - lineEnd1;
		const Vec2 end1ToTarget = target - lineEnd1;

		const float projection = Math::Dot(end1ToTarget, end1To2);
		
		Vec2 closestPoint = Vec2();

		//t value for how far between end 1 and 2 it is, 0 or less is end1, 1 or more is end2, otherwise in between
		float t = projection / Math::MagnitudeSquared(end1To2);
		if (t <= 0.0f) closestPoint = lineEnd1;
		else if (t >= 1.0f) closestPoint = lineEnd2;
		else closestPoint = lineEnd1 + end1To2 * t;

		squaredDistance = Math::MagnitudeSquared(target - closestPoint);
		return closestPoint;
	}
#pragma endregion helpers

#pragma region detection
	//returns true if two axis aligned bounding boxes are colliding
	inline bool AABB(const Vec2& center1, const Vec2& size1, const Vec2& center2, const Vec2& size2) {
		return center1.x - 0.5f * size1.x <= center2.x + 0.5f * size2.x &&
			center1.x + 0.5f * size1.x >= center2.x - 0.5f * size2.x &&
			center1.y - 0.5f * size1.y <= center2.y + 0.5f * size2.y &&
			center1.y + 0.5f * size1.y >= center2.y - 0.5f * size2.y;
	}

	//returns true if a circle intersects another circle and gives extra information about the collision normal and depth
	inline bool CircleCircle(const Vec2& circleCenter1, const float& circleRadius1, const Vec2& circleCenter2, const float& circleRadius2, Vec2& normal, float& depth) {
		const float distance = Math::Magnitude(circleCenter2 - circleCenter1);
		const float radiiCombined = circleRadius1 + circleRadius2;

		normal = Vec2();
		depth = 0.0f;

		if (distance >= radiiCombined) {
			return false;
		}

		normal = Math::Normalized(circleCenter2 - circleCenter1);
		depth = radiiCombined - distance;
		return true;
	}

	//returns true if a polygon intersects another polygon (separating axis theorem) and gives back the normal and depth for collision resolution
	template<size_t N, size_t N2>
	inline bool PolygonPolygon(const Vec2& center1, const std::array<Vec2, N>& vertices1, const Vec2& center2, const std::array<Vec2, N2>& vertices2, Vec2& normal, float& depth) {
		normal = Vec2();
		depth = (std::numeric_limits<float>::max)();

		//if either polygon has less than 3 vertices (and thus 3 sides) return false as it is not a poly
		if (N < 3 || N2 < 3) return false;

		//now for the separating axis theorem we need to iterate over each edge, and check if there's a separation on
		//now for the separating axis theorem we need to iterate over each edge, and check if there's a separation on
		//an axis of it's normal
		//iterate over both shapes
		for (size_t i = 0; i < N + N2; i++) {
			//find the normal
			Vec2 tangent;
			if (i < N) tangent = vertices1[(i + 1) % N] - vertices1[i];
			else tangent = vertices2[((i - N) + 1) % N2] - vertices2[(i - N)];
			const Vec2 axis = Math::Normalized(Vec2(-tangent.y, tangent.x));

			//possible optimization: identify normals that are facing the same direction and skip duplicates

			//project onto the normal as a possible separating axis
			float min1 = 0.0f, max1 = 0.0f, min2 = 0.0f, max2 = 0.0f;
			ProjectVertices(vertices1, axis, min1, max1);
			ProjectVertices(vertices2, axis, min2, max2);

			//if there's any gaps in the minimums and maximums then there is an axis of separation so return false
			if (min1 > max2 || min2 > max1) return false;

			//get the depth of this axis
			const float axisDepth = (std::min)(max2 - min1, max1 - min2);
			//if the axis depth is lower than the lowest depth found save it and the axis as the collision normal
			if (axisDepth < depth) {
				depth = axisDepth;
				normal = axis;
			}
		}

		//sometimes the normal vector will be facing the wrong way so just adjust it if it is
		const Vec2 direction = center2 - center1;
		if (Math::Dot(direction, normal) < 0.0f) {
			normal *= -1.0f;
		}

		//if there is no separating axis found we can return true as they must be intersecting
		return true;
	}

	//returns true if a polygon intersects a circle (separating axis theorem) and gives back the normal and depth for collision resolution
	template<size_t N>
	inline bool CirclePolygon(const Vec2& circleCenter, const float& circleRadius, const Vec2& polygonCenter, const std::array<Vec2, N>& vertices, Vec2& normal, float& depth) {
		normal = Vec2();
		depth = (std::numeric_limits<float>::max)();

		const size_t vertCount = vertices.size();
		//if the polygon has less than 3 vertices (and thus 3 sides) return false as it is not a poly
		if (vertCount < 3) return false;

		//now for the separating axis theorem we need to iterate over each edge, and check if there's a separation on
		//an axis of it's normal
		//iterate over both shapes
		for (size_t i = 0; i < vertCount; i++) {
			//find the normal
			Vec2 tangent;
			tangent = vertices[(i + 1) % vertCount] - vertices[i];
			const Vec2 axis = Math::Normalized(Vec2(-tangent.y, tangent.x));

			//project onto the normal as a possible separating axis
			float min1 = 0.0f, max1 = 0.0f, min2 = 0.0f, max2 = 0.0f;
			ProjectVertices(vertices, axis, min1, max1);
			ProjectCircle(circleCenter, circleRadius, axis, min2, max2);

			//if there's any gaps in the minimums and maximums then there is an axis of separation so return false
			if (min1 > max2 || min2 > max1) return false;

			//get the depth of this axis
			const float axisDepth = (std::min)(max2 - min1, max1 - min2);
			//if the axis depth is lower than the lowest depth found save it and the axis as the collision normal
			if (axisDepth < depth) {
				depth = axisDepth;
				normal = axis;
			}
		}

		//one final test between the closet point and the circle center axis
		const uint32_t closetIndex = ClosetPointToCircleOnPolygon(circleCenter, vertices);
		const Vec2 closestPoint = vertices[closetIndex];
		const Vec2 axis = Math::Normalized(closestPoint - circleCenter);

		//project onto the normal as a possible separating axis
		float min1 = 0.0f, max1 = 0.0f, min2 = 0.0f, max2 = 0.0f;
		ProjectVertices(vertices, axis, min1, max1);
		ProjectCircle(circleCenter, circleRadius, axis, min2, max2);

		//get the depth of this axis
		const float axisDepth = (std::min)(max2 - min1, max1 - min2);
		//if the axis depth is lower than the lowest depth found save it and the axis as the collision normal
		if (axisDepth < depth) {
			depth = axisDepth;
			normal = axis;
		}

		//sometimes the normal vector will be facing the wrong way so just adjust it if it it
		const Vec2 direction = polygonCenter - circleCenter;
		if (Math::Dot(direction, normal) < 0.0f) {
			normal *= -1.0f;
		}

		//if there is no separating axis found we can return true as they must be intersecting
		return true;
	}
#pragma endregion detection

#pragma region ContactPoints
	inline Vec2 FindContactPoint(const Vec2& circle1Center, const float& circle1Radius, const Vec2& circle2Center) {
		const Vec2 direction = Math::Normalized(circle2Center - circle1Center);
		return circle1Center + direction * circle1Radius;
	}

	template<size_t N>
	inline Vec2 FindContactPoint(const Vec2& circleCenter, const std::array<Vec2, N>& vertices) {
		Vec2 point = Vec2();
		float minDistanceSquared = (std::numeric_limits<float>::max)();
		
		//loop over all of the sides of the polygon and find the closet point on the edges of the polygon to the center of the circle
		for (uint32_t i = 0; i < vertices.size(); i++) {
			float distanceSquared = (std::numeric_limits<float>::max)();
			Vec2 closetOnEdge = ClosestPointOnLine(circleCenter, vertices[i], vertices[(i + 1) % vertices.size()], distanceSquared);

			if (distanceSquared < minDistanceSquared) {
				minDistanceSquared = distanceSquared;
				point = closetOnEdge;
			}
		}

		return point;
	}

	template<size_t N> 
	inline uint32_t FindContactPoints(const std::array<Vec2, N>& vertices1, const std::array<Vec2, N>& vertices2, Vec2& contact1, Vec2& contact2) {
		contact1 = { NAN, NAN };
		contact2 = { NAN, NAN };
		uint32_t count = 0;
		float minDistanceSquared = (std::numeric_limits<float>::max)();

		//loop through all of the vertices of both shapes and compare to the edges of the opposite shape
		for (size_t i = 0; i < vertices1.size() + vertices2.size(); i++) {
			const bool shape1 = i < vertices1.size();
			const Vec2 vertex = (shape1) ? vertices1[i] : vertices2[i - vertices1.size()];

			const size_t innerSize = (shape1) ? vertices2.size() : vertices1.size();

			for (size_t j = 0; j < innerSize; j++) {
				const Vec2 end1 = (shape1) ? vertices2[j] : vertices1[j];
				const Vec2 end2 = (shape1) ? vertices2[(j+1) % vertices2.size()] : vertices1[(j + 1) % vertices1.size()];
				float distanceSquared = (std::numeric_limits<float>::max)();

				const Vec2 point = ClosestPointOnLine(vertex, end1, end2, distanceSquared);

				//if it is equally close there is a second contact point (which happens if there is overlap along parallel edges) 
				if (Math::CloseEnoughToBeEqual(distanceSquared, minDistanceSquared, 0.0005f)) {
					//make sure this isn't the rare case where a vertex on one shape is overlapping one on the other and falsely getting counting as 2 contact points
					if (!Math::CloseEnoughToBeEqual(point, contact1, 0.0005f)) {
						count = 2;
						contact2 = point;
					}
				}
				//otherwise if it is closer we only have 1 
				else if (distanceSquared < minDistanceSquared) {
					minDistanceSquared = distanceSquared;
					count = 1;
					contact1 = point;
				}
			}
		}

		//at the return the number of points we have
		return count;
	}

#pragma endregion ContactPoints
}
