<?php

namespace App\Http\Controllers;

use App\Services\BattleService;

use App\Models\Battle;
class BattleController extends Controller
{
    public function index(BattleService $battleService)
    {
        $battle = $battleService->startBattle();

        return view('battle', [
            'battle' => $battle
        ]);
    }
    public function history()
    {
        $battles = Battle::latest()->get();

        return view('history', compact('battles'));
    }
}
