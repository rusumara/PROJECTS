<?php

namespace App\Models;

use Illuminate\Database\Eloquent\Model;

class Battle extends Model
{
    protected $fillable = [

        'winner',

        'hero_stats',

        'monster_stats',

        'turns',

    ];

    protected $casts = [

        'hero_stats' => 'array',

        'monster_stats' => 'array',

        'turns' => 'array',

    ];
}
