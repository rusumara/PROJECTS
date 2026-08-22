@extends('layout')

@section('title', 'Battle')

@section('content')

    <div class="battle-container">

        <!-- ROUND -->

        <div class="round-container">

            <div id="roundBadge" class="round-badge">
                ⚔ ROUND 1 ⚔
            </div>

        </div>

        <!-- ARENA -->

        <div class="battlefield">

            <!-- HERO -->

            <div class="fighter hero" id="heroCard">

                <div class="fighter-name">

                    KRATOS

                </div>

                <div class="hp-wrapper">

                    <div class="hp-text">

                        HP

                        <span id="heroHPText">

                        {{ $battle['heroStats']['health'] }}

                    </span>

                        /

                        {{ $battle['heroStats']['health'] }}

                    </div>

                    <div class="hp-bar">

                        <div
                            id="heroFill"
                            class="hp-fill">
                        </div>

                    </div>

                </div>

                <div class="sprite-wrapper">

                    <img
                        id="heroSprite"
                        class="fighter-sprite"
                        src="{{ asset('images/hero.png') }}"
                        alt="Kratos">

                </div>

                <div class="stats">

                    <div class="stat">

                        <span>⚔</span>

                        <strong>

                            {{ $battle['heroStats']['strength'] }}

                        </strong>

                    </div>

                    <div class="stat">

                        <span>🛡</span>

                        <strong>

                            {{ $battle['heroStats']['defence'] }}

                        </strong>

                    </div>

                    <div class="stat">

                        <span>⚡</span>

                        <strong>

                            {{ $battle['heroStats']['speed'] }}

                        </strong>

                    </div>

                    <div class="stat">

                        <span>🍀</span>

                        <strong>

                            {{ $battle['heroStats']['luck'] }}%

                        </strong>

                    </div>

                </div>

            </div>

            <!-- CENTER -->

            <div class="battle-center">

                <div class="vs">

                    VS

                </div>

            </div>

            <!-- MONSTER -->

            <div class="fighter monster" id="monsterCard">

                <div class="fighter-name">

                    FOREST DEMON

                </div>

                <div class="hp-wrapper">

                    <div class="hp-text">

                        HP

                        <span id="monsterHPText">

                        {{ $battle['monsterStats']['health'] }}

                    </span>

                        /

                        {{ $battle['monsterStats']['health'] }}

                    </div>

                    <div class="hp-bar">

                        <div
                            id="monsterFill"
                            class="hp-fill">
                        </div>

                    </div>

                </div>

                <div class="sprite-wrapper">

                    <img
                        id="monsterSprite"
                        class="fighter-sprite"
                        src="{{ asset('images/monster.png') }}"
                        alt="Monster">

                </div>

                <div class="stats">

                    <div class="stat">

                        <span>⚔</span>

                        <strong>

                            {{ $battle['monsterStats']['strength'] }}

                        </strong>

                    </div>

                    <div class="stat">

                        <span>🛡</span>

                        <strong>

                            {{ $battle['monsterStats']['defence'] }}

                        </strong>

                    </div>

                    <div class="stat">

                        <span>⚡</span>

                        <strong>

                            {{ $battle['monsterStats']['speed'] }}

                        </strong>

                    </div>

                    <div class="stat">

                        <span>🍀</span>

                        <strong>

                            {{ $battle['monsterStats']['luck'] }}%

                        </strong>

                    </div>

                </div>

            </div>

        </div>

        <!-- BATTLE LOG -->

        <div class="battle-log">

            <div class="log-title">

                ⚔ Battle Log

            </div>

            <div id="logPanel" class="log-panel">

            </div>

        </div>

    </div>

    <!-- SKILL POPUP -->

    <div
        id="skillBanner"
        class="skill-banner">

    </div>

    <!-- WINNER -->

    <div
        id="winnerOverlay"
        class="winner-overlay">

        <div class="winner-box">

            <div class="winner-trophy">

                🏆

            </div>

            <div class="winner-title">

                WINNER

            </div>

            <h1 id="winnerName">

            </h1>

            <button
                class="again-btn"
                onclick="window.location.href='/'">

                Play Again

            </button>

        </div>

    </div>

    <script>

        window.battleData = @json($battle);

    </script>

@endsection
