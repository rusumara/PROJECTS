<?php

namespace App\Services;

use App\Models\Character;

class DamageCalculator
{
    public function calculate(Character $attacker, Character $defender): int
    {
        $damage = $attacker->getStrength() - $defender->getDefence();

        return max(0, $damage);
    }
}
