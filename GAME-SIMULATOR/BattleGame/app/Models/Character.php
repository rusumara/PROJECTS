<?php

namespace App\Models;

abstract class Character
{
    protected int $health;
    protected int $strength;
    protected int $defence;
    protected int $speed;
    protected int $luck;

    public function __construct(
        int $health,
        int $strength,
        int $defence,
        int $speed,
        int $luck
    ) {
        $this->health = $health;
        $this->strength = $strength;
        $this->defence = $defence;
        $this->speed = $speed;
        $this->luck = $luck;
    }

    public function getHealth(): int
    {
        return $this->health;
    }

    public function getStrength(): int
    {
        return $this->strength;
    }

    public function getDefence(): int
    {
        return $this->defence;
    }

    public function getSpeed(): int
    {
        return $this->speed;
    }

    public function getLuck(): int
    {
        return $this->luck;
    }

    public function takeDamage(int $damage): void
    {
        $this->health -= $damage;

        if ($this->health < 0) {
            $this->health = 0;
        }
    }

    public function isAlive(): bool
    {
        return $this->health > 0;
    }

    public function isLucky(): bool
    {
        return random_int(1, 100) <= $this->luck;
    }
}
