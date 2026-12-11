#include "Enemy.h"
#include <cmath>

Enemy::Enemy(Vector2 pos, float s)
    : position(pos), size(s)
{
}

Enemy::~Enemy()
{
}

void Enemy::Respawn(Vector2 spawnPos)
{
    position = spawnPos;
    velocity = { 0.0f, 0.0f };
    state = EnemyState::Falling;
    trapTimer = 0.0f;
    isAlive = true;
}

bool Enemy::CollidesWithSolid(Rectangle rect, const std::vector<Tile*>& map) const
{
    for (const Tile* t : map)
    {
        if (!t || !t->GetIsActive()) continue;

        TileType type = t->GetType();
        if (type == TileType::Wall || type == TileType::Brick)
        {
            if (CheckCollisionRecs(rect, t->GetBoxCollider()))
            {
                return true;
            }
        }
    }
    return false;
}

const Tile* Enemy::GetOverlappingStairs(Rectangle rect, const std::vector<Tile*>& map) const
{
    Rectangle probe = { rect.x, rect.y - 4.0f, rect.width, rect.height + 8.0f };

    for (const Tile* t : map)
    {
        if (!t || !t->GetIsActive()) continue;
        if (t->GetType() == TileType::Stairs)
        {
            if (CheckCollisionRecs(probe, t->GetBoxCollider()))
            {
                return t;
            }
        }
    }
    return nullptr;
}

bool Enemy::HasSupportBelow(const std::vector<Tile*>& map) const
{
    Rectangle footProbe = { position.x + 2.0f, position.y + size, size - 4.0f, 4.0f };
    for (const Tile* t : map)
    {
        if (!t || !t->GetIsActive()) continue;

        TileType type = t->GetType();
        if (type == TileType::Wall || type == TileType::Brick || type == TileType::Stairs)
        {
            if (CheckCollisionRecs(footProbe, t->GetBoxCollider()))
            {
                return true;
            }
        }
    }
    return false;
}

const Tile* Enemy::GetOverlappingInactiveBrick(Rectangle rect, const std::vector<Tile*>& map) const
{
    for (const Tile* t : map)
    {
        if (!t) continue;
        if (t->GetType() == TileType::Brick && !t->GetIsActive())
        {
            if (CheckCollisionRecs(rect, t->GetBoxCollider()))
            {
                return t;
            }
        }
    }
    return nullptr;
}

void Enemy::Update(Vector2 playerPos, const std::vector<Tile*>& map, float dt)
{
    if (!isAlive) return;

    Rectangle currentRect = GetRect();

    // 1. Revisar si un ladrillo cavado acaba de reaparecer sobre el enemigo
    for (const Tile* t : map)
    {
        if (!t) continue;
        if (t->GetType() == TileType::Brick && t->GetIsActive())
        {
            if (CheckCollisionRecs(currentRect, t->GetBoxCollider()))
            {
                isAlive = false;
                return;
            }
        }
    }

    // 2. Estado atrapado en hueco cavado
    if (state == EnemyState::TrappedInPit)
    {
        velocity = { 0.0f, 0.0f };
        trapTimer += dt;
        if (trapTimer >= maxTrapTime)
        {
            trapTimer = 0.0f;
            state = EnemyState::EscapingPit;
        }
        return;
    }

    // 3. Estado saliendo del hueco cavado
    if (state == EnemyState::EscapingPit)
    {
        velocity.x = 0.0f;
        velocity.y = -climbSpeed;

        Rectangle nextY = { position.x, position.y + velocity.y, size, size };
        if (!CollidesWithSolid(nextY, map))
        {
            position.y += velocity.y;
            if (GetOverlappingInactiveBrick(GetRect(), map) == nullptr)
            {
                velocity.y = 0.0f;
                state = EnemyState::Chase;
            }
        }
        else
        {
            velocity.y = 0.0f;
            state = EnemyState::TrappedInPit;
        }
        return;
    }

    // 4. Comprobar escaleras para subir o bajar hacia el jugador
    const Tile* stairs = GetOverlappingStairs(currentRect, map);
    float dyPlayer = playerPos.y - position.y;
    bool wantsClimb = (stairs != nullptr) && (std::fabs(dyPlayer) > 4.0f);

    if (wantsClimb)
    {
        state = EnemyState::Climbing;
        float stairCenterX = stairs->GetPosition().x;
        float diffX = stairCenterX - position.x;

        if (std::fabs(diffX) > 3.0f)
        {
            velocity.x = (diffX > 0.0f) ? moveSpeed : -moveSpeed;
            Rectangle nextX = { position.x + velocity.x, position.y, size, size };
            if (!CollidesWithSolid(nextX, map))
            {
                position.x += velocity.x;
            }
            else
            {
                velocity.x = 0.0f;
            }
        }
        else
        {
            Rectangle centered = { stairCenterX, position.y, size, size };
            if (!CollidesWithSolid(centered, map))
            {
                position.x = stairCenterX;
            }
            velocity.x = 0.0f;
        }

        Rectangle probeUp = { position.x, position.y - climbSpeed, size, size };
        Rectangle probeDown = { position.x, position.y + climbSpeed, size, size };
        bool canGoUp = !CollidesWithSolid(probeUp, map);
        bool canGoDown = !CollidesWithSolid(probeDown, map);

        if (dyPlayer < 0.0f)
        {
            // Jugador arriba: subir si se puede; si está bloqueado arriba y hay escalera/paso abajo, bajar para rodear
            if (canGoUp)
            {
                velocity.y = -climbSpeed;
                position.y += velocity.y;
                return;
            }
            else if (canGoDown)
            {
                velocity.y = climbSpeed;
                position.y += velocity.y;
                return;
            }
        }
        else
        {
            // Jugador abajo: bajar si se puede; si no, subir
            if (canGoDown)
            {
                velocity.y = climbSpeed;
                position.y += velocity.y;
                return;
            }
            else if (canGoUp)
            {
                velocity.y = -climbSpeed;
                position.y += velocity.y;
                return;
            }
        }

        // Sin movimiento vertical posible en este punto: salir de Climbing y avanzar en X
        velocity.y = 0.0f;
        state = EnemyState::Chase;
    }
    else if (state == EnemyState::Climbing)
    {
        velocity.y = 0.0f;
        state = EnemyState::Chase;
    }

    // 5. Movimiento horizontal: buscar escalera cercana si el jugador está en otro piso
    float targetX = playerPos.x;
    if (std::fabs(dyPlayer) > 10.0f)
    {
        const Tile* nearestStairs = nullptr;
        float bestScore = 999999.0f;

        for (const Tile* t : map)
        {
            if (!t || !t->GetIsActive() || t->GetType() != TileType::Stairs) continue;

            float sx = t->GetPosition().x;
            float sy = t->GetPosition().y;
            float distY = std::fabs(sy - position.y);

            if (distY > 45.0f) continue;

            float score = std::fabs(sx - position.x) + distY * 1.5f;
            if (score < bestScore)
            {
                bestScore = score;
                nearestStairs = t;
            }
        }

        if (nearestStairs != nullptr)
        {
            targetX = nearestStairs->GetPosition().x;
        }
    }

    float dxTarget = targetX - position.x;
    if (std::fabs(dxTarget) > 4.0f)
    {
        velocity.x = (dxTarget > 0.0f) ? moveSpeed : -moveSpeed;
    }
    else
    {
        velocity.x = 0.0f;
    }

    Rectangle nextX = { position.x + velocity.x, position.y, size, size };
    if (!CollidesWithSolid(nextX, map))
    {
        position.x += velocity.x;
    }
    else
    {
        velocity.x = 0.0f;
    }

    // 6. Gravedad y colisión vertical
    if (!HasSupportBelow(map))
    {
        state = EnemyState::Falling;
        velocity.y += gravity;
        if (velocity.y > 10.0f) velocity.y = 10.0f;

        Rectangle nextY = { position.x, position.y + velocity.y, size, size };
        if (!CollidesWithSolid(nextY, map))
        {
            position.y += velocity.y;

            if (GetOverlappingInactiveBrick(GetRect(), map) != nullptr)
            {
                velocity.y = 0.0f;
                trapTimer = 0.0f;
                state = EnemyState::TrappedInPit;
            }
        }
        else
        {
            for (const Tile* t : map)
            {
                if (!t || !t->GetIsActive()) continue;
                TileType type = t->GetType();
                if (type == TileType::Wall || type == TileType::Brick)
                {
                    if (CheckCollisionRecs(nextY, t->GetBoxCollider()))
                    {
                        position.y = t->GetBoxCollider().y - size;
                        break;
                    }
                }
            }
            velocity.y = 0.0f;
            state = EnemyState::Chase;
        }
    }
    else
    {
        velocity.y = 0.0f;
        if (state == EnemyState::Falling)
        {
            state = EnemyState::Chase;
        }
    }
}

void Enemy::Draw() const
{
    if (!isAlive) return;

    Color bodyColor = MAROON;
    if (state == EnemyState::TrappedInPit) bodyColor = ORANGE;
    else if (state == EnemyState::Climbing) bodyColor = YELLOW;

    DrawRectangleV(position, { size, size }, bodyColor);
}