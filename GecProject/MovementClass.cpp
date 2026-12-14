#include "MovementClass.h"



MovementClass::MovementClass(float dinosaurHeight, float jumpVerticalVelocity, float gravity, float movementSpeed) : m_jumpVerticalVelocity(jumpVerticalVelocity),
																																																											  m_gravity(gravity),
																																																											  m_MovementSpeed(movementSpeed)
{
	m_startingDinosaurY = dinosaurHeight;
}

void MovementClass::RequestJump()
{
	if (m_isGrounded)
	{
		m_isGrounded = false;
		m_currentVerticalVelocity = m_jumpVerticalVelocity;
	}
	else
	{

	}
}

sf::Vector2f MovementClass::MovementUpdate(sf::Vector2f currentPosition, sf::Vector2f direction, sf::Time elapsedTime)
{
	if (direction.length() > 0)
	{
		direction = direction.normalized();
		currentPosition += direction * m_MovementSpeed * elapsedTime.asSeconds();
	}

	if (!m_isGrounded)
	{
		m_currentVerticalVelocity += m_gravity * elapsedTime.asSeconds();
		currentPosition.y += m_currentVerticalVelocity * elapsedTime.asSeconds();

		if (currentPosition.y >= m_startingDinosaurY)
		{
			currentPosition.y = m_startingDinosaurY;
			m_currentVerticalVelocity = m_groundedVerticalVelocity;
			m_isGrounded = true;
		}
	}

	return currentPosition;
}

bool MovementClass::GetGroundedState()
{
	return m_isGrounded;
}

void MovementClass::MovementStateUpdate(bool hasLanded)
{
	m_isGrounded = hasLanded;

	if (m_isGrounded)
	{
		m_currentVerticalVelocity = m_groundedVerticalVelocity;
	}
}


