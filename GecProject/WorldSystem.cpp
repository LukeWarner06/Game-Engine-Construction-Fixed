#include "WorldSystem.h"

void WorldSystem::AddObstacle(sf::Vector2f startingPosition, sf::Vector2f startingSize)
{
	m_obstacleCollection.emplace_back(startingPosition, startingSize);
}

void WorldSystem::DrawObstacles(GraphicsSystem& graphicsReference) const
{
	for (const auto& obstacle : m_obstacleCollection)
	{
		graphicsReference.DrawRectangle(obstacle.GetObstacle());
	}
}

bool WorldSystem::ObstacleCollision(const EntityClass& entityReference) const
{
	for (const auto& obstacle : m_obstacleCollection)
	{
		if (entityReference.GetOverlappingState(obstacle.GetObstacleCollision()))
		{
			return true;
		}
	}

	return false;
}

sf::Vector2f WorldSystem::ResolveCollision(sf::Vector2f previousDinosaurPosition, sf::Vector2f newDinosaurPosition, const EntityClass& entityReference, bool& isGrounded) const
{
	float xMovement = newDinosaurPosition.x - previousDinosaurPosition.x;
	const float xMovementAllowance = 0.01f;
	float yMovement = newDinosaurPosition.y - previousDinosaurPosition.y;

	float newTopBound = entityReference.GetCollider().GetTopEdge() + yMovement;
	float newBottomBound = entityReference.GetCollider().GetBottomEdge() + yMovement;

	float newLeftBound = entityReference.GetCollider().GetLeftEdge() + xMovement;
	float newRightBound = entityReference.GetCollider().GetRightEdge() + xMovement;

	for (const auto& obstacle : m_obstacleCollection)
	{
		if (newBottomBound > obstacle.GetObstacleCollision().GetTopEdge() && newTopBound < obstacle.GetObstacleCollision().GetBottomEdge())
		{
			if (xMovement > 0 && entityReference.GetCollider().GetRightEdge() <= obstacle.GetObstacleCollision().GetLeftEdge() + xMovementAllowance && entityReference.GetCollider().GetRightEdge() + xMovement > obstacle.GetObstacleCollision().GetLeftEdge())
			{
				float dinosaurOverlap = entityReference.GetCollider().GetRightEdge() + xMovement - obstacle.GetObstacleCollision().GetLeftEdge();
				newDinosaurPosition.x = newDinosaurPosition.x - dinosaurOverlap;
			}

			if (xMovement < 0 && entityReference.GetCollider().GetLeftEdge() >= obstacle.GetObstacleCollision().GetRightEdge() - xMovementAllowance && entityReference.GetCollider().GetLeftEdge() + xMovement < obstacle.GetObstacleCollision().GetRightEdge())
			{
				float dinosaurOverlap = entityReference.GetCollider().GetLeftEdge() + xMovement - obstacle.GetObstacleCollision().GetRightEdge();
				newDinosaurPosition.x = newDinosaurPosition.x - dinosaurOverlap;
			}
		}

		if (newRightBound > obstacle.GetObstacleCollision().GetLeftEdge() && newLeftBound < obstacle.GetObstacleCollision().GetRightEdge())
		{
			if (entityReference.GetCollider().GetBottomEdge() <= obstacle.GetObstacleCollision().GetTopEdge() && newBottomBound >= obstacle.GetObstacleCollision().GetTopEdge())
			{
				float yOverlap = newBottomBound - obstacle.GetObstacleCollision().GetTopEdge();

				newDinosaurPosition.y -= yOverlap;
				isGrounded = true;
			}
		}
	}

	return sf::Vector2f(newDinosaurPosition);
}