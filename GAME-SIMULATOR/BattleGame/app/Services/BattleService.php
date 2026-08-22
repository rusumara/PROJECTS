<?php

namespace App\Services;

use App\Models\Character;
use App\Models\Hero;
use App\Models\Monster;
use App\Models\Battle;

class BattleService
{
    private RandomStatsGenerator $generator;
    private DamageCalculator $damageCalculator;

    public function __construct(
        RandomStatsGenerator $generator,
        DamageCalculator $damageCalculator
    ) {
        $this->generator = $generator;
        $this->damageCalculator = $damageCalculator;
    }

    public function startBattle(): array
    {
        $hero = $this->generator->createHero();
        $monster = $this->generator->createMonster();

        $heroStats = [
            'health'   => $hero->getHealth(),
            'strength' => $hero->getStrength(),
            'defence'  => $hero->getDefence(),
            'speed'    => $hero->getSpeed(),
            'luck'     => $hero->getLuck(),
        ];

        $monsterStats = [
            'health'   => $monster->getHealth(),
            'strength' => $monster->getStrength(),
            'defence'  => $monster->getDefence(),
            'speed'    => $monster->getSpeed(),
            'luck'     => $monster->getLuck(),
        ];

        [$attacker, $defender] = $this->determineFirstAttacker(
            $hero,
            $monster
        );

        $turns = [];

        for ($round = 1; $round <= 15; $round++) {

            if (!$hero->isAlive() || !$monster->isAlive()) {
                break;
            }

            $turns[] = [
                'type'  => 'round',
                'round' => $round,
                'text'  => "========== Round {$round} ==========",
            ];

            // First attack

            $result = $this->performAttack(
                $attacker,
                $defender
            );

            $turns[] = array_merge(
                [
                    'type'  => 'attack',
                    'round' => $round,
                ],
                $result
            );

            // Rapid Fire

            if (
                $attacker instanceof Hero &&
                $attacker->hasRapidFire() &&
                $defender->isAlive()
            ) {

                $result = $this->performAttack(
                    $attacker,
                    $defender,
                    'Rapid Fire'
                );

                $turns[] = array_merge(
                    [
                        'type'  => 'attack',
                        'round' => $round,
                    ],
                    $result
                );
            }

            [$attacker, $defender] = [
                $defender,
                $attacker
            ];
        }

        $winner = "Draw";

        if ($hero->isAlive() && !$monster->isAlive()) {

            $winner = "Hero";

        } elseif (!$hero->isAlive() && $monster->isAlive()) {

            $winner = "Monster";

        }


        Battle::create([

            'winner' => $winner,

            'hero_stats' => $heroStats,

            'monster_stats' => $monsterStats,

            'turns' => $turns,

        ]);

        return [

            'heroStats' => $heroStats,

            'monsterStats' => $monsterStats,

            'turns' => $turns,

            'winner' => $winner,

        ];


    }

    private function determineFirstAttacker(
        Hero $hero,
        Monster $monster
    ): array {

        if ($hero->getSpeed() > $monster->getSpeed()) {
            return [$hero, $monster];
        }

        if ($monster->getSpeed() > $hero->getSpeed()) {
            return [$monster, $hero];
        }

        if ($hero->getLuck() >= $monster->getLuck()) {
            return [$hero, $monster];
        }

        return [$monster, $hero];
    }

/**
 * Executes one attack and returns all information
 * needed by the frontend animation.
 */
private function performAttack(
    Character $attacker,
    Character $defender,
    ?string $triggeringSkill = null
): array {

    $attackerSide = $attacker instanceof Hero
        ? 'hero'
        : 'monster';

    $defenderSide = $defender instanceof Hero
        ? 'hero'
        : 'monster';

    $skills = [];

    if ($triggeringSkill !== null) {
        $skills[] = $triggeringSkill;
    }

    /*
    |--------------------------------------------------------------------------
    | Lucky (Miss)
    |--------------------------------------------------------------------------
    */

    if ($defender->isLucky()) {

        return [

            'attacker' => $attackerSide,

            'defender' => $defenderSide,

            'miss' => true,

            'damage' => 0,

            'critical' => false,

            'skill' => empty($skills)
                ? null
                : implode(' + ', $skills),

            'healthBefore' => $defender->getHealth(),

            'healthAfter' => $defender->getHealth(),

            'text' =>
                class_basename($defender)
                . " dodged the attack!",

        ];

    }

    /*
    |--------------------------------------------------------------------------
    | Damage
    |--------------------------------------------------------------------------
    */

    $damage = $this->damageCalculator
        ->calculate($attacker, $defender);

    $healthBefore = $defender->getHealth();

    /*
    |--------------------------------------------------------------------------
    | Magic Armour
    |--------------------------------------------------------------------------
    */

    if (
        $defender instanceof Hero &&
        $defender->hasMagicArmour()
    ) {

        $damage = (int) floor($damage / 2);

        $skills[] = 'Magic Armour';

    }

    $defender->takeDamage($damage);

    $healthAfter = $defender->getHealth();

    /*
    |--------------------------------------------------------------------------
    | Critical Hit
    |--------------------------------------------------------------------------
    */

    $critical = $damage >= 25;

    /*
    |--------------------------------------------------------------------------
    | Battle Text
    |--------------------------------------------------------------------------
    */

    $text = "";

    if (in_array('Magic Armour', $skills, true)) {

        $text .= "Magic Armour activated! ";

    }

    if (in_array('Rapid Fire', $skills, true)) {

        $text .= "Rapid Fire! ";

    }

    $text .=
        class_basename($attacker)
        . " attacks "
        . class_basename($defender)
        . " for "
        . $damage
        . " damage.";

    /*
    |--------------------------------------------------------------------------
    | Return
    |--------------------------------------------------------------------------
    */

    return [

        'attacker' => $attackerSide,

        'defender' => $defenderSide,

        'damage' => $damage,

        'miss' => false,

        'critical' => $critical,

        'skill' => empty($skills)
            ? null
            : implode(' + ', $skills),

        'healthBefore' => $healthBefore,

        'healthAfter' => $healthAfter,

        'text' => $text,

    ];

}

}
