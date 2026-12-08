#include "EntityClass.h"



EntityClass::EntityClass(sf::Vector2f initialEntityOrigin, sf::Vector2f initialEntityPosition, sf::Vector2f initialEntityBodyOffset, sf::Vector2f initialEntityCollision) : entityOrigin(initialEntityOrigin),
                                                                                                                                                                                  entityPosition(initialEntityPosition),
                                                                                                                                                                                  entityBodyOffset(initialEntityBodyOffset),
                                                                                                                                                                                  entityCollision(entityPosition + (entityBodyOffset - entityOrigin) * 0.5f, initialEntityCollision)
{

}

sf::Vector2f EntityClass::GetPosition()
{
    return entityPosition;
}

void EntityClass::SetPosition(sf::Vector2f newPosition)
{
    entityPosition = newPosition;
    entityCollision.SetCollisionPosition(newPosition + (entityBodyOffset - entityOrigin) * 0.5f);
}

bool EntityClass::GetOverlappingState(const RectangleCollision& collision) const
{
    return entityCollision.Intersect(collision);
}

const RectangleCollision& EntityClass::GetCollider() const
{
    return entityCollision;
}
