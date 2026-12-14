#pragma once

#include <SFML/Graphics.hpp>

class MovementClass
{
public:
    MovementClass(float dinosaurHeight, float jumpVerticalVelocity, float gravity, float movementSpeed);

    void RequestJump();

    sf::Vector2f MovementUpdate(sf::Vector2f currentPosition, sf::Vector2f direction, sf::Time elapsedTime);

    bool GetGroundedState();

    void MovementStateUpdate(bool hasLanded);

private:
	sf::Vector2f m_dinosaurPosition = { 400, 450 };

    float m_groundedVerticalVelocity = 0.f;
    float m_currentVerticalVelocity = 0.f;
    float m_jumpVerticalVelocity;

    float m_gravity;

    float m_startingDinosaurY = m_dinosaurPosition.y;

    bool m_isGrounded = true;

    float m_MovementSpeed;
};