<?php

namespace App\Models;

use App\Skills\MagicArmour;
use App\Skills\RapidFire;

class Hero extends Character
{
    private array $skills = [];

    public function __construct(
        int $health,
        int $strength,
        int $defence,
        int $speed,
        int $luck
    ) {
        parent::__construct(
            $health,
            $strength,
            $defence,
            $speed,
            $luck
        );

        $this->skills = [
            new RapidFire(),
            new MagicArmour(),
        ];
    }

    public function addSkill(object $skill): void
    {
        $this->skills[] = $skill;
    }

    public function getSkills(): array
    {
        return $this->skills;
    }
    public function hasRapidFire(): bool
    {
        foreach ($this->skills as $skill) {
            if ($skill instanceof \App\Skills\RapidFire) {
                return $skill->activate();
            }
        }

        return false;
    }

    public function hasMagicArmour(): bool
    {
        foreach ($this->skills as $skill) {
            if ($skill instanceof \App\Skills\MagicArmour) {
                return $skill->activate();
            }
        }

        return false;
    }
}
