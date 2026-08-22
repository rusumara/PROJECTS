<?php

namespace App\Skills;

class MagicArmour implements SkillInterface
{
    private const CHANCE = 15;

    public function activate(): bool
    {
        return random_int(1, 100) <= self::CHANCE;
    }
}
