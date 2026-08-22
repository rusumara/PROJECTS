<?php

namespace App\Services;

use App\Models\Hero;
use App\Models\Monster;

class RandomStatsGenerator
{
    public function createHero(): Hero
    {
        return new Hero(
            random_int(65, 100), // Health
            random_int(75, 90),  // Strength
            random_int(40, 50),  // Defence
            random_int(40, 50),  // Speed
            random_int(10, 20)   // Luck
        );
    }

    public function createMonster(): Monster
    {
        return new Monster(
            random_int(50, 80), // Health
            random_int(55, 80), // Strength
            random_int(50, 70), // Defence
            random_int(40, 60), // Speed
            random_int(30, 45)  // Luck
        );
    }
}
